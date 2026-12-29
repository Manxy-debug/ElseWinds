# Project ElseWinds

**Scope & Shared Notes**  
Living design document for Project ElseWinds.  
The game is powered by the Presence Bridge Engine (PBE).

This file is the shared source of truth for human developers and all collaborating models.

---

## Vision

Project ElseWinds is a small, expandable 2D game focused on fluid pixel-art combat and readable depth. It is built on the Presence Bridge Engine (PBE), whose combat system keeps every outcome traceable to a single set of formulas.

Primary goals:
- One clear combat resolution path (Presence Bridge) that specialists and flexible builds both use.
- Timing model (fixed-timestep loop + global clock + event queue) that naturally supports attack speed, projectiles, and “time magic acts first.”
- Layered / part-based sprite animation for fluid combat feel.
- Simple enough to implement and reason about; structured so new domains, layers, or skills can be added without rewriting core math.
- Lightweight online play via client prediction + rollback rather than full MMO infrastructure.
- Multi-model collaboration grounded in this repository.

Non-goals for the first playable versions:
- Massive scale, sharding, or hundreds of concurrent players.
- Fully authoritative client or peer-to-peer combat resolution.
- Complex physics engines, full 3D, custom scripting language, or high-end rendering.
- Full-featured editor.

---

## Implementation Stack (Current Decision)

- Language: C++20
- Build system: CMake
- Platform / rendering / input: SDL3 (via FetchContent)
- Simulation: Fixed timestep (target 60 Hz) with accumulator
- Visual target: 2D pixel-art with layered / part-based sprites
- Version control: Git (single source of truth)
- Engine name: Presence Bridge Engine (PBE)

This stack can be revisited later, but all early work will target it so models have a consistent baseline.

---

## Multi-Model Roles

- **Claude**: Core systems, entity/animation code, combat resolution implementation, iterative refinement, sprite generation via code when useful.
- **Gemini**: Combat design, movesets, skill trees, balance notes, longer design documents.
- **GPT / other**: High-level architecture direction, master prompts, synthesis, and review of overall structure.
- Always ground new sessions in this file + the current code. Commit with messages that note which model produced or reviewed the change.

---

## Core Design Pillars

1. **Single Resolution Path**  
   All hits, damage, mitigation, and control effects flow through Effectiveness scores (E_off, E_def, ΔE). No parallel combat systems.

2. **Presence as the Bridge**  
   Strength, Dexterity, and Intelligence are primary domain stats. Presence is derived from them plus bonuses and is the coefficient that lets skill transfer across mismatched domains.

3. **Explicit Layers & Tags**  
   Defenses (armor, dodge, mental dodge, etc.) are weighted layers. Attacks and spells carry domain tags and dodgeability flags. New styles are new tags + optional affinity rules.

4. **Clock-Driven Timing**  
   A fixed-timestep loop, global tick clock, and event queue own action timing, projectile travel, and time-magic interrupt windows. Attack speed and delays are just timestamps.

5. **Server Authority + Local Feel**  
   Final outcomes are authoritative. Clients predict movement, facing, and basic actions, then roll back on correction. Combat math never runs authoritatively on the client.

6. **Itemization Feeds Numbers, Not Rules**  
   Gear and progression modify the inputs (stats, skill values, Presence bonuses, speeds, layer weights). They do not introduce new resolution formulas.

7. **Layered Animation**  
   Characters are built from independently animatable body parts / sprite layers so combat can feel fluid and readable.

---

## High-Level Architecture

Presentation  
    ↑  
Prediction & Rollback  ←→  Input & Targeting (soft/hard lock, cones)  
    ↑  
Authoritative Simulation  
    ├── Fixed Tick Loop + Global Clock  
    ├── Event Queue  
    ├── Entity-Component Store  
    ├── Spatial Queries  
    └── Combat Resolution Core (Presence Bridge)  
    ↑  
Networking Wrapper (inputs, snapshots, events)  
    ↑  
Persistence & Content Data (items, skills, tags)  

A Mermaid version of this diagram can live in docs/architecture.md if desired.

---

## Key Systems

### Combat Resolution (Presence Bridge)
- Stats: Strength (Power), Dexterity (Finesse), Intelligence (Arcane), Presence (derived + bonuses).
- Matchups: Direct when domains match or a counter is flagged; otherwise Presence-bridged (geometric mean recommended).
- Hybrid defenses: Each layer (armor, dodge, etc.) calculates its own contribution and is blended by allocation weight.
- Outcomes: ΔE drives hit chance, damage multiplier, mitigation, and control strength.
- Time magic: Carries a temporal-priority flag. Opens an interrupt window that resolves before the target’s next scheduled action and can push timestamps.
- Display: Character sheet shows raw stats plus a derived “equal-level hit chance” baseline.

### Timing & Events
- Fixed timestep loop (classic accumulator style).
- Priority event queue for next-action timestamps, projectile arrivals, interrupt windows, and effects.
- Projectile travel time = distance / speed; resolution occurs only on arrival using current defender state.

### Targeting & Actions
- Soft tab-lock: free movement + angular cone tolerance for basic attacks.
- Hard tab-lock: tighter constraints for special skills (volleys, area effects, etc.).
- Open-action fallback when no target is locked.
- Engine owns positions and distance; combat system only receives the numbers it needs.

### Animation
- Frame-based and layered / part-based sprite animation.
- Independent timing per body part where useful for combat readability.
- Asset loading for sprite sheets and simple data files.

### Online Layer
- Authoritative server (or listen-server) runs the full simulation and combat core.
- Clients send timestamped inputs and maintain a short prediction buffer.
- Rollback + forward re-simulation on snapshot mismatch.
- Suitable for small-group / “online but not massive” play. Interest management can start simple (zone-wide or distance-culled).

### Data & Progression
- Items and levels write bonuses into stat, skill, Presence, speed, and layer-weight fields.
- Content is data-driven (domain tags, dodge flags, speeds, skill values) so new weapons, spells, or defenses do not require code changes to the resolution path.

---

## Development Roadmap (Suggested Order)

1. **Foundation** — Fixed tick loop, world clock, basic entity/component store, spatial helpers (distance, angle), window + clear shutdown. (Day 1 target)
2. **Combat Core** — Presence derivation, E_off / E_def / ΔE, simple layer blending, logging of every resolution.
3. **Event Queue** — Scheduled actions and timestamps.
4. **Movement + Soft Targeting** — Free movement and cone checks that schedule events.
5. **Basic Animation** — Frame lists and layered sprite drawing.
6. **Projectiles** — Travel scheduling and arrival resolution.
7. **Hybrid Layers & Time Magic** — Weighted defenses and interrupt windows.
8. **Items & Sheet** — Stat modifiers and derived UI values.
9. **Presentation Polish** — Clear feedback for locks, cones, hits, and interrupts.
10. **Online** — Input packets, snapshots, client prediction, and rollback.
11. **Persistence & Content Pipeline** — Save/load and data-driven definitions.

Each step should remain playable and testable before the next is added. Commit after every working increment.

---

## Open Decisions & Notes

- Presence formula: Currently proposed as (Str + Dex + Int) / 6 + bonuses. Tune during prototyping.
- Tick rate: 60 Hz simulation target with fixed timestep; adjustable.
- Rollback window: Target under 200–250 ms for acceptable feel in small-scale play.
- Exact soft-lock cone angles, projectile speeds, and layer-weight defaults: To be tuned once the core is running.
- Reference games for visual and combat feel: To be named and documented here once chosen.
- Future expansions already supported by design: New domains, mental dodge, exotic affinities (e.g., Dex-magic), additional interrupt outcomes, more defense layers.

---

## Glossary (Quick Reference)

| Term              | Meaning                                                                 |
|-------------------|-------------------------------------------------------------------------|
| Presence          | Bridging stat for cross-domain effectiveness                            |
| E_off / E_def     | Offensive / Defensive Effectiveness scores                              |
| ΔE                | Difference that drives hit chance, damage, mitigation                   |
| Layer weight      | Allocation (0–1) of a hybrid defense (armor vs dodge, etc.)             |
| Temporal priority | Flag that lets time magic resolve before the target’s next action       |
| Soft lock         | Tab-target assistance with angular tolerance for basic attacks          |
| Hard lock         | Stricter target requirement for special skills                          |
| Interrupt window  | Short pre-action phase where time effects are resolved                  |
| PBE               | Presence Bridge Engine — the engine powering Project ElseWinds          |

---

## How to Use This Document

- Update it when formulas, layer rules, stack choices, or architecture decisions change.
- Link implementation files or issues to the relevant section.
- All collaborating models should read this file at the start of a session.
- Treat the Development Roadmap as the default sequencing unless a strong reason appears to reorder.
- Keep commit messages clear about which model produced or reviewed the work.

---

*This document defines Project ElseWinds and the Presence Bridge Engine (PBE) that powers it. It merges the concrete C++/SDL3 starting plan and multi-model workflow with the Presence Bridge combat model, clock-and-event timing system, hybrid targeting, layered animation goals, and lightweight predictive online approach. It is the shared source of truth for scope and intent.*
