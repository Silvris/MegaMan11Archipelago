#include "stdafx.h"
#include "hook_util.h"
#include "mm11.hpp"
#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"
#include "gui.h"
#include "log.h"
#include "mainext.hpp"
#include "APWatcher.h"
#include <dxgi1_4.h>
#include <d3d11.h>
#include <wrl/client.h>
template <typename T> using ComPtr = Microsoft::WRL::ComPtr<T>;

#pragma comment(lib, "d3d11.lib")
// making the assumption that dx11 is always used here, since there's no direct DX12 toggle and it loads DX11 even on a DX12 compatible device
// I don't think it'll matter much anyways? we don't need anything dx12 specific outside of imgui
//#include "imgui_impl_dx12.h"

static bool insidePresentHook = false;
static bool insideBufferHook = false;
static ID3D11Device* m_device = nullptr;
static ID3D11DeviceContext* m_device_context;
static IDXGISwapChain1* m_swap_chain = nullptr;
static bool initializedImgui = false;
static HWND m_game_window = nullptr;
static WNDPROC m_game_window_proc = nullptr;
static ID3D11RenderTargetView* renderTargetView = nullptr;

bool IsImGuiInit() {
	return initializedImgui;
}

void DeinitializeIMGUID3D11() {
	ImGui_ImplDX11_Shutdown();
	m_device_context = nullptr;
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
	if (renderTargetView != nullptr) {
		renderTargetView->Release();
		renderTargetView = nullptr;
	}
	initializedImgui = false;
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT window_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
	if (initializedImgui) {
		//LogToFile("IMGUI", std::format("{0} {1} {2}", msg, (int)wparam, (int)lparam));
		if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, wparam, lparam)) {
			return true;
		}
	}
	return CallWindowProc(m_game_window_proc, hwnd, msg, wparam, lparam);
}

void InitializeIMGUID3D11(IDXGISwapChain1* swapchain) {
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable | ImGuiConfigFlags_NavEnableKeyboard;

	DXGI_SWAP_CHAIN_DESC swap_desc{};
	swapchain->GetDesc(&swap_desc);

	m_game_window = FindWindowA(nullptr, "MEGAMAN11");
	LogToFile("IMGUI", std::format("{0} {1}", m_game_window == swap_desc.OutputWindow, (long)swap_desc.OutputWindow));
	if (GetWindowLongPtr(m_game_window, GWLP_WNDPROC) != (LONG_PTR)window_proc) {
		m_game_window_proc = (WNDPROC)SetWindowLongPtr(m_game_window, GWLP_WNDPROC, (LONG_PTR)window_proc);
	}
	if (!ImGui_ImplWin32_Init(m_game_window)) {
		LogToFile("IMGUI", "Failed to init ImGui Win32.");
		return;
	}

	ImGui_ImplWin32_EnableDpiAwareness();

	DXGI_FORMAT back_buffer_format = swap_desc.BufferDesc.Format;
	ComPtr<ID3D11Texture2D> back_buffer;
	if (SUCCEEDED(swapchain->GetBuffer(0, IID_PPV_ARGS(back_buffer.GetAddressOf())))) {
		D3D11_TEXTURE2D_DESC back_buffer_desc{};
		back_buffer->GetDesc(&back_buffer_desc);
		back_buffer_format = back_buffer_desc.Format;
	}
	else {
		LogToFile("IMGUI", "Couldn't get back buffer.");
	}

	if (FAILED(m_swap_chain->GetDevice(IID_PPV_ARGS(&m_device)))) {
		LogToFile("IMGUI", "Failed to get device from swapchain");
	}
	m_device->GetImmediateContext(&m_device_context);

	if (!ImGui_ImplDX11_Init(m_device, m_device_context)) {
		LogToFile("IMGUI", "Failed to initialize ImGui D3D11.");
		return;
	}

	if (FAILED(m_device->CreateRenderTargetView(back_buffer.Get(), nullptr, &renderTargetView))) {
		LogToFile("IMGUI", "Failed to create render target view.");
		return;
	}
	SetImGuiStyle();
	initializedImgui = true;
	LogToFile("IMGUI", "ImGui DX11 initialized.");
}

void InitializeIMGUIHooks(sRenderExt* render_singleton) {
	while (render_singleton->mSwapChain == NULL) {

	}
	m_swap_chain = (IDXGISwapChain1*)render_singleton->mSwapChain;
	const auto swap_chain_vft = *(void***)(m_swap_chain);
	const auto present = swap_chain_vft[8]; // confirmed
	const auto resize_buffers = swap_chain_vft[13];

	Hook <HRESULT(IDXGISwapChain1*, uint32_t, uint32_t), line()>::hook(present, [](auto original, IDXGISwapChain1* swapchain, uint32_t sync_interval, uint32_t flags) {
		bool hook_present = swapchain == m_swap_chain && !insidePresentHook;
		if (hook_present) {
			insidePresentHook = true;
			if (!initializedImgui) {
				InitializeIMGUID3D11(swapchain);
			}
			if (initializedImgui) {
				ImGui_ImplDX11_NewFrame();
				ImGui_ImplWin32_NewFrame();
				ImGui::NewFrame();
				APGUIMenu();
				ImGui::Render();
				m_device_context->OMSetRenderTargets(1, &renderTargetView, nullptr);
				ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
			}
		}
		HRESULT result = original(swapchain, sync_interval, flags);
		if (hook_present) {
			insidePresentHook = false;
		}
		return result;
	});

	Hook<HRESULT(IDXGISwapChain*, UINT, UINT, UINT, DXGI_FORMAT, UINT), line()>::hook(resize_buffers, [](auto original, IDXGISwapChain* swapchain, UINT buffer_count, UINT w, UINT h, DXGI_FORMAT format, UINT flags) {
		if (swapchain != m_swap_chain) {
			return original(swapchain, buffer_count, w, h, format, flags);
		}
		if (initializedImgui) {
			DeinitializeIMGUID3D11();
		}
		return original(swapchain, buffer_count, w, h, format, flags);
	});

	Hook<void(sMouse*), line()>::hook((void*)0x140403EB0, [](auto original, sMouse* instance) {
		original(instance);
		if (initializedImgui) {
			ImGuiIO io = ImGui::GetIO();
			if (io.WantCaptureMouse) {
				//LogToFile("IMGUI", "Setting mouse true.");

			}
		}
	});//*/

	// This is kinda jank, but it's the only real way this is gonna work

	auto register_raw = GetProcAddress(GetModuleHandleA("USER32.dll"), "RegisterRawInputDevices");
	Hook<BOOL(RAWINPUTDEVICE*, UINT, UINT), line()>::hook((void*)register_raw, [](auto original, RAWINPUTDEVICE* device, UINT numDev, UINT cbSize) {
		device->dwFlags &= 0xFFFFFFCF;
		return original(device, numDev, cbSize);
	});


	Hook<void(sKeyboard*), line()>::hook((void*)0x1403E14C0, [](auto original, sKeyboard* instance) {
		if (initializedImgui) {
			if (IsShowWindow()) {
				return;
			}
		}
		original(instance);
	});
	MH_ApplyQueued();
}

