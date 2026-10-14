// dllmain.cpp : Defines the entry point for the DLL application.
#include <filesystem>
#include <winternl.h>

#include <SDKDDKVer.h>
#include <fstream>
#include <vector>
#include <Windows.h>

#include "DInput8.h"

#include <Unknwn.h>
std::ofstream out("outLog.txt");

void Initialize() {
    out << "Start\n";
    char syspath[MAX_PATH];
    GetSystemDirectoryA(syspath, MAX_PATH);
    strcat_s(syspath, "\\dinput8.dll");
    hMod = LoadLibraryA(syspath);
    if (hMod > (HMODULE)31) {
        oDirectInput8Create = (tDirectInput8Create)GetProcAddress(hMod, "DirectInput8Create");
    }
    out << "DInput8Create\n" << syspath << "\n";
    out.close();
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

