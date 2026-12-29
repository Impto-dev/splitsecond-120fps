Split/Second 120 FPS patch (Steam version)

INSTALL
1. In Steam: right-click Split/Second > Manage > Browse local files.
2. Copy dinput8.dll and SplitSecondFPS.ini next to SplitSecond.exe.
3. Start the game from Steam as normal.

SETTINGS (SplitSecondFPS.ini)
FPS=120   default
FPS=60    keeps the game's original physics step; try this if 120 misbehaves
FPS=30    stock

UNINSTALL
Delete dinput8.dll, SplitSecondFPS.ini and SplitSecondFPS.log.

HOW IT WORKS
The timing code is patched in memory when the game starts. SplitSecond.exe is
not modified and no cracked or DRM-free exe is needed. If the game version is
different, the patch does nothing and says so in SplitSecondFPS.log.

KNOWN LIMITS
- Lightly tested. Please report problems with power plays, AI or replays.
- Not tested online. Use FPS=30 for online play.
- Source: dinput8.cpp. Build with build.bat (Visual Studio Build Tools, x86).
