# t5-mod

A mod for Call of Duty: Black Ops.

## Features

- [x] Ingame Console
	- [x] Re-enable it, game_mod has the logic for this
	- [x] Set console prefix to "T5-Mod {T5M_VERSION}"
	- [x] Set some actual dvar descriptions for the ones that we can find

- [x] Text Drawing
	- [x] "T5-Mod" watermark on the top left
		- Position and color:
		```
			const float x = 7.0f;
			const float y = 32.0f;
			float scale = 0.80f;
			float color[4] = { 1.0f, 1.0f, 1.0f, 0.3f };
		```
	- [x] `cg_drawGameId` dvar: displays specific session information on-screen to help prevent 'record splicing' in Zombies
		- Current Unix timestamp
		- UUID, generated every map-load/restart
		- Map load Unix timestamp

- [x] Debug Info Drawing
	- [x] `cg_drawBoxError` dvar: box error tracker but on the corner debug text, just the taken vars and box hits left from lveez's tracker
	- [x] `cg_drawReset` dvar: com_frametime (black screen value), g_entities (gspawn value), numSnapshotEntities (reset value), and a reset time estimate

- [ ] Mirror World
	- [ ] Toggleable via the r_mirrorWorld dvar
	- [ ] Invert entire screen
		- [ ] Might have a way to do this already
	- [ ] Reinvert HUD
	- [ ] Reinvert Viewmodel
	- [ ] Reinvert FX positions
	- [ ] Invert controls