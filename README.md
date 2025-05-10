# t5-mod

A mod for Call of Duty: Black Ops.

## Features

- [ ] Loader
	- [x] Load binary into memory and call entry point
	- [ ] Make sure the game opens, currently it does not and I have no idea why
		- Tried implementing steam hooks
		- Tried implementing CEG patch from LinkerMod
		- Will try reverse engineering BO1 itself and patching out functions that would prevent me from doing this

- [ ] Ingame Console
	- [ ] Re-enable it, game_mod has the logic for this
	- [ ] Set console prefix to "T5-Mod"
	- [ ] Set some actual dvar descriptions for the ones that we can find

- [ ] Unique Game Identifier
	- [ ] Regenerate when map loaded or if level time is less than normal
	- [ ] Comprised of last map load unix timestamp, a random UUID, and the current unix timestamp (constantly updating)

- [ ] Text Drawing
	- [ ] "T5-Mod" watermark on the top left
		- Position and color:
		```
			float x = 5;
			float y = 0;
			float scale = 0.45f;
			float color[4] = { 0.5f, 0.5f, 0.5f, 0.5f };
		```
	- [ ] `cg_drawGameId` dvar: displays specific session information on-screen to help prevent 'record splicing' in Zombies
		- Said information is the following, listed in order as it's seen on the screen, from left to right:
			- Current Unix timestamp
    		- Randomly generated value on-game-process-start
    		- Randomly generated value on-map-load (aka fastfile load)
    		- UUID, generated every map-load/restart (full map restarts and fast_restarts)
    		- Client version number
    		- Map load Unix timestamp

	- [ ] `cg_drawBoxError` dvar: box error tracker but on the corner debug text, just the taken vars and box hits left from lveez's tracker
	- [ ] `cg_drawReset` dvar: com_frametime, numSnapshotEntities, and an estimate until reset

- [ ] Mirror World
	- [ ] Toggleable via the r_mirrorWorld dvar
	- [ ] Invert entire screen
	- [ ] Reinvert HUD
	- [ ] Reinvert Viewmodel
	- [ ] Reinvert FX positions
	- [ ] Invert controls