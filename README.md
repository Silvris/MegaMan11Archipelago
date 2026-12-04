# MegaMan11Archipelago

## Installing the Client
1. Navigate to your Mega Man 11 installation folder (can easily access by right-clicking Mega Man 11 in Steam,
and then selecting "Manage -> Browse local files").
2. Extract `dinput8.dll` and `APCpp.dll` from the Mega Man 11 Archipelago Client zip into the Mega Man 11 installation 
folder.
3. (Linux only) Add the following launch args to Mega Man 11 in Steam: `-WINEDLLOVERRIDES=dinput8=n,b %command%`

## Uninstalling the Client
If you ever want to uninstall the client, delete the following files:
- dinput8.dll
- APCpp.dll
- imgui.ini
- mm11_archipelago.log
- /.datapkg-cache/

## Special Thanks
Special thanks go to Andoryuuta for providing the DTI dump for MM11, as well as him and Fexty for answering my questions about the engine.