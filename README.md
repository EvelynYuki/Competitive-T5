# Competitive-T5

A plugin for Plutonium T5 that adds competitive zombies features.

# [Download 1.5](https://gitlab.com/-/project/69669518/uploads/c46ef702f916212e7c8b672b2ab697c3/ct5.dll)

# VERSIONS BEFORE 1.5 ARE NOT VERIFIABLE VIA THE FLASH, PLEASE UPDATE!

# Installing
1. Download the `ct5.dll` file from the download button above.
2. Navigate to the `%LocalAppData%/Plutonium` folder, create a folder called `plugins`
3. Put `ct5.dll` in the newly created plugins folder.
	- If you still have the old `t5-mod.dll`, delete it.
4. Start Plutonium T5 Zombies in LAN Mode, the plugin will not load in Non-LAN mode.
5. Type `ct5` in the in-game console and press Enter to configure the plugin's features.

## Features

### General
- Automatically sets `cg_flashScriptHashes 1` and `cg_drawIdentifier 1` to prevent cheating.
- Automatically flashes every 5 hours at the end of rounds to prevent cheating.
- Toggle for an automatic game timer.
- Toggle for an automatic round timer, has an option to pause at the end of rounds.
- Toggle for fixed backspeed.
- Toggle for knife lunge.
- Toggle for Mule Kick, will be forced to "enabled" in co-op by Plutonium.
- Toggle for forcing your character to Dempsey/JFK/Sarah every time.
- Toggle for character voicelines.
- Toggle for zombie screams.
- Toggle for excavator alarms on Moon.
- Options to adjust the HUD safe area, like on console.
- Toggle for menu blur drawing.
- FOV and View Model FOV sliders.
- Button to fix broken sound.
- Button to fix the 25 day black screen.

### In-Game Trackers
- In-Game FPS Counter - Toggle for the `cg_drawFPS` command.
- Black Screen Tracker - Draw remaining time til the 25d black screen.
- Reset Tracker - Draw the current reset time estimate.
- Box Error Tracker - Draw the box error tracker.
- Claymores/Betties Tracker - Draw the current amount of claymores.
- G_Spawn Tracker - Draw the entity count for the G_Spawn error.
- Drops Tracker - Draw amount of drops picked up on the current round.
- Velocity Tracker - Draw the current and max velocity values.

## Is this allowed?
Yes, it is literally almost every tool the community has used for the last 10 years combined into one to make life easier.

## Troubleshooting
- Launch the game with fullscreen disabled, this can cause the config window to freeze the game, also your game can crash from it (vanilla issue).

- The `raw_input` dvar being set to `1` is known to cause issues with interacting with the plugin's config window, we recommend setting that to `0` temporarily.

## Game Code Hashes
As of Plutonium r5124, the following information will be displayed at the end of the flash:

```
ct5.dll: 0x00000000 (0x00000000)
pluto (version): 0x00000000
t5: 0x00000000
```

- "ct5.dll" is the plugin file's hash, followed by it's code hash in parentheses.

- "pluto (version)" is the Plutonium client's code hash.

- "t5" is the vanilla game's code hash.

None of these hashes should change mid-game at any point, if it does then something was modified in the sections that did change. What exactly changed is impossible to determine, but it doesn't matter since injecting anything into a game is cheating.

## Credits
- [lveez](https://github.com/lveez) - Box Error Tracker
- [Nukem9](https://github.com/Nukem9/) - LinkerMod