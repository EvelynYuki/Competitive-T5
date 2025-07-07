# t5-mod

A quality of life mod for zombies players.

# [Download (r1221)](https://gitlab.com/-/project/69669518/uploads/ac206fccaacdad96276b94fe10e14990/steam_api.dll)

# Installing
1. Download the `steam_api.dll` file from the download button above.
2. Navigate to your Black Ops 1 installation folder.
	- This is typically located at `C:\Program Files (x86)\Steam\steamapps\common\Call of Duty Black Ops` if you're on Steam.
3. Rename your original `steam_api.dll` file to `o_steam_api.dll`, then place the T5-Mod `steam_api.dll` file into the root of your game folder.
4. Start the game.
5. Press F9 to configure the mod's features. The overlay will automatically pause your game.

## Features

### General
- Automatic game and round timers.
	- Toggleable round timer pausing when the round ends.
- Toggles for fixed backspeed and knife lunging.
- Re-enabled the in-game console.
- Fixed the aspect ratio on ultrawide monitors.
- Game Identifier - displays a unique game ID to prevent patching and splicing.
	- Fastfile checksum, determines what patches the game has loaded.
	- The Unix timestamp of when the current game started, refreshes every map-load/restart.
	- Random Unique ID, re-generated every map-load/restart.
	- Current Unix timestamp.
- Always First Character - sets your character to Dempsey/JFK/Sarah after a map restart.
- Your FOV and FOV Scale will no longer reset from doing certain things ingame, such as taking a zipline.
	- Also loads from the config correctly, which fixes the need to set them every map load.
- Removed the need to type a `/` to enter console commands.
- You can now change your in-game by typing `name <your name here>` into the console.
- Toggle for character voicelines.
- Toggle for zombie screams.
- Toggle for excavator alarms.

### In-Game Trackers
- Draw FPS - toggle for the `cg_drawFPS` command.
- G_Spawn Tracker - displays the current amount of entities towards the G_Spawn error.
- Claymores/Betties Tracker - displays the current amount of claymores/betties on the map.
- Black Screen Tracker - displays the estimated black screen time.
- Reset Tracker - displays the estimated reset time.
- Box Error Tracker - displays current variables and box hits left.
- Drops Tracker - displays the amount of drops grabbed on the current round.
- Special Round Tracker - tracks all special rounds throughout the game.
- Velocity Tracker - displays the current and max reached velocity.

## Credits
- [lveez](https://github.com/lveez) - Box Error Tracker
- [Nukem9](https://github.com/Nukem9/) - LinkerMod