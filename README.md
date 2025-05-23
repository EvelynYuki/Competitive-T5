# t5-mod

A mod for Call of Duty: Black Ops.

# Installing
1. Download the `steam_api.dll` file.
2. Navigate to your game folder.
	- This is typically located at `C:\Program Files (x86)\Steam\steamapps\common\Call of Duty Black Ops` if you're on Steam.
3. Rename your original `steam_api.dll` file to `o_steam_api.dll`, then place the T5-Mod `steam_api.dll` file into the root of your game folder.

## Features

### General
- "T5-Mod" watermark on the top left and on bottom left of the scoreboard.
- Re-enabled the ingame console.
- Fixed the aspect ratio on ultrawide monitors.
- You can now change your in-game name using the `name` dvar.
- `cg_fixedBackspeed` dvar, setting it to `1` will constantly set it to fixed and `0` will restore it to vanilla.
- `cg_drawIdentifier` dvar, displays unique information about your current game to prevent splicing.
  - The information is the following from left to right as it shows in-game:
    - Map load Unix timestamp
		- UUID, generated every map-load/restart
		- Current Unix timestamp

### Ingame Trackers
- `cg_drawTimer` dvar, draws an automatic over-all timer.
- `cg_drawRoundTimer` dvar, draws an automatic round timer
- `cg_drawBoxError` dvar, displays your used variables and box hits left (shoutout lveez).
- `cg_drawReset` dvar, displays the current snapshot entities and an estimated reset time.
- `cg_drawFrameTime` dvar, displays the current frame time for the 25 day black screen.
- `cg_drawGSpawn` dvar, displays the current amount of entities towards the G_Spawn error.

## Basic Cheat Protection
- Fixed `sv_cheats` dvar, if this is set to `1` once during your game, it will show an unremovable `*` next to "T5-Mod" until the game is restarted.
	- This makes it so you can not use god mode, noprint, devsave, etc.
- Removed cheat protection from `cg_fov` and `aim_automelee_enabled` (knife lunge).