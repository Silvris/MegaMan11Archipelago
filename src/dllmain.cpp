// dllmain.cpp : Defines the entry point for the DLL application.
#include <filesystem>
#include <winternl.h>
#include <SDKDDKVer.h>
#include <Windows.h>
#include <thread>
#include "DInput8.h"
#include "APWatcher.h"
#include "hooks.h"
#include "log.h"

void Initialize() {
    InitLog();
    LogToFile("INIT", "Beginning initialization.");
    char syspath[MAX_PATH];
    GetSystemDirectoryA(syspath, MAX_PATH);
    strcat_s(syspath, "\\dinput8.dll");
    hMod = LoadLibraryA(syspath);
    if (hMod > (HMODULE)31) {
        oDirectInput8Create = (tDirectInput8Create)GetProcAddress(hMod, "DirectInput8Create");
    }
    LogToFile("INIT", std::format("dinput8 found at {0}.",  syspath));
    LogToFile("INIT", "Loading APCpp.");
    LoadLibraryA("APCpp.dll");
    LogToFile("INIT", "Initializing APWatcher.");
    DWORD thread;
    CreateThread(NULL, 0, MainLoop, 0, 0, &thread);
    LogToFile("INIT", "Initialize complete.");
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        Initialize();
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

