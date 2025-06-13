# t5-mod

A mod for Call of Duty: Black Ops designed to make things easier on zombies players.

# [Download (r1211)](https://gitlab.com/-/project/69669518/uploads/f687def5eb748d08768e535798f59894/steam_api.dll)

# Installing
1. Download the `steam_api.dll` file from the download button above.
2. Navigate to your Black Ops 1 installation folder.
	- This is typically located at `C:\Program Files (x86)\Steam\steamapps\common\Call of Duty Black Ops` if you're on Steam.
3. Rename your original `steam_api.dll` file to `o_steam_api.dll`, then place the T5-Mod `steam_api.dll` file into the root of your game folder.
4. Start the game.
5. Press F9 to configure the mod's features. The overlay will automatically pause your game.

## Features

### General
- "T5-Mod" watermark on the top left and on the bottom left of the scoreboard.
- Re-enabled the ingame console.
- Fixed the aspect ratio on ultrawide monitors.
- In-Game overlay, can be used to change settings of each feature within the mod.
- You can now change your in-game name using the `name` dvar.
- Game Identifier - displays a unique game ID, much like how [BOIII Community](https://gitlab.com/boiii-community/BOIII-Community) does:
	- Map load Unix timestamp
	- Random Unique ID, re-generated every map-load/restart
	- Current Unix timestamp
- Fixed backspeed toggle.
- Knife lunge toggle.
- Always Dempsey toggle, on COTD/Five your character will be Sarah/JFK.
- Toggle for an automatic game timer.
- Toggle for an automatic round timer.
- FOV will no longer reset from doing certain things ingame, such as taking a zipline.
- Removed the need to type a `/` to enter console commands.

### In-Game Trackers
- Draw FPS - toggles the `cg_drawFPS` dvar.
- G_Spawn Tracker - displays the current amount of entities towards the G_Spawn error.
- Claymores/Betties Tracker - displays the current amount of claymores/betties on the map.
- Black Screen Tracker - displays the current frame time for the 25 day black screen.
- Reset Tracker - displays the current snapshot entities and an estimated reset time.
- Box Error Tracker - displays your used variables and box hits left.
- Special Round Tracker - Tracks all special rounds throughout the game.
- Drops Grabbed Tracker - Tracks all drops grabbed during the round, will also display the exact drops in order.

## Credits
- [lveez](https://github.com/lveez) - Box error tracker
- [Nukem9](https://github.com/Nukem9/) - LinkerMod