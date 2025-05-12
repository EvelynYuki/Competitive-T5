# t5-mod

A mod for Call of Duty: Black Ops.

## Features

- Re-enabled the ingame console.
- "T5-Mod" watermark on the top left.
- `cg_drawIdentifier` dvar, helps with splice prevention just like BOIII Community.
	- Current Unix timestamp
	- UUID, generated every map-load/restart
	- Map load Unix timestamp
- `cg_drawBoxError` dvar, draws your used variables and box hits left (shoutout lveez).
- `cg_drawReset` dvar, draws the current snapshot entities and an estimated reset time.
- `cg_drawFrameTime` dvar, draws the current frame time for the 25 day black screen.
- `cg_drawGSpawn` dvar, draws the current amount of entities towards the G_Spawn error. 

- [ ] Automatic Timers
	- [ ] Game Timer
	- [ ] Round Timer
	- [ ] Trap Timer

- [ ] Box Tracker
	- [ ] Total box hits
	- [ ] Allow players to show certain weapon averages
		- [ ] With a dvar called `cg_boxTrackerShowing`, separate all weapon names with `|`

- [ ] Mirror World
	- [ ] Toggleable via the r_mirrorWorld dvar
	- [ ] Invert entire screen
		- [ ] Might have a way to do this already
	- [ ] Reinvert HUD
	- [ ] Reinvert Viewmodel
	- [ ] Reinvert FX positions
	- [ ] Invert controls