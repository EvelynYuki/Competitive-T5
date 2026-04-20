# [DOWNLOAD (r570)](https://gitlab.com/-/project/69669518/uploads/734fc4dc7fe92edc288574c4901117a4/ct5.dll)
This is the main version with all features compiled into it.

# [DOWNLOAD LITE](https://gitlab.com/-/project/69669518/uploads/58e50728e5016c1728225b0f760ff22c/ct5-lite.dll)
This version of the plugin is for those who don't want to modify as much about the game. Everything was stripped out during compile time, except for the anticheat features, such as flashing the hashes mid-game at the end of rounds, as those are absolutely necessary.

# Competitive-T5

A plugin for Plutonium T5 that adds competitive zombies features.

# Installing
1. Download the `ct5.dll` file from the download button above.
2. Navigate to the `%LocalAppData%/Plutonium` folder, create a folder called `plugins` there.
3. Put `ct5.dll` in the newly created plugins folder.
4. Start Plutonium T5 Zombies in LAN Mode, the plugin will not load in Online mode.
5. Load into a Zombies map, you can not access the options from the Main Menu, as this is meant for Zombies only.
6. Type `ct5` in the in-game console and press Enter to configure the plugin's features.
7. You can also press `F9` at any point while unpaused to quickly open the plugin options.

# Features
Everything is OFF by default, except for the following anticheat features:
- Automatically sets `cg_flashScriptHashes 1` and `cg_drawIdentifier 1` as those are required for ALL runs.
- Automatically executes `flashScriptHashes 1` at the end of a round every 5th hour since the game started, as that is necessary to detect memory writing.
- Prevents you from enabling `sv_cheats` too quickly, as that can cause false positives of the `*` text appearing.
- The plugin will automatically make sure you're on the latest version of Plutonium at the time of release. This is required to ensure integrity of the game.

# General
- Toggle for setting fixed backspeed.
- Toggle for knife lunge, can also be achieved by connecting a controller (vanilla feature).
- Mule Kick perk toggle, will be turned on in Co-Op by the Plutonium client.
- Toggle for native No Border option in Plutonium.
- Button to fix the 25 day black screen.
- Button to fix various sound bugs by restarting the sound system.

### Mouse
- Toggle for raw mouse input.
- Toggle for the polling rate fix in Plutonium.

### Controller
- Toggle for native aim assist, when disabled this will restore the dual input functionality.
- Toggle for native rumble/vibration.

### Characters
- Ability to mute character voicelines.
- Can also select which character you want to play with.

### FPS
- Toggle for the native FPS counter.
- Ability to adjust your Max FPS, hard capped at 20-250.

### Sound
- Toggle for all Zombie screams.
- Toggle for Excavator alarms on Moon.

# Trackers
- Ability to toggle ALL of Plutonium's native trackers.
- Drops grabbed on the current round.
- Claymores on the map counter.

# Demos
- Contains an introduction to demo recording in Zombies.

### Recording
- Toggle for automatic demo recording. It is highly recommended to enable this.
- Button to open the folder that contains the demo files.
- Controls to start and stop recording a demo manually.

### Watching
- Toggle for pausing the current demo you're watching.
- Options for skipping ahead in the current demo you're watching.

# Game UI
- Toggle for the pause menu blur.
- Toggle for most of the HUD, mainly for screenshots.
- Adjust the HUD safe area, very similar to Xbox 360.

### FOV
- Base FOV
- Base FOV Scale
- View Model FOV

### Debug Info
- Toggle for the labels on FPS and Plutonium trackers.
- Options to move the debug info around.

### Misc Colors
The following colors can be changed in the **Game UI** section:
- All player colors on the scoreboard.
- Color of the reload warning.
- Color of the low ammo warning.
- Color of the no ammo warning.

# Timers
All timers in the plugin are highly customizable, and are inside of the game as well.

- Game Timer (still hooked to entities, in the future will be changed to when the player can move).
- Round Timer, will pause at the end of rounds.
- Pack a Punch timer (COTD only, displays how long the machine has left on the map for).
- Trap Timers that displays all traps that have been hit.

# Astronaut Name
You can change the astronaut's name on Moon to any list of names that you want:

1. Start the game with the plugin.
2. Navigate to `%LocalAppData%/Plutonium/storage/t5` and you will see a file called `astronaut-names.txt`, open it.
3. By default, the file is blank. The plugin reads this file line by line, meaning each line is a new name that the astronaut can have, there is a cap of 30 characters per name.
	- If you wish to just have one name, put it on the first line of the file and remove the other ones.
4. Once you are done, save the file and load up Moon, you will see one of your names the next time the astronaut spawns.
5. Additionally, if you want to change it mid-game, edit your names file and save it, then open the console and type `reloadAstroNames` and press Enter. The next time that the astronaut spawns, it will use the updated list.

An example list of names:
```
Name 1
Name 2
Name 3
```

# Troubleshooting
- Make sure you have the latest DirectX version installed.