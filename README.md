# LASTZONE

A small, offline Unreal Engine 5.8 C++ arena prototype.

## Current prototype features
- Third-person character camera with V toggle to first person.
- WASD movement, mouse look, Space jump and Shift sprint.
- Runtime-generated test arena with floor, perimeter walls and simple cover blocks.
- Six simple rival bots that move toward the player.
- E performs a short-range, non-weapon tag against the nearest rival (two tags eliminate a rival).
- Player energy, rival count, and a gradually shrinking safe area. Leaving the safe area drains energy.
- Basic HUD with match status.
- Escape pauses/resumes the match; R restarts the current level (also while paused).

## Open in Unreal Engine
1. Install Unreal Engine 5.8 and a compatible C++ toolchain.
2. Clone this repository.
3. Right-click LASTZONE.uproject and generate IDE project files if prompted.
4. Open LASTZONE.uproject and allow UnrealBuildTool to compile the C++ module.
5. Press Play in the editor.

The arena and a default player start are spawned at runtime by the GameMode, so a separate .umap is not required for this prototype. If the editor opens an empty startup level, create/open an empty level and press Play.

## Current limitations
This is an early local single-player prototype, not a finished or networked battle royale. Bot pathfinding, polished character meshes/animations, audio, a full front-end menu, loot, saving, multiplayer, and packaged Windows build remain to be implemented. The source has not yet been compiled or play-tested in an installed UE 5.8 environment.
