# UE5 C++ Gameplay Systems – Portfolio Slice

This repository contains a curated selection of **C++ gameplay and systems code**
from a Unreal Engine 5 third-person action/strategy prototype. It’s designed for
**portfolio review** by gameplay programming, systems, and engineering leadership
teams – not as a complete, buildable game.

> Note: This repo is for **portfolio / educational review** only and is not a
> full UE5 project or a shippable build.

---

## What this repo is

A focused slice of UE5 gameplay code showing how I tend to structure:

- **Player-facing systems** – input, character movement, interaction.
- **Core gameplay building blocks** – attributes, actions/abilities, pickups, hazards.
- **Systems architecture** – components, subsystems, tagging, and save/load.
- **AI and utilities** – behaviour-tree-ready AI controller, perception, and BP helpers.

The code is written to be clear, readable, and production-minded: modest use of
macros, minimal magic, and an emphasis on intent over cleverness.

---

## What this repo is not

To keep the focus on code quality and systems design, this repo **does not** include:

- A full UE5 project, `.uproject` file, or build scripts.
- Content assets (meshes, animations, materials, sounds, levels, etc.).
- Behaviour tree assets, data tables, or design docs.
- A complete game loop, menus, or shipping-ready UX.

Because of that, this repo is **not intended to be compiled and run as-is**.
Paths, module names, and API macros will need adjustment to drop into a real
project. Treat this as a code reference, not a template to build from.

---

## Systems highlighted in this repo

Files are named with an `ERPG_` prefix to suggest an "Example RPG" project.
You’d typically place them under something like `Source/PortfolioGame/`.

### Logging & diagnostics

- `ERPG_LogChannels.h/.cpp`  
  Central log categories for general gameplay, combat, and save/load events.

### Core attributes & interaction

- `ERPG_AttributeComponent.h/.cpp`  
  Replicated health/stamina component with clamped changes, Blueprint delegates,
  and static helpers (`IsActorAlive`, `GetAttributes`).

- `ERPG_Interactable.h`  
  UE interface for interactable actors – exposes `Interact()` and
  `GetInteractionText()` for use in C++ and Blueprints.

- `ERPG_InteractableActor.h/.cpp`  
  Base interactable actor with a mesh + sphere for interaction range, suitable
  for pickups, levers, terminals, etc.

### Actions / abilities

- `ERPG_Action.h/.cpp`  
  Lightweight, instanced “action/ability” object with gameplay tags that
  indicate which tags it grants while running and which tags block it.

- `ERPG_ActionComponent.h/.cpp`  
  Component that owns a set of actions, spawns defaults on `BeginPlay`, and
  can start/stop actions by name while maintaining an `ActiveGameplayTags`
  container.

- `ERPG_Action_PrimaryAttack.h/.cpp`  
  Example action subclass implementing a simple melee attack: plays an optional
  montage, runs a sphere trace from the character’s view, and applies damage
  via the attribute component.

### Player character & input

- `ERPG_Character.h/.cpp`  
  Third-person character that composes `AttributeComponent` and
  `ActionComponent`, uses **Enhanced Input** for movement/looking/interact, and
  performs a line trace to interact with `IERPG_Interactable` actors.

### Pickups & hazards

- `ERPG_HealthPickup.h/.cpp`  
  Interactable health pickup built on `AERPG_InteractableActor`. Restores health
  via `AttributeComponent` and then destroys itself.

- `ERPG_DamageVolume.h/.cpp`  
  Box-based damage volume applying damage over time to overlapping pawns using
  timers and `AttributeComponent` hooks.

### Persistence / save system

- `ERPG_SaveGame.h`  
  Minimal `USaveGame` payload containing player health, location, and an
  example structure for saved actors.

- `ERPG_SaveGameSubsystem.h/.cpp`  
  `UGameInstanceSubsystem` that saves/loads core player state using
  `UGameplayStatics`. Keeps persistence logic in one place instead of
  scattering it across actors.

### AI controller & perception

- `ERPG_AIController.h/.cpp`  
  Thin AI controller with an `AIPerceptionComponent` (sight) wired into a
  Behaviour Tree / Blackboard setup. Updates a `TargetActor` key when the
  sensed target enters/leaves view.

### Blueprint helpers

- `ERPG_BlueprintLibrary.h/.cpp`  
  Small Blueprint function library with helpers for a crosshair-focused line
  trace and "current / max" attribute formatting for HUD/widgets.

---

## How to read this repo

If you’re skimming quickly:

1. **Start with** `ERPG_Character` to see how systems are composed.
2. Look at `ERPG_AttributeComponent` and `ERPG_ActionComponent` to see how
   state and abilities are modeled.
3. Jump to `ERPG_Action_PrimaryAttack`, `ERPG_HealthPickup`, and
   `ERPG_DamageVolume` for concrete examples of extending those systems.
4. Finish with `ERPG_SaveGameSubsystem`, `ERPG_AIController`, and
   `ERPG_BlueprintLibrary` for persistence, AI, and utility patterns.

I’m happy to walk through any of this in more depth in an interview or code
review setting.

---

## Technology

- **Engine:** Unreal Engine 5 (C++)
- **Input:** Enhanced Input subsystem (example bindings in `ERPG_Character`)
- **AI:** Behavior Trees + AI Perception (sight)
- **Gameplay:** Components, UObject-based actions, gameplay tags
- **Persistence:** `USaveGame` + `UGameInstanceSubsystem`

---

## Authorship

All C++ code in this repository was written by **Nova MacCourt** as a
portfolio-oriented example of how I design and implement gameplay systems in
UE5.

In production, I’ve led and delivered systems-heavy work in both **Unity (C#)**
and **Unreal (C++)** across original games, educational titles, and civic-tech
infrastructure.   

---

## License

This repository is shared for portfolio and educational review only. Commercial
use and redistribution as an engine/framework/template are not permitted
without prior written permission.

See [`LICENSE`](./LICENSE) for full details.
