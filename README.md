# LASTZONE

A local, offline Unreal Engine 5.8 C++ arena-survival prototype for Windows.

## Implemented prototype mechanics
- Third-person camera with V toggle to first person.
- WASD movement, mouse look, Space jump, Shift sprint.
- Sprint consumes stamina; stamina regenerates while not sprinting. Sprinting smoothly widens the camera field of view.
- Hold Left Ctrl to crouch; crouching reduces movement speed and cancels sprint.
- Press Q to dodge in the last movement direction. Dodging uses 20 stamina, has a short cooldown and is disabled in mid-air.
- Tuned acceleration, braking, ground friction, air control and jump impulse for more responsive movement.
- Mouse look sensitivity has a lower default scale for finer camera control.
- Runtime-generated arena floor, perimeter walls and cover blocks.
- Six rival bots that pursue the player, steer around nearby obstacles with directional traces, spread out to reduce crowding, and apply close-range energy damage. This is lightweight steering, not full navigation-mesh pathfinding.
- E performs a short-range, non-weapon tag against the nearest rival; two successful tags eliminate a rival. A short cooldown prevents repeated instant tagging.
- Player energy, elimination state, rival count and match win/loss HUD.
- Safe area starts shrinking after a short grace period; remaining outside drains energy.
- Eight collectible orbs alternate between health restoration and shield recharge.
- Shield absorbs incoming tag and safe-zone damage before player energy is reduced.
- Escape pauses/resumes; R restarts the current level, including after elimination and while paused.

## Open in Unreal Engine
1. Install Unreal Engine 5.8 and a compatible C++ toolchain.
2. Clone this repository.
3. Right-click LASTZONE.uproject and generate IDE project files if prompted.
4. Open LASTZONE.uproject and allow UnrealBuildTool to compile the C++ module.
5. Press Play in the editor.

The arena, player start, bots and energy pickups are spawned at runtime by the GameMode, so a separate .umap is not required for the prototype. If the editor opens an empty startup level, create/open an empty level and press Play.

## Not implemented yet
This is not a finished or networked battle royale. The project still needs a front-end menu, navigation-based bot pathfinding and better obstacle handling, polished character models/animations, audio, more pickup types, save/settings support, multiplayer and a packaged Windows build.

## Verification status
The source is committed, but it has not yet been compiled or play-tested in Unreal Engine 5.8. A successful GitHub commit does not guarantee that the project builds; compile and runtime verification are still required in the Unreal Editor.
