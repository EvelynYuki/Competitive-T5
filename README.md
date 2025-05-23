# t5-mod

A mod for Call of Duty: Black Ops, to make things easier on competitive zombies players, since you typically have more than 5 programs open at once.

# Installing
1. Download the `steam_api.dll` file from [Releases](https://gitlab.com/-/project/69669518/uploads/c65758bda01bd1b2bc973bbec0a495b2/steam_api.dll).
2. Navigate to your Black Ops 1 installation folder.
	- This is typically located at `C:\Program Files (x86)\Steam\steamapps\common\Call of Duty Black Ops` if you're on Steam.
3. Rename your original `steam_api.dll` file to `o_steam_api.dll`, then place the T5-Mod `steam_api.dll` file into the root of your game folder.

## Features

### General
- "T5-Mod" watermark on the top left and on bottom left of the scoreboard.
- Re-enabled the ingame console.
- Fixed the aspect ratio on ultrawide monitors.
- You can now change your in-game name using the `name` dvar.
- `cg_fixedBackspeed` - setting it to `1` will constantly set it to fixed and `0` will restore it to vanilla.
- `cg_drawIdentifier` - displays a unique game ID, much like how [BOIII Community](https://gitlab.com/boiii-community/BOIII-Community) does:
  - Map load Unix timestamp
	- Random Unique ID, re-generated every map-load/restart
	- Current Unix timestamp

### Ingame Trackers
- `cg_drawTimer` - draws an automatic over-all timer.
- `cg_drawRoundTimer` - draws an automatic round timer.
- `cg_drawBoxError` - displays your used variables and box hits left.
- `cg_drawReset` - displays the current snapshot entities and an estimated reset time.
- `cg_drawFrameTime` - displays the current frame time for the 25 day black screen.
- `cg_drawGSpawn` - displays the current amount of entities towards the G_Spawn error.

## Credits
- [lveez](https://github.com/lveez) - Box error tracker
- [Nukem9](https://github.com/Nukem9/) - LinkerMod