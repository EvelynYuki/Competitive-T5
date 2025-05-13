# t5-mod

A mod for Call of Duty: Black Ops.

## Features

- Re-enabled the ingame console.
- "T5-Mod" watermark on the top left.
- `cg_drawIdentifier` dvar, helps with splice prevention just like BOIII Community
	- Map load Unix timestamp
	- UUID, generated every map-load/restart
	- Current Unix timestamp
- `cg_drawBoxError` dvar, draws your used variables and box hits left (shoutout lveez)
- `cg_drawReset` dvar, draws the current snapshot entities and an estimated reset time
- `cg_drawFrameTime` dvar, draws the current frame time for the 25 day black screen
- `cg_drawGSpawn` dvar, draws the current amount of entities towards the G_Spawn error
- Aspect ratio on ultrawide monitors is fixed
- `cg_drawGameTimer` dvar, draws an automatic timer

- [ ] Automatic Timers
	- [ ] Game Timer
	- [ ] Round Timer

- [ ] Box Tracker
	- [ ] Total box hits
	- [ ] Allow players to display certain averages, all weapon averages track regardless
		- [ ] Done via a dvar called `bt_weaponsDisplaying`, all weapon names separated with `|`
	- [ ] Each map will have a default set of weapons displaying automatically
	 - [ ] This will be toggeable via `bt_autoDisplayWeapons`

- [ ] Mirror World
	- [ ] Toggleable via the r_mirrorWorld dvar
	- [ ] Invert entire screen
		- [ ] Might have a way to do this already, see alternatives for window width and height
	- [ ] Reinvert HUD
	- [ ] Reinvert Viewmodel
	- [ ] Reinvert FX positions
	- [ ] Invert controls