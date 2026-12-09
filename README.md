# Final Corpse 2

Final Corpse 2 is an Unreal Engine 5 third-person action game prototype built in C++ and Blueprint. Fight waves of low-, mid-, and elite-tier enemies, earn score and money, use firearm and passive abilities, purchase items from shops, and survive as long as possible.

## Features

- Third-person movement with jumping, wall jumps, crouching, fast falling, and ground/air dashes
- Primary and secondary ability slots powered by a flexible C++ ability system
- Gunslinger weapons, including an automatic gun and shotgun slug ability
- Passive abilities such as airstrikes and weapon backblast
- Tiered enemy spawning with randomized enemy groups and weighted spawn chances
- Low-tier, mid-tier, and elite enemy classes
- Inventory, item data assets, stat modifiers, and consumable effects
- Shops with randomized item selections and purchases
- Health, stamina, damage, cooldown, movement, and economy stats
- Save-game support, main menu, HUD, and game-over UI
- Music and positional/2D sound-effect subsystems

## Requirements

- Unreal Engine 5.8
- Visual Studio 2022 or a compatible C++ toolchain
- Windows 10/11 for the included Win64 build configuration

The project uses C++ modules with the Enhanced Input, UMG, AI, Navigation, Gameplay Tags, Niagara, and OpenSubdiv modules.

## Getting Started

1. Install Unreal Engine 5.8.
2. Clone or download this repository.
3. Open `Final_Corpse_2.uproject` in Unreal Editor.
4. Generate project files if prompted.
5. Open `Content/Map/MainMenu.umap`.
6. Play from the main menu, or open `Content/Map/CityMap.umap` for the gameplay map.

To rebuild the C++ module from source, use the Unreal Editor build prompt or run the project from Visual Studio 2022.

## Controls

Input mappings are configured through Enhanced Input actions and assets in the Unreal project. The player character exposes the following actions:

| Action | Purpose |
| --- | --- |
| Move | Move the character |
| Look | Control the camera |
| Jump | Jump and initiate wall jumps |
| Crouch | Crouch; double-tapping can trigger fast fall |
| Ground Dash | Dash while on the ground |
| Air Dash | Dash while airborne |
| Primary Ability | Use the equipped primary ability |
| Secondary Ability | Use the equipped secondary ability |
| Interact | Open and use interactable objects such as the shop |

Review the Input Action mappings in Unreal Editor under Project Settings > Input for the exact keyboard and controller bindings.

## Project Structure

```text
Config/        Engine and project configuration
Content/       Unreal assets, maps, Blueprint classes, UI, and audio
Source/        C++ modules and game code
Binaries/      Generated platform binaries
Intermediate/  Generated build and engine intermediate files
Saved/         Local logs, configuration, and editor output
```

### Key C++ Areas

- `Source/Final_Corpse_2/Public/Character/` - player and shared character classes
- `Source/Final_Corpse_2/Public/Abilities/` - abilities, player stats, guns, and passives
- `Source/Final_Corpse_2/Public/Enemies/` - enemy classes, AI, stats, and spawning
- `Source/Final_Corpse_2/Public/Components/` - inventory and stamina
- `Source/Final_Corpse_2/Public/Interactables/` - shops and interaction support
- `Source/Final_Corpse_2/Public/Data/` - item data, stat modifiers, and item effects
- `Source/Final_Corpse_2/Public/UI/` - HUD, shop, and game-over interfaces
- `Source/Final_Corpse_2/Public/Audio/` - music and sound-effect subsystems

## Development

The runtime module is `Final_Corpse_2`. Public headers are available relative to `Source/Final_Corpse_2/Public`, and private implementations are kept under `Source/Final_Corpse_2/Private`.

Generated folders such as `Binaries`, `Intermediate`, `Saved`, and `DerivedDataCache` are excluded by Git and should not be committed.