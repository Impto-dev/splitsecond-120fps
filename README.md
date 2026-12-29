# Split/Second: 120 FPS patch (Steam version)

Removes the 30fps lock and runs the game at 120fps, or 60 if you prefer. Game speed, physics and menu timing are adjusted to match.

- Works with the normal Steam version; no cracked or DRM-free exe needed
- Doesn't modify any game files

## Install
1. Download the zip from [Releases](../../releases/latest).
2. In Steam, right-click Split/Second > Manage > Browse local files.
3. Copy `dinput8.dll` and `SplitSecondFPS.ini` next to `SplitSecond.exe`.
4. Start the game from Steam as normal.

To uninstall, delete those two files and `SplitSecondFPS.log`.

## Settings (`SplitSecondFPS.ini`)
| Setting | Effect |
|---|---|
| `FPS=120` | Default, with a finer physics step |
| `FPS=60` | Keeps the game's original physics step; try this if 120 misbehaves |
| `FPS=30` | Stock |

## Known limits
- Lightly tested: one full race at 120fps felt right. Please open an issue for problems with power plays, AI or replays.
- Not tested online. Use `FPS=30` for online play.

## How it works
Stock runs two 1/60s simulation steps per 30fps frame. The DLL patches the timing code in memory after the game starts: one 1/60s step per frame at 60fps, or one 1/120s step at 120fps. If the game version is different, it changes nothing and says so in `SplitSecondFPS.log`.

## Build
Run `build.bat` (Visual Studio Build Tools, x86).

Unofficial fan project, not affiliated with Disney or Black Rock Studio.
