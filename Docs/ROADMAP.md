# VAELEN Roadmap

STATUS: VALIDATED for the Phase 00 status it reports (checked against the code and test
runs of 2026-09-05 on branch `claude/vaelen-master-prompt-aw7zqj`); everything from
Phase 01 onwards is PLANNED and does not exist in the repository.

World: AELVOR. Slogan: "NOTHING IS GIVEN. EVERYTHING IS INHERITED." Secondary: "HISTORY
BELONGS TO NO ONE." The player starts as an enslaved person in a huge autonomous mining
colony. No chosen one, no main quest, no canonical ending.

The master prompt is the authority for the phase list and its objectives; the objective
lines below paraphrase it in one sentence each. Work follows the protocol
PLAN -> EXPLAIN -> IMPLEMENT -> TEST -> VALIDATE -> NEXT, and every progress report shows
the BUILD STATUS block (`Docs/CONVENTIONS.md` section 14.2).

Contents

1. [Status labels](#1-status-labels)
2. [Exit criteria for a phase](#2-exit-criteria-for-a-phase)
3. [The 20 phases](#3-the-20-phases)
4. [Phase 00 - FOUNDATION: task breakdown and real status](#4-phase-00---foundation-task-breakdown-and-real-status)
5. [Phase 01 - CORE SIMULATION: task breakdown (PLANNED)](#5-phase-01---core-simulation-task-breakdown-planned)
6. [Phases 02-20: notes](#6-phases-02-20-notes)
7. [Current BUILD STATUS](#7-current-build-status)
8. [Verification record](#8-verification-record)

---

## 1. Status labels

| Label | Meaning in this roadmap |
|---|---|
| VALIDATED | Code exists, compiles warning-free with clang++ and g++, tests exist and were run and pass |
| PROTOTYPE | Code exists and works for a narrow case; API or behaviour may still change |
| INCOMPLETE | Code or deliverables exist with known missing parts, listed next to the label |
| UNVERIFIED | Code exists but cannot be compiled or run in this environment (Unreal-facing files) |
| PLANNED | Nothing exists yet |

A task is VALIDATED only if its tests were actually run (master prompt: no fake "done").

## 2. Exit criteria for a phase

A phase is closed, and may be used as a foundation by the next one, when all of the
following hold:

1. All tests are green on the CI matrix defined in `.github/workflows/kernel-ci.yml`
   and `CMakePresets.json`: Linux clang and gcc in Debug, RelWithDebInfo and
   RelWithDebInfo without assertions, clang-format, Windows MSVC Debug, macOS AppleClang
   Debug, including the `Kernel.Purity` and `Kernel.PuritySelfTest` entries.
2. Determinism tests exist and pass for every system of the phase: same seed and same
   inputs give identical results; state round-trips through save and restore; frozen
   values guard anything that feeds the save format.
3. No file in the modules of the phase carries `STATUS: INCOMPLETE`. PROTOTYPE files
   are allowed only if the closing report lists them with their limits. Engine-facing
   files may stay UNVERIFIED until an engine-backed runner exists, and the report says so.
4. The test categories required by the master prompt are present for every important
   system: unit, integration, deterministic, edge-case and long-duration (the last one
   from the first phase that has a simulation loop, Phase 01).
5. `Docs/ARCHITECTURE.md`, `Docs/CONVENTIONS.md`, `Docs/DECISIONS.md` and this file are
   updated, every architecture decision of the phase has an ADR, and the closing progress
   report shows the BUILD STATUS block with the exact commands and results.

Changing a closed phase's public API afterwards requires an ADR and, when a persisted
layout changes, a `VAELEN_SAVE_FORMAT_VERSION` bump (`Version.h`).

## 3. The 20 phases

| Phase | Name | Objective (one line) | Status |
|---|---|---|---|
| 00 | FOUNDATION | Engine-agnostic kernel skeleton with dual build, core primitives (types, ids, hashing, random streams, logging, assertions, versions), base interfaces limited to `ILogSink` and `AssertHandler` (system/archive interfaces deferred to Phase 01, section 4), test harness, purity check, CI and documentation. | VALIDATED headless (00.01-00.05); engine build UNVERIFIED |
| 01 | CORE SIMULATION | Entities, components, systems and a deterministic tick scheduler; simulation clock and calendar; event bus and event log; snapshot interfaces; deterministic replay; simulation LOD 0-4 hooks. | VALIDATED (headless, 01.01-01.08); UNVERIFIED (engine) |
| 02 | WORLD | Procedural world of AELVOR derived from the seed: regions, tiles, terrain, climate, hydrology, resource deposits. | VALIDATED (headless, 02.01-02.08); UNVERIFIED (engine) |
| 03 | HISTORY | Simulated pre-history that everything later inherits: eras, cultures, languages, religions, migrations, the historical record. | VALIDATED (headless); UNVERIFIED (engine) |
| 04 | POPULATION | Persons and families: birth, ageing, death, lineage, needs, demographics. | VALIDATED (headless, 04.01-04.08); UNVERIFIED (engine) |
| 05 | SOCIETY | Organisations, social structure, status, bondage and slavery as institutions, norms. | VALIDATED (headless, 05.01-05.08); UNVERIFIED (engine) |
| 06 | ECONOMY | Items, production, markets, prices, trade, wealth and its transmission. | VALIDATED (headless, 06.01-06.08); UNVERIFIED (engine) |
| 07 | POLITICS | Polities, laws, authority, succession, factions, diplomacy. | VALIDATED headless (07.01-07.08, phase closed); UNVERIFIED under UBT |
| 08 | MILITARY | Armies, conflicts, wars, security forces, conquest and its consequences. | CLOSED (08.01-08.08 VALIDATED headless; UNVERIFIED under UBT) |
| 09 | INFRASTRUCTURE | Buildings, settlements, routes, logistics and their decay. | CLOSED (09.01-09.08 VALIDATED headless; UNVERIFIED under UBT) |
| 10 | PLAYER | The player as one simulated person: enslaved start, body, needs, skills, relationships; player intent as commands into the simulation. | CLOSED (10.01-10.08, section 14) |
| 11 | MINING COLONY | The starting place: a huge autonomous mining colony simulated by the same systems at full detail. | CLOSED (11.01-11.08 VALIDATED headless, CI run 113 green on all nine jobs; UNVERIFIED under UBT) |
| 12 | GAMEPLAY | Interaction verbs, knowledge (documents, maps), reputation and consequences without main quest or canonical ending. | BROKEN DOWN (12.01-12.08, section 16) |
| 13 | PRESENTATION | Unreal rendering, animation and audio of the world state, strictly read-only. | CLOSED (13.01-13.09; gate PASSED 2026-09-14 at 100 fps on a T400; engine and headless kernel agree on every figure at 256) |
| 14 | UI | Interface and read-only views; command submission through the gameplay layer. | **CLOSED** 2026-09-16, all five clauses met - (e) certified by CI run 215 on 4137b08, ten jobs of ten green (14.01-14.10 - eighty-three days played at the keyboard in UE 5.6, replayed headlessly to the same four digests byte for byte, and the HUD measured at 0.52 ms of game thread over a scene that runs at about 122 fps; the breakdown is section 20) |
| 15 | STREAMING & LOD | Engine streaming coupled to the simulation's grains: what is simulated at which detail away from the player. **The row said "simulation LOD 0-4" until 15.09 found that two different things were being called LOD.** `SimLod` (Sim/System.h) is a real five-rung ladder of how OFTEN a system runs - 1, 4, 24, 720, 8640 ticks - and 15.02 moved a system down it. A REGION has two grains and not five: person by person, or counts per culture. `RegionLod::Level` is written in one place, always the same value, and levels 0, 1 and 3 have never been reachable. | **CLOSED 2026-09-21** (15.01-15.10, section 21). The planning found five defects before a line was written; the review of 15.10 found 27 more, among them that the engine host recorded a world its own replay does not reach. The gate is met on a walk a person actually lived. |
| 16 | SAVE/PERSISTENCE | **The row said "serialisation of the whole world state" until the planning measured it: that shipped in Phase 01 and works.** What is not saved is the RUN - `Run::Aelvor`'s own members - so a restored world continues identically until somebody LOOKS, and then parts company with the world it was copied from. The gap is about thirty bytes, one part in 700,000 of the image. So the phase is a save that can refuse, a load that cannot half-apply, a container around the untouched image, a verb by which a run adopts a world it did not generate, a file that cannot destroy the last good one, and a migration chain. | BROKEN DOWN (16.01-16.14, section 22; the planning found twelve defects first, among them that `SaveSnapshot` cannot fail and cannot say so in exactly the builds a player runs) |
| 17 | DEBUG TOOLS | **The row said inspectors, replay tooling, a determinism diff, statistics and a console; the panel measured the causal graph at 1.3% dense and one edge deep and the phase became the instruments that could see that.** As built: a container corpus, the event-type name table, a store that reads a directory, a walk that says how it ended, the causal census, the inspector, a harness that sees a vacuous assertion, nine doors guarded and a tenth pinned open, and a why that names its end. Section 23. | CLOSED 2026-09-24, all eleven clauses; no frozen digest moved |
| 18 | CLIMATE & SEASONS | **Owner's decision, 2026-09-24: "le froid, le chaud et tout doivent s'afficher."** Today a tile has an ANNUAL MEAN temperature that decides its biome at generation and is never read again; seasons exist in the clock and are consumed by nothing but generation and the snapshot; a person's only need is hunger. This phase gives the world a CURRENT temperature (tile × season), a warmth need beside hunger, a winter that weighs on stores and mortality, a harvest that depends on the climate, and the figures in the view leaves so the HUD can draw them. Kernel work: it moves every frozen digest and lands with its own re-freeze. Section 24. **Broken down in section 25 (2026-09-24): ten tasks, a twelve-clause gate, ADR-0151 to ADR-0154; the temperature is a FUNCTION not a layer, the winter has a calendar not an omen, the chill is its own component declared only in a climate world, and the re-freeze is ONE commit whose footprint a classified census predicts - after that census has shown Phase 17's clause (i) grep blind to `0x…ull`.** | CLOSED headless 2026-09-25 (section 25): eleven clauses met, (c) not met as written (the gates were run at the flip, not at every commit); the climate is the default world since 18.10; the actors UNVERIFIED (engine) |
| 19 | WORLD IN 3D | **Owner's decision, 2026-09-24: "un RPG médiéval en 3D, ZQSD, où l'on peut tout faire."** What exists is a MAP: regions, biomes, roads, a person and a colony drawn from the view leaves, a camera that moves region to region, at 100+ fps (Phase 13). This phase is a world one WALKS: terrain in volume from `TileGrid` and `Hydrology`, buildings from Infrastructure, persons from Population as characters, the played person moved at the keyboard, a shoulder camera, and the climate of Phase 18 visible. The procedural-mesh and controller C++ is written here and parsed against the shim; meshes, materials, animation and SEEING IT are the owner's machine, one session per task and not per phase. Section 24. | BROKEN DOWN 2026-09-25 (19.01-19.12, section 26): twelve tasks, four sittings on the owner's machine (budget six), a fourteen-clause gate, ADR-0155 to ADR-0159 proposed |
| 20 | STRESS TEST | Long-duration and large-world runs, performance budgets, determinism at scale — measured WITH Phases 18 and 19 in, not before them. 17.05 already handed it a figure: `PlayerActed` is 54% of a 16.8-million-event log in a world nobody played. | PLANNED (was 18) |
| 21 | MODDING | Data-driven definitions, mod loading, stable ids and APIs for mods. | PLANNED (was 19) |
| 22 | POLISH | Balance, content, quality, release readiness. | PLANNED (was 20) |

Planned module names per phase are listed in `Docs/ARCHITECTURE.md` section 3.2.
`IdKind` in `Ids.h` already reserves value ranges for Phases 01-12 (see ADR-0004).

## 4. Phase 00 - FOUNDATION: task breakdown and real status

Status below was established by reading the code and the tests in `Tests/Core` and by
running them (section 13). Test counts are from `VaelenCoreTests --list`. This numbering
is canonical: `Docs/STATUS.md` and commit subjects (`<phase>.<task>: ...`) use it.

Master prompt scope item "interfaces de base": Phase 00 delivers only the two interfaces
the foundation itself needs, `ILogSink` (`Log.h`) and the `AssertHandler` function
pointer (`Assert.h`). `ISystem`/`TickContext`, `IArchive`/snapshot and the command
interface are deliberately deferred to 01.03, 01.06 and Phase 10, because their shape
depends on the entity/component model that Phase 01 introduces. This scope change is
recorded here so that it stays visible.

### 00.01 Project architecture - VALIDATED (headless) / UNVERIFIED (engine)

Deliverables present:

- Unreal project: `Vaelen.uproject` (UE 5.6; modules `VaelenCore` PreDefault, `Vaelen`
  Default; plugins EnhancedInput, ModelingToolsEditorMode), `Source/Vaelen.Target.cs`,
  `Source/VaelenEditor.Target.cs`, `Source/VaelenCore/VaelenCore.Build.cs`
  (export/assert/log-floor definitions from the target configuration),
  `Source/Vaelen/Vaelen.Build.cs`, `Config/Default{Engine,Game,Editor,Input}.ini`.
- Engine bridge module `Source/Vaelen`: `FVaelenModule` installs `FVaelenLogSink`
  (kernel records to `UE_LOG`, UTF-8), the kernel assertion handler (per-site ensure
  dedupe) and aligns the kernel log floor with `LogVaelen`.
- Headless build: `/CMakeLists.txt` (options, warning set, `-fno-exceptions -fno-rtti
  -ffp-contract=off`, MSVC equivalents), `Source/VaelenCore/CMakeLists.txt` (explicit
  source list), `Tests/CMakeLists.txt`, `Tests/Core/CMakeLists.txt`, `CMakePresets.json`
  (schema 5, CMake >= 3.24; six Linux presets, macOS, Windows).
- CI: `.github/workflows/kernel-ci.yml` (Linux clang/gcc x Debug/RelWithDebInfo/
  no-asserts, clang-format 18, Windows MSVC, macOS `macos-15`; least-privilege token,
  concurrency cancellation, timeouts).
- Style and repository hygiene: `.clang-format` (reproduces the code, checked in CI),
  `.editorconfig`, `.gitattributes` (LF), `.gitignore`.
- Layering and module plan: `Docs/ARCHITECTURE.md` sections 1-4.

Verified: headless configure, build and `ctest` for all six Linux presets (section 13),
and the full GitHub CI matrix including Windows MSVC and macOS AppleClang (run 5, all
9 jobs green). Not verified: any UBT build; every engine-facing file is labelled
UNVERIFIED and has never been compiled in this repository.

### 00.02 Core primitives: ids, hash, random - VALIDATED

| Piece | Files | Tests (suite: count) |
|---|---|---|
| Fixed-width types (`long long` 64-bit aliases matching Unreal), export macro, endianness and IEEE-754 asserts, helpers | `CoreTypes.h` | CoreTypes: 1 (+ compile-time asserts); every suite indirectly |
| Versions | `Version.h`, `Version.cpp` | Version: 7 |
| Hashing (FNV-1a 64, `Mix64`, `HashCombine`, `_vhash`) | `Hash.h` | Hash: 15 |
| Random streams (xoshiro256**, SplitMix64, `Derive`/`Fork`, `Jump`, draws; zero-state sanitising; fp-contract pragmas) | `Random.h`, `Random.cpp` | Random: 29 |
| Persistent ids and allocator (never-reused serials, corrupt-state clamping, `GetTypeHash`) | `Ids.h`, `Ids.cpp` | Ids: 19 |

All headers carry `STATUS: VALIDATED (Phase 00)` with the note that integration and
long-duration tests are deferred to Phase 01. Tests include known answers against
independent reference implementations, frozen regression values for `HashCombine` and for
`Derive`/`Fork` seeds, determinism and state round trips, edge cases (full 64-bit ranges,
serial exhaustion, all-zero state, rounding at large magnitudes) and assertion paths.
Decisions: ADR-0003, ADR-0004, ADR-0007, ADR-0009.

### 00.03 Logging and assertions - VALIDATED

| Piece | Files | Tests (suite: count) |
|---|---|---|
| Categories (atomic thresholds), levels, literal-only macros, sinks (recursive lock, snapshot dispatch), compile-time floor | `Log.h`, `Log.cpp` | Log: 23 (8-thread serialisation and re-entrancy tests), LogFloor: 1 |
| `VAELEN_CHECK/CHECKF/VERIFY/ENSURE/UNREACHABLE`, pluggable handler installed as one unit, failure counter, stderr + log default handler, `std::abort` | `Assert.h`, `Assert.cpp` | Assert: 33 with assertions enabled, 23 with them disabled |

Decisions: ADR-0002, ADR-0005.

### 00.04 Test harness and purity - VALIDATED

- Harness `Tests/Harness/VaelenTest.h` (mathematically correct integer comparisons,
  negative self-test), runner `Tests/Harness/TestMain.cpp` (registry check: suite name
  must match the file, `--shuffle`, `--reverse`, zero-check warning), self-test
  `Tests/Core/Test_Harness.cpp` (Harness: 5). One CTest entry per `Test_<Suite>.cpp`
  plus `Core.Registry`, `Core.Shuffled`, `Core.Reversed`; 300 s timeouts.
- Purity checker `Tools/check_kernel_purity.py` (rules R0-R7 on headers and sources,
  exemptions, BOM/CRLF-safe, rejects symlinks, path-component module names and empty
  modules; `--self-test`: 36 checks, 0 failed), module list `Tools/kernel_modules.txt`,
  CTest entries `Kernel.Purity` (12 files, 0 violations) and `Kernel.PuritySelfTest`.

Decisions: ADR-0006, ADR-0008.

### 00.05 Foundation validation and docs - VALIDATED (headless)

Done:

- Adversarial review of the whole repository by eight independent lenses (kernel
  correctness, determinism/portability, Unreal integration, test quality, build/CI,
  documentation accuracy, master-prompt compliance, robustness/security): 189 findings,
  triaged and applied in commit `7d41751` (kernel: export macro owned by the kernel,
  Unreal-compatible 64-bit types, assertion policy from the target configuration,
  re-entrant logging, zero-state and corrupt-counter handling, fp-contract pragmas;
  harness, tests, build, CI, tools and the Unreal bridge as listed in that commit).
- `Docs/ARCHITECTURE.md`, `Docs/CONVENTIONS.md`, `Docs/DECISIONS.md` (ADR-0001 to
  ADR-0009), `Docs/STATUS.md`, `README.md` and this roadmap, refreshed against the final
  code.

Deliberately not applied (see `Docs/STATUS.md`, "Discrepancies"): `FPSemantics` in the
module rules, SHA-pinned GitHub Actions, trimming the `IdKind` placeholders.

Phase 00 against the exit criteria of section 2: (1) green on the whole CI matrix
(run 5: six Linux presets, clang-format, Windows MSVC, macOS); (2) met for Random, Ids, Hash, including
frozen derivation values; (3) met: no INCOMPLETE file exists, engine files are
UNVERIFIED; (4) unit, deterministic and edge-case present; integration and long-duration
deferred to Phase 01 and stated in every STATUS line; (5) docs present, closing report in
`Docs/STATUS.md`. Verdict: **Phase 00 VALIDATED on the headless side, UNVERIFIED on the
engine side until the first UE 5.6 build.**

## 5. Phase 01 - CORE SIMULATION: task breakdown and real status

Module `VaelenSim` (kernel) exists since 01.01; tasks 01.01-01.08 are VALIDATED
(headless). Directory
`Source/VaelenSim` with `Public/Vaelen/Sim/`, listed in `Tools/kernel_modules.txt`,
`/CMakeLists.txt`, `Vaelen.uproject` and both targets (`Docs/ARCHITECTURE.md` section 3.3,
rule 6). Tests in `Tests/Sim/Test_<Suite>.cpp` building `VaelenSimTests`. Each task ends
VALIDATED only with unit, deterministic and edge-case tests on both compilers; 01.07 and
01.08 supply the integration and long-duration categories for the whole phase. Every
design choice below that survives implementation gets an ADR (planned numbers 0010+).

### 01.01 Entity handles and registry - VALIDATED (headless)

- Delivered: `EntityHandle` (64-bit: 32-bit generation, 32-bit slot index; null is
  value 0, live generations start at 1) and `EntityRegistry` (`Create(PersistentId)`,
  `Create(IdAllocator&, IdKind)`, `Destroy`, `IsAlive`, `GetId`, `Find`, `ForEachAlive`
  in slot order, `GetState`/`SetState` with full consistency validation, `Clear`).
  Slots are recycled through a LIFO free list; a slot whose generation reaches
  `MaxGeneration` is retired. The `PersistentId` lookup is an `unordered_map` used for
  lookups only. Module `VaelenSim` with its own `VAELEN_SIM_API`, listed in
  `Tools/kernel_modules.txt`, `/CMakeLists.txt`, `Vaelen.uproject` and both targets.
- Tests (`Tests/Sim`): EntityHandle 3, EntityRegistry 13: dense allocation, LIFO reuse
  with generation bump, stale/null/out-of-range handles, slot-order iteration,
  determinism across instances, state round trip, rejection of inconsistent states,
  retirement at the last generation, one million create/destroy cycles, assertion paths.
- Decision: ADR-0010. Engine side (`VaelenSim.Build.cs`, `VaelenSimModule.cpp`)
  UNVERIFIED.

### 01.02 Component storage - VALIDATED (headless)

- Delivered: `ComponentTypeRegistry` (explicit, ordered registration of trivially
  copyable types under unique names; ids are registration indices, name hashes the
  stable identity; `LayoutDigest` for snapshot compatibility), `ComponentType<T>` (typed
  id, no RTTI), `ComponentPool<T>` (sparse set: dense data + dense full handles + sparse
  index by slot; `Add/Get/TryGet/Has/Remove`, swap-with-last removal, `ForEach`, validated
  `GetState`/`SetState`; stale generations never match and are replaced with a report),
  `ComponentStore` (one pool per created type, typed lookup, `RemoveAll` in id order).
- Tests (`Tests/Sim`): ComponentType 4, ComponentPool 8, ComponentStore 3: ordered ids,
  lookup and digest, add/get/remove, swap-remove consistency, stale handles, iteration,
  state round trip and rejection, determinism across instances, one million operations
  against a live registry, misuse paths.
- Decision: ADR-0011. Dense order is a function of the operation sequence, not slot
  order; systems needing a canonical order iterate the registry or sort by id.

### 01.03 Systems and tick scheduler - VALIDATED (headless)

- Delivered (`System.h`, `Scheduler.cpp`): `ISystem` (stable name, dependencies by
  name, `SimLod` 0-4, `Tick(TickContext&)`), `TickContext` (tick, clock, registry,
  component store, the system's own stream, event bus slot for 01.05), `LodSchedule`
  (periods 1, 4, 24, 720, 8640 ticks by default), `Scheduler` (`Add/Remove/Build/
  RunTick`): Kahn's algorithm with a name-hash tie-break, so the execution order is a
  pure function of the set of systems; unknown dependencies, cycles (self included),
  duplicate names and invalid LOD schedules are reported and refuse to run. Each system
  receives `WorldStream.Derive(name).Fork(tick)` every tick: its draws depend on the
  world seed, its own name and the tick only. `RunTick` advances the clock.
- Tests (`Tests/Sim/Test_Scheduler.cpp`, 8): order independent of registration order,
  hash-ordered independent systems, error reporting, LOD tick counts over two years,
  stream independence from other systems and equality with the documented derivation,
  dependency-ordered execution log, identical evolution of two worlds with the same seed
  (and divergence with another), misuse paths.
- Decision: ADR-0012.

### 01.04 Simulation clock and calendar - VALIDATED (headless)

- Delivered (`SimClock.h`, header-only, constexpr): `SimTick` (`uint64`),
  `CalendarRules` (data: ticks per hour, hours per day, days per month, months per year,
  months per season; defaults 1/24/30/12/3, i.e. a 360-day AELVOR year of four seasons),
  `Calendar::ToDate/ToTick` (pure inverses over the whole `uint64` range), `SimClock`
  (`Now`, `Advance` by exactly one tick, `Restore` for snapshots, `Date`).
- Tests (`Tests/Sim/Test_SimClock.cpp`, 4): boundaries (last tick of a year, first of
  the next, season edges), round trips on samples up to `MaxTick` and exhaustively over
  two years, custom rules and validation, clock advance/restore, constexpr evaluation.
- Decision: ADR-0013. Irregular calendars (leap days) remain a data decision for Phase
  02/03; `CalendarRules` is the extension point.

### 01.05 Event bus and event log - VALIDATED (headless)

- Delivered: `Event` (`Event.h`: 112-byte plain record with id of kind Event, tick,
  type hash, cause id, subject id and up to 64 payload bytes; every byte defined, so
  events hash and serialise as raw bytes; `EventType<T>` / `MakeEventType`), `EventLog`
  (`EventBus.h/.cpp`: append-only, running digest, byte image with count and digest,
  corruption rejected, `CountCausedBy`), `EventBus` (publish at a tick with subject and
  cause, next-tick delivery in publish order, listeners per type ordered by listener
  name hash, events published during dispatch deferred to the next tick, ids from the
  world allocator, every publication logged). `Scheduler::RunTick` dispatches the
  pending events before running the systems of a tick.
- Tests (`Tests/Sim`, 10): payload round trip and zero-filled bytes, hash coverage,
  append-only digest (order-sensitive), byte round trip and corruption detection,
  next-tick delivery order across ticks, type filtering and listener order independent
  of subscription order, deferral during dispatch with causal link, no subscribers /
  empty payload, scheduler integration with a birth -> death causal chain and equal
  digests for two identical worlds, misuse paths.
- Decision: ADR-0014.

### 01.06 Persistence interfaces and snapshot - VALIDATED (headless)

- Delivered: `World` (`World.h/.cpp`: owns every state block - id allocator, root
  random stream, clock, entity registry, component store, pending events, event log -
  and references the code that acts on it: type registrations, systems, listeners;
  `Build`, `Tick`, `TickMany`, `CreateEntity`, `DestroyEntity`), `IArchive` with
  `MemoryWriter` / `MemoryReader` (`Archive.h/.cpp`: one symmetric `Serialize` per type,
  no exceptions, a read past the end sets a sticky error and zero-fills, vector counts
  bounded), `SaveSnapshot` / `LoadSnapshot` / `ComputeStateDigest` (`Snapshot.h/.cpp`:
  header with magic, `VAELEN_SAVE_FORMAT_VERSION`, component layout digest and seed;
  clock, root stream, 256 id counters, entity slots written field by field, pools in
  type-id order with type id, name hash and element size, pending events, event log;
  FNV-1a trailer digest checked before any state changes; every rejection is an explicit
  `SnapshotResult`). The plain-data rule (`PlainData.h`): component and payload types
  must have a unique object representation (no padding), proven by the compiler for
  integer types and declared through `PlainDataTraits<T>` for floating-point members.
  `IComponentPool::Serialize` / `ElementSize` and `EventBus::GetPending` / `SetPending`
  expose the remaining state.
- Not in this task: the streams derived per system per tick are recomputed from the
  root seed and the tick (ADR-0012), so only the root stream state is saved; on-disk
  files, compression and migration between format versions come in Phase 16.
- Tests (`Tests/Sim`, 15): archive scalar/vector round trip, bounds error with
  zero-fill and sticky failure, count limit, empty writes; world build/tick/lifecycle,
  identical worlds give identical state digests (seed, entity count and tick each
  change it), tick before build reported; snapshot round trip of every block (including
  a destroyed entity and undelivered events), restored world continues exactly like the
  uninterrupted run (state digest, log digest and count after 300 ticks), byte-identical
  images for identical worlds, empty world, wrong version, bad magic, truncation before
  and inside the body, flipped bytes at five offsets, trailing bytes, different seed,
  different component layout, missing pool, 50 000-entity world.
- Decision: ADR-0015.

### 01.07 Deterministic replay test - VALIDATED (headless)

- Delivered: `Tests/Sim/Test_Replay.cpp`, the phase's deterministic and integration
  gate. A replay world with three systems at three LOD levels (Population every tick,
  Harvest daily with a famine path, Migration monthly founding and abandoning
  settlements, so entities are created and destroyed mid-run), a listener that turns
  every famine into a decree next tick (causal chain through the bus), and a recorded
  external input stream (found / raid / decree at given ticks, generated from a script
  seed). The reference run is 2000 ticks (83 days, so daily and monthly systems both
  fire many times).
- Tests (5): seed + inputs replayed in a fresh world give the identical event log
  (event by event), state digest and snapshot image; checkpoint at ticks 0, 1, 37, 720,
  721 and 1999, restore into a fresh world, run to 2000: state and log digests equal
  the uninterrupted run; eight chained generations of restore (every 250 ticks, each
  from the previous checkpoint) equal the uninterrupted run; any change (seed, tick
  count, one input value, one input tick, one dropped input) diverges in state and log;
  frozen reference values (state `dbb98f0004e8cd91`, log `2c1e775e47e45051`, 11 229
  events, 199 live entities) that every compiler and platform in CI must reproduce -
  clang 18 and gcc 13 do; Windows MSVC and macOS AppleClang are checked by the GitHub
  workflow on every push.
- Decision: the cross-compiler comparison is done with frozen constants inside the test
  rather than a CTest script diffing two binaries: it also covers MSVC and AppleClang,
  which never share a build directory with the Linux compilers, and a change of the
  simulation's observable behaviour becomes a deliberate edit of the constants.
- Rule confirmed by this task (ADR-0015 rule 6): systems hold no state of their own;
  the first version of the snapshot test kept a "born" list inside a system and could
  not continue identically after a restore.

### 01.08 Abstract mini-world end-to-end test - VALIDATED (headless)

- Delivered: `Tests/Sim/Test_MiniWorld.cpp`, the phase's long-duration gate. Four
  systems at four LOD levels (Demography every tick with capacity-driven deaths,
  Stockpile every 4 ticks, Omens monthly - random omen events, founding and abandoning
  villages, bounded by a land capacity of 40 villages -, Years yearly) and an Annals
  listener whose tallies live in a `Tally` component on a chronicle entity, so the
  listener's effects are world state. 100 000 ticks (11 years, 208 days) from seed
  `0x41454c564f52`.
- Tests (4): the long run holds every invariant at each of 100 checkpoints (village and
  stock pools in step, alive entities = villages + chronicle, no component on a dead
  entity, population ledger initial + births = alive + deaths, new-year tally = year
  boundaries passed, log grows monotonically with a moving digest, calendar date agrees
  with the tick, registry state re-validates) and logs the baseline; every 10 000 ticks a
  snapshot restored into a fresh world is byte-identical and, 700 ticks later, both
  worlds still share state and log digests (10 replays); the LOD systems fire exactly
  100 000 / 25 000 / 139 / 12 times and every NewYear sits on a year boundary; the frozen
  end state (state `0b6f6e9bd5887d35`, log `60cd10a389895804`, 305 027 events, 41
  entities) is reproduced by clang and gcc, and by MSVC and AppleClang in CI.
- Baseline (logged, not asserted): clang debug 255 k ticks/s, clang release 739 k
  ticks/s, gcc release without assertions 790 k ticks/s; snapshot of 34 MB (mostly the
  event log) in about 0.1 s. The event log is the dominant memory cost of long runs;
  Phase 16 decides on compaction and on-disk paging.
- Lesson: the first version had no land capacity and grew exponentially until the
  process was killed; every long-running system needs an explicit bound derived from
  state.
- Exit: VALIDATED; Phase 01 closed against section 2 (record in `Docs/STATUS.md`).

Phase 01 against the exit criteria of section 2: (1) green on the whole CI matrix for
01.06 and 01.07 (runs 13, 14), 01.08 checked by its own run; (2) determinism tests for
every system, snapshot round trips, frozen replay and mini-world values; (3) no
INCOMPLETE file, engine files UNVERIFIED; (4) unit, integration, deterministic, edge-case
and long-duration categories present; (5) ADR-0010 to ADR-0015, docs updated. Verdict:
**Phase 01 VALIDATED on the headless side, UNVERIFIED on the engine side until the first
UE 5.6 build.**

## 6. Phase 02 - WORLD: task breakdown and real status

Goal: the world of AELVOR derived from the seed alone - grid, terrain, climate,
hydrology, regions, resource deposits - as simulation state that the Phase 01 kernel
snapshots, replays and hashes like everything else. No content authoring, no rendering:
inspection happens through an ASCII map export and through numbers.

Decisions taken up front (each becomes an ADR when its task closes; the decision rule of
the master prompt applies: robust, then simple, then performant, then evolvable, then
deterministic, and every one of these was checked against determinism first):

- Integer arithmetic only in world generation. Noise, interpolation, slopes and flow use
  fixed-point (`int64`, Q32.32) and hash-based gradients; no `<cmath>`. Floating-point
  results are bit-stable inside one toolchain (ADR-0009) but `sin`, `exp` and friends
  differ between libm implementations, and the world must hash identically on clang,
  gcc, MSVC and AppleClang like the Phase 01 frozen values do.
- Tiles are not entities. A square grid of dense typed layers (`TileLayer<T>`, row-major,
  one value per tile) is a new state block of the `World`, serialised as its own snapshot
  section (`VAELEN_SAVE_FORMAT_VERSION` 1 -> 2). Regions, rivers, lakes and deposits are
  entities with components: there are thousands of them, not millions.
- Generation is a pipeline of stages, each a pure function of the seed, the
  `WorldGenConfig` and the previous stages, each with its own derived stream
  (`Root.Derive("elevation")`...) and its own frozen digest, so a change in one stage
  is localised to that stage and everything after it.
- Three reference sizes: 64x64 (unit tests), 256x256 (integration, frozen hashes),
  1024x1024 (the AELVOR default; long-duration and performance baseline).

### 02.01 Grid, tile layers, world-gen config and snapshot section - VALIDATED (headless)

- Delivered: `TileGrid.h` (`TileCoord`, `WorldGrid` up to 4096 x 4096 with row-major
  indexing, exact inverses, fixed neighbour order N, NE, E, SE, S, SW, W, NW clipped at
  the border, 4 or 8 neighbours; `TileLayer<T>` dense plain-data values, name-seeded
  digest, raw serialisation bounded by the maximum grid), `WorldMap.h/.cpp`
  (`WorldGenConfig` plain data with width, height, sea level and reserved stage
  parameters; layers declared by setup code under unique names and addressed by
  `TileLayerId<T>`, layout digest of the declared set, `Reset` adopting a config and
  zero-filling every layer, state digest, symmetric snapshot section), `World::Map()`,
  save format 2 (the header's layout digest now combines component and layer layouts).
  Misuse (duplicate name, invalid config, wrong element size, unknown id, out-of-range
  tile) is reported and answered with a scratch value, never a crash.
- Tests (10): index/coord inverses and bounds; neighbour order, clipping, 1x1 grid;
  layer reset, fill, hash, round trip, name-sensitive digest, truncation; misuse paths
  with capture counts; typed layer access and late-added layers; layout and state
  digests; snapshot section round trip through `World` with byte-identical re-save and
  layout mismatch on a different layer set; unset map round trip; a format-1 image
  refused with the target untouched; a 1024 x 1024 map (11 MB) round trip.
- Consequence: the frozen state digests of the replay and mini-world references were
  refrozen for format 2 (their log digests are unchanged, which proves the simulation
  itself did not move).
- Decision: ADR-0016.

### 02.02 Fixed-point math and deterministic noise - VALIDATED (headless)

- Delivered: `FixedPoint.h` (`Fix64`, Q32.32 in a signed 64-bit raw: constexpr
  FromInt/FromRatio/FromRaw, add/sub/neg wrapping on unsigned arithmetic (never
  undefined), Mul through a portable 64 x 64 -> 128 multiply in 32-bit halves rounding
  towards -inf, Div by 128-bit long division truncating towards zero with a saturating
  zero divisor, digit-by-digit Sqrt exact for perfect squares, Floor/Fraction/
  FloorToInt, Abs/Min/Max/Clamp/Lerp/SmoothStep, shifts, integer scaling, `_fx`
  literal), `Noise.h/.cpp` (SplitMix-style `LatticeHash(seed, x, y)`, `LatticeValue`
  in [-1, 1), `Value2D` bilinear with SmoothStep weights, `Gradient2D` with eight
  integer gradients and zero on the lattice, `Fractal2D` with per-octave derived seeds
  normalised to the base range, `Warped2D` domain warp from two derived seeds). No
  `<cmath>`, no floating point anywhere in these files.
- Tests (9): compile-time exactness of constants, ratios, zero divisors, square roots,
  smoothstep, lerp, floors and wrapping; Mul against a double reference at 1 ulp over
  200 000 pairs plus a full-precision product checked against Python big integers;
  Div at 2 ulp over 100 000 pairs plus exact fractions and sign rules; Sqrt as the
  floor of the exact root (100 000 random values, 2 000 perfect squares, sqrt 2 and
  sqrt of Max against exact references); helpers and wrap cases; value noise equal to
  lattice values on the lattice and inside the corner range between them; gradient
  noise zero on the lattice, bounded and spread; continuity along a line; fractal
  statistics over 65 536 samples (mean, standard deviation, range), seed and
  parameter sensitivity, warp bounded and identity at zero strength; frozen values for
  the hash, value, gradient, fractal and warped noise at a fixed point plus a 128 x 128
  field digest, reproduced by clang and gcc and checked on MSVC and AppleClang by CI.
- Lesson: at exact cell centres gradient noise takes quantised values that two seeds
  can share; sensitivity tests sample away from cell centres.
- Decision: ADR-0017.

### 02.03 Elevation and coastline - VALIDATED (headless)

- Delivered: `WorldGen.h/.cpp` - `WorldLayers::Declare` (elevation Fix64, terrain
  flags, slope), `ParamIndex` names into the 32-slot parameter block that replaced the
  reserved words of `WorldGenConfig` (save format 3), `ElevationParams::Resolve` with
  defaults where the config says zero, `GenerateElevation` (stage seeds derived from the
  world seed and the stage name; a warped continental mask at 3 lattice cells across the
  map plus a bias, an edge falloff that drops the mask to deep sea along the border, a
  6-octave relief and cubed ridge noise that rises only where the continent is solid),
  `ClassifyTerrain` (land above the sea level, coast and shore from the 4-neighbours,
  border, slope as the max |dz| over the 8 neighbours), `MeasureElevation` (land and
  sea tiles, coast tiles, border land, landmasses by 4-connected flood fill in scan
  order, extremes), `LayerDigest`, `ExportAscii` (downsampled 2:1 cells, six glyphs).
  A `Fix64::Div` fast path (dividend below 2^32) with the same result.
- Tests (6): the AELVOR seed at 256 has 39.4 % land, a largest landmass holding 98.4 %
  of the land, no land on the border, 1607 coast tiles, mountains above 1500 and sea
  below -1000, slopes below 1500, and passes every invariant (flags versus elevation,
  coast versus neighbours, border, slope recomputed); seeds change the world and the
  same seed repeats it; continent bias adds land, a higher sea level drowns land
  without touching the elevation layer; a 96 x 40 map; snapshot round trip and
  regeneration in the restored world; misuse before Reset; frozen digests at 64 and
  256 for elevation and terrain reproduced by clang and gcc (MSVC and AppleClang by
  CI); the 1024 x 1024 baseline (6.7 s debug, 0.74 s release).
- Lesson: the log line is capped at 2048 bytes; the 64 x 32 ASCII picture is logged
  in four slices.
- Decision: ADR-0018.

### 02.04 Climate and biomes - VALIDATED (headless)

- Delivered (in `WorldGen.h/.cpp`): four new layers (sea distance uint16, temperature,
  moisture, biome), `ClimateParams` with eight parameter slots, `LatitudeOfRow` (exact
  -1 / 0 / +1), `PrevailingWind` (easterlies under 1/3, westerlies to 2/3, polar
  easterlies), `SeasonalOffset` (spring, summer, autumn, winter; amplitude 4 + 16 |lat|),
  `ClassifyBiome` (Ocean; Alpine above 2500; Ice, Tundra, Boreal forest / Cold steppe,
  Temperate forest / Grassland / Scrubland, Tropical forest / Savanna / Desert by
  temperature and moisture thresholds), `GenerateClimate` (multi-source BFS sea
  distance in scan order; temperature = latitude band - lapse per 1000 units of
  altitude + local noise; moisture from a humidity parcel advected along the row by
  the prevailing wind that rains a base fraction per tile - one over the decay
  distance, expressed as a fraction of the map width so the model does not depend on
  the resolution - plus an orographic share of any climb, recovers over sea, blended
  with a rational sea-proximity term and local noise), `MeasureClimate`,
  `ExportBiomeAscii`.
- Tests (6): exact latitudes, wind bands and their edges, seasonal offsets, every
  biome reachable through the table, names and glyphs; the AELVOR map at 256 (sea
  tiles are Ocean with distance 0, land never Ocean, moisture in [0, 1], temperature
  never above its band plus the noise amplitude, Alpine iff above 2500, equator rows
  20 degrees warmer than polar rows, at least 7 distinct land biomes - 10 measured -,
  sea distance and moisture in plausible bands, the biome map logged in slices); a
  synthetic 64 x 9 ridge map proving the rain shadow (ridge wetter than windward,
  leeward and far leeward drier, never zero, decay with distance, exact sea distances);
  seed and warm-parameter sensitivity with the elevation layer untouched and misuse
  before Reset; snapshot round trip of all seven layers; frozen digests at 256 for
  temperature, moisture and biome reproduced by clang and gcc (MSVC and AppleClang by
  CI).
- Lesson: the first moisture model lost a fixed 1/12 per tile and turned the interior
  into desert (mean land moisture 0.15); a decay defined per fraction of the map width
  plus a sea-proximity share gives 0.45 and every biome family at 256.
- Decision: ADR-0019.

### 02.05 Hydrology - VALIDATED (headless)

- Delivered: `Hydrology.h/.cpp` - `WorldTypes::Declare` (River and Lake component
  types and pools), `HydroLayers::Declare` (filled elevation, flow direction,
  accumulation, river index, lake index), `RiverInfo` / `LakeInfo` plain-data
  components, `IdKind::Lake`, `GenerateHydrology` (priority flood + epsilon from every
  sea tile with ties broken by index; D8 steepest descent on the filled surface with
  the diagonal drop scaled by 181/256 and ties kept in the fixed neighbour order;
  accumulation in decreasing filled order; basins as 4-connected raised components
  where a basin shallower than `LakeMinDepth` or smaller than `LakeMinTiles` is filled
  with sediment - its elevation rises to the water surface and becomes a plain - and a
  deeper one becomes a lake entity with surface, tiles and outlet; `ClassifyTerrain`
  rerun; rivers as tiles above `RiverThreshold` outside lakes, traced from their
  sources in scan order to the sea, a lake or an existing river, dropped below
  `MinRiverLength`, one entity each), `MeasureHydrology`, `StepsToSea`,
  `ExportHydroAscii`. The stage runs after elevation and before climate.
- Tests (5): a synthetic cone with a carved pit (one lake of nine tiles with an outlet,
  every pit tile reaches the sea, the summit has accumulation 1, a rerun replaces the
  entities); the AELVOR map at 256 (every land tile drains to the sea - all of them,
  not a sample -, flow descends, accumulation grows downstream, the total flow into
  the sea equals the land count, lake tiles are raised and never river tiles, entities
  agree with the index layers, 40 rivers with the longest at 46 tiles, 22 lakes under
  4 % of the map, the river map logged); determinism across worlds including the
  entities, snapshot round trip of twelve layers, a lower threshold gives more river
  tiles, misuse before Reset; frozen digests for flow, accumulation and river index
  plus the river and lake counts; the 1024 x 1024 baseline (1.5 s debug, 0.36 s
  release).
- Lesson: pure filling turned every fractal pit into a lake (375 lakes, rivers cut to
  ten tiles); the basin-depth rule keeps only real lakes and lets rivers cross the
  filled plains.
- Decision: ADR-0020.

### 02.06 Regions - VALIDATED (headless)

- Delivered: `Regions.h/.cpp` - `RegionInfo` component (tiles, seed, centroid, coast,
  river and lake tiles, dominant biome, mean elevation), `RegionTypes` / `RegionLayers`
  declared by setup code, four parameter slots (seed spacing as a fraction of the
  width, size floor, slope and river costs), `GenerateRegions` (seeds on a jittered
  lattice - the land tile nearest to the jittered cell centre, scan order on ties -
  plus one seed per landmass left without; multi-source least-cost growth over the 4
  neighbours with cost 1 + slope cost per 1000 units of climb + river cost, ties by
  index, so ridges and rivers become borders; regions below the floor merge into the
  neighbour with the longest shared border, smallest first, islands below the floor
  kept; indices compacted in seed order; one entity per region), `BuildRegionGraph`
  (derived, sorted neighbour lists with shared 4-edge counts, never stored),
  `MeasureRegions`, `ExportRegionAscii`.
- Tests (5): the AELVOR map at 256 (exact cover of the land, every region contiguous
  from its seed, seed and centroid inside, dominant biome never Ocean, regions below
  the floor have no neighbours, adjacency and shared borders symmetric, no self
  adjacency, 126 regions with at most 8 neighbours, the region map logged); a
  two-island synthetic map where no region straddles the channel and the graph has no
  edge between islands; determinism across worlds including the entities, snapshot
  round trip of thirteen layers, wider spacing gives fewer regions, a rerun replaces
  the entities, misuse before Reset; frozen digest and count at 256; the 1024 x 1024
  baseline (2.2 s debug, 0.35 s release).
- Decision: ADR-0021.

### 02.07 Resource deposits - VALIDATED (headless)

- Delivered: `Deposits.h/.cpp` - `ResourceKind` (Stone, Timber, Clay, FertileSoil, Salt,
  IronOre, CopperOre, Gold) with names, `DepositInfo` component (tile, kind, tier 1-3,
  richness 1-1000, region), `DepositTypes` / `DepositLayers`, two parameter slots
  (density, spacing), `DepositSuitability` (public, pure: timber on forests, clay on
  wet lowland, fertile soil on arable lowland doubled by water, salt on hot dry coasts
  or desert flats, stone on slopes and uplands away from rivers, iron and copper by
  altitude with biome factors, gold above 1400 units and richer on mountain rivers),
  `GenerateDeposits` (per tile and kind a hashed draw against base chance times
  suitability times density; one deposit per kind per spacing cell keeps the best
  draw; materialised in tile order with one deposit per tile; richness seven tenths
  from suitability; the base tier of the kind raised for the richest draws; one entity
  per deposit tagged with its region), `MeasureDeposits`.
- Tests (5): every rule of the suitability table checked explicitly; the AELVOR map at
  256 (every deposit on land where its rule allows it, layer and entities agree, fields
  in range, region matches, every kind present, 1 % to 12.5 % of the land, tiers
  strictly rarer upwards, gold rarer than stone, most regions hold something - 1364
  deposits, 99 of 126 regions); determinism across worlds, snapshot round trip of
  fourteen layers, lower density and wider spacing give fewer deposits, rerun replaces
  the entities, misuse; frozen digest and count at 256; the 1024 x 1024 baseline
  (0.6 s debug, 0.3 s release, 18 523 deposits).
- Lesson: the first richness formula saturated at 1000 and promoted every deposit a
  tier; the first slope limits left plains without clay or soil. Both are now pinned
  by the frozen counts.
- Decision: ADR-0022.

### 02.08 World-gen determinism and long-duration gate; Phase 02 close - VALIDATED (headless)

- Delivered: `WorldGenPipeline.h/.cpp` - `WorldSetup::Declare` (every Phase 02 layer
  and component type in a fixed order), `WorldGenStage`, `GenerateWorld` (Reset,
  elevation, hydrology, climate, regions, deposits, stoppable after any stage, invalid
  config or stage refused), `ReportWorld` (every stage's statistics and the entity
  count).
- Tests (4): two fresh worlds give byte-identical snapshot images and a restored world
  re-saves the same bytes and reports the same numbers, regeneration in the same world
  reproduces the layers, another seed differs; partial runs match the full run's
  elevation from hydrology onwards and leave later layers empty, a 160 x 48 map, a
  drowned world (sea level above every peak: every stage succeeds with zero entities),
  the 1 x 1 map, invalid config and stage refused; the Phase 01 kernel over a generated
  world (ticks leave the map digest unchanged, a mid-run snapshot continues
  identically); the whole-world digests frozen at 64, 256 and 1024 with the full
  baseline logged (0.1 s, 1.5 s and 25 s in debug).
- Decision: ADR-0023.

Phase 02 against the exit criteria of section 2: (1) CI matrix green for every task
(runs 18 to 24), 02.08 by its own run; (2) frozen digests per stage and for the whole
world, byte-identical regeneration, snapshot re-hash; (3) no INCOMPLETE file, engine
files UNVERIFIED; (4) unit, integration, deterministic, edge-case and long-duration
categories present; (5) ADR-0016 to ADR-0023, docs updated. Verdict: **Phase 02
VALIDATED on the headless side, UNVERIFIED on the engine side until the first UE 5.6
build.**

## 7. Phase 03 - HISTORY: task breakdown and real status

Goal: the simulated pre-history everything later inherits - eras, cultures, languages,
religions, migrations and the historical record - produced by the Phase 01 kernel
ticking over the Phase 02 world at LOD 4 (yearly and monthly systems), so that a new
game starts on a world with centuries behind it and every fact of that past is an
event in the log with a cause.

Decisions taken up front (each becomes an ADR when its task closes):

- History is simulated, not authored: cultures, languages and religions are entities
  created by systems from regions and events; nothing is named or placed by hand.
  Names come from a deterministic phonology per language (03.03), never from lists.
- Coarse population per region (integer counts by culture), not persons: persons and
  families are Phase 04. Migration, growth and collapse move counts between regions
  along the region graph.
- The historical record is the event log plus a chronicle of `Record` entities that
  summarise events per era and region; both are queryable by cause chain ("why").
- Frozen digests per era of the reference history at 256 so any change to a system is
  deliberate.

### 03.01 Eras, the era calendar and the historical record - VALIDATED (headless)

- Delivered: `History.h/.cpp` - `EraInfo` (index, trigger founding / span / requested,
  start, end, cause event), `RecordInfo` (event, tick, type, subject, era, region),
  `HistoryState` singleton component (pending request and its cause, open era, counts),
  `HistoryTypes::Declare`, `InitializeHistory` (creates the history entity once, on a
  fresh world only), `EraSystem` (LOD World: founds the first era, closes the open one at
  its span or when a request is pending and opens the next, publishing EraClosed and
  EraOpened with the era as subject and the request's event as cause),
  `EraSystem::RequestEra` (first cause wins until the yearly tick), `Chronicle`
  listener (one Record entity per event of every subscribed type, era at the event's
  tick, region when the subject is a region entity), queries `EraAt`, `FindEvent`
  (binary search on monotonic ids), `CauseChain` (root-cause walk, guarded against
  links that cannot precede their effect), `EventsInEra`, `EventsAbout`;
  `IdKind::Era`. Era and record ids use kinds Era and Document.
- Tests (3): 260 simulated years over a generated 32 x 32 world with an omen system
  and a collapse listener (eras contiguous from tick 0 without gap or overlap, exactly
  one open, the founding era first, 52 requested eras each with a resolving two-link
  cause chain collapse <- omen, the first requested era opening at the yearly tick after
  the request; span eras exactly every 30 years without a cause in a world without
  collapses); the chronicle (one record per chronicled event, fields equal to the
  event, era equal to `EraAt`, regions only on collapses, the state's record count,
  era and subject queries, unknown ids); determinism across two worlds, a pending
  request surviving a snapshot taken three ticks before the yearly tick and the
  restored world continuing identically for twenty years, double initialisation
  refused, ticking without history reported and harmless.
- Decision: ADR-0024.

### 03.02 Cultures and coarse population - VALIDATED (headless)

- Delivered: `Population.h/.cpp` - `CultureInfo` (index, home region, parent, generation,
  founding tick, identity hash), `RegionPopulation` (six culture slots with counts, total,
  capacity, majority, years settled; exact bookkeeping helpers), `PopulationTypes::Declare`,
  `PopulationRules` (public rule table: seeds, capacity per biome tile, per river tile and
  per fertile deposit, growth and decline per mille, migration threshold, share and
  minimum wave, assimilation share, split distance and years), `SeedCultures` (the
  highest-capacity mutually non-adjacent regions, one CultureFounded and one caused
  RegionSettled each), `PopulationSystem` (LOD World, yearly: logistic growth bounded by
  capacity, decline above it, assimilation of minorities below the share, abandonment,
  splits), `MigrationSystem` (LOD Statistic, monthly: a majority above the crowding
  threshold sends a share to the least crowded neighbour along the region graph, decided
  on start-of-tick state in region order; RegionSettled caused by the wave when the
  destination was empty; people stay when no slot is free), events CultureFounded,
  CultureSplit, RegionSettled, RegionAbandoned, MigrationWave, `MeasurePopulation`,
  `ExportCultureAscii`.
- Split rule: a region settled for `SplitYears` whose majority's home lies at least
  `SplitDistance` away in the region graph splits together with its connected far
  component of the same culture; the block joins the nearest sibling culture (same
  parent) whose home is closer than `SplitDistance`, otherwise founds a culture whose
  home is the block's lowest region. Culture homes of one lineage therefore stay at
  least `SplitDistance` apart, which bounds the number of cultures by the graph.
- Tests (5): exact bookkeeping (slots, totals, majority, overflow refused); seeding on
  AELVOR 128 (four non-adjacent homes, events, second seeding refused); 500 years at 128
  with invariants each century (counts consistent, people within capacity plus a wave,
  no collapse without a cause), the continent fills up, splits happened and equal
  cultures minus seeds, more than a hundred waves, migration alone conserves people,
  ASCII map by culture; two worlds identical and a snapshot at year 60 continuing
  identically, a drowned world stays empty; frozen 500 years at 128: state
  `f2afaa068c0f717d`, 47 587 people, 18 cultures.
- Decision: ADR-0025.

### 03.03 Languages and naming - VALIDATED (headless)

- Delivered: `Naming.h/.cpp` - `Phonology` (bit inventories over fixed onset, coda and
  vowel tables, syllable-shape weights, syllable range; 20 bytes), `LanguageInfo`
  (culture, parent language, generation, founding tick, identity, sounds, names given),
  `NameText` (24-byte NUL-terminated), `NameScope` (culture, language, region, river,
  lake, era, person), `NameInfo` component on the named entity (language, scope, key,
  salt, generation, text), `LanguageTypes::Declare`, `LanguageRules` (drift span, salt
  budget, river / lake / era toggles), pure functions `DerivePhonology`,
  `MutatePhonology`, `NormalisePhonology`, `IsNormalised`, `GenerateName`,
  `IsPronounceable`, `NameLength`, `NameEquals`; `LanguageSystem` (LOD World, after
  Population: founds a language per culture, a child of the parent culture's language
  after a split, drifts one sound per `DriftTicks`, then names nameless cultures,
  languages, settled regions, rivers and lakes whose source region is settled, and eras
  in the language of the largest culture; every name unique in its scope by salt
  retry); events LanguageFounded, LanguageDrifted, Named (subject = the named entity);
  queries `NameOf`, `IsNameUsed`, `MeasureNames`, `ExportNames`.
- Name construction: syllables are onset + vowel + coda drawn by a hash stream over
  (phonology, scope, key, salt); never two vowels across a boundary, a single
  consonant only after a single coda and never the same letter twice, a vowel after a
  cluster coda, no syllable repeating its predecessor, a two-syllable floor for
  un-suffixed scopes, a language-specific river / lake suffix chosen by the stem's
  last letter, stems capped at 12 letters. `IsPronounceable` (letters only, capital
  then lower case, 2-23 letters, at most three consonants or two vowels in a row) is
  asserted on every generated name.
- Tests (5): phonologies derived, normalised, deterministic and drifting by at most
  two bits or one weight, an empty phonology repaired, component sizes; 14 336 names
  over 16 phonologies and every scope all pronounceable, 3-16 letters, at least 113 of
  128 distinct per scope, salt changes 14 334 of them, two languages agree on at most 2
  of 64 keys, the invariant rejects hand-written counter-examples and hidden bytes; 500
  years on AELVOR 128 (one language per culture, parents follow splits, root
  generations 3, drift / founded / named events equal to the state, every settled
  region named with its index as key, eras named, no duplicates, sample names logged);
  two worlds identical, names surviving a snapshot byte for byte and the restored world
  continuing identically, a different seed naming differently, rules honoured (no
  drift, no river / lake / era names), a drowned world nameless; frozen 500 years at
  128: state `871cdd11bea18906`, 154 names, culture 1 "Oldegedim", region 1 "Thuthanyo".
- Decision: ADR-0026.

### 03.04 Religions - VALIDATED (headless)

- Delivered: `Religion.h/.cpp` - `Tenets` (eight axes 0-255: authority, nature,
  ancestors, war, trade, mystery, purity, tolerance), `ReligionInfo` (culture, parent,
  generation, home region, founding kind, founding tick, founding event id - never 0,
  identity, creed; 56 bytes), `RegionFaith` component on regions (four faith slots with
  believers, majority; exact bookkeeping, saturating add, zero adds take no slot),
  `FaithState` singleton (religion count, up to eight pending founding requests,
  requested and refused counters), `ReligionTypes::Declare`, `InitializeFaith` (once, on
  a fresh world), `ReligionRules` (era foundings, schisms on splits with a hashed chance,
  founding share, yearly conversion inside a region and spread to neighbours, fade share),
  `DeriveTenets`, `SchismTenets` (one or two axes moved visibly), `ReligionSystem` (LOD
  World, after Population: clamps believers to the people of each region, founds the
  pending requests in order - a schism when the region's majority faith is the parent -
  with `FoundingSharePerMille` of the region converted at once, spreads every majority
  faith inside its region and into its neighbours' unconverted, capped by the live room,
  publishes RegionConverted when a majority changes, names religions in the founding
  culture's language when `NameWith` is set), `ReligionSystem::RequestFounding(region,
  cause, kind)` for later phases (first request per region wins, null causes refused),
  `FaithListener` (MigrationWave carries believers with the wave in the source's
  proportions, never beyond the destination's people; CultureSplit requests a schism
  where a faith is held; EraOpened requests a founding in the largest culture's home
  when it has no faith), events ReligionFounded and Schism (subject the religion, cause
  the founding event), RegionConverted; `MeasureFaith`, `ExportFaithAscii`;
  `NameScope::Religion`.
- Rule: no religion without a founding event. Believers never exceed a region's people
  once the waves of the last tick are delivered (the bus dispatches at the start of the
  next tick).
- Tests (5): exact bookkeeping (ties to the lowest index, four slots, saturation,
  removals clamped), tenets derived deterministically and schisms moving one or two axes,
  component sizes; 500 years on AELVOR 128 with the invariants each century (believers
  bounded and consistent), at least three religions and one schism, most people and
  regions converted, every religion's founding event found in the log before its
  founding and of the right kind (era opening or culture split at the same region), every
  founding event caused by that event and matching the entity, conversions beyond the
  founding regions, names in the founding culture's language, faith map logged; spread
  along the graph proven by running the yearly step by hand for 40 years (a region gains
  a faith only next to a region where it was the majority; believers only where people
  live), the request queue (duplicates, null cause, overflow to eight, unsettled region
  refused at the yearly tick, no faith state), double initialisation refused; two worlds
  identical, a pending request surviving a snapshot and the restored world continuing
  identically, silent rules leaving the world faithless, zeal converting more; frozen 500
  years at 128: state `169e51de300cea9f`, 10 religions, 45 682 believers.
- Fixed after CI run 29 (Windows MSVC): `FaithListener` re-resolves the source region's
  faith after `FaithOf` may have moved the pool (a dangling pointer made the migration
  carry depend on the STL's vector growth factor: 2x on libstdc++, 1.5x on MSVC, so
  only MSVC reallocated mid-carry). The Linux digest is unchanged; CI run 30 checks MSVC.
- Decision: ADR-0027.

### 03.05 Disasters and omens - VALIDATED (headless)

- Delivered: `Disasters.h/.cpp` - `DisasterKind` (drought, flood, eruption, plague),
  `DisasterInfo` record component (kind, region, severity 1-3, tick, omen event id - never
  0, deaths, people before; 40 bytes), `RegionHazard` (derived: tiles, river tiles,
  mountain tiles, mean moisture, risk 0-1000 per kind), `DisasterState` singleton
  (counters, up to 32 pending omens), `DisasterTypes::Declare`, `InitializeDisasters`,
  `DisasterRules` (omen chance per kind at full risk, strike chance, deaths per mille by
  kind and severity, drought moisture line, river and mountain shares for full risk,
  mountain elevation, plague density, faith shaken share, founding and era severities,
  era deaths), `ComputeHazards` (one pass over the tiles: drought where the mean moisture
  is below the line, flood by river share, eruption by the share of tiles at least
  1 200 m above the sea), `PlagueRisk` (people per tile), `DisasterSystem` (LOD World,
  after Population, system stream: last year's omens strike with `StrikePerMille`,
  severity escalating with the risk, deaths per culture in proportion, a record entity,
  a DisasterStruck event caused by the omen; the majority faith loses a share of its
  believers, a severe disaster requests a faith founding where none is held and a new
  era when deadly enough; then this year's omens region by region and kind by kind as
  Omen events about the region, queued for next year), `MeasureDisasters`.
- Rule: every disaster has a place (its region) and a cause (its omen), and the
  physical kinds strike only where the world allows them.
- Tests (5): hazards derived from the world (each risk only where its cause exists, 29
  / 40 / 34 of 99 AELVOR regions at drought / flood / eruption risk, deterministic,
  plague risk by density, rules moving the lines, a drowned world without hazards);
  500 years on AELVOR 128 with per-century logs (250 disasters, every kind between 2 and
  300, both mild and severe, omens at least as many as disasters, no omen dropped, 56
  regions struck, the world surviving), every record and every DisasterStruck event
  traced to an Omen event about the same region and kind that precedes it, deaths within
  the people found, faiths founded and eras opened by disasters; rules (no omens, omens
  that never strike, a cursed world with more disasters, deaths and dropped omens, zero
  deaths per mille, double initialisation refused); two worlds identical, pending omens
  surviving a snapshot and the restored world continuing identically, another seed
  striking differently; frozen 500 years at 128: state `073bf8b246734ad8`, 250
  disasters, 4 691 deaths.
- Decision: ADR-0028.

### 03.06 Pre-history run and the starting state - VALIDATED (headless)

- Delivered: `PreHistory.h/.cpp` - `PreHistoryRules` (population, era, language,
  religion and disaster rules plus the default length, 500 years), `PreHistoryTypes`
  (every Phase 02 and 03 type set), the `PreHistory` object (constructed before
  `World::Build`: declares the types, owns and adds the six systems - Population,
  Migration, Eras, Languages, Religions, Disasters - wires the faith listener, era and
  religion naming, faith shaking and era requests, and a chronicle of era, culture,
  settlement, language, religion and disaster events), `Generate(config, years)` (fresh
  world only: generation, first cultures, history / faith / disaster state, then the
  run; refused without change when the world has history or its clock moved, when
  generation fails or when nobody can be seeded), `Run(years)`, `HasHistory`,
  `ReportPreHistory` (population, names, faiths, disasters, eras, records, events,
  entities, state and log digests), `ExportPreHistoryText` (deterministic lines),
  `TicksPerYear`.
- Tests (5): one call on AELVOR 128 (every measure populated, the six systems scheduled,
  the text deterministic and complete, a second generation refused without change, an
  invalid config and a drowned world refused without history); the AELVOR 256 reference
  run frozen per century - state `8142f69ae490df39` (100), `3ed2555f9853634f` (200), `7c3534c0220f2be8`
  (300), `48cbf2c16ab18460` (400), `445cf9df1b63ba34` (500), log `e494dd9db829f5ef` - equal whether run in one
  call or century by century, centuries distinct; a snapshot seven ticks into year 250
  restored into a fresh object (history detected, generation refused) and continued 250
  years identically in state, log and report text, agreeing with an uninterrupted run;
  rules flowing to every system (a quiet rule set gives no disaster and no faith),
  seeds and a non-square world; the 1024 baseline (500 years, timed and logged, sanity
  bounds).
- Performance, found by the 1024 baseline (123 s in debug at first): `PopulationSystem`
  rebuilt the region graph (a full-map pass) every year, and `MigrationSystem`,
  `ReligionSystem` and `DisasterSystem` hashed the whole region layer every tick to key
  their derived caches. The graph is now cached in `PopulationSystem` and the three caches
  are keyed by a hash of the generation config, which the region layer is a pure function
  of. Every frozen digest is unchanged; 256 x 500 years dropped from 9.3 s to 2.6 s and
  1024 x 500 years from 123 s to 29 s (clang debug).
- Decision: ADR-0029.

### 03.07 Queryable history - VALIDATED (headless)

- Delivered: `HistoryText.h/.cpp` - `WhyStep` (event, era, region), `NameEntity` /
  `NameRegion` (the name given in 03.03 or a deterministic fallback such as "region 12",
  "culture 3", "river 4", "entity 0"), `OriginOf` (the earliest chronicled event whose
  subject is the entity), `Why` (from an event id, or from an entity through its origin,
  the cause chain to the root with the era and region of every step), `RegionTimeline`
  (every record about a region in tick then id order), `DescribeEvent` (one line per
  event: "Year 25, age of Divik: a terrible flood struck Vushu." with type-specific
  sentences for eras, cultures, settlements, migrations, languages, faiths, schisms,
  conversions, omens, disasters and names, and a generic line for unknown types),
  `DescribeRecord`, `ExportChronicle` (all records in order, capped when asked),
  `ExportRegionChronicle`, `ExportWhy` ("because ..." lines to the root cause),
  `CheckChronicle` (records resolved, era-consistent, placed, described).
- Tests (5): every record of a 300-year run resolves to its event, agrees with `EraAt`,
  is described by a specific line, every line starts with its year, ends with a full
  stop and follows tick order, the head is capped; why-chains from every disaster (to its
  omen) and every schism (to its split), from every religion entity (origin = founding,
  root without a cause), explanation text, unknown ids explain nothing; region timelines
  partition the placed records and are ordered, the longest story logged, region 0 and
  unknown regions empty; name fallbacks deterministic (regions, entities, rivers with
  an unsettled source), cultures named as on the entity, unknown event types generic;
  the chronicle text identical across two worlds and a restored snapshot, frozen at
  `c0a39beace60c36b` (179 lines) for AELVOR 128 after 300 years, another seed telling another story.
- Decision: ADR-0030.

### 03.08 Phase 03 gate; Phase 03 close - VALIDATED (headless)

- Delivered: `Tests/Sim/Test_HistoryGate.cpp` - 2000 years on AELVOR 256 through
  `PreHistory`, every Phase 03 invariant checked every decade (population bookkeeping
  exact and within capacity, believers never above the living except where a wave of the
  last tick is still travelling, names unique per scope, one language per culture, every
  religion and every disaster traced to an event in the log, eras contiguous from tick 0
  with exactly one open), the world alive and layered after two millennia (people near
  capacity, cultures, faiths, disasters, eras, records), the chronicle still resolving
  completely; digests frozen at 1000, 1500 and 2000 years and the log at 2000; a
  snapshot at year 1000 (32 MB) restored into a fresh object, continued 1000 years to the
  same digests and re-saved byte for byte.
- Two rules tightened by the gate (both refreeze earlier digests): `FaithListener`
  rounds the carried believers up and never puts them back, so a source region's
  believers never exceed its people between yearly clamps; `DisasterSystem` takes the
  dead from the believers before shaking the faith. Religion 128: `169e51de300cea9f` (11
  religions, 45 682 believers); disasters 128: `073bf8b246734ad8`; pre-history 256 from
  year 300: `7c3534c0220f2be8`, `48cbf2c16ab18460`, `445cf9df1b63ba34`, log `e494dd9db829f5ef`. The chronicle text digest is
  unchanged.
- Decision: ADR-0031.

Phase 03 against the exit criteria of section 2: (1) CI matrix green for every task
(runs 26 to 31; run 29 red on MSVC and fixed in 03.05), 03.08 by its own run; (2)
determinism tests for every system (two worlds, snapshot mid-run, frozen digests per
task and per century of the reference run, on four compilers through CI); (3) no
INCOMPLETE file, engine files UNVERIFIED; (4) unit, integration, deterministic,
edge-case and long-duration categories present (2000 years at 256, 500 years at 1024);
(5) ADR-0024 to ADR-0031, docs updated. Verdict: **Phase 03 VALIDATED on the headless
side, UNVERIFIED on the engine side until the first UE 5.6 build.**

## 8. Phase 04 - POPULATION: task breakdown and real status

Goal: persons and families over the pre-history - birth, ageing, death, lineage, needs
and demographics - simulated by the Phase 01 kernel at LOD 0-2 where the player is and
kept as the coarse counts of Phase 03 everywhere else, so that a region can be
promoted to persons and demoted back to counts without changing what the world knows.

Decisions taken up front (each becomes an ADR when its task closes):

- Two grains of population, one truth: the region's `RegionPopulation` counts (Phase
  03) stay the aggregate; persons exist only in regions at detailed LOD and their
  numbers by culture and faith always sum to the counts. Promotion materialises persons
  from the counts deterministically (seed, region, tick); demotion folds them back.
- Persons are plain-data components on entities of kind `Person`: birth tick, sex,
  culture, language, religion, region, family, parents, state (alive, dead at tick),
  needs and traits as small integers. Names come from `NameScope::Person` (03.03).
- Life cycles are yearly at LOD 2 and monthly at LOD 0-1: ageing by band, mortality and
  fertility as per-mille tables per age band and culture, marriages inside the region
  by rules of culture and faith, inheritance of culture, language and faith from the
  parents. Every birth, death and marriage is an event with a cause where one exists
  (a disaster, a famine).
- Needs (food, health, rest) are integers that decay and refill from the region's
  capacity and events; starvation and disease deaths are caused by the Phase 03
  disasters, so persons and history stay one story.
- The chronicle records persons only when they matter (founders, victims of a
  catastrophe, heads of families); `DescribeEvent` (03.07) gains the person cases.

| Task | Content | Tests |
|---|---|---|
| 04.01 | `VaelenPopulation` module (UBT + CMake), `PersonInfo`, `PersonTypes`, deterministic materialisation of a region from its counts, demotion back, conservation | unit, deterministic, edge (empty region, six cultures), snapshot |
| 04.02 | Ageing, mortality and fertility tables, births to couples, deaths with causes, reconciliation with the region counts every year | integration over 200 years in one detailed region, bands, frozen |
| 04.03 | Families and lineage: `FamilyInfo`, parents and children, marriages by culture and faith, genealogy queries (ancestors, descendants, siblings) | unit, deterministic, edge (orphans, extinct families) |
| 04.04 | Needs and body: food, health and rest, decay and refill, famine from a drought, disease from a plague, deaths caused by the disaster's event | integration with 03.05, frozen |
| 04.05 | Traits and skills from identity and upbringing, person names, inheritance of language and faith at birth | unit, distributions in bands, frozen |
| 04.06 | LOD bridge: promotion and demotion of regions, the coarse counts as the aggregate, digests conserved across a promote / demote cycle | deterministic, long-duration (500 years alternating) |
| 04.07 | Persons in history: births, deaths and marriages that matter in the chronicle, why-queries and text lines for persons | integration with 03.07, text deterministic |
| 04.08 | Phase 04 gate: 500 years with one detailed region over the 256 pre-history, invariants every decade, frozen digests on four compilers; Phase 04 closed against section 2 | long-duration |

Every task ends with the usual report block, the docs refreshed and a commit.

### 04.01 Persons and the two grains of population - VALIDATED (headless)

- Delivered: the `VaelenPopulation` module (UBT Runtime module `PreDefault` depending on
  `VaelenCore` and `VaelenSim`; CMake static library `Vaelen::Population`; listed in
  `Tools/kernel_modules.txt`, `Vaelen.uproject` and both targets; `PopulationApi.h`
  export macro; `VaelenPopulationModule.cpp` the only Unreal-facing file) and
  `Persons.h/.cpp` - `PersonInfo` (64 bytes: index, region, culture, religion, language,
  family, mother, father, birth and death ticks, identity, sex, state), `RegionDetail`
  (on a region while it is detailed), `PersonTypes::Declare`, `MaterialiseRules` (cap
  per region, female share, oldest age, young share), `PromoteRegion` (one Person
  entity per counted person, culture by culture, faith handed out in slot order, sex and
  age from a hash stream of the world seed, the region and the tick; refused without
  change when unknown, already detailed, unsettled or above the cap), `DemoteRegion`
  (counts and believers become what the living persons say, every person of the region
  destroyed), `IsDetailed`, `CountPersons`, `IsConsistent`, `MeasureDetail` (persons,
  alive, dead, inconsistent regions, a persons digest).
- Tests (5, `Tests/Population/Test_Persons.cpp`, CTest `Population.*`): promotion of the
  busiest region of AELVOR 128 after 300 years materialises the counts exactly (persons,
  cultures, faiths, near-half sexes, a young pyramid, unique indices and identities, ids
  of kind Person, ages within the rule), refusals (again, region 0, unknown, unsettled,
  above the cap); demotion after seven deaths and a conversion by hand folds the living
  back, destroys the persons and leaves the entity count as before, a clean round trip
  changes nothing; every settled region promoted at once gives exactly the world's
  people and believers and demotes back to the same world; two worlds materialise the
  same persons, a snapshot keeps them byte for byte and continues identically, the tick
  is part of the draw, rules matter; frozen persons digest `a92da70b85f09c0f` (19 781
  persons).
- Decision: ADR-0032.

### 04.02 Ageing, mortality, fertility and the reconciliation of the grains - VALIDATED (headless)

- Delivered: `Lives.h/.cpp` - `LifeRules` (nine age bands with yearly deaths per mille:
  60 / 15 / 3 / 4 / 8 / 18 / 40 / 150 / 500 for 0-1, 1-5, 5-15, 15-30, 30-45, 45-60,
  60-75, 75-90, 90+; fertile ages 16-40, fathers 16-55, 480 births per mille per fertile
  woman at full room falling to 50 at capacity, newborn sex), events PersonBorn and
  PersonDied (subject the person; payload index, region, age, mother), `AgeYears`,
  `BandOf`, `ReconcileRegion` (the coarse counts per culture and the believers per faith
  become what the living persons say; capacity untouched), `LifeSystem` (LOD World, after
  Population: for every detailed region in index order, deaths by band, births to
  couples - a father of the mother's culture picked among the eligible men - with the
  child inheriting culture, language, faith and family, then reconciliation),
  `MeasureLives`. In `VaelenSim`: `RegionLod` (a marker with `DetailedLevel` 2),
  `ObserveLod` on `PopulationSystem`, `MigrationSystem` and `DisasterSystem` (growth,
  decline, assimilation, abandonment and splits skip detailed regions; waves neither
  leave nor reach them; disasters strike them without deaths until 04.04), `PreHistory`
  accessors `Peoples` and `Migrations`; `PersonTypes` gains the `Lod` type,
  `Declare(World&, PreHistory&)` and `Attach`; promotion adds the marker, demotion
  removes it. Opt-in, so every Phase 03 digest is unchanged.
- Balance: a detailed region settles near 80 percent of its capacity, where the coarse
  model keeps its regions too (region 26 of AELVOR 128: 1 460 people at year 300,
  1 499 at year 500, never below 1 445 nor above 1 576 for a capacity of 1 878).
- Tests (5): ages and bands; two centuries in the busiest region with the grains
  consistent every year, the oldest under 110, births and deaths present, children
  and elders, the region peopled at 70 percent or more of capacity and never above
  120, one PersonBorn per person with a mother (who has a father and a birth in the
  run) and one PersonDied per dead person, the rest of the world moving on; the coarse
  systems leaving the detailed region alone (no wave leaves or reaches it in 30 years
  while waves move elsewhere, the grains consistent) and picking it up again after
  demotion, the life system doing nothing without a detailed region; two worlds
  identical, a snapshot between yearly ticks continued identically with persons, rules
  (no births leaves only deaths, no deaths leaves only births); frozen persons digest
  `9f2615d35856a752` after 200 years (1 499 alive, 1 499 born there).
- Decision: ADR-0033.

### 04.03 Families and lineage - VALIDATED (headless)

- Delivered: `Families.h/.cpp` - `FamilyInfo` (48 bytes: culture, home region, head,
  founder, generation, founding and extinction ticks, identity; ids of kind Family),
  `FamilyTypes::Declare`, `FamilyRules` (marrying ages 18-50, 350 per mille yearly chance
  for a groom to seek a bride, age gap 15, faith matters, a groom without a family founds
  one), events PersonMarried, FamilyFounded, FamilyExtinct, `FamilySystem` (LOD World,
  after Lives: the dead release their spouses; in every detailed region grooms pick the
  n-th eligible bride in index order - unmarried, of age, same culture and faith, within
  the gap, not kin within two generations - the groom founds a family when he has none
  and the bride joins it; heads replaced by the eldest living member, families without a
  living member declared extinct, the generation depth from the founder kept), lineage
  queries `FindPerson`, `Ancestors`, `Descendants`, `Siblings`, `AreKin`,
  `FamilyMembers` (pure functions over the mother and father links, one person index
  built per query), `MeasureFamilies` (families, extinct, married, adults, in a family,
  largest, broken spouse links). `PersonInfo` gains `Spouse` in its reserved tail (still
  64 bytes); `LifeRules.SpouseRequired` (off by default, so the 04.02 digest holds) and a
  married mother's child has her husband as father and her family.
- Tests (5): after 50 years in the busiest region of AELVOR 128, most adults are married
  and every spouse link is symmetric, alive, opposite sex, same culture and faith, in the
  same family and not close kin, every family has a living head that belongs to it or is
  extinct with no member, one FamilyFounded per family and a PersonMarried per couple;
  children of married mothers carry their husband as father and their family, a
  grandchild's ancestors and the grandparent's descendants agree, siblings share a
  parent, kinship is symmetric and depth-bounded, unknown persons have no lineage,
  families reach two generations and some go extinct with one event each; widows and
  widowers are released, remarriage happens, no marriages when the chance is zero,
  mixed-faith couples when faith does not matter, nothing without the system; two
  worlds identical, a snapshot between yearly ticks restored and continued identically;
  frozen persons digest `25e9435bfb921b5b` after 200 years (542 families, 816 married).
- Decision: ADR-0034.

### 04.04 Needs and body - VALIDATED (headless)

- Delivered: `Needs.h/.cpp` - `PersonNeeds` (8 bytes: food, health, a rest slot for
  Phase 10, hungry years), `NeedTypes::Declare`, `NeedRules` (a year burns 200 food and a full ration brings
  300, so good years rebuild the stores; hunger when the stores fall under a year's 200;
  a hungry year costs 40 health plus a draw below the deficit, a fed year restores 40;
  drought cuts 300/600/900 per mille of the ration by severity; plague strikes
  150/300/500 per mille of the persons for a draw below 300/360/420; infants and elders
  from 60 take 30 percent more; a drought names the famine for three years), `DeathCause`
  (natural, famine, starvation, plague) carried in `PersonPayload::Other`, `NeedSystem`
  (LOD World, after Lives: the DisasterStruck events of the last year in detailed regions
  are read from the log - the coarse system killed nobody there since 04.02 - the ration
  is the capacity over the living cut by the droughts, every living person eats, hungers
  or recovers, a plague strikes a random share, whoever reaches zero health dies with the
  disaster's event as the cause id, then the counts are reconciled), `MeasureNeeds`
  (living with needs, hungry, weak, food and health sums, deaths by cause from the log,
  deaths with a cause id).
- Tests (6): defaults and rule sanity; the busiest region of AELVOR 128 fed for 200 years
  stays whole and peopled, everyone alive carries needs, every caused death points at an
  earlier DisasterStruck of the matching kind and region whose coarse record killed
  nobody, and caused deaths appear exactly when a drought or plague struck; a cursed
  world (drought and plague every year, full strike) gives famine and plague deaths,
  hungry years and a shrinking region with every cause checked, while immune rules give
  none; a region shrunk to a quarter of its capacity starves without a cause; nothing
  happens without a detailed region; two worlds identical, a snapshot between yearly ticks
  continued identically; frozen persons digest `0e64632a2f2ded8c` after 200 years (1497 alive,
  42 caused deaths).
- Decision: ADR-0035.

### 04.05 Traits, skills and names - VALIDATED (headless)

- Delivered: `Traits.h/.cpp` - `PersonTraits` (16 bytes: six traits vigour, wit, will,
  charm, boldness, piety; four skills farming, craft, fighting, lore; a named flag),
  `TraitTypes::Declare`, `TraitRules` (heritability 500 per mille, skills from 8 to 45,
  yearly draw below 6 scaled by the trait behind the skill, apprenticeship until 15 adds
  a parent's skill over 64, decline from 60, names on), pure `TraitsFromIdentity` (three
  bytes of a lattice draw averaged: a bell around 128), `TraitsFromParents` (the own draw
  pulled toward the parents' mean), `TraitBehind`, `TraitSystem` (LOD World, after Lives:
  traits for every person that lacks them in index order so parents come first, a name
  built by `GenerateName` in the person's language - or its culture's latest - stored as
  a NameInfo of scope Person on the person entity, then a year of skill for the living),
  `PersonName`, `MeasureTraits` (living with traits, named, trait and skill sums, extremes,
  a digest of every person's traits and skills in index order).
- Tests (5): identities give deterministic traits with a mean in 118-138 and real tails,
  heritability 0 leaves the own draw and 1000 copies the parents; after 60 years in the
  busiest region of AELVOR 128 every person has traits and a pronounceable name in its
  language, children sit far closer to their parents than to strangers; skills are zero
  before 8, rise band by band to 45 and fade past 75, never exceed their cap, apprentices
  of skilled parents know more, no names when refused; two worlds identical in state,
  traits digest and names, another seed gives other names, a snapshot between yearly
  ticks continued identically; frozen traits digest `2c2d67a504110d60` after 200 years (1499 named,
  skill sum 358884).
- Decision: ADR-0036.

### 04.06 LOD bridge - VALIDATED (headless)

- Delivered: `Lod.h/.cpp` - `LodState` (singleton component: up to 8 wanted regions in
  request order, promotions, demotions, emigrants, immigrants, refusals), `LodTypes::Declare`,
  `LodStateOf` (created on first use), `RequestDetail` / `ReleaseDetail` / `IsWanted`,
  `LodRules` (4 detailed at once, the materialise rules, crowded above 750 per mille of the
  capacity and room below 650, 200 per mille of the crowd over the line leaves a year and
  200 per mille of a crowded neighbour's crowd arrives, movers are unmarried adults of 16
  to 40), events RegionPromoted, RegionDemoted, PersonLeft and
  PersonArrived (the other region in `Other`), `LodSystem` (LOD World, after Lives: demote
  the detailed regions nobody wants, promote the wanted ones up to the limit - an empty
  region is refused and counted - then for every detailed region in index order send the
  crowd over the line to the coarse neighbour with the most room, the persons marked gone
  and the destination's counts and faith raised, and take the crowd of every crowded
  coarse neighbour as new persons of its majority culture and faith while there is room,
  then reconcile), `MeasureLod`.
- Tests (5): requests kept in order, bounded, released and compacted, one state entity;
  a promote / demote cycle without a tick conserves the counts and the faith slots
  exactly, three wanted with a limit of two detail the first two in request order with
  one event each, a release frees a place the next year, an empty region is refused;
  a shrunk region sends unmarried young adults to a neighbour (persons gone, counts
  conserved up to births and deaths) and a full neighbour sends people into a widened
  region (new persons of age with culture and language, the neighbour's counts down),
  zero shares close the border; 500 years at 64 with two of the three busiest regions detailed in
  turn every 25 years keep every invariant each decade, two worlds identical, the year
  250 snapshot continued to the same year 500; frozen persons digest `d0f481c80e1e49d8` after 200
  years of alternation at 128 (207 emigrants, 0 immigrants).
- Decision: ADR-0037.

### 04.07 Persons in history - VALIDATED (headless)

- Delivered: `PersonHistory.h/.cpp` - `PersonChronicleRules` (record foundings, extinctions,
  deaths with a cause, deaths and marriages of heads of house, the focus moving; crossings
  off; 64 records a year per region), `PersonChronicleState` (records, dropped, the running
  yearly count), `PersonChronicle` listener (`Attach` subscribes to the eight person event
  types; `OnEvent` decides what matters against the world at dispatch - a head is still on
  its family - and writes a Phase 03 `RecordInfo` with the region from the payload and the
  era at the tick, counting the history state's records), `NamePerson` ("Umamissar" or
  "person 12"), `NameFamily` ("the house of Ukro"), `DescribePersonEvent` (one sentence for
  births with the mother, deaths with their cause and age, marriages, houses founded and
  died out, crossings, the chronicle turning to or leaving a region; every other event
  through `History::DescribeEvent`), `ExportChronicleWithPersons` (the whole chronicle in
  tick order), `PersonTimeline` (born, married on either side, left, arrived, died, a
  house founded), `DeathOf`, `ExportPersonStory` (the timeline, then "because ..." lines
  from the death's cause to the root), `CheckPersonChronicle`. Emigrants of the bridge
  (04.06) are no longer destroyed: `LifeState::Gone` keeps the person in the world out of
  every count so a PersonLeft line keeps its name (`DetailStats.Gone` counts them; the
  04.06 frozen digest is unchanged because the regions they left were demoted).
- Tests (5): after 40 years in the busiest region of AELVOR 128 every person event has a
  specific line with the Phase 03 prefix, a name and its verb, every other event reads
  exactly as Phase 03 writes it, fallbacks for unknown persons and houses; in a cursed
  region with a cap of three, records plus dropped equal the events that mattered, every
  recorded death has a cause, no year of the region holds more than the cap, silent rules
  record nothing and the Phase 03 chronicle check still holds; the story of a plague death
  ends with the plague that struck, a famine death reaches the drought, a natural death
  has no why, an unknown person no story, a bride's timeline holds her marriage; two
  worlds give the same digest and text, a snapshot between yearly ticks restores the
  records and continues identically; frozen 1248 records and chronicle text `f097d2b9938ed0bc` after
  100 years.
- Decision: ADR-0038.

### 04.08 Phase 04 gate; Phase 04 close - VALIDATED (headless)

- Delivered: `Tests/Population/Test_PopulationGate.cpp` - AELVOR 256 after 300 years of
  pre-history, the busiest region requested and lived through 500 years with every Phase
  04 system (lives with births to couples, families, needs, traits and names, the bridge,
  the person chronicle); every Phase 04 invariant checked every decade: exactly the
  requested region detailed and its two grains in agreement, every living person with
  needs, traits and a name, nobody past the last band, no broken spouse link, every head
  of house alive and in its house, every caused death pointing at a disaster of its
  region, the coarse bookkeeping exact and believers never above the people of the
  detailed region, the chronicle resolving completely with every person record
  described; the region alive after five centuries (more born there than living,
  houses risen and fallen, hundreds of person records, the world's people near
  capacity); the state frozen at 250 and 500 years with the persons digest and the log;
  a snapshot at year 250 restored into a fresh object and continued to the same year
  500.
- The gate found one bug: the family system judged its heads against the person index
  built at the start of its tick, so a head who married into another house that very
  year kept the old house for a year; the index is rebuilt before the heads step. The
  04.03 frozen values hold (heads do not move persons); the 04.07 chronicle refreezes
  (1222 records, text `f77936ba24c24e68`) because a head's marriage is a record.
- Three things the gate tightened: `FamilySystem::RunAfter` lets a world with needs and
  the bridge order the family system after them, so a head killed by a plague or gone
  over the border is replaced in the same yearly tick (the gate's harness uses it; the
  earlier suites keep their order and their frozen values); the trait system names a
  person whose culture has no language yet at a later year instead of never; the
  person-history text builds one `PersonIndex` per export or check instead of scanning
  the person pool for every name (the 100-year chronicle of 04.07 was cheap, the
  500-year one with eighty thousand persons in the pool was not). The gate's CTest
  entry gets 1800 s and `Population.Shuffled` 5400 s, for the MSVC debug runner.
- Decision: ADR-0039.

Phase 04 against the exit criteria of section 2: (1) CI matrix green for every task
(runs 34 to 39), 04.08 by its own run; (2) determinism tests for every system (two
worlds, snapshot mid-run, frozen digests per task and for the gate at 250 and 500
years, on four compilers through CI); (3) no INCOMPLETE file, engine files UNVERIFIED;
(4) unit, integration, deterministic, edge-case and long-duration categories present
(500 years at 256 with a detailed region, 500 years of LOD alternation at 64); (5)
ADR-0032 to ADR-0039, docs updated. Verdict: **Phase 04 VALIDATED on the headless
side, UNVERIFIED on the engine side until the first UE 5.6 build.**

## 9. Phase 05 - SOCIETY: task breakdown and real status

Goal: the society of AELVOR above the persons and below the polities - organisations
that persons found, join and leave, the standing of persons and houses, the norms of a
culture that parametrise how persons marry, inherit and hold others, and bondage and
slavery as institutions with entries, exits and counts - simulated at the person grain
in detailed regions and as shares of the coarse counts everywhere else, so that a
region can be promoted and demoted without losing its social shape.

Decisions taken up front (each becomes an ADR when its task closes):

- Organisations are entities of kind `Organization` (councils, temples, guilds, warbands,
  clans) with a seat region, a kind, a head, members by person index in detailed regions
  and a member count in coarse ones; founded from a region's persons by rules of the
  culture's norms and of the traits and skills of the founders (04.05).
- Standing is computed, not stored as truth: a person's rank derives yearly from its
  house (04.03), age, traits, skills and offices; the elite of a region is the top of
  that order. What is stored is what the world decided (offices held, honours given).
- Norms are a per-culture table (`NormSet`) read by the Phase 04 systems through their
  rules: marrying ages and kin depth, descent (patrilineal, matrilineal), faith
  tolerance, mobility, the bondage institutions allowed; they drift with events.
- Bondage and slavery are states on persons (`BondState`: free, bonded, enslaved) and
  shares of the coarse counts; entries by debt, capture (Phase 08 wars later) and birth,
  exits by manumission, flight and death; every entry and exit is an event with a cause.
- The social shape survives the grain: strata shares per region (elite, free, bonded,
  enslaved) are coarse counts kept through demotion and honoured at promotion.

| Task | Content | Tests |
|---|---|---|
| 05.01 | `VaelenSociety` module (UBT + CMake), `OrganizationInfo`, `OrganizationTypes`, membership in detailed regions and member counts in coarse ones, founding of councils and temples from a region's persons, events | unit, deterministic, edge (empty region, one person), snapshot |
| 05.02 | Status and rank: yearly standing from house, age, traits, skills and offices; the elite of a region; heads of house and organisation heads as offices | unit, distributions in bands, frozen |
| 05.03 | Norms: `NormSet` per culture read by the Phase 04 rules (marriage, descent, faith, mobility, bondage allowed), drift on events (a schism, a disaster, a split) | unit, deterministic, integration with 04.03 |
| 05.04 | Bondage and slavery as institutions: `BondState` on persons, coarse shares per region, entries by debt and birth, exits by manumission, flight and death, events with causes | integration over 200 years, edge (institution forbidden), frozen |
| 05.05 | Organisations acting: yearly decisions of councils (stores against famine), temples (faith and piety), guilds (skills), warbands (raids as omens for Phase 08); events with causes | integration with 04.04 and 03.04, deterministic |
| 05.06 | Social shape across the grains: strata shares per region as coarse counts, kept through demotion, honoured at promotion; digests conserved across a cycle | deterministic, long-duration (500 years alternating) |
| 05.07 | Society in history: foundings, disbandings, decisions, enslavements and manumissions that matter in the chronicle; text lines; why-queries | integration with 04.07, text deterministic |
| 05.08 | Phase 05 gate: 500 years with one detailed region over the 256 pre-history with every Phase 04 and 05 system, invariants every decade, frozen digests on four compilers; Phase 05 closed against section 2 | long-duration |

Every task ends with the usual report block, the docs refreshed and a commit.

### 05.01 VaelenSociety module and organisations - VALIDATED (headless)

- Delivered: `Source/VaelenSociety` (fourth kernel module: `VaelenSociety.Build.cs` depending
  on Core, VaelenCore, VaelenSim and VaelenPopulation; `CMakeLists.txt` with the explicit
  source list; `SocietyApi.h`; the Unreal-facing `VaelenSocietyModule.cpp` excluded from the
  headless build; listed in `Tools/kernel_modules.txt`, `Vaelen.uproject` and both targets),
  `Organizations.h/.cpp` - `OrganizationKind` (council, temple; guild, warband and clan
  reserved for 05.05), `OrganizationInfo` (64 bytes: index, kind, seat region, culture,
  faith, head, members, seats, founded and disbanded ticks, identity from the world seed),
  `Membership` on persons (organisation, role, since), `OrganizationTypes::Declare`,
  `OrganizationRules` (a council from 300 people with 7 seats, a temple from 200 believers
  of the majority faith with 50 per mille of them up to 64 seats, members from 20, disbanded
  after 3 empty years), events OrganizationFounded, OrganizationDisbanded, MemberJoined,
  MemberLeft, HeadSeated, `OrganizationSystem` (LOD World, after Families, `RunAfter` for
  Lod and Traits: for every detailed region in index order found what the people and the
  faith warrant, release the memberships of the dead and the departed, fill the empty
  seats - the heads of the largest houses for a council, the most pious of the faith for a
  temple, free persons of age only - seat a head when none is a living member - the eldest
  of a council, the most pious of a temple - keep the member count and disband the empty
  after the rule's years; coarse seats are left as they are), queries `OrganizationsOf`,
  `MembersOf`, `OrganizationOf`, `MeasureOrganizations` (totals by kind, memberships,
  astray links, heads alive, count mismatches, a digest of every organisation).
  `Tests/Society` mirrors `Tests/Population` (runner `VaelenSocietyTests`, entries
  `Society.<Suite>`, Registry and Shuffled).
- Tests (5): three years after the busiest region of AELVOR 128 is detailed a council and a
  temple exist with one founding and one head each, the council's seats are heads of houses
  no smaller than any house left outside, its head the eldest, the temple's seats the most
  pious of the majority faith, its head the most pious; sixty years keep every membership
  on a living person of the seat, every count equal to its persons, every head a living
  member, no seat over its number, with members released as they die and heads replaced;
  a demotion keeps both organisations with their last count and no membership, a
  promotion fills the same organisations again without a second founding; thresholds
  nobody reaches found nothing, a council nobody of age can join is disbanded after
  three years and founded again, nothing happens without a detailed region; two worlds
  identical in state and organisations digest, a snapshot between yearly ticks continued
  identically; frozen organisations digest `e4725ff3ae419103` after 100 years (2 organisations,
  71 members).
- Decision: ADR-0040.

### 05.02 Status and rank - VALIDATED (headless)

- Delivered: `Standing.h/.cpp` - `Tier` (common, notable, elite), `Office` bits (head of
  house, a seat, the head of a seat), `PersonStanding` (8 bytes: score, rank 0..255,
  tier, offices), `StandingTypes::Declare`, `StandingRules` (adults from 16; 4 points a
  house member up to 40, 60 for a headship, 80 for a seat, 120 for the head of one; age
  bands 0/20/40/30; a quarter of the mean of charm and will; three tenths of the best
  skill; the top 50 per mille elite, the next 150 notable), pure `StandingScore`,
  `StandingSystem` (LOD World, after Organizations: the standings of the dead, the gone,
  the young and the coarse dropped; in every detailed region the living adults scored
  in index order from one pass over houses and organisation heads, ranked by score then
  index, the rank scaled to 0..255 and the tiers cut by share), `EliteOf` (rank
  descending, then index; the elite tier or the top N), `StandingOf`, `MeasureStanding`
  (ranked, per tier, score sums, offices, stale standings, a digest in index order).
- Tests (4): the score follows the rules point by point (house, headship, seats, age
  bands, charm and will only, the best skill, the house cap); after five years in the
  busiest region of AELVOR 128 every ranked person is a living adult of the region,
  scores never rise as rank falls, the tiers cut at 5 and 15 percent with the elite above
  the notables above the common, nine in ten of the elite hold an office and the
  council's head is among them, the top three are the top ranks; forty years keep every
  adult ranked and nothing stale, a demotion drops every standing and a promotion ranks
  again the same year, zero shares leave everyone common, nothing happens without a
  detailed region; two worlds identical in state and standing digest, a snapshot
  between yearly ticks continued identically; frozen standing digest `c62c5f7a89880cb9` after 100
  years (1045 ranked, 52 elite).
- Decision: ADR-0041.

### 05.03 Norms - VALIDATED (headless)

- Delivered: `Norms.h/.cpp` - `Descent` (patrilineal, matrilineal), `Bondage` bits (debt,
  capture, birth; read by 05.04), `NormSet` (56 bytes on the culture entity: the
  `MarriageNorms`, descent, tolerance, mobility, the bondage allowed, drifts, the tick of
  the last change), `NormTypes::Declare` (the NormSet and the `MarriageNorms` mirror),
  `NormRules` (ranges for every custom, seven in ten cultures care for faith in marriage,
  one in five matrilineal, each bondage institution allowed with an even chance; a schism
  hardens the faith and costs 100 per mille of tolerance, a disaster of severity two or
  more adds 50 per mille of mobility), `NormField` and `NormFieldName`, events NormChanged
  (culture, field, before, after), pure `NormsFromIdentity` (lattice draws per custom),
  `NormsOfChild` (the parent's customs with one of the child's own), `NormValue`,
  `NormSystem` (LOD World, after Population: customs for every culture that lacks them,
  parents before children, then the drifts from last year's schisms and disasters read
  from the log, the mirror kept equal), `NormsOf`, `SetNorms`, `MeasureNorms`. In the
  population module `MarriageNorms` and `FamilySystem::ObserveNorms`: when told to
  observe the type, the family system marries by the groom's culture's customs
  (marrying ages, gap, faith, eagerness) where the culture entity carries them, and by
  its FamilyRules elsewhere; without the call nothing changes (the 04.03 digest holds).
- Tests (4): customs from an identity are deterministic, in range and varied over 256
  identities with about a fifth matrilineal and seven in ten caring for faith, a child
  differs from its parent in at most one custom; in AELVOR 128 every culture has customs
  with the mirror equal and split cultures within one custom of their parents, and with
  the busiest region's majority culture set to marry from 30 without regard to faith its
  marriages are all of age while the same world under the family rules alone marries
  young and never across faiths; twelve cursed years raise mobility once per great
  disaster with one event each, a schism hardens the faith and lowers the tolerance,
  a quiet world never drifts; two worlds identical in state and norms digest, a
  snapshot between yearly ticks continued identically, the family rules alone give
  another world; frozen norms digest `f2b7de051eab022b` after 100 years (4 cultures, 16
  drifts).
- Decision: ADR-0042.

### 05.04 Bondage and slavery as institutions - VALIDATED (headless)

- Delivered: `Bondage.h/.cpp` - `BondKind` (free, bonded, enslaved), `BondEntry` (debt,
  birth; capture reserved for Phase 08), `BondExit` (manumission, flight, the holder's
  death, death), `BondState` (16 bytes on a person: kind, entry, holder, since),
  `RegionStrata` (16 bytes on a region: free, bonded, enslaved), `BondageTypes::Declare`,
  `BondageRules` (15 per mille yearly chance of debt bondage for a common adult from 16
  where the culture allows it, hardening after 15 years, 25 per mille manumission and 8
  per mille flight a year, birth follows an enslaved mother, at most 12 held per holder),
  events BondEntered and BondLeft (person, region, kind, reason; the birth event or the
  death event as cause where one exists), `BondageSystem` (LOD World, after Standing and
  Norms: for every detailed region in index order the holders are the elite not
  themselves bound; the dead and the gone leave with their death as cause, the bonded
  whose holder died leave with that death as cause, then manumission and flight are
  drawn, the enslaved of a dead holder pass to the holder with the fewest held, bondage
  past the hardening years becomes slavery with a second BondEntered; newborns of an
  enslaved mother are born enslaved where birth bondage is allowed, common adults of a
  culture allowing debt bondage are drawn into it and given to the holder with the
  fewest held; the region's strata are written from the living), `BondOf`, `StrataOf`,
  `MeasureBondage` (bonded, enslaved, stale bonds, holders lost, entries and exits by
  reason from the log, causes carried, a digest of every bond then every strata). The
  bond state and its enums live in `BondState.h`, shared with the standing system:
  `StandingSystem::ObserveBonds` drops the bound from the ranks (bondage removes one
  from standing; the 05.02 digest holds because that world has no bonds).
- Tests (4): ten years in the busiest region of AELVOR 128 with every institution
  allowed bind more than ten common adults for debt to living members of the elite,
  never over the cap, with the strata equal to the living by kind, and forbidding every
  institution binds nobody; fast hardening without manumission or flight makes the
  enslaved outnumber the bonded, children of the enslaved are born enslaved with the
  birth as cause, holders' deaths and deaths free the bonded with the death as cause,
  every event names a person of the region with its kind and reason, and a culture
  refusing birth bondage has nobody born enslaved; generous manumission and flight free
  most within years with manumission ahead of flight, a demotion drops the bonds and
  keeps the strata as the last count, a promotion binds again, nothing happens without
  a detailed region; two worlds identical in state and bondage digest, a snapshot
  between yearly ticks continued identically; frozen bondage digest `99ec62d866000c68` after 200
  years (2888 entries, 2227 exits).
- Decision: ADR-0043.

### 05.05 Organisations acting - VALIDATED (headless)

- Delivered: `Decisions.h/.cpp` - `DecisionKind` (grain laid in, preached, trained, a raid
  planned), `DecisionTypes` (the `RegionStores` the need system observes), `DecisionRules`
  (grain kept three years after a drought and absorbing 400 per mille of a drought's cut,
  20 per mille of the region's people of other faiths converted a year up to 64, 6 craft
  points a year for a guild's members, a raid every 5 years at 10 strength a member),
  events DecisionMade (organisation, kind, seat, value; the drought as cause for grain,
  the raid for a raid) and RaidPlanned (organisation, from, target, strength; for Phase
  08), `DecisionSystem` (LOD World, after Organizations: for every living, peopled
  organisation of a detailed region in index order - a council with a drought in memory
  writes the region's grain, a temple turns the least pious of the other faiths and
  reconciles the counts, a guild trains its members, a warband plans a raid on the most
  peopled neighbour on its years; grain not renewed is spent), `StoresOf`,
  `MeasureDecisions`. The organisation system founds a guild once 20 of the region's
  living are skilled in craft (80 or more) and a warband once 20 are skilled in fighting,
  seats them by craft and by fighting and gives them the most skilled as head. The need
  system gains `RegionStores` and `ObserveStores`: a region's grain cuts what a drought
  takes.
- Refreeze: guilds and warbands now exist in the 05.01, 05.02 and 05.04 reference runs, so
  the organisations digest becomes `8ce703a8fa934de0`, the standing digest `ddad5d79565a46f8` (seats are offices)
  and the bondage digest `a1a92018c62bc034` (the elite changes); the Phase 03 and 04 digests are
  unchanged.
- Tests (4): after thirty years in the busiest region of AELVOR 128 a guild and a warband
  exist, seated by the skilled with the most skilled as head, training and raids in the
  log; ten cursed years in two worlds - one whose need system observes the stores, one
  not - leave fewer famine deaths and more food with the grain, one grain decision a
  year each naming its drought, the stores spent once the droughts are years away;
  preaching converts persons of other faiths year by year with the counts reconciled,
  training raises a member's craft on top of the year's growth, zero rules preach,
  train and raid nothing, nothing happens without a detailed region; two worlds
  identical in state and log, a snapshot between yearly ticks continued identically;
  frozen stores digest `d99d3be56bcbfe4f` after 100 years (155 decisions by 4 organisations).
- Decision: ADR-0044.

### 05.06 Social shape across the grains - VALIDATED (headless)

- Delivered: in `Bondage.h/.cpp` - `BondEntry::Promotion` and `BondExit::Departure`,
  `BondageSystem::RunAfter` (Lod, so a promotion's persons are bound in the same tick),
  and a first step of the yearly tick: a detailed region whose living carry no bond
  while its kept strata count the bonded and the enslaved binds as many of its common
  adults again, in index order, the enslaved first, each held by the holder with the
  fewest held, with a BondEntered event of reason Promotion; the departed (gone over the
  border) leave their bonds with a BondLeft of reason Departure instead of a death.
  The strata written from the living while detailed and kept while coarse (05.04) are
  thereby honoured at a promotion; the organisations' member counts (05.01) and the
  standings (05.02) already follow the persons.
- Tests (3): twenty years of bondage without manumission in the busiest region of AELVOR
  128, then a demotion keeps the strata and the bondage digest unchanged, and a promotion
  binds the strata's count again the same tick (within the year's deaths and the holders'
  room), the enslaved first, with one Promotion entry each, the strata equal to the
  persons again; a shrunk region sends people over the border and their bonds leave by
  departure, none sits on a gone person; 500 years at 64 with two of the three busiest
  regions detailed in turn every 25 years keep every invariant each decade - strata of
  detailed regions equal to the living by kind, coarse strata bounded, no stale bond or
  standing, no lost holder, no astray membership, no mirror mismatch - two worlds
  identical, the year-250 snapshot continued to the same year 500; frozen bondage digest
  `7d6be89760aa4807` (21 promotions, 1168 bound again by the strata).
- Decision: ADR-0045.

### 05.07 Society in history - VALIDATED (headless)

- Delivered: `SocietyHistory.h/.cpp` - `SocietyChronicleRules` (foundings and disbandings,
  heads seated, grain laid in, raids planned, customs changed, enslavements other than by
  a promotion, manumissions; sermons off; 32 records a year per region),
  `SocietyChronicleState`, `SocietyContext` (the person, family and organisation types
  the text needs), `SocietyChronicle` listener (`Attach` subscribes to the eight society
  event types; `OnEvent` decides what matters and writes a Phase 03 `RecordInfo` with the
  seat as region - a custom has none - and the era at the tick, under the cap),
  `NameOrganization` ("the council of Edavaken", "the temple of Oldiss in Edavaken"),
  `NameCulture`, `DescribeSocietyEvent` (one sentence for foundings, disbandings, joins,
  leaves, heads, decisions with their value, raids with target and strength, customs
  with before and after, bonds entered with their reason, freed with theirs; every other
  event through the person and history text), `ExportChronicleWithSociety` (the whole
  chronicle in tick order), `ExportWhyWithSociety` (the event, then "because ..." lines
  to the root), `CheckSocietyChronicle`.
- Tests (3): thirty cursed years in the busiest region of AELVOR 128 with every institution
  and a schism give every society event type its own named line with the Phase 03 prefix
  and every other event the person text, fallbacks for unknown organisations and
  cultures; with a cap of four, records plus dropped equal the events that mattered, no
  year of a region holds more than the cap, every record is described and era-consistent,
  the why of a grain decision reaches the drought, silent rules record nothing and the
  Phase 03 and 04 chronicles still check; two worlds give the same text, a snapshot
  between yearly ticks restores the records and continues identically; frozen 622
  records and chronicle text `2e503b54e8c9604d` after 100 years.
- Decision: ADR-0046.

### 05.08 Phase 05 gate; Phase 05 close - VALIDATED (headless)

- Delivered: `Tests/Society/Test_SocietyGate.cpp` - AELVOR 256 after 300 years of
  pre-history, the busiest region requested and lived through 500 years with every Phase
  04 and 05 system (lives with births to couples, families under the customs of their
  cultures, needs softened by the councils' grain, traits and names, the bridge, the
  person chronicle, organisations of every kind, standing, norms, bondage, decisions,
  the society chronicle); every invariant checked every decade: one detailed region with
  its two grains in agreement, ages bounded, no astray membership, count mismatch or
  headless organisation, no stale standing and the tiers whole, every culture with
  customs and its mirror equal, no stale bond or lost holder and the strata equal to the
  living by kind, every society cause in the log, the three chronicles resolving with
  every record described; the society lived (organisations of every kind, hundreds of
  decisions, raids planned, customs drifted); the state frozen at 250 and 500 years with
  the log and the chronicle text; a snapshot at year 250 restored into a fresh object and
  continued to the same year 500 with the same text.
- Decision: ADR-0047.

Phase 05 against the exit criteria of section 2: (1) CI matrix green for every task
(runs 42 to 48), 05.08 by its own run; (2) determinism tests for every system (two
worlds, snapshot mid-run, frozen digests per task and for the gate at 250 and 500
years, on four compilers through CI); (3) no INCOMPLETE file, engine files UNVERIFIED;
(4) unit, integration, deterministic, edge-case and long-duration categories present
(500 years at 256 with a detailed region, 500 years of alternation at 64 with every
system); (5) ADR-0040 to ADR-0047, docs updated. Verdict: **Phase 05 VALIDATED on the
headless side, UNVERIFIED on the engine side until the first UE 5.6 build.**

## 10. Phase 06 - ECONOMY: task breakdown and real status

Goal: the economy of AELVOR at both grains - goods produced from the land, the skills
and the organisations, kept as stocks by regions and by houses, exchanged on markets at
prices that move with scarcity, carried along routes between regions, held as wealth
that passes with inheritance - so that famine, standing and the decisions of Phase 05
have a material side, and so that a region can be promoted and demoted without losing
what it owns.

Decisions taken up front (each becomes an ADR when its task closes):

- Goods are kinds in a table (grain, cloth, tools, ore, timber, salt, luxuries), never
  entities; stocks are integer counts per good on a region (coarse) and on a house
  (detailed), conserved through promotion and demotion like the strata.
- Production is yearly from the region's land (the Phase 02 biomes and deposits), its
  people and their skills (04.05), scaled by the customs and the organisations (a guild
  raises craft output); consumption follows the needs (04.04) so that grain feeds and
  the stores of 05.05 become real stock.
- Markets are per region; prices are integers moved by the ratio of stock to yearly
  need, with a floor and a ceiling; trade moves goods along the region graph by routes
  (entities of kind Route) opened where two markets differ enough, and a settlement
  (entity of kind Settlement) marks a region whose market is busy enough.
- Wealth is a house's stocks at prices; it enters standing (05.02) as a weight and
  passes to the heir by the descent custom (05.03) when a head dies; bondage (05.04)
  gains debt as its entry with a number.
- Items of Phase 09 (crafted, named, carried) are not in this phase: Phase 06 counts
  goods, Phase 09 makes things.

| Task | Content | Tests |
|---|---|---|
| 06.01 | `VaelenEconomy` module (UBT + CMake), `Good` kinds, `RegionStock` and `HouseStock` components, conservation through promotion and demotion, events | unit, deterministic, edge (empty region, no houses), snapshot |
| 06.02 | Production and consumption: yearly output from land, people, skills, guilds; needs fed from stock, the stores of 05.05 as real grain | integration with 04.04 and 05.05, frozen |
| 06.03 | Markets and prices: per-region markets, integer prices from stock over need, floors and ceilings, price events | unit, distributions, deterministic |
| 06.04 | Trade and routes: routes opened along the graph where prices differ, goods carried yearly, settlements marked | deterministic, long-duration (500 years at 64) |
| 06.05 | Wealth and inheritance: a house's wealth at prices, its weight in standing, inheritance by descent at a head's death, debt as a number in bondage | integration with 05.02, 05.03, 05.04, frozen |
| 06.06 | Economy across the grains: stocks kept through demotion and honoured at promotion, houses' stocks folded into the region's | deterministic, long-duration (500 years alternating) |
| 06.07 | Economy in history: routes opened and closed, prices that mattered, fortunes made and lost, in the chronicle; text; why | integration with 05.07, text deterministic |
| 06.08 | Phase 06 gate: 500 years with one detailed region over the 256 pre-history with every Phase 04, 05 and 06 system, invariants every decade, frozen digests on four compilers; Phase 06 closed against section 2 | long-duration |

Every task ends with the usual report block, the docs refreshed and a commit.

### 06.01 VaelenEconomy module, goods and stocks - VALIDATED (headless)

- Delivered: `Source/VaelenEconomy` (fifth kernel module: `VaelenEconomy.Build.cs` depending
  on Core, VaelenCore, VaelenSim, VaelenPopulation and VaelenSociety; `CMakeLists.txt` with
  the explicit source list; `EconomyApi.h`; the Unreal-facing `VaelenEconomyModule.cpp`
  excluded from the headless build; listed in `Tools/kernel_modules.txt`, `Vaelen.uproject`
  and both targets), `Stocks.h/.cpp` - `Good` (grain, cloth, tools, ore, timber, salt,
  luxuries; a table, never entities), `RegionStock` (32 bytes, the goods a region holds in
  common: its whole stock while coarse) on region entities, `HouseStock` (32 bytes) on the
  family entities of a detailed region, `EconomyTypes::Declare`, `EconomyRules` (the
  endowment: 500 per mille of the capacity in grain, timber, ore and salt per point of
  richness of the region's deposits, luxuries at 100 per mille of its gold; 800 per mille
  of the common stock split among the houses at a promotion), events StockEndowed,
  StockSplit, StockFolded, StockReturned, StockAdded, StockTaken (`StockPayload`: region,
  house or count of houses, good or every good, units), `StockSystem` (LOD World, after
  Families, `RunAfter` for Lod: the land endows every region once from its capacity and
  its deposits; the houses of a region coarse again fold their goods into the common stock
  and an extinct house returns its own; in every detailed region every living house holds
  a stock, and a region whose houses hold none yet - just promoted - splits the rule's
  share of its common stock among them by their living members, the rest staying in
  common; a house founded later starts with nothing), queries `StockOf`, `HouseStockOf`,
  `TotalStock` (common and houses by good), `AddStock` (units added to or taken from the
  common stock or a house's, clamped at zero and at the top, the units moved returned, an
  event with the cause), `MeasureStocks` (regions and houses holding, stale house stocks,
  totals and commons by good, events by kind, a digest of every common stock in region
  order then every house stock in family order). `Tests/Economy` mirrors `Tests/Society`
  (runner `VaelenEconomyTests`, entries `Economy.<Suite>`, Registry and Shuffled).
- Tests (4): every region of AELVOR 128 is endowed exactly once, grain following its
  capacity and timber its timber deposits (regions with and without both exist), nothing
  made yet, ten more years changing nothing, the names distinct with "goods" for every
  good, the lookups null for the unknown, the same world giving the same digest; a
  promotion of the busiest region gives every living house a stock, most of them grain,
  the split event counting the houses and the units, the whole of the region unchanged,
  and unchanged through thirty years in which extinct houses return their goods, a
  demotion folds everything into the common stock and a second promotion splits again;
  moving stock by hand adds, takes, is clamped at zero and saturates at the top, refuses
  the unknown region, house or good and a house while its region is coarse, counts its
  events with the cause on them; two worlds identical every decade for a century with
  the whole world's stock conserved and no stale house stock, a snapshot at year 50
  continued to the same year 100; frozen stocks digest `b96d3bc0a8ee4141` after 100 years (27581 grain,
  179 houses holding).
- Decision: ADR-0048.

### 06.02 Production and consumption - VALIDATED (headless)

- Delivered: `Production.h/.cpp` - `ProductionTypes` (`RegionRation`, a Population type the
  need system observes), `ProductionRules` (a person needs 4 grain a year; a worker harvests
  7 at ordinary farming; seven tenths of the people on the land within the capacity work in
  a coarse region, the persons of age 12 in a detailed one, each yielding 850 to 1150 per
  mille by farming skill, the land taking no more workers than the capacity's share; grain
  in store spoils 100 per mille; droughts cut 300, 600, 900 per mille by severity; deposits
  yield 50 per mille of their richness a year once 20 people live there; one timber burnt
  per 10 people, one salt per 50, one cloth made per 20 and worn per 25, one tool made per
  40 from one ore and worn per 50, the craft output 850 to 1150 per mille by the crafters'
  mean skill in a detailed region), events Harvest (the region's units, the drought as cause
  when it cut) and Shortfall (the units short), `ProductionSystem` (LOD World, after Stocks,
  `RunAfter`; `ObserveTraits` for the skills, `ObserveStores` for a council's granary:
  that share of a detailed region's harvest goes to the common stock instead of the
  houses; the harvest, the spoilage, the meals - a house from its own stock then the
  common one, the unhoused from the common one - the ration written, the other goods),
  `RationOf`, `MeasureProduction` (harvests, units, cut, shortfalls, units short, regions
  rationed, the lowest ration, a digest of every ration in region order). `Needs.h/.cpp`
  (Phase 04) gain `RegionRation`, `NeedSystem::ObserveRation` - the economy's ration
  replaces the land's, droughts included - and `RunAfter`, the Phase 04 digests unchanged.
- Tests (4): at year 300 every peopled region of AELVOR 128 harvested last year, is
  rationed at a full ration, holds no more than a dozen harvests in store, the timbered
  hold timber, and a drought curse cuts the busiest region's harvest by a quarter or more
  with the drought as the harvest's cause; detailed, the busiest region keeps a full
  ration with a tenth at most hungry and most houses holding grain after the meals, a
  people needing seven grain a head gets a ration under 700, shortfalls every year, a
  hungry majority and starvation deaths (not famine: no drought) while the well fed have
  none, and a council's granary leaves more grain in common for the same harvest; over
  ten years the detailed harvest is within three tenths of the coarse one and, demoted
  again, so is the next decade's with the houses' grain folded, luxuries neither made nor
  used in either grain; two worlds identical every decade for a century, a snapshot at
  year 50 continued to the same year 100; frozen stocks digest `2e21806d2979bc15`, rations digest
  `06b87708f4c215ef`, 23070167 grain harvested.
- Decision: ADR-0049.

### 06.03 Markets and prices - VALIDATED (headless)

- Delivered: `Markets.h/.cpp` - `RegionMarket` (32 bytes, one integer price per good) on
  every region holding a stock, `MarketTypes::Declare`, `MarketRules` (base prices grain 10,
  cloth 40, tools 60, ore 20, timber 8, salt 30, luxuries 200; a floor at a quarter and a
  ceiling at eight times the base; a market wants two years of its people's grain, three of
  every used good and one luxury per 200 people; a price moved by 250 per mille is an
  event), `WantedStock` (what a region wants of a good for so many people, by the same
  consumption rules the production uses), `PriceFor` (the base times wanted over held,
  clamped; the floor when nothing is wanted, the ceiling when nothing is held), event
  PriceChanged (region, good, the new price; the year's harvest as cause for grain),
  `MarketSystem` (LOD World, after Production, `RunAfter`: for every region holding a stock
  the living or the counted people, the common stock and the houses' together, the seven
  prices, an event for each that moved enough or on the first pricing), `MarketOf`,
  `ValueOf` (a stock at a market's prices), `MeasureMarkets` (markets, the lowest and the
  highest price of every good, markets at the floor and at the ceiling, price events and
  those with a cause, a digest of every market in region order).
- Tests (4): the price rule alone (floor when nothing is wanted, ceiling when nothing is
  held, the base when held equals wanted, never under the floor, an unknown good priced
  at nothing, the wanted stocks, the value of a stock), then AELVOR 128 at year 300 with
  a market on every region holding a stock, every price within the bounds, grain held
  beyond two years never dearer than the base, the busiest region's grain price climbing
  once its store is taken and at the floor once flooded; a drought on a thin store moves
  the grain price and the price event's cause is the year's harvest whose cause is the
  drought, with price events sparse over three centuries; grain dear somewhere and cheap
  elsewhere, ore at the ceiling where no deposit is, grain mostly between the bounds, two
  worlds the same digest, and the busiest region's prices within a factor of two of the
  coarse ones after five years detailed; determinism and snapshot continuity; frozen
  markets digest `5c3edf001360621e` after 100 years (1277 price events).
- Decision: ADR-0050.

### 06.04 Trade and routes - VALIDATED (headless)

- Delivered: `Trade.h/.cpp` - `RouteInfo` (48 bytes: index, the two regions in order,
  idle years, opened and closed ticks, units carried over its life, identity) on entities
  of kind Route, `SettlementInfo` (48 bytes: index, region, open routes and traffic of the
  last year, founded and abandoned ticks, quiet years, identity) on entities of kind
  Settlement, `TradeTypes::Declare`, `TradeRules` (a route opens on a good twice as dear on
  one side, wanted there and in surplus on the other; a quarter of the surplus carried a
  year, 1000 units a good at most; four routes a region; closed after five idle years; a
  settlement from fifty units of traffic a year, abandoned after ten quiet years), events
  RouteOpened, RouteClosed, GoodsCarried (the route, the two regions, the units), 
  SettlementFounded, SettlementAbandoned (`TradePayload`), `TradeSystem` (LOD World, after
  Markets, `RunAfter`; the region graph cached as in 05.05: every open route in index
  order carries every good from the cheaper side's common stock to the dearer side's, up
  to the seller's surplus share, the buyer's want and the limit, the traffic counted on
  both regions, the idle closed; then between neighbours with markets and no open route
  the warranted are opened, a closed road between the same regions reopened; then the
  settlements founded where the traffic is and abandoned where it stopped), `RoutesOf`,
  `RouteBetween`, `SettlementOf`, `MeasureTrade` (routes open and closed, carries and
  units from the log, settlements alive and abandoned, the busiest settlement's traffic,
  bad routes - not adjacent, opened twice, out of order or past a region's number - and a
  digest of every route then every settlement in index order).
- Tests (4): AELVOR 128 at year 300 has open routes joining two markets each, units
  carried, settlements on regions with routes and nothing bad, fewer markets at the ore
  ceiling than the same world without trade (which has no route at all), and a region
  flooded with luxuries beside a drained neighbour sees them cross on the route between
  them the next year, the route's count rising; a world flooded with everything closes
  every route within five years and abandons every settlement within ten with an event
  each, nothing carried since, and drained again opens routes and founds settlements
  with new indices; one route a region at most holds, a hundredfold gap opens nothing,
  islands without a neighbour have no route, two worlds the same digest; 500 years at 64
  with the busiest region detailed hold every road and settlement invariant every fifty
  years, a snapshot at year 250 continued to the same year 500; frozen trade digest
  `2e83bc0c672aba8f` (134864 units carried, 25 settlements founded).
- Decision: ADR-0051.

### 06.05 Wealth and inheritance - VALIDATED (headless)

- Delivered: `Wealth.h/.cpp` - `WealthTypes` (`HouseWealth`, a Society type declared here and
  observed by the standing system; `HouseHeir`, an Economy type observed by the stock
  system), `WealthRules` (a child inherits from twelve; a rank moved by 250 per mille is an
  event), events FortuneChanged (the house, its old and new rank) and HeirNamed (the house,
  the heir's house, the heir), `WealthSystem` (LOD World, after Markets, `RunAfter`: a house
  that died out or whose region went coarse keeps neither wealth nor heir; every living
  house of a detailed region is valued at its region's prices - `ValueOf` from 06.03 - and
  the region's houses are ranked 0 to 255 among themselves; each house then names its heir,
  the eldest living child of the head who carries the line by the culture's descent custom
  and has a house of their own in the region), `WealthOf`, `HeirOf`, `RichestOf`,
  `MeasureWealth` (houses valued and with an heir, the richest, the sum of values, fortune
  events, heirs named, inheritances, stale rows and a digest of every wealth then every heir
  in family order). `Standing.h/.cpp` (Phase 05) gain `HouseWealth`, `StandingRules::
  WealthPointsPerMille` (400 of the rank), a defaulted wealth argument to `StandingScore`,
  `StandingSystem::ObserveWealth` and `RunAfter`; without an observer the score is the
  Phase 05 one and the 05.02 digest holds. `Stocks.h/.cpp` (06.01) gain `HouseHeir`,
  `StockSystem::ObserveHeirs` and the StockInherited event; without an observer an extinct
  house's goods return to the common stock as before and the 06.01 digests hold.
- Tests (5): the score rule alone (a full wealth rank is worth exactly its share, no
  observer is worth nothing), then every house of the busiest region of AELVOR 128 valued at
  its market with the ranks spanning 0 to 255, the richest first, and a pile of luxuries
  lifting the poorest house to the top with a fortune event; the region's elite belong to
  wealthier houses than its mean while standing keeps its own invariants; heirs follow each
  house's own culture (cultures born of a split keep their descent), never the house itself,
  and always a living child of the head who carries the line - and because a bride joins her
  husband's house while a groom who has one keeps it (04.03), a matrilineal world names many
  times more heirs than a patrilineal one, whose sons hold the house itself; sixty years
  with heirs honoured give inheritances that name a living house of the region, while the
  same world without the hook inherits nothing and returns more to the commons; determinism
  and snapshot continuity; frozen wealth digest `8347935dd85ca3e9` after 100 years (4 houses with an
  heir, 12 inheritances).
- Decision: ADR-0052.

### 06.06 The economy across the grains - VALIDATED (headless)

- Delivered: the last thing the fine grain left behind is gone. `WealthSystem` now sweeps,
  every year and even when no region is detailed, every house that died out or whose region
  went coarse again, and removes its `HouseWealth` and `HouseHeir`: both are readings of a
  detailed region, and the stock system folded its goods the same tick (06.01), so nothing
  of the fine grain outlives it. `MeasureWealth` counts a purse or an heir on a dead house
  as stale, and the stat is zero at every check of both long runs.
- Tests (Grains, 2): a still world of AELVOR 64 - only the owners of goods, with no
  production, trade, wealth, meals or minds - keeps every unit of every good, to the unit,
  through five hundred years in which three regions are detailed in turn every twenty-five
  (21 promotions, nineteen demotions, a split at every promotion and a fold at every
  demotion), with no stale or orphaned house stock at any check; frozen still digest
  `ace29fbb38633cbf`. A living world of the same map, with every Phase 04, 05 and 06 system, holds
  every economic invariant every twenty-five years - nothing stale or orphaned, every price
  within its floor and ceiling, every ration at most a full one, every road between markets
  that exist, a market wherever a stock is - stays identical to a second world tick for
  tick, receives inheritances across the centuries and keeps its roads open; a snapshot at
  year 250 continues to the same year 500; frozen living digest `9ac28d8ee3a7ef34`.
- Decision: ADR-0053.

### 06.07 The economy in the chronicle - VALIDATED (headless)

- Delivered: `EconomyHistory.h/.cpp` - `EconomyChronicleRules` (what is recorded and the
  thresholds: a fortune must move 128 of 255, a shortfall must reach 20 units, a road must
  have carried 100 before its abandonment is history, at most 16 records a region a year),
  `EconomyChronicleState`, `EconomyChronicleTypes`, `EconomyContext`, the `EconomyChronicle`
  listener over RouteOpened, RouteClosed, SettlementFounded, SettlementAbandoned,
  PriceChanged, Shortfall, FortuneChanged and StockInherited, `NameRoute` ("the road from
  Edavaken to Ekum"), `NameSettlement` ("the town of Edavaken"), `DescribeEconomyEvent`
  (every economic event gets its own sentence after the year and the age; the lower layers
  keep their own words), `ExportChronicleWithEconomy`, `ExportWhyWithEconomy`,
  `CheckEconomyChronicle`.
- Two corrections the writing of the chronicle brought out. A market appearing published
  seven price-changed events - nearly seven hundred for the world at its first tick - so
  the first pricing of a region is now silent and the 06.03 frozen count of changes becomes
  584. A road reopened on a passing price gap published the same event as a road built, so
  `RouteInfo` counts its openings (the field pairs with `Idle` in the same four bytes, the
  struct keeps its 48) and only the first is history; the 06.04 trade digest becomes
  `54cba9c0fc9ee231`.
- Tests (3): every economic event of ten years of a detailed region has a line of its own,
  prefixed by the year and the age, generic for nothing, naming no bare person or family,
  while the other events keep their lines, and the names fall back plainly for a road or a
  town that is gone; only what matters is recorded (1147 records where the same span
  publishes thousands of harvests and carries), every recorded price is at a bound, a rule
  that records nothing records nothing, and the why of a dear loaf reaches the drought
  through the harvest; determinism, snapshot continuity, and the chronicle text of a
  restored world identical to the original; frozen text digest `31b14de751d3d588`.
- Decision: ADR-0054.

### 06.08 Phase 06 gate - VALIDATED (headless)

- Delivered: `Tests/Economy/Test_EconomyGate.cpp`. AELVOR 256 after 300 years of
  pre-history, its busiest region detailed, and every Phase 04, 05 and 06 system running
  for 500 years: lives, families with the marriage norms, needs fed by the economy's
  ration, traits, lod, organisations, standing weighed by wealth, norms, bondage with the
  strata, decisions, stocks with heirs, production, markets, trade, wealth, and the
  person, society and economy chroniclers. Every decade the invariants of all three
  phases hold: persons consistent with the counts, no astray membership, standing over
  the living and free only, bonds and strata sound, customs within their bounds, every
  cause resolving in the log, and - new here - nothing stale or orphaned in the economy,
  a market wherever a stock is, every price within its floor and ceiling, every ration at
  most a full one, no bad road, and every record of all three chronicles described and
  era-consistent. A snapshot at year 250 restored and run to year 500 gives the same
  world, the same log and the same chronicle text. Frozen: world `6e106563938bb288` at year 250,
  `55c39d36a2171b64` at year 500, log `ac48bb403c40fd73`, chronicle text `e5f20b503614f6cc`. The gate takes 203 s plus
  124 s for the snapshot half on the clang debug build; CTest gives it 1800 s and the
  shuffled Economy run 5400 s.
- What the gate found, and it found both only by running everything at once:
  the orderings of Phases 05 and 06 cannot both hold. `Houses->RunAfter("Needs")` (a
  family forms after this year's hunger) and `Body->RunAfter("Production")` (the needs
  read this year's ration) close a cycle through Stocks, which runs after Families. The
  chain that carries the grain wins and the family system forms its marriages on the
  living of the tick before. And the economy's describer was giving the society's events
  the plainer words of the person layer, so a founding or a raid lost its sentence in the
  world's own chronicle; the describer of the topmost layer now speaks for every layer
  under it.
- Phase 06 ECONOMY: VALIDATED (headless). Phase 07 POLITICS broken down into 07.01-07.08
  in section 11.
- Decision: ADR-0055.

## 11. Phase 07 - POLITICS: task breakdown and real status

Goal: authority over the regions of AELVOR - who rules where, by what right, under what
law, with what following - so that the organisations of Phase 05 and the wealth of Phase
06 have a power above them, and so that Phase 08 has something to make war over.

Decisions taken up front (each becomes an ADR when its task closes):

- A polity is an entity of kind Polity holding regions; a region belongs to at most one
  polity, and belonging is a component on the region so that a demotion never loses it.
- Authority is exercised through the organisations of Phase 05: a polity's seat is a
  council, its ruler the head of that council, and its reach the regions whose councils
  answer to it. No new kind of person: rulers are persons with standing and offices.
- Law is a small table of rules a polity sets (taxes in goods, bondage allowed or not,
  tribute owed), written as components the lower systems observe exactly as the need
  system observes the ration - the political layer never reaches into them.
- Succession follows the descent custom of the ruler's culture (05.03) as inheritance
  does (06.05); a disputed succession is a faction, not a special case.
- Diplomacy is a standing relation between two polities, moved by tribute, raids (05.05)
  and trade (06.04), and read by Phase 08.

| Task | Content | Tests |
|---|---|---|
| 07.01 | `VaelenPolitics` module (UBT + CMake), `PolityInfo`, region belonging, founding and dissolution, the seat and the ruler from a council | unit, deterministic, edge (no council, a region twice claimed), snapshot |
| 07.02 | Law: a polity's rules as components the population, society and economy systems observe; taxes taken in goods | integration with 04.04, 05.04 and 06.02, frozen |
| 07.03 | Authority and reach: regions won and lost, the cost of distance, a polity that cannot hold what it claims | deterministic, long-duration |
| 07.04 | Succession: the ruler's death, the heir by descent, a regency, a disputed succession | integration with 05.03 and 06.05, frozen |
| 07.05 | Factions: persons and houses gathered behind a claim, their standing and wealth weighing, defection | unit, distributions, deterministic |
| 07.06 | Diplomacy: relations between polities moved by tribute, raids and trade; treaties as records | integration with 05.05 and 06.04 |
| 07.07 | Politics in history: foundings, laws, successions, treaties in the chronicle; text; why | integration with 06.07, text deterministic |
| 07.08 | Phase 07 gate: 500 years at 256 with every Phase 04 to 07 system, invariants every decade, frozen digests; Phase 07 closed against section 2 | long-duration |

Every task ends with the usual report block, the docs refreshed and a commit.

### 07.01 VaelenPolitics module and polities - VALIDATED (headless)

- Delivered: `Source/VaelenPolitics` (sixth kernel module: `VaelenPolitics.Build.cs` depending on
  Core, VaelenCore, VaelenSim, VaelenPopulation, VaelenSociety and VaelenEconomy; `CMakeLists.txt`
  with the explicit source list; `PoliticsApi.h`; the Unreal-facing `VaelenPoliticsModule.cpp`
  excluded from the headless build; listed in `Tools/kernel_modules.txt`, `Vaelen.uproject` and
  both targets), `Polities.h/.cpp` - `PolityInfo` (48 bytes: index, seat region, culture, ruler,
  council, regions held, founding and dissolution ticks, identity from the world seed) on entities
  of kind Polity, `RegionRule` (16 bytes: polity, since) on region entities, `PolityTypes::Declare`,
  `PolityRules` (a seat holds 400 living and a council of 4; a polity ruling nothing is dissolved
  after 3 years; a ruler is 20), events PolityFounded, PolityDissolved, RulerSeated, RegionClaimed,
  RegionLost, `PolitySystem` (LOD World, after Organizations, `RunAfter`: found what the councils
  warrant, seat the ruler as the council's living head of age, count the regions from the regions
  themselves, dissolve what has no council or nothing to rule and free its regions), `PolityOf`,
  `RuleOf`, `RegionsOf`, `MeasurePolities` (standing and dissolved, regions ruled and freed,
  headless polities, bad ones - a seat outside its own polity, a ruler who is not the council's
  head, a region held by a polity that is gone - events by kind, and a digest of every polity in
  index order then every rule in region order).
- Tests (4): a detailed region of AELVOR 128 founds one polity on its council within two years,
  seated there, ruled by the council's head, holding one region that says so from its own side,
  and the ruler follows the head across twenty years of deaths; the rule survives a demotion with
  its date unchanged and the polity is never founded twice, and a polity whose last region is taken
  dissolves and stays as history while the same tick founds a new one on the same council - a seat
  whose council still sits does not stay masterless; a threshold nobody meets founds nothing, a
  ruler nobody is old enough to be leaves the seat empty while the polity still holds its region,
  and two worlds of one seed agree on every polity and every rule; determinism and snapshot
  continuity; frozen polities digest `ab11336dba47da54` after 100 years (1 standing, 9 rulers seated).
- Decision: ADR-0056.

### 07.02 Law, and the dues taken in grain - VALIDATED (headless)

- Delivered: `Law.h/.cpp` - `PolityLaw` (32 bytes: polity, share per mille, moves, consecutive
  failed collections, the tick the share last moved, grain taken since the founding) and
  `Treasury` (32 bytes, by Good, as a region's stock) on the polity entity; `RegionDues`
  (8 bytes: share per mille, owed) added to `Source/VaelenEconomy/.../Stocks.h` - the lower
  module declares the struct, the higher one writes it, as the ration of 06.02 is declared by
  the population and written by the economy; `ProductionSystem::ObserveDues`, which assesses the
  share on the harvest of the year in the year it is reaped and leaves the grain where it lies;
  `LawTypes::Declare`, `LawRules` (a new polity demands 80 per mille, never under 20 nor over
  250, moving 20 at a time; it wants 2 grain in store per person it rules, relents at three
  times that or after three years of short collection), events LawChanged, DuesPaid, DuesUnpaid,
  `LawSystem` (LOD World, after Polities and the harvest: found a law and proclaim it, collect
  in region order, let the share move, write it down again; a polity that is gone demands
  nothing more; a region nobody rules is demanded nothing of and keeps its arrears),
  `LawOf`, `TreasuryOf`, `DuesOf`, `MeasureLaws` (laws, regions demanded of, regions owing,
  grain held and in arrears, events by kind, and the bad - a share outside its bounds, a
  dissolved polity still demanding, dues with no master - with a digest of every law and
  treasury in polity order then every dues in region order).
- Tests (4): the founding writes a law and proclaims it on the seat, the years fill the treasury,
  and what the log says was paid equals what the polity says it took equals what it holds - nothing
  is spent yet and nothing is invented; the share climbs to its ceiling under a want no harvest can
  meet, falls to its floor under a want already met, and a region stripped of its common stock pays
  nothing, leaves arrears standing and makes the polity relent; a region nobody rules has no dues at
  all, the count of the demanded never runs ahead of the count of the ruled, the share written on
  the region never drifts from the law, an absurd rule is still clamped to its bounds, and two
  worlds of one seed agree on every law and every due; determinism, snapshot continuity, frozen law
  digest `6e8b720c1543fb20` after 100 years (3476 grain taken, 50 moves of law).
- Decision: ADR-0057.

### 07.03 Authority and reach - VALIDATED (headless)

- Delivered: `Reach.h/.cpp` - `RegionAuthority` (16 bytes: whose authority runs here, hops from
  that polity's seat, hold per mille) on every ruled region and `PolityReach` (32 bytes: hops its
  word carries, regions taken, regions slipped, grain spent, upkeep unpaid last year) on the
  polity; `ReachTypes::Declare`, `ReachRules` (a thousand per mille at the seat, 250 lost a hop,
  a region under 250 slips free, 6 grain a year per region per hop, 120 to take a region, a hop
  of reach per 400 grain held up to four, 200 per mille lost where the upkeep went unpaid),
  events RegionTaken, RegionSlipped, UpkeepUnpaid, `ReachSystem` (LOD World, after Law: walk the
  region graph from the seat through the polity's own ground, pay the upkeep out of the treasury,
  write the hold of every region it rules, let go what falls under the floor - never the seat -
  then take the unruled edge in region order while the treasury can pay, writing the taken
  region's authority in the same tick), `AuthorityOf`, `ReachOf`, `MeasureReach` (regions held,
  those held firmly, the greatest distance, grain spent and unpaid, events by kind, and the bad -
  authority of a polity that is gone, a hold above the seat's, a ruled region whose authority
  names nobody, an authority disagreeing with the rule - with a digest of every reach in polity
  order then every authority in region order).
- Tests (4): the seat is held whole at no distance and no cost, a treasury buys ground, and the
  hold of everything taken is exactly the rule - one step per hop, never under the floor; a heavy
  upkeep with an emptied treasury makes the far edge slip free while the seat never does, and what
  slipped carries nobody's authority and belongs to nobody; a word never carries past its ceiling
  however rich the polity, a world with no polity has nobody's authority anywhere, the regions
  held equal the regions ruled every year for twelve years running, and two worlds of one seed
  take the same ground in the same year; determinism, snapshot continuity, frozen reach digest
  `b0849188fdca0aae` after 100 years (41 regions held, 152520 grain spent).
- Decision: ADR-0058.

### 07.04 Succession - VALIDATED (headless)

- Delivered: `Succession.h/.cpp` - `PolityLine` (48 bytes: the person the system last saw on the
  seat, rulers seated, interregna, disputed successions, unrest per mille, the claimant the custom
  names next, the ticks of the seating and of the vacancy) on the polity; `SuccessionTypes::Declare`,
  `SuccessionRules` (a claimant is of age at 20; 250 per mille of unrest when the custom is passed
  over, 150 when the seat falls empty, 50 forgotten a year, never more than 600 at once), events
  SeatFellVacant, SuccessionSettled, SuccessionDisputed, `SuccessionSystem` (LOD World, after
  Polities: one walk of the persons finds the eldest living child of age of every sitting ruler on
  both lines of descent, the seat is compared against what the system last saw in it, the passing is
  judged against the claimant the culture's `Descent` custom named, and the unrest fades),
  `ReachSystem::ObserveLine` so that the unrest comes off the hold of every region the polity rules,
  `LineOf`, `MeasureSuccession` (lines, empty seats, troubled polities, the worst unrest, rulers,
  interregna, disputes, events by kind, and the bad - a line disagreeing with the polity's ruler,
  unrest past its ceiling, a claimant who is not alive - with a digest of every line in polity order).
- Tests (4): the line says what the polity says, every passing of a seat is in the log once, and a
  claimant the custom names is alive, of age, and a child of whoever sits on the culture's line;
  striking the ruler out of the world leaves a shock that is felt in every region at once - each held
  under what the distance alone would give - while the seat is never let go, and the world forgets it
  year by year; no unrest ever stands above its ceiling however sharp the rules, a claimant nobody is
  old enough to be means no succession is ever contested, a world with no polity has no line, and two
  worlds of one seed keep the same line; determinism, snapshot continuity, frozen line digest
  `77726480cad71e27` after 100 years (9 rulers seated, 3 settled by the custom).
- Decision: ADR-0059.

### 07.05 Factions - VALIDATED (headless)

- Delivered: `Factions.h/.cpp` - `Grievance` (PassedOver, Neglect) and `GrievanceName`, `FactionInfo`
  (48 bytes: polity, region, claimant, strength per mille, cause, the ticks of forming and ending,
  identity from the world seed) on entities of the new kind `IdKind::Faction`, `RegionPatience`
  (8 bytes: whose neglect, years running) on the region, `FactionTypes::Declare`, `FactionRules`
  (a region held under 500 per mille for 3 years running breeds a faction; it is born at 100 per
  mille, gains 60 a year while aggrieved and loses 80 when answered, takes its region at 500, adds
  40 to the polity's unrest while it stands, never past the ceiling succession keeps), events
  FactionFormed, FactionRevolted, FactionFaded, `FactionSystem` (LOD World, after Reach, last of the
  politics systems so its unrest is felt the year after - a faction is not news the day it forms),
  `FactionOf`, `FactionsOf`, `MeasureFactions` (standing and ended, the strongest, regions counting
  years, events by kind, and the bad - a faction of a polity that is gone, in a region it does not
  rule, a strength past its ceiling, a claimant who is not alive - with a digest of every faction in
  index order then every patience in region order).
- Tests (4): a polity of one region breeds nothing - a seat is not a province - and when it
  overreaches, its far provinces count the years and raise a faction that names no one; left
  unanswered it grows and its region simply leaves, while the seat is never taken this way and no
  faction ever rises in a capital; a grievance with a cause the polity can remove (an upkeep it
  cannot pay) is answered by paying it, and the faction comes to nothing without taking anything;
  a polity bears one faction at a time however many provinces are aggrieved, no strength stands
  above its ceiling, a world with no polity has no faction and nobody's patience, and two worlds of
  one seed raise the same factions in the same years; determinism, snapshot continuity, frozen
  factions digest `2906077fcd8b815d` after 100 years (15 formed, 13 took their region).
- Decision: ADR-0060.

### 07.06 Diplomacy - VALIDATED (headless)

- Delivered: `Diplomacy.h/.cpp` - `Stance` (Pact, Peace, Rivalry, War) and `StanceName`, `Relation`
  (48 bytes: the two polities with A always below B, stance, warmth per mille, border length, the
  ticks of meeting and of turning, identity from the world seed) on entities of the new kind
  `IdKind::Treaty`; `RegionInPlay` (8 bytes) declared by `Reach.h` and written here, so the reach
  system can read it without ever learning what a war is; `DiplomacyTypes::Declare`,
  `DiplomacyRules` (500 per mille at contact; a year warms by 40 for a shared culture and 15 per
  road across the border, and cools by 8 per adjacent region pair and 20 per region the larger
  holds over the smaller; pact at 750, peace at 450, rivalry at 200, with 60 of hysteresis), events
  ContactMade, StanceChanged, RegionContested, `DiplomacySystem` (LOD World, after Factions: count
  who touches whom and how long each border is by walking the region graph in region order, warm
  and cool, turn the stances, and mark the weaker side's border regions in play wherever there is
  war), `RelationBetween` (either way round), `NeighboursOf`, `MeasureDiplomacy` (relations by
  stance, regions in play, events by kind, and the bad - a relation with a polity that is gone, A
  not below B, a warmth or stance out of range, a contested region its supposed holder does not
  hold - with a digest of every relation in index order then every contest in region order).
  `ReachSystem` gains `ObserveContest`, `AnnexCost` and `RegionAnnexed`: ground put in play is
  taken at the border rather than from the seat, so a polity's reach does not bind a war.
- Tests (4): two powers on one world found, grow, meet, and hold exactly one relation for the pair
  whichever side is asked; a long border between unequal neighbours cools to war, the weaker side's
  regions go in play, and the stronger takes them one year at a time, every annexation naming the
  polity it was taken from; with every drift silenced, a stance holds at the bar exactly and turns
  only once the warmth has passed the edge by the hysteresis, a pact survives one bad year, war puts
  ground in play and peace takes it straight back out; one power alone is nothing to anybody and
  annexes nothing, the lookups refuse a pair that makes no sense, and two worlds of one seed keep
  the same relations year for year; determinism, snapshot continuity, frozen treaty digest `9f07d235c61d3712`
  after 100 years (4 contacts, 5 stances turned).
- Decision: ADR-0061.

### 07.07 Politics in the chronicle - VALIDATED (headless)

- Delivered: `PoliticsHistory.h/.cpp` - `PoliticsChronicleRules` (what is recorded: foundings and
  endings, empty seats and disputed successions, laws at a bound, revolts, contacts and the two ends
  of the diplomatic scale, annexations; sixteen records a region a year at most),
  `PoliticsChronicleState`, `PoliticsChronicleTypes::Declare`, `PoliticsContext` (carrying an
  optional `EconomyContext` so the topmost describer speaks for every layer under it),
  `PoliticsChronicle` listener, `NamePolity` ("the polity of Edavaken"), `NameFaction`,
  `DescribePoliticsEvent` giving each of the twenty-one politics events its own sentence after the
  year and the age, `ExportChronicleWithPolitics`, `ExportWhyWithPolitics`, `CheckPoliticsChronicle`.
- Tests (3): every political event of forty years has a line of its own - prefixed by the year and
  the age, never falling back to the generic event text, never naming a bare index where a name was
  meant - while the events of the layers below keep their own words through the same describer; only
  what a century would remember is recorded (1838 political events leave 30 records), a settled
  succession is never among them, every recorded law stood at one of its own bounds, every line of
  the chronicle ends in a full stop, and the why of an annexation runs back through the causes each
  system wrote; determinism, snapshot continuity, and the chronicle text of a restored world
  identical to the original; frozen text digest `2082522228252ab5` after 100 years (80 records, 4301 lines).
- Decision: ADR-0062.

### 07.08 Phase 07 gate - VALIDATED (headless)

- Delivered: `Tests/Politics/Test_PoliticsGate.cpp` - AELVOR at 256 after 300 years of pre-history,
  its two most peopled regions detailed (a world with one polity has no diplomacy, no war and no
  ground that can change hands), and every Phase 04, 05, 06 and 07 system running for 500 years.
  Every decade the invariants of all four phases hold: persons consistent with the counts, no astray
  membership, standing over the living and free only, bonds and strata sound, customs within their
  bounds, every cause resolving in the log, nothing stale or orphaned in the economy, a market
  wherever a stock is, every price within its bounds, every ration at most a full one, no bad road -
  and, new here, no polity ruling from ground it does not hold, no region demanded of by nobody,
  every ruled region carrying the authority of its master, no line disagreeing with its polity, no
  faction in ground its polity does not hold, no relation with a power that has ended, the regions
  held equal to the regions ruled, and every record of all four chronicles described and
  era-consistent. Frozen: world `2ab8cc1ac3511587` at year 250, `3fa464fbbbad5fe6` at year 500,
  log `9dee76991a6bc9c8`, chronicle text `a4e5ee1fb64db8ab`. A snapshot at year 250 restored into a fresh
  world runs to the same year 500, the same log and the same text.
- Found by the gate, and only by running everything at once for five centuries:
  1. A region freed by a slip (07.03) or a revolt (07.05) went on being assessed for a year,
     because the law system runs before the systems that free ground. Whoever takes the ground away
     now cancels the demand on it; what it already owes it still owes.
  2. A polity whose capital was annexed (07.06) went on standing, ruling through a council that sat
     in another realm. The rule that resolves it makes the other three consistent: **a seat cannot
     be taken** - it does not slip for want of hold (07.03), no faction rises in it (07.05), and no
     war puts it in play (07.06). Taking a capital is a siege, and a siege is Phase 08.
  3. A polity that lost its seat inside its founding grace was kept alive by that grace. Losing a
     capital is not a failure to grow, so a seat lost now ends a polity at once.
- Decision: ADR-0063.
## 12. Phase 08 - MILITARY: task breakdown

Broken down on the closing of Phase 07. Phases 09-20 are broken down as each previous
phase closes.

| Task | Content | Test kind |
|---|---|---|
| 08.01 | `VaelenMilitary` module; a levy raised from a polity's people and paid out of its treasury; ArmyInfo on entities of kind Army; MeasureArmies | unit, deterministic |
| 08.02 | Marching: an army moves on the region graph, one hop a season, and costs grain where it stands | unit, integration with 07.03 |
| 08.03 | Battle: two armies in one region resolve by strength, ground and a stream drawn from the world seed; losses in persons where the region is detailed | unit, deterministic, edge |
| 08.04 | Siege: an army before a seat; a capital taken only here, and what that does to the polity of 07.01 | integration with 07.01 and 07.06 |
| 08.05 | War as a thing with a beginning and an end: aims, exhaustion, terms; the stance of 07.06 follows it rather than leading it | unit, integration |
| 08.06 | What war costs the living: the dead, the displaced, the harvests taken, the standing of those who fought | integration with 04.x and 06.02 |
| 08.07 | War in the chronicle: levies, marches, battles, sieges, terms; the why of a lost province | text, deterministic |
| 08.08 | Phase 08 gate: 500 years at 256 with every Phase 04 to 08 system, invariants every decade, frozen digests; Phase 08 closed against section 2 | long-duration |

Every task ends with the usual report block, the docs refreshed and a commit.

### 08.01 Levies and armies - VALIDATED (headless)

- Delivered: `Source/VaelenMilitary` (seventh kernel module: `VaelenMilitary.Build.cs` depending on
  Core and the six kernel modules; `CMakeLists.txt` with the explicit source list; `MilitaryApi.h`;
  the Unreal-facing `VaelenMilitaryModule.cpp` excluded from the headless build; listed in
  `Tools/kernel_modules.txt`, `Vaelen.uproject` and both targets), `Armies.h/.cpp` - `ArmyInfo`
  (48 bytes: polity, where it stands, men, grain given last year, years gone hungry, the ticks of
  raising and disbanding, identity from the world seed) on entities of kind Army, `RegionLevy`
  (8 bytes: who called them up, men away) on the region, `ArmyTypes::Declare`, `ArmyRules` (20 men
  per thousand living at a full hold, nothing from a region held under 300 per mille, 3 grain a man
  a year, a levy under 60 men is not worth calling, 400 per mille lost in a year unfed, three years
  hungry and what is left goes home, one host a polity), events ArmyRaised, ArmyDisbanded,
  ArmyStarved, `ArmySystem` (LOD World, after Diplomacy: send home what has no polity or no war
  left, feed what stands out of the treasury, let what cannot be fed melt, then raise a host where
  there is a war and none stands), `ArmyOf`, `ArmiesOf`, `LevyOf`, `MeasureArmies` (armies standing
  and gone, men under arms, men the regions say are away, regions levied, grain eaten, events by
  kind, and the bad - an army of a polity that is gone, standing in ground it does not hold, with no
  men, or a levy owed to nobody - with a digest of every army in index order then every levy in
  region order).
- Tests (4): a world at peace has nobody under arms however rich; war comes and with it a host that
  stands at its polity's seat, and what the regions say is away is exactly what is under arms, with
  no region giving men it does not have and none held under the floor giving any; a host whose
  treasury is emptied is not disbanded by an order - it melts, its men walk home, and no region is
  left owing men to nobody; a polity at peace never calls anybody up, a polity bears one host at a
  time, the books balance every year for twenty years running, a host outlives neither its polity
  nor its war, and two worlds of one seed call up the same men in the same years; determinism,
  snapshot continuity, frozen armies digest `028ec9ea8f5092f7` after 100 years (2 levies called, 254 men).
- Decision: ADR-0064.

### 08.02 Marching - VALIDATED (headless)

- Delivered: `March.h/.cpp` - `MarchOrder` (16 bytes: the region it is marching on, hops still to
  walk, hops walked since it was raised, whether it is standing on its aim) on the army entity,
  `RegionForage` (8 bytes: grain taken off it last year, consecutive years a host has stood on it)
  on the region, `MarchTypes::Declare`, `MarchRules` (four hops a year - one a season, nothing
  further than twelve hops marched on, 2 grain a man a year taken off the ground, 60 per mille of
  hold cost to a ruler an enemy host is standing on), events ArmyMarched, ArmyForaged, ArmyArrived,
  `MarchSystem` (LOD World, after Armies: a breadth-first walk of the region graph from where the
  host stands gives the nearest enemy ground - ties to the lower region index, so the road is the
  same on every run - then up to four hops of the shortest way towards it, then the host eats off
  the region it ends the year on and loosens the grip of any ruler it is standing on), `OrderOf`,
  `ForageOf`, `MeasureMarches` (hosts under an order, arrived, idle, abroad, hops walked, regions
  foraged, grain taken, events by kind, and the bad - an order left on a host that went home, an
  aim that is not enemy ground, an arrival that is not where the host stands, grain taken off
  ground nobody stood on - with a digest of every order in army index order then every forage in
  region order). `MeasureArmies` relaxed accordingly: where a host stands is the march's business,
  and a marching host is on enemy ground on purpose.
- Tests (4): a host walks no faster than a hop a season and, while its aim does not change, gets
  strictly closer to it every year until it is standing on it; a host eats off the ground it ends
  the year on, ground nobody stood on is not eaten, and a ravenous host strips a region's common
  stock to nothing, so the grain really leaves the world rather than being counted twice; a host
  with no hops to give never leaves the seat it was raised at, one that cannot see past its own
  ground marches on nothing, one that takes nothing takes nothing, a host that went home is under
  no order, and the lookups refuse what does not exist; determinism, snapshot continuity, frozen
  marches digest `ae71515bd66bae56` after 100 years (16 hops walked, 9 marches).
- Decision: ADR-0065.
- Amended by 08.03: the aim rule as first written sent every host to the nearest ground an enemy
  ruled, which is the province on its own side of the border, so two powers were at war for two
  hundred and forty years without their hosts meeting once. A host now marches on the nearest ground
  an enemy host is standing on, read live so that a host that marched earlier the same year is
  marched on where it is now, and falls back on nearest enemy ground only when no host is in reach.
  `MeasureMarches` checks the aim against both. Marches digest refrozen to `2956e5ee3a48ec46`
  (6 hops walked, 2 marches).

### 08.03 Battle - VALIDATED (headless)

- Delivered: `IdKind::Battle`, `Battle.h/.cpp` - `BattleInfo` (64 bytes: the ground, the two polities
  and their two armies, the men each brought and each lost, the winner, what the ground was worth,
  the tick, an identity from the world seed) on entities of kind Battle, written once and never
  changed because a battle is a thing that happened; `BattleTypes::Declare`, `BattleRules` (300 per
  mille at a full hold for fighting on your own ground, a swing of 150 per mille either way from the
  stream, 350 per mille of the beaten host lost and 120 of the winner, a loser left under 350 per
  mille of the winner is gone), events BattleFought, ArmyBroken, ArmyRetreated, `BattleSystem` (LOD
  World, after Marching: in every region where two hosts of polities at war stand, the first pair in
  army index order settles it - strength, the defender's hold, and two draws from a stream fixed by
  the world seed and the tick; the fallen of both sides leave the levies of the regions that gave
  them; a broken host is disbanded where it stands and a beaten one falls back on the nearest
  neighbouring region its own polity rules and loses its marching orders), `BattleOf`, `BattlesIn`,
  `MeasureBattles`. Two supporting changes: `ReleaseLevy` lifted out of `ArmySystem` as the single
  way men ever leave an army - going home, drifting away unfed, or falling - and `WarPairs` lifted
  out of the march, so who is at war with whom is read one way.
- Defect closed in 08.01: a region whose men were already away for one polity could be levied again
  by whoever next held the ground, which wrote over the first claim; when that first army was
  destroyed its men could not be found, and the count of men away stopped matching the count of men
  under arms. Such a region now gives nobody, and every release is checked to the man with an ensure.
- Tests (4): two hosts on one ground settle it, every record is a battle between two powers on ground
  that exists with a winner that was there and neither side losing men it did not bring, the loser
  loses the greater share, every battle ends in a retreat or a breaking and nothing it does breaks the
  books of 08.01 or the orders of 08.02; with no ground and no luck the bigger host wins and a tie
  goes to the side that did not have to come, and with the ground made decisive the bonus is the
  defender's alone; a host that never breaks always falls back, one that always breaks and loses every
  man doing it leaves no region owing men to nobody, and the lookups refuse what does not exist;
  determinism, snapshot continuity, frozen battles digest `7a8c0c2222568ac7` after 100 years
  (75 fought, 2186 fallen).
- Decision: ADR-0066.

### 08.04 Siege - VALIDATED (headless)

- Delivered: `Siege.h/.cpp` - `SiegeInfo` (32 bytes: the polity sitting before it and its host, the
  polity whose seat it is, consecutive years pressed, the wall in per mille, times the seat has been
  stormed, the tick the present siege was laid) on the seat's region, outliving the siege because a
  wall that has been breached stays breached; `SiegeTypes::Declare`, `SiegeRules` (a whole wall is
  1000 per mille, a host under 60 men cannot shut a seat in, a hundred men bring down 250 per mille a
  year, nothing at all comes down the year the host arrives, 120 per mille mended a year when nobody
  is sitting before it), events SiegeLaid, SiegeLifted, SeatTaken, `SiegeSystem` (LOD World, after
  Battles: press every siege a host is sitting on, mend every seat nobody is sitting on, and hand over
  the seats whose walls have gone - belonging written on the region itself, and the authority of
  07.03 reset to nothing so the taker earns its grip back), `SiegeOf`, `MeasureSieges`.
- Tests (4): sieges are laid and lifted, none is ever pressed by nobody, and a seat that falls changes
  hands and its holder is dissolved the next year by 07.01, which is the whole phase joined up - a levy
  called, marched onto the enemy host, a battle, a host destroyed, a capital invested and stormed, and
  a power gone; a wall never rises while a host sits before it, never stands taller than whole, and is
  mended by exactly the rule's amount in a year nobody is there; a host too small never invests
  anything however long it stands, and a seat that can be invested but never breached keeps a whole
  wall through sixty years of war; determinism, snapshot continuity, frozen sieges digest `{SH}`
  after 100 years ({SS} seat stormed, {SL} sieges laid).
- Decision: ADR-0067.

### 08.05 War as a thing with a beginning and an end - VALIDATED (headless)

- Delivered: `War.h/.cpp` - `WarInfo` (64 bytes: the two sides, years run, men each has lost, what it
  has worn each of them down to in per mille, capitals that changed hands in it, the winner, the ticks
  it began and ended, an identity from the world seed) on entities of kind War, outliving the fighting
  because a war that has ended is a thing the world remembers; `WarTypes::Declare`, `WarRules` (60 per
  mille of exhaustion a hundred men lost, 20 a year for the war simply going on, 400 for a capital
  lost, a side worn to 700 takes any terms, two worn to 450 make a white peace, no war ends in the
  three years it began, a peace is written at 450 warmth), events WarBegan, WarEnded, `WarSystem` (LOD
  World, after Sieges: open a war for every relation that has turned to one, hold the stance at war
  while it runs, wear both sides down with what the year cost them, and write the peace when one of
  them has had enough), `WarOf`, `WarBetween`, `MeasureWars`.
- Defect closed, from the adversarial review and reproduced there: a relation outlives the polities in
  it (07.06 keeps it as a record) and 07.06 only ever revisits pairs whose ground still touches, so a
  war stance left standing over a dissolved polity was read as a live war for ever after - the
  survivor kept a host raised and fed it out of its treasury against an enemy that no longer existed,
  which drained the same treasury 07.03 spends on holding provinces. A war ends when a side does, and
  a war stance over a polity that is gone is written back to peace.
- Tests (4): wars open when a relation turns, the count begun is the count running plus the count
  over, a running war holds its relation at war and an ended one leaves it at peace warm enough that
  07.06 will not turn it straight back round; every ended war either lost a side or ran its least
  years and wore somebody past willing, and a war somebody won is one the other side could not go on
  with; a war nobody will agree to stop only ends when a side does, one neither side has the stomach
  for ends the moment it is allowed to, and the lookups refuse what does not exist; determinism,
  snapshot continuity, frozen wars digest `{WH}` after 100 years ({WO} wars over, {WF} fallen).
- Decision: ADR-0068.

### 08.06 What war costs the living - VALIDATED (headless)

- Delivered: `LevyEnd` and the `LevyReleased` event on `ReleaseLevy`, one per region a release touched,
  so that a higher layer can tell men who walked home from men who fell; `Toll.h/.cpp` - `RegionToll`
  (16 bytes: men of the region who did not come back, men who did, people who left, years a war cost it
  anything) on the region, `TollTypes::Declare`, `TollRules` (a host must sit two years before anybody
  leaves, 30 per mille of the region a year after that, a region under forty people loses nobody),
  events WarDead, PeopleFled, `TollSystem` (LOD World, after Wars: the fallen struck out where they
  came from - real persons where the region is simulated person by person, people off the count where
  it is not - the standing of those who came home, and the flight of people who will not live under a
  host), `TollOf`, `MeasureToll`. In VaelenSociety, `PersonService` declared beside the standing it
  weighs, `StandingSystem::ObserveService`, and `StandingScore` given the wars a person has come home
  from - worth something, and only so far.
- Tests (4): men fall, the regions that gave them bury them, every death recorded is a death in a
  region and the sum of what the regions say they lost is what the world says it lost; service is
  worth a fixed amount per war up to a cap and nobody carries more wars than the world has fought;
  people who leave a region arrive in another one and every flight names where it went, a people that
  will not be moved is not moved though it still loses its men, and the lookups refuse what does not
  exist; determinism, snapshot continuity, frozen toll digest `bcb49ab4dbd74565` after 100 years
  (1847 fallen over 39 regions).
- Decision: ADR-0071.

### 08.07 War in the chronicle - VALIDATED (headless)

- Delivered: `MilitaryHistory.h/.cpp`, the shape of 07.07 one layer up - `MilitaryChronicleRules` (which
  kinds are kept, and the marks a toll must pass to be worth remembering: a region losing two or three
  men is not history, a region losing eight in a year is the year it is remembered for),
  `MilitaryChronicleState`, `MilitaryChronicleTypes::Declare`, `MilitaryContext` (every military type
  plus, optionally, the politics context, so that a polity is named by its seat rather than its
  number), `MilitaryChronicle` listener over ArmyRaised, ArmyStarved, BattleFought, ArmyBroken,
  SiegeLaid, SeatTaken, WarBegan, WarEnded, WarDead and PeopleFled, `NameArmy`, `NameWar`,
  `DescribeMilitaryEvent` (a sentence for all seventeen military events, stamped with the year and the
  age in the same hand as every layer below, and falling through to the politics text for everything
  else), `ExportChronicleWithMilitary`, `ExportWhyWithMilitary`, `CheckMilitaryChronicle`.
- Causes chained, so the why of a lost province is a chain and not a single line: a battle publishes
  first and hands its event id to the levy releases it caused and to the breaking or the falling back
  that followed, and a burial in a region names the release that reported the fallen. A burial now
  walks back three steps - "Kratfa buried one of its own, because one man of Kratfa did not come back,
  because the polity of Eva won a battle in Zakru".
- Tests (4): the chronicle keeps what a century would remember and every record has a sentence, sits
  in the era it happened in, and names a region unless it is a war; every one of the four hundred and
  eighty-four military events of a sixty-year war reads as a sentence stamped with its year, a storm
  names both polities, and a burial walks back three steps to the battle that caused it; a chronicle
  that keeps nothing keeps nothing though the war still happens, one allowed a line a region a year
  drops the rest and says so, and a toll too small to be news is not news though the people still
  died; two worlds of one seed write the same chronicle, word for word, frozen at
  `88eee3886fdd6d57` over 241 records.
- Decision: ADR-0072.

### 08.08 Phase 08 gate - VALIDATED (headless), and Phase 08 closed

- Delivered: `Tests/Military/Test_MilitaryGate.cpp` - five centuries at 256 with every Phase 04 to 08
  system running, the two most peopled regions simulated person by person, every invariant of every
  military measure checked each decade along with the Phase 07 ones under it, a snapshot at year 250
  reloaded and replayed to the same year 500, and four frozen digests: state at 250 and at 500, the
  event log, and the whole chronicle as text.
- Four defects the gate found, all closed:
  - A snapshot of year 250 replayed to year 500 gave a different world. The worst kind of defect this
    project can have, and the reason a gate exists.
  - `MeasurePolities` counted a polity whose seat had just been stormed as incoherent. It is not: 08.04
    can take a seat, and 07.01 dissolves what has lost one on its next tick. Split out as `Doomed`.
  - The same for a polity whose ruler had just been killed in a war, which 08.06 can now do to anybody.
    Split out as `Bereft`; `Bad` keeps its meaning, which is incoherence.
  - A host kept a marching order on ground the enemy had just left - beaten and fallen back, destroyed,
    or a capital that had just changed hands. An order to march on nothing. The war, the siege and the
    battle each now clear the orders they invalidate.
- Phase 08 closed against section 2: all six Linux presets green with every gate (92 CTest entries
  each), purity 136 files 0 violations, clang-format clean, every file of the phase VALIDATED, every
  system with unit, integration, deterministic, edge and long-duration tests, and an ADR for every
  architecture decision (ADR-0064 to ADR-0073).
- Decision: ADR-0073.

## 12b. Phases 09-20: notes

 Fixed points already in the code: `IdKind` values for Region, Tile, River,
ResourceDeposit (Phase 02), Culture, Language, Religion, Person, Family, Organization
(Phases 03-05), Item, Building, Settlement, Market, Route (Phases 06, 09), Polity, Law,
Army, War, Faction, Treaty, Battle (Phases 07-08), Document, Map (Phase 12); `VAELEN_SAVE_FORMAT_VERSION`
(Phase 16); `Config/DefaultEngine.ini` and `DefaultInput.ini` note that the game engine
class and Enhanced Input mappings arrive in Phase 10.

## 13. Phase 09 - INFRASTRUCTURE: task breakdown

Broken down on the closing of Phase 08. Phases 10-20 are broken down as each previous
phase closes.

What already exists, and what this phase is therefore not: 06.04 gave the world routes
between regions and settlements where they meet, as artefacts of trade - a route opens
because a price gap opened and closes because nothing crossed it. 05.05 gave councils a
granary as a number on a region. Phase 09 does not replace either. It gives the world the
things people actually build and keep - buildings that cost goods and labour and decay
when nobody minds them - and makes the routes and the granaries of the earlier phases the
first two examples of it.

| Task | Content | Test kind |
|---|---|---|
| 09.01 | `VaelenInfrastructure` module; `BuildingInfo` on entities of kind Building - what it is, where it stands, who raised it, what it cost, and its state of repair; raised out of the goods of 06.01 and the labour of the people; `MeasureBuildings` | unit, deterministic |
| 09.02 | What a building does: a granary that holds grain against a famine (folding in the `RegionStores` of 05.05), a mill that lifts the harvest of 06.02, walls that raise the wall of 08.04. A building is the reason a number moves, never a number of its own | integration with 05.05, 06.02 and 08.04 |
| 09.03 | Settlements as places rather than as marks on a trade route: a size that grows with the people and the traffic, the buildings it holds, and the first thing on the map that is smaller than a region | integration with 06.04 and 04.x |
| 09.04 | Roads as things that are built and kept: a route of 06.04 becomes a road with a state, built with goods and labour, cheapening what crosses it, and falling back to a track when nobody keeps it | integration with 06.04 |
| 09.05 | Decay: everything built falls down unless it is kept, at a rate set by what it is, by the weather of 02.x and by the wars of 08.x; ruins as a thing the world remembers and can build on | unit, long-duration, edge |
| 09.06 | Logistics: what a road is worth to an army (08.02 marches further on one and eats less beside it) and to a polity (the word of 07.03 carries further and costs less along one) | integration with 07.03 and 08.02 |
| 09.07 | Infrastructure in the chronicle: a granary raised, a road cut, a mill fallen in; the why of a famine that a granary would have stopped | text, deterministic |
| 09.08 | Phase 09 gate: 500 years at 256 with every Phase 04 to 09 system, invariants every decade, frozen digests; Phase 09 closed against section 2 | long-duration |

Every task ends with the usual report block, the docs refreshed and a commit.

The rule the phase is written to: **a building is never a number the simulation reads
instead of the world.** A granary does not make a famine less likely; it holds grain, and
the famine of 06.02 finds the grain there. A road does not make an army faster; it lowers
the cost of a hop that 08.02 already walks. Anything that cannot be expressed as a thing
that holds, lowers or raises something an earlier phase already computes does not belong
in this phase.

## 14. Phase 10 - PLAYER: task breakdown

Broken down on the closing of Phase 09. Phases 11-20 are broken down as each previous
phase closes.

What this phase is not. The player is not a new kind of thing. Nine phases have built a
world of people who are born, eat, work, are bound and freed, marry, hold office, march
and die, and the player is ONE OF THEM - a marker on an existing person of a detailed
region, not an entity with its own rules. Everything the player does goes through a
system that already owns that part of the world; nothing is written into the world from
outside the simulation. That is what makes a replay of a played life possible at all, and
it is the whole architectural content of the phase.

| Task | Content | Test kind |
|---|---|---|
| 10.01 | `VaelenPlayer` module; the player as a marker on one existing person (04.01) of a detailed region, with the rule that removing the marker leaves a world that runs on unchanged; `MeasurePlayer` | unit, deterministic |
| 10.02 | The enslaved start: the player begins bound (05.04), on the ground of the mining colony, with the standing 05.02 gives someone in that condition and the family 04.03 gives them - a place in a world, not a character sheet | integration with 04.03, 05.02, 05.04 |
| 10.03 | The player's grain: the person the player is runs at the finest LOD the scheduler has, while the world around them runs at the year; what that costs and what it must not change | unit, deterministic, edge |
| 10.04 | Intent as commands: a queue the player submits to, validated against the world and applied by a system INSIDE the simulation. Nothing is ever written into the world from outside, so a recorded command stream replays to the same life | unit, edge, deterministic, replay |
| 10.05 | What the player can do: work, rest, eat, move, speak, give, take - each a command that costs time and changes the world only through the system that already owns that change | integration with 04.04, 06.01, 05.04 |
| 10.06 | What the people around the player make of them, built from what the player actually did (the event log) and from the standing of 05.02 - never from a dialogue tree | integration with 05.02, 04.03 |
| 10.07 | The player in the chronicle: a life as records, and the why of anything that happened to them walked back through every layer below | text, deterministic |
| 10.08 | Phase 10 gate: a world at 256 with the player placed and driven by a recorded command stream for a lifetime, every invariant of every phase each decade, frozen digests, and the command stream replayed to exactly the same life | long-duration, replay |

Every task ends with the usual report block, the docs refreshed and a commit.

The rule the phase is written to: **the player is a person the world already had.** Any
command that cannot be expressed as something a person in that world could do, applied by
the system that already owns it, does not belong in this phase. And the test that keeps
it honest is the replay: a recorded stream of commands, applied to the same seed, gives
the same life. A player who can write to the world from outside it cannot be replayed,
and a world that cannot be replayed is not this project.

The engine-facing part (the game engine class and the Enhanced Input mappings the
`Config/` files already note for this phase) stays UNVERIFIED until the Phase 13
presentation work, as every engine-facing file in the project has since Phase 00.

## 15. Phase 11 - MINING COLONY: task breakdown

Broken down on the closing of Phase 10. Phases 12-20 are broken down as each previous
phase closes.

What this phase is. Ten phases have built a world that runs at the year, with two regions
at a time simulated person by person because that is what a chronicle needs. The starting
place of the game is not that: it is one huge colony, simulated at full detail
continuously, with hundreds of people whose work, hunger, standing and quarrels are all
individual - and it has to run at that detail while the rest of AELVOR keeps its yearly
grain around it. Nothing new is invented for it. It is the same systems at a different
setting, which is the claim to be tested rather than asserted.

Three things learned in Phase 10 point straight at this phase. The scheduler's finer
grains work and cost what they should (10.03), but they have only ever run for ONE
person; a colony wants them for a region. The LOD bridge will take a person out of the
fine grain when it feels like it (the hold of 04.06, added when the gate found the played
person emigrated); a colony needs that decided by policy rather than by crowding. And a
bound person of a crowded region dies young (10.08), which is either this world being
harsh or the ration of 04.04 being wrong at that density - the colony is where that gets
settled.

| Task | Content | Test kind |
|---|---|---|
| 11.01 | The colony as a region the world keeps detailed: a LOD policy that holds it there rather than letting crowding decide, and what that costs per tick measured honestly | unit, deterministic, performance |
| 11.02 | A colony's people at the day: the finer grain of 10.03 for a whole region rather than one person, with the cost of it measured against the yearly world around it | integration with 10.03, long-duration |
| 11.03 | The work of a colony: ore out of the ground through 06.01 and 09.02, the deposits of 02.07 depleting as it is taken, and what a colony eats that it does not grow | integration with 06.01, 09.02, 02.07 |
| 11.04 | Who holds it: the bondage of 05.04 at colony scale, the overseers of 05.01, and the standing of 05.02 in a place where everybody's rank is the same work | integration with 05.01, 05.02, 05.04 |
| 11.05 | What a colony does to the people in it: the ration of 04.04 at that density, sickness, and whether the Phase 10 finding (a bound person dies young) is the world being harsh or the model being wrong | integration with 04.04, edge |
| 11.06 | The colony and the world: what it sends out, what it needs in, and the roads of 09.04 that carry both | integration with 06.04, 09.04, 09.06 |
| 11.07 | The colony in the chronicle, and the player's place in it: the start of 10.02 on the ground it was always meant for | text, integration with 10.02, 10.07 |
| 11.08 | Phase 11 gate: the colony at full detail for a century with the world around it at the year, every invariant of every phase each decade, frozen digests, and a played life inside it replayed | long-duration, replay |

Every task ends with the usual report block, the docs refreshed and a commit.

The rule the phase is written to: **the colony is the same systems at a different
setting.** Any behaviour it needs that cannot be had by configuring what Phases 04 to 10
already do belongs in one of those phases, as a rule they were missing, and not in a
special case for the colony. A colony with its own economy would be a second simulation,
and the project has spent ten phases not building one of those.

## 15b. Phase 11 closed

Closed against section 2 on 2026-09-09: CI run 113 green on all nine jobs
(six Linux presets, clang-format, Windows MSVC, macOS AppleClang) at 6be319f;
the eight phase gates green locally in one run (GATES-DONE 0 failing); purity
173 files, 0 violations; determinism tests for every system of the phase and
frozen digests on the gate; no file carrying STATUS: INCOMPLETE; ADR-0090 to
ADR-0095 for every architecture decision.

What the phase established, one line per task:

| Task | What it settled |
|---|---|
| 11.01 | A region the world keeps detailed by policy rather than by crowding, and what that costs, measured |
| 11.02 | Its people live at the day while the world keeps the year, and a year of days sums to the year exactly |
| 11.03 | They lift ore from a seam that runs out, credited through `AddStock` and nothing else so the chronicle can tell it |
| 11.04 | Founded bound, because bondage cannot GROW into a colony, and held by the colony because no elite could hold that many |
| 11.05 | The bond does not shorten a life; the ground does |
| 11.06 | The world cannot feed a colony - AELVOR is a subsistence world - so a colony feeds itself |
| 11.07 | What the world does with no event behind it cannot be remembered |
| 11.08 | A gate has to be full of what it claims to measure |

The two rules the phase paid for and wrote down:

- **A rule is fixed when the system is built; a fact has a date.** Anything that
  BEGINS during a world's life must be a component the system finds by looking.
  Paid for three times before it was written: `ProductionRules::MinedRegion`
  starved a region through three centuries of pre-history, `LodRules::Held`
  emptied the region it was meant to keep, and `MiningRules::Region` mined
  nothing because a harness cannot know a region before it builds its systems.
- **A gate has to be full of what it claims to measure.** Read the volume before
  the verdict. Paid for twice: the Phase 10 gate spent three quarters of itself
  refusing intents at a corpse, and the Phase 11 gate spent nine tenths of its
  century with nobody played. Both passed their first run.

The thirteen PROTOTYPE files of the phase, and their limits, as section 2
requires them to be named:

`Source/VaelenColony/{ColonyApi.h, Mining.h, Mining.cpp, Holders.h,
Holders.cpp, ColonyHistory.h, ColonyHistory.cpp}` and
`Tests/Colony/{Test_Mining, Test_Holders, Test_Toll, Test_Supply,
Test_Chronicle, Test_ColonyGate}.cpp`.

- **A colony is founded by a caller, not by the world.** Nothing in AELVOR
  decides to send people to the ore. The phase gives a colony everything it
  needs to BE one and nothing that makes one happen; that belongs to Phase 12
  or to a scenario.
- **Overseers are not unseated when a sitting member is later bound.** Measured
  at two of twenty-four after three years. Whether an institution should is a
  Phase 05 question, and the test measures the drift rather than asserting it
  away.
- **A colony's supply is its own fields.** 06.04 carries about a fiftieth of
  what a colony eats. A colony provisioned from outside would need the dues of
  07.02, which is Phase 12.
- **`MeasureHolding` walks every person of a region on each call.** Fine for a
  test and on no tick path, but it is not a runtime query.

Two defects the pre-push re-read found, neither reachable by any test in the
phase, both fixed before the push: the coarse branch of 06.02 still zeroed a
mined region's harvest (the 11.06 defect surviving in the half that had not
been fixed, unreachable because 11.01 holds a colony detailed), and
`Society::BindPerson` accepted a Holder equal to the person.

## 16. Phase 12 - GAMEPLAY: task breakdown

Broken down on the closing of Phase 11. Phases 13-20 are broken down as each
previous phase closes.

What this phase is not. 10.05 already gave seven verbs - work, rest, eat, move,
speak, give, take - and every one goes through the system that owns the change.
Reading before writing showed something more: `Doings::Do` takes a PERSON INDEX,
not "the player", so the verbs are already anybody's. What is the player's is
the plumbing around them, the intent queue and `PlayerOrderSystem`.

So this phase does not add a second way to act. It adds the two things a player
has that a simulated person has never needed: a head that holds less than the
world does, and a name that travels further than they do.

A first reading of this said the world was full of omniscience: thirty-one files
read `Log().All()`, and two of them - `Regard.cpp:95` and `Decisions.cpp:91` -
decide what somebody believes. Reading FURTHER, past the line that opens the
loop, says the opposite, and the correction is the more useful finding.

`Regard.cpp` walks back only to the current tick and stops, takes only acts
AIMED at somebody (work and eating are "nobody else's business" in its own
words), and records the opinion on the person who was acted upon. That is
already exactly "what reached them". `Decisions.cpp` reads droughts within a
memory window - a council knowing the weather in its own region.

So nobody in AELVOR is omniscient. The gap is the other way round, and it is
narrower and more interesting: **an opinion exists only about the played person**
(`PlayerRegard` lives on the played person, and 12.01 has just given unplayed
people acts of their own), and **nothing travels**. An opinion moves only between
the two people involved; nobody has ever heard anything second-hand. A
reputation is exactly what a world gets when what happened to one person reaches
a third, and this world has no way at all for that to happen.

| Task | Content | Test kind |
|---|---|---|
| 12.01 | `VaelenGameplay` module; a way for a person nobody is playing to act, using the verbs of 10.05 unchanged - what decides an unplayed person's intent is the phase's real question; `MeasureVerbs` | unit, deterministic |
| 12.02 | An opinion between any two people, and hearsay: what one person tells another about a third. 10.06 gives an opinion only about the played person and only to whoever was acted upon; this is the same idea for everybody, plus the one thing no layer has - something heard rather than suffered | unit, edge, integration with 10.06 |
| 12.03 | Documents: a thing that carries knowledge between people, outlives them, is copied, is lost, and is wrong when its writer was | integration with 03.07, 12.02 |
| 12.04 | Maps as the one document the world can check: what a person believes about ground they have not walked, and how it is wrong | integration with 02.x, 12.03 |
| 12.05 | Reputation beyond the region: 10.06 gives what the people around somebody make of them; this carries it on the roads of 09.04 and decays with distance and time | integration with 10.06, 09.04 |
| 12.06 | Consequences: what a polity, an organisation or a family does about somebody whose repute has reached them, through the systems that already act (07.02 dues, 05.05 decisions, 05.04 bondage) | integration with 05.05, 07.02 |
| 12.07 | Gameplay in the chronicle: what was known, by whom, and when - the why of a decision walked back to what its maker believed rather than to what was true | text, deterministic |
| 12.08 | Phase 12 gate: a played life at 256 inside the colony with knowledge, documents and repute, every invariant each decade, frozen digests, replayed - and FULL: 14400 intents, not 1081 | long-duration, replay |

Every task ends with the usual report block, the docs refreshed and a commit.

The rule the phase is written to: **a person acts on what they believe, and the
world acts on what it has heard.** Anything that lets a player read the world's
true state, or lets the world react to something nobody could have told it, does
not belong in this phase. That is what makes a document worth forging and a
reputation worth minding, and it is the first time in twelve phases that the
simulation and somebody's picture of it are allowed to differ at all.

## 16b. Phase 12 closed

Closed against section 2 on 2026-09-10. Eight tasks, ADR-0096 to ADR-0103, an
eleventh kernel module (`VaelenGameplay`), no file carrying `STATUS: INCOMPLETE`,
purity 188 files and 0 violations, and the ten phase gates green in one run.

**The gate, and it is full.** A century at 256 with the mining colony at full
detail and its people living lives of their own; forty years played a day at a
time inside it, then replayed into a fresh world of the same seed:

| | |
|---|---|
| played intents | 14400 over two lives - one on every one of the 14400 days |
| acts in all | 327267, of which 67769 given and 1175 taken |
| opinions | 6939 people thought of, 55074 opinions held, 81911 tellings |
| the scale | best 175, worst -92 |
| names | 96 carried in 12 places, 88 of them from abroad, 3 roads at the furthest |
| judgements | 21 condemned, 1 pardoned, 10 still bound |
| chronicle | 82647 events of belief, every one with a sentence |
| replay | 14400 of 14400 intents answered identically; state, log, mining, fame, repute, judgement and belief digests all matched |

**The eight PROTOTYPE files and what each of them does not do**, as section 2
requires:

| File | What it is | The limit |
|---|---|---|
| `Living.h/.cpp` | a person nobody plays, acting through 10.05's own verbs | Speak, Give and Take only. Work, Eat and Rest are done in aggregate by 06.02 and 04.04 and doing them here would count a life twice (ADR-0096) |
| `Repute.h/.cpp` | an opinion between any two people, and hearsay | eight holders per person, oldest evicted; and `Repute` is their AVERAGE, which is why a name is not built on it (ADR-0100) |
| `Documents.h/.cpp` | knowledge that outlives its teller, is copied, is lost, is wrong | a document never changes its mind; nothing forges one by itself |
| `Maps.h/.cpp` | the one document the world can check | eight regions to a head, and walked ground pushes read ground out and never the reverse (ADR-0099) |
| `Fame.h/.cpp` | a name held by a place, travelling the roads of 06.04 | eight names to a place, dropped rather than faded - a per-year decay was written and could not be reached (ADR-0100) |
| `Judgement.h/.cpp` | what a place does about a name | bondage only. 07.02's dues are laid on a region and not on a person, so a polity cannot charge a thief more without an axis this world does not have (ADR-0101) |
| `GameplayHistory.h/.cpp` | the chronicle of what was BELIEVED | every chain measured is two steps, because nobody in AELVOR ever moves and a place only judges people standing in it (ADR-0102) |
| `Test_GameplayGate.cpp` | the phase gate | the living rate is 20 in a thousand rather than 12.01's 200, the one rule of the phase the gate moves, so that a colony of four thousand does not make eleven million acts |

**The one thing this phase built and could not feed.** `Player::Intent::Move`
exists, 12.01 does not use it, and until somebody can earn a name in one place
and stand in another, nobody is ever judged on a rumour. The machinery is built,
wired, chronicled and measured; the world gives it nothing to carry. That is the
first question Phase 13 or a later gameplay phase should be asked.

## 17. Current BUILD STATUS

```
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
VAELEN BUILD STATUS
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

PHASE       : 13 — PRESENTATION — KERNEL HALF DONE (12 of 12) · ENGINE HALF STARTED (13.06 of 3)
TASK        : 13.08f done — the viewer page is checked by CTest, not by me looking at it
CI          : run 151 on 46b275b — 9 of 9 GREEN. ADR-0111's 28 re-frozen digests
              hold on gcc, clang, AppleClang and MSVC, debug and release, as
              ADR-0120's 44 did in run 148. Both were recorded from
              linux-gcc-release alone.
DECIDED     : ADR-0120 FIXED (three fixes) · ADR-0118 decided, unchanged
              ADR-0111 FIXED - the ledger of a region closes for everything
              06.02 makes, eats, spoils and wears, and the world did not move
              a single unit doing it
OPEN        : ADR-0129 a road cannot be abandoned · ADR-0131 the log says how
              much crossed a road, not what it was
13.07c      : DONE AND SEEN. AELVOR stands in the editor with its biomes, its
              rivers and lakes, its 44 towns and the 90 roads between them, and
              it is the same world the headless kernel builds under Linux: 6459
              land tiles, ten biomes at identical counts, 36374 living.
              Getting there cost four defects, all mine, all in the drawing:
                - the land was multiplied by 700 cm per elevation unit, a
                  constant copied from VaelenAtlasActor where the value it
                  multiplies is 65536x smaller. Land sat 4.5 km above a 128 m
                  map. What looked like a continent all evening was the HOLE in
                  the sea where the land should have been;
                - the biome palette held eleven colours for twelve biomes and
                  started at the wrong one;
                - nothing in the project counted biomes, so neither could be
                  contradicted by any output;
                - the tile material was left unset by default, and the command
                  spawns its actor into an unsaved level, so every restart threw
                  the assignment away and looked like a rendering bug.
              Relief is now a fraction of the map's width, normalised to the
              highest land in the view: a number that cannot be wrong by three
              orders of magnitude. MapStats counts biomes, the atlas writes
              them, the actor logs them and the colours it painted.
DETERMINISM : and that build gave the best result of the day. ADR-0120 changed
              the road network on purpose; the editor and the headless tool then
              agreed on ELEVEN values at two sizes, roads included - 77 at 256
              where both said 78 this morning. Two builds of the same code
              agreeing proves the seed is the seed. Both halves moving together
              when the code changes underneath them is the actual property.
              ADR-0130.
STATUS      : PROTOTYPE (headless) / VALIDATED (UE 5.6, compiles, links and runs)

PROGRESS
█████████████████████████████ 13 of 21 phases closed (00-12) · Phase 13 kernel half done

CURRENTLY
→ The kernel half of Phase 13 is finished: 13.01 to 13.05, VaelenView as the
  twelfth kernel module, ADR-0104 to ADR-0108, View 18/18 and 215 checks under
  gcc-debug, gcc-release and clang-release.

    a century at 256 — 55177 people becoming 110474
    360 frames watched a day at a time — 12 carrying anything, 45 regions at most
    35432 bytes of delta against 2560320 of frames — fourteen per thousand
    the screen matched a fresh frame on ALL 360 days, not just the last
    50.9 s, the cheapest gate in the project: the view reads and never simulates

  The screen is checked every single day and not once at the end, because a delta
  that is right 359 times and wrong once shows the wrong world on the 360th and
  never recovers. ADR-0108.

→ An open question put to a person rather than decided alone. The chronicle can
  say what a region GREW and not what it ATE: measured, a region harvested 7329
  units of grain, its stores rose by six, and the log names none of the other
  7323. 06.02 writes stocks directly for spoilage and meals and publishes only
  Harvest and Shortfall. Routing it through AddStock is cheap in itself and
  moves the EVENT LOG DIGEST, which is frozen in eleven gates - a deliberate
  single-pass re-freeze, and somebody's call rather than mine. ADR-0111 and
  Tests/Economy/Test_Ledger.cpp have the numbers.

→ **13.06 IS DONE AND THE PROJECT HAS NO UNVERIFIED FILE LEFT.** The first
  UnrealBuildTool build of the whole kernel: 157 actions, 92.52 seconds, MSVC
  19.51 under UE 5.6, thirteen modules linked as DLLs, Result: Succeeded. The
  fourteen engine-side files that had carried STATUS: UNVERIFIED since the phase
  they were written in have been read by the toolchain they were written for.
  Nothing RAN - that is 13.09's gate - but the code the engine will compile,
  the engine has now compiled.

  It also refuted me inside an hour. I predicted a hollow build from four-phase
  stale .Target.cs files; UBT linked all twelve modules anyway because it builds
  what the uproject declares. ADR-0112 is rewritten against the log. The fourth
  defect this session found where this machine cannot look - the first three
  needed a wider CI matrix, this one needed a toolchain that does not exist on
  Linux at all.

→ **13.07a IS DONE, AND IT MOVED THE DAILY LOOP OFF THE ENGINE.** Two things,
  and the first is a finding rather than a file. `AVaelenAtlasActor` reads
  `Map.GetLayer(Layers.Biome)` straight out of the world because **a WorldView is
  regions and the coastline is not in it** — ninety-nine cells against six
  thousand four hundred and fifty-nine land tiles. Presentation cannot be asked
  to stop reaching past a boundary the boundary does not carry. So the view got
  the ground: `Vaelen/View/Land.h`, eight bytes a tile, no handle, no way back.
  ADR-0115.

  And `Tools/Atlas`: AELVOR generated, run and written out as JSON with no
  engine anywhere, built by all nine CI jobs and run by four CTest entries that
  read the file back rather than trusting an exit code. ADR-0116.

    Linux, GCC : year 420, 6459 land tiles, 65 peopled, 36374 living
    Windows, MSVC, inside UE 5.6 : year 420, 6459 land tiles, 65 peopled, 36374 living

  Determinism has been asserted by tests since Phase 00. That is the first time
  it has been WATCHED across the engine boundary, on two operating systems and
  two compilers.

→ **13.07b IS DONE, AND AELVOR HAS BEEN LOOKED AT.** `Tools/Viewer/Atlas.html`
  draws the world from the JSON of 13.07a and from nothing else - relief by
  slope shading, biomes, rivers, the shelf, region borders, settlements, every
  tile readable on hover. The first screenshot of this project was cubes on a
  plate. This is a continent with ice caps, mountain ranges that run, biome
  bands by latitude, an eastern archipelago and fifty-two towns on it. The open
  question about the generator is answered: **the terrain has shape.**

  It is NOT `VaelenPresentation` - that is now 13.07c, engine-side - and
  ADR-0113's C4251 decision stays open, because MSVC never reads a web page.

→ And the equilibrium's "84 of 126 regions peopled" is not a third of the world
  lying empty. The forty-two that never take anyone have a **median size of 3
  tiles** against 301 for the rest - they are offcuts of the region partition
  along the coast, not bad land. Any per-region statistic on the page is diluted
  by them: "55 peopled of 126" says 55 of the 84 regions that could ever hold
  anyone. No threshold is introduced to make the number read better; the
  observation is written down instead. ADR-0127.

→ **AELVOR SETTLES, AND HOLDS FOR NINE HUNDRED YEARS.** Every gate stops at four
  or five centuries; nothing had ever run this world further. Fifteen centuries
  at 256, in 275 s, with assertions on:

    year  250    31 872 alive, 22 regions peopled, 36 towns
    year  600   202 373 alive, 84 regions peopled, 60 towns
    year 1500   203 791 alive, 84 regions peopled, 65 towns

  Population climbs for six centuries and then holds within three per cent for
  nine hundred years. Nothing was capped: it is a carrying capacity emerging
  from land, harvest, hunger and death. One seed, so not a gate - but the first
  thing this project has ever learned about its own long run. ADR-0126.

  **And it corrected me inside the hour.** ADR-0118 had ended on "the towns of
  AELVOR are mostly, and always were, empty", built entirely on measurements
  taken at year 420. At year 1500 not one town stands in an empty region: the
  abandonment rule does clear them, it just takes centuries. What survives is
  narrower and still real - traffic founds a town without asking whether anyone
  lives there - and the defect is self-limiting. Every claim made from a gate is
  a claim about a YOUNG world, and nothing inside the data says so.

→ **ADR-0111 IS NOT ONLY ABOUT A DIGEST.** With the chronicle readable, the gap
  can be stated in the world's own words. This is a complete explanation, as
  AELVOR gives it:

    Year 202: Grain could not be had in Iarist.
       because  Iarist harvested 1085 of grain.

  A famine explained by a harvest, and the chain stops there. Across everything
  the world remembers and every cause behind it - 8595 sentences - "harvested"
  appears 53 times and "could not be had" 159, and **eaten, consumed, spoiled,
  rationed and stored appear zero times.** Not one sentence in the memory of a
  four-century world says anything was ever eaten. Routing 06.02's spoilage and
  meals through `AddStock` is what would close that link.

→ **ADR-0118 IS BIGGER THAN IT LOOKED, AND IT IS THE OTHER HALF.** The six
  settlements standing in empty regions were the question "why can they not
  die". The chronicle answers one nobody had asked - how were they BORN:

    Year 405: The town of region 14 rose on the traffic of its roads.

  Counted over four centuries at 256: **121 towns founded, 100 of them in a
  region with no inhabitants at all**, 75 empty both before and after, 15 where
  anybody lived. Forty-four regions had a town rise more than once, one of them
  four times. Traffic founds a town and traffic keeps it; nobody is asked at
  either end. The six at year 420 are not the anomaly - they are the residue of
  a process that has been doing this for four hundred years, and the towns on
  the map of AELVOR are mostly, and always were, empty.

  It does not decide the four answers; it changes what they are worth. "Rename
  it" stops being about a word - the world would have 121 caravan stops and 15
  towns. "Require people" stops being a one-line fix - it would remove most of
  the towns this world has ever had.

→ **AND THEN ADR-0120 WAS MEASURED RATHER THAN ESTIMATED.** The ADR said the
  fix was small and that applying it would move digests frozen in eleven gates.
  That was a guess, and a decision owed by the owner should not rest on a guess.
  So the fix went into the working tree, the whole suite ran, the world was
  written out before and after, and the tree was reverted to the byte. **Nothing
  was committed - the decision is still not mine to take.**

  What it does, at 256 over 420 years: 317 route entities become **184**, twins
  **131 pairs to zero**, and the 317 chronicled first openings become 184, of
  which **none is false where 131 were**. Everything about people is unmoved to
  the digit - freed 6275, enslaved 5379, died 2466, married 1327, living 206710.

  What it costs: **26 of 155 tests fail**, and twenty-four are frozen constants,
  mechanical to re-freeze. The other two are the finding.

    Test_EconomyHistory.cpp:494  VT_CHECK(S.Records < Harvests / 4)
    Test_PlayerGate.cpp:1574     VT_CHECK(Lives > 1)

  The first says **the one-line fix is necessary and not sufficient.** With
  twins, every reopening was a new entity and so read as a first opening -
  falsely, but symmetrically with the closings. Fix the twins and the symmetry
  goes: a road is now said to open once and to fall out of use 1395 times. So
  ADR-0120 also asks 06.07 a question nobody has asked it: **is a road reopening
  history?**

  The second is sharper. `PlayerGate` asserts *"the world's mortality really did
  end a life and start another"*. With the fix it does not - one played life
  spans the forty years. Nothing about mortality changed; the roads changed, so
  the food changed, so the bound person lived. That assertion is either an
  invariant of the design or an accident of the seed, and until now nobody had
  to say which.

  **And the blast radius is exactly the layering.** The gates that move are
  ECONOMY, POLITICS, MILITARY, INFRASTRUCTURE, COLONY, PLAYER, GAMEPLAY, VIEW.
  The ones that do not are HISTORY, POPULATION, SOCIETY - every phase below 06.
  A change in `TradeSystem` reaches everything above it and nothing beneath it.
  The layering rule of this project, holding under a real change instead of in a
  diagram. Full measurement in ADR-0120.

  One correction to the paragraph below: at 128 the same fix moves the living
  from 45535 to 45544. Nine people. The 256 run happened to cancel; the fix is
  **not** people-neutral, and saying it was would have been the comfortable
  reading rather than the true one.

→ **ADR-0120 IS WORSE THAN IT LOOKED, AND THE CHRONICLE PROVED IT.** 06.07
  records a road's opening only when `Openings <= 1` - a first building is
  history, a reopening is not. A twin is a NEW entity, so it starts at one, so
  its opening is chronicled as a first. Everything AELVOR says about one road:

    Year 0:   The road from Miogu to Yiotur was opened.
    Year 385: The road from Miogu to Yiotur was opened.

  Opened for the first time twice, with nothing in between about it closing.
  The chronicle claims 275 roads opened for the first time; the world contains
  170 pairs ever linked; **105 of those claims are false.** Thirty-eight per
  cent of the road history of this world is untrue - not missing, untrue. That
  is a different order of defect from a wasted entity.

→ And two suspected defects found in the same ten minutes were NOT defects: the
  chronicle does record road closings (it says "fell out of use", 541 of them,
  and the grep was wrong), and roads opening in "year 0" are the first year of
  the run, not a stopped clock. Both settled in under a minute. ADR-0125 keeps
  the lesson, because having just been right about two real duplicate defects is
  exactly the state of mind in which a third gets invented.

→ **13.08f IS DONE: THE PAGE IS CHECKED BY CTEST, NOT BY ME LOOKING AT IT.**
  `Tools/Viewer/Atlas.html` is 1044 lines and was, until today, the only file
  in this repository nothing compiled and nothing tested. It broke three times
  on the day it was written: a name declared nowhere, a `getElementById` for an
  id the markup spelled differently, and a literal U+2009 where an entity
  belonged - the mojibake the user saw and reported. All three are silent until
  a human opens the page.

  `Tools/check_viewer.py` reads it without a browser. Seven rules; all three of
  the day's real bugs replayed against it and caught, each named precisely -
  rule 4 reports `['\u2009']`. Three CTest entries: the template, the rules'
  own self-test against ten deliberate breaks, and `Viewer.Built`, which runs
  the builder over a world the atlas wrote and checks the *result*, because a
  sound template can still be inlined into a broken page.

  **What it does not catch is the part worth writing down.** Rule 6 finds a
  name declared nowhere; it does not find one declared in another function's
  scope. That is exactly the `html is not defined` bug, and I said this checker
  would have caught it. It would not. Catching it needs a real JavaScript
  parser, which is a larger dependency than the page it would guard. The limit
  is stated first in the file's own header, ahead of the rules, so the next
  person reads it before trusting the green. ADR-0128.

→ **13.08e IS DONE: THE WORLD SAYS WHY.** Every event has carried a `Cause`
  since Phase 03 and `CauseChain` has been able to walk it since. Nothing had
  ever asked. `--why` asks:

    Year 342: Grain could not be had in Zakru.
       because  Zakru harvested 102 of grain.
         because  a drought struck Zakru.
           because  omens of drought were seen over Zakru.

    Year 325: the age of Oldiss ended.
       because  a terrible eruption struck Wadumfu and 489 died.

  **An age of the world ended because a volcano killed four hundred and
  eighty-nine people.** Four systems wrote those lines and none knew about the
  others. The chain is walked over the LOG and not the chronicle, because a
  cause is often a thing nobody thought worth remembering - the harvest behind
  the hunger is not history, the drought behind the harvest is. ADR-0124.

  It also settled a suspected defect the honest way. Pairs at year 0 and 14
  identical later lines looked like ADR-0120's twin roads; emitting each
  record's event id gave 8158 ids for 8158 lines, all distinct. Nothing is
  recorded twice - the year-0 pairs are two events and the chain says the second
  is BECAUSE the first, and the 14 others are different events that read alike
  because two people were given the same generated name. The cost of checking
  was one field in a file; the cost of not checking would have been a third ADR
  about duplicates that were never there.

→ **13.08d IS DONE, AND IT WAS NOT NEW WORK.** Phases 04 to 11 each built a
  chronicle listener and a describer that puts a sentence on an event in the
  words of the world. Every one is tested, every one is green in eleven gates,
  and until today nothing outside a test had ever read one. Three listeners and
  one describer later:

    Year 0, age of Divik: the Oldegedim first settled Edavaken.
    Year 21, age of Ubu: a great eruption struck Miogu.
    Year 21, age of Ubu: The road from Kiodanam to Entam was opened.
    Year 419, age of Okerdun: Kudihumho was enslaved by debt in Edavaken.
    Year 419, age of Okerdun: Arord was freed by manumission in Edavaken.

  AELVOR at 256 remembers 8158 things over four centuries, and the tally is the
  finding: freed 1697, died 1628, enslaved 1473, married 1114, roads 937, towns
  71. **After death, bondage is the most recorded fact of this world** - 3170
  entries about people being owned and ceasing to be owned. Nobody wrote that.
  The premise in the README is not a story laid over the simulation; it is what
  the simulation does most. ADR-0123.

  And the digests do not move with `--chronicle` on: the chronicle observes
  without touching.

→ **13.08c IS DONE: THE WORLD MOVES.** `--every N` keeps a frame; the page has a
  slider and every reading on it comes from the chosen year. 42 frames at 256,
  1.2 MB, and the arc is the point:

    year  10        992 alive,  8 roads open,  4 regions peopled
    year 250     31 872 alive, 55 roads open
    year 420    123 600 alive, 78 roads open, 55 regions peopled

  Getting the pre-history INTO the timeline meant moving those three hundred
  years out of `Generate` and into `Run`. The first attempt did that and produced
  a DIFFERENT world - 27564 alive against 36374 - not because the years changed
  but because `RequestDetail` now fired at year zero, where nobody has spread and
  no region is worth detailing. A run is not defined by which call ticks the
  clock; it is defined by when the world is asked to pay attention. With the
  request back at its own year, the restructure reproduces the old run to the
  bit. ADR-0122.

→ **13.08a IS DONE, AND THE OBVIOUS TEST FOUND A DEFECT.** `RegionView::Roads`
  is a COUNT - three routes touch this region, and not which three - so a map
  drawn from a frame had fifty-two towns on it and no lines between them.
  `Vaelen/View/Net.h` carries the roads themselves and the colony with them,
  and the page draws both. ADR-0121, including the reason the network is NOT a
  field on `WorldView`: 13.02's Delta diffs a frame REGION BY REGION, so routes
  living in that struct would be carried, ignored by the diff, and stale in
  every screen rebuilt from a delta. A structure the diff does not know about
  must not live inside the thing the diff claims to describe.

  Then the test that compared each route to the world **failed on 96 of 254**.
  06.04 sorts routes into open and closed once at the top of a tick; a road
  closed during that tick stays in the open list, so the reuse pass cannot find
  it and builds a SECOND entity for a pair that already has one. 105 of 275 at
  256. It has never been seen because the only check that looks for duplicate
  pairs counts pairs with two OPEN roads, and every twin is one open and one
  closed. `Openings` restarts at one on the twin, so a road opened five times
  reads as five roads. ADR-0120: proposed, not applied - it moves the frozen
  digest, like ADR-0111 and ADR-0118.

  Two things measuring caught that reading would not: a colony on ground with no
  ore seam lifts nothing and puts nobody on anything, and a MiningSystem that
  was never CONSTRUCTED (an edit whose anchor had moved, applied without an
  assertion that it matched) is green in the build, green in the tests, and
  reports zero. Only running it says so.

→ CI: run 140 came back **7 of 9 green**, Windows MSVC and macOS included, and
  the two debug legs were CANCELLED at 117 minutes by a 120-minute timeout. Not
  by the work 13.07a added - `View.Land` takes 1.69 s and 150 of 151 tests had
  already passed. The job died waiting on `Gameplay.Shuffled`, which ctest
  picked up ninety-five minutes in and which needs forty-five of its own.

  The wall clock of a leg is set by when its longest test STARTS, not by how
  much work there is. So gcc-debug finishing at 114 of 120 minutes was never a
  passing job - it was a job that passed when the packing was lucky. Every
  `*.Shuffled` now carries `COST 10000` and every gate `COST 5000` so ctest
  starts them first, and the budget goes to 180 minutes on all three long jobs.
  ADR-0119.

→ A SECOND open question put to a person rather than decided alone, and this one
  was found by LOOKING. One hour after the viewer existed: **six settlements
  stand in regions with zero inhabitants**, and five of them can never be
  abandoned, because 06.04's rule counts traffic and traffic is credited to both
  ends of a route. A place nobody lives in that is still being shipped to is
  immortal. Nine thousand units of goods sit in one such region.

  Fixing it moves the settlement count, which moves the event-log digest frozen
  in eleven gates - the same class of decision as ADR-0111. And the fix may not
  be the point: a depot kept alive by the trade passing through it is not
  obviously a bug in a world whose premise is that systems cause events nobody
  wrote. ADR-0118 has the measurements and the four answers.

  What it says about the project is larger than the defect. Thirteen phases of
  tests all test something somebody already suspected. Nobody had ever LOOKED at
  the world, and the first look found something no gate could catch, because
  every gate compares the world to what the world did last time.

→ **PHASE 13 STILL CANNOT BE CLOSED HERE.** Its remaining three tasks are 13.07c
  VaelenPresentation and the world drawn in the engine, 13.08 a person and a
  colony and a road drawn from the view of 13.01, and 13.09 the editor open on
  AELVOR at 256 with a frame rate written down. Every one needs UE 5.6, a GPU and
  somebody looking at a screen. This container has clang, gcc, cmake and ninja
  and no engine. Section 19 has the split and the rule for the machine that has
  the engine: it reports errors in the kernel modules, it does not fix them.

  What 13.09's number will be measured against is already known, because the
  machine that has the engine measured it: **6.05 s to generate and run AELVOR at
  256 for 420 years** (6.24 / 6.40 / 6.52 on repeats), against 1.00 s at 128.
  Four times the tiles, 3.4 times the people, six times the seconds.

WAS
→ Phase 12 GAMEPLAY closed against section 2 with a gate that is full: 14400
  played intents over two lives, 327267 acts, 6939 people thought of, 96 names
  in 12 places, 21 condemned, 82647 events of belief every one with a sentence,
  and a replay identical down to seven digests. It was hollow on its first run
  and the volume assertions of ADR-0095 caught it.

WAS
→ Phase 11 closed against section 2 on CI run 113: nine jobs green at 6be319f, the eight phase gates
  green locally in one run, purity 173 files and 0 violations, no file carrying INCOMPLETE, and
  ADR-0090 to ADR-0095 for every decision. Section 15b lists the thirteen PROTOTYPE files with their
  limits, as section 2 requires.

  Phase 12 is broken down in section 16, and reading before writing has already halved its first
  task and given its second an exact surface. Doings::Do takes a PERSON INDEX, not "the player", so
  the seven verbs of 10.05 are already anybody's - 12.01 has nothing to promote, and the real
  question becomes what decides an unplayed person's intent. And of the thirty-one files that read
  the world's whole event log, only two decide what somebody BELIEVES rather than what the world
  does: Regard.cpp:95 and Decisions.cpp:91. Every person in AELVOR is currently omniscient about
  anything that touched them, and those two call sites are the whole of 12.02.

COMPLETED
✓ Phases 00-10 closed · Phase 11 MINING COLONY closed
✓ 11.01 a region kept detailed · 11.02 a colony's people at the day · 11.03 the work of a colony
✓ 11.04 who holds it · 11.05 what it does to them · 11.06 the colony and the world
✓ 11.07 the colony in the chronicle · 11.08 the phase gate
✓ 12.01 a person nobody is playing · 12.02 an opinion between two people, and hearsay
✓ 12.03 the documents · 12.04 the maps · 12.05 a name that travels
✓ 12.06 what the world does about a name · 12.07 gameplay in the chronicle
✓ 12.08 the phase gate — a century of a lived colony, full and replayed
✓ 13.01 a read-only view of the world for a frame · 13.02 what changed since the last frame
✓ 13.03 level of detail for the eye · 13.04 the view across a snapshot and a reload
✓ 13.05 the Phase 13 kernel gate — a century watched a day at a time

NEXT
→ 12.06 — consequences: what a polity, an organisation or a family does about somebody whose repute
  has reached them. It is also where AELVOR's real gap is: every person in 12.01 acts at the same
  rate under the same rules, so nobody is famous for anything - fame is persistent but not yet
  EARNED, and only a repute that costs or gains somebody something will spread the distribution

TESTS
✓ CI run 113: nine jobs green (six Linux presets, clang-format, Windows MSVC, macOS AppleClang)
✓ Eleven phase gates in run_gates.sh; ten green in one local run before View.ViewGate joined them
  (GATES-DONE 0 failing, 19m14s, linux-clang-release)
✓ VaelenGameplayTests: Living, Repute, Documents, Maps, Fame, Judgement, Chronicle and the phase gate
  — 23 tests, gcc-debug/gcc-release/clang-release, purity 188 files and 0 violations
✓ The Phase 12 gate: 98 checks, 12m53s under gcc-debug and 2m05s under clang-release, frozen digests
  identical across both — half=a93a0190543952ea end=6a93fa19a2016086 log=cb125f942294717c
  belief=aa9c8172fa306bd1
✓ VaelenColonyTests 17 run, 17 passed across six suites, 1817 checks, CTest 8/8 with Shuffled
✓ The Phase 11 gate: a century at 256, a colony of 4007 bound on 4463 of seam, 5 lives and 14400
  intents, replayed blind to the same state digest, event log and mining digest

BLOCKERS
∅ (13.06 cleared the last UNVERIFIED file; 13.07-13.09 need a GPU and a person at a screen)
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

```

## 18. Verification record

**Two presets are not enough, and CI run 118 proved it.** Every task since Phase
10 has been verified against one debug preset and one clang preset, for speed.
That pair cannot see a whole class of defect: `-Wformat-truncation` and the rest
of gcc's optimiser-driven warnings only fire with `-O2` ON and only under gcc, so
`linux-gcc-release` and `linux-gcc-noasserts` are the two legs that catch them.
12.04 shipped a 64-byte buffer that `NameDocument` could overrun by twelve bytes,
and both of my presets called it green. **A task is verified against
`linux-gcc-debug`, a clang preset AND `linux-gcc-release` from here on** - the
third build is a couple of minutes and it is the one that reads the code the way
the compiler will in a release.

**A new module is declared in four places, and only three of them matter.**
`Tools/kernel_modules.txt`, the module's own `CMakeLists.txt` entry,
`Vaelen.uproject`, and **both** `Source/*.Target.cs` files. The first three are
read by something that runs on this machine, so a phase that forgets one fails
here within the hour. `ExtraModuleNames` in the targets is read by
UnrealBuildTool alone, and five phases in a row forgot it without consequence -
13.06 built all twelve modules from the stale targets, because UBT builds what
the project descriptor declares. Keep the targets current anyway: two lists
naming one set should agree, and a target that says seven when the answer is
thirteen misinforms the next reader. ADR-0112.

Commands run on 2026-09-05 (clang++ 18.1.3, g++ 13.3.0, CMake 3.28.3, Ninja 1.11.1, Python 3.11.15, clang-format 18.1.3, Linux x86_64) with the checked-in presets, each into
`out/build/<preset>`:

```
cmake --preset <preset> && cmake --build --preset <preset> && ctest --preset <preset>
out/build/<preset>/Tests/Core/VaelenCoreTests
python3 Tools/check_kernel_purity.py --self-test                       # 36 checks, 0 failed
python3 Tools/check_kernel_purity.py --root . --verbose                # 12 files, 0 violations
```

| Preset | Build | `ctest` | `VaelenCoreTests` |
|---|---|---|---|
| linux-clang-debug | 0 warnings | 14/14 passed | 133 run, 133 passed, 21914 checks |
| linux-gcc-debug | 0 warnings | 14/14 passed | 133 run, 133 passed, 21914 checks |
| linux-clang-release | 0 warnings | 14/14 passed | 133 run, 133 passed, 21914 checks |
| linux-gcc-release | 0 warnings | 14/14 passed | 133 run, 133 passed, 21914 checks |
| linux-clang-noasserts | 0 warnings | 14/14 passed | 108 run, 108 passed, 21701 checks |
| linux-gcc-noasserts | 0 warnings | 14/14 passed | 108 run, 108 passed, 21701 checks |

Per-suite counts: Assert 33, CoreTypes 1, Harness 5, Hash 15, Ids 19, Log 23, LogFloor 1, Random 29, Version 7 (133 tests with assertions, 108 without).

GitHub Actions run 5 (commit `71bad2d`, https://github.com/Thomas10112/vaelen/actions/runs/33977296696): all 9 jobs green - six Linux presets, clang-format 18, Windows MSVC 19.44 (`windows-msvc-debug`, 14/14 CTest entries), macOS 15 AppleClang (`macos-debug`, 14/14). The UBT/engine build is 13.06, run on 2026-09-10 under UE 5.6 on Win64: 157 actions, 92.52 s, MSVC 19.51, thirteen modules linked, Result: Succeeded, zero errors and several thousand C4251 warnings (ADR-0113).

## 19. Phase 13 - PRESENTATION: task breakdown

**Read this first, because it changes how the phase runs.** Every phase from 00
to 12 was done in a container with clang, gcc, cmake and ninja and nothing else.
Phase 13 is the first that cannot be. `VaelenPresentation` is an Unreal module;
it needs UE 5.6, an editor, a GPU and a person looking at a screen. Thirteen
phases of engine-side files - eleven `*.Build.cs`, eleven `*Module.cpp`,
`Vaelen.uproject`, `Config/` - carried `STATUS: UNVERIFIED` on the promise that
this phase would pay the debt. 13.06 paid it on 2026-09-10: the project has no
UNVERIFIED file left. What still needs the engine is everything that has to be
LOOKED at.

So the phase splits in two, and the split is not a nicety - it is which of two
machines does the work:

**Kernel-side (headless, this environment).** Everything that answers "what does
the renderer need to be told" without knowing what a renderer is. It is ordinary
kernel work: engine-agnostic, tested under the presets, covered by a gate.

| Task | Content | Test kind |
|---|---|---|
| 13.01 | A read-only VIEW of the world for a frame: the state a renderer needs, taken once per frame, never written back. The layering rule of the whole project says PRESENTATION reads and does not touch, and this is the surface that makes that structural rather than a promise | unit, deterministic |
| 13.02 | What changed since the last frame: a renderer that re-reads a world of a hundred thousand people every frame is not a renderer. The delta, and the proof that applying it to the previous view gives the current one | unit, integration |
| 13.03 | Level of detail for the eye rather than for the simulation: 01.03's SimLod says how finely the world THINKS, and this says how finely it is SHOWN, which is a different question with a different answer | unit, edge |
| 13.04 | The view under a snapshot and a reload, because a frame taken across a save must not tear | integration, deterministic |
| 13.05 | Phase 13 kernel gate: a century at 256 with a view taken every frame of the last year, the deltas applied, and the result identical to the view taken fresh | long-duration, replay |
| 13.07a | The GROUND in the view (`Vaelen/View/Land.h`), and `Tools/Atlas`: AELVOR generated, run and written out as numbers, with no engine anywhere | unit, integration, deterministic, edge | **DONE 2026-09-10** |
| 13.07b | The world DRAWN from that view and from nothing else (`Tools/Viewer/Atlas.html`): relief, biomes, rivers, regions, settlements, every tile readable | rendered headless, checked against the run | **DONE 2026-09-10** |
| 13.08a | The NETWORK in the view (`Vaelen/View/Net.h`): roads as roads and not as a count, and the colony. Drawn on the same page | unit, integration, deterministic, edge | **DONE 2026-09-10** |
| 13.08c | The world IN TIME: `--every N` keeps a frame, the page scrubs four centuries, and the pre-history stops being a black box | deterministic (a timelined run is the same run), checked output | **DONE 2026-09-10** |
| 13.08d | What HAPPENED: the chronicle listeners of Phases 04-11 wired for the first time outside a test, and the world's own sentences on the page beside the year | deterministic (the chronicle observes without touching), checked output | **DONE 2026-09-10** |
| 13.08e | And WHY: `CauseChain` walked for every record and written under it, four systems deep | checked output, cause depth capped | **DONE 2026-09-10** |
| 13.08f | The page CHECKED (`Tools/check_viewer.py`): the one file in this repository that nothing compiled, now read without a browser — script parses, every element it reaches for exists, nothing rendered is non-ASCII, every CSS token is defined on bare `:root`. Three CTest entries; the built page checked too | self-test (10 deliberate breaks), checked output | **DONE 2026-09-10** |

**Engine-side (needs UE 5.6, another machine).** Nothing here can be written
honestly from a container without the engine, and writing it anyway is how a
file ends up marked VALIDATED on the strength of having compiled in somebody's
head.

| Task | Content | How it is verified |
|---|---|---|
| 13.06 | The first UBT build of all eleven kernel modules. This is the task the UNVERIFIED marks have been waiting for since Phase 00 | it builds, or it does not | **DONE 2026-09-10 - it builds** |
| 13.07c | `VaelenPresentation`: the UE module, and the world drawn as regions **from that view alone** inside the engine. 13.07b proved the view is sufficient to draw from; this is the same claim in Unreal, and the first place ADR-0113's C4251 decision can be shown to do anything | a screenshot | **DONE 2026-09-10 — seen: 12 biomes, rivers, 44 towns, 90 roads** |
| 13.08b | A person, a colony and a road drawn from the view of 13.01 **inside the engine** | a screenshot | **DONE 2026-09-14 — 1467 people drawn on 117 tiles, seen** |
| 13.09 | Phase 13 gate: the editor open on AELVOR at 256, a century running, and the frame rate written down | measured on the machine that has the engine | **PASSED 2026-09-14 — 100 fps / 11 ms on a T400 4GB** |

### 13.06 The first UBT build - VALIDATED (UE 5.6, Win64 Development Editor)

```
Result: Succeeded
157 actions, 92.52 seconds, MSVC 19.51 (14.51.36231), UE 5.6, Win64 Development Editor
thirteen modules compiled and linked as DLLs, zero errors
```

Thirteen phases of engine-side files were written for a toolchain that had never
run. Fourteen of them carried `STATUS: UNVERIFIED` on the promise that this task
would pay for it. **The project now contains no UNVERIFIED file at all.**

Two things came out of it that reading the files could not have produced.

**The targets were four phases stale and it did not matter.** Both
`.Target.cs` files named seven simulation modules of twelve. I predicted a hollow
build. The build was run before the fix and linked all twelve anyway: UBT builds
what the project descriptor declares, and `Vaelen.uproject` was complete. The
targets are complete now because two lists describing one set should agree, not
because anything depended on it. ADR-0112, rewritten against the log rather than
against my reasoning.

**Several thousand C4251 warnings, and they are not nothing.** Seventy-nine
kernel classes carry an export macro and most hold a `std::vector`; MSVC warns
once per member per translation unit that sees it. Safe today because Unreal
builds one target with one CRT, absent entirely in a monolithic link, and
genuinely load-bearing the day two toolchains meet. ADR-0113.

**Named limit carried into 13.07.** The C4251 decision belongs there, because
13.07 is the first task with a real cross-module consumer AND the first place the
change can be verified - a `#pragma warning(disable:4251)` guarded by `_MSC_VER`
compiles to nothing on this container, so the eleven local gates would go green
having tested none of it. Two candidates: suppress per module the way Unreal's
own code does and lose the signal, or export free functions over opaque handles
and move headers eleven gates depend on. Neither is decidable without a Windows
build in the same pass.

**What it did not verify.** Nothing ran. `Result: Succeeded` says the kernel
compiles and links as twelve DLLs. Whether a world ticks inside the editor is
13.09's gate and nothing before it.

### The kernel runs in the editor - 2026-09-10, between 13.06 and 13.07

Not a task. It happened because the atlas actor was already there and somebody
typed a console command.

```
Cmd: Vaelen.Atlas
LogVaelenAtlas: AELVOR 128x128, seed 0x41454c564f52: year 420,
                6459 land tiles, 65 regions peopled, 36374 living,
                43 towns, 85 roads, 1 polities standing
                (region 26 simulated person by person).
                Simulated in 1.00 s.

LogVaelen: VAELEN 0.0.1 - kernel save format v3 - kernel asserts on - module started
```

Twelve modules loaded into a running editor, the log sink carried the kernel's
own logging into Unreal's, a world generated and lived four hundred and twenty
years with every system on, and it did it in one second **with assertions
enabled**. No crash, no assertion, nothing in the log after the report line.

**What it does not settle.** Nothing was seen - the plate went into a level whose
camera was eighty-five thousand units away, on top of the Open World template's
Landscape. Legibility is 13.07b. And "Simulated in 1.00 s" is the cost of
building the world once, not the cost of a frame, which is 13.09's question.

ADR-0114, which exists because 13.06 put "nothing RAN" on fourteen files twenty
minutes earlier: a project that records what it has not proved has to be as
quick to record when it proves it.

### 13.07 broken down - and why reading the repository changed it

Written after 13.06, because 13.06 was the first time anybody looked at the
engine-side code with a toolchain that could read it.

**`AVaelenAtlasActor` already exists and already draws AELVOR.** Seven hundred
and nineteen lines, written early as "the first stone" of a layer that was then
numbered Phase 15. It builds a `World`, runs its pre-history and its centuries
inside the editor, and lays the result out as relief: one instanced cube per
tile, coloured by biome, raised by elevation, towns and roads marked on it. It
has even already paid a lesson this task would otherwise have paid again - a
comment records that the plate came out unpainted the first time because
`BasicShapeMaterial`'s colour parameter is not called what one would expect, so
the code asks the engine for the parameter list instead of guessing.

**And it reads the world directly.** `Map.GetLayer(T.World.Layers.Biome)`, the
region pools, the settlement components. That is precisely what 13.01 to 13.05
were built to stop: PRESENTATION reads a frame, not the simulation.

So 13.07 is not "make the first image". The first image has code behind it
already. 13.07 is **make the image come from the view**, and the useful thing
reading the code produced is that this is far smaller than it looked.

**The property that makes it small.** A `WorldView` holds no pointer, no handle
and no reference to the world it came from - that was 13.01's whole design, and
the consequence nobody had needed yet is that **the view outlives the world**.
`BuildAelvor` can take a frame of a world that dies when the function returns,
and keep it. No subsystem owning a live world, no duplicating the hundred and
forty lines of system wiring the atlas actor already has.

**13.07a** - the atlas actor fills a `ViewSources` from the types it already
holds, calls `TakeView`, calls `MeasureView`, and writes the result to the log.
Sixty lines in a file that now compiles, against an API eleven gates verify. It
proves the world-to-view path inside the editor.

> **Superseded on the same day, and the reason is worth keeping.** What is
> written above is what 13.07a looked like before anybody counted what a
> `WorldView` actually contains. It contains regions - ninety-nine of them on
> AELVOR at 128 - and the coastline the actor draws is six thousand four hundred
> and fifty-nine land tiles that are not in it. An atlas actor logging ViewStats
> would have proved the world-to-view path and left the drawing exactly where it
> was: reading the map directly, because the map is where the ground is. The
> task 13.07a became is below.

**13.07b** - `VaelenPresentation` as a module, and an actor that draws one slab
per region from the stored view and from nothing else. It cannot reach the
simulation even by mistake, because a `WorldView` gives it nothing to reach
with.

**Why 13.07a is not written yet, and this is a sequencing decision rather than a
delay.** These files are in no `CMakeLists`, so the nine CI jobs never compile
them: anything written here for them is unverified until a Windows build reads
it. The engine build currently WORKS. Pushing a blind change that fails to
compile would take that away and block the one action worth doing next - opening
the editor and pressing Build AELVOR on a world nobody has ever seen run. Code
first, image second is the wrong order when the code cannot be compiled here and
the image can be produced there today.

**The C4251 decision (ADR-0113) resolves in 13.07c**, which is the first task
with a real cross-module consumer INSIDE UNREAL and the first place a `#pragma`
guarded by `_MSC_VER` can be shown to do anything at all. It did not resolve in
13.07b: that task draws the world from a page, MSVC never reads it, and saying
otherwise would be claiming a warning was dealt with because a different
compiler never emitted it.

**How the two halves meet.** The kernel half is done here, pushed, and green in
CI. The engine half is done on the machine with UE 5.6, and the standing rule
for that machine holds: it does not fix anything inside `Source/VaelenCore`,
`VaelenSim`, `VaelenPopulation`, `VaelenSociety`, `VaelenEconomy`,
`VaelenPolitics`, `VaelenMilitary`, `VaelenInfrastructure`, `VaelenColony`,
`VaelenPlayer` or `VaelenGameplay` - those are validated by the headless CI. It
reports the errors and they are fixed here, where the tests are.

### 13.07a done - the ground in the view, and AELVOR with no engine

**The finding first, because it is worth more than the code.** `AVaelenAtlasActor`
reads `Map.GetLayer(T.World.Layers.Biome)` directly, and thirteen phases of
layering rule say it should not. Reading both sides together says something
sharper than "the actor is non-compliant": a `WorldView` is REGIONS, and the
coast is not in it. The actor reads the world because the world is where the
coast is.

> A layering rule with nothing behind it is a rule everybody breaks. Before
> asking a consumer to stop reaching past a boundary, look at what it is
> reaching for. If the boundary does not carry it, the consumer is not
> undisciplined - the boundary is incomplete.

**What was built.**

- `Source/VaelenView/Public/Vaelen/View/Land.h` and `Private/Land.cpp`: a
  `MapView` of `TileView`s, one per tile, eight bytes each - elevation in Q16.16,
  biome, region, and a byte of ground flags whose first four bits are asserted
  against `WorldGen::TerrainFlag` so they cannot drift. No pointer, no handle,
  no way back, exactly as 13.01. ADR-0115.
- `Tools/Atlas/Main.cpp`: the atlas actor's job minus Unreal. Generates AELVOR,
  runs its centuries with every system (bondage included - the player of VAELEN
  starts owned, and a view that cannot say who is bound is missing the number the
  premise turns on), takes both views, writes them out as JSON. ADR-0116.
- `Tools/check_atlas_output.py`: reads the file back. Twenty checks, each one
  proved to fire by `--self-test`, because a tool exiting 0 proves only that it
  did not crash.

**How it is verified.** `Tests/View/Test_Land.cpp` - five suites, thirty-three
checks: no way back into the world (compiler-checked), the ground matches the
world tile for tile across all 9216 tiles of a 96-map, the ground outlives the
world that made it, one seed gives one ground and two seeds do not, and a world
with no map says so instead of reading an empty layer by tile index. Plus four
CTest entries that RUN the tool: `Atlas.Runs`, `Atlas.RunsAgain`,
`Atlas.Output`, `Atlas.Deterministic`, `Atlas.OutputSelfTest`.

**The number that came free.**

```
Linux, GCC, headless          : AELVOR 128, year 420,  6459 land, 65 peopled,  36374 living
Windows, MSVC, inside UE 5.6  : AELVOR 128, year 420,  6459 land, 65 peopled,  36374 living
Linux, GCC, headless          : AELVOR 256, year 420, 25842 land, 55 peopled, 123600 living  (5.65 s)
Windows, MSVC, inside UE 5.6  : AELVOR 256, year 420, 25842 land, 55 peopled, 123600 living  (6.05 s)
```

Two operating systems, two compilers, two build systems, one world. Determinism
has been asserted by tests since Phase 00; this is the first time it has been
watched across the engine boundary.

**What it changes about how the project runs.** The daily loop moves off Unreal
and Unreal stays the target. Every question about the world - does the coast look
like a coast, does the terrain have ranges or noise, what happened in year 300 -
used to cost a fifty-seven-second editor start on a machine the engine warns
about at every launch. It now costs one command. The engine is still where the
game is, and 13.09 still needs it.

### 13.07b done - the world drawn from the view and from nothing else

`Tools/Viewer/Atlas.html` reads one thing: the JSON `Tools/Atlas` writes. No
World, no kernel header, no way to ask the simulation anything - and by the time
the page opens, the world that made the numbers has been destroyed. Thirteen
phases of layering rule, finally load-bearing rather than remembered.

What it draws, all of it out of the two views:

- the ground, one pixel a tile, in the kernel's own palette
  (`AVaelenAtlasActor::PaintColour`, copied so page and engine agree)
- **relief by slope shading**, light from the north-west. This is the toggle
  that closes a question open since the first screenshot: does the terrain have
  SHAPE, or is it flat noise with colour on it? AELVOR has ranges, and they run.
- height alone on a single ramp, for when biome colour answers first
- rivers, lakes, the shelf darkening with depth, shore water apart from open sea
- region borders, settlements, and the one region simulated person by person
- every tile readable on hover: what it is, how high, whose region, how many
  live there, how many of them are bound

`Tools/Viewer/build_viewer.py` inlines a run into the page and refuses to do it
for a file `check_atlas_output.py` rejects. A viewer that draws a broken world
convincingly is worse than one that will not open.

**What this is NOT.** It is not `VaelenPresentation`, and the engine-side table
now calls that 13.07c. Drawing AELVOR in a browser proves the view carries
enough to draw from; it proves nothing about Unreal, and ADR-0113's C4251
decision stays open because MSVC never reads this page.

### 13.08a done - the roads as roads, and the obvious test that found a defect

**What was missing.** `RegionView::Roads` is a count. A renderer holding a frame
knows a region is touched by three routes and not which three, so the first
picture of AELVOR had fifty-two towns on it and not one line between them: the
whole economy of the world was undrawable.

`Vaelen/View/Net.h` carries `RouteView` (32 bytes, no padding) and `ColonyView`
(16), in stable order, with `RouteOf` for the unambiguous lookup by index and
`RouteBetween` for the pair. `Tools/Atlas` writes both out; `Tools/Viewer` draws
the roads weighted by what they have carried, and the colony on top of them.

**The decision worth keeping** is the one about where it does NOT live:

> 13.02's `Delta` diffs a `WorldView` region by region. A vector of routes added
> to that struct would be carried by the view, ignored by the diff, and silently
> missing from every screen rebuilt from a delta. **A structure the diff does not
> know about must not live inside the thing the diff claims to describe.**

**And then the obvious test failed.** Comparing each route in the view to the
route in the world, keyed on the pair of regions, failed on 96 of 254 - because
a pair does not identify a road. 06.04 builds a second entity when it reopens a
road it closed earlier in the same tick. 105 of 275 at 256. ADR-0120 has the
four lines that do it and the one-line fix, which is not applied because it
moves a digest eleven gates have frozen.

**The colony.** `--colony` founds one on the busiest region that has ore under
it; without the flag the tool declares no colony types at all, so its digests
are provably the digests of every run before this task - checked against the
published numbers rather than asserted.

```
AELVOR 256, --colony : 5689 hands on the rock, 990 units of ore lifted,
                       78 roads open of 275, 105 of them twinned
AELVOR 256, plain    : frame 0xd0407d9684ab4f5a, ground 0x1faebda9e6c61a5b - unmoved
```

**What it cost to learn twice.** A colony on ground with no ore seam lifts
nothing. And a system that is never constructed - an edit whose anchor had moved,
applied without asserting it matched - builds green, tests green, and reports
zero hands. Both were found by running the thing and reading the number.

### 13.08c done - four centuries, and what actually defines a run

The page showed one frozen year. The world has four hundred and twenty.

`--every N` keeps a `WorldView` and a `NetView` every N years; the page gets a
slider, and every number on it - living, bound, settlements, roads open, the
towns drawn, the weight of each road - is read from the chosen year. A frame
carries regions and routes and NOT the ground, which does not change and would
otherwise be the whole file; both go in as flat arrays with a stride.

**The finding.** The pre-history ran inside `PreHistory::Generate`, so the
timeline could not see into the first three centuries - the ones where nine
hundred people become twenty thousand. Seeding with `Generate(Config, 0, false)`
and putting every year through `Run` fixes that, and the first attempt at it
produced a different world: 27564 alive against 36374, and no region detailed at
all. The years had not changed. `RequestDetail` had moved to year zero, where
nobody has spread yet and `Busiest()` finds nothing worth detailing.

> A run is not defined by which call ticks the clock. It is defined by WHEN the
> world is asked to pay attention.

With the request back after exactly `PreHistory` years, the restructured run
reproduces the old one to the bit - frame `0x1ad9b6c934b65257`, ground
`0x8f7f4948f49b6e86`, network `0x7f0e8fbdef66b895` at 128, all unmoved. That is
what makes it a restructure.

**And what the page refuses to draw.** The kept frames carry no colonies, so the
only year the page knows there is one is the last. The marker appears in that
year alone and the panel says `Colony (at year 420)`, because a mine on the map
at year 10 - three centuries before anybody dug it - is the confident wrong
picture this whole layer exists to prevent.

### 13.08d done - the world already knew how to tell its own history

Phases 04 to 11 each built a chronicle listener and a describer - `PersonChronicle`,
`SocietyChronicle`, `EconomyChronicle`, `PoliticsChronicle`, `MilitaryChronicle`,
`LifeChronicle`, `ColonyChronicle`. Each turns the events that matter into
`RecordInfo` documents and can put a sentence on one in the words of the world.
Every one is tested and green in eleven gates. **Nothing outside a test had ever
read one.**

Wiring three of them into `Tools/Atlas` behind `--chronicle` is a page of code.
What comes out of it is the thing this project has been building for thirteen
phases and had never looked at:

```
Year 0, age of Divik: the Oldegedim first settled Edavaken.
Year 21, age of Ubu: a great eruption struck Miogu.
Year 21, age of Ubu: The road from Kiodanam to Entam was opened.
Year 419, age of Okerdun: Kudihumho was enslaved by debt in Edavaken.
Year 419, age of Okerdun: Arord was freed by manumission in Edavaken.
```

**The tally is the finding.** 8158 records over four centuries at 256:

```
freed 1697 · died 1628 · enslaved 1473 · married 1114 · roads 937 · towns 71 · settled 59
```

After death, bondage is the most recorded fact of this world. Three thousand one
hundred and seventy entries about people being owned and ceasing to be owned,
and nobody wrote a line of it as content.

**What the page says out loud.** Person-level events exist only where the world
runs person by person - one region of a hundred and twenty-six - so the panel's
late decades are one town's marriages and extinct houses. That is the shape of
the LOD design and not a hole in the record, and the page carries a line saying
so rather than letting a reader conclude the rest of the world is empty.

**The rule.** Eleven phases of capability, built and verified and never used. A
test proves a thing works; only a reader proves it is worth anything. Ask the
systems you already have what they know before building another one.

**What must not happen in this phase.** A file marked VALIDATED because it
looked right. UNVERIFIED is not an embarrassment to be cleared by assertion; it
is an accurate statement about eleven `Build.cs` files that no compiler has ever
read, and it stays until one has.

### 13.08b written - the view had no person in it

**The task could not be started.** "A person, a colony and a road drawn from the
view of 13.01" - and 13.01 has no person. `RegionView` carries a head COUNT,
which draws a number over a province and cannot put one figure anywhere. The
colony and the road were delivered by 13.08a; the person was not deliverable,
and nothing said so, because nothing in the project had ever tried to draw one.

That is the shape of the finding worth keeping: **the gap was in the surface,
not in the renderer.** It stayed invisible for as long as the only consumer of
the view was a test that read the view.

**`Vaelen/View/Folk.h`.** `PersonView` is 40 bytes, no padding: index, region,
family, culture, religion, AGE IN YEARS, spouse, sex, state, identity. An age
and not a birth tick, because a renderer draws a child or an elder and should
not have to know what a tick is. No parents - 13.01 says the state a renderer
NEEDS, and a family tree is Phase 14's business.

Taken separately from `WorldView`, for `NetView`'s reason and one of its own:
13.02's `Delta` would carry a vector of people without diffing it, and a frame
of AELVOR at 128 is 5600 bytes, which is 13.01's promise and not something to
spend on a crowd most renderers never draw.

**Only materialised people are in it.** A region the simulation thinks about in
aggregate has a population and no persons. The view reports who EXISTS rather
than estimating who would exist if somebody looked, and a renderer that finds no
people in a region is being told the truth about that region.

**What the drawer found that the tests had not.** `DrawFolk` draws the LIVING.
Asking whether a person is alive means reading `PersonView::State`, which is a
raw `uint8` whose meaning lives in `Population::LifeState` - in a module the
presentation layer may not include, by a prohibition that is the whole point of
the layer. So the view could COUNT the living and could not IDENTIFY one.

`View::IsAlive` and `View::AliveState` close it, checked against the enum in
`Folk.cpp`, the one translation unit allowed to see both - the same arrangement
`BiomeKinds` got in 13.07c, and found the same way: by writing the thing that
was supposed to read the view and watching it come up short. Not "not dead":
`LifeState` also has `Gone`, somebody who left the detailed grain and is kept
for history. They are not dead and they are nowhere.

```
region 36 after 40 years: 932 people, 570 living by the predicate, 362 not
region 38 detailed:      1164 people materialised, 1164 in the view, 911 living
same seed twice:          698 people, 582 living, oldest 85, digest ec2dc961979d1743
```

**Where a person stands is INVENTED, and the file says so.** The simulation has
no coordinate for a person - `PersonInfo` names a region and stops - so the view
has none either, and it must not: a view that made one up would be reporting a
position the world does not hold. `DrawFolk` chooses a tile from the ones the
MAP says the person's region owns, by a hash of that person's own identity, so
the same person in the same world always stands in the same place and one
screenshot can be compared with the next. It is a drawing decision, it lives in
the drawing layer, and Phase 14 may replace it the day a person has somewhere to
actually be.

It also means the crowd is spread over the ground the region actually holds,
rather than stacked on the centroid: `DrawFolk` takes the ground and the people
and NOT the frame, which is the reason it is worth being a function. The actor
logs the count of DISTINCT TILES used, because a pillar of nine hundred figures
and a populated province are the same picture from above.

**STATUS: UNVERIFIED, and deliberately.** The headless suite is green - 6/6 on
`View.Folk`, 156/156 overall - and that covers `Folk.h` and nothing in
`VaelenPresentation`, which the CI cannot build and no compiler on this machine
has read. 13.07c pushed a rename that did not compile and cost a round trip on
somebody else's evening. This is the same exposure, named in advance instead of
after, and it is why 13.08b is marked WRITTEN and not DONE.

### ADR-0134 applied - the CI now reads the module the CI cannot build

**Why this, and why now.** `VaelenPresentation` was the only module in the
project that no build on a CI runner and no build on the kernel machine ever
compiled. `VaelenPresentation.Build.cs` explains why, and is right: "a module
that needs an editor to exist has no business claiming a green light from a
build that has none."

That is right about VALIDATION and wrong about SYNTAX, and the difference cost
two round trips on the project owner's machine - a rename in 13.07c that did
not compile, and 13.08b's `DrawFolk`, which nothing had read at all.

The occasion was the owner being away from that machine for a weekend. The one
thing making that machine a bottleneck is that it holds the only compiler that
reads this module, so the weekend went on removing the bottleneck rather than
waiting behind it.

**What runs.** `Tools/parse_engine_modules.py` puts clang's front end over the
module's three translation units against `Tools/EngineShim`, with
`-fsyntax-only -Wall -Wextra -Werror`. One CI job, seconds long.

**The comfortable version was refused.** Both defects that actually shipped are
in `VaelenViewActor.cpp` - the file with the `UCLASS`, the `.generated.h` and
the `TObjectPtr`. A shim covering only the drawer would have been half the work
and would have caught neither. The `.generated.h` stubs are written by the
script for every one it finds *included*, so an actor added next year is
covered the day it is written.

**The measurement.** `Tools/test_engine_shim.py` breaks the module seven ways
on a temporary copy and fails if the parse did not notice - the first case
being `How.ReliefScale = ReliefScale`, the line that actually shipped:

```
control: an untouched copy parses
caught  the real 13.07c defect: a renamed setting the actor still assigns
caught  an argument dropped from a drawer call
caught  a tally field renamed in the header and not at its use
caught  UE_LOG naming a log category that was never declared
caught  a log argument naming a member that is gone
caught  a drawer handed the wrong view entirely
caught  a colour function called with the settings missing
7 mutations, all caught, control clean
```

The control runs first and must pass: without it, a parser that failed on
everything would look like a perfect detector.

**Not one STATUS line moved, and that is the point.** Parsing proves the shape
of a program - which is exactly what this module's STATUS blocks already say
compiling proves, and no more. `VaelenPresentation` stays UNVERIFIED until an
editor has run it. 13.08b stays WRITTEN, not DONE: it still needs a screenshot.

**The hazard is named in the file, not hidden.** A shim that drifts from the
engine gives a green light to code that does not build, which is worse than no
light at all. The rule: the UBT build is the authority, and when the two
disagree the shim is what gets fixed. A second guard is mechanical - the shim's
`CoreMinimal.h` refuses to compile unless `VAELEN_SHIM_PARSE` is defined, which
only the parse script defines, so it can never shadow the real engine header in
a real build.

### 13.08b done and seen - a crowd that outlived its world

**What is on the screen.** AELVOR at 128, year 420, with a speckle of pink, red
and white standing on one region of the east: 1467 people, one cube each, in
three age bands. The world they belong to was destroyed before the first of
them was placed.

```
AELVOR people: 4555 in the view, 1467 living in 1 regions, oldest 90,
               182240 bytes, digest 34839c0c725fe825
               - drawn 1467 on 117 tiles, 0 unplaced
AELVOR 128x128, year 420: 16384 tiles (6459 land), 99 regions (65 peopled),
               36374 living, 44 towns, 90 roads of 163, view 5600 bytes,
               simulated in 1.02 s, 1467 people drawn on 117 tiles
```

**The three numbers that were named in advance, and what each settled.**

`drawn 1467`, `living 1467`, `0 unplaced` - exact to the unit. Every living
person the view reported was placed on ground the map agrees their region owns.
Had the two views disagreed about which regions exist, the difference would be
sitting in `unplaced`, which is what that counter is for.

`on 117 tiles` - not 1. The crowd is spread over the ground the region actually
holds rather than stacked on its centroid, which is the whole reason `DrawFolk`
takes the map and not the frame. From above, a pillar of 1467 figures and a
populated province are the same picture, so the count of distinct tiles is the
only thing that tells them apart.

`182240 bytes` - 4555 x 40 + 40, exactly. **`sizeof(PersonView) == 40` holds
under MSVC**, not only under gcc and clang. The no-padding `static_assert` that
`MeasurePeopleView` depends on survives the Microsoft compiler, which no
headless CI leg could ever have shown.

**A prediction that was wrong, and why.** The digest was announced in advance as
`ec2dc961979d1743`. It came out `34839c0c725fe825`, and the announcement was
simply wrong: `ec2dc961979d1743` is the headless suite's number for a **64x64
map run 15 years**, and this is **128x128 run 120 years**. Two different worlds
have two different digests. A digest is only ever comparable against the same
configuration, and naming one across configurations is not a weak check - it is
no check at all.

**The real cross-check, run afterwards.** `Tools/Atlas --size 128 --years 120`
at the same seed gives year 420, 6459 land tiles, 99 regions (65 peopled),
36374 living, 90 roads open of 163 - every figure the engine printed, matching
exactly. The engine and the headless kernel simulate the same AELVOR, and the
people are drawn from it.

**And a stale binary nearly turned that into a false alarm.** The first run of
this comparison used `out/build/linux-gcc-debug/`, picked up by a `find` while a
release build was what had just been compiled. It reported 85 roads of 271
against the engine's 90 of 163, and for several minutes there was a divergence
that did not exist - the debug tree simply predated ADR-0131 and ADR-0132.

Twice now in this project a `find` for a binary has measured the wrong tree.
**Name the build directory, never search for it.**

### 13.09 PASSED - the phase gate, and what a gate is actually for

**The number.** AELVOR at 256, a century run, drawn in the editor:

```
100 fps, ~11 ms per frame
NVIDIA T400 4GB, driver 472.47, D3D11, 1920x1080 editor
65536 ground slabs + 6996 people + 42 towns + 75 roads = 72649 instances
```

A T400 is an entry-level workstation card, not a gaming GPU, on a driver four
years old that the engine itself warns about. 11 ms with 72649 instanced meshes
is not a tight budget - it is a comfortable one on hardware chosen badly.

**Everything the engine printed, against the headless kernel at the same seed
and settings:**

```
                     engine          Tools/Atlas --size 256 --years 100
year                 400             400
land tiles           25842           25842
regions (peopled)    126 (46)        126 (46)
living               109394          109394
roads open / total   75 / 163        75 of 163
```

Every figure. The engine and the headless kernel simulate the same AELVOR, and
Phase 13's whole claim - that a renderer can be handed numbers and nothing else
- is now measured on both sides of the engine boundary at the phase's own scale.

```
AELVOR people: 19925 in the view, 6996 living in 1 regions, oldest 92,
               797040 bytes, digest 5a4466c1e1fb91aa
               - drawn 6996 on 639 tiles, 0 unplaced
```

`797040 = 19925 x 40 + 40` exactly, as at 128. `sizeof(PersonView) == 40` holds
under MSVC at both scales. 6996 people on 639 distinct tiles, `0 unplaced`.

**AND THE GATE FOUND A DEFECT, which is the point of a gate.**

The log carried this four times, once per layer, and the world drew anyway:

```
AttachTo : 'Plate' is not static, cannot attach 'Ground' which is static.
Aborting.
```

`USceneComponent` is Movable by default; the four instanced-mesh layers are
Static; Unreal refuses to attach a Static child to a Movable parent. So the
ground, the towns, the roads and the people were **never attached to the
actor's root**. They are placed in world space, and AELVOR appears at the world
origin regardless of where the actor is.

It looked correct for exactly as long as the actor happened to sit at the origin
too. The first person to DRAG a "VAELEN View" actor across a level would have
watched the world stay behind, and no test in this project could have found
that - it is a message in a log that only appears when an editor is open, on a
machine with a GPU, with somebody reading.

Fixed by making `Plate` Static, and by setting mobility before attachment rather
than after, since the engine checks the pair when the attach resolves.

**What the gate is for, then.** Not the frame rate. The frame rate was never in
doubt. A gate is for the things that only appear when the whole thing runs at
full size in front of a person - and this one produced a defect that was
invisible to 156 headless tests, to nine CI jobs, to a compiler, and to a
screenshot that looked right.

### ADR-0135 applied - one world, three wirings, and a guard that reads all three

**What changed.** `BondageSystem` is now in `AVaelenAtlasActor` and
`AVaelenViewActor`, declared ninth - between `Norms` and `Economy`, where
`Tools/Atlas` declares it, because declaration order fixes component type ids.
The view actor also names the bondage types in its `ViewSources`, which was the
second half of the omission and the easier one to miss: without it, the system
runs and the view still reports nobody bound.

**What the engine prints now.** `AELVOR digests: frame …, ground …`, every run.
With bondage in, the frame digest is the number the headless atlas publishes
for the same seed and settings. That is the strongest check between the two
halves of the project, and it had been unplugged since the day the atlas gained
a system the actors did not.

**What stops it recurring.** `Tools/check_world_wiring.py` reads the three
files and compares their declaration order and their system order. Every
deliberate difference is named one by one with its reason; nothing else is
excused. CTest entry `Kernel.WorldWiring`, and a CI step. Tested by removing
`BondageSystem` from one actor on a copy: it points at the row and the column.

**And ADR-0134's parse now reads the game module too** - six translation units
instead of three - because touching `VaelenAtlasActor.cpp` without a compiler
was the same exposure 13.07c paid for. Extending it found two defects in the
shim itself, one of them caught by the project's own `static_assert`.

```
157/157 headless · purity 201/0 · shim-test 7/7 · parse 6 TU · wiring 3/3 agree
```

**Validated the same afternoon.** The Windows build ran `Vaelen.View 128 120`
and printed `frame abc5a5767c6cf9dd, ground 8f7f4948f49b6e86` - both identical
to `Tools/Atlas` - with every other figure unchanged and the four `AttachTo`
warnings gone. The engine and the headless kernel now agree on the digest of
the frame, which is the check this ADR set out to restore. `AVaelenAtlasActor`'s
half stays UNVERIFIED: that run does not exercise it.

## 20. Phase 14 - UI: task breakdown

**How this breakdown was made, because the method is part of the record.**
Four independent proposals from four lenses (layering purist, player-first,
testability-first, minimal-and-honest), three judges scoring all four against
the project's rules with the headers open, one synthesis, then two skeptics
whose whole job was to refute it - three rounds, until the layering skeptic
could no longer find an include that reached the simulation and the
measurability skeptic was down to counting corrections. Every claim below that
cites a file:line was opened by at least one of them.

**What the planning itself found, before a line of Phase 14 exists:** the
transitive include closure of `Vaelen/View/Frame.h` is 63 headers and reaches
`Player/Commands.h` - `Submit(World&)` - through `Gameplay/Fame.h` and
`Gameplay/Repute.h`. A read-only surface that can name the write. That is
ADR-0137 and task 14.02, and it is the reason 14.02 comes before any screen.

**The decisions this rests on:** ADR-0136 (the command surface as a leaf; the
played input as a stream, day turns included), ADR-0137 (the view headers as
leaves; `Take.h`), ADR-0138 (the day turn as the one recorded host input;
`VaelenGame` as host; the `-game -nullrhi` invocation). All three Proposed,
applied by the tasks that name them.

Approved by the project owner on 2026-09-14.

## Phase 14 - UI: task breakdown (third round)

Base unchanged: the **Minimal and honest** proposal with the first-round grafts (Intent.h leaf, kernel-side screen with its digest as the last row, hand-played stream replayed by CTest, `Issued` stamped by the world side, `VaelenGame` as the host, flat `ChronicleView`, `Lively=false`, Atlas flags instead of a replay binary) and the second-round leaf split (14.02). What this round changes: the day turn becomes a recorded input (the stream was not a function of the keys while Space was a key and not a record), the restricted parse gets a control that can actually pass (the parser stubs `.generated.h` per module, so VaelenGame's header was unstubbed inside VaelenUI's parse), and every count in a done-when is one a script prints or a CI leg runs.

Verified in the tree this round, each opened: `Source/VaelenView/Public/Vaelen/View/Frame.h:26-33` includes `Colony/Mining.h`, `Economy/Trade.h`, `Gameplay/Fame.h`, `Infrastructure/Roads.h`, `Player/Player.h`, `Population/Persons.h`, `Sim/PreHistory.h`, `Society/Bondage.h`; `class World;` is forward-declared at `Frame.h:40`, `Land.h:39`, `Net.h:37`, `Folk.h:43`; `Eye.h:23` includes `Vaelen/Sim/Regions.h` and `Eye.h:61-62,68-69` take a `WorldGen::RegionGraphCache&` with the comment at `:57-60` ("the choice is made where somebody can see it rather than hidden in a static"); `Doings.h:99` `mutable WorldGen::RegionGraphCache Ways`; `Regions.h:95` `AreAdjacent`, `Regions.h:108-121` `RegionGraphCache` with `Builds()` ("Times the graph has actually been built, for the tests"); p14_closure.txt gives `Frame.h -> Gameplay/Fame.h -> Gameplay/Repute.h -> Player/Commands.h`, `Submit(World&...)` at `Commands.h:221`. `Tools/parse_engine_modules.py:56` `ENGINE_MODULES = ["VaelenPresentation", "Vaelen"]`; `:62-70` `kernel_include_dirs()` reads `ROOT`, not `--source-root`; `:83-106` `stub_generated_headers(source_root, module, into)` scans only `Source/<module>/{Public,Private}`; `:134-136` writes them into a `TemporaryDirectory` inside the per-module loop and sets `includes = [SHIM, generated, public] + kernel_include_dirs()`. `Tools/test_engine_shim.py:96-100` copies only `ENGINE_MODULES` into the pristine tree, `:109-118` runs the CONTROL first, `:47-91` holds seven mutations, all in `VaelenPresentation` files; its docstring says "Nothing here writes to the working tree". The only `.generated.h` includes today are `VaelenViewActor.h:61` and `VaelenAtlasActor.h:21`, each inside its own module; `Tools/EngineShim/CoreMinimal.h:93` `#define GENERATED_BODY(...)` (a no-op); `Tools/EngineShim/Engine/World.h` is a bare `class UWorld : public UObject` with `SpawnActor<T>()` and no `GetGameInstance()`; there is no `Engine/GameInstance.h`; `Engine/Engine.h:16` `extern UEngine* GEngine`; `GameFramework/Actor.h` has `FActorTickFunction` and no `Tick(` virtual. `.github/workflows/kernel-ci.yml`: `linux` (`:21`, six presets, `ctest --preset` at `:50`), `format` (`:52`, clang-format only), `parse` (`:64`, `test_engine_shim.py`, `parse_engine_modules.py`, `check_world_wiring.py` - no ctest), `windows` (`:98`, `ctest --preset windows-msvc-debug -E Shuffled` at `:117`), `macos` (`:119`, `ctest --preset macos-debug` at `:138`) - ten jobs, eight run CTest; `CMakePresets.json:150,226` define `windows-msvc-release` and no job runs it. `Tools/check_world_wiring.py:138` prints `all three agree` and `:141` `the three wirings` as literals; only `:145-147` uses `len(WIRINGS)`, `len(OPTIONAL_DECLARES)`, `len(OPTIONAL_SYSTEMS)`; `OPTIONAL_DECLARES` (`:57-62`) names Colony, PersonChronicle, SocietyChronicle, EconomyChronicle and `OPTIONAL_SYSTEMS` (`:63-68`) MiningSystem plus the three chronicles - four and four; `DECLARE` (`:70`) strips `Types::Declare`, `MAKE` (`:71`) reads the class inside `make_unique<>`. `Tools/Atlas/Main.cpp` declares nineteen `*Types` (Bondage, Colony x2 sites, EconomyChronicle, Economy, Family, Lod, Market, Need, Norm, Organization, PersonChronicle, Person, Polity, Production, SocietyChronicle, Standing, Trade, Trait, Wealth) and sixteen systems (Bondage, Family, Life, Lod, Market, Mining, Need, Norm, Organization, Polity, Production, Standing, Stock, Trade, Trait, Wealth); it declares no Player, Gameplay, Politics-beyond-Polity, Military or Infrastructure type - the ADR-0135 wiring is Phases 01-06 plus the optional colony and chronicles, NOT "every type of 01-12" as the previous two rounds wrote; `--prehistory` defaults to 300 (`:500`); no `--replay`, `--empty`, `--panel`. `Tools/check_kernel_purity.py:636-639` prints `[purity] module X: N files` only under `verbose`; `:655` prints `[purity] N files, N violations` always; `Tests/CMakeLists.txt:21-22` runs it without `--verbose`; `Tools/kernel_modules.txt` lists twelve modules; `Docs/ROADMAP.md:3780` reads `purity 201/0 · shim-test 7/7 · parse 6 TU · wiring 3/3 agree`. `Tests/Player/Test_PlayerGate.cpp:1253-1254` `LifeYears = 40`, `DaysPerYear = 360`; `:1258` `Recorded`, `:1270` `Taking`, `:1628-1640` the replay loop bounded by those constants; the same private `Recorded` at `Test_Commands.cpp:436`, `Test_Doings.cpp:548`, `Test_GameplayGate.cpp:1361`, `Test_ColonyGate.cpp:1279`, and `Taking` at `Test_GameplayGate.cpp:1373`, `Test_ColonyGate.cpp:1291`. `Tests/Gameplay/CMakeLists.txt:11` links no `Vaelen::View`; `:36,48` `GameplayGate` `TIMEOUT 7200`, `COST 5000`; `Tests/` has no `Run` directory. `Docs/ROADMAP.md:2990-2992`: 6.05 s (repeats 6.24 / 6.40 / 6.52) to generate and run AELVOR at 256 for 420 years, release, on the owner's machine. `Regard.h:91` is the field `int32 ForTaking`. `PlayerHistory.h:67` `RecordRefusals`, `:83-86` `LifeChronicleTypes::Declare`; the gate wires the system as `make_unique<LifeChronicle>`. `Start.h:83` `BeginEnslaved`, `:96` `StartOf`; `Hours.h:114` `HoursLeft`; `Commands.h:128` `HoursOf[16]`. `VaelenView.Build.cs:29` lists eleven kernel modules as PUBLIC dependencies. `VaelenViewActor.cpp:519` `FAutoConsoleCommandWithWorldAndArgs`. `Test_ViewGate.cpp:61-62` the two frozen digests, asserted at `:323`. The 128/120 pair lives in `Docs/DECISIONS.md:9069` and `Docs/ROADMAP.md:3784`, in no CTest. `Docs/ARCHITECTURE.md:165,167` name `VaelenGame` and `VaelenUI`; `:252-254` are 3.3 rules 3-4. Last ADR is 0135 (`Docs/DECISIONS.md:8930`).

| Task | Content | Test kind | Done when |
|---|---|---|---|
| 14.01 | The command surface as a leaf. `Vaelen/Player/Intent.h` receives `Intent`, `Refusal`, `PlayerCommand` with its `static_assert(sizeof == 24)` (`Commands.h:99`), `IntentName`, `RefusalName`, and includes only `Vaelen/Core/CoreTypes.h` and `Vaelen/Player/PlayerApi.h`; `Commands.h` includes it back, nothing compiled today changes, `Submit(World&)` is not nameable from a file that includes only the surface. Beside it `Vaelen/Player/Stream.h`, THREE record kinds: `Recorded{Tick, Command, Verdict}` lifted from the five test files that declare it privately; `TakenUp{Tick, Person}` (the gate's `Taking`, renamed for a self-describing leaf - `Regard.h:91` is a field, no collision); and **`DayTurned{Tick}`, one per day turn, because the day turn is an input the host makes and a replay must know how many to make** - without it a replay stops at the last command's tick and every trailing Space is lost. `EncodeStream`/`DecodeStream` to and from one record per line under `vaelen-stream 1 <seed> <size> <prehistory> <years>` (the history BEFORE play; the played days are the count of `DayTurned` lines), no file I/O. ADR-0136: an addition to a closed Phase 10 API, no symbol renamed, no layout changed, no `VAELEN_SAVE_FORMAT_VERSION` bump; the stream is an input record, NOT a save | unit, edge, deterministic | `Player.Stream` green on the eight CTest legs: round trip byte-identical for all three record kinds; a corrupt line counted in `BadLines`, not crashed on; a header of another seed or size refused; `Player.IntentLeaf`: a probe TU including only `Intent.h` and `Stream.h` compiles with `-I Source/VaelenCore/Public -I Source/VaelenPlayer/Public` and its `-E` output carries no `Commands.h`, `Vaelen/Sim/` or `Vaelen/Population/` line marker; `Test_PlayerGate` replays through the lifted `Recorded`/`TakenUp` with its digests unmoved (its loop stays bounded by `LifeYears`/`DaysPerYear`, `:1253-1254`; it records no `DayTurned` - the Door does); `Kernel.Purity` `[purity] N files, 0 violations`; ADR-0136 applied. **DONE 2026-09-14** (PROTOTYPE; two commits - the change and the review's corrections) |
| 14.02 | The view headers as leaves. `Frame.h`, `Land.h`, `Net.h`, `Folk.h`, `Delta.h`, `Eye.h` keep only their structs, `RegionIn`, `GrainName`, `Measure*`, `Diff`, and include only `Vaelen/Core/CoreTypes.h`, `Vaelen/Core/Hash.h`, `Vaelen/View/ViewApi.h`, `<vector>` - and no `class World;` (`Frame.h:40`, `Land.h:39`, `Net.h:37`, `Folk.h:43` lose it). `ViewSources` and every `Take*(const World&, const ViewSources&, ...)` - `TakeView`, `TakeMapView`, `TakeNetView`, `TakePeopleView`, `TakeViewFor`, `BordersBetween` with their `RegionGraphCache&` - move to `Vaelen/View/Take.h`, the only VaelenView header allowed to include kernel modules and the one VaelenUI may never include; `Eye.h` drops `Vaelen/Sim/Regions.h` and keeps `Eye{Region, Reach, Most}` as plain numbers. The five `.cpp`, `VaelenViewActor.cpp`, eight view tests and `Tools/Atlas/Main.cpp` add `#include "Vaelen/View/Take.h"` (the twenty files of the grep, one line each); `VaelenViewDrawer.h` changes nothing. ADR-0137 (13.01 is closed): what moved, that no struct, field or layout moved, that the digests below are asserted unmoved | unit (probe TU), frozen digests, parse | `View.Leaf` green on the eight CTest legs: a probe TU including every `Vaelen/View/*.h` except `Take.h` plus `Vaelen/Player/Intent.h` compiles with `-I Source/VaelenCore/Public -I Source/VaelenView/Public -I Source/VaelenPlayer/Public` and nothing else; `grep -lE 'Vaelen/(Sim\|Population\|Society\|Economy\|Colony\|Infrastructure\|Gameplay\|Player/Player\|Player/Commands)' Source/VaelenView/Public/Vaelen/View/*.h` returns only `Take.h`; `View.ViewGate` still asserts `VAELEN_VIEWGATE_FROZEN_VIEW 0x115c2ff70a5327c4` and `_STATE 0x5bc8478689958433`; NEW `Atlas.Frozen128` (`VaelenAtlas --size 128 --years 120 --out ...` then `check_atlas_output.py --expect frame=0xabc5a5767c6cf9dd ground=0x8f7f4948f49b6e86`) green on the eight CTest legs - the first CI assertion of the ADR-0135 numbers, which today only `Docs/DECISIONS.md:9069` holds; `parse` job green with `VaelenViewDrawer.h` untouched; `Kernel.Purity` 0 violations; `Kernel.WorldWiring` `3 wirings of AELVOR agree`; ADR-0137 applied. **DONE 2026-09-14** (PROTOTYPE) |
| 14.03 | One wiring of a played AELVOR as the thirteenth kernel module `VaelenRun` (`Vaelen/Run/Aelvor.h`, rule 6's obligations). The DEFAULT wiring is the ADR-0135 wiring EXACTLY as `Tools/Atlas/Main.cpp` has it with neither `--colony` nor `--chronicle`: fifteen types in Atlas order, fifteen systems - it does NOT wire Phases 07-09 (Politics beyond Polity, Military, Infrastructure), because the Atlas does not and the frozen frame digest is of a world without them; a claim of "every type of 01-12" was the previous rounds' error. Behind `Options{Size, PreHistory=300, Colony, Play, Lively=false}`: `Colony` adds ColonyTypes + MiningSystem after Polity, as Atlas; `Play` adds Player, Start, Hour, Order, Regard, LifeChronicle types after those (the wiring checker's own rule for a type that shifts nothing) and PlayerDaySystem, PlayerOrderSystem, RegardSystem, LifeChronicle; `Lively` adds Living, Repute, Fame types and LivingSystem, ReputeSystem, FameSystem, JudgementSystem. `TakeUp()` = `BeginEnslaved` (`Start.h:83`, 0 when nothing is written); when the played person dies the next `Day()` takes up another and records a `TakenUp`. `Vaelen/Run/Door.h`: `Refusal Mean(PlayerCommand C)` sets `C.Issued = W.Now()` whatever the caller wrote, calls `Player::Submit`, appends `Recorded`; **`Day()` = `TickMany(24)` AND appends `DayTurned{Now()}` - the one host input that is not a gameplay command, and it is in the stream**; `Replay(Aelvor& Fresh, stream) -> {Answered, Wrong, Days, ByKind[9], State, Log, Life}`: for each `DayTurned` in order, submit every `Recorded` with `Tick <= Now()` (as `Test_PlayerGate.cpp:1634-1638`), then `Day()`, then take up any `TakenUp` due - bounded by the records, not by `LifeYears`. `Tools/Atlas` gains `--replay FILE` and `--empty`; the default path is untouched. `check_world_wiring.py`: a fourth `WIRINGS` entry, the two literal strings at `:138` (`all three agree`) and `:141` (`the three wirings`) become `len(WIRINGS)`, a `LISTEN = re.compile(r'(\w+)->Attach\(\)')` resolved through the same `MAKE` map (`:71`) and a third compared list, "listeners", beside declarations and systems - `LifeChronicle` is an `IEventListener` wired by `->Attach()`, which the `ADD` regex (`:72`, only `Systems().Add(X.get())`) never sees, as is already true of the three chronicle entries in `OPTIONAL_SYSTEMS` today - and BEFORE the first green the OPTIONAL lists are extended by name, each with "Run only, behind Play/Lively": `OPTIONAL_DECLARES` += Player, Start, Hour, Order, Regard, LifeChronicle, Living, Repute, Fame (4 + 9 = 13); `OPTIONAL_LISTENERS`, a new dict = PersonChronicle, SocietyChronicle, EconomyChronicle (moved out of `OPTIONAL_SYSTEMS`), LifeChronicle (4); `OPTIONAL_SYSTEMS` keeps MiningSystem and gains the seven optional systems by name: PlayerDaySystem, PlayerOrderSystem, RegardSystem, LivingSystem, ReputeSystem, FameSystem, JudgementSystem. `VaelenRun` added to `Tools/kernel_modules.txt` | unit, integration, deterministic, replay | `Run.Aelvor`, `Run.Door` green: with `Colony=Play=false` at 128/120 the frame digest is `abc5a5767c6cf9dd` and the ground `8f7f4948f49b6e86` (if either moves the task STOPS and an ADR says why); `Issued == Now()` for a command submitted with `Issued=0` and with `Issued=12345`; a 360-day round-robin of the eight verbs at 96, encoded, decoded, replayed into a fresh Run gives `Wrong=0`, `Days=360` and equal state/log digests; **a stream ending in five `DayTurned` after the last `Recorded` replays to the same state digest as the Run that wrote it, and the same stream with its last `DayTurned` line removed does not**; `Kernel.Purity` prints `[purity] 206 files, 0 violations` - 201 today plus the .h/.cpp under `Source/VaelenRun/{Public,Private}` minus `VaelenRunModule.cpp` (`Aelvor.h`, `Door.h`, `RunApi.h`, `Aelvor.cpp`, `Door.cpp` = 5), the counter counting only .h/.cpp under Public/Private and excluding `*Module.cpp` - and in the `parse` job `python3 Tools/check_kernel_purity.py --root . --verbose \| grep -c '^\[purity\] module '` prints `13`; `Kernel.WorldWiring` prints exactly `[wiring] 4 wirings of AELVOR agree (13 declarations, 8 systems and 4 listeners deliberately optional, each named)` and its three per-kind lines (declarations, systems, listeners) read `all 4 agree`; `Atlas.Frozen128` still green; the log carries `run: day mean N ms, max M ms at 256 with the colony` (LOGGED, not asserted - ADR-0109). **DONE 2026-09-14** (PROTOTYPE; purity 210 files, not 206 - the row was derived from 201 before 14.01/14.02 added five) |
| 14.04 | `LifeView` (`Vaelen/View/Life.h`), a leaf like 14.02's: Person, Region, Year, Day, Awake/Spent/Left hours (`Hours.h:114`), Food/Health/Rest 0..255 (`Needs.h:38-40`), the start (`Start.h:96 StartOf`), the queue (Held/Taken/Refused/Dropped, `LastRefusal`, `Waiting[8]`), the regard (`Regard.h:151 ReputeOf`, Kindnesses, Wrongs, `Known[8]`), `Cost[16]` from `OrderRules::HoursOf` (`Commands.h:128`), `Near[8]` from `RegionGraph::AreAdjacent` (`Regions.h:95`) - the Move targets that will not be refused `TooFar`, the first feed for `Intent::Move` since 16b - `Company[16]`, fixed `char[32]` names. `Life.h` includes only `CoreTypes.h`, `Hash.h`, `ViewApi.h`, `Player/Intent.h`; not `Frame.h`, not `Take.h`. **`TakeLifeView(const World&, const ViewSources&, WorldGen::RegionGraphCache& Ways, LifeView&)` is declared in `Take.h`, mirroring `TakeViewFor` (`Eye.h:61-62`): the graph is a walk of the whole map, so the cache belongs to the caller - the subsystem of 14.08 and the test own one; no static.** `ViewSources` gains `HasLife` + the Hour/Order/Regard/Start/Need/Family types; `Life.cpp` is the one TU including Hours.h, Commands.h, Regard.h, Start.h, Needs.h, Families.h, Regions.h. `Person = 0` and every name empty when nobody is played. ADR-0137 covers the widening (views are never persisted: no save-format bump) | unit, edge, deterministic, integration with 10.02-10.06 | `View.Life` green: `sizeof(LifeView)` equals its fields, trivially copyable, standard layout; on a played 96-map every number equals the kernel accessor named above and every `Near` entry is one `AreAdjacent` affirms; sixty takes leave state and log digests unchanged **and `Ways.Builds() == 1` after them (`Regions.h:115`)**, the take's ms logged; the view outlives the world (Test_Land's brace, `:173`); every name byte ASCII; `View.Leaf` (now including `Life.h`) still green and its `-E` output has no `Commands.h`, `Vaelen/Sim/`, `Vaelen/Population/` marker; `VAELEN_VIEWGATE_FROZEN_VIEW` unmoved. **DONE 2026-09-14** (PROTOTYPE) |
| 14.05 | `ChronicleView` (`Vaelen/View/Chronicle.h`), a leaf: the last 32 lines about the played person as ONE flat `char` buffer plus `LineView{Tick, Year, Kind, Begin, Length}` - no `std::string`, no handle - from `DescribeLifeEvent` over `LifeTimeline` with `RecordRefusals=1` (`PlayerHistory.h:67`) so a refusal is a sentence carrying its `RefusalName`, plus the why of the newest record (`ExportWhyWithLife`, two steps; deeper is Phase 17). `TakeChronicleView` in `Take.h`, INCREMENTAL from `ChronicleView::Since`; `MeasureChronicleView` reports Lines, Bytes, EventsRead, NonAscii, Truncated, Digest. `Chronicle.h` includes `CoreTypes.h`, `Hash.h`, `ViewApi.h`; `Chronicle.cpp` includes `PlayerHistory.h`, `Sim/History.h` | text, deterministic, edge, integration with 10.07 | `View.Chronicle` green: lines byte-equal to the matching lines of `ExportLife`; grown over 360 days equals a fresh take byte for byte, `EventsRead` per day printed; a refused Eat with no grain yields a line containing `Nothing`; `NonAscii 0`, `Truncated 0`, `Bytes <= 8192` on the 96-map round-robin; trivially copyable; the view outlives the world; `View.Leaf` still green with `Chronicle.h` added. PROTOTYPE **DONE 2026-09-14** (PROTOTYPE) |
| 14.06 | The first screen composed kernel-side: `Vaelen/View/Panel.h`, a leaf including `Frame.h`, `Life.h`, `Chronicle.h`, `Player/Intent.h`, with `TakePanel(const WorldView&, const LifeView&, const ChronicleView&, PanelView&)` - views in, lines out, no World and no `ViewSources`, nothing from `Take.h`. The page: date, self (`bound to <holder> since year N`), body (Food/Health/Rest), hours (`hours left X of Y`, held/taken/refused, `last: TooFar`), the eight verbs with cost, key and `Offered` (0 when nobody is played, dead, queue full or `Cost > Left`) with the foreseeable refusal, neighbours, company, chronicle lines, and as its LAST line `MeasurePanel().Digest` in hex. `Press(const PanelView&, Verb, Target, Amount, PlayerCommand& Out)` refuses an unoffered verb and otherwise fills Kind/Target/Amount with `Issued = 0`. `Lines(const PanelView&, char* Out)` writes the rows the widget draws and the test hashes. `Tools/Atlas --empty --panel` and `--replay FILE --panel` print those rows | unit, deterministic, two frozen digests, one measured line, edge | `View.Panel` green: **`VAELEN_PANEL_FROZEN_EMPTY`** on the unplayed 128/120 Run (reproduced byte for byte by `Tools/Atlas --empty --size 128 --years 120 --panel`, CTest `Atlas.PanelEmpty`) and **`VAELEN_PANEL_FROZEN_PLAYED`** on the 96-map round-robin after 30 days, **both held on the eight CTest legs: the six Linux presets (clang/gcc x debug/release/noasserts), `windows-msvc-debug`, `macos-debug` - MSVC release and AppleClang release are not built by any job and are not claimed**; `Bytes <= 4096`, `Lines <= 48`, every byte ASCII; queue 8/8 greys every verb with `Full` foreseen; a Press on an unoffered verb is refused before any world is asked. The two panel digests need no gate-length build (both worlds are ones 14.03 already builds); the 256 page is a MEASURED line only: `Run.Aelvor`'s already-logged 256 day gains `panel: bytes B, lines L, truncated 0, digest <16hex>`. The one 256 build CI does pay for is `Replay.Played`, costed in 14.10. PROTOTYPE **DONE 2026-09-14** (PROTOTYPE) |
| 14.07 | The UI's includes, read by the CI that cannot build the UI. `Tools/parse_engine_modules.py`: `ENGINE_MODULES` gains `VaelenGame` and `VaelenUI`; **`stub_generated_headers` runs ONCE over every module in `ENGINE_MODULES` into ONE shared generated dir created before the per-module loop** (today `:83-106` scans only the module being parsed, into a dir inside the loop at `:134-136`, so `VaelenWorldSubsystem.generated.h` from `VaelenGame/Public` would be `file not found` while VaelenUI is parsed - the control would fail on its first line; latent today only because `VaelenViewActor.h:61` and `VaelenAtlasActor.h:21` each sit inside their own module); `includes` becomes per-module - every module keeps `[SHIM, generated, public] + kernel_include_dirs()` except `VaelenUI`, parsed with `[SHIM, generated, VaelenUI/Public, VaelenGame/Public, VaelenView/Public, VaelenCore/Public, VaelenPlayer/Public]` and no other kernel dir, so `Take.h`, `Commands.h`, `Sim/World.h` are `fatal error: file not found` from a real front end, and `Vaelen::World` is an unknown name because after 14.02 no reachable header declares it. Under `--verbose` it prints `[parse] generated stubs: <n> (<names>)` once and `[parse] VaelenUI: N translation units, OK`; a `--stub-scope own` flag restores today's per-module scan for the self-test. `Tools/check_ui_fence.py` (CTest `Kernel.UiFence`, a step of the `parse` job): every `Vaelen/` include under `Source/VaelenUI` and in `Source/VaelenGame/Public` is one of `Vaelen/View/{Frame,Land,Net,Folk,Delta,Eye,Life,Chronicle,Panel,ViewApi}.h`, `Vaelen/Player/{Intent,Stream,PlayerApi}.h`, `Vaelen/Core/*.h`; refused prefixes `Vaelen/View/Take.h`, `ViewSources`, `Vaelen/Sim/`, `Vaelen/Population/`, `Vaelen/Society/`, `Vaelen/Economy/`, `Vaelen/Colony/`, `Vaelen/Infrastructure/`, `Vaelen/Gameplay/`, `Vaelen/Run/`, `Vaelen/Player/Commands.h`; the script walks the transitive closure of every allowed header (regex over `#include "Vaelen/..."` from `Source/*/Public`, as p14_closure.txt was made) and fails if any closure leaves `Vaelen/View/`, `Vaelen/Core/`, `Vaelen/Player/{Intent,Stream,PlayerApi}.h`. **Token ban as word-bounded regexes, not substrings**: `\bSubmit\s*\(`, `\bVaelen::World\b`, `\bTakeView\w*\s*\(`, `\bTakeLifeView\s*\(`, `\bBeginEnslaved\s*\(`, `\bVaelen::Run\b`, `\bFPlatformTime\b`, `\bFDateTime\b`, `\bDeltaSeconds\b`, `\bTick\s*\(`, `\brand\s*\(`; `TakePanel` exempt (it takes views); `--self-test` mutates a copy for each and carries a CONTROL that a UI file containing the comment `the operand` and the identifier `Ticker` passes. `Tools/EngineShim` gains `GameFramework/HUD.h`, `Engine/Canvas.h`, `GameFramework/PlayerController.h`, `GameFramework/GameModeBase.h`, `Components/InputComponent.h`, `InputCoreTypes.h`, `Subsystems/GameInstanceSubsystem.h`, `Engine/GameInstance.h` (with `template <class T> T* GetSubsystem()`), `Misc/FileHelper.h`, `Misc/Paths.h`, **and the existing `Engine/World.h` gains `UGameInstance* GetGameInstance()`** so 14.08's console commands parse (`HAL/IConsoleManager.h` exists). The honest limit in both docstrings: `VaelenView.Build.cs:29` makes every kernel include path transitive under UBT, so this closure check is the only thing standing between the UI and `Commands.h` | self-test (mutations, control first), checked output | `test_engine_shim.py`: the CONTROL is the healthy VaelenUI parsed with `VaelenWorldSubsystem.h` included and its generated header stubbed from the shared dir (possible only because of 14.02 AND the shared stub dir); then the existing 7 mutations plus: `#include "Vaelen/View/Take.h"` added to `AVaelenHUD.cpp`; `#include "Vaelen/Player/Commands.h"`; `#include "Vaelen/Sim/World.h"`; `Vaelen::World* W = nullptr;` in a UI TU; **`AVaelenHUD.cpp` reading `Life.HoursRemaining` where `LifeView` has `Left` - the mutation lives in an ENGINE file and the real front end catches it against the unmodified kernel header (a kernel-side rename is NOT a case: the pristine copy holds only `ENGINE_MODULES`, `:96-100`, and `kernel_include_dirs()` reads `ROOT`)**; `Press()` called with an argument dropped; and a REVERSE control: the healthy copy parsed with `--stub-scope own` must FAIL with `VaelenWorldSubsystem.generated.h` not found, proving the shared stub is load-bearing (deleting the `.generated.h` include is not a catchable case while `GENERATED_BODY(...)` is a no-op at `CoreMinimal.h:93`, and it is not listed) - each caught, none stale. `Kernel.UiFence` green on the healthy tree; `Kernel.UiFenceSelfTest` catches the grep-only cases (`FDateTime::Now()`, a `Submit(` call, `DeltaSeconds`, a header whose closure reaches `Vaelen/Sim/` through an allowed include) and passes the `operand`/`Ticker` control. The `parse` job prints `grep -ho '[A-Za-z]*\.generated\.h' Source/Vaelen*/Public/*.h Source/Vaelen*/Private/*.cpp \| sort -u \| wc -l` beside the `--verbose` line `[parse] generated stubs: <n> (<names>)` and the two are equal - on this plan's own file set n is 6 (VaelenAtlasActor, VaelenGameMode, VaelenHUD, VaelenPlayerController, VaelenViewActor, VaelenWorldSubsystem); today's tree gives 2. Not one STATUS line moved (ADR-0134's rule). VALIDATED for the scripts, which is all they claim **DONE 2026-09-14** (VALIDATED for the scripts) |
| 14.08 | `VaelenGame`, the Unreal module `ARCHITECTURE.md:165` names (added to `Vaelen.uproject` and both targets): `UVaelenWorldSubsystem : UGameInstanceSubsystem` holds `Run::Aelvor`, `Run::Door` and one `WorldGen::RegionGraphCache` behind a pimpl; the PUBLIC header includes `CoreMinimal.h`, `Subsystems/GameInstanceSubsystem.h`, the leaf view headers, `Player/Intent.h`, `Player/Stream.h`, the `.generated.h`, and names no World; it exposes `Begin(size, years)`, `AdvanceDay(n)` (n `Door::Day()` calls, each a `DayTurned` record, then re-takes World/People/Life/Chronicle/Panel), `Refusal Mean(const PlayerCommand&)` (which re-takes Life and Panel after every call, as `AdvanceDay` does after its days, so a stale panel is never how a door refusal is produced), const view accessors, `WriteStream()` via `FFileHelper` to `Saved/Vaelen/<seed>-<size>.stream`. NO Tick: the world moves on `AdvanceDay` only. **ADR-0138 says in so many words: the day turn is the one host input that is not a gameplay command; it is recorded in the stream as `DayTurned`; rule 1 is read as "no write but commands and the recorded day turn"; paused unless asked - the fixed-step question is decided here.** Console commands `Vaelen.Play [size] [years]`, `Vaelen.Day [n]`, `Vaelen.Do <verb> [target] [amount]`, `Vaelen.Stream.Write`, each resolving the subsystem through the command's `UWorld*` -> `GetGameInstance()` -> `GetSubsystem<>()` and printing `LogVaelenPlay: no game instance - run with -game` and returning when there is none. ONE format string, quoted identically here, in 14.10 and in ADR-0138, printed by `Vaelen.Stream.Write`: `LogVaelenPlay: AELVOR <size> seed <12hex>: played <name> (person P, region R) <D> days, N intents (T taken, R refused by the world, X dropped at the door), state <16hex>, log <16hex>, life <16hex>, panel <16hex>` followed by `LogVaelenPlay: verbs work W rest R eat E wait T speak S give G take K move M` (the `ByKind[9]` of the Door, minus None). T/R/D are the queue's own life counters, `OrderStats{Taken, Refused, Dropped}` (`Commands.h:235-237`), already carried by 14.04's `LifeView`: `Door::Mean` returns what `Player::Submit` returns, which is only `NoPlayer`, `Unknown`, `Full`, or `None` (and `None` means QUEUED, not done); the world's refusals (`Dead`, `Costly`, `Stale`, `Nothing`, `TooFar`, `NoOne`) are applied later by `PlayerOrderSystem`, counted in `OrderStats::Refused`, and never come back from `Submit`. The Door's verdict tally (`Answered`/`Wrong`, `ByKind`) is kept only for replay equality; through `Press()` with a fresh panel every door verdict is expected to be `None`. Per day: `LogVaelenPlay: day D year Y: H held, T taken, R refused, X ms`. The exact invocation: `UnrealEditor-Cmd.exe Vaelen.uproject -game -nullrhi -unattended -log -ExecCmds="Vaelen.Play 256 100, Vaelen.Do work, Vaelen.Day 30, Vaelen.Stream.Write, quit"` (13.07c's `Vaelen.View` is a `FAutoConsoleCommandWithWorldAndArgs` that built its own world, `VaelenViewActor.cpp:519`; this one needs a GameInstance, hence `-game`). `VaelenPresentation` is not touched | parse (14.07) headless; one pasted log line on the owner's machine | Headless: `parse` job reports 4 engine modules, 0 errors; `Kernel.UiFence` and `Kernel.WorldWiring` green. Owner: UBT `Result: Succeeded` (same build as 14.09); the invocation above prints the two `LogVaelenPlay:` lines with `D = 30`, `N = 1`, and `Tools/Atlas --replay Saved/Vaelen/41454c564f52-256.stream --panel` on Linux prints `replay: 1 of 1 answered identically, 30 of 30 days` then the same two lines byte-identical after the `LogVaelenPlay: ` prefix (the stream carries one `Recorded` and thirty `DayTurned`, so the replay runs the thirty days the engine ran); `Vaelen.View 128 120` still prints `frame abc5a5767c6cf9dd, ground 8f7f4948f49b6e86`. If the failure line appears instead, the fallback is stated now: hold Run/Door in a `UEngineSubsystem` reached by `GEngine->GetEngineSubsystem<>()`, same public header, one more build. UNVERIFIED until the line is pasted **DONE 2026-09-14** (UNVERIFIED: headless half done, the engine build is the owner's) |
| 14.09 | `VaelenUI`, the first screen: `AVaelenHUD::DrawHUD` draws `Lines()` of the subsystem's cached `PanelView` with `Canvas->DrawText`, verbatim, so the bytes on screen are the bytes `View.Panel` digests; `AVaelenPlayerController` binds keys with `UInputComponent::BindKey` (`UEnhancedInputComponent` derives from it, so `DefaultInput.ini`'s class still takes it; no asset, no UMG, no Blueprint): W work, R rest, E eat, T wait, S speak, G give, K take, M move, Tab cycles the target through `Company`/`Near`, Space = `AdvanceDay(1)` (one `DayTurned`), F9 = `WriteStream`; a held key is one press. Every verb key goes through `Press()` and hands the struct to `Mean` - the module's single write; Space is the recorded day turn of ADR-0138. `AVaelenGameMode` in VaelenUI names the HUD and controller; one line `GlobalDefaultGameMode=/Script/VaelenUI.VaelenGameMode` under `[/Script/EngineSettings.GameMapsSettings]` in `DefaultEngine.ini` (config the parse cannot see). Build.cs: Core, CoreUObject, Engine, InputCore, VaelenCore, VaelenView, VaelenPlayer, VaelenGame - not VaelenPresentation | restricted parse + `Kernel.UiFence` (headless); UNVERIFIED until built; seen at 14.10 | Headless: VaelenUI parsed under the restricted include set, 0 errors; `Kernel.UiFence` green. Owner: UBT `Result: Succeeded` in the same build as 14.08; the log carries `LogVaelenUI: <verb> -> queued\|<door refusal>` for each of the eight verbs pressed once in PIE (`queued` expected for every verb the panel offered; these lines are the door's verdicts, not a count of refusals - the world's refusals are read from 14.08's line and the chronicle). The screenshot is the gate's. UNVERIFIED until built **DONE 2026-09-14** (UNVERIFIED: written, parsed and fenced; the build and the screen are the owner's) |
| 14.10 | Phase 14 gate: a month played by hand at 256, replayed by no hand. On the T400: `Vaelen.Play 256 100` in the 13.09 level (the Phase 13 actor's 72649 instances drawn from its own world, the HUD over them), thirty days through the keys - every verb at least once, one refusal read on screen, one Move to a `Near` neighbour, Space thirty times - then F9; `stat fps` read with the HUD up between day steps; one screenshot whose last line is the panel digest. No new code: the lines it reads are 14.08's. Headless: `Tools/Atlas --replay --panel` of that stream, checked in as `Tests/Run/Streams/aelvor256-<date>.stream`, CTest `Replay.Played` in `Tests/Run/CMakeLists.txt` pinning its four digests, **costed: `TIMEOUT 1800`, `COST 4000`; expected release cost about 1.5 s of generation (`Docs/ROADMAP.md:2990`: 6.05 s for 256 x 420 years, so 100 years is a quarter of it) plus 30 detailed days of one region, the debug multiple unknown until measured - the first Linux run logs `replay: 256/100 + 30 days in N s (release), M s (debug)`; it stays on `windows-msvc-debug` unless M > 600 s, in which case `-E Shuffled` becomes `-E 'Shuffled\|Replay.Played'` and (e) names seven legs**. Then the close against section 2: ROADMAP, ARCHITECTURE (VaelenRun in the kernel map; VaelenGame and VaelenUI in the Unreal map, 3.3 rules 3-4 now describing modules that exist, rule 4 with ADR-0138's reading), DECISIONS (ADR-0136..0138), STATUS, every PROTOTYPE with its limit | measured on the machine that has the engine, then replay in CI | All of: (a) the 14.08 format, verbatim: `LogVaelenPlay: AELVOR 256 seed 41454c564f52: played <name> (person P, region R) 30 days, N intents (T taken, R refused by the world, X dropped at the door), state <16hex>, log <16hex>, life <16hex>, panel <16hex>` with N >= 30, R >= 1 (world refusals, `OrderStats::Refused`), and the `LogVaelenPlay: verbs ...` line with every count >= 1 and `move M` counted among the taken (`Taken` includes a Move, its `PlayerRefusedEvent` absent); (b) `Tools/Atlas --replay --panel` prints `replay: N of N answered identically, 30 of 30 days` and the same two lines byte-identical after the prefix; (c) fps >= 90 (<= 11.1 ms) with the HUD over the 13.09 scene between day steps (the world does not tick per frame, so no year-turn frame exists to exclude); ms per `Vaelen.Day` at 256 written down, reported not gated; (d) one screenshot showing a refusal sentence whose `RefusalName` is among the R world refusals of (a) and the panel digest of (a) as its last line; (e) **`Replay.Played` green on the eight CTest legs (six Linux presets, `windows-msvc-debug`, `macos-debug`) and `Kernel.UiFence` green in the `parse` job** - `format` and `parse` run no ctest. Any one missing and the phase stays open |

### First screen

THE LIFE SCREEN: one played person, their day, and their verbs - Canvas text drawn from a `PanelView` composed of `LifeView`, `ChronicleView` and `WorldView` and nothing else: who they are and where, `bound to <holder>`, the date, hours left, Food/Health/Rest, the eight verbs with cost and whether the page offers them, the neighbours a Move will not be refused for, the company a Speak/Give/Take can be aimed at, the last lines of the life with every refusal as a sentence, and the panel's own digest as its last row. Chosen over a map or a character sheet because 10.02 says the start is "a place in a world, not a character sheet", 13.07c-13.09 already drew the map (the read half only), and this is the smallest screen that exercises BOTH halves of the phase sentence on every keypress: every line comes from a view (through leaf headers that cannot name a World), every verb key becomes a `PlayerCommand` handed to `Mean`, the verdict comes back as a view field (the door's, which through `Press()` is `None` - queued; the refusal read on screen is the WORLD's, from the chronicle line and `OrderStats::Refused`, not the door's), and it is the first thing to feed `Intent::Move`. Because the world advances only on Space, Space is a `DayTurned` record, and `Issued` is stamped from `W.Now()` by the Door, the stream is a function of the key sequence alone - Space included - which is what makes the gate a replay rather than an adjective. Canvas text rather than UMG or Slate: legible in a screenshot, parseable by the shim, nothing the owner must author.

### Includes per engine-side task

- **14.08 `VaelenWorldSubsystem.h` (public, VaelenGame)**: `CoreMinimal.h`, `Subsystems/GameInstanceSubsystem.h`, `Vaelen/View/Frame.h`, `Land.h`, `Net.h`, `Folk.h`, `Life.h`, `Chronicle.h`, `Panel.h` (leaves after 14.02), `Vaelen/Player/Intent.h`, `Vaelen/Player/Stream.h`, `VaelenWorldSubsystem.generated.h` (stubbed from the shared dir when VaelenUI is parsed). Walked by `check_ui_fence.py`'s closure check because the UI includes it.
- **14.08 `VaelenWorldSubsystem.cpp` (private, the one engine file that holds a world)**: `Vaelen/Run/Aelvor.h`, `Vaelen/Run/Door.h`, `Vaelen/View/Take.h`, `Vaelen/Player/Commands.h`, `Vaelen/Sim/Regions.h` (the cache it owns for `TakeLifeView`), `Engine/World.h`, `Engine/GameInstance.h`, `HAL/IConsoleManager.h`, `Misc/FileHelper.h`, `Misc/Paths.h`. Allowed: this IS the gameplay-layer module of 3.3 rule 4. `VaelenGame.Build.cs`: Core, CoreUObject, Engine, VaelenCore, VaelenView, VaelenPlayer, VaelenRun and the kernel modules Run links.
- **14.09 `Source/VaelenUI`**: `Vaelen/View/Panel.h`, `Life.h`, `Chronicle.h`, `Frame.h`, `Folk.h` (leaves; closure inside `Vaelen/View/`, `Vaelen/Core/`, `Vaelen/Player/Intent.h`); `Vaelen/Player/Intent.h`; `VaelenWorldSubsystem.h`; `GameFramework/HUD.h`, `Engine/Canvas.h`, `GameFramework/PlayerController.h`, `GameFramework/GameModeBase.h`, `Components/InputComponent.h`, `InputCoreTypes.h`. NOT included, and file-not-found under the restricted parse: `Vaelen/View/Take.h`, `Vaelen/Player/Commands.h`, anything under `Vaelen/Sim`, `Vaelen/Population`, `Vaelen/Run`, `Vaelen/Gameplay`, `Vaelen/Colony`, `Vaelen/Society`, `Vaelen/Economy`, `Vaelen/Infrastructure`; `FDateTime`, `FPlatformTime`, `DeltaSeconds` refused by the fence's word-bounded regexes.
- **14.10**: no new code.

### What needs the owner's machine

- One UBT build for 14.08 + 14.09 together, verified by the pasted `-game -nullrhi` lines of 14.08 (two `LogVaelenPlay:` lines, byte-compared after the prefix against `Tools/Atlas --replay --panel`) and the eight `LogVaelenUI:` lines of 14.09. If `LogVaelenPlay: no game instance` appears, the `UEngineSubsystem` fallback costs one more build - named now so it is a decision, not an experiment.
- One editor sitting for 14.10: thirty days by hand, F9, `stat fps`, one screenshot, the stream copied out. Same afternoon as the build if the parse held.
- Everything else (14.01-14.07, the headless half of 14.10) is green on the eight CTest legs and the `parse` job before the engine machine is touched.

### Risks

- **The fence under UBT is a script, not the compiler**: `VaelenView.Build.cs:29` makes every kernel include path transitive, so VaelenUI CAN include `Take.h` and build. The restricted parse is a real front end in CI; the closure walk is the second net; the docstrings say so.
- **`Run.Aelvor`'s idle-digest claim** (`abc5a5767c6cf9dd` unmoved with nobody played) rests on the Run's default wiring being the Atlas wiring verbatim and on `Play`/`Lively` types being declared after it; the previous rounds' "every type of 01-12" would have moved it by construction (Military and Politics systems act every year). If it still moves, stop and ADR; `Atlas.Frozen128` catches it in CI, not on the T400. Phases 07-09 in the Run are Phase 15+ work if a screen ever needs them.
- **The day turn as a recorded input** is a reading of rule 1 ("no write but commands and the recorded day turn"), stated in ADR-0138 rather than assumed; the truncated-stream test in 14.03 is what shows the record is load-bearing.
- **Three closed-phase changes under ADR** (Intent/Stream out of Commands.h; the view-header leaf split; `ViewSources` widened): no layout moves, no save-format bump, the stream file is not a save. 14.02 touches twenty files by one include line each - the price of rule 1 being an include rule.
- **The cross-module `.generated.h` stub** is the first time the parser crosses modules; the reverse control (`--stub-scope own` must fail) is the reason to believe the shared dir is doing the work rather than a wider include path.
- **`-game` and the GameInstance**: the pasted-line check depends on `-game`; the failure line names the alternative. `GlobalDefaultGameMode` in ini is unparseable headless and only shows at 14.10.
- **Legacy `BindKey` under `EnhancedPlayerInput`**: `DefaultInput.ini` selects the Enhanced classes; `BindKey` is inherited and expected to work. If 5.6 ignores it, the fallback is `NewObject<UInputAction>`/`UInputMappingContext` built in C++ at startup - still no asset - and `Tools/EngineShim` gains the two stubs.
- **`Replay.Played` on `windows-msvc-debug`** is the one 256 build CI pays for in this phase; its debug cost is measured on the first Linux run and the 600 s rule above decides whether it joins `Shuffled` in the `-E`.
- **Two worlds at PIE start at 256**: the Phase 13 actor's and the subsystem's; CPU memory doubles for the build; feeding the drawer from the live world is Phase 15's first task.
- **Day cost at 256 in the editor is unmeasured**: 14.03 logs the headless number first; the gate reports ms per `Vaelen.Day` and does not gate it; `Lively=false` keeps Phase 12's systems off the bill.
- **The shim grows** (ten new stubs and two members on existing ones): ADR-0134's hazard; the control-must-pass case, the reverse control and the new mutations are the reason to believe it.
- **`BeginEnslaved` can return 0**: the subsystem prints `nobody to be`, the panel is the EMPTY page, the `played` field of the log line is empty.
- **Strangers have no names**: `PersonView` carries an `Identity` hash only; company beyond the named few is index+age+sex.
- **Chronicle truncation**: `Truncated` asserted 0 on the round-robin world; the buffer grows once if not.
- **Cut, by name**: map/atlas screen, camera, per-frame `Eye`/`Delta`, inspectors (17), family trees, document/map verbs, save/load (16), UMG/Slate, Enhanced Input assets, `DrawLive`, moving the two existing actors onto `VaelenRun`, Phases 07-09 in the Run.

### Changes from the previous round

- **Finding: Space is a key and not in the stream (rule 2; rule 1's one non-command write)**: taken - `Stream.h` gains `DayTurned{Tick}` (14.01), `Door::Day()` appends it and `Replay` is bounded by the records, returning `Days` (14.03), with the two new done-when cases (five trailing day turns replay to the same state digest; the stream minus its last day turn does not); ADR-0138 states the day turn as the one host input that is not a gameplay command, recorded, and the reading of rule 1 (14.08); 14.08's `Vaelen.Day 30` now yields thirty records so its byte comparison against `Atlas --replay` is measurable, and "First screen" says "Space included".
- **Findings: the restricted CONTROL cannot parse because `.generated.h` stubs are per-module (two findings, one defect)**: taken - `stub_generated_headers` runs once over every `ENGINE_MODULES` entry into one shared dir before the loop, the docstring says so, the control criterion is stated as "VaelenUI parses with `VaelenWorldSubsystem.h` included and its generated header stubbed", the `--verbose` line quoted is the shared count (3), and `Engine/World.h` `GetGameInstance()` plus `Engine/GameInstance.h` `GetSubsystem<T>()` are listed among the shim changes. Not taken as stated: the mutation "delete the `.generated.h` include from the subsystem header must be caught" - `CoreMinimal.h:93` makes `GENERATED_BODY(...)` a no-op, so no parser can catch it; replaced by a REVERSE control (`--stub-scope own` on the healthy copy must fail) that proves the same thing the finding wanted proved.
- **Finding: the `LifeView` field-rename mutation cannot run** (`test_engine_shim.py:96-100` copies only engine modules; `kernel_include_dirs()` reads `ROOT`): taken - turned around into `AVaelenHUD.cpp` reading `Life.HoursRemaining`, caught against the unmodified kernel header; the kernel-side rename is dropped rather than costed.
- **Finding: bare-token ban fails the healthy tree** (`rand` in "operand", `Tick(` in an override): taken - word-bounded regexes listed in 14.07, with an `operand`/`Ticker` control in `--self-test`.
- **Finding: `Near[8]` needs a built `RegionGraph`** (`Eye.h:57-62`, `Doings.h:99`): taken - `TakeLifeView(const World&, const ViewSources&, WorldGen::RegionGraphCache& Ways, LifeView&)` in `Take.h`; the subsystem and the test own the cache; `Ways.Builds() == 1` after sixty takes, using the counter `Regions.h:115` already provides.
- **Finding: 14.08's line and 14.10(a)'s line differ while 14.10 has no new code**: taken - one format string in 14.08, 14.10 and ADR-0138, plus the `LogVaelenPlay: verbs ...` line so `ByKind` is on the pasted evidence; `Atlas --replay --panel` prints `replay: N of N answered identically, D of D days` then the same two lines, so (b) is a byte comparison after the category prefix.
- **Findings: "ten CI jobs that run CTest" (twice) and "gcc, clang, MSVC, AppleClang, debug and release"**: taken - eight CTest legs named (six Linux presets, `windows-msvc-debug`, `macos-debug`), `Kernel.UiFence` in the `parse` job; the per-compiler debug/release claim dropped since `windows-msvc-release` (`CMakePresets.json:150`) is built by no job.
- **Finding: `Replay.Played` uncosted and 14.06's "no second gate-length build anywhere"**: taken - `TIMEOUT 1800`, `COST 4000`, the expected release cost derived from `Docs/ROADMAP.md:2990`, a measured line for the debug number, the 600 s rule for `-E` on Windows; 14.06's sentence qualified to the two panel digests and the 256 build named as `Replay.Played`'s.
- **Finding: `Kernel.Purity` prints no module count**: taken - `VaelenRun` in `Tools/kernel_modules.txt` (twelve today), the printed `[purity] N files, 0 violations` with N grown by six, and `--verbose | grep -c '^\[purity\] module '` = 13 in the `parse` job.
- **Finding: `check_world_wiring.py` prints "all three agree" over four columns, and the OPTIONAL names are unlisted**: taken - the two literals at `:138` and `:141` become `len(WIRINGS)`, the OPTIONAL names are enumerated in 14.03 (nine declares, eight systems, verified against the `*Types` structs of VaelenPlayer/VaelenGameplay and the `make_unique<>` class names the gate uses, `LifeChronicle` among them), and the exact expected last line is quoted: `[wiring] 4 wirings of AELVOR agree (13 declarations and 12 systems deliberately optional, each named)`.
- **A correction the findings did not ask for but the enumeration exposed**: the Run's default wiring is the Atlas wiring (fifteen types, fifteen systems; Phases 01-06 plus optional colony and chronicles), not "every type and system of Phases 01-12" as both earlier rounds wrote; that claim contradicted the frozen-digest done-when by construction and is withdrawn. Phases 07-09 are named under "Cut".
- Carried unchanged from round two: findings 1-7 of the first skeptic pass (leaf split as 14.02, restricted parse dependent on it, `TakeLifeView` in `Take.h`, grep-only mutations in `Kernel.UiFenceSelfTest`, two panel digests, the `-game` invocation with its failure line, `TakenUp`), and the judges' first-round violations (leaf grep covering Colony/Economy/Gameplay/Infrastructure/Society, `IConsoleManager.h` not claimed as new, Atlas writing JSON not a line, `Atlas.Frozen128` added, 3.3 rules 3-4 named at the close, the ini line as config, `BindKey` as a stated risk). Paths to `DECISIONS.md` and `ROADMAP.md` now carry their `Docs/` prefix, which the previous round omitted.
- **Round-3 fix: the two refusal counters were conflated** (`Door::Mean` returns what `Player::Submit` returns - only `NoPlayer`, `Unknown`, `Full`, or `None`, and `None` means queued, not done; the world's `Dead`/`Costly`/`Stale`/`Nothing`/`TooFar`/`NoOne` are applied later by `PlayerOrderSystem`, counted in `OrderStats::Refused`, and never come back from `Submit`, so through `Press()` with a fresh panel the door verdict is always `None` and a gate clause "F >= 1 refused" on the door tally was unattainable): taken - the one format string in 14.08 and 14.10 now reads `N intents (T taken, R refused by the world, X dropped at the door)` from `OrderStats{Taken, Refused, Dropped}` (14.04's `LifeView`), the Door's `Answered`/`Wrong`/`ByKind` kept only for replay equality and expected all `None` through `Press()`; the subsystem re-takes Life and Panel after every `Mean` as well as after `AdvanceDay`; 14.09's line is `LogVaelenUI: <verb> -> queued|<door refusal>` with no refusal count read from it; 14.10(a) requires `R >= 1`, (d)'s screenshot refusal is one of those R by `RefusalName`, and the Move check is "`Taken` includes a Move (its `PlayerRefusedEvent` absent)"; "First screen" says the refusal read on screen is the world's, not the door's.
- **Round-3 fix: `[parse] generated stubs: 3 (...)` hardcoded a count that is wrong on the healthy tree** once VaelenUI declares `AVaelenHUD`, `AVaelenPlayerController` and `AVaelenGameMode`: taken - 14.07 quotes `[parse] generated stubs: <n> (<names>)` and its done-when cross-checks `<n>` against `grep -ho '[A-Za-z]*\.generated\.h' Source/Vaelen*/Public/*.h Source/Vaelen*/Private/*.cpp | sort -u | wc -l`, printed by the `parse` job; on this plan's own file set n is 6 (VaelenAtlasActor, VaelenGameMode, VaelenHUD, VaelenPlayerController, VaelenViewActor, VaelenWorldSubsystem), on today's tree 2.
- **Round-3 fix: "N grown by the six files of rule 6"** - rule 6 names eight obligations, not six files, and the purity counter counts only .h/.cpp under Public/Private, excluding `*Module.cpp`: taken - 14.03's done-when reads `[purity] 206 files, 0 violations`, derived as 201 + the .h/.cpp under `Source/VaelenRun/{Public,Private}` minus `VaelenRunModule.cpp` (`Aelvor.h`, `Door.h`, `RunApi.h`, `Aelvor.cpp`, `Door.cpp` = 5); the `--verbose | grep -c '^\[purity\] module '` = 13 clause is kept.
- **Round-3 fix: `OPTIONAL_SYSTEMS += ... LifeChronicle` named a listener, not a system** (`LifeChronicle` is an `IEventListener` wired by `->Attach()`, which `check_world_wiring.py`'s `ADD` regex - only `Systems().Add(X.get())` - never sees; the same is already true of the three chronicle entries today): taken - 14.03 gives the script a `LISTEN = re.compile(r'(\w+)->Attach\(\)')` resolved through the same `MAKE` map and a third compared list "listeners", moves `PersonChronicle, SocietyChronicle, EconomyChronicle, LifeChronicle` into an `OPTIONAL_LISTENERS` dict, names the seven optional systems (`PlayerDaySystem, PlayerOrderSystem, RegardSystem, LivingSystem, ReputeSystem, FameSystem, JudgementSystem`), and quotes the expected last line as `[wiring] 4 wirings of AELVOR agree (13 declarations, 8 systems and 4 listeners deliberately optional, each named)` in place of `(... 12 systems ...)` and `4 + 8 = 12`; the `all three agree`/`the three wirings` literals becoming `len(WIRINGS)` were already in the row.

### 14.01 done - the leaf, the stream, and what the review found before the CI did

Pushed as bc8efe0 with the full suite and the adversarial review still running,
which the commit message said. Both came back with something.

**What landed.** `Vaelen/Player/Intent.h` (Intent, Refusal, PlayerCommand and
its 24-byte assertion, the two name tables) includes CoreTypes.h and
PlayerApi.h and nothing else; `Commands.h` includes it back, and nothing
compiled before is different. `Vaelen/Player/Stream.h` carries the three record
kinds - `Recorded` 40 bytes, `TakenUp` 16, `DayTurned` 8, padding named - and
the text form, one record per line under `vaelen-stream 1 <seed> <size>
<prehistory> <years>`. The five gate tests use them instead of five private
copies. A month of a life is 73 records and 1538 bytes, round trip
byte-identical.

**What the review found** (three lenses, fifteen findings, two refuters each;
eleven confirmed, four refuted) and **what the CI found** (two red legs of ten):
one blocker, a sentinel tick that was also a value; the tie rule at equal
ticks backwards against the gates that record it; a version field that did
nothing; a line count off by one; a probe that fenced one of the leaf's two
headers and compiled under no warning standard; an unformatted file; and, from
the Windows leg alone, MSVC C4701 on the decoder's short-circuit chain, which
the review had raised and gcc and clang had refuted. All seven corrections and
the reasoning are in ADR-0136's *Applied* section; the tie rule is now
**takings, then commands, then day turns**, which is the order a life is lived
in, and `Player.Stream` has eight tests.

**The lesson is the same one as the last two times**: the fast checks exist to
be run before a push, not after the leg goes red. And a review that finishes
after the push is a review of a pushed commit; the corrections are a second
commit, and this section says so rather than folding them in.

STATUS: PROTOTYPE. Green on the eight CTest legs with the second commit; the
clang-format leg green with it; the engine parse unaffected (nothing under
Source/Vaelen* that the shim reads changed).

### 14.02 done - the view headers as leaves, and the first CTest of the ADR-0135 pair

The defect the planning found (ADR-0137): the six view headers each included
`Frame.h`, and `Frame.h` included eight kernel headers so that `ViewSources`
and `TakeView(const World&, ...)` could be declared beside `WorldView`. The
closure of `Frame.h` was 64 project headers and reached
`Player/Commands.h` - `Submit(World&)` - through `Gameplay/Fame.h`. A read-only
surface that could name the write, by include.

**What moved: declarations, and only those.** `ViewSources` and the six
`Take*` - `TakeView`, `TakeMapView`, `TakeNetView`, `TakePeopleView`,
`TakeViewFor`, `BordersBetween` - are in `Vaelen/View/Take.h`, with the kernel
includes and the `class World;` that came with them. `Frame.h`, `Land.h`,
`Net.h`, `Folk.h`, `Delta.h`, `Eye.h` include Core and ViewApi and nothing
else; `Eye.h` dropped `Sim/Regions.h` and keeps `Unreached` with a note.
Fifteen files that take a view include `Take.h`, one line each. The drawer
changed nothing.

**What it measures to.** `g++ -M`: `Frame.h` 64 -> 4 project headers; the
other five 5 each; `Take.h` 70. `Commands.h` in the old closure, in none of
the six now. `grep -lE 'Vaelen/(Sim|Population|Society|Economy|Colony|
Infrastructure|Gameplay|Player/Player|Player/Commands)'` over
`Source/VaelenView/Public/Vaelen/View/*.h` returns `Take.h` and nothing else.

**What holds it.** `Tests/View/Probe_ViewLeaf.cpp` - every view header but
`Take.h`, plus `Player/Intent.h`, compiled with Core, View and Player public
headers on the include path, linked to `vaelen_build_flags` and to no
library - CTest `View.Leaf`. Mutation-tested before the commit: a kernel
include regrown in `Frame.h`, in `Eye.h` (`Sim/Regions.h` back) or in
`Folk.h` (`Population/Persons.h`), and `Take.h` included by the probe, each
fail the build; an old-style cast in the probe fails it too (the flags are
real); the control builds. And **`Atlas.Frozen128`**: `VaelenAtlas --size 128
--years 120` then `check_atlas_output.py --expect frame=0xabc5a5767c6cf9dd
ground=0x8f7f4948f49b6e86` - the ADR-0135 pair, held until today by a
paragraph in DECISIONS.md and by nothing a CI leg reads. Green after the
split; red on one changed digit of either; `--expect` has a self-test case.
`VAELEN_VIEWGATE_FROZEN_VIEW` and `_STATE` unmoved.

162 tests locally, 159 + `View.Leaf` + `Atlas.Runs128` + `Atlas.Frozen128`;
`Tools/verify_fast.sh` green (format, purity, shim 7/7, parse 6 TU with the
one new include in `VaelenViewActor.cpp`, wiring 3/3).

STATUS: PROTOTYPE, as the row says; the leaves are the surface 14.04's
`LifeView` and 14.08's subsystem build on. Next: 14.03, `Replay()` and
`Door`.

### 14.03 done - the thirteenth kernel module, and the wiring a host uses

`VaelenRun`: `Vaelen/Run/Aelvor.h` (one wiring of a played AELVOR),
`Vaelen/Run/Door.h` (the door its host's inputs come through, and `Replay`),
`RunApi.h`, `Aelvor.cpp`, `Door.cpp`, `VaelenRunModule.cpp`; the eight
obligations of rule 6 met (kernel_modules.txt, root CMake, Build.cs, its own
CMake listing sources, the `Public/Vaelen/Run/` tree, one Module.cpp, the
uproject, both targets); `Tests/Run` with `Run.Aelvor`, `Run.Door`,
`Run.Registry`, `Run.Shuffled`.

**The wiring.** `Aelvor::Kernel`'s constructor is the Atlas wiring verbatim -
fifteen types in Atlas order, fifteen systems - and the frozen pair says so:
`Run::Aelvor` with nothing set is `frame abc5a5767c6cf9dd, ground
8f7f4948f49b6e86` at 128/120, the ADR-0135 pair, asserted by `Run.Aelvor`
beside `Atlas.Frozen128`. Behind `Options{Size, PreHistory=300, Years=120,
Seed, Colony, Play, Lively}`: Colony adds `ColonyTypes` and `MiningSystem`
after Polity as the Atlas does; Play adds the six Phase 10 type sets after
Colony and `PlayerDaySystem`, `PlayerOrderSystem`, `RegardSystem`, `Doings`
and the `LifeChronicle` listener, as `Test_PlayerGate` wires them; Lively
adds Phase 12's living, repute, fame and judgement as `Test_GameplayGate`
does, and implies Play. **The idle claim holds**: a Run with Play and nobody
taken up has the same frame and ground digests as one without (`Run.Aelvor`,
at 96), which is what every Play option rests on.

**The door.** `Door::Mean` stamps `Issued = Now()` whatever the caller wrote
(asserted with 0 and with 12345), submits, and records `Recorded{Now(), C,
Verdict}`; `Door::Day` records `DayTurned{Now()}` at the tick it is turned on
and then turns it; when the played person is no longer alive afterwards they
are released and another is taken up, recorded as `TakenUp`. `Replay(Fresh,
stream)` is bounded by the records: for each `DayTurned`, submit every
`Recorded` due, turn the day, take up every `TakenUp` due (releasing whoever
was played, so a replay never has to know why a life ended); what was
recorded after the last day turn is submitted last. `Run.Door`: a year of
the eight verbs in a round at 96 plus five empty days, encoded, decoded and
replayed into a fresh Run - `Wrong=0`, `Days=365`, `Answered=360`, every
`ByKind` 45, and equal state, log and life digests, the life word for word;
**the same stream minus its last `DayTurned` replays to another state** -
the record is load-bearing, which is ADR-0138's claim. A stream of another
seed, of another size, into a Run without Play or before `Begin()` is
refused with `Refused=1` and nothing replayed.

**What a replay cannot know**, named in `Door.h` rather than hidden: a
played person who died with nobody left to take up. The Door releases them
and records nothing; the replay keeps the dead mark, and the commands after
it are refused `Dead` where the original said `NoPlayer`. A record kind for
it is a later task if a stream ever meets it. And `StartRules` are the host's
configuration, not an input: a replay must be given the same ones, and the
tests are; `Tools/Atlas --replay` uses the defaults.

**Measured, not asserted (ADR-0109)**: `run: day mean 1.2 ms, max 33.8 ms at
256 with the colony` on the container that runs the tests, release gcc, one
region detailed, thirty days played. The world was built in 1.3 s. What the
editor's day budget is read against.

**The tool.** `Tools/Atlas --replay FILE` reads a stream, builds the Run from
the stream's header (the world is the stream's, not the command line's; the
colony and the start rules are the host's), replays it, and writes a REPLAY
document - `"kind":"replay"`, the run, the stream's counts, the report with
its three digests, and the three view digests after it - exit 1 when the
stream is of another world or any answer differed, so a CTest entry can hold
a stream to its world (14.10's `Replay.Played`). `--empty` is the same with
no stream: the Play wiring with nobody taken up, the baseline a played stream
is compared against; CTest `Atlas.Empty` runs it at 48. The default path is
untouched: `Atlas.Frozen128` green.

**The guard.** `check_world_wiring.py` compares four wirings and three lists:
declarations, systems, and now LISTENERS (`X->Attach()`, resolved through the
same `make_unique` map), because a chronicle is not a system and the `Add`
pattern never saw the three that sat in `OPTIONAL_SYSTEMS` doing nothing. The
optional lists are extended by name, each with "Run::Aelvor only, behind
Play/Lively": `[wiring] 4 wirings of AELVOR agree (13 declarations, 8 systems
and 4 listeners deliberately optional, each named)`. Its first run on the new
file found SIXTEEN declarations in `Aelvor.cpp`: the header comment had
spelled out the idioms it matches, and the regex read the comment. Reworded,
and the comment now says why. Mutation-tested: a non-optional class attached
in one wiring only, an `Attach()` with no `make_unique` to resolve it, and
`BondageSystem` added after `PolitySystem` in the Run alone are each caught
at their row; the control agrees. **What it does not catch, by design**: an
OPTIONAL type declared out of place (`StartTypes` before `Polity` passed the
guard), because optional names are removed before the orders are compared.
What would catch that is the frozen pair, if the shifted ids change the
world - and nothing, if they do not. Named as a limit rather than widened
into a pattern; the fix, if it is ever needed, is a position rule per
optional name.

**Counts.** `[purity] 210 files, 0 violations` and thirteen `[purity] module`
lines - the row said 206, derived from 201 before 14.01 and 14.02 added five
files; the `parse` job now prints the module count and fails unless it is 13.
167 CTest entries (162 + `Run.Aelvor`, `Run.Door`, `Run.Registry`,
`Run.Shuffled`, `Atlas.Empty`). `VaelenRun.Build.cs` and `VaelenRunModule.cpp`
are UNVERIFIED until 14.08's build on the engine machine, and say so.

**The review** (three lenses, seven findings, two refuters each; two
confirmed, five refuted as documented limits or intended contract) and the
second commit it produced. Confirmed: `Door::Mean` recorded a command
answered `NoPlayer` - the world untouched - and on one tick the text form and
`Replay` put takings before commands, so a host whose input fired before its
first `TakeUp` on the same tick would have its refused command replayed
AFTER the taking, accepted and executed: `Wrong=1`, another state. A
`NoPlayer` answer is not a record now, `Door.h` says why, and `Run.Door` has
the case (a command meant before anybody is played, then a taking, ten
played days, replayed to the same world). And the `parse` job's "Kernel
modules" step piped the purity checker through `tee | tail`, which under
GitHub's `bash -e` without `pipefail` replaced the checker's exit status with
tail's 0: the step printed the violation count as if it enforced it, and
enforced only the module count. `set -o pipefail` now. Also taken from the
refuted set, cheaply: `Aelvor::Day()` before `Begin()` turns nothing rather
than failing a check in the history. Left as documented: the day-turn records
are a count, not ticks checked against the clock; `Colony` and the start
rules are the host's configuration and not in the stream header; the row's
`Days=360` is `Days=365` in the test - 360 played days plus the five empty
ones the truncated-stream clause needs.

STATUS: PROTOTYPE. Next: 14.04, `LifeView`.

### 14.04 done - the life, as the screen that shows it needs it

`Vaelen/View/Life.h`, the seventh leaf: `LifeView`, 1608 bytes, no padding,
trivially copyable, standard layout - who and where (index, region, alive,
age, two names), what the life was at its first moment (region, holder, year,
bond kind, the holder's name), the day (awake, spent, left, days lived,
missed), the body (food, health, rest, hunger), the queue (held, taken,
refused, dropped, the last refusal, the first eight waiting as
`PlayerCommand`s), the regard (repute, known, kindnesses, wrongs, eight
`KnownView`s with names), `Cost[16]` from `OrderRules::HoursOf`, `Near[8]` -
the neighbours a Move will NOT be refused for, which is adjacent AND detailed
(`Doings.cpp`'s Move rule, not adjacency alone as the row said) - and
`Company[16]` of the alive in the same region, lowest index first, with
names. Every name is fixed `char[32]`, NUL-terminated, printable ASCII, and
nothing after the NUL: `MeasureLifeView` hashes every byte of the struct.
`Life.h` includes CoreTypes, Hash, ViewApi and `Player/Intent.h`; the probe
now includes it, and a kernel include regrown in it (`Player/Commands.h`,
`Sim/Regions.h`) fails the probe; its `-E` output carries no `Commands.h`,
`Vaelen/Sim/` or `Vaelen/Population/` marker.

`TakeLifeView(const World&, const ViewSources&, RegionGraphCache& Ways,
LifeView&)` is in `Take.h`, mirroring `TakeViewFor`: the graph is the
caller's. `ViewSources` gains `HasLife` and the Hour, Order, Regard, Start,
Need and Family types - so `Take.h`, not `Life.cpp` alone, names those
headers; the row's "the one TU including them" holds for the `.cpp` and could
not for the type declarations. `Run::Aelvor::Sources()` fills them under
Play. One walk of the person pool per take for every name (a `PersonIndex`),
0.03 ms at 96.

`View.Life`, 5 tests, 343 checks, on a played 96-map through `Run::Aelvor`
(the first View test to take somebody up rather than declare the Player types
by hand; `Tests/View` links `Vaelen::Run`): flat and padding-free; nobody
played is an empty life with the clock and the costs still there, and no
graph built; every number equals the kernel accessor - `FindPerson`,
`NamePerson`, `NameRegion`, the needs pool, `StartOf`, `HoursOf`/`HoursLeft`,
`OrdersOf` and its ring, `RegardOf`/`ReputeOf` (absent on a one-day-old life,
and then the view says zero), `OrderRules{}.HoursOf`, every `Near` entry
`AreAdjacent` and `IsDetailed`, the company alive, there, ordered, named;
sixty takes leave the state and log digests unchanged and `Ways.Builds() ==
1`; the view outlives the world. `VAELEN_VIEWGATE_FROZEN_VIEW` and `_STATE`
unmoved. The fifth test enters the two name branches the fixture never did:
somebody KNOWN (a Speak aimed at `Company[0]`, three days, `Known[0].Name`
equals `NamePerson`) and somebody who HOLDS the played person (a bound start
on AELVOR at 128/120, `HolderName` equals `NamePerson`; the 96-map offers
none, and the test says so rather than assuming). A neighbour is detailed the kernel's way - `RequestDetail` and the
days until the yearly bridge honours it; `PromoteRegion` materialises people
without the mark the Move rule reads, which is why the first draft of the
test saw `0 near`.

What the review of this commit found (seven findings, two refuters each; two
confirmed, five refuted as documented limits): ARCHITECTURE's VaelenView row
said the leaves include Core and `ViewApi.h` only, and `Life.h` includes
`Player/Intent.h` too - the row says so now; and the queue was compared by
`Kind` alone with no Known or Holder name ever asserted - the whole
`PlayerCommand` is compared now (`memcmp`), the company's `Years` too, and
the fifth test above exists. Fixing it found a trap worth a line in
`Aelvor.h`: `Aelvor::Submit` stamps nothing, so a command with `Issued` left
at 0 is `Stale` (`OrderRules::StaleAfter`, 720 ticks) by the time the day
reads it - the first draft's Work and Speak were both refused that way and
the test had not noticed, since it only asked for numbers equal to the
kernel's. `Door::Mean` stamps `Now()`; a host that goes through `Aelvor`
directly must. The test now asserts the Work was taken and the Speak at
nobody refused.

Not done here, by name: `ChronicleView` (14.05) and the panel (14.06); the
holder's CURRENT bond (`Society::BondOf`) - the view carries the start's.
The row's line references drifted (`HoursOf` is `Commands.h:81`, `TakeViewFor`
is in `Take.h` since 14.02); the code is as described.

STATUS: PROTOTYPE. Next: 14.05, `ChronicleView`.

### 14.05 done - the last lines of the life, as the screen that shows them needs them

`Vaelen/View/Chronicle.h`, the eighth leaf: `ChronicleView`, 7816 bytes, no
padding, trivially copyable, standard layout - the last 32 lines about the
played person as ONE flat `char` buffer (`Text[6144]`, each line
NUL-terminated and packed from the front, oldest first) with a `LineView`
per line, plus the why of the newest thing that happened because of them
(`Why[2]`, `WhyText[512]`: the thing, then `  because ...` - two steps;
deeper is Phase 17). `LineView` is the row's `{Tick, Year, Kind, Begin,
Length}` and TWO more, `Verb` and `Refused`: `Kind` is a `LineKind` (Acted,
Refused, Walked, Born, Died - the five kinds `LifeTimeline` keeps), `Verb`
the `Intent` of an act or a refusal and `Refused` the `Refusal` of a
refusal, so 14.06's panel can grey or colour a row by code without parsing
its text. `Chronicle.h` includes CoreTypes, Hash and ViewApi, as the row
says and nothing more - `Verb` and `Refused` are the numbers of `Intent` and
`Refusal`, carried as `uint32`; a panel that wants their names includes
`Intent.h` itself. The probe includes it (`chronicle 7816 bytes`).

`TakeChronicleView(const World&, const ViewSources&, ChronicleView&)` is in
`Take.h` and INCREMENTAL, as the row asked: `ChronicleView::Since` is the
count of log events already read, the next take reads `Log.At(i)` from there
to `Count()`, keeps the ones about the played person by the same five kinds
`LifeTimeline` keeps (the filter is written out here rather than calling
`LifeTimeline`, which walks the whole log every call - the one thing an
incremental take must not do), describes them with `DescribeLifeEvent` (so
the words are `ExportLife`'s), appends each line dropping the oldest until
it fits (`Dropped` counts them), and returns the events read. A change of
played person starts the view over, and so does another world: a log shorter
than what was read, or one whose event at `Since - 1` does not hash
(`Event::Hash()`, kept as `LastHash`) to the one this view read last - two
worlds of the same seed that diverged before the cursor are told apart by
that, and a view resumed into either is that world's fresh view. The why: any new event whose `Cause`
is an event about the played person (`FindEvent`, a binary search) becomes
`WhyOf`, the newest wins, and its text is retaken only when `WhyOf` moved -
the first two lines of `ExportWhyWithLife`, which is the block `ExportLife`
prints after `why:`. The tail of every buffer is zero, so `MeasureChronicleView`
hashes the whole struct and a view grown take by take is the fresh one.

`ViewSources` gains `HasGoods`, `Economy::MarketTypes Markets` and
`Society::OrganizationTypes Organizations` (ADR-0137, widened again), so
that the `LifeContext` the take describes with is the one `Run::Aelvor::Life()`
describes with - `Goods` set, the economy speaking for the society and the
person layers - and a line about a stock caused by a Give is worded by its
own layer, to the byte, rather than the plainer person sentence. Without them
(`HasGoods` false) the person layer speaks; that is a plainer chronicle, not
an error. `Run::Aelvor::Sources()` fills them.

The row's `RecordRefusals=1` is applied where it lives: `Run::Aelvor`'s
`LifeChronicle` is built with `LifeChronicleRules{RecordRefusals = 1}`
(`Aelvor.cpp`), so a played life's refusals are chronicle RECORDS (what
`ExportChronicleWithLife` and `CheckLifeChronicle` read) as well as sentences.
The view itself never needed the rule: `LifeTimeline` reads the event log,
where `PlayerRefusedEvent` is always published (`Commands.cpp`), which is why
a refusal was a sentence in `Aelvor::Life()` before this task. The unplayed
digests cannot move (the listener is attached under Play only) and the Door's
replays compare a world with itself; Run.Door and Run.Aelvor green as before.

The row's "a line containing `Nothing`": the sentence is `could not ate:
nothing to do it with.` - `RefusalName(Refusal::Nothing)`, lower case, as
`PlayerHistory.cpp` writes it (`VAELEN_LIFE_FROZEN_TEXT` holds those words,
and this task does not touch them). The test asserts the name and, beside
it, `LineView::Refused == Refusal::Nothing`: the code IS the `Nothing`.

`View.Chronicle`, 7 tests, 5999 checks, on the 96-map through `Run::Aelvor`
and `Run::Door`: flat and padding-free (`sizeof 7816 <= 8192`); nobody played
is an empty chronicle with the clock on it and nothing read; the year of the
eight verbs of Run.Door with the view taken after every day, then once from
nothing - the same 7816 bytes; 32 lines held, 329 dropped, 1908 bytes of
text, `Truncated 0`, `NonAscii 0`; every line held equals the matching line of
`ExportLife` (every act, `MaxActs = 0`) word for word and its `Tick`, `Kind`,
`Verb` and `Refused` are the log's for the last 32 events about them; both
why lines equal `ExportLife`'s and the cause is an Acted line; every
`Refused` line contains `could not` and its `RefusalName`, no other does; the
tail is zero and every line terminated where `Length` says; without the
goods (`HasGoods` false) the lines and the `WhyOf` are the same; sixty takes
with nothing happening read 0 events and move nothing; released, the view is
empty, and taken up again it is the new life's from its first event. A walk
- a neighbour detailed the kernel's way, then a Move - is two lines the same
tick, `walked to Aigi` (Acted, Move) and `walked from Iakhas to Aigi`
(Walked), and the why is those two the other way round, `ExportLife`'s to the
byte. Another world - the same seed, five days of Work against five of Wait,
or a world at its first moment - starts the view over into that world's
fresh view. A refused Eat with no grain - the grain within reach taken away
by `Economy::AddStock`, the kernel's own, 55 units on that world, and none
left where `Doings::HasGoods` looks - is `Year 300, age of era 4: Eikha could
not ate: nothing to do it with.` with `Verb Eat` and `Refused Nothing`. The
view outlives the world. `VAELEN_VIEWGATE_FROZEN_VIEW`, `_STATE` and the
ADR-0135 pair unmoved.

Measured, not asserted: events read per day on the round-robin, min 1, max
79821 (the first day, which crosses the year: everything the yearly systems
publish is in the log, and the incremental take walks past it once; the
next eleven days read `2 1 2 1 1 1 1 1 2 1 2`), mean 223; the buffer is full
on day 31; the fresh take reads the 80270 events of the 60-year world in
1.5 ms (release gcc).

What the review of this commit found (five readers, two refuters per
finding): the why's truncation path could underflow `WhyTextBytes - 1 -
WhyUsed` once a why line had filled the buffer, and `Truncated` counted a
why cut again at every retake, so a grown view could differ from a fresh
one - the why now has its own `WhyTruncated`, reset with the why, a room
that cannot go below zero, and `MeasureChronicleView` sums both; the
`Since > Count` restart returned a wrapped count - it returns the events
read from zero; a world of the same seed that had diverged was resumed into
silently - `LastHash`, above; `Chronicle.h` included `Intent.h` it did not
use - removed; `View::ChronicleStats` shared its name with
`History::ChronicleStats` - `ChronicleViewStats`; and the tests asserted
neither the line numbers against the log, nor a Walked line, nor the
restart, nor the goods-less path, nor that the grain was gone - the 7 tests
above do. Admitted rather than fixed: `RecordRefusals = 1` in `Run::Aelvor`
lets a played life's refusals count against `MaxRecordsPerYear` (12) with
its doings - the records are 10.07's, the row asked for the rule, and a life
that is refused twelve times a year has its record say so; a Died line is
never produced by these tests (nobody dies to order); `EventsRead per day`
is printed for the first twelve days and summarised for the rest.

Not done here, by name: the panel (14.06) that composes this with `LifeView`
and `WorldView`; a why deeper than two steps (Phase 17); the record-side
chronicle (`ExportChronicleWithLife`) in the view - the screen shows the
life, the records are 10.07's. A line longer than the whole buffer is cut and
counted (`Truncated`); nothing the kernel writes is that long, and the cut
runs under no test.

STATUS: PROTOTYPE. Next: 14.06, the panel.

### 14.06 done - the first screen, composed kernel-side

`Vaelen/View/Panel.h`, the ninth leaf: `PanelView`, 4064 bytes, no padding,
trivially copyable - the PAGE, as rows of printable ASCII. `TakePanel(const
WorldView&, const LifeView&, const ChronicleView&, PanelView&)` takes no
World, no `ViewSources` and nothing from `Take.h`: three views in, rows out,
no allocation. The page is the row's: the date and the world, who they are
and who held them (`bound to <holder> since year N`), the body, `hours left X
of Y`, the queue with its last refusal, the eight verbs with cost, key and
whether the page offers them, the neighbours a Move will not be refused for
with the people in each, who is here, the last sixteen chronicle lines, and
as its LAST row the page's own digest in hex.

`RowView{Kind, Verb, Begin, Length}` per row and `VerbView{Verb, Cost,
Offered, Foreseen, Key}` per verb, so a widget greys a row or binds a key by
number without parsing text; the keys are the letters 14.09 binds - `T` wait,
`W` work, `R` rest, `E` eat, `M` move, `S` speak, `G` give, `K` take - and
they live in the view, so the UI binds what the page says rather than
agreeing with it by hand; `Lines(const PanelView&, char* Out, uint32
Bytes)` writes the rows joined by newlines - the row's signature plus the
buffer's size, because a writer that cannot be told how much room it has is
not a writer this project ships. `MeasurePanel` reports Rows, Bytes,
TextBytes, NonAscii, Truncated, Dropped, Offered and the digest, RECOMPUTED
from the text rather than read back from the field, so a page whose digest
row lies fails rather than agrees with itself. `Truncated` counts a row that
began and ran out of bytes; `Dropped` a row there was no room to begin at
all - a page that quietly stopped would be a page whose reader cannot tell
it stopped, and what does not fit is the NEWEST of the life.

What the page foresees, from the three views and nothing else: `NoPlayer`,
`Dead`, `Full` (the queue at 8), `Costly` (a verb costing more hours than the
whole day gives - the kernel's own rule, `Commands.cpp`), `TooFar` (a Move
with no detailed neighbour) and `NoOne` (a Speak, Give or Take with nobody
there). The one obstacle that is not a refusal is the hours left: what today
cannot pay for waits for tomorrow rather than being refused, so the page
writes `- not today` and `Press` answers `Costly`, the nearest true word the
enum has; the header says so. What the page CANNOT foresee - no grain to eat,
somebody who dies before the hour comes - is the world's answer and arrives
as a chronicle line. `Press` fills Kind/Target/Amount with `Issued = 0` (the
door stamps that) and answers `Unknown` for anything but the eight.

Two pages frozen, and the second is the first screen itself:
`VAELEN_PANEL_FROZEN_EMPTY 0x54787451e65766c1` on the unplayed 128/120 Run -
which is also, byte for byte, the empty play (the Play wiring with nobody
taken up), asserted here and printed by `Tools/Atlas --empty --size 128
--years 120 --panel` - and `VAELEN_PANEL_FROZEN_PLAYED 0x26ef4024725cd4aa` on
the 96-map round-robin after thirty days. Two CTest entries hold the tool's
page and not one: `Atlas.PanelEmpty` is its exit code and `Atlas.PanelFrozen`
its digest row, because a CMake test with `PASS_REGULAR_EXPRESSION` passes on
the match alone and never looks at the exit code. Both reproduce on linux-gcc-release and
linux-clang-debug here; the other six legs are the CI's to answer, and the
row claims eight.

`View.Panel`, 9 tests, 3493 checks: flat and 4064 bytes; three DEFAULT views
- a world nobody has looked at - still compose a page, which is the claim
that the screen needs no world; the two frozen pages; every verb's cost
against `OrderRules::HoursOf` and `LifeView::Cost`, its key, its Offered rule
and the two refusals the page foresees from the life; a queue filled to 8/8
greys every verb with `Full`, and a `Press` then leaves the kernel's own
`Refused` and `Taken` counts unmoved - the page refused it and the world
never saw it; `Lines` is the rows joined by newlines and nothing else, a
buffer too small writes only a terminator, every row is printable ASCII
terminated where its `Length` says, the tail of the text is zero; one changed
byte moves the digest and `MeasurePanel` then disagrees with the field; the
page outlives the world and `Press` still answers on it.

And every ROW, word for word, from three views written by hand in the test -
no world at all, which is what a pure function allows: the date, `Eikha of
Iakhas, 25`, `bound to Ordihumen since year 275`, `food 243  health 255
rest 185`, `hours left 2 of 16`, the queue, `last: too far to walk`,
`near: 27(412) 31(88)`, `here: Ukit, Aifus, ... and 852 more`, the chronicle
line, and each verb row - `[T] wait      1h  ok`, `[W] work      4h  -  not
today` when the hours are short, `[W] work      4h  -  longer than a day`
when the whole day is, `[M] move      3h  -  too far to walk` with no
neighbour, `[G] give      1h  -  nobody there` with nobody here. A free
person has no bound row; a dead one is offered nothing and says `, dead`. A
page that runs out counts what it lost: sixteen chronicle lines of two
hundred letters drop one row (`Dropped 1`, `Truncated 0`), one line of three
thousand is cut (`Truncated 1`), and both keep the digest row.

Measured, not asserted: the 256 world with the colony, in `Run.Aelvor`'s
already-logged day - `panel: bytes 1419, lines 32, truncated 0, digest
9c2551479f7ea9cb, taken in 2.71 ms` (release gcc; the take of the three views
is most of that, the page itself 0.04 ms at 128). The empty page is 16 rows
and 514 bytes; the played one 33 rows and 1458 bytes.

What the review of this commit found (five readers, two refuters each) and
what it changed: the verb keys were `1`..`8` while 14.09 binds letters - the
page now carries the letters, which moved both frozen digests before any UI
was written against them; `Lines` wrote a PARTIAL page into a buffer that
held some rows but not all, which its own header called impossible - it is
all of the page or none of it now; the "the world never saw it" proof
compared `Refused` and `Taken`, which a real `Submit` would not have moved
either, and compares `Held` now, which it would; `Press` on a page nobody
composed answered `Costly` for a verb that is not a verb, because slot zero
matched `Intent::None` - empty slots are skipped now; the chronicle row was
read as a C string from a `Begin` the view itself gave, and is read by
`Length` within the buffer now, as `MeasurePanel` reads its rows; and a row
that did not fit was simply gone, which `Dropped` now counts. The frozen
pages are the pages after all of that. The findings the refuters killed: a
forged `PanelView` (a struct no `TakePanel` wrote) is not a case this module
defends against beyond not reading past its own buffers, and the digest is
of the page's ROWS by design - the numbers beside them are asserted against
the kernel in the verbs test rather than hashed.

The tally, for the record, because the refuters finished after the
corrections were already pushed: ELEVEN findings survived them, collapsing to
the seven distinct defects above - `Lines` was found by three dimensions at
once and the missing text coverage by four. The commit that fixed them said
"six", counting the defects it had read rather than the findings that
returned; this is the number the review actually gave.

Not done here, by name: the UE side (14.08, 14.09) and the include fence that
reads this header (14.07); a region NAME for a neighbour, which no view
carries - the page prints the index and how many live there; the holder's
CURRENT bond, which is 14.04's limit still. A `PanelView` that no `TakePanel` wrote is read no
further than its own buffers and is not otherwise trusted.

STATUS: PROTOTYPE. Next: 14.07, the UI's includes read by the CI that cannot
build the UI.

### 14.07 done - the UI's includes, read by the CI that cannot build the UI

The fence exists before the code it guards, which is the whole point of doing
this task before 14.08 and 14.09: the UI is written UNDER it rather than
checked after. What it guards until those tasks write `Source/VaelenGame` and
`Source/VaelenUI` is `Tools/UiWitness`, a miniature of each - a world
subsystem holding the run, a HUD drawing `Lines()`, a controller binding the
page's own keys, a game mode naming the two classes - built by nothing, in
`Vaelen.uproject` nowhere, parsed and fenced like the real thing. Its README
says what each file is there to prove. When the real modules land, the tools
prefer them (a module with a `Private` directory under `Source` always wins)
and the witness stays as what the self-tests mutate, which is what keeps the
mutations off the real code.

`Tools/check_ui_fence.py`, CTest `Kernel.UiFence` and `Kernel.UiFenceSelfTest`,
a step of the `parse` job, and a line of `verify_fast`: every
`#include "Vaelen/..."` under the UI's roots is a view leaf, the command
surface (`Intent`, `Stream`, `PlayerApi`) or `Vaelen/Core/`; the TRANSITIVE
closure of each of those is too, so an allowed header that grows a kernel
include stops being allowed - which is exactly what `Frame.h` had done before
14.02; and thirteen word-bounded regexes refuse what an allowed include still
permits: `Submit(`, `ViewSources`, `Vaelen::World`, `TakeView*(`,
`TakeLifeView(`, `TakeChronicleView(`, `BeginEnslaved(`, `Vaelen::Run`,
`FPlatformTime`, `FDateTime`, `DeltaSeconds`, `Tick(`, `rand(`. `TakePanel` is
deliberately absent: it takes views. Word-bounded and not substrings, and the
self-test's CONTROL is a file saying "the operand" and "Ticker" - a checker
that cries wolf is a checker somebody turns off. 16 mutations, the closure and
the unnamed folder, each caught, control clean. (Eleven regexes and 12
mutations is what this paragraph said until the corrections below; the row at
14.07 asks for eleven and puts `ViewSources` among the refused prefixes,
the implementation moved it into the token list and added `TakeChronicleView`,
and four of the thirteen had no mutation at all.)

`VaelenGame` is read everywhere but its `Private` directory, and that
exemption is the seam: the module that owns the world may name `Vaelen::Run`
and `Take.h` in its `.cpp` and may not in its header. What the fence reads is
the MODULE and what it skips is named out loud, because UnrealBuildTool
compiles the whole module tree and a list of two subdirectory names left the
rest of it unread - see the corrections below. The witness proved both halves
compile that way.

`Tools/parse_engine_modules.py` gained the four things the row asked and one
the witness forced. `ENGINE_MODULES` has four names now; `stub_generated_headers`
runs ONCE over all of them into ONE directory made before the loop, because
14.09's HUD includes 14.08's subsystem header and a per-module scan leaves
that header's generated stub "file not found" on the UI's first line - which
is now a REVERSE CONTROL in the self-test: the healthy copy parsed with
`--stub-scope own` must FAIL, and does. `includes` is per-module: every module
keeps `[SHIM, generated, public] + kernel_include_dirs()` except `VaelenUI`,
which gets a LITERAL list - SHIM, generated, its own Public, VaelenGame's
Public, and only VaelenView, VaelenCore and VaelenPlayer of the kernel - so
`Take.h`, `Commands.h` and `Sim/World.h` are `file not found` from a real
front end and `Vaelen::World` is an unknown name. A literal list on purpose:
`kernel_include_dirs()` enumerates every `Source/*/Public` there is, so a
filter over it would widen silently the day a module is added. `module_root`
is the fifth thing: a module is read from `Source` when it has a `Private`
there and from the witness otherwise, and `--verbose` says which.

`Tools/EngineShim` gained ten headers - `GameFramework/{HUD,PlayerController,
GameModeBase}.h`, `Engine/{Canvas,GameInstance}.h`, `Components/InputComponent.h`,
`InputCoreTypes.h`, `Subsystems/GameInstanceSubsystem.h`, `Misc/{FileHelper,
Paths}.h` - plus `UWorld::GetGameInstance()`, `UEngine::GetSmallFont()`,
`UObject::StaticClass()` and `TSubclassOf`. Every new base class carries its
own `using Super = <itself>;`, which `GameFramework/Actor.h` had warned about
in prose since 13.06 ("the day one derives from another"): without it
`Super::DrawHUD()` in a HUD resolves to `AActor` and either fails to compile
or finds something else that does. And the four conversion macros stopped
throwing their argument away - `ANSI_TO_TCHAR(x)` was `(L"")`, which
typechecks anything at all, and is now a call that takes a `const char*`.

What the fence found before it was even finished, which is the answer to
whether it earns its keep: the first parse of the witness failed on
`Panel.h`'s own `static_assert(sizeof(PanelView) <= 4096)`. That was a stale
object file rather than a portability defect - it did not reproduce - but the
chase is what a front end over the UI is for, and it cost minutes rather than
a UE build on another machine.

The honest limit, in both docstrings and here: `VaelenView.Build.cs:29` is
`PublicDependencyModuleNames`, so under UnrealBuildTool every kernel include
path is TRANSITIVE into anything depending on VaelenView - the UI included.
The restricted include set is a CI-only simulation of a fence; the closure
check in `check_ui_fence.py` is the only thing standing between the UI and
`Commands.h` in a real build. Both files say so.

174 CTest entries green on linux-gcc-release (172 plus the two new Kernel
ones); 10 translation units parse (3 + 3 + 1 + 3), 13 shim mutations all
caught, the
control and the reverse control both as they must be; `Kernel.UiFence` and
`Kernel.UiFenceSelfTest` green on every leg. The `parse` job also compares the
stubs written against the `.generated.h` includes the tree actually has - two
readers, one number, six today - and the grep is `-E '[A-Za-z]+'` rather than
`'[A-Za-z]*'` because the star form counts a sentence mentioning the extension,
which is the lesson `check_world_wiring.py` learned the same way.

Not one STATUS line moved. STATUS: VALIDATED for the scripts, which is all
they claim - the UI they fence is a witness until 14.08 and 14.09 write the
real one, and the shim's new headers are UNVERIFIED until an editor has built
against the real Unreal ones.

STATUS: VALIDATED (the scripts). Next: 14.08, `VaelenGame`.

### 14.07-14.09 corrected - what the adversarial review found

Five confirmed findings over the fence, VaelenGame and VaelenUI; two of the
five were the same doc error counted twice, so four distinct things. Each was
written by one reviewer and then put to two refuters; these are what survived.

**A generated destructor nobody wrote** (`VaelenWorldSubsystem.h`). The class
declared no constructor and no destructor, so UnrealHeaderTool writes both
into `VaelenWorldSubsystem.gen.cpp` - a translation unit that includes the
public header and never the `.cpp`. `TUniquePtr<FVaelenHeld>` would then be
destroyed where `FVaelenHeld` is a forward declaration, which the engine's
`TDefaultDelete` refuses by `static_assert(sizeof(T) > 0)`. The owner's build
would have stopped on a file nobody in this repository wrote, and the pimpl
that makes the header world-free is exactly what causes it. Both are now
declared in the header and defined in the `.cpp`, where `FVaelenHeld` is
whole. Reproduced before and after by compiling the `.gen.cpp` UHT would
write: before, `invalid application of 'sizeof' to an incomplete type
'FVaelenHeld'`; after, clean. `Tools/EngineShim`'s `TUniquePtr` now carries
the same `static_assert` as the engine's, which is what makes that
reproduction say the engine's own words - though it still cannot catch the
real case, because there is no UnrealHeaderTool in the shim and so no
generated translation unit to parse. The comment in the header says that.

**A folder the fence did not know about** (`check_ui_fence.py`,
`parse_engine_modules.py`). Both tools read `Public` and `Private` and nothing
else; UnrealBuildTool compiles every `.cpp` UNDER a module. A
`Source/VaelenUI/Widgets/` - or `Classes/`, or a subdirectory of `Private` -
was therefore built by UBT and read by neither tool. Demonstrated on a copy:
a `Widgets/SVaelenWorldPanel.cpp` including `Vaelen/Sim/World.h` and calling
`Submit()` on a `World` passed the fence at `c9de288` with rc=0. Both tools
now walk the module tree, and what is NOT read is named: `ROOTS` lists the
exempt subdirectories (`VaelenGame/Private`, and nothing else) rather than the
included ones, so the default is to read and a new folder is fenced the day it
appears. The self-test gained that case as its own mutation.

**Four rules nothing proved fire** (`check_ui_fence.py`). Thirteen token
regexes, twelve mutations, and the four without one were `FDateTime` - the
case the 14.07 row names by name - `TakeView*(`, `TakeChronicleView(` and
`BeginEnslaved(`. Delete any of the four from `TOKENS` and the self-test still
said "all caught" and exited 0. Four mutations added, and each verified the
only way that means anything: with its own rule deleted from `TOKENS`, the
self-test fails naming that mutation.

**Eleven that were thirteen** (this file). The 14.07 done section said
"eleven word-bounded regexes" and then listed thirteen in the same sentence.
Corrected above, with what moved and why.

Twenty-two other findings were refuted by both of their refuters. One of them
- the `parse` job's "Generated stubs" step globbing the deleted
`Tools/UiWitness` - was real, and was found and fixed independently at
`c9de288` while the review was still running; the refuters were wrong about
that one, which is worth writing down next to the rest.

STATUS: VALIDATED for the scripts. 14.08 and 14.09 stay UNVERIFIED: the
destructor fix is the strongest reason yet to want the owner's build, and it
is still the owner's build that decides.

### 14.10 - a month played by hand, replayed by no hand

On 2026-09-16, in UE 5.6 on the owner's machine, somebody played eighty-three
days of a life in AELVOR at 256 and pressed `Vaelen.Stream.Write`. The engine
printed this:

```
LogVaelenPlay: AELVOR 256 seed 41454c564f52: played Dukem (person 15019, region 37) 83 days, 99 intents (76 taken, 23 refused by the world, 0 dropped at the door), state 2ffed5236a593c1b, log 1fdd4211695649bc, life 654e2de6455d8b7a, panel 7de2c5faf3cc1813
LogVaelenPlay: verbs work 34 rest 1 eat 2 wait 2 speak 5 give 2 take 26 move 27
```

`Tools/Atlas --replay Tests/Run/Streams/aelvor256-2026-09-16.stream --panel
--want-bound 0`, on Linux, from a world rebuilt out of the stream's header
alone, prints those two lines back **byte for byte** - compared as files, same
MD5, nothing eyeballed - above `replay: 99 of 99 answered identically, 83 of 83
days`.

That is ADR-0136 met in the only way that counts. Ninety-nine verdicts recorded
by the engine, ninety-nine reproduced by a kernel that has never seen Unreal;
eighty-three day turns, eighty-three replayed; and the four digests of the
world - its state, its event log, the life in words, the page on screen -
identical. **A played life is a function of what came through the door, and of
nothing else the engine did.**

The `panel` digest `7de2c5faf3cc1813` is also the last line of the screenshot
taken that day: the log and the pixels agree, which is what putting the page's
digest inside the page was for.

**Against the row's clauses.** (a) the format verbatim, 99 intents where it asks
for 30 or more, 23 refusals by the WORLD where it asks for one, and every one of
the eight verb counts at least 1.

The row also asks that a Move be among the TAKEN, and the verbs line does not
say that: it counts what was MEANT, whatever the world made of it
(`VaelenPlayCommands.cpp`, the tally walks `Tape.Commands`). Two things settle
it anyway, and both are in the line itself. By arithmetic: 27 Moves were meant,
23 intents in total were refused and 0 dropped, so at least four Moves were
taken whatever the other verbs did. And by where the man ends up: a fresh
`Vaelen.Play 256 100` of this seed takes person 15019 up in **region 42** - the
engine printed it, and the headless probe of the same seed agrees - while the
played line ends `person 15019, region 37`. A person changes region only by a
Move the world took. The verb ADR-0139 made playable the day before was played,
and it carried him five regions over.

(b) byte-identical after the prefix, above. (d) the screenshot carries
`last: too far to walk`, and that is a WORLD refusal rather than a foreseen one:
`Refusal::TooFar` is returned by `Player/Doings.cpp` when the day runs the
order, the page's own foresight would have kept the command from ever being
submitted, and the line says 0 dropped at the door. The panel digest is its last
row. (c) **MET** - see below, and it took four readings.

**Clause (c), measured on 2026-09-16, and what it did and did not settle.**

*The ms per `Vaelen.Day` at 256, reported and not gated:* the engine printed
246.4 ms for the first day turn and then 1.5 to 2.0 ms for each of the next
nine, over a world of 110 048 people in 126 regions. Both numbers were then
reproduced headlessly - gcc release, this container - and the reproduction
decomposes them, which the engine's single figure could not:

| | day 1 | day 2 and after |
|---|---|---|
| nobody taken up | 78.3 ms | 0.01 ms |
| somebody taken up | 339.8 ms | 0.10 ms |
| the five `Take*` calls the subsystem makes per day | 11.1 ms | 1.6 ms |

So the steady 1.6 ms the engine reports is **not the simulation**: the day
itself is 0.10 ms and the view-taking around it is 1.6 ms, sixteen times the
world it describes. And the first-day spike is real but has a name: 78 ms of it
is the detail promotion asked for at `Begin`, and the other 262 ms is the
promotion of the played person's neighbours that ADR-0139 asks for at `TakeUp`,
applied on the first tick after it. Turning a day in AELVOR at 256 costs a tenth
of a millisecond; promoting a region to person-by-person detail costs about 65.
That is Phase 15's subject stated as a measurement rather than a worry.

*The frame rate.* Four readings were needed, because the first one measured
something else. In order, and each one is a `stat unit` on the owner's T400:

| | Frame | Game | Draw | GPU | Prims |
|---|---|---|---|---|---|
| the template map, HUD up, nothing drawn | 28.15 | - | - | - | - |
| **the 13.09 scene** (`Vaelen.View 256 100`), no HUD | **8.33** | 0.09 | 3.40 | 8.16 | 511.2 K |
| PIE, camera at ground level, HUD **off** | 30.56 | 7.06 | 30.41 | 30.43 | 953.9 K |
| PIE, camera at ground level, HUD **on** | 30.47 | 7.58 | 30.34 | 30.42 | 954.8 K |

The first reading, 35.52 fps, is the one that looked like a failure. It was
taken over a template map with the Phase 13 actor absent - `Vaelen.Play` holds a
world for the HUD to draw, it does not draw AELVOR; `Vaelen.View` does, and it
had not been run. So that reading timed a sky.

The last two are the measurement that decides, and they were taken in one PIE
session with one camera and one command between them (`showhud`), so the HUD is
the only variable: **it costs 0.52 ms on the game thread, two draw calls, and
nothing at all on the GPU.** Fifteen `Canvas->DrawText` rows and a 4 KB page
composed per frame, which is what the code says it should cost.

**Clause (c) is therefore MET, and the arithmetic is worth writing out because
no single reading contains it.** Frame time is the slowest of the three threads.
Over the 13.09 scene the GPU asks 8.16 ms and the render thread 3.40 ms; the
game thread with the HUD up costs 7.58 ms *in total* - measured, in PIE, in the
third and fourth readings. The slowest of 7.58, ~3.5 and 8.16 is the GPU at
8.16 ms, so the 13.09 scene with the HUD over it runs at about **122 fps**, and
the clause asks for 90. The HUD cannot change that: it adds nothing to the term
that sets the frame. The one honest caveat is that the 13.09 reading was taken
in the editor viewport rather than PIE, which is why the game thread's PIE cost
is used above rather than that reading's 0.09 ms - the substitution is against
this project's own case, and it still passes with 30 % of headroom.

**And a finding worth more than the clause.** At ground level the same scene
costs 30.4 ms and is GPU-bound on 954.8 K primitives: the player pawn spawns
inside a mesh built to be read from above, and every tile near the camera is
drawn at full detail because nothing decides otherwise. That is not a Phase 14
defect - the HUD is innocent and the clause is met - it is the first measured
statement of what Phase 15 is for. Together with the 65 ms a region costs to
promote to person-by-person detail, Phase 15 now opens with two numbers instead
of an intention.

**What the phase cost in defects, and where they were found.** Three stood
between the code and the owner's first build, and not one was visible on six
Linux presets, on macOS, on the Windows CI leg or in the clang parse against the
shim: UnrealHeaderTool's generated destructor on an incomplete pimpl; then
`DEFINE_VTABLE_PTR_HELPER_CTOR`, which instantiates that same destructor
whatever the class declares, and which defeated the first fix; then
`RegionGraphCache`, exported whole while emitting neither of its implicit
special members, because nothing inside VaelenSim ever constructs one - a defect
that needs DLLs to exist at all, and CMake builds static libraries. The parse
job caught renamed members and wrong argument counts for four tasks running. It
cannot catch what a code generator writes, and it cannot catch what a linker
wants. That is the honest measure of it.

**The machinery, and the stand-in that is gone.** `Tools/Atlas` gained
`--want-bound N` (the host's `StartRules`, deliberately not in the stream, so a
replay must be told them - replaying this month with `--want-bound 1` takes up a
different person and diverges on all four digests), the three printed lines, and
`--stand`, which writes a month played by nobody. The stand-in stood for one day
so that the replay, the two lines, the four pinned digests and the CTest entry
were green before a human was available - and it is how ADR-0139's defect was
found, because `--stand` refused to write a file without a Move. It is deleted;
`--stand` stays.

CTest `Replay.Played` now replays the owner's month through a `-P` driver that
holds both the exit code and the three lines, and refuses an expectation too
short to contain a digest - the guard the review's own finding earned, when
unquoted parentheses cut `-DPLAYED` at its first `(` and the entry pinned
nothing at all. `TIMEOUT 1800`, `COST 4000`.

STATUS: 14.10 clauses (a), (b) and (d) MET. (c) - the frame rate with the HUD
over the 13.09 scene - is the one figure outstanding, and the phase closes when
it is written down.

### 14.08 written - VaelenGame, the one place a world is held

Written, parsed and fenced here; NOT built. The engine half is the owner's
machine and this section will say so until the two lines are pasted.

`UVaelenWorldSubsystem : UGameInstanceSubsystem` owns `Run::Aelvor`,
`Run::Door` and one `WorldGen::RegionGraphCache` behind a pimpl -
`FVaelenHeld`, declared in the header and defined in the `.cpp` - so the
PUBLIC header includes `CoreMinimal.h`,
`Subsystems/GameInstanceSubsystem.h`, `Vaelen/Core/Hash.h`, the view leaves,
`Player/Intent.h`, `Player/Stream.h` and its own `.generated.h`, and names no
World, no Run and no Take. `Begin(size, years)` generates AELVOR, takes
somebody up through the door and takes the five views; `AdvanceDay(n)` turns
n days, each a recorded `DayTurned`, then retakes them all; `Mean(command)`
goes through `Door::Mean` - which stamps `Issued` with the world's clock -
and retakes the LIFE and the PAGE after every call, so a refusal is never
read off a stale page; `Stream()` is everything the host has done, in order;
`Digests()` is the three a replay is compared by plus the page's own;
`WriteStream()` writes `Saved/Vaelen/<seed>-<size>.stream` through
`FFileHelper`. NO `Tick`: ADR-0138's day turn is a recorded input, and a
world that also moved on the frame clock could not be replayed from a key
sequence.

Four console commands, each resolving the subsystem through the command's own
`UWorld` -> `GetGameInstance()` -> `GetSubsystem<>()` and each printing
`LogVaelenPlay: no game instance - run with -game` and stopping when there is
none. `Vaelen.Do` goes through `Press()` with a fresh page, as a key press
will: what the page does not offer costs the world nothing.
`Vaelen.Stream.Write` prints the two lines this row quotes, which 14.10's
checker compares with what `Tools/Atlas --replay` prints of the same stream.

One reading settled, because the row can be read two ways: the second line,
`verbs work W rest R eat E wait T speak S give G take K move M`, carries
COUNTS and not key letters. The letters are placeholders that happen to be
the keys 14.09 binds - a mnemonic, not the output - and 14.10's own clause
(a) is what settles it: "the `LogVaelenPlay: verbs ...` line with every count
>= 1 and `move M` counted among the taken". The code prints
`verbs work %u rest %u eat %u wait %u speak %u give %u take %u move %u`,
counted from the stream's own records: what was MEANT, whatever the world
made of it.

What the fence and the parse caught on the day they were needed: the witness
UI of 14.07 had been written against a made-up API (`Page()`,
`TurnTheDay()`), and the FIRST parse after the real header appeared failed on
both - `parse_engine_modules.py` prefers a module with a `Private` directory
under `Source/`, so the witness UI is compiled against the real thing. The
witness's own `VaelenGame` is deleted, superseded by the real module, and the
cross-module `.generated.h` that the shared stub directory exists for is now
that module's. `test_engine_shim.py`'s Press mutation went stale on the
rename and said so.

`Tools/EngineShim`'s `FString` gained `Reset()` and `operator==`, both narrow
and both real in Unreal: the parse must be a SUBSET of the truth, never a
superset.

Headless, as the row asks: the `parse` job reports 4 engine modules and 12
translation units, 0 errors; `Kernel.UiFence`, `Kernel.UiFenceSelfTest` and
`Kernel.WorldWiring` green; 13 shim mutations caught with the control and the
reverse control; purity 216 files. Nothing of the headless kernel was
touched, and `VaelenPresentation` was not either.

STATUS: UNVERIFIED. What is missing is exactly one thing and it is named:
UnrealBuildTool `Result: Succeeded` on the owner's machine, then

    UnrealEditor-Cmd.exe Vaelen.uproject -game -nullrhi -unattended -log \
      -ExecCmds="Vaelen.Play 256 100, Vaelen.Do work, Vaelen.Day 30, Vaelen.Stream.Write, quit"

printing the two `LogVaelenPlay:` lines with D = 30 and N = 1, and
`Tools/Atlas --replay Saved/Vaelen/41454c564f52-256.stream --panel` printing
the same two lines here after the prefix. If the failure line appears
instead, the fallback the row names is a `UEngineSubsystem` reached through
`GEngine->GetEngineSubsystem<>()`, the same public header, one more build.

Next: 14.09, `VaelenUI`.

### 14.09 written - VaelenUI, the first screen

Written, parsed under the restricted include set and fenced; NOT built. The
screen itself is the owner's machine and this section says so until it has
been seen.

`AVaelenHUD::DrawHUD` writes the subsystem's cached `PanelView` through
`Vaelen::View::Lines` into a `char[PanelTextBytes]` and draws each row with
`Canvas->DrawText`, verbatim: the bytes on screen are the bytes `View.Panel`
digests, which is what makes a screenshot checkable against a number. A page
that does not fit whole is not drawn at all - `Lines` returns 0 - so a screen
is never a half page with its digest row missing.

`AVaelenPlayerController` binds the letters the PAGE carries (`VerbView::Key`,
14.06): W work, R rest, E eat, T wait, S speak, G give, K take, M move, Tab
cycles what the next Speak, Give, Take or Move is aimed at - through the
page's own `Company` and `Near` - Space is `AdvanceDay(1)`, one recorded
`DayTurned` (ADR-0138), F9 writes the stream. Every verb goes through
`Press()` first: what the page does not offer is logged as the refusal the
page foresaw and costs the world nothing, and what it offers becomes the
`PlayerCommand` handed to `Mean` - the module's single write. Each press logs
`LogVaelenUI: <verb> -> queued` or the door's refusal, which the row asks
for.

`AVaelenGameMode` names the HUD and the controller in C++, and
`Config/DefaultEngine.ini` names the mode:
`GlobalDefaultGameMode=/Script/VaelenUI.VaelenGameMode`. No asset, no
Blueprint, no UMG - and that one line is the only part of this task the parse
job cannot see, which is said here rather than discovered later.

The witness of 14.07 is gone, its whole job done: it existed so that the
fence and the parse were green BEFORE the real modules, and both real modules
now exist. It caught two things while it lived - a UI written against an API
the real subsystem did not have, and, through `test_engine_shim.py`'s STALE
check, a mutation that stopped testing anything when that API was corrected.
`Tools/check_ui_fence.py` now reads `Source/VaelenUI` and
`Source/VaelenGame/Public`, 8 files, and the shim's mutations name the real
files.

`Tools/EngineShim` gained `EKeys::Tab` and `EKeys::F9` - the parse refused to
bind keys the stand-in did not carry, which is the stand-in doing its job.

Headless: 13 translation units across four engine modules parse, 0 errors, of
which 4 are VaelenUI's under the restricted set; `Kernel.UiFence` and its
self-test green (12 mutations and the closure); 13 shim mutations caught.

STATUS: UNVERIFIED. What is missing: UBT `Result: Succeeded` in the same
build as 14.08, and the log carrying `LogVaelenUI: <verb> -> queued` for each
of the eight verbs pressed once in PIE. The screenshot is 14.10's.

Next: 14.10, the gate.

---

## 21. Phase 15 - STREAMING & LOD: task breakdown

Planned on 2026-09-16 by four readers over the existing machinery, three
competing breakdowns and three judges. Two judges picked the headless-first
shape, one picked the player-first shape; the section below is the headless-first
one with the grafts all three judges demanded, in the order they demanded them.

**What the planning found before a line of it existed.** Five things, every one
confirmed against the code here rather than taken on the planners' word.

1. **`ReleaseDetail` has no caller outside the tests.** `RequestDetail`
   (`Population/Lod.cpp:75`) only appends and returns false for good once
   `LodState::MaxWanted = 8` is reached. `Aelvor::NearDetail` asks for up to
   three neighbours on every taking; `Door::Day` takes somebody new up whenever
   the played person dies. One region at `Begin`, three per taking: after
   roughly three deaths the list saturates, `near:` goes empty and the world
   refuses every Move as `TooFar` for the rest of that world's life. **ADR-0139's
   fix expires.** The checked-in month has exactly one taking, which is why CI is
   green and why the Phase 14 gate is honest - and is exactly the shape of defect
   a stream with one taking cannot catch.

2. **`DemoteRegion` would destroy the played person.** `Persons.cpp:371-386`
   walks every entity whose `PersonInfo.Region` matches and destroys it, with no
   `PersonHeld` check anywhere in the file, while the crossings in `Lod.cpp`
   honour `PersonHeld` explicitly. Unreachable today precisely because nothing
   releases - and reachable the moment (1) is fixed. **So (1) is not the first
   task.**

3. **The detail bridge fires once per simulated year.** `LodSystem::GetLod()`
   returns `SimLod::World` (`Lod.h:166`) and `LodSchedule::Period[4] = 8640`
   ticks (`Sim/System.h`), against a calendar of 1 tick = 1 hour and 8640 hours
   to the year. So a region requested mid-year is not detailed until up to a
   year later, and any phase gate asking for N promotions inside thirty days
   cannot be satisfied by any implementation. ADR-0139 works at all today only
   because `Begin` ends exactly on a year boundary, so the bridge's next firing
   lands on the first day turn. That is also where 14.10's measured 340 ms first
   day comes from.

4. **A believer vanishes on a crossing into a full neighbour.** `Lod.cpp:304-310`
   checks `Dest.Add(Culture, 1)` and breaks when it fails, then calls
   `DestFaith->Add(Religion, 1)` and ignores its answer -
   `RegionFaith::Add` returns false when none of its `MaxFaiths = 4` slots is
   free (`Sim/Religion.h:78`). The person joins the head count and leaves the
   faith count. A conservation leak with no instrument watching it.

5. **`RegionLod::Level` is a boolean wearing a five-value costume.**
   `Sim/Population.h:73-78` declares `uint32 Level = 4` with
   `DetailedLevel = 2`; the only value ever written is 2 (`Persons.cpp:218`),
   and the component is added at 2 and removed, never re-levelled. Levels 0, 1
   and 3 are unreachable. The phase's own row says "simulation LOD 0-4". The
   phase must deliver gradations or rewrite the row; inheriting the number is
   how Phase 16 inherits the confusion.

**The design rule for the whole phase, and what makes ten tasks survivable.**
Phase 15 declares no new component type and changes no stored layout. Residency
lives in a host-side object rebuilt from the recorded inputs, so nothing enters
the state digest and a replay loses nothing. Every new behaviour sits behind
`Options::Stream = false`. The consequence is clause (f) of the gate rather than
a hope: **of the frozen constants of fourteen closed phases, zero move.**

| Task | What | Test | Where |
|---|---|---|---|
| 15.01 | A held person pins its region. `LodSystem` phase 1 skips a region holding a played person, AND `DemoteRegion` refuses when called directly - two layers, because the system should decide and the function should not be trickable. Publishes `RegionPinnedEvent`. No field added to `LodState`. | `Population.Pinned`: demotion attempted on the held region, refused both ways; the played entity still alive and `Population::IsConsistent` true; `PopulationGate` and `GameplayGate` digests unmoved (no world in them holds anybody). | **VALIDATED headless 2026-09-16** — CTest `Lod.APinnedPersonSurvivesTheDemotionTheBridgeWanted`, 28 checks, ADR-0140 |
| 15.02 | The cadence. Detail decisions move off `SimLod::World` (8640 ticks) onto a pass at `SimLod::Aggregate` (24 ticks, one day), so a requested region is walkable the next day rather than up to a year later. Costed before it is written: the pass runs ~36 000 times over a 100-year pre-history, and ADR-0119 records CI with no headroom, so the TIMEOUT/COST estimate and the `-E` branch are decided in the task, not after it. | `Run.Cadence`: a region requested on day 1 is detailed by day 2, not day 361. The 83-day month still replays to its four digests. | **VALIDATED headless 2026-09-16** — CTest `Lod.DetailIsDecidedOnADayAndTheCrossingsKeepTheirYear`, ADR-0141; 45 suites including every gate pass unchanged |
| 15.03 | `ReleaseDetail` gets its first production caller. `NearDetail` releases the previous taking's neighbours before asking for the new ones, never releasing the played person's own region or `Begin`'s, and reads the `LodRules` the `LodSystem` was built with rather than a fresh default. | `Run.Detail`: **the saturation itself as the control** - twelve takings reach `Wanted == 8` and refuse before the fix, stay under it after, and no taking ever finds `near:` empty. `Replay.Played` and `Atlas.Frozen128` unmoved. | **VALIDATED headless 2026-09-16** — CTest `Aelvor.TwelveTakingsDoNotSaturateTheWantedListAndNearIsNeverEmpty`, 31 checks, ADR-0142 |
| 15.04 | The conservation audit: `Population::Audit`, recomputed and never accumulated, declaring no component - heads, cultures and faiths counted both ways across every promote, demote and crossing. The instrument the next three tasks are measured by. | `Population.Audit`, with reverse controls: a seventh-culture mutation must make `Dropped >= 1` and a full-faith mutation must make the faith gap `>= 1`, or the audit measures nothing. | **VALIDATED headless 2026-09-16** — CTest `Lod.TheAuditCountsBothGrainsAndCanBeMadeToSayNo`, 28 checks, three reverse controls |
| 15.05 | The vanishing believer of finding 4, and any sibling the audit turns up. | The audit's faith gap is 0 over a 120-year world that crosses into full neighbours; the mutation that removes the fix makes it non-zero. | **VALIDATED headless 2026-09-16** — CTest `Lod.AFifthFaithIsRefusedAndTheCrossingNowReadsTheAnswer`, 25 checks. The staging needed a harness: the two systems that write `RegionFaith` (`Religions`, `Disasters`) are taken out of the scheduler once the region is detailed, because they rewrite faith tables BEFORE the crossing reads them inside the same year — three earlier stagings died there. The control was run for real rather than reasoned about: with the fix reverted, 181 believers cross into a destination with no room for their faith and the test FAILS; with it, 0 |
| 15.06 | `Attention{Region, Reach, Most}` as a leaf of `VaelenRun` - deliberately NOT `View::Eye`, because the eye is an input to the VIEW and this is an input to the RUN. `Looked{Tick, Region, Reach}` becomes a fourth stream record; `Door::Look` stamps the tick from the world's clock as `Door::Mean` stamps `Issued`. A version-1 stream simply carries no `Looked` line, so the checked-in month still loads. | `Run.Attention`: a stream of 400 `Looked` records replays to the same digests; the same stream minus its last record does not. `Replay.Played` unmoved, proving the decoder still reads a stream written before the record existed. | **VALIDATED headless 2026-09-16** — CTest `Door.ALookIsARecordedInputAndAStreamWithoutOneStillReads`, 35 checks, ADR-0143; 28 suites green including `Replay.Played`, which is the proof a version-1 stream with no `l` lines still reads |
| 15.07 | The warden: the residency policy itself, a deterministic function from attention to detail requests, host-side, writing requests and never promotions, so ADR-0037 holds by construction. | `Run.Warden`: the same attention sequence yields the same requests on all eight legs; hysteresis proved by a walk back and forth over one border producing a bounded number of changes. | **VALIDATED headless 2026-09-16** — CTest `Door.TheWardenTurnsALookIntoRequestsAndDoesNotThrashOnABorder`, 18 checks, ADR-0144; ten crossings of one border change the watched set zero times |
| 15.08 | The promotion hitch, bounded as a COUNT and not a wall clock, which is what ADR-0109 actually forbids. At most one region may be promoted on any single day turn, and the heads materialised per day turn are capped. | `Run.Hitch`: a 100-day walk crossing borders never promotes twice in one day turn; the cap is asserted, and removing it makes the test fail. | **VALIDATED headless 2026-09-16** — CTest `Door.NoDayTurnPromotesTwiceWhileTheCameraWalks`, ADR-0145. Control run: cap off, worst day turn promotes 3 regions and the test fails; cap on, 1 |
| 15.09 | `RegionLod::Level`: either the gradations the number promises, or the row rewritten to say two grains and an ADR saying why. Decided in the open, not inherited. | **VALIDATED headless 2026-09-16** — the row was rewritten, not the type. CTest `Lod.ARegionHasTwoGrainsAndNotFive` pins that every mark in a world reads `DetailedLevel` and that the five-rung ladder is `SimLod`, rung by rung. ADR-0146 |
| 15.10 | The engine half, one build and one sitting: the camera's region and reach handed to `Door::Look` each day, and a stream written with `Vaelen.Stream.Write` that carries `Looked` records. | **VALIDATED 2026-09-21 — THE GATE IS MET.** Built by UnrealBuildTool (UE 5.6, MSVC 19.51, Win64 Development Editor) and PLAYED: 142 day turns, 138 looks, 4 takings and 2 Speak intents at the keyboard, with the daily cadence on. `VaelenAtlas --gate` replays it on gcc/Linux to the same four digests - `state 609253a29361ec5f, log a2839792e0837328, life 0a4babc60f6e4d90, panel c4ddbe971538c59c` - and keeps all six clauses: 15 pins published while held, 0 wrong, both grains agreeing on every one of the 142 days, no day turn promoting twice, somewhere to walk within one day turn of each taking. CTest `Replay.Lived` and `Run.Gate.Lived` pin it. | engine |

**The gate.** A walk, recorded on the engine machine and replayed here, that
proves all of: (a) the stream carries `Looked` records and at least one region
was pinned while held - the fence fired rather than merely existed; (b) the
replay reproduces the walk's four digests byte for byte, as 14.10's did;
(c) over the walk, the audit's head, culture and faith gaps are all 0;
(d) no day turn promoted more than one region; (e) across at least four takings, somewhere to walk
arrived within four days of each - "never empty" was NOT a clause any
implementation could meet, because the neighbours a taking asks for are requests
the bridge answers on its next daily pass and 15.08 caps that pass at one
promotion a day, so the third neighbour cannot be detailed before the third day.
The stand-in walk measures the real figure: ONE day turn - `--walk` reads it at
the start of a day and `--gate` at the end of one, and since 2026-09-18 both say
1. An earlier version of this paragraph said two, which was the figure of the
walk written BEFORE the Phase 15 review regenerated it, and neither instrument
has said two since. That is the property ADR-0139 claimed, stated at a rate the
world can keep; (f) every frozen constant of Phases 00-14
unmoved, checked rather than asserted. Any one missing and the phase stays open.

**How the sitting goes.** In the editor, with `-game`:

```
Vaelen.Play 128 100 1     the daily cadence; without the 1 the world ignores the
                          camera, and the controller then records no look at all
(fly, and press Space twenty-five times)
Vaelen.TakeUp             let this one go, take somebody else up
(fly, Space twenty-five more)   and again, and again - four lives in all
F9  or  Vaelen.Stream.Write
```

**WHAT THE SITTING ACTUALLY TAUGHT, 2026-09-21.** The instructions above were
followed and the gate REFUSED the first walk on clause (a): 99 looks, 0 pins.
The walk was not at fault and neither was the code - the instruction was. It
said "stay near the centre and move a little", and the camera sat on region 54
for seventy-five days while the played person lived in region 9, forty-five
metres away.

A pin fires when a detailed region stops being wanted AND holds somebody. The
camera is what makes a region wanted. So **the fence only fires when the camera
passes over the played person's own region and then leaves it** - which the
stand-in walk does by accident every ninth day, because it changes region daily
over sixty of them. Isolated by experiment on the recorded walk rather than
argued: raising the reach from 0 to 1 changed nothing (0 pins), making the
camera wander changed everything (57 pins), and alternating between two regions
that are NOT the played one gave 0 again while alternating with the played one
gave 38.

The correction needed no new session: thirty more day turns alternating
`Vaelen.Look 9` and `Vaelen.Look 54` through `Vaelen.Day 5` were appended to the
same PIE, and the gate passed. Note `Vaelen.Day` does not consult the camera -
it uses the remembered look - so a whole walk can be driven from the console
with exact region numbers, which is how the last thirty days of the checked-in
walk were made.

**`Vaelen.TakeUp` is not optional, and finding out why cost a measurement.** The
gate asks for at least four takings, and the door takes somebody up on its own
only when the played person dies. They do not: four thousand day turns at
AELVOR 128 - eleven years of play - and the first person taken up was still
alive at the end. Without that verb a sitting records exactly ONE taking, and
the clause was unmeetable at the keyboard for want of a verb rather than for
want of a world. `Door.TheHostsOwnSittingMeetsTheGate` drives this exact
sequence headlessly and asks the gate's clauses of it, so the recipe cannot rot
in silence.

`Vaelen.Look <region>` is there for a host with no camera over the played world.
It is NOT a step of the sitting: `AVaelenPlayerController::TurnTheDay` overwrites
it from the camera on the very next press of Space, so a look typed with
`bLookFromCamera` on lives until the next keypress and no longer.

`Vaelen.Stream.Write` prints three lines. The first two are Phase 14's, quoted
verbatim in 14.10's checker; the third says how many looks the stream carries,
which cadence the world was begun under, and the command to run. Then, on the
file it names:

```
VaelenAtlas --gate <file> --want-bound 0 --expect "state ..., log ..., life ..., panel ..."
```

taking the four digests from the first line `Vaelen.Stream.Write` printed. It
reports one PASS/FAIL line per clause for (a), (b), (c), (d) and (e), plus one
for the digests - `--expect` is what makes that one a judgement rather than a
line to read, and without it the command says so instead of claiming a pass.
Clause (f) is the rest of the suite.

The walk wants **at least four takings**, so the sitting is long enough for the
played person to die four times over. The gate refuses a walk with no day turns
and refuses one whose last taking was still waiting for somewhere to walk when
the records ran out.

Next: 15.01, the fence that has to exist before anything else is allowed to
demote.

## 22. Phase 16 - SAVE/PERSISTENCE: task breakdown

Planned on 2026-09-21 by two readers who measured before they proposed, four
competing breakdowns and two judges. One judge picked the evidence-first shape
("determinism"), the other the smallest-safe shape ("minimal"); both picked the
same load-bearing rule, so the section below is the smallest-safe skeleton with
the evidence discipline of the other grafted into its gate, plus the four things
the remaining two plans saw and nobody else did. Where a task came from another
plan it says so.

**What Phase 16 is actually about.** The roadmap row promises "serialisation of
the whole world state", and that shipped in Phase 01: a played AELVOR 128
snapshots to 21,980,402 bytes, restores to an identical state digest, is a
byte-for-byte fixed point across load-then-re-save, and — with nobody looking —
continues for ten day turns to the same digest as the world it was copied from
(`cff08aea2e255220` on both sides). The world is saved. What is not saved is the
RUN: `Run::Aelvor`'s own members live outside the image, so the moment anybody
LOOKS, a restored world makes different detail decisions from the same records
and the two worlds part company (`6d4b82134edfcbf6` against `02c94cdaf3367b43`).
The whole gap is `Near_` and `Watched_` and about thirty bytes — one part in
700,000 of the image — and it was isolated by experiment: `Near_` alone gives
`a0e2fa35c353c33e`, `Watched_` alone `a6aaae6acbf09d00`, both together reproduce
the original bit for bit, and at the fullest wiring over sixty days the LOG
digest matches too. Worse than the divergence: a world loaded into a
`Run::Aelvor` that never ran `Begin()` is inert and permanently so — `TakeUp`
returns 0, `LookAt` skips the warden, `Day()` advances nothing, and `Begin()` is
refused forever because the clock has moved — so "load a save" today costs a
full world generation (722 ms at 128, 4,615 ms at 256, 52 s for a 500-year 256)
to produce a world the image immediately overwrites. So Phase 16 is not a
serialisation phase. It is: a save function that can refuse, a load that cannot
half-apply, a CONTAINER around the untouched image carrying the thirty bytes and
the provenance, a verb by which a run adopts a world it did not create, a file
on disk that cannot destroy the last good one, and a migration chain keyed on
something that actually moves when the format breaks.

**The design rule for the whole phase, and it is the same rule Phase 15 shipped
on.** Nothing is ever added to the image. `SaveSnapshot`'s bytes and
`ComputeStateDigest`'s value do not change, because the trailer digest is
computed over bytes that include the version, the flags word, the layout digest
and the seed (`Snapshot.cpp:255`) and `ComputeStateDigest` returns that trailer
(`Snapshot.cpp:305-312`). Every frozen phase-gate digest hangs off it. Everything
this phase needs to add — extents, host options, run state, provenance,
migration version, section digests — lives in a container OUTSIDE the image,
where it costs nothing. The consequence is clause (b) of the gate rather than a
hope: **of the frozen constants of sixteen closed phases, zero move.**

### What the planning found before a line of it existed

Twelve defects, every one confirmed against the code in this tree rather than
taken on a planner's word.

1. **`SaveSnapshot` cannot fail, and cannot say so.** It returns `void`, drops
   the body's result into `[[maybe_unused]]` and checks it with `VAELEN_CHECKF`
   (`Snapshot.cpp:253-254`), which `Assert.h:154` compiles to `((void)0)` when
   `VAELEN_ASSERTS_ENABLED` is 0 — which `Assert.h:33-43` sets for `NDEBUG` and
   for `UE_BUILD_SHIPPING`/`UE_BUILD_TEST`, exactly the builds a player runs.
   A failing body writes a short image; line 255 then hashes those short bytes
   and appends a trailer over them, so the file is well-formed, wrong, and
   validates on load. The same macro is the only guard on
   "cannot snapshot while dispatching events" (`Snapshot.cpp:185`). This is the
   single live data-loss defect in the round, and it costs zero digests to fix.

2. **A failed load leaves a running chimera, and `Run::Aelvor` cannot discard
   it.** Measured: world B at `3b4b2bfece864fb4` was fed a 60%-truncated,
   RESEALED image of world A. `LoadSnapshot` honestly returned `Truncated`. B was
   left at `a981acc1ba3607cf` — neither world — with A's clock (tick 2851440) and
   B's event log, then turned ten more day turns with nothing firing, reached
   `4e95d9a61dad4c76`, and answered `Life()` with a person's name.
   `Snapshot.h:57-59` tells callers to discard such a world; `Aelvor.h:210-211`
   holds the world inside a `unique_ptr<Kernel>` with no reset, `World` is
   non-copyable, and the kernel is built in the constructor. The contract is
   unsatisfiable by the only real caller. This needs no malice, only a short
   read — and a resealed image is precisely what the migration tooling this
   phase promises produces by definition. (Found by "adversary", by nobody else.)

3. **The image's integrity protection is inverted.** On a 7,015,163-byte
   AELVOR 64 image: trailer intact, 400 of 400 single-byte flips are caught.
   Trailer RECOMPUTED, the log band is still 60 of 60 refused, because
   `EventLog::ReadFrom` re-derives the per-event chain
   (`EventBus.cpp:60-68`) — while the pools-and-map band is 60 of 60 ACCEPTED
   with a silently wrong state digest, and the clock/ids/entities band 52 of 60.
   The 84-93% that is chronicle is checked twice; the 9% that is the actual
   simulation has no interior check at all.

4. **The header `Flags u32` is written 0 and never read.** `Snapshot.cpp:249`
   writes it, `:283` reads it into a local, and no branch anywhere looks at that
   local. Measured: an image with `Flags = 0xDEADBEEF`, trailer recomputed,
   loads `Ok` with an identical digest. There is no channel by which an image
   can tell an older reader "I am not what you assume", which is exactly what a
   truncated log or a new section would have to say.

5. **The host's declared world is never checked against the save.** A host
   declaring `Options::Size = 64` loading a 128 image into a never-generated
   world returns `Ok`: `WorldMap::LayoutDigest` (`WorldMap.cpp:29-37`) folds
   layer name hashes and element sizes and no extents, and on load `Reset(Config)`
   takes width and height from the image (`WorldMap.cpp:40-53`) and overwrites
   the target's. The world that comes out is coherent; what is discarded in
   silence is the host's statement about which world it thought it was opening.
   `Options::Stream` is invisible to every existing guard because it declares no
   component type — and `Aelvor::Header()` then writes a `StreamHeader` from
   `Given_.Size`, naming a world that does not exist.

6. **Six structurally different causes return one word.** A build that added a
   type, an older build reading a save with an extra type, the same types
   registered in the other order, a field added to a component (ADR-0090), a type
   renamed, and a different seed — all six return `LayoutMismatch`.
   `MissingPool` fires for none of them; its only reachable path is a registered
   type with no pool, which no production wiring produces, and the reconciliation
   check at `Snapshot.cpp:164` is dead behind the equality gate at `:137`. A seed
   mismatch is reported as `LayoutMismatch` (`Snapshot.cpp:291-296`), telling a
   player their components changed when what happened is they opened another
   world's save. Three of the six are routine evolution and one is "this is not
   your world". A migration keyed on a diagnosis that cannot tell them apart is
   keyed on nothing.

7. **Pools are matched by position, not by name.** The image already writes
   `NameHash` and `ElementSize` per pool; the loader checks `TypeId == Id`
   instead. So a pure registration-order refactor, in which nothing about the
   world changed, makes every existing save unloadable, and a build that adds one
   component type cannot read yesterday's save. Every phase from 03 to 15 added
   component types; the full AELVOR wiring registers 55. (Found by "migration".)

8. **The save-format version does not move when the save format breaks.**
   `VAELEN_SAVE_FORMAT_VERSION` is 3 and its own comment dates that to Phase 02
   ("3: 32 world-gen parameters (02.03)"), while Phases 03-15 invalidated every
   prior save repeatedly without touching it. `Version.h:10-11` has claimed since
   Phase 00 that "Persistence/Migration keys its upgraders on this number";
   `grep -rn Migration Source/` returns only population migration. And the
   roadmap line cannot be satisfied literally, because the version sits inside
   the bytes the trailer hashes: bumping it moves `ComputeStateDigest` for every
   world and every frozen gate digest with it. Migrations must key on the
   container.

9. **The layout digest cannot see a field.** `ComponentType.cpp:65-74` folds
   `NameHash` and `Size << 32 | Alignment` and nothing else.
   Reordering two same-sized fields, or retyping a `uint32` to a `float`, moves
   no digest, passes every check the loader has, and loads old bytes into new
   fields with no result code and no symptom. ADR-0090 prices ADDING a field;
   nothing prices CHANGING one, and a save format is exactly where that bill
   arrives. See OUT OF SCOPE: this phase does not close it.

10. **`Run::Aelvor` has no way to adopt a world it did not create.** `Begun_` is
    false after a load and nothing can set it: `TakeUp` returns 0 on `!Begun_`
    (`Aelvor.cpp:617`), `LookAt` skips the warden (`:461`), `Day()` ticks nothing
    (`:782`), and `Begin()` is refused forever because `PreHistory::Generate`
    rejects a world whose clock has left `StartTick` (`PreHistory.cpp:73`).
    Measured: a constructed-but-never-`Begin()`-ed world accepts the image in
    70 ms and reaches the saved digest and the correct +10-day digest — the
    722 ms of generation is not required at the WORLD layer, and is 93-96% of
    restore time. The brief's finding 5 ("a load costs a world generation") is
    wrong about the world and right about the run.

11. **`Aelvor.h` documents an invariant the save path breaks, and the wrong
    sentence is why the divergence survived two phases.** `Aelvor.h:221-232` says
    of `Near_` and `Watched_`: "a replay rebuilds it by applying the same takings
    in the same order, so nothing here enters a digest". The premise is true; the
    conclusion silently assumes replay is the only way back. `Reside` releases
    only a region it remembers asking for (`Aelvor.cpp:530`) and refuses to
    release anything in `Near_` or equal to `Detail_` (`:532`, `:566`), so a
    restored world remembers nothing, releases nothing, re-requests what is
    already wanted, and the 8-slot `LodState::Wanted` leaks from
    `[26 2 9 10 15]` to `[26 14 15 19 23 24]` and saturates at `MaxWanted`.
    Different regions get detailed, so different people exist.

12. **`Tools/run_gates.sh` does not run the Phase 14/15 gates.** Its loop
    (`:26-28`) iterates eleven entries and contains none of `Run.Gate`,
    `Run.Gate.Lived`, `Replay.Played`, `Replay.Walked`, `Replay.Lived` — the
    newest code, in the phase most likely to move a digest, checked by the script
    whose own header comment (`:8-13`) describes that exact accident happening
    before. Two lines. (Found by "determinism".)

Two more, recorded and not acted on. `<fstream>` and `<filesystem>` are banned in
all thirteen modules of `Tools/kernel_modules.txt` — `VaelenRun` included — the
latter with the reason "OS file-system access does not belong in the simulation
kernel" (`check_kernel_purity.py:119-146`), and the only file I/O in the project
is `std::fopen` in `Tools/Atlas`. So "checkpoints on disk" cannot be built where
the roadmap line implies, and 16.07 decides that in the open rather than
discovering it. And `DiplomacySystem::Graph`/`GraphRegions` (`Diplomacy.cpp:72`)
is keyed on region COUNT alone; it is stale-proof today only because
`LoadSnapshot` refuses a different seed and the map is a pure function of seed
and config. It is the one cache that would not notice a genuinely different map,
and the first thing to break if anything ever loads a save into a world generated
differently. 16.10 records it. It does not fix it.

One claimed danger that does NOT exist, so that no task is spent on it:
`EventLog::ReadFrom`'s `Size != 16 + Count * sizeof(Event)` check cannot be
defeated by integer overflow. 112's odd part is 7, invertible modulo 2^64, so
exactly one `Count` satisfies the congruence for a given `Size` and it is the
honest one; solved explicitly in the probe, which recovered the true event count
and no wrapping solution.

### Tasks

Fourteen, which is above Phase 15's ten, and the reason is that four separate
things are missing rather than one. They are ordered so that no commit can take
the tree red for a reason the task did not intend: 16.01 freezes the instruments,
16.02-16.03 make the two existing functions honest, 16.04-16.07 build outward
from the image without touching it, and the evidence tasks come last because they
are what the earlier ones are measured by. 16.14 is outside the gate.

| Task | Deliverable | Test (with its control) | Why |
|---|---|---|---|
| 16.01 | **The instruments, before anything moves.** (a) `Tests/Sim/Golden/` holding three images written by TODAY's v3 build at 867a129 — bare 16-tile, full-wiring 16-tile, full-wiring 32-tile/5y (about 21 KB, 22 KB, 104 KB) — each with a README line recording the exact `Run::Options`, the writing commit, the format version, the layout digest, the state digest and the byte count, plus the command that regenerates them. Never AELVOR: a 128 golden is 22 MB against a 5.97 MB tracked repo. (b) `Tools/run_gates.sh`'s loop extended to sixteen entries with `Run.Gate`, `Run.Gate.Lived`, `Replay.Played`, `Replay.Walked`, `Replay.Lived`. | `Golden.V3RoundTrips`: each golden loads into a freshly constructed world of its recorded `Options`, returns `Ok`, matches its recorded state digest, and re-saves to identical bytes. CONTROL: `Tools/run_gates.sh` is run once with a deliberately moved digest in `Run.Gate` and must report `GATES-DONE 1 failing` — a gate list that cannot go red is not a gate list. | From "migration" 16.01 and "determinism"'s defect list. This is a one-way door: 16.09 changes what the container means and 16.08 changes what a refusal means, and after them no build in existence can write an honest v3 file again. Nothing older than this phase would then exist for the migration chain to migrate. Half a day, and it must be the first commit. **DONE 2026-09-21**, and the sizes inside this row were wrong: the third golden was costed at "about 104 KB" and the world it names weighs 22,568,335 bytes - two hundred and sixteen times. The corpus is three YOUNG worlds instead (77478, 78036, 173414 bytes; 329 KB in all), because the event log is 75% of any image that has a history and a 16-tile world goes from 78 KB to 11.4 MB between ten years of pre-history and thirty. The gate list is seventeen, not sixteen. `Tests/Run/Golden/README.md` carries the table, and the corpus proved defect 5 on the day it was written: `full-16` and `full-32` share the layout digest `5ab1a2f994715f25`, so `Golden.TheLayoutDigestCannotTellTwoMapSizesApart` pins the defect until 16.08 fixes it, at which point that test must fail and be rewritten. |
| 16.02 | **`SaveSnapshot` can fail, and says so.** `SnapshotResult SaveSnapshot(const World&, std::vector<uint8>&)` replaces the `void` signature; on failure `Out` is truncated back to its entry size so a caller's buffer is never half-written. The `VAELEN_CHECKF(!W.Events().IsDispatching(), ...)` at `Snapshot.cpp:185` becomes a returned `Inconsistent`. No image byte and no header field changes. | `Snapshot.SaveRefusesRatherThanLies`: a world holding one pool whose `Serialize` returns false — non-`Ok` returned, `Out.size()` equal to what it was before the call; the same world dispatching returns `Inconsistent`. Built and run under `-DNDEBUG` as well as with asserts on, because the defect only exists where the assert is gone. CONTROL: restore the `void` signature and re-run — the image is written short, the trailer is computed over the short bytes and validates, and the test fails on `Out.size()`. That is the silent corruption. That is the silent corruption. | Defect 1, and from "minimal" 16.01, which put it first and was right to. Nothing goes on disk until the function that produces the bytes can refuse. **DONE 2026-09-21, and the defect is real but was described wrongly.** A resealed SHORT image does NOT validate on load: measured at four cut points, `LoadSnapshot` answers `Truncated` every time, because the reader runs out of a section. So the old code did not corrupt a loaded world - it told the caller nothing at the moment of WRITING, and the player learned their save was not one only when they opened it, with the world it came from gone. `Snapshot.AShortImageIsRefusedButTheWriterNeverKnew` says so in its own name. Both new tests ran with `VAELEN_ASSERTS_ENABLED = 0`, which is the build the defect lived in. NOT `[[nodiscard]]`: ninety call sites ignore the result today and putting ninety mechanical edits in the commit that fixes a data-loss path is how a mistake hides; the header says so. |
| 16.03 | **A load that fails changes nothing.** `LoadSnapshot` splits into a validate pass over the whole image — cheap, because 16.04's section table gives every section its own length and digest — and an apply pass that runs only after validate returns `Ok`. On any refusal the target world is bit-identical to what it was. `Snapshot.h:57-59` loses "the world's state is unspecified (callers discard it)". | `Snapshot.AllOrNothing`: take world B to digest X, then feed it in turn a truncated-and-resealed image, a resealed flip in the entity section, an image with a pool's element size altered, and one with a wrong log digest. After each: `B.StateDigest() == X`, and ten further day turns reach the digest B would have reached with no failed load at all. PAIRED ARM, and it is the control: B then loads a VALID image and must change to the image's digest and continue as the original — a stub that makes `LoadSnapshot` a no-op passes the four failure arms and fails this one. | Defects 2 and 3, from "adversary" 16.03, which is the only plan that found the chimera. It belongs before 16.06, because `Adopt` is the exact caller that owns its world and cannot discard it. Shipping `Adopt` without this ships a documented-impossible contract into the path that most needs it. |

**16.03 AS BUILT, 2026-09-21, and it is NOT the mechanism this row planned.** The plan was a validate pass over the whole image followed by an apply pass, and it was cheap only because 16.04's section table would give every section its own length and digest. That table does not exist yet, and a validate pass without it cannot prove a pool or a layer will deserialise - those failures are data-dependent, so a structural pre-pass would have been a validate that does not validate. Building 16.03 on it would have meant either reordering the phase or shipping a weaker guarantee under a stronger name.

What shipped instead needs nothing from 16.04 and does not touch the image: **the target is kept with `SaveSnapshot` before the first byte of it is overwritten, and put back on any refusal.** The two halves are the writer and the reader that already test each other, so the rollback path is the best-covered code in the file rather than a second implementation to get wrong. It costs one image of the target, and only past the header - a bad trailer, magic, version, layout or seed still refuses for free. Measured: 1.3 MB kept in 8.7 ms, restored exactly; ~6.6 ms/MB, so ~145 ms for the 22 MB played AELVOR 128.

The planned test name `Snapshot.AllOrNothing` became `Snapshot.ARefusedLoadLeavesTheWorldItRefusedToChange`, plus `Snapshot.AWorldThatCannotBeKeptIsNotOverwritten` for the case the plan did not foresee: the rollback is taken with `SaveSnapshot`, so a world `SaveSnapshot` refuses cannot be put back and must therefore not be taken apart at all. `SnapshotResult` gains `RollbackFailed` so that the one case where the promise could not be kept is not reported as one where it was.

**AND THE COST OF THAT ROLLBACK WAS MEASURED ONLY AFTERWARDS, WHICH IS THE WRONG ORDER.** The figures written above - "1.3 MB kept in 8.7 ms, restored exactly; ~6.6 ms/MB, so roughly 145 ms for the 22 MB played AELVOR 128" - are true of the world they were taken from and badly misleading about the one this phase's gate names. The 22 MB figure came from 16.01 and belongs to a DIFFERENT wiring. Measured on `Options{128, Play, Stream, Lively, Colony}` with 300+120 years, which is the gate's own cell:

| | |
|---|---|
| `Aelvor` constructed | RSS 6 MiB |
| after `Begin()` | RSS **3,289 MiB**, **1,217,277 ms** (20.3 minutes), `Generations()` 1 |
| `BuildCheckpoint` | **2,368.6 MiB** in **95,024 ms**, RSS then 5,674 MiB |

So the container for the gate cell is **2.37 GB, not 22 MB** - a factor of 107 - and the rollback 16.03 takes before every load costs that much transient memory and about ninety-five seconds, not 145 milliseconds. THE ROLLBACK STAYS: a refusal that wrecks the player's world is worse than a slow load, and the decision rule is robust before performant. But the price is now written down instead of waiting to be discovered.

**TWO CONSEQUENCES NOBODY HAD COSTED.** (1) `ComputeStateDigest` performs a FULL `SaveSnapshot` on every call - at this size, 95 seconds and 2.37 GB per call, across some two hundred call sites, and my own tests were calling it once per day turn. It is fine at 16 and 32 tiles and unusable at the size the game ships at; that wants its own task. (2) The atomic load doubles peak memory while it runs.

**THE GATE'S 128 CELL CANNOT BE AN ORDINARY CTest ENTRY.** A first attempt held three such worlds - source, adopted, and run-withheld - and was SIGKILLed (137) in a 16 GB container: 3 x 3.3 GB of world plus 2.37 GB of container plus the load-time rollback. It has to be re-scoped to two worlds at most, or one world against a re-derived reference, and it cannot run on every leg of every CI run when `Begin()` alone is twenty minutes.

**This also answers part of the owner's open question about acceptable save size, and answers it worse than 16.01 estimated.** Not 182 MB at 500 years and 256 tiles: 2.37 GB at 128 tiles and 420 years. The event log is still the cause - roughly 22 million events at 112 bytes - but at a magnitude nothing in this document had written down.

THE PAIRED ARM THE ROW ASKED FOR WAS RUN AND IT EARNED ITS KEEP TWICE. Against a faithful pre-16.03 `LoadSnapshot`: 11 of 13 Snapshot tests still pass and exactly the two new ones fail, on the clauses that matter - `Intact` and `Usable` - while `Refused == Cuts` passes throughout, which is the proof that the defect was never dishonesty but the wreckage left behind. It also caught a test of mine that measured NOTHING: `AWorldThatCannotBeKeptIsNotOverwritten` first compared `ComputeStateDigest` from inside the dispatch, where 16.02 makes it return its zero sentinel - zero equalled zero and it passed against the unfixed loader too. It now measures from outside the dispatch against a control world that lived through the same event. And an earlier, sloppier control - one that disabled the rollback but left the restore code reachable with an empty buffer - SEGFAULTED, which I nearly wrote down as the pre-fix behaviour; it was an artefact of the control, not a measurement.
| 16.04 | **The container: bytes, and not a file.** `Vaelen/Run/Checkpoint.h`/`.cpp` in `VaelenRun`: magic `VAELENCP`, a container version independent of `VAELEN_SAVE_FORMAT_VERSION`, the inner format version copied out of the image, seed, tick, and a section table of `{kind u16, flags u32, offset u64, length u64, digest u64}` — then the sections: STATE (the output of `SaveSnapshot` VERBATIM, never re-encoded), RUN, HOST, STREAM. Flags split: low 16 bits must-understand, an unknown set bit refuses by name; high 16 bits may-ignore, carried through a read-then-write untouched. An FNV-1a trailer over everything preceding. `BuildCheckpoint(const Aelvor&, std::vector<uint8>&)` and `ReadCheckpoint(...)`. No path, no `<fstream>`, no `<filesystem>`. The section table records the log's event count and byte length, and `Atlas --save --sections` prints each section's share. | `Save.ContainerRoundTrip`: build at three wirings, read back, every header field equal, and `memcmp` of the STATE section against a fresh `SaveSnapshot` of the same world returns 0. `Save.SectionTableIsHonest`: at three wirings the section lengths sum to the container length with delta 0. `Save.UnknownRequiredFlagIsRefused`: bit 5 of the low half set → refused naming bit 5; bit 5 of the high half → `Ok`, and a re-save carries it back out unchanged. CONTROL, from "adversary" 16.02: sweep one flipped byte across 180 offsets spanning three bands, recompute the container trailer after each, and require all 180 refused; the same sweep with per-section digests disabled must report at least 100 silent acceptances — today the pools-and-map band reports 60 of 60. Second control: log one extra event between building the header and writing the sections, and the sum must stop matching. | Defects 3, 4 and 8. The container is the load-bearing decision of the phase and both judges picked it: the image cannot grow, because a section inside it moves every frozen digest at once. Per-section digests go in the container's SECTION TABLE rather than inside the image, which is what keeps that graft at zero digest cost. The must-understand half is the channel the image's own `Flags` word was reserved for and never given. |

**16.04 AS BUILT, 2026-09-21.** `Vaelen/Run/Checkpoint.h`/`.cpp` in `VaelenRun`, plus `Tests/Run/Test_Checkpoint.cpp` (CTest `Run.Checkpoint`) and `Atlas --save --sections`. No path, no `<fstream>`, no `<filesystem>` - the container is bytes and WHERE they go is the host's business.

**ONE SECTION IS WRITTEN, NOT FOUR, AND THAT IS THE DEPENDENCY ORDER RATHER THAN A SHORTCUT.** STATE carries `SaveSnapshot`'s output verbatim. RUN's payload is 16.05's `RunState`, which does not exist yet; HOST and STREAM are 16.07, and one of them turns on a question still open for the owner (does a save carry its recorded tape). Emitting them empty would have been fake content in a table whose whole job is to describe bytes honestly. The kinds are declared in the enum with the task that fills each, and the table is variable-length by design, so 16.05 adds a row without a container version bump.

**THE VERBATIM CLAUSE IS CHECKED BY `memcmp` AND NOT BY ARGUMENT**: a fresh `SaveSnapshot` of the same world is byte-identical to the STATE section at all three wirings. A container that re-encoded the image - even losslessly - would pass every other check on the page.

**THE CONTROL CAME OUT STRONGER THAN THIS ROW PREDICTED.** The row asked for 180 flipped bytes across three bands, each with the container trailer RECOMPUTED so the file agrees with its own damage, and for the digest-less arm to report "at least 100 silent acceptances". Measured: **180 of 180 refused with per-section digests, 0 of 180 refused without** - not a hundred silent acceptances but a hundred and eighty. The section digest is doing all of the work and the trailer none of it, which is exactly what putting the digests in the TABLE rather than in the image was supposed to buy, at zero frozen-digest cost.

Two guards the row did not name were added because the table is only worth having if it cannot lie: sections must be in order and must not overlap (an overlapping table is how one run of bytes is made to be read twice with two meanings), and every byte between the table and the trailer must be claimed by some section (unclaimed bytes are where a second meaning hides). `InnerVersionMismatch` is a separate result from `VersionMismatch` because the entire point of a container is that the two versions move independently, so a reader must be able to say WHICH one it disagrees with.

`Atlas --save --sections` confirmed 16.01's measurement by a second route: at 32 tiles and 20+20 years the container is 818,041 bytes and the log is 626,656 of them - **76.6%**, against the ~75% measured in 16.01 off the image alone.
| 16.05 | **The run travels with the world.** One `RunState` struct — `Begun_`, `Detail_`, `Dug_`, `Near_`, `Watched_` — that `Aelvor::Begin()` fills and the RUN section carries, so a field cannot be added to one without being added to the other. `Aelvor::GetRunState()/SetRunState()`. `Ways_` is deliberately not saved and the reason is asserted rather than assumed: `WorldMap::Serialize` calls `Reset` which does `++Replaced` (`WorldMap.cpp:53`) and every `RegionGraphCache` keys on `HashCombine(Map.Revision(), W, H)` (`Regions.cpp:417`), so a load invalidates it by construction. `Eyes_` rides along although it is written and never read, because it costs 12 bytes and the next person to read it should find it right. The comment at `Aelvor.h:221-232` is corrected. | `Run.RestoredWalkContinues`: `Options{128, Play, Stream, Lively, Colony}`, take up, 20 day turns with looks, checkpoint, then 60 more with the same looks on both sides — state digest AND log digest equal. CONTROLS, three, because the probes proved no single one is sufficient: `Watched_` withheld must diverge, `Near_` withheld must diverge, both withheld must reach the already-measured `plain` value. The 128 Play+Stream cell must reproduce `6d4b82134edfcbf6` against `02c94cdaf3367b43` and `Wanted(5)` against `Wanted(6)`. | Defect 11, measured twice independently. `Detail_` and `Dug_` are saved rather than derived: "migration" proposed recovering them from components, and the probes could NOT vary them in isolation to check that, so the phase copies eight bytes instead of trusting an unverified derivation. Robust before simple. |

**16.05 AS BUILT, 2026-09-21, AND IT CORRECTS THIS ROW'S OWN PREMISE.** `Aelvor::RunState` {Begun, Detail, Dug, Eyes, Near, Watched} REPLACES the six members rather than mirroring them, so a field cannot be added to the run without being added to what is saved - the row asked for that and it is the whole reason it is one object. `GetRunState`/`SetRunState`, carried as `SectionKind::Run` in the 16.04 container: the table is variable-length, so it cost no container version, which is what the table was for.

**"A restored world diverges the moment anybody LOOKS" IS THE WRONG WAY ROUND.** Measured: looking is what HEALS it. A look fills `Watched` in; with `Options::Stream` the warden that acts on it runs on a DAY TURN. A restored world looked at six times before any day passes rebuilds its own run state and converges exactly. What diverges it is a day turn taken before the looks have caught up - and since a real host turns a day per look, that is every restore: measured at 0, 1, 2 and 3 silent day turns, **without-run DIVERGED in all four and with-run MATCHED in all four**.

**TWO WAYS OF MEASURING THIS PROVE NOTHING, AND I WROTE BOTH BEFORE FINDING OUT.** (1) Comparing a restore against ANOTHER RESTORE: both lack the run, both are wrong the same way, and they agree at every one of twelve day turns. The comparison must be against the CONTINUING SOURCE. (2) Comparing a world that looks against one that does not - they part because a look requests detail, which has nothing to do with the run. Only the run may differ between the two sides. Both wrong shapes are kept in `Checkpoint.TheRunTravelsWithTheWorldAndTheComparisonMustBeTheSource` as named arms, because a test that shows only the working case cannot tell the next reader why the two obvious experiments lie.

`SetRunState` REFUSES rather than clamps - a region past this map's `RegionCount()` means the state came from a world this one is not, and clamping would restore a run that looks right and watches somewhere that does not exist. Bounded through the same `Ways_` cache `LookAt` uses, so a state it accepts is one the warden can act on.

`Ways_` is not saved, and the row's reason was CHECKED rather than repeated: `WorldMap::Reset` does `++Replaced` (WorldMap.cpp:53, and the Serialize path at :109) and `RegionGraphCache` keys on `HashCombine(HashUInt64(Map.Revision()), ...)` (Regions.cpp:421), so a load invalidates it by construction. `SetRunState` therefore does nothing about it and says so.

Run.Checkpoint is 6 tests and 119 checks; 11 CTest entries under Run. and Replay. green in DEBUG with asserts on. The 128 Play+Stream cell and the `6d4b82134edfcbf6`/`02c94cdaf3367b43` pair this row names are NOT yet reproduced - that is a several-minute world and belongs with 16.06's `Adopt`, where the restore route is the thing under test.
| 16.06 | **Adopt: a world `Aelvor` did not generate.** `Aelvor::Adopt(const uint8*, usize)` — verify the container header against `Given_`, validate then apply the STATE section (16.03), `SetRunState`, `Begun_ = true`. `Begin()` after an `Adopt`, and `Adopt` into a world already begun, are each refused with a distinct named reason rather than a silent `false`. | `Run.AdoptCostsNoGeneration`: adopt a 256 checkpoint into an `Aelvor` that has only been CONSTRUCTED — `Ok`, state digest equals the save, `Played()` is the saved person, `Begun()` true, `Day()` advances `Now()` by 24, `Release()` then `TakeUp()` returns a person, `LookAt()` changes `Watching()`, then 60 day turns with the recorded looks reach the original's digest. A counter inside `PreHistory::Generate` reads 0 for the whole path; the test PRINTS milliseconds and asserts on none of them (ADR-0109). CONTROLS: the same assertions against a world that was only `LoadSnapshot`-ed must all fail in the measured way — `Begun=0`, `TakeUp->0`, `Detail=0`, `Watching` 0 regions, `Day()` 3456480 → 3456480; and a world adopted with `Detail_` left at 0 must diverge, because the warden is then free to release the world's floor. Second route, from "adversary": a world that was `Begin()`-ed and then loaded must reach the SAME digest over the same 30 turns — if the two restore routes disagree, one of them is wrong and the test says which. | Defect 10, and the prize of the phase: the one thing a 3,911-byte recorded stream cannot do is restore without re-running the world. Without this task the image route costs 785 ms at 128 against the stream route's 825 ms, and twenty-two megabytes buy a one-percent saving. `Begin()`'s only non-world outputs are `Detail_`, `Dug_` and `Begun_` — everything else it writes goes through `Ages.Generate`/`Ages.Run` into the image — which is what makes 16.05's struct complete TODAY. See RISKS. |

**16.06 AS BUILT, 2026-09-21.** `Aelvor::Adopt(const uint8*, usize)` returning a named `AdoptResult`, plus `Aelvor::Generations()` forwarding a new `PreHistory::Generations()`. The wiring is built by the CONSTRUCTOR and only the generation is `Begin()`'s, so `Adopt` loads into a merely-constructed Aelvor and never calls `Generate` or runs a year.

**THE INSTRUMENT COST TWO FAILED ATTEMPTS AND THE ROW WAS RIGHT TO ASK FOR A COUNTER.** A claim that something was NOT done cannot be read off the result: a world generated and then loaded over looks exactly like a world only loaded. The first instrument tried was the root stream's `DrawCount`, on the assumption that generation draws heavily from it - **it stays at 0 through an entire `Generate`**, because the generators draw from DERIVED streams. That was caught by the test's own self-check (`SavedDraws > 1000`) rather than by reading, and it is the third time in this phase a self-check has caught an instrument that measured nothing. Tick and event count fail too: both end at the saved values either way. So `PreHistory::Generations()` counts entries to `Generate`, is not serialised and enters no digest, and 16.06 asserts it reads **0 across the whole Adopt path** against **1** for the source that generated its world.

Refusals are named and each leaves the Aelvor untouched: `AlreadyBegun`, `ContainerRefused`, `WrongSeed`, `StateRefused`, `NoRunSection`, `RunRefused`. **The RUN section is read BEFORE the world is touched**, so a container without one refuses while this Aelvor is still whole rather than after its world has been replaced - 16.03's lesson applied one level up. `Begin()` after an `Adopt` is refused and does not generate over the adopted world. The map SIZE is deliberately not re-checked here: `LoadSnapshot`'s layout gate owns that question and two answers to one question is how they drift apart.

Run.Checkpoint is 8 tests and 148 checks; 15 CTest entries green in DEBUG with asserts on, PreHistory and History among them since the counter touches that file. **Still not reproduced here**: the 128 Play+Stream cell and the `6d4b82134edfcbf6` / `02c94cdaf3367b43` pair. Adopt is proven at 32 tiles; the several-minute world belongs with the phase gate, where it can be run once rather than on every leg of every CI run.

**AND THE 128 CELL IS NOW DONE, 2026-09-22, after three failed runs that failed three different ways.** `Checkpoint.TheGateCellAtOneTwentyEight`, CTest `Run.Checkpoint`, COST 3500.

| | |
|---|---|
| `Begin()` 60+30 years at 128 | 61,037 ms, RSS 408 MiB, `Generations()` 1 |
| checkpoint | 276.3 MiB in 8,728 ms |
| **`Adopt`** | **Ok in 7,478 ms, `Generations()` 0** |
| 30 day turns on both, then two digests | peak RSS 1,097 MiB |
| source / adopted | `cc8fa838eb0e4929` / `cc8fa838eb0e4929` — **MATCHES** |

Adopt against Begin is **7.5 s against 61 s, a factor of 8.2** at this history; the full 300+120 cell measured **78.6 s against 1,221 s, a factor of 15.5**. The ratio grows with history because Adopt is O(image) and Begin is O(years). That is the phase's whole claim, at the size this roadmap names rather than the 32 tiles 16.05 and 16.06 could afford.

**WHY 60+30 AND NOT 300+120 — a limit, and not this phase's.** The full cell got all the way through a SUCCESSFUL `Adopt` (Ok, `Generations()` 0, 2.37 GB restored) and was killed on the two `ComputeStateDigest` calls after it. Each serialises the whole world, and a `std::vector` doubling on reallocation wants about twice the image transiently; on top of two live worlds at 8.9 GB that is past 16 GB. The task suggested for `ComputeStateDigest` unblocks this cell as a side effect.

**THE THREE FAILURES ARE KEPT BECAUSE ONLY THE LAST IS ABOUT VAELEN.** The first held THREE worlds at 3.3 GB each — a design error. The second died inside `Begin()` printing nothing, competing with a `-j3` build and a 46-entry ctest run started alongside it — a scheduling error. Only the third is a real limit. Reporting either of the first two as "128 does not fit" would have been exactly the mistake ADR-0149 was written about.

The digest is PRINTED, not frozen: the claim is a RELATION — a restore is its source — which holds whatever the number is. And the `6d4b82134edfcbf6` / `02c94cdaf3367b43` pair this row and 16.05 both name came from the planning probe at 300+120, is not reproducible at 60+30, is a frozen constant nowhere, and nothing depends on it.
| 16.07 | **The store, and a write that cannot destroy the last good save.** `ICheckpointStore { bool Write(name, const uint8*, usize); bool Read(name, std::vector<uint8>&); std::vector<std::string> List(); }` declared in `VaelenRun` with no OS header at all, and two implementations outside the kernel: a stdio one for the headless tests and `Tools/Atlas` (`--save <path>`, `--load <path>`), and the Unreal one in 16.14. Writes go to a temporary name in the same directory, are flushed, then renamed into place. A ring of N checkpoints with a manifest naming each one's tick, digest and container version. Every failure is a returned result: a full disk, an unwritable path, a short read. | `Save.AtomicAndComplete`: write, read, `memcmp` 0; a file truncated at 10/50/90% is refused by name and never crashes; an unwritable path returns a failure. From "adversary" 16.08, the sharper arm: write into a directory too small for the image, assert `DiskFull`, that NO file exists at the final path, and that the previous checkpoint there is still byte-identical and still adopts to its recorded digest. CONTROL: replace temp-then-rename with a direct truncating open and re-run — the previous checkpoint is now half-overwritten and the second half of the test fails. | `ILogSink` and `AssertHandler` are the precedent: a kernel interface with a host implementation. The fence is real — `VaelenRun` is in `kernel_modules.txt` and `<filesystem>` is banned there with a stated reason — so the roadmap's "checkpoints on disk" is decided here in the open rather than discovered during implementation, and no `PURITY-ALLOW` exemption is added to reach it. Atomicity is not a format feature; it is the difference between a save system and a way to lose a game. |

**16.07 AS BUILT, 2026-09-22 — AND IT WAS NEVER BLOCKED, WHICH I SAID THREE TIMES THAT IT WAS.** I listed six questions for the owner and treated them as gating this row. They are real product questions; none of them gates this. The row specifies an `ICheckpointStore` with **no path in it at all** — WHERE a save goes is supplied by the host, which is exactly why "where do saves go on Windows" cannot block it. (16.11's row likewise already answers "does a save carry its tape": yes, a STREAM section carrying `Door::Tape`.) Checking the row would have cost a minute.

`Vaelen/Run/Store.h`: `ICheckpointStore {Write, Read, List, Forget}`, `StoreResult {Ok, NotFound, BadName, CannotWrite, DiskFull, ShortRead}`, `StoreEntry`, and `IsUsableCheckpointName`. `Tools/Store/StdioCheckpointStore.h` is the host implementation, shared by the tests and Atlas. CTest `Run.Store`: 3 tests, 45 checks.

**`<cstdio>` WOULD HAVE PASSED THE PURITY CHECKER** — VaelenCore's own `StdioLogSink` uses it, and only `<fstream>` and `<filesystem>` are banned. The implementation is outside the kernel because of the LAYERING RULE, not the checker: a store is a decision about directories, permissions and what a player's machine looks like, and the simulation is not entitled to an opinion on any of it.

**THE NAME RULE IS IN THE KERNEL** so every implementation refuses the same names rather than each inventing its own idea of safe — and it refuses BOTH separators. A name checked only against `/` walks out of the store on Windows, which is the one platform this project ships on.

**THE CONTROL WAS RUN, NOT DESCRIBED.** The row asks for temp-then-rename to be replaced by a direct truncating open so the second half of the test fails. Rather than editing the class and putting it back, the test does the truncating open BY HAND in the same directory, on a checkpoint it wrote a moment earlier: the previous save comes back short and `ReadCheckpoint` refuses it. The two write strategies are therefore compared side by side in one run, and the destructive one is never shipped even briefly.

The full-disk arm points the store at an unwritable directory rather than exhausting the volume — a test that fills a CI runner's disk breaks every other test on the leg. The write fails `CannotWrite`, and the checkpoint that was already there is byte-identical and still reads as a container.

**NOT BUILT HERE**: the ring of N with a manifest, and Atlas `--save`/`--load`. The interface and the atomic write are what the ring would be built ON, and the ring wants a policy — how many, and when — which is one of the questions actually worth asking the owner.
| 16.08 | **Six causes, six answers — and pools matched by name.** `SnapshotResult` replaced by a diagnosis that names the measured causes apart: `NotASave`, `FormatTooNew`, `FormatTooOld`, `UnknownRequiredFlag`, `SeedMismatch`, `WorldShapeDiffers`, `TypeAdded`, `TypeRemoved`, `TypeResized`, `TypeRenamed`, `TypesReordered`, `PoolMissing`, `Truncated`, `Corrupt`, `Inconsistent` — carrying, for every type outcome, which types differ and how — plus a `Describe()` writing one human line. `LayoutMismatch` deleted. The load path reconciles the image's pools against the registry by `NameHash`, so a type at a different `TypeId` loads into the right pool. **A type the image lacks, or has and the world does not, is still a REFUSAL by name unless 16.09 has a registered upgrader for it.** The dead `Written != PoolCount` check (`Snapshot.cpp:164`) and the `PoolCount` equality gate (`:137`) go. | `Snapshot.SixCausesSixAnswers`: rebuild the six worlds of the probe — type added, type removed, reordered, field added, renamed, other seed — and assert six DISTINCT outcomes, each naming the type it is about; an unmodified load stays `Ok` with an empty difference list. `Snapshot.ReorderedTypesLoad`: a world that reorders two types loads a golden to `Ok` with every component in the correct pool and the same state digest as a world built in the image's own order. CONTROL: `grep -rn LayoutMismatch Source/ Tests/` prints nothing outside a retirement note; and a type whose `ElementSize` differs with no upgrader must return `TypeResized` naming the type and BOTH sizes, never a partial load. | Defects 6 and 7. Name-keying is from "migration" 16.05 and is what makes 16.09 worth building at all: a migration chain over an all-or-nothing image has nothing it can repair, and Phase 17 adding a component type would still brick every save. Its empty-pool partial load is explicitly NOT taken — one judge rejected it outright and was right: a world running with an empty pool where the save had data is the chimera of defect 2, blessed as a feature and reached by a routine refactor. |

**16.08 AS BUILT, 2026-09-22, AND THE FIRST ATTEMPT ONLY RENAMED THE PROBLEM.** Measured before anything was written, with a probe that builds six worlds differing in one way each: **all six answered `LayoutMismatch`** - including a save of ANOTHER WORLD, which got the same word as a mismatched build. "This is not that game" and "this save is from another version" were one message that helped with neither.

The enum now names them apart: `NotASave`, `FormatTooNew`/`FormatTooOld` (split by DIRECTION, because the two want opposite things of the reader), `SeedMismatch`, `WorldShapeDiffers`, `TypeAdded`, `TypeRemoved`, `TypeResized`, `TypeRenamed`, `TypesReordered`, `PoolMissing`. `SnapshotDiagnosis` carries the type's NAME and, for a resize, BOTH sizes; `Describe()` writes one human line; `DiagnoseLoad` is the long-form of `LoadSnapshot`, which keeps its signature for the ninety call sites that only ask whether it worked.

**THE FIRST ATTEMPT ADDED THE VALUES AND CHANGED NOTHING**, and only measuring showed it: the layout-digest gate still fired first, so the five type causes arrived as `WorldShapeDiffers` instead of `LayoutMismatch`. The digest is ONE NUMBER folded from every type name and size - it can say THAT two worlds differ and never WHICH WAY. So it is no longer a refusal at all. The body reconciles and names the cause, and **this is only safe because of 16.03**: the body may write into the target and still refuse, and the rollback puts the world back. The two tasks were planned in this order for a reason that is only visible here.

**LOADING IS NOW DRIVEN BY THE IMAGE'S RECORDS, not by the world's type ids**, which is what "reconcile by name" actually requires. A type that moved to another id loads into the right pool: `TypesReordered` now **loads** rather than refusing, verified by the sixteen Positions landing in Position's pool with their own values. A type registered with no store is `PoolMissing` naming it, which the old `PoolCount` comparison could not tell from "no such type".

**TWO THINGS THE TESTS CAUGHT THAT READING WOULD NOT HAVE.** (1) Removing the digest gate turned a differing map LAYER SET from a refusal into `Truncated` - "this save is incomplete" about a complete save, a regression I introduced. The digest still knows the worlds differ even though it cannot say how, so where the body has nothing better to say and the digests disagree, that one fact is the honest answer. (2) A `TypeResized` case that returned `Ok`, correctly: the test's "wider" struct was two `uint32`s and the suite's `Wealth` is EIGHT bytes, so nothing had been resized. The test was wrong, not the loader, and the printed figure is what said so.

**AND ONE THING THAT CANNOT BE DONE**, recorded rather than faked: a RENAMED type is reported as `TypeAdded`, because a rename is indistinguishable from a removal plus an addition without a migration table. `TypeRenamed` stays in the enum for 16.09, which brings the upgraders that would supply one. Reconciliation also means a reordered world holds the same data and writes DIFFERENT BYTES, so its `ComputeStateDigest` differs from the source's - asserting digest equality there would be asserting that reconciliation cannot work.

Control, as the row asked: `grep -rn LayoutMismatch Source/ Tests/` prints only retirement notes, and no `SnapshotResult::BadMagic`, `VersionMismatch`, `MissingPool` or `LayoutMismatch` remains anywhere. 46 CTest entries under Sim., Run., Replay. and Golden green in DEBUG with asserts on; Snapshot is 14 tests and 108 checks.
| 16.09 | **Migrations keyed on the container, and a corpus with a forge.** `Migrate(std::vector<uint8>&, uint32 From) -> MigrateResult` applying a registered table of N→N+1 upgraders in strictly ascending order; a container from a FUTURE version is refused and never migrated. Per-type upgraders registered beside the type, keyed on `(NameHash, ElementSize) -> (NameHash, ElementSize)` with a `Why` string. `Tests/Save/Corpus/` holds one container of every version this project has shipped, each beside a `.digest` file, built from the ABSTRACT test world of `Tests/Sim/Test_Snapshot.cpp` and not from AELVOR. Plus `Tools/forge_save`: given the section table, synthesise an older-shaped container from a current one. | `Save.CorpusMigrates`: every file in the directory migrates to the current version and reaches the digest recorded beside it. `Save.MigrationChain`: three test-only upgraders run in order and exactly once; a table with a gap returns `NoUpgrader` at the gap rather than skipping it; a future version is refused untouched. `Migration.ForgeReproducesTheRealV3Golden`: a v3 image forged from a current save equals, byte for byte, the golden a real v3 build wrote at 16.01. CONTROLS: remove one upgrader and the test must fail naming the file it could no longer migrate; truncate a corpus file by one byte and it must fail as `Truncated`, not as a wrong digest; register the same upgrader twice and the "exactly once" assertion must fail. | Defect 8. The forge is from "migration" 16.08 and is the only honest answer any plan gave to "how do you test migrations for a format with no old files": a forge alone can be wrong in the same way the reader is wrong, a golden alone runs out the second time the schema moves, and a forge CHECKED against a real golden survives the disappearance of the last build that could write one. The corpus is not hypothetical — 16.10 bumps the container, so the version-1 files this phase writes are obsolete inside this phase. |

**16.09 PART ONE AS BUILT, 2026-09-22 — the machinery. The corpus and the forge are NOT built, and the reason is a measurement.**

`Migrate(std::vector<uint8>&, From, To, UpgradePath) -> MigrateReport` in `Checkpoint.h`, with `Upgrade {From, Step, Why}` and `MigrateResult {Ok, NothingToDo, FromTheFuture, NoUpgrader, StepFailed}`. Steps run in strictly ascending order, one version at a time, never skipping. `Checkpoint.MigrationChainRunsInOrderAndExactlyOnce` — 17 checks — covers the row's three controls and one more it did not name.

**THE TABLE IS PASSED IN, NOT REGISTERED GLOBALLY.** A global registry would need a way for tests to clear it, and a seam that exists only for tests is a seam production can fall through. The shipped table is `BuiltInUpgrades()`, and the test ASSERTS it is empty so that whoever adds the first upgrader sees that line.

**ORDER IS READ OFF THE BYTES, NOT OFF A COUNTER.** Each test-only step appends its own version number, so the buffer records which steps ran AND in what sequence. A counter would only have said how many.

**EVERY REFUSAL LEAVES THE BYTES AS THEY WERE FOUND**, which is 16.02's rule and 16.03's carried up again: the work happens on a copy and replaces the caller's buffer only on success. The `StepFailed` arm proves it with a step that WRITES and then refuses — the first step's completed work is gone too, not left half-applied. A half-migrated container is one nobody can read and nobody knows not to trust.

**WHY THE CORPUS AND THE FORGE ARE NOT HERE.** `VAELEN_SAVE_FORMAT_VERSION` is **3**, `CheckpointVersion` is **1**, and this project has never shipped a game — so there is no save anywhere in the world older than the one this build writes. A "corpus of one container of every version this project has shipped" is therefore ONE file, which is `Tests/Run/Golden/` already. And `Migration.ForgeReproducesTheRealV3Golden` compares a forged v3 against a real v3 while the current version IS 3, so it forges the identity and proves nothing — the row's own warning, that "a forge alone can be wrong in the same way the reader is wrong", applies to it exactly.

Building a forge now would mean writing an encoder for a v2 layout that exists only in git history, and then testing it against a reader written from the same reading of that history. Both halves would be wrong together. **The forge and the corpus belong beside the commit that bumps to v4**, when there is a real older format with a real instance to check against — which is also when the first entry in `BuiltInUpgrades()` gets written, by someone who knows what it has to do.
| 16.10 | **The host's declared world is checked against the save.** `Adopt` and `ReadCheckpoint` compare the container's Size, PreHistory, Years, Seed and the four wiring bools against the host's `Options` and refuse a mismatch by name, leaving the target untouched. `Player::StreamHeader` gains the same wiring bitfield, so a stream and a save agree on what world they describe. A DECISIONS entry naming `DiplomacySystem::Graph`/`GraphRegions` as the one cache keyed on region count alone, safe today only because the seed check forbids a different map. | `Save.WrongWorldIsRefused`: a 128 checkpoint offered to a host declaring `Size = 64` is refused by name, and the host's world still has its own tick, extents and digest; the same for a different `Years`, a different seed (now `SeedMismatch`), and each of the four wiring bools — six distinct results, none of them about component layout. CONTROL: take the extents check out and the 64-host call returns `Ok` again, which is today's measured behaviour; and the `Stream=false` arm must, with the check removed, produce a different state digest within ten day turns. | Defect 5, and it is not hypothetical downstream: `Aelvor::Header()` builds the `StreamHeader` from `Given_.Size`, so a walk recorded after such a load carries a header naming a world that does not exist and `Player::SameWorld` sends the replay to build the wrong one. `Options::Stream` is invisible to every existing guard because it declares no component type. |

**16.10 AS BUILT, 2026-09-22.** The container gains a HOST section carrying the saving host's `Options`, and `Adopt` refuses each declared field under its own name before touching anything: `WorldSizeDiffers`, `PreHistoryDiffers`, `YearsDiffers`, `ColonyDiffers`, `PlayDiffers`, `LivelyDiffers`, `StreamDiffers`, plus `NoHostSection`. ADR-0150 carries it. `Checkpoint.TheHostsDeclaredWorldIsCheckedAgainstTheSave`, 30 checks.

**MEASURED FIRST, AND IT IS WORSE THAN ONE DEFECT.** Of seven ways a host can declare a different world: a 32-tile save adopted cleanly into hosts declaring **16** and **64** (the host went on believing its own number), and into hosts declaring another pre-history, another span of years, and `Stream=false`. **Four silent.** `Play=false` was caught only because the component types happened to differ, and reported as `StateRefused` — a fault of the state, not of the world. Only the seed was caught on purpose.

**IT COST NO CONTAINER VERSION**, because 16.04 made the section table variable-length. That is the first time that decision has paid rather than merely been defensible.

Flags are one byte each, NOT a packed bitfield: a bit that shifts when somebody inserts a flag in the middle is a save that reads as a different world, silently — the exact defect this row is about.

**THE CONTROL PROVES THE FLAG MATTERS.** `Options::Stream` declares no component type, so it is invisible to every guard the kernel had; refusing on it is only worth something if it changes the world. Two worlds identical but for it, played the same way, **part company within ten day turns** — asserted, not assumed.

And a test of mine was wrong on the way: the "target untouched" arm called `Begin()` first, so `Adopt` refused it earlier as `AlreadyBegun`. The loader was right. The arm now covers BOTH — a fresh Aelvor left unbegun with `Generations()` 0 and its world at tick zero, and a LIVING one refused by name with its digest unchanged.

**`Player::StreamHeader`'s wiring bitfield is NOT added here.** The row pairs it with this task, but it is the stream side of the same question and belongs with 16.11, which carries the tape and the full `Options` together and is where a header and a save can be checked against each other in one place.
| 16.11 | **Provenance: the stream and the host's rules travel with the save.** A STREAM section carrying `Door::Tape` and `Door::Start` (`StartRules`), and the full `Options` in HOST. Container version 2. `Door` gains a constructor that takes a tape back, so a loaded session keeps recording into the same stream rather than starting a new one. | `Save.ProvenanceReplays`: from the FILE ALONE, build a fresh `Aelvor` out of the container's own HOST section, replay the carried stream into it, and reach the same state, log and life digests as adopting the STATE section — two routes, one answer — then continue both by ten more recorded days and assert they stay equal. CONTROL, already calibrated: construct the fresh world from `Options{Play}` alone, which is what `Tools/Atlas --replay` does today, and the replay must come back `Wrong=4, WrongTakings=4` on both checked-in 128 walks. | Measured: the two checked-in 128 walks replay clean only with `Options::Stream = true`; without it all four takings pick a different person, because the daily detail cadence is a different world. `StreamHeader` is 24 bytes of Seed/Size/PreHistory/Years/Version (`Stream.h:110-118`) with no channel for the wiring, and `InputStream`'s own comment claims it is "everything a replay needs". A save format that claims to restore a PLAYED world cannot leave out the configuration that decides which world the records belong to — and a restored world that cannot be replayed has lost the Phase 14/15 audit route that is this project's whole determinism story. Four kilobytes against twenty-two megabytes. |

**16.11 AS BUILT, 2026-09-22.** The container is version 2 and carries a STREAM section: four `StartRules` words followed by `Player::EncodeStream`'s text form VERBATIM, read back through the same decoder the `.stream` files on disk go through, so the save and the checked-in walks share one format and one parser rather than two that can drift. `Door` gains `Door(Aelvor&, StartRules, InputStream)`, and it re-derives `Tape.Header` from the WORLD rather than trusting the tape's own copy — the world was just checked field by field against what the file declared, and the tape's header was not.

**`Checkpoint.ProvenanceReplaysFromTheFileAlone`** holds both routes and both continue: adopt the STATE section, and separately build a world out of the container's own HOST section and replay the carried tape into it. Same state digest; then ten more RECORDED days through a `Door` on each, and they are still the same world, down to the log digest. One route continued alone would prove nothing — a save that restores a world you cannot keep playing is the failure this row is against.

**THE CONTROL, ON BOTH CHECKED-IN 128 WALKS, AND IT COMES BACK EXACTLY AS THE ROW PREDICTED.** `Replay.Lived.WithoutWiring` and `Replay.Walked.WithoutWiring` replay the same walks from `Options{Play}` alone: **4 wrong, 4 takings**, on both, exit 1, about five seconds each. Every COMMAND still answers identically (2 of 2, and 0 of 0) — which is why the pin is on the takings: a different detail cadence details different regions, so `TakeUp` chooses a different person (4178 where the wired route takes 4171) and the intents that follow are answered by somebody else, in a world that is not the one recorded. `Tests/Run/ReplayWithoutWiring.cmake` refuses a success, refuses a failure of the wrong shape, refuses an expectation too short to hold its counts, and refuses to pass if the guessed route reaches the correct route's digest. All four gates were made to fire on purpose before the driver was trusted (ADR-0149).

**AND THE TASK FOUND THAT NOTHING HAD EVER BEEN PLAYED IN THESE TESTS.** `TakeUp` returned 0 and the calls did not check it. Measured across sizes 32 and 64 and histories of 10, 30 and 60 years: without `Options::Lively` the world offers nobody, every time; at 6+6 years it offers nobody even with it. **CORRECTED ONE TASK LATER:** this was written up as a law about `Lively`, and 16.12's matrix put a 128 cell beside it — a world that big offers somebody WITHOUT the flag (15, 11 and 12 at three histories). `Lively` is SUFFICIENT at every size tried and NECESSARY only at 32 and 64. The two size-32 tests this fixed were genuinely playing nobody, so the fix stands; the generalisation did not, and it was measured at two sizes and stated for all. Two Phase 16 tests were setting up a "played" world and running on an unplayed one, and the 6+6 control had two `TakeUp` calls that did nothing at all. Both are fixed and the takings are checked now.

That fix then broke an arm that had been passing for the wrong reason, and the truth is better than what it claimed. `TheRunTravelsWithTheWorld...` arm one asserted that without a day turn, carrying the run makes **no difference at all**; it passed only because nothing was ever promoted. With somebody played, the two sides part at look 0, agree at looks 1–4, and part again at look 5. Looking alone is a SAMPLING TRAP, not a null result: stop at look 2 and the run reads as irrelevant, stop at look 0 or 5 and it reads as decisive. The arm now measures every step and asserts both that they part and that they re-converge, which is the real reason a looking-only experiment cannot answer the question.

| 16.12 | **Every day is a save point.** (a) `Tests/Run/Test_SaveContinue.cpp` and a ctest entry `Run.SaveContinue`: a matrix of wirings {plain, Play+Stream, Play+Stream+Lively+Colony} × sizes {64, 128} × save points {early, mid, late}; for each cell, save at N, adopt into a fresh run, feed the SAME remaining records to M, and assert state, log and life digests equal against a straight run to M. (b) `Tools/Atlas --savefuzz <stream> --points K --seed S`: K seeded save points over a stream's day turns, plus restore-run-save-restore, three consecutive adopts into one dirty world, and the re-save fixed point. (c) A horizon in which the played person DIES mid-horizon, saved before, on and after the death, checked into `Tests/Run/Streams/` with its README line. | The tests ARE the deliverable; the controls are what make them evidence. `Run.SaveContinue.Control`, a sibling ctest entry, runs the identical matrix with the RUN section withheld and PASSES ONLY WHEN every `Stream=true` cell DIVERGES and every `Stream=false` cell still agrees. `--withhold-run` must report a non-zero mismatch count whose first mismatch day is at or after the stream's first look; `--corrupt-byte N` must be refused by a section digest rather than loaded. `Run.SaveDeath` asserts its own PRECONDITION — `PlayedAlive()` went false at a recorded tick and the stream carries a second `TakenUp` — and FAILS if no death occurred, so it can never pass vacuously. | From "determinism" 16.04-16.06, and this discipline is why one judge made it the spine: a green main test with a green control closes nothing. One cell at one wiring proved the divergence; only a matrix proves the fix. A death exercises `Release`, a fresh `TakeUp`, `NearDetail`'s give-back path (`Aelvor.cpp:694`) and a recorded `TakenUp` — the exact machinery `Near_` feeds, and the most likely place for a fourth piece of run state to be hiding. 15.03's history says what happens when a give-back path is never exercised: saturation at `MaxWanted`, every Move refused `TooFar`, silently, for the rest of that world's life. |

**16.12 CLAUSE (a) AS BUILT, 2026-09-22 — the matrix and its control. Clauses (b) and (c) are NOT done.**

`Run.SaveContinue` walks {plain, stream no-lively, stream and lively} × {64, 128} × save points {day 5, 15, 25} over a 30-day horizon: eighteen cells, each saved mid-flight, adopted into a fresh run, fed the SAME remaining records, and required to land on the state, log AND life digests of the run that was never interrupted. 136 checks in 23 s. The comparison is against the CONTINUING SOURCE, never against another restore — 16.05 measured twelve day turns of two identical wrong worlds agreeing perfectly.

`Run.SaveWithheld` is the sibling control and it is what makes the matrix evidence. Same horizon, same wirings, same beats — shared through `Tests/Run/SaveMatrix.h` so "identical" is a property of the build and not of somebody remembering to edit both files — restored through `Begin()` + `LoadSnapshot`, which is the one path that can withhold the RUN section. It passes only when **all twelve `Stream=true` cells part from the source and all six plain cells still agree**, and it counts them (12 and 6) so a matrix that silently lost a wiring cannot pass. 210 checks in 74 s. This is also the deliberate failure the matrix is owed under ADR-0149: the thing it exists to check was removed, and exactly the right cells broke.

**AND THE CONTROL NEEDED A CONTROL.** Withholding the run changes TWO things against the matrix — the world was generated by `Begin()` before the load, and it has no run — so "it parted" could not say which of the two parted it. Each `Stream` cell is now paired with a restore down the SAME path, same generation, same load, with `SetRunState` added, which must reach the continuing source. Only then is the run the one variable left.

Naming: the row calls the control `Run.SaveContinue.Control`. It is spelled `Run.SaveWithheld` because the harness registers one ctest entry per `Test_*.cpp`, and a filtered second entry would re-run the whole matrix on all eight test legs for nothing.


**16.12 CLAUSE (b) AS BUILT, 2026-09-22 — `Atlas --savefuzz`, and it found something on its first run.**

`--savefuzz <stream> --points K --seed S` replays a recorded walk with a `DayWatch` that takes a container at K seeded day turns, then asks each one four questions: **re-save is a fixed point** (adopt, save again, the bytes must be identical), **adopting the re-save** reaches the same state digest, **a second adopt into the same world is refused by name** (`AlreadyBegun`, 16.06), and **the rest of the walk still leads where it led**. On the owner's lived walk at seed 7 the points are days 10, 51, 90 and 105; all four re-save byte-identical and land on `609253a29361ec5f`, which is the digest `Replay.Lived` already pins.

**THE FINDING: A SAVE BOUNDARY IS TWO CUTS AND NOT ONE.** On its first run, three points landed and day 105 parted — and day 105 was the only one with a recorded INTENT on its boundary tick. `Replay` submits commands BEFORE it turns the day and applies looks and takings AFTER it, so at a save taken at the end of day *d* a look at today's tick has already been applied and a command at today's tick has **not**. Cutting both at the same tick silently drops that command and the walk resumes without an intent the original executed. The lived walk's two Speak intents sit at ticks 3458520 and 3458544 — exactly the ticks of days 105 and 106. A stream with no commands in it would never have shown this, and the two Speak intents the owner pressed by accident while reaching for W-A-S-D are what caught it.

**BOTH CONTROLS ARE IN AND BOTH CAN FAIL.** `--withhold-run` restores every point through `Begin()` + `LoadSnapshot` and continues: 4 of 4 mismatch, first on day 10 at tick 3456264, and the run **refuses to call a zero count a pass**. It also refuses a first mismatch EARLIER than the walk's first look (tick 3456024): looking is what fills the run in, so a divergence before the first look is the restore being broken outright, not the run being missed — and a check that only counted mismatches would sail past it. `--corrupt-byte N` flips one byte of the 22 MB container and requires a refusal; `Corrupt`, at offsets 9, 1000 and 5 000 000. Made to fail on purpose: run `--withhold-run` WITHOUT the daily cadence and nothing reads the run, so it reports 0 of 3 and exits 1 — which is the same truth `Run.SaveWithheld`'s six plain cells pin.

CTest: `Run.SaveFuzz` (9.4 s), `Run.SaveFuzz.WithheldRun` (26.9 s), `Run.SaveFuzz.Corrupt` (5.1 s), through `Tests/Run/SaveFuzz.cmake`, which holds the exit code as well as a pinned line and hard-errors on an expectation too short to hold one.

**STILL OPEN IN 16.12:** clause (c), the horizon in which the played person DIES mid-walk, saved before, on and after the death, checked into `Tests/Run/Streams/` with its README line — and `Run.SaveDeath` asserting its own precondition so it cannot pass vacuously.


**16.12 CLAUSE (c) AS BUILT, 2026-09-22 — the death horizon. The checked-in stream is NOT done; see the end of this note.**

`Run.SaveDeath`: AELVOR 64 with sixty years of pre-history, somebody aged 85 or over taken up, twelve hundred day turns, and containers taken **before** the death, **on** it and **after** it. Each is adopted and continued to the horizon, and each must reach the state, log and life digests of the run that was never interrupted. 37 checks in 91 s.

**FINDING THE CELL TOOK A SEARCH, AND THE NUMBERS ARE NOT GUESSABLE.** A world only contains people as old as its history: at 20+10 years nobody is over about thirty, so every start window above forty offers NOBODY — a death test built there would have played nothing at all and reported three green save points over a horizon where nothing happened. At 60+30 years, taking from age 85 up:

| start rules | who | what happens |
|---|---|---|
| ages 80–120 | person 100 | no death in 1600 days |
| **ages 85–120** | **person 300** | **dies on day 1080, person 100 taken up — 2 takings** |
| ages 88–120 | person 300 | dies on day 1080 and **nobody is left** — 1 taking |

The middle row is the test. The last is the case `Door.h` names — a played person who died with nobody to take up — and it is a different horizon for a different task.

**IT ASSERTS ITS OWN PRECONDITION AND WAS MADE TO FAIL ON PURPOSE, TWICE.** Set the window to ages 80–120 and it fails on `Deaths != 0u` after 9 checks; move the saved day to 1070 and it fails on `DiedOn == DeathDay` after 11. So the day is written down but never assumed: a world that changed when somebody dies fails this test rather than sliding quietly to another day and staying green. It also checks that the tape carried at each point holds **one** taking before the death and **two** after — the one thing a save across a death must carry that an ordinary save need not.

**WHY A DEATH AND NOT A HUNDRED MORE ORDINARY DAYS.** It is the single day that exercises `Release`, a fresh `TakeUp`, `NearDetail`'s give-back path and a recorded `TakenUp` at once — the machinery `Near_` feeds, and the likeliest place for a fourth piece of run state to hide where the matrix would never look.

**AND THE STREAM IS NOW CHECKED IN, 2026-09-22.** `Atlas --deathwalk` writes it; `Tests/Run/Streams/aelvor64-death-2026-09-22.stream` is the file, 28 866 bytes, and the README says what it is. `--walk` could not have written it: that mode enforces the Phase 15 gate's clauses on what it writes, and a horizon long enough for somebody to die of old age is not shaped like that. `--deathwalk` enforces its own clause instead and **refuses to write a file whose name would be a lie** — no death in the horizon, or a death with nobody taken up afterwards, and nothing reaches the disk. Both refusals were exercised on purpose, and a third (a world too young to hold anybody that old) with them; each leaves no file behind.

**IT ALSO NEEDED `--lively`, AND THAT IS 16.10's LESSON ARRIVING FROM THE TOOL'S SIDE.** `Player::StreamHeader` carries a seed, a size, a pre-history, a year count and a version — and NO wiring bits. A walk recorded in a lively world and replayed without the flag is replayed in a different world, silently. A save carries its `Options` in a HOST section; a `.stream` file has nowhere to put them, so `--deathwalk` now prints the exact command line its file must be replayed with, and `Run.SaveFuzz.Death` spells all four flags out rather than leaning on a default.

`Run.SaveFuzz.Death` fuzzes that walk at seed 63 — points **537, 891 and 1081, the last being the day AFTER the death**. All three re-save byte-identically, re-adopt to the same digest, refuse a second adopt, and lead the rest of the walk to `state 18aec14e39a68a8c`. 105 s. The seed was chosen by modelling the point picker in Python and checking the model against a measured run (seed 3 → 402, 768, 776, 792, exactly as the tool reported) rather than by guessing at two minutes a try: the first seed tried put all four points before day 1080, where a death walk measures nothing an ordinary walk does not.

| 16.13 | **A state digest that does not write the world.** A `HashingWriter` implementing `IArchive` that folds bytes as they are produced and allocates nothing, and `ComputeStateDigest` rewritten onto it. The returned `Hash64` must be BIT-IDENTICAL to today's for every world: this is a performance task with a zero-change contract. Lands LAST of the headless tasks, after 16.12 exists to run it against both implementations. | `Sim.DigestParity`: over the whole 16.12 matrix, old and new return the same `Hash64`, and the new path's allocation counter reads 0 bytes for the image; the test prints the bytes no longer allocated (22 MB at 128, 61 MB at 256). CONTROL: advance one world by a single tick and require BOTH implementations to move to the same NEW value — a hasher returning a constant, or ignoring a section, passes a parity test that only ever compares two readings of the same world. | Measured: `ComputeStateDigest` IS a full cold `SaveSnapshot` — 20.5 ms/11 MB at 64, 75.6 ms/22 MB at 128, 192.0 ms/61 MB at 256, allocated and thrown away to read eight bytes off the end. `Aelvor::StateDigest()` is that call, and it is what every gate and every per-day check uses; 16.12's matrix and fuzzer will call it tens of thousands of times. Both judges flagged the hazard, and it is real: this re-implements the number every frozen gate asserts, inside the phase whose first rule is that the number must not move. Hence last, and hence the both-must-move arm. |

**16.13 AS BUILT, 2026-09-22 — the digest that does not write the world.**

`HashingWriter` (`Vaelen/Sim/Archive.h`) implements `IArchive`, folds every byte handed to it through `HashBytes` and keeps none of them. `ComputeStateDigest` runs the image's writes into one and returns its value.

**THE BIT-IDENTICAL CONTRACT IS A PROPERTY OF THE HASH, NOT A PROMISE.** The trailer is `HashBytes` over every byte of the image; `HashBytes` is FNV-1a and already takes the running value as its seed; so folding chunk by chunk and hashing the whole buffer at once are the same arithmetic in the same order. Had this project hashed with anything block-structured, the class could not have existed without moving every frozen digest in the repository.

**AND THE CONTRACT IS ALSO STRUCTURAL.** The magic, header and body are now written in one place — `WriteImage` — which both `SaveSnapshot` and `ComputeStateDigest` go through. A second function writing the same fields in the same order would be a promise that drifts the first time somebody adds a field to one path and not the other, and that drift would surface as a digest that changed for no reason anybody could name.

**MEASURED, AELVOR 128 at 60+30 years:**

| | time | peak RSS | digest |
|---|---|---|---|
| folded (16.13) | **923 ms** | 638.8 MiB | `8f3b0524f000c9ef` |
| imaged (before) | 2488 ms | 1009.1 MiB | `8f3b0524f000c9ef` |

Same answer, **2.7× the speed, 370 MiB less peak** — and the comparison is against the old body reproduced line for line, not against a description of it.

**AND THEN I GOT THE EXPLANATION WRONG, AND AN ADVERSARIAL REVIEW CAUGHT IT.** The first fold raises peak RSS by 210 MiB over the post-`Begin` figure. I folded a second and a third time, saw +0.1 MiB, and concluded the rise was the world's own pages becoming resident — and wrote "the digest allocates nothing, and it took a second instrument to be entitled to say so". **That instrument could not fail.** Peak RSS is a high-water mark, so a transient allocated and freed inside each fold produces exactly the signature I observed: fold one sets the mark, folds two and three cannot raise it. The residency story was worse than unproven, it was impossible — those pages were written by `Begin` in the same process and never freed, so re-reading them cannot raise peak RSS at all.

**COUNTED AT THE SOURCE**, through a global `operator new` tally on the same wiring at 64/20+10:

| | total requested | worst outstanding |
|---|---|---|
| `ComputeStateDigest` | **40.3 MiB** | **29.6 MiB** |
| `SaveSnapshot` | 199.5 MiB | 118.5 MiB |

So the digest costs **a fifth of the old path's bytes and a quarter of its worst moment** — a real win, and not the zero I claimed. `HashingWriter` itself allocates nothing; `SerializeBody` still copies the event log on its way past (`EventLog::WriteTo`), and the log is about three quarters of any image with a history. The 210 MiB was that copy, and the arithmetic said so all along: three quarters of this cell's 276 MB image is ~207 MB against an observed 210 MiB.

`Snapshot.TheDigestIsTheTrailerAndNoImageIsBuiltToFindIt` asserts the equality over 27 world shapes (three seeds × three populations × three tick counts) rather than trusting the frozen tests to notice, and separately checks that five uneven chunks fold to what one call over the same bytes returns. All 52 entries under `Sim.`, `Run.Checkpoint`, `Run.Golden`, `Golden`, `Replay.` and `Atlas.` — every frozen-digest gate this project has — stayed green, `cc8fa838eb0e4929` included.

**WHAT THIS UNBLOCKS:** the 300+120 gate cell, which could not be COMPARED on a 16 GB machine because each `ComputeStateDigest` call serialised 2.37 GB with a doubling vector behind it. That cell is now affordable; running it is its own task.

| 16.14 | **The engine half, and the sitting. OUTSIDE THE GATE.** `Vaelen.Save <name>` and `Vaelen.Load <name>` in `VaelenGame`, an `ICheckpointStore` over Unreal's `IFileManager` under the project's saved directory, and `FVaelenHeld` retaking its presentation state after an adopt. One sitting on the owner's Windows machine: play, save, CLOSE the editor, reopen, load, keep playing, write the stream out. STATUS says `UNVERIFIED (engine)` until that sitting happens. | `Run.Gate.Saved`: the checkpoint written in the engine is carried here, `VaelenAtlas --load` adopts it to the same state digest, tick and played person the engine printed, and then replays the checkpoint's own STREAM section to the digest the engine printed at the end of the sitting. CONTROL: offer it the same checkpoint with its RUN section zeroed and the continuation must diverge — 16.05's control, run at the end on real bytes from a real machine. | A checkpoint that has never survived a process exit has been round-tripped in memory, not tested, and Phase 15 closed on a sitting that taught it the instruction rather than the code was wrong. But Phase 15 was also gated for days by that machine, and a gate that cannot be run here is not a gate. So this is the phase's closing confirmation and not one of its clauses. Everything in 16.01-16.13 must be green headless before the sitting is scheduled, not during it. |

### The gate

Every clause is runnable on this machine, and each names the command that decides
it. Any one missing and Phase 16 stays open.

**THE GATE'S OWN STATE, READ CLAUSE BY CLAUSE ON 2026-09-22 — AND IT IS NOT MET.**

I reported Phase 16 as "closed but for 16.14" in several session reports. That was wrong, and comparing the entries the gate NAMES against the entries that exist is what showed it: six of the names had no test behind them. The fourteen tasks are built and ten-of-ten green on CI; the GATE is a different question and it is still open.

| clause | state |
|---|---|
| (d) 18-cell matrix | met — `Run.SaveContinue` |
| (e) the control fires | met in substance, **renamed** `Run.SaveWithheld` (one ctest entry per `Test_*.cpp`; a filtered duplicate would re-run the matrix on all eight legs) |
| (f) `Run.SaveDeath` | met |
| **(g) `--savefuzz`** | **MET 2026-09-22** — `Run.SaveFuzz.SixtyFour`, sixty-four seeded points at seed 1: 0 bad, 0 parted, 87 s. Every point re-saves byte-identically, re-adopts, refuses a second adopt, and its remainder lands on `609253a29361ec5f` |
| **(h) `Run.AdoptCostsNoGeneration`** | **BUILT 2026-09-22, see below** |
| (i) refusals name themselves | met in substance inside `Run.Checkpoint` and `Sim.Snapshot`, under other entry names |
| **(j) corpus and forge** | **HALF MET, and I first recorded this wrongly.** `Golden.V3RoundTrips` EXISTS and passes — it lives in `Test_Golden.cpp`, so under the ctest entry `Run.Golden`, over three checked-in v3 snapshots (`bare-16`, `full-16`, `full-32`). The CI excludes only `Shuffled`, so it ran on all ten green legs: gcc and clang under Linux in debug and release, macOS, **and MSVC**. That is precisely the cross-compiler measurement the clause says it wants. What is NOT built is the migration half — `Save.CorpusMigrates` and `Migration.ForgeReproducesTheRealV3Golden` — deferred to the v4 bump, because the current version IS 3 and forging a v3 forges the identity |
| **(k) second-process load, `DiskFull`** | **MET 2026-09-22** — `Run.Store` covers the atomic write and the full-disk refusal; `Atlas.SaveThenLoadFromDisk` now covers the other half |
| (l) provenance replays | met — `Checkpoint.ProvenanceReplaysFromTheFileAlone` |
| (m) container round trip | met inside `Run.Checkpoint`, including the 180-offset sweep |
| **(n) the last good save keeps its NAME through a replace that fails** (found by the 19.10 audit, not in the gate as written) | **MET 2026-09-25** — 16.15, `Run.SaveAside`: the rename-aside in both stores, the pre-fix arm kept beside it |

**CLAUSE (h) IS NOW BUILT.** `Run.AdoptCostsNoGeneration`: a 256 checkpoint adopted into a world that was only CONSTRUCTED. Measured — Begin 4 569 ms, Adopt 794 ms, container 51.6 MiB, peak 223 MiB, `Generations() == 0`, and the adopted world reaches the saved digest. Its substance existed inside `Run.Checkpoint`'s 128 cell, but at 128, under another name, and **without the playability half**: that a day turns, that a look changes what is watched, and that the world still offers somebody to play after the carried life is put down. A world that restores to the right digest and cannot be lived in has restored a picture.

**AND ITS FIRST DELIBERATE FAILURE DID NOT FAIL.** Pointing the look at region 0 — a host looking NOWHERE — was meant to break the `Watching()` guard and did not: looking nowhere is itself a change. That is a fact about the world rather than about the test, and it is recorded in the test. The experiment that does fire is removing the look entirely, which was then run. The other guard was checked by asserting `Generations() == 1` where it is 0, which fired.

Nothing here asserts on a stopwatch; the milliseconds are printed (ADR-0109).

**CLAUSES (g) AND (k) CLOSED THE SAME DAY.** (g) needed no code at all, only running what the clause actually writes: sixty-four points instead of four. (k) needed `Atlas --save-to` and `--load-from`, and it is the only test in this repository where the two worlds are not in one address space — a container written to a DISK, read by a process that never generated anything (`Generations 0`), carried ten more day turns, and landing on `9eea0e868b841058`, exactly where the one-process run landed. Everything else proves the format round-trips in memory.

**AND ONE OF ITS DELIBERATE FAILURES WAS VOID.** Truncating the container before running the driver proved nothing: the driver SAVES to that path before loading it, so the short file was overwritten and the run passed. That is the second time today an experiment failed to fail and told me about the experiment rather than the guard — the first being a look at region 0, which changes `Watching()` after all. The comparison does bite: ten days in one process reach `9eea0e868b841058` and five in the other reach `c17e659b51a4bbbf`. A wrong wiring is refused by name (`LivelyDiffers`) and a missing file is refused before anything is compared.

**WHAT REMAINS BETWEEN PHASE 16 AND ITS GATE:** the MIGRATION half of clause (j) — `Save.CorpusMigrates` and the forge — deferred to the v4 bump. Plus 16.14, which needs the owner's Windows machine.

**AND THE AUDIT ITSELF NEEDED CORRECTING, IN THE OTHER DIRECTION.** The first pass of this table recorded (j) as "NOT BUILT", by reading a list of ctest ENTRY names and not finding `Golden.V3RoundTrips` among them. It is not an entry; it is a TEST, inside `Test_Golden.cpp`, under the entry `Run.Golden` — the same file-to-entry mapping that renamed the control in clause (e). An audit that is wrong in the pessimistic direction is as wrong as one that is wrong in the generous direction, and the same method fixed both: compare what the gate NAMES against what actually runs, then look inside the entry rather than at its label.



**THE 300+120 CELL, MEASURED 2026-09-22 — and it could not be run at all before 16.13.**

AELVOR 128 with three hundred years of pre-history and a hundred and twenty lived, full `{Play, Stream, Lively, Colony}` wiring, generated once and adopted once:

| | source | adopted |
|---|---|---|
| Begin / Adopt | **778.3 s** | **57.6 s** |
| `Generations()` | 1 | **0** |
| state digest | `bdad42cde9a8197e` | `bdad42cde9a8197e` |
| peak RSS | 12 209.7 MiB | 7 478.8 MiB |

Adopt is **13.5× faster than generating the same world**, and `Generations() == 0` is the claim that matters: the adopted world never entered generation at all. That is 16.06's instrument, which exists because "something was NOT done" cannot be read off a result — a world generated and then loaded over looks exactly like a world only loaded.

**IT RUNS IN TWO PROCESSES THROUGH A FILE, and the peak figures say why.** The container is 2 368.6 MiB and `BuildCheckpoint`'s doubling vector takes the saving process to **12.2 GB on a 15 GB machine**. One process holding the source world, the container and the adopted world would need about nineteen; it would not run. Split, neither half exceeds 12.2 GB, and the shape is what a host actually does with a save anyway.

**WHAT 16.13 BOUGHT, CONCRETELY.** `ComputeStateDigest` folded this world in **11.5 s**. The old body would have serialised another 2 368.6 MiB with a doubling vector behind it, on top of the 5 GB the world already occupied, and then `BuildCheckpoint` would have wanted its own 12.2 GB in the same process. That is the "cannot be COMPARED on a 16 GB machine" this row carried as a blocker from 16.08 onward, and it is now a number rather than a note.

`Tools/Atlas` does not drive this yet: it was measured with a two-half probe. Making it a CTest entry is not proposed — twelve gigabytes of peak and thirteen minutes of generation is not something to put on eight CI legs.


- **(a)** `Tools/run_gates.sh linux-clang-debug` prints `GATES-DONE 0 failing
  (of 17)`: the eleven it ran before 16.01 plus `Run.Golden`, `Replay.Played`,
  `Replay.Walked`, `Replay.Lived`, `Run.Gate` and `Run.Gate.Lived`. Seventeen
  and not the sixteen this section first said: `Run.Golden` was added on top of
  the planning's five, because the corpus is the instrument the rest of the
  phase is measured by and a gate list that omits it measures nothing about it.
  `Tools/run_gates.sh linux-clang-debug --self-test` prints `SELF-TEST OK`.
- **(b)** Not one frozen digest moved.
  `git diff 867a129..HEAD -- Tests/ Source/ Tools/ Docs/ROADMAP.md | grep -E '^-.*\b[0-9a-f]{16}\b'`
  prints nothing. Checked by diff, not asserted by eye.
- **(c)** `ctest --preset linux-clang-debug` and `ctest --preset linux-gcc-release`
  each report 100% passed, and `ctest -R '^Kernel\.(Purity|WorldWiring|UiFence)$'`
  is green — no kernel module includes `<fstream>` or `<filesystem>`, and no
  `PURITY-ALLOW` exemption was added to reach this gate.
- **(d)** `ctest -R '^Run\.SaveContinue$'` passes over at least 18 cells, each
  asserting state, log and life digests equal between "saved at N, adopted, run
  to M" and "run straight to M". The test prints the cell count and every digest.
- **(e)** THE CONTROL FIRES. `ctest -R '^Run\.SaveContinue\.Control$'` passes,
  where passing means every `Stream=true` cell DIVERGES with the RUN section
  withheld and every `Stream=false` cell still agrees, the 128 Play+Stream cell
  reproducing `6d4b82134edfcbf6` against `02c94cdaf3367b43`.
- **(f)** `ctest -R '^Run\.SaveDeath$'` passes and prints the tick of the death
  and of the second `TakenUp`; it fails, loudly, if no death occurred.
- **(g)** `Tools/Atlas --savefuzz <stream> --points 64 --seed 1` reports
  `0 mismatches` on each of the three streams in `Tests/Run/Streams/`; the same
  command with `--withhold-run` reports a non-zero count and names the first
  mismatching day, and with `--corrupt-byte` reports a section-digest refusal
  rather than a load.
- **(h)** `ctest -R '^Run\.AdoptCostsNoGeneration$'` passes: a 256 checkpoint
  adopted into a CONSTRUCTED-only `Run::Aelvor` reaches the saved digest, is
  playable (`Day()` advances, `TakeUp` returns a person, `LookAt` changes
  `Watching()`), and calls `PreHistory::Generate` zero times, proven by a call
  counter and never by a stopwatch (ADR-0109). Milliseconds are printed and
  nothing asserts on them.
- **(i)** Every refusal names itself and leaves the target bit-identical.
  `ctest -R '^Snapshot\.AllOrNothing$|^Snapshot\.SixCausesSixAnswers$|^Save\.WrongWorldIsRefused$|^Save\.MigrationChain$'`
  passes; `Snapshot.AllOrNothing` prints the target's digest before and after
  every refusal and they are equal; and running it with 16.03's validate pass
  disabled makes at least one line read CLOBBERED.
- **(j)** `ctest -R '^Golden\.V3RoundTrips$|^Save\.CorpusMigrates$|^Migration\.ForgeReproducesTheRealV3Golden$'`
  passes on `linux-clang-debug`, `linux-gcc-release` AND on the existing Windows
  MSVC leg of `kernel-ci.yml` (`ctest --preset windows-msvc-debug -E Shuffled`)
  and the macOS leg. That leg exists; nothing in this planning has ever run
  there, and the corpus is the first thing that makes the cross-compiler claim a
  measurement rather than an argument from `static_assert`.
- **(k)** `ctest -R '^Save\.AtomicAndComplete$|^Atlas\.SaveThenLoadFromDisk$'`
  passes: Atlas saves, a second PROCESS loads and runs ten days to the
  one-process digest; a write into a directory too small for the image reports
  `DiskFull` with no file at the final path, and the previous checkpoint there
  still reads and still adopts to its recorded digest.
- **(l)** `ctest -R '^Save\.ProvenanceReplays$'` passes: the STREAM section
  replays into a world built ONLY from the container's HOST section and reaches
  the checkpoint's state, log and life digests with `Wrong = 0`.
- **(m)** `ctest -R '^Save\.ContainerRoundTrip$|^Save\.SectionTableIsHonest$|^Save\.UnknownRequiredFlagIsRefused$'`
  passes: STATE `memcmp`s to a bare `SaveSnapshot`, section lengths sum to the
  container length with delta 0, and the 180-offset resealed-flip sweep reports
  0 silent acceptances while the same sweep with section digests off reports at
  least 100. Both numbers printed.
- **(n)** `ctest -R '^Sim\.DigestParity$'` passes: identical `Hash64` old and
  new for every world in the 16.12 matrix, both moving together when one world
  advances a tick, 0 bytes allocated for the image.
- **(o)** No fake done. Every STATUS comment this phase touched says VALIDATED
  only where the code was built AND run here; 16.14 reads `UNVERIFIED (engine)`
  until the owner's machine produces its line; and 16.12's log finding — a
  divergence found, or a null result with the horizons and wirings it was
  searched over — is written into DECISIONS whichever way it came out.

### 16.14, the engine half: WRITTEN and PARSED 2026-09-24; the sitting is still the owner's

Found at the Phase 17 close by reading the tree: the row above asks for
`Vaelen.Save`, `Vaelen.Load` and a store over `IFileManager`, and none of the
three existed anywhere - `grep -rn 'Vaelen\.Save\|CheckpointStore' Source/VaelenGame`
printed nothing. Written here the way every engine-side file since 14.07 is
written, and parsed against `Tools/EngineShim`, which grew what the parse
needed: `FFileHelper::SaveArrayToFile` / `LoadFileToArray` (bytes, where the
shim had only strings), `FPaths::GetCleanFilename`, and a `HAL/FileManager.h`
carrying the six verbs the store calls, with the engine's defaults.

- `Source/VaelenGame/Private/VaelenCheckpointStore.{h,cpp}`: `Run::ICheckpointStore`
  over the engine's file manager, the twin of the stdio store and the same
  shape on purpose - `<name>.writing` in the same directory, moved into place
  whole (`IFileManager::Move` with Replace); a listing that reads the directory
  and reports the image trailer; a read that swaps in only a whole file.
- `UVaelenWorldSubsystem::Save / Load / Saves`, and `Vaelen.Save <name>`,
  `Vaelen.Load <name>`, `Vaelen.Saves`. Save builds the three-argument
  container (the tape travels, 16.11) and prints the four digests the way
  `Vaelen.Stream.Write` prints them, then the exact `VaelenAtlas --load-from`
  command that must come back to the same state - the options spelled out
  from what the host was given, because Atlas takes them on its command line
  and Adopt refuses a host that declares them differently. Load builds the
  host from the container's own HOST section, adopts into a FRESH Aelvor and
  never over a begun one, hands the tape back to the door, retakes the ground
  and the five views. Every refusal names its reason: the store's, the
  container's or `Adopt`'s.
- Three shim-test mutations, one per file, each caught: 16 of 16.

TWO THINGS THE WRITING FOUND, both fixed in the kernel with their tests, and
neither moving a digest:

1. **The trailer had three readers.** `StdioCheckpointStore::TrailerOf`,
   Atlas's `TrailerOf` and the corpus test's own, each eight bytes read its
   own way, and the engine store would have been a fourth - the number 17.03
   found reported wrong. `Run::ImageTrailer` (`Checkpoint.h`) is the one
   reader now; the store and Atlas call it, and `Run.Containers` keeps its own
   as the INDEPENDENT one and requires the two to agree on every file of the
   corpus. The test's comment had said "until something in production needs
   to"; now something does.
2. **`.writing` leftovers were listed as saves.** The stdio store's `List` said
   temporaries "are skipped by the same rule" as stray files, and
   `IsUsableCheckpointName` knew nothing of the suffix: a write interrupted
   between `fwrite` and `rename` left a file the next listing reported as a
   save of tick 0. `Run::WritingSuffix` is the interface's now and the rule
   refuses it, so both stores skip such a file and neither can be asked to
   write under that name. `Run.Store` has the names; `Run.StoreColdProcess`
   plants the leftover and requires it listed by nobody, with the control that
   the same half file under a plain name IS listed (container version 0) - so
   the skip is the rule's and not the bytes'.

STATUS of the engine files: `UNVERIFIED (engine)` - parsed, not built, not
run. What the sitting types and brings back is in `Docs/ENGINE_HANDOFF.md`;
`Run.Gate.Saved` is added the day a checkpoint written by the engine is
carried here, exactly as `Run.Gate.Lived` was added over the walk of
2026-09-21.

### Out of scope for Phase 16, and where it belongs

- **Log truncation.** All four plans measured the same thing — the log is 83.6%
  of the image at 256, 90.9% at 128, 93.5% at 64 and 90.6-95.6% of a 500-year
  world; it grows 49.2/151.0/285.5 kB per simulated year without bound; only the
  last simulated year is ever read by a running system, and that tail is 0.65%
  of the events at 128 and 0.80% at 256, a 10.4× / 5.9× image reduction. All four
  are also right that the evidence it can be dropped is TWO worlds run 400 day
  turns each with the log cleared, against five systems that demonstrably read
  `W.Log().All()` inside `Tick` — `ProductionSystem` (`Production.cpp:91`),
  `MarketSystem` (`Markets.cpp:138`), `DecaySystem` (`Decay.cpp:56`),
  `FactionSystem` (`Factions.cpp:284`), `RegardSystem` (`Regard.cpp:95`).
  Truncating also moves every frozen digest, because the log is inside the image
  the trailer hashes. **Phase 16 truncates nothing, compresses nothing, and
  builds no truncation machinery — not even switched off.** It records the
  numbers and the question. The SEARCH for a divergence, with the injected-event
  control that proves the search can see the log at all, is folded into 16.12's
  fuzzer as a reported measurement, not a shipped policy. The decision belongs to
  **Phase 20 STRESS TEST** (18 until the owner's decisions of 2026-09-24), which is where a 500-year AELVOR 256 — a 182 MB save
  that takes 52 s to generate — is exercised at all, and to a phase that OPENS
  with it rather than one that stumbles into it while shipping a save.
- **Severing `ComputeStateDigest` from the image trailer, and any project-wide
  re-freeze.** "adversary" 16.04 and "migration" 16.02 both proposed it, by
  different means. Nothing in this phase requires it once the container carries
  the new state, and doing it mid-phase destroys the only instrument that could
  catch this phase's own regressions: afterwards the eleven gates assert new
  numbers produced by the same changed code. If it is ever wanted, it belongs to
  a later phase that opens with it, and migration's version/flags substitution is
  the cheaper of the two forms.
- **A per-field layout digest** (defect 9). "determinism" 16.09 proposed deriving
  it "from `PlainData.h`'s existing traits"; `PlainDataTraits` carries exactly one
  member, `static constexpr bool NoPadding`, and there is no member enumeration
  anywhere to derive offsets or type tags from. A real fix needs a member-listing
  macro applied across ~55 component types and every map layer and the `Event`
  payload set. That is its own job and belongs with **Phase 21 MODDING**'s stable
  ids and APIs. Until then the hole stands and this phase says so: a same-size
  field reorder or retype is not caught by anything 16.08 adds.
- **Loading a save into a world generated differently.** Explicitly refused by
  16.10. The `DiplomacySystem` region-count cache is recorded as the thing that
  breaks first if that refusal is ever loosened.
- **A save browser, thumbnails, named slots, autosave UI.** `Phase 17 DEBUG
  TOOLS` for the inspector side, `Phase 22 POLISH` for the player-facing side.
  16.04's section table and manifest are what makes listing saves without
  generating a world possible; this phase stops there.
- **Compression.** If it comes, it comes as an optional section under 16.04's
  may-ignore flag rule, in a later phase.

### Open questions only the owner can answer

1. **Where do saves live on the Windows machine, and what are the verbs called?**
   16.14 assumes `Vaelen.Save <name>` / `Vaelen.Load <name>` under the project's
   saved directory. If the sitting should instead use a key like F9 (as
   `Vaelen.Stream.Write` does), say so before 16.07 fixes the store's naming.
2. **Does a save carry its recorded tape by default?** 16.11 says yes: four
   kilobytes against twenty-two megabytes, and without it a restored world cannot
   be audited or replayed. If saves are ever to be shared, that tape is a record
   of what somebody did, and that is the owner's call and not the code's.
3. **How many checkpoints in the ring, and is there an autosave?** 16.07 builds
   the ring; nothing decides N, and nothing decides whether the game writes one
   on its own. If it does, the cadence must be counted in DAY TURNS and never in
   wall clock (ADR-0109).
4. **Is a save ever to be loadable into a world generated differently?** Today
   the seed check forbids it, and that is the only thing making
   `DiplomacySystem`'s region-count cache safe. Answering "yes, one day" makes
   fixing that cache a Phase 17 task rather than a recorded note.
5. **What is an acceptable save size at the far end?** A 500-year AELVOR 256 is
   182 MB today and unbounded thereafter. Phase 16 ships that and calls it
   correct. If it is not acceptable, Phase 20 (the stress test) needs to open with the log question
   rather than inherit it.
6. **Does the MSVC leg get the corpus?** Clause (j) says yes, and the leg exists
   (`kernel-ci.yml`, `windows-2022`, `ctest --preset windows-msvc-debug -E Shuffled`).
   It adds a few seconds and it is the only cross-compiler witness the format
   will ever have. Confirm it should not be excluded.

### What the probes could NOT settle, and the risks that follow

- **A death across a save was never reached.** The longest horizon measured is 60
  day turns at the fullest wiring with the played person alive throughout. A
  death exercises `Release`, a fresh `TakeUp`, `NearDetail`'s give-back path and
  a recorded `TakenUp` — the machinery `Near_` feeds — and is the most likely
  place for a fourth piece of run state to be hiding. 16.12(c) asks for one and
  asserts its own precondition; if no workable seed reaches a death in a
  workable horizon, the task must SAY so in its STATUS line rather than let a
  gate that never met a death imply it did.
- **`Detail_` and `Dug_` could not be varied in isolation.** They are private and
  only `Begin()` writes them, so the argument for saving them is from the code
  (`Reside` reads `Detail_` at `:532` and `:566`) and from the never-`Begin()`-ed
  run where both read 0. Confirming needs a setter, which is a task and not a
  probe. This is why 16.05 copies them rather than deriving them.
- **Everything measured is gcc on Linux.** `sizeof(Event) == 112`, the
  `static_assert`s on padding, and `WorldGenConfig` being written as raw bytes
  through one `SerializeBytes` call are an ARGUMENT that MSVC and AppleClang
  agree, not a run. Clause (j) is the only thing that turns it into a
  measurement, which is why the corpus is small enough to live in git.
- **16.06's `Adopt` sets `Begun_` without `Begin()` running.** That is provably
  complete today — `Begin()`'s only non-world outputs are `Detail_`, `Dug_` and
  `Begun_` — and that completeness is a property of today's `Begin()`, not of the
  design. 16.05's single struct filled by both paths is the guard; if a later
  phase adds a line to `Begin()` that writes a member and not the struct, a
  restored world diverges silently again and 16.12's matrix is the only
  instrument that would catch it.
- **The two probes disagree by 27,565 bytes on the same wiring** (21,980,402
  against 22,007,967 at AELVOR 128, Play+Stream, 20 played days). The walks
  differed by a few hundred logged events. Same world, same conclusion, and
  neither number should be quoted as a constant.
- **The count of frozen digest literals is not a constant either.** The planners
  quoted 249 and 252; a bare `[0-9a-f]{16}` grep over `Tests/`, `Source/` and
  `Docs/ROADMAP.md` here returns 178. Clause (b) checks the DIFF, not a count, for
  that reason.
- **Fourteen tasks is above this project's range**, and 16.12 is the biggest of
  them. If the phase has to shed weight, 16.13 goes first (it is a performance
  task with a zero-change contract) and 16.09's forge second (the corpus alone
  still migrates, it just stops being a witness once the schema moves twice).
  16.01 through 16.06 are not sheddable: they are the save.

Next: 16.01, the goldens and the gate list, because both are one-way doors and
neither can be recovered once another task has landed.

## 23. Phase 17 - DEBUG TOOLS: task breakdown

Proposed by a four-angle judge panel on 2026-09-23 (causal graph / save inspector / what the log
weighs / the instruments themselves), scored by three judges on separate lenses. **The inspector
angle won unanimously**, and it won for one reason: it is the only angle that MEASURED the thing the
other three planned around.

### The measurement that decides the phase

The three checked-in goldens were parsed directly - by the proposing agent, then independently by two
judges, agreeing to the event:

| corpus | events with a cause | deepest chain |
|---|---|---|
| `full-32.snapshot` | **7 of 535 (1.31%)** | **one edge** |
| `full-16.snapshot` | 3 of 130 | one edge |
| `bare-16.snapshot` | 3 of 129 | one edge |

No cause points outside its own log. Brace-aware parsing of every `Publish` call site puts the
publishers that pass a cause at **27-30 of 132** - the panel's own figures were 27, 34 and "a
handful", and my count of 30 still leaves two sites my parser cannot read, which is itself the
argument for a census task rather than a grep.

**THE CAUSAL GRAPH IS 1.3% DENSE AND ONE EDGE DEEP.** Three of the four angles proposed building a
walker, an index, a subgraph and a renderer over it. Phase 14's deferral - "a why deeper than two
steps (Phase 17)" - turns out not to be a tooling debt at all: there is no third step to walk to.
Filling the cause edges is a DATA change across fifteen closed phases, it moves `EventLog::Digest`,
therefore the image, therefore `ComputeStateDigest`, therefore every frozen literal in this
repository. All three judges independently said the same thing: that work must not share a commit
with anything else, and it is not what opens this phase.

### Three defects the panel found in Phase 16's own work, all reproduced here

1. **`StdioCheckpointStore::List()` lists nothing in a cold process.** It enumerates `Written`, a
   private `std::vector<std::string>` filled only by `Write()` in the same process
   (`Tools/Store/StdioCheckpointStore.h:119-128, 192`). A host pointed at a directory full of saves
   lists none of them - which defeats exactly what this phase is for. `Run.Store` passes because it
   writes and lists in one process: an instrument blind to the one dimension that matters.
2. **The store reports a digest by POSITION.** `StdioCheckpointStore.h:143-147` calls
   `View.Find(SectionKind::State, Length)`, **discards the result**, and reports
   `View.Sections.front().Digest`. It is right today only because STATE happens to be section 0 -
   the ADR-0150 "safe by accident" pattern again - and it is the SECTION digest, not the image
   trailer that `ComputeStateDigest` returns and that every frozen digest in this repository is.
3. **There is no VAELENCP container anywhere in the tree.** `Tests/Run/Golden/` holds `.snapshot`
   IMAGES. Several proposals wrote gate clauses against container files that do not exist.

And one more, from the causal angle, verified by two judges: **`History.cpp:198-211` breaks
identically for a genuine root cause and for a link that is gone**, so a walk cannot say whether it
reached the beginning of the world or fell off the end of a log.

### The shape the panel agreed on

- **17.01 first, unconditionally: a real container corpus.** Three checked-in v2 VAELENCP containers
  with a README recording every header field, every section kind, length and digest, the state digest
  read from the image TRAILER, and the command that regenerates them. No such file exists and the
  format is about to move; every inspector clause downstream is written against nothing until it does.
- **An event-type name table**, grafted from the weight angle and endorsed by all three judges: 116
  `MakeEventType` declarations in kernel headers and `EventTypeName|NameOfEvent|TypeName(` returns
  nothing anywhere in `Source/`, `Tools/` or `Tests/`. Generated, checked in, with a CTest entry that
  re-runs the generator and diffs. Every census and every inspector is unreadable without it.
- **The store's three-part fix** with the control that runs the identical test against today's `List`
  and requires it to FAIL.
- **`WalkEnd` and the kept pre-fix arm**, grafted whole from the causal angle: a walk that says HOW it
  ended, and a test that points today's `CauseChain` at a missing-link log and a root log and requires
  the same wrong answer from both. The indistinguishability is the defect; a test that only shows the
  new function working cannot show it.
- **`VT_CHECK_ROUNDTRIP` and the two-arms-in-one-run control**, grafted from the discipline angle and
  called by one judge the single best control-design idea in the panel: the reconstructed
  default-vs-default `StartRules` assertion must FAIL under the witness macro and PASS under the plain
  one, in the same run, so the defect stays visible after the fix. That defect was committed in this
  very phase and is the reason the angle was commissioned.
- **Guard now, fix if asked**, for the `DiplomacySystem` region-count cache: assert that every route
  into a world still refuses a differently-generated one BY NAME, and make the test name the cache in
  its own failure text. That turns an unanswerable owner question into a test that fires the day the
  refusal is loosened.

### The breakdown

| Task | Deliverable | Test (with its control) | Why |
|---|---|---|---|
| 17.01 | **A real container corpus, before anything reads one.** Three checked-in VAELENCP v2 containers under `Tests/Run/Containers/` — a bare world, a played one with a STREAM section, and one saved through the two-argument form so it has THREE sections and no stream — each beside a README recording every header field, every section kind, offset, length and digest, the state digest read from the image TRAILER, and the exact `Tools/Atlas` command that regenerates it. | `Run.Containers` reads all three without generating a world and checks every recorded number against the file. CONTROL: regenerate each from its recorded command and require byte equality; and a container whose recorded section count is edited by one must be REFUSED, so the README is checked against the bytes rather than admired beside them. | There is no VAELENCP container anywhere in the tree — `Tests/Run/Golden/` holds `.snapshot` IMAGES, which is a different format. Every clause below is written against nothing until this exists, and the format is about to move. All three judges put it first. |
| 17.02 | **The event-type name table.** A generated, checked-in `Vaelen/Sim/EventTypeNames.h` mapping every `TypeHash` to its declared name, produced by `Tools/gen_event_names.py` over the 115 `MakeEventType` declarations in kernel headers (**115, not the 116 the plan said** — the 116th `MakeEventType` is the template's own definition in `Event.h`, which has no name to read), plus `NameOfEventType(Hash64) -> const char*` returning a stable `"?<hex>"` for an unknown hash. `constexpr` data, no allocation, no `<fstream>` in the kernel. | `Kernel.EventTypes` re-runs the generator and diffs against the checked-in file. CONTROL: stub the table so one module's types are missing and require every consumer to print `?<hex>` rather than crash or print an empty string; and a type renamed in a header must make the diff fail. | `grep -rn 'EventTypeName\|NameOfEvent\|TypeName(' Source/ Tools/ Tests/` returns **nothing**. An `Event` carries an FNV-1a hash of its type name and nothing anywhere can turn it back into a word, so every census, inspector and causal walk below prints numbers a person cannot read. Grafted from the "weight" angle; all three judges called it unconditional. |
| 17.03 | **The store reads a directory, and reports the digest it means.** `StdioCheckpointStore::List()` enumerates the DIRECTORY rather than the private `Written` vector; `StoreEntry::Digest` becomes the image trailer digest read through `View.Find(SectionKind::State, Length)`, whose result is used rather than discarded; and `StoreEntry` gains the section count so a caller can see the shape without opening the file again. | `Run.Store.ColdProcess`: one process writes three checkpoints, a SECOND process constructs a store over the same directory and must list all three with the right ticks and digests. CONTROL, and the judges singled it out: run the identical test against today's `List` and require it to FAIL, reporting zero entries — the defect stays visible after the fix. Second control: reorder the section table so STATE is not first and require the reported digest to be unchanged. | Two defects in 16.07, both mine. `List()` iterates `Written`, filled only by `Write()` in the same process (`StdioCheckpointStore.h:119-128, 192`), so a cold host pointed at a directory of saves lists none — which defeats exactly what this phase is for. And `:143-147` calls `Find(State)`, **discards the result**, and reports `Sections.front().Digest` by POSITION: right today only because STATE happens to be section 0, the ADR-0150 "safe by accident" pattern, and it is the section digest rather than the trailer every frozen digest in this repository is. `Run.Store` passes because it writes and lists in one process. |
| 17.04 | **A walk that says how it ended.** `WalkEnd {Root, NoSuchEvent, CauseMissing, CauseNotAnEvent, CauseNotBeforeEffect, DepthExhausted, BudgetExhausted}` and `CauseWalk(const EventLog&, PersistentId, std::vector<const Event*>&, WalkLimits{Depth, Nodes}) -> WalkEnd` in `Vaelen/Sim/Causality.h`. `History::CauseChain` stays, reimplemented as a wrapper that discards the end, so its **two** callers do not churn (`HistoryText.cpp:267` and `Atlas --why`; the plan said five). | `Sim.CauseWalk`: hand-built logs, one per `WalkEnd`, each asserting the end AND the partial chain. CONTROL, kept permanently: today's `CauseChain` pointed at the `CauseMissing` log and at the `Root` log must return the SAME thing — the indistinguishability is the defect, and a test that only shows the new function working cannot show it. | `History.cpp:198-211` `break`s identically when `Cause` is invalid (a genuine root) and when `FindEvent` returns `nullptr` (a link that is gone). Verified by two judges. A tool that walks backwards and stops cannot say whether it reached the beginning of the world or fell off the end of a log. Grafted whole from the "causal" angle, which the judges called the best-argued defect in the panel. |
| 17.05 | **The census, and it is allowed to conclude the phase is about something else.** `CauseCensus {Events, WithCause, RootCauses, Dangling, NotAnEvent, MaxDepth, MedianDepth, MaxFanOut}` over an `EventLog`, `TakeCauseCensus`, and `Tools/Atlas --causes` printing it per event type using 17.02's names. Run over the 17.01 corpus and over a fresh AELVOR 128, and the figures WRITTEN INTO THIS ROADMAP. | `Sim.Causality`: a planted log with a chain of depth 7, a fan-out of 5, one dangling cause and one `Cause` of `IdKind::Entity` must report exactly 7, 5, 1 and 1. CONTROL: the same log with every `Cause` cleared must report `MaxDepth 0, MaxFanOut 0` — if the depth survives the edges being removed it was never reading them. Second control: an empty log reports every field 0, not "no problems found". | The panel measured 7 causes in 535 events (1.31%) with a deepest chain of ONE EDGE, and three of four angles had planned a walker, an index and a renderer over that. A census that can be re-run is how this stays true rather than becoming folklore — and my own brace-aware count of the publishers that pass a cause (30) disagrees with the winning angle's (27) and another's (34), with two sites my parser still cannot read. |
| 17.06 | **The inspector.** `Tools/Atlas --inspect <container>`: header, every section with kind name, length, share and digest, the HOST wiring, the RUN state's shape, whether a STREAM section is present and how many records it holds — **without generating a world**. `--inspect-dir <dir>` lists a directory through `ICheckpointStore` with tick, size, container version and trailer digest. | `Atlas.Inspect` over all three 17.01 containers, pinning the printed lines. CONTROL: `--inspect` must refuse a `.snapshot` image with a message naming the format it found, and must refuse a container truncated at 4 KiB rather than printing a partial table as if it were whole. | ROADMAP's own words: "16.04's section table and manifest are what makes listing saves without generating a world possible; this phase stops there." `Atlas --save --sections` generates a world first and never opens a file, so nothing in the tree reads a container from disk except a test. |
| 17.07 | **A test harness that can see a vacuous assertion.** `VT_CHECK_ROUNDTRIP(Written, Read)` records a failure when the WRITTEN value is byte-equal to `T{}` before it compares anything, and `VT_CHECK_DIGEST_EQ(A, B)` refuses `0` and `EventLog::EmptyDigest` as operands. | `Harness.VacuityIsSeen`, with BOTH ARMS IN ONE RUN: the reconstructed default-vs-default `StartRules` assertion must FAIL under `VT_CHECK_ROUNDTRIP` and PASS under plain `VT_CHECK`, in the same test, so the defect stays visible after the fix. CONTROL: a genuine non-default round trip must pass under both. | This session committed exactly that defect — a `StartRules` round-trip comparing two default-constructed structs, which passed even though `ReadStreamSection` could have written nothing — and it was found by a reviewer, not by the suite. One judge called the two-arms-in-one-run shape the single best control-design idea in the panel. Grafted from the "discipline" angle. |
| 17.08 | **Guard now, fix if asked: the `DiplomacySystem` cache.** No change to the cache. Instead a test asserting that EVERY route into a world still refuses a differently-generated one BY NAME — `Adopt`'s seven `*Differs` results and `LoadSnapshot`'s `SeedMismatch` and `WorldShapeDiffers` — with the failure text naming `DiplomacySystem`'s region-count cache as the thing that breaks if a refusal is loosened. | `Run.RefusalsAreTheCachesSafety`: each route, each refusal, by name. CONTROL: delete one refusal in a scratch build and require the test to fail naming that route — a guard that cannot say WHICH door opened is not a guard. | ADR-0150 records that `DiplomacySystem` rebuilds its region graph only when the region COUNT changes and is safe "only by accident", because 16.10 refuses a differently-generated world. That safety is a consequence of checks elsewhere, so it should fail loudly the day somebody loosens one. Converts an unanswerable owner question into a test rather than waiting on the answer. |
| 17.09 | **The deep why — and the census said there is one, in the ledger.** *(Resolved 2026-09-24 by 17.05: depth 3 at AELVOR 128, so this row is CODE. But every cause is in the stock ledger and none in the human story, so the why it deepens explains goods and not people; section 23's 17.05 note has the table.)* `ExplainDepth` raised past two steps in `ExportWhyWithLife`, reading 17.04's walk so a chain that ends says how. **Conditional on 17.05**: if the census confirms a maximum depth of one edge, this task becomes a ROADMAP note recording that the Phase 14 deferral was a data debt and not a tooling debt, and the depth stays where it is. | `View.Chronicle` extended with a planted deep chain; the why must print every step and name its end. CONTROL: the same test over a REAL world must print what the census predicts — if the census says depth 1 and the why prints three steps, one of the two instruments is lying. | Phase 14 deferred "a why deeper than two steps" to Phase 17 (`Chronicle.h`, ROADMAP). The measurement says there may be nothing to walk to. Writing this row as conditional is the honest form: the work is either real or it is a note, and 17.05 decides which. |

### 17.01 AS BUILT, 2026-09-24

`Tests/Run/Containers/` holds three VAELENCP v2 containers, a README recording
every header field, every section row and the image trailer, and two ctest
entries. `Tools/Atlas --containers DIR` writes them and **reads its own output
back through `ReadCheckpoint` before recording a single figure**, refusing if
the trailer it finds is not `ComputeStateDigest`.

| file | sections | bytes | tick | log events | image trailer |
|---|---|---|---|---|---|
| `bare-16.container` | 3 | 77685 | 95040 | 129 | `d17d7fd9a6f09ea6` |
| `played-16.container` | **4**, with STREAM | 80862 | 95184 | 148 | `64d11b40b612581c` |
| `full-32.container` | 3, played but saved without its tape | 182719 | 95184 | 577 | `2ec516c4d275ab6f` |

`bare-16.container`'s trailer is the golden `bare-16.snapshot`'s state digest
and its STATE section is that file's exact size, 77478 bytes. The container
carries the image VERBATIM, and that is now checkable by `memcmp`.

**AND THE CORPUS COULD NOT HAVE A PLAYED CONTAINER AT ALL until something was
measured.** `Door::TakeUp` was offered nobody at 16, 24 or 32 tiles. Sweeping
the rules at ten years of pre-history: `WantBound 1` offers nobody under any
age window; `WantBound 0` offers person 1 at ages 0-10 and nobody at 12-120.
**Nobody in a ten-year world is twelve, and nobody in it is bound to anything** -
everyone alive was born inside it. So `StartRules{}`, a bound life aged 16 to
40, is offered nobody, which is also why `full-16.snapshot` next door was never
played. The two played containers carry `{0, 45, 0, 0}`: all four fields
non-default, which is 17.07's defect guarded a task early, by the corpus rather
than by a macro.

Two entries, making opposite claims:

- `Run.Containers` - **generates no world at all**; there is no `Aelvor` in the
  file. Five cases: the record against the bytes; the STREAM rules against the
  defaults *and then* against their values; every recorded field bent in turn
  with the comparison required to name it; edited bytes refused (section count
  3/5/0/64, a flipped payload byte, a truncation) with the untouched bytes
  still reading in the same run; and a `.snapshot` handed to `ReadCheckpoint`
  required to say `BadMagic`.
- `Atlas.ContainersRegenerate` - generates three worlds and requires byte
  equality with the checked-in files, because `Run.Containers` would go on
  passing on the day this build lost the ability to WRITE one.

**THREE DELIBERATE FAILURES, ALL OF WHICH FIRED** (ADR-0149). Flipping byte
40000 of `bare-16.container`: the regeneration entry says
`bare-16.container no longer regenerates`, and `Run.Containers` names the
refusal. Deleting one field's comparison from `FirstDisagreement`:
`PerturbationsAreSeen` says `bending log bytes was not seen at all`. The first
run of it also found a real defect in the recorder - a 256-byte `snprintf` had
sliced a table header in half at `|---|---|--` while the FILES were correct, so
only the record was truncated; the buffer is 640 now and the return value is
checked, because a README that agrees with nothing is the same class of defect
as a store that reports a digest by position.

Costs on this machine: `Run.Containers` 0.01 s, `Atlas.ContainersRegenerate`
0.17 s. The corpus is 341 kB.

### 17.02 AS BUILT, 2026-09-24

`Source/VaelenSim/Public/Vaelen/Sim/EventTypeNames.h` is generated by
`Tools/gen_event_names.py` from the **115** `MakeEventType` call sites across
nine modules - 115 distinct names, no duplicates, no hash collisions, all
checked by the generator before it writes a byte.

**THE COUNT IN THE PLAN WAS WRONG BY ONE AND IN MY OWN HANDWRITING.** `grep -c
MakeEventType` returns 116; one of them is the template's own definition in
`Event.h`, which has no name to read. The generator's regex is written to match
a string LITERAL and its self-test requires it NOT to match that definition, so
the off-by-one cannot come back.

**WHY GENERATED AND NOT CONSTEXPR.** A compile-time table built from the
`EventType<T>` constants needs every module's headers in one translation unit -
Colony, Military, Politics, Economy, Society, Population, Sim - and VaelenSim
may not know VaelenMilitary exists. The generated header knows hashes and
string literals and depends on nothing but `CoreTypes.h`, `Hash.h` and
`<cstdio>`, which purity allows.

`NameOfEventType(Hash64, char (&)[18])` is a binary search over a hash-sorted
table. **An unknown hash is answered with `?<16 hex digits>` in the CALLER's
buffer** - not an empty string, not a static, not a crash. A log written by a
build carrying a type this one lacks is a thing a save format exists to make
possible, and the three wrong answers are a crash, a blank row that looks like a
bug in the census, and a plausible name belonging to something else.

Four entries, and they make different claims:

- `Kernel.EventTypes` re-runs the generator and diffs. The ONLY thing that
  notices a type added, renamed or deleted.
- `Kernel.EventTypesSelfTest` runs the generator's own four controls, including
  that the regex does not match the template definition and that the empty
  string hashes to the FNV-1a offset basis - the one value the arithmetic
  cannot get right by accident.
- `Run.EventTypes` (five cases, 0.01 s) re-hashes **every one of the 115 names
  with the KERNEL's own `HashString`**, checks the table is strictly sorted,
  finds every row by its own hash, samples one real declaration from each of
  seven modules, and requires an unknown hash to answer `?<hex>` while a known
  one still answers its name **in the same run**.
- The last case pins that the lookup uses the caller's buffer and nothing else:
  two unknown hashes into two buffers must both still read, and a KNOWN hash
  must not touch the buffer at all.

**THE ROWS CARRY NO `// path:line` COMMENT, and that is a decision made after
seeing the alternative.** The first cut put the declaration site on every row;
clang-format then wanted to align a hundred and fifteen trailing comments into
one column whose position is set by the longest line in the block, so adding a
single long event name would reformat the entire table and the diff would stop
being readable. The site is one grep away - `grep -rn '"OreLifted"' Source/` -
and the header says so where a reader will look for it.

**FOUR DELIBERATE FAILURES, ALL OF WHICH FIRED.** Renaming `ArmyRetreated` to
`ArmyWithdrew` in `Battle.h`: the check reports `+ ArmyWithdrew` and
`- ArmyRetreated` by name, because a diff of a 115-row table is unreadable and
the answer is almost always one name. Adding a type: `116 declarations found`,
`+ ProbeOnlyForTheControl`. Hashing with a trailing NUL - the classic way to
build a table that is self-consistent, compiles, round-trips against itself and
agrees with the running world about nothing - makes the generated text differ
AND, when that header is actually built, makes `Run.EventTypes` report **129
failures**, every row of the table among them.

### 17.03 AS BUILT, 2026-09-24

Both defects fixed, and **making the test fail on purpose reversed which of
them matters.**

`List()` reads the DIRECTORY (`<filesystem>`, `error_code` overloads
throughout, never the throwing ones, because this tree builds `-fno-exceptions`),
sorted so two hosts agree on order, skipping anything `IsUsableCheckpointName`
refuses - which also skips a `.writing` temporary left by an interrupted write.
`StdioCheckpointStore` is no longer `final`, `Written` and `Remember` are
**deleted**, and `StoreEntry` gained `SectionCount` so a caller can see a save's
shape - above all whether it carries its own tape - without opening it twice.

**THE DIGEST WAS WRONG ALWAYS, NOT ONLY FOR AN UNUSUAL LAYOUT.** I wrote in the
plan, and repeated in 17.01's README, that `Sections.front().Digest` was "right
today because STATE happens to be section 0". Measured: on an ORDINARY
container the old code reports `e0614906cb8a5676` where `ComputeStateDigest`
returns `0f6fa26b35d09a70`. The section digest and the image trailer are
different numbers over the same bytes, on every container, whatever the order.
So position was the SECOND fault - ADR-0150's "safe by accident", which had not
started mattering yet - and the first was reporting a number no other
instrument in this repository means by a save's digest. A host comparing a
listed digest against a logged one was told two identical saves were different
worlds, and it was told that always. All three places that carried my wrong
account are corrected in the same commit.

**AND THE SECOND CONTROL FOUND SOMETHING ABOUT THE FORMAT.** The gate asks for
a container in which STATE is not first. Rotating the table ROWS is refused
`BadSectionTable` - correctly: `ReadCheckpoint` requires ascending offsets, no
overlap, and every payload byte claimed. A legal container with STATE second
therefore needs the PAYLOADS moved with the rows, which the test now does, then
recomputes the trailer. The result reads `Ok`, its first section is RUN, its
STATE bytes are `memcmp`-identical to the original's - and the fixed store
reports the same trailer while the pre-fix one reports RUN's section digest.

`Run.StoreColdProcess`, two cases, 0.10 s:

- a store that wrote NOTHING lists three containers another object wrote, with
  the right bytes, tick, container version, section count and trailer - the
  trailer checked against `ComputeStateDigest` over the world that was saved,
  never against another listing;
- **the pre-fix listing is kept**, as `AWrittenOnlyStore`, deriving from the
  real store so it differs from it in the defect and in nothing else. It lists
  ZERO of the same three files in the same run, and then lists the one file it
  writes itself - so the arm is about coldness and not about the class being
  broken outright.

**TWO DELIBERATE FAILURES AGAINST THE FIXED CODE, BOTH OF WHICH FIRED.**
Putting `Sections.front().Digest` back: `alpha: listed e0614906cb8a5676,
ComputeStateDigest 0f6fa26b35d09a70`. Making `List` return early before it reads
the directory: `a cold store listed 0 of 3`.

**AND THE CI FOUND TWO DEFECTS IN THE TESTS THEMSELVES, ON `4340938`, THAT
NO LINUX DEBUG BUILD COULD SEE.** Four of ten legs red.

The serious one: `Named(Cold.List(), "swapped")` - a pointer INTO a temporary
vector that dies at the end of the expression, in the second case of
`Run.StoreColdProcess`. The first case had bound the vector to a name; the
second copied the pattern wrong. gcc's allocator left the freed bytes in place
and the test passed on every Linux leg and on this machine; AppleClang read
`0000000000000000` and MSVC read `dddddddddddddddd`, its freed-memory fill. A
test that passes on one platform because of what its allocator happens to leave
behind is the exact shape of defect this phase keeps finding elsewhere, and this
one was mine and a day old. **AddressSanitizer sees it deterministically**:
`heap-use-after-free ... READ of size 8 ... Test_StoreColdProcess.cpp:360` on
the pre-fix file, and the fixed file runs clean under ASan, 49 checks. That
probe is now the local instrument for this class - `scratchpad/asan_*`, one
translation unit compiled `-fsanitize=address` against the debug libraries.

The other: gcc at `-O2` with `-Wnull-dereference` refuses `Bent[SectionCountAt]
= Count` on a copy of a non-empty vector, and `-Werror` made both gcc release
legs fail to BUILD `Test_Containers.cpp`. A debug build cannot see it because
the analysis only runs with optimisation. The index goes through a pointer
checked non-null now, and a gcc `RelWithDebInfo` tree matching the CI preset is
configured beside the debug one so the compile check can be run under the same
flags before a push rather than after.

Neither defect was in the store. Both were in the instruments that judge it,
and both were found by the only thing that runs the instruments on four
compilers - which is the argument for ten legs, made by ten legs.

### 17.04 AS BUILT, 2026-09-24

`Vaelen/Sim/Causality.h` declares `WalkEnd` and `CauseWalk`;
`History::CauseChain` stays, reimplemented as a wrapper that discards the end,
so its **two** callers do not churn - `HistoryText.cpp:267` and `Atlas --why`.
The plan said five; there are two.

**SIX ENDS, NOT SEVEN, AND THE SEVENTH WAS DROPPED ON PURPOSE.** The plan wrote
`WalkLimits{Depth, Nodes}` with a `BudgetExhausted` beside it. A backwards walk
is LINEAR - one node per step - so a node budget and a depth limit can never
disagree, and a state no input can reach is a state no test can reach either.
Two limits that always agree look thorough and measure one thing. There is also
no cycle to guard against: `CauseNotBeforeEffect` makes every step strictly
decrease the id, so the walk terminates whatever the data says.

The six: `Root`, `NoSuchEvent`, `CauseMissing`, `CauseNotAnEvent`,
`CauseNotBeforeEffect`, `DepthExhausted`. `History.cpp:198-211` reached four of
them through ONE `break` and the fifth by falling out of the loop condition.

**TWO ORDERING DECISIONS, AND EACH IS PINNED BY A CASE THAT CAN SEE IT.**

The kind check comes BEFORE the ordering check. `IdKind` is the high byte of
`PersistentId::Value`, so an Entity cause (kind 1) compares BELOW an Event
effect (kind 2) and sails past the ordering guard, while a Person cause (kind
23) compares above it and would be reported as an ordering fault. Both are the
same mistake. Swapping the two checks makes the Person case report
`CauseNotBeforeEffect`, and the test says so.

The link is resolved BEFORE the depth is checked - **and this row exists because
an experiment did not fail.** Moving the depth check ahead of the resolution was
meant to break the boundary case and did not: for a WHOLE chain the two orders
are identical, so the test was measuring nothing about the ordering. They differ
in exactly one place, when the budget runs out on the step that would have found
the link missing, and both facts are then true at once. THE DATA FAULT WINS:
`CauseMissing` says the log is broken, `DepthExhausted` says the caller asked
for less than there was, and a person shown the second when the first is true
goes and raises the limit and learns nothing. A case for it was added, and the
same experiment then reported `a cut on the limit must report the cut, not the
limit: DepthExhausted`.

That is the third time this session an experiment has told me about the
instrument rather than about the guard, and the third time the fix was to make
the instrument able to see.

Three entries in one file, `Sim.CauseWalk`, 0.00 s:

- eight cases, one per end plus both sides of `CauseNotAnEvent`, the depth
  boundary at exactly the chain's length, a depth of zero, and the cut-on-the-
  limit case above;
- **`TodaysChainCannotTellARootFromACut`, kept permanently**: the OLD function
  over a whole chain and a cut one must give the SAME answer - that
  indistinguishability IS the defect - while `CauseWalk` over the same two logs
  says `Root` and `CauseMissing`, in the same run;
- `TheWrapperStillAnswersItsTwoCallers`: six depths, the wrapper and the walk
  compared event by event, so 17.04 cannot have changed behaviour while
  claiming to add a return value.

The logs are hand-built. A real world's log is 98.7% roots, so five of the six
ends would never occur and the test would be a test of AELVOR's demography.

### 17.05 AS BUILT, 2026-09-24 — and the panel had measured the wrong worlds

`Vaelen/Sim/Causality.h` gained `CauseCensus` and `TakeCauseCensus`: one
forward pass for the depths - correct because a cause precedes its effect and
the log is in id order, so no recursion and no stack to blow on a chain a
million events long - and one sort for the fan-out. `Atlas --causes FILE`
adopts a container from its OWN HOST section, so the wiring cannot be spelled
wrongly on the command line, and prints the table per type through 17.02's
names; `--census` does the same over a generated world.

**Over the 17.01 corpus it reproduces the panel's figures by an independent
instrument**: 3 of 129, 3 of 148, 7 of 577 with a cause; deepest chain one
edge; fan-out one. `Atlas.Causes.{bare-16,played-16,full-32}` pin those lines
whole and refuse any `?<hex>` row.

**Over a fresh AELVOR 128 at 300+120 years, full wiring, 21 min 51 s:**

```
16,842,422 events, 5,211,672 with a cause (30.94%), 11,630,750 roots
deepest chain 3 edges, median depth 0, widest fan-out 11 (event 4193697)
0 dangling, 0 not an event, 0 not before their effect, 53 event types
```

Three ten-year worlds whose economy had barely started are what the panel
measured, and 1.31% and one edge were true of them. The plan's "98.7% roots"
was carried into `Causality.h` and two tests in my own hand; corrected in this
commit. **17.09 is code, not a note: there is a third step to walk to.**

**But the table per type says where the graph lives, and it is not where a
person would look.**

| type | events | with a cause |
|---|---|---|
| `StockAdded` | 2,636,125 | **98.8%** |
| `StockTaken` | 2,731,702 | **95.4%** |
| `DisasterStruck`, `RegionSettled`, `Condemned`, `Pardoned`, `ReligionFounded` | 3 – 207 | **100%** |
| `BondEntered` / `BondLeft` | 33 / 25 | 58% / 56% |
| `PriceChanged` | 1,784 | 11.8% |
| `PersonDied`, `PersonBorn`, `PersonMarried`, `RulerSeated`, `HeirNamed`, `FamilyFounded`, `MigrationWave`, `Named` | 116 – 2,692 | **0.0%, every one** |

5.2 million of the 5.21 million causes are the stock ledger. A deeper `why`
explains where goods came from; it explains no death, no birth and no reign.
The causal graph is dense in the ECONOMY and empty in the HUMAN STORY, and that
is the measurement 17.09 and any later "fill the Cause edge" task starts from -
the owner's question 4 is now a question about which publishers, not whether.

**Also measured, and nobody asked**: `PlayerActed` is 9,147,427 of 16.8 million
events - 54% of the log - in a world nobody played. That is the Lively wiring's
persons acting through the command surface, and it is the single largest thing
in every save. `HeardOf` is another 2.3 million. Phase 20's log question has
its first figure, and it is not the one Phase 16 expected.

`Sim.Causality`, four cases: the planted graph counted exactly (a chain of seven
edges, a fan-out of five, one dangling link, one Person cause, one cause after
its effect - eighteen events, and the parts must add up to the whole); the SAME
eighteen with every cause cleared reporting depth 0 and fan-out 0 while the
planted one still reports 7 in the same run; an empty log all zeros and not a
verdict; and the census agreeing with 17.04's walk, with which it shares no
code. **The first planting was wrong, not the code**: event 30's "dangling"
cause was 99, which FOLLOWS it, and both instruments called it
`NotBeforeEffect` - correctly, and in agreement. A dangling link must precede
and be absent.

### 17.06 AS BUILT, 2026-09-24

`Atlas --inspect FILE` describes a container from its bytes and from nothing
else: header, every section with kind, offset, length, share and section
digest, the image TRAILER named as "the state digest every other tool means",
the HOST wiring, the RUN state's shape, and the STREAM's record counts, header
and rules - **without constructing an Aelvor**, let alone generating or
adopting one. `ReadHostSection`, `ReadRunSection` and `ReadStreamSection` need
no world, and that is the whole claim: a 2 GB save is described in the time it
takes to read it. The roadmap's own words at the close of Phase 16 were "this
phase stops there"; nothing in the tree read a container from disk except a
test, until this.

`Atlas --inspect-dir DIR` lists a directory through the host-side store from a
process that wrote nothing - **17.03's second-process half**, and
`Atlas.InspectDir.ColdProcess` is two writer processes at seeds 1 and 2, then a
third that lists both with the trailers their writers printed, on the same line
as their names, so a listing with the names right and the digests by position
cannot pass. The first expectation said four sections; `--save-to` uses the
two-argument build and carries no tape, so three. The tool was right.

**AND THE FIRST RUN OVER THE CORPUS DIRECTORY FOUND SOMETHING.** `README.md`
was listed as a checkpoint: tick 0, version 0, a digest of sixteen zeros - a row
that looks like data and is not. The store is right to hand it back (it lists
what is there, and judging bytes is not its job); a browser is wrong to show it
as a save. `ContainerVersion` is 0 exactly when `ReadCheckpoint` refused and no
container this build writes has version 0, so the tool now prints
`| README.md | 7476 | - | not a container | - | - |` and counts
`3 checkpoint(s) and 1 other file(s)`.

Two refusals, as the gate asks, and both are about what is NOT printed:

- an IMAGE - the inner format, what `Tests/Run/Golden` holds - is refused with
  `BadMagic (it is a save IMAGE, the inner format, not a VAELENCP container
  around one)`, because a reader that only said BadMagic would leave a person
  wondering which of two magics they had;
- a container cut at 4 KiB, which has a readable header and a table that
  points past the end, is refused WHOLE: `Corrupt`, `4096 bytes on disk;
  section 0 is where it stopped describing them`, and not one line of the
  header or the table printed.

Seven entries: `Atlas.Inspect.{bare-16,played-16,full-32}` (header, trailer and
last line pinned whole, 0.01 s each), `Atlas.Inspect.RefusesAnImage`,
`Atlas.Inspect.RefusesATruncation` (the copy is cut by the one tool every leg
has and its size is checked before the inspector sees it),
`Atlas.InspectDir.ColdProcess` (0.24 s), and the directory judgement above is
exercised by the same driver.

**THREE DELIBERATE FAILURES, ALL OF WHICH FIRED.** Printing the header BEFORE
the refusal: `a refused file was described in part`. A pinned trailer bent by
one hex digit: `WANT_TRAILER not printed`. One byte of `second` flipped in the
listed directory: `1 checkpoint(s) and 1 other file(s)`, with `second` shown as
`not a container` rather than with a wrong digest.

### 17.07 AS BUILT, 2026-09-24

Two macros in `Tests/Harness/VaelenTest.h`, beside the eight that were there.

`VT_CHECK_ROUNDTRIP(Written, Read)` compares bytes - which is what a round trip
means for plain data - and **records a failure when the WRITTEN value is
byte-equal to `T{}` before it compares anything**, because a reader that wrote
nothing would then pass. The type must be trivially copyable and have unique
object representations; a type with padding or floating point is refused at
compile time, since byte equality would not be value equality and vacuity could
not be judged from the bytes. `Player::StartRules` - four `uint32` - qualifies.

`VT_CHECK_DIGEST_EQ(A, B)` refuses `0` (what an unset field holds) and
`EventLog::EmptyDigest` (what an EMPTY log reports) as operands before it
compares them. The harness sits below VaelenSim and cannot include
`EventBus.h`, so it carries the value as a literal, and
`Tests/Sim/Test_EventLog.cpp` holds the two together with a `static_assert`.

`Core.Harness` gains two cases, and the harness self-tests live in one file so
the gate clause names that one entry rather than the `Harness.VacuityIsSeen`
the plan wrote:

- **`VacuityIsSeen`, both arms in one run.** The assertion Phase 16 committed,
  reconstructed - two default-constructed `StartRules`, "written" and "read",
  compared - PASSES under `VT_CHECK` with one check and no failure: that is the
  defect, and it stays visible here. The same assertion FAILS under
  `VT_CHECK_ROUNDTRIP`, one check and one failure, in the same test. Then the
  control: a genuine round trip (`{0, 45, 0, 0}`, the corpus's own rules)
  passes under both, so the witness is not simply a macro that fails; and a
  round trip that LOST a field fails for the loss, which is reached only because
  the write was not vacuous.
- **`DigestsThatCompareNothingAreRefused`**: five checks, one pass and four
  refusals - two of which would have been GREEN under `VT_CHECK_EQ`, which is
  how nine of eighteen matrix cells once compared an empty life digest against
  itself.

**TWO DELIBERATE FAILURES, BOTH OF WHICH FIRED.** Disabling the vacuity check
in the witness: `the witness let the vacuous round trip through (0 failures)`.
Disabling the empty-log refusal: `Scratch.Failures` 3 against 4.

What is NOT done here, on purpose: rewriting existing tests to use the new
macros. The nine empty-against-itself cells of `Run.SaveContinue` are the open
review finding, and converting them is a change to what that matrix claims; it
gets its own commit with its own measurement rather than riding on the macro
that makes it visible.

### 17.08 AS BUILT, 2026-09-24 — and the first run found a door open

`Run.RefusalsAreTheCachesSafety`, three cases, 0.74 s. No change to the cache,
as the row said: guard now, fix if asked.

**THE PREMISE, MEASURED RATHER THAN QUOTED.** Six 32-tile worlds at seeds 1 to
6 have **12, 13, 12, 13, 13 and 10 regions** and differ pairwise by state
digest: **four pairs share a region count and are different worlds.** Each such
pair is a stale graph that `DiplomacySystem`'s key - the region COUNT,
`Diplomacy.cpp:72` - cannot see. The danger ADR-0150 described is not
hypothetical at 32 tiles; it is two in three seeds.

**NINE DOORS SHUT, EACH NAMING THE CACHE IN ITS FAILURE TEXT.** `Adopt`'s
`WrongSeed` and seven `*Differs` - the seed listed beside the Options fields
because it is the OTHER way to get a different map with the same count - and
the kernel's `SeedMismatch` through `LoadSnapshot` on a BEGUN world, which is
the door a host would reach if it bypassed `Adopt`. The control first: the
matching world is accepted at both doors, so a test that refused everything
could not pass. Every refused host is checked to be still un-begun and
un-generated.

**THE TENTH DOOR IS OPEN.** Handed a 32-tile image, a begun 16-tile world of
the same seed answers `Ok` from `LoadSnapshot` - because `WorldMap::LayoutDigest`
folds layer names and element sizes and **no extents**. That is Phase 16's
defect 5, still pinned by `Golden.TheLayoutDigestCannotTellTwoMapSizesApart`;
16.08 named the six causes apart and did not put the map's size into the digest.
After the load the map is 32 wide and the Aelvor still declares 16 - ADR-0150's
chimera, measured: a walk recorded then names a world that does not exist. In
production the door is reached only through `Adopt`, which refuses the size by
the HOST section before `LoadSnapshot` sees a byte; the only other caller is
`Atlas --withhold-run`, a test tool.

**WHY IT IS NOT CLOSED HERE.** The layout digest is written INTO the image
(`Snapshot.cpp:435`), so folding the extents changes every image's bytes, every
trailer and every frozen state digest in the repository - gate clause (i). It
is a re-freeze like ADR-0131 and lands as its own commit or with the v4 bump.
So the third case, `TheTenthDoorIsOpenAndPinnedHere`, asserts the `Ok`, the
32-wide map, the 16 declaration and the image's region count, prints whether
the graph went stale across that load (this time the counts were 3 against 15,
so it would have been rebuilt - "this time" is the operative phrase), and
**fails the day the door closes**, so that whoever folds the extents finds this
file, the golden test and ADR-0150 together and rewrites all three in the
re-freeze commit. The same shape the golden test has had since 16.01.

The plan wrote "ten refusals"; nine are guarded and the tenth is pinned. Gate
clause (h) now says so.

**THE CONTROL THE GATE ASKS FOR, RUN.** Disabling the `YearsDiffers` refusal in
`Aelvor::Adopt` in a scratch build: `the YearsDiffers door is OPEN: Adopt
answered Ok where YearsDiffers was required - DiplomacySystem's region graph
(Diplomacy.cpp:72) is rebuilt only when the region COUNT changes, and this
refusal is one of the ten that keep a same-count different map out of it
(ADR-0150)`. Named door, named cache.

**Owner's question 4 is sharper again**: it was "should a save ever load into
a differently-generated world"; it is now "the kernel door already does, for
the same seed at a different size, and closing it costs a re-freeze - with
Phase 18's climate re-freeze coming, they should share the commit".

### 17.09 AS BUILT, 2026-09-24 — the why says how it ended

**The two-step limit was never in the kernel.** `History::Why` walked to 64 and
`ExportWhyWithLife` printed every step; the limit was `ChronicleView::WhyLines
= 2`, in the view leaf. So "the deep why" is three things, and none of them is
a deeper walk:

- **`History::Why` returns `WalkEnd`** (17.04's), through `CauseWalk`. Until
  now `Root`, `CauseMissing` and `DepthExhausted` were all an empty tail, and a
  person reading a why could not tell the beginning of the world from a hole in
  the record. `History::WhyEndText(WalkEnd)` is the ONE place the sentence for
  a non-root end lives - "" for `Root` and `NoSuchEvent`, a sentence each for
  the other four, all different - and both text exports print it:
  `ExportWhy` (kernel) and `ExportWhyWithLife` (player), the latter counting
  it as a line because it returns lines.
- **The view holds four lines, not two, and knows how its chain ended.**
  `WhyLines` 2 → 4, `WhyTextBytes` 512 → 768, and `WhyEnd` (the `WalkEnd` as a
  number, because a leaf may not include `Causality.h`) from the view's OWN
  walk to its own depth, so a chain longer than the view holds says
  `DepthExhausted` instead of trailing off. **Four and not eight, by two
  measurements:** the deepest chain 17.05 found anywhere is three edges, four
  lines; and the row says the leaf is 8 KiB - the first cut said eight lines
  and 2048 bytes, was 9552 bytes, and the `static_assert` refused it. Four
  lines at 192 bytes, the same per-line budget as the chronicle text (6144 for
  32), is 8144. A `WhyReserved` keeps the `LineView`s 8-aligned; the
  no-padding assert is what said so.
- **Over a real world the chronicle prints what the census predicts.**
  `View.Chronicle`: `the why is 2 line(s) deep on this world, ending at a
  root`. The played person's why is structurally "the thing, because of what
  they did", since a `PlayerActed` has no cause of its own (0.0% of 9.1
  million at AELVOR 128). The old assertion `WhyCount == WhyLines` was a
  coincidence of capacity and content, and two of them - in
  `AWalkIsTwoLinesAndItsOwnWhy` as well - now read `== 2` with `WhyEnd == 0`.

`Sim.HistoryText.WhySaysHowItEnded` plants chains into a small real world
through `EventBus::Publish` with a cause: a whole chain of four (`Root`, four
steps, no end sentence), the same chain walked with room for two
(`DepthExhausted`, two steps), and one caused by a PERSON (`CauseNotAnEvent`,
and the export ends with its sentence). `NoSuchEvent` with no steps.

**A cut chain cannot be planted in a world, and the test says so instead of
pretending.** The first version gave an event a cause one serial below the
planted root and expected `CauseMissing`; that serial was a real event, and
the case fell into an `else` branch and tested nothing - found when the
deliberate failure (`Why` reporting `Root` whatever the walk said) fired on
three checks and not four. A world's log has no holes: ids are monotonic and
nothing is ever removed, so "a cause that precedes and is absent" exists only
in a log that was truncated or compacted. The case now asserts that every
serial below the planted root exists; `CauseMissing` is walked over a
hand-built log in `Sim.CauseWalk`, and its sentence goes through the same tail
code the person-caused case exercises. And the six
sentences: two empty, four present and pairwise different - a renderer that
showed the same words for a cut and a limit would be the defect this task
removes, moved into the text.

**What the roadmap row asked, answered.** The condition was "if the census
confirms a maximum depth of one edge, this becomes a note". The census
confirmed three edges in the ledger and zero in the human story, so this is
code - and the code's honest shape is not a deeper walk but an END that is
named, because the chains a person will actually see are two long and the
question they raise is "is that all?", to which the answer is now `Root`.

### The Phase 17 gate

| clause | the command that decides it |
|---|---|
| (a) | `ctest -R '^Run\.Containers$'` — the three containers read without a world being generated, every recorded number checked against the bytes, and each regenerating byte-identically from its recorded command. |
| (b) | `ctest -R '^Kernel\.EventTypes$'` — the generator re-run and diffed; and `Tools/Atlas --causes` over the corpus prints type NAMES, not hashes. |
| (c) | `ctest -R '^Run\.StoreColdProcess$'` — a store that wrote nothing lists a directory somebody else filled, with the right ticks, digests and section counts; the pre-fix listing, kept in the same file, reports zero over the same three files in the same run. The second-**process** half is `Atlas.InspectDir.ColdProcess` (17.06): two writer processes, one cold reader through the store, both trailers on their names. |
| (d) | `ctest -R '^Sim\.CauseWalk$'` — seven ends, and the kept pre-fix arm showing today's `CauseChain` cannot tell a root from a missing link. |
| (e) | `ctest -R '^Sim\.Causality$'` — the planted census exact, and the cleared-edge arm reporting depth 0. The real figures are in this ROADMAP and dated. |
| (f) | `ctest -R '^Atlas\.Inspect'` — the three corpus containers with their header, trailer and last line pinned whole; an image refused BY NAME; a 4 KiB truncation refused whole and not described in part; and the cold directory listing. |
| (g) | `ctest -R '^Core\.Harness$'` — `VacuityIsSeen`: the same assertion failing under the witness macro and passing under the plain one, in one run; and `DigestsThatCompareNothingAreRefused`. The harness self-tests live in one file, so one entry. |
| (h) | `ctest -R '^Run\.RefusalsAreTheCachesSafety$'` — nine guarded doors, each refusal by name with the cache named in its failure text; the tenth (`WorldShapeDiffers` for a different SIZE) found OPEN at the kernel door and pinned as a kept arm that fails the day it closes, because closing it re-freezes every digest. |
| (i) | Not one frozen digest moved: `git diff <phase start>..HEAD -- Tests/ Source/ Tools/ Docs/ROADMAP.md \| grep -E '^-.*\b[0-9a-f]{16}\b'` prints nothing. **This is the clause the dropped tasks would have broken**, and it is why they were dropped. |
| (k) | `ctest -R '^Sim\.HistoryText$|^View\.Chronicle$'` — the why says how it ended: four planted chains (whole, cut, longer than allowed, caused by a person) each named by `History::Why` and each end's sentence printed by the text export; and over a real world the chronicle's why is what the census predicts — two lines, ending at a root. |
| (j) | `Tools/run_gates.sh linux-clang-debug` prints `GATES-DONE 0 failing`, and `Tools/verify_fast.sh` is clean. |

### The Phase 17 gate, read clause by clause on 2026-09-24

Nine tasks built in one session, 17.01 to 17.09, each with its controls run
and its deliberate failures fired. The gate is a different question, and it is
read the way Phase 16's was: the entry the clause NAMES against the entry that
EXISTS and what it printed.

| clause | state |
|---|---|
| (a) `Run.Containers` | **met** — three containers read with no world generated, every recorded number checked against the bytes; `Atlas.ContainersRegenerate` byte-identical |
| (b) `Kernel.EventTypes` | **met** — generator re-run and diffed on every leg; `Atlas --causes` prints names and refuses any `?<hex>` row |
| (c) `Run.StoreColdProcess` | **met** — a store that wrote nothing lists three; the pre-fix arm lists zero in the same run; the second **process** is `Atlas.InspectDir.ColdProcess` |
| (d) `Sim.CauseWalk` | **met** — six ends, both sides of the kind check, the cut-on-the-limit case, and today's `CauseChain` unable to tell a root from a cut |
| (e) `Sim.Causality` | **met** — the planted graph exact, the cleared-edge arm at 0, and the figures dated in this file: 30.94% and three edges at AELVOR 128, 1.31% and one edge in the corpus |
| (f) `Atlas.Inspect*` | **met** — three containers pinned whole, an image refused by name, a 4 KiB truncation refused whole, the cold directory listed |
| (g) `Core.Harness` | **met** — the vacuous round trip passing under `VT_CHECK` and failing under `VT_CHECK_ROUNDTRIP` in one run; four digest refusals |
| (h) `Run.RefusalsAreTheCachesSafety` | **met, with a finding** — nine doors guarded by name; the tenth found OPEN at the kernel door and pinned as a kept arm that fails the day it closes |
| (i) no frozen digest moved | **met** — `git diff 6ee00b6..HEAD -- Tests/ Source/ Tools/ Docs/ROADMAP.md \| grep -E '^-.*\b[0-9a-f]{16}\b'` prints **nothing**, over nine tasks. **AMENDED 2026-09-24 by the Phase 18 panel (section 25): that grep is BLIND to `0x…ull` literals — `\b` finds no word boundary before a suffix — and prints 0 over the ADR-0131 re-freeze itself, which removed 55. Re-measured with `grep -P '^-[^-].*0x[0-9a-fA-F]{16}(?![0-9a-fA-F])'`: 0 removed, 138 added over `6ee00b6..8c0a4e4`. The clause holds; the instrument did not, and 18.01 builds the one that can fail.** |
| (k) `Sim.HistoryText`, `View.Chronicle` | **met** — four ends named and worded; the real world's chronicle two lines deep, ending at a root |
| (j) `run_gates.sh linux-clang-debug` | **met** — `GATES-DONE 0 failing (of 17)` on `5032246`, 5122 s on a freshly configured `out/build/linux-clang-debug` (eighty-five minutes: the seventeen gates are the whole cost of this clause, and the reason it was read last); `verify_fast` clean at every commit |

Beside the gate: the CI is ten of ten green on `65b60d4` (run 274), which carries
17.01 to 17.04 and the fix for the two test defects the CI itself found. Run 276
on `5032246` — the same code as 17.05 to 17.09, plus this table — is nine of ten
green as the close is written, the clang-debug leg still testing; its result goes
into STATUS when it lands, and the close does not wait for a leg whose nine
siblings, and the local run of the same preset, have already answered.

What the phase leaves open, all named in the notes above: the kernel door of
defect 5 (a re-freeze, to share the commit with Phase 18's climate); the nine
empty-against-itself matrix cells that `VT_CHECK_DIGEST_EQ` now makes visible
(their own commit); 16.14 and every engine-side task, which are the owner's
machine; and the owner's six questions, two of them sharper than they were.

**Phase 17 is CLOSED on 2026-09-24, all eleven clauses met.** 16.14 stays outside
every gate, and reading the tree for the close found it is more than a sitting:
its ENGINE HALF — `Vaelen.Save`, `Vaelen.Load`, a store over `IFileManager` — was
never written, here or on the owner's machine (`grep -rn 'Vaelen\.Save\|CheckpointStore'
Source/VaelenGame` prints nothing). That half is written here and parsed against
`Tools/EngineShim`, like every engine-side file since 14.07, before the sitting is
asked for; `Docs/ENGINE_HANDOFF.md` says so now, which it did not.

### What is NOT in Phase 17, and why

- **Filling the `Cause` edge across the publish sites.** 27–30 of 132 publishers pass one; the rest create roots. Giving the others causes is correct work and it is a DATA change through fifteen closed phases that moves `EventLog::Digest`, the image, `ComputeStateDigest` and every frozen literal. All three judges said independently that it cannot share a commit with the corpus that is meant to pin the format. It needs a phase boundary or a dedicated commit whose only content is the re-freeze.
- **Log tiering and compaction.** There are **49 `Log().All()` call sites**, not the five one angle assumed, and a dozen scan the whole log every tick. It buys resident memory rather than save size, and it is the one task that could move all ~178 frozen digest literals without anyone intending it. It stays where DECISIONS put it; Phase 20, the stress test, opens with the log question rather than inheriting it.
- **A save browser, thumbnails, named slots, autosave UI.** `--inspect` is the inspector side and stops there; the player-facing side is Phase 22 POLISH, as Phase 16 already recorded.

### Still the owner's to answer, and now sharper

The 1.31% measurement changes question 4. Whether a save should ever load into a differently-generated
world was a question about `DiplomacySystem`'s cache; it is now also the question of whether the causal
edge is ever going to be filled in, because both are one-way doors through every frozen digest. They
should be answered together or not at all.

## 24. The owner's decisions of 2026-09-24: the climate, and a world one walks

Two decisions, in the owner's words, both taken while Phase 17 was open:

> « oui bah du coup le but c'est de faire de la 3D qu'on puisse ZQSD, enfin
> tout faire quoi, comme un jeu RP médiéval par exemple »

> « oui, froid chaud et tout doivent s'afficher »

They are recorded here the day they were said, because a decision that lives
in a conversation is a decision nobody can find.

### What exists, measured before writing this

- **Climate.** `WorldGen.h`: every tile has an ANNUAL MEAN `Temperature`
  (30 °C at the equator, −15 °C at the poles, ±2 ° of noise), a moisture, a
  sea distance, and a `Biome` classified from them. Nothing outside `WorldGen`
  reads the temperature layer afterwards. `SimClock` has seasons; only
  generation and the snapshot consume them. `Needs.h`: a person's only need is
  hunger (`HungerLine`, `HungerDamage`, `HungerPerson`). No warmth, no shelter,
  no fuel, no exposure, no cold death, no climate in the harvest.
- **Presentation.** A map: regions, biomes, altitude, head counts, settlements,
  roads, a person and a colony drawn from the view leaves, a camera moving
  region to region, a HUD of eight keys, at 100+ fps at 256 tiles. Rendered by
  the engine; not a world one stands in. No phase of the twenty named terrain
  in volume, characters, buildings in volume or animation.

### What was decided, and where it goes

- **Phase 18 CLIMATE & SEASONS**, kernel work, done here: a current
  temperature (tile × season), a warmth need beside hunger, a winter that
  weighs on stores and mortality, a harvest that depends on the climate, and
  the figures carried in the view leaves. It moves every frozen digest in the
  repository, so it lands with its own re-freeze, like ADR-0131. It is placed
  FIRST because a 3D world that displays the climate needs a climate to
  display, and because the stress test must measure the world we mean to ship.
- **Phase 19 WORLD IN 3D**, engine work, half here and half on the owner's
  machine: terrain in volume from `TileGrid` and `Hydrology`, buildings from
  Infrastructure, persons from Population as characters, the played person
  moved with ZQSD, a shoulder camera, the climate visible. The procedural-mesh
  and controller C++ is written here and parsed against `Tools/EngineShim`;
  meshes, materials, animation blueprints and SEEING IT are the owner's
  machine. **One session on that machine per task, not per phase**, under the
  standing rule of `ENGINE_HANDOFF.md`: report, do not repair the kernel.
- **Stress test, modding and polish become 20, 21 and 22.** Six references in
  this file and one in DECISIONS.md named the old numbers with the phase name
  beside them; all seven now name the new ones.

Neither phase is broken down here. Each opens the way every phase since 14 has:
a judge-panel plan, measured before a line is written, then the rows and the
gate in section style. Phase 17 finishes first.

## 25. Phase 18 - CLIMATE & SEASONS: task breakdown

Proposed by a four-angle panel on 2026-09-24 (physics-first / demography-and-economy-first / display-first / discipline-first), scored by three judges on separate lenses. **The physics angle won two lenses of three** — a current temperature that is a pure function of the mean layer, the row and the day, a region's year as a closed form, no new map layer, no new DisasterKind, no format bump, and a defect-5 door that closes at the reader with no byte moved — **and the discipline angle won the third by finding the one measurement that decides the phase.** Every proposal but one proved "no digest moved before the switch" with Phase 17's clause (i), `grep -E '^-.*\b[0-9a-f]{16}\b'`. Re-run here over the ADR-0131 re-freeze itself (`git diff be9df8d^ be9df8d -- Tests/ Source/ Tools/`), that grep prints **0** lines while the same diff holds **55** removed `0x…ull` literals: 391 of the tree's 414 sixteen-hex sites carry the `ull` suffix, which has no word boundary after the digits, so the instrument this phase would have rested on cannot see the thing it is meant to see and has never failed on purpose (ADR-0149). Phase 18 therefore opens with a classified literal census whose known answer is in git, lands the switch before the thing it switches, builds the climate in eight tasks that move nothing (proved by the census, not the grep), closes the tenth door for free, and flips in ONE commit whose footprint the census prints by class and kind — the ground digest, the fourteen generation digests and the eighty-three hash constants predicted UNMOVED by name. The owner's word is « froid chaud et tout doivent s'afficher »: the page says the weather at task 18.04, before a single person has been cold.

The panel ran 116 minutes over 8 agents (four proposers, three judges, one synthesis) at HEAD `5032246`.
The judges' scores, each on its own lens:


- Architecture, determinism and the digest discipline: physics 7, demography 3, display 5, discipline 6.5 — winner physics; 27 claims re-read, 6 false.
- The owner's intent and the game: physics 8, demography 7, display 6, discipline 7 — winner physics; 26 claims re-read, 11 false.
- Tests, controls and measurements (ADR-0149): discipline 8, physics 7, display 5, demography 4.5 — winner discipline; 31 claims re-read, 11 false.

Re-read here before this was written, at HEAD `c146c43`: the ADR-0131 commit `be9df8d` under Phase 17's clause (i) grep
prints **0** lines and under `grep -P '^-[^-].*0x[0-9a-fA-F]{16}(?![0-9a-fA-F])'` prints **55**; the same suffix-aware grep over
Phase 17 (`6ee00b6..8c0a4e4`) prints **0 removed and 138 added**, so clause (i)'s CONCLUSION stands - no frozen literal was
removed in nine tasks - while its INSTRUMENT could not have told. The gate read in section 23 is amended to say so. The tree
today holds 415 sixteen-hex sites (Tests 253, Source 148, Tools 14), 394 of them with the `ull` suffix; `Panel.cpp`'s
`Number()` takes a `uint64`; `RegionView` is hashed as `sizeof(RegionView)` bytes; `LifeView` carries four reserved words;
`GetOptions` refuses any HOST length but 24; the goldens' README says "never regenerated"; `DisasterState`'s static_assert
is `32 + 24 * MaxPending` - each of these checked against the file the panel cited.

### The measurement table (the judges' verified figures)


| figure | value, re-read at HEAD 5032246 | evidence |
|---|---|---|
| Phase 17's clause (i) grep over the ADR-0131 re-freeze | **0** lines; the same diff without `\b` shows **55** removed and **50** added `0x…` literals in **19** test files (commit message: 46 constants, 44 digests + 2 counts) | `git diff be9df8d^ be9df8d -- Tests/ Source/ Tools/ \| grep -E '^-.*\b[0-9a-f]{16}\b' \| wc -l` → 0; with `grep -Po '0x[0-9a-fA-F]{16}(?![0-9a-fA-F])'` → 55 / 50; Docs/ROADMAP.md:6332, :6353 |
| Sixteen-hex literal sites in the tree | **414** in 102 files: Tests 252, Source 148, Tools 14; suffixes 391 `ull` / 3 `ll` / 20 bare; CMake 43 tokens of 18 distinct values; README rows 19 (Containers) / 4 (Golden) / 10 (Streams) | `grep -rPo '0x[0-9a-fA-F]{16}(?![0-9a-fA-F])' Tests/ Source/ Tools/ \| wc -l`; per-tree loop; `grep -rPoh '(?<![0-9a-fA-Fx])[0-9a-f]{16}(?![0-9a-fA-F])' Tests/CMakeLists.txt Tests/Run/CMakeLists.txt Tests/Run/*.cmake` |
| Test corpus | 710 `VAELEN_TEST` cases, 8556 `VT_` assertion sites, 83 literal `add_test` entries; 212 CTest entries in the prebuilt tree | `grep -rho '^VAELEN_TEST(' Tests/ \| wc -l`; `grep -rhoE '\bVT_(CHECK\|REQUIRE)[A-Z_]*\(' Tests/ \| wc -l`; judges' `ctest -N` |
| SeasonalOffset exists, amplitude 4 + 16\|lat\|, +A season 1, −A season 3, 0 otherwise; called by nothing but six checks | true | Source/VaelenSim/Private/WorldGen.cpp:413-424; `grep -rn SeasonalOffset Source/ Tests/ Tools/` → WorldGen.h:136, WorldGen.cpp:413, Tests/Sim/Test_Climate.cpp:79-84 |
| The Temperature layer is an annual mean holding band (30 − 45\|lat\|), lapse (6.5/1000 units, sea clamped at 0) and ±2 noise; nothing outside WorldGen reads it | true | WorldGen.cpp:521 (Band), :525 (`MaxOf(..., Zero)`), :526 (Lapse), :529 (write); WorldGen.h:41, :93-96; `grep -rln Temperature Source/` → WorldGen.h, WorldGen.cpp only |
| LatitudeOfRow = (2y − (H−1))/(H−1), one Fix64 Div | true | WorldGen.cpp:388-397 |
| Closed forms, discrete 360-term sums (triangle wave exact at days 45/135/225/315) | pole row 0: 315 frost days, 5513 degree-days, 1 growing day; row 32 of 128 (mean 7.68, A 11.94): **65 / 137 / 221**; equator 0 / 0 / 360; grassland at \|lat\| 0.489 (mean 8): 59 / 111 / 225; tundra mean −2 at \|lat\| 0.7: 203 / 1752 / 97 | computed here from WorldGen.cpp:413-424 and :388-397; the continuous form agrees within 1 day / 0.1 degree-day (the physics angle's 64/152/220 was wrong on the cold sum) |
| AELVOR 128 region census with one year of pre-history | 99 regions, 832 living, 0.39 s; centroid winters under −5/−15/−25 °: **36 / 8 / 0** regions; biomes Tundra 20, Boreal 23, ColdSteppe 4, Temperate 15, Grassland 12, Scrub 11, Tropical 3, Savanna 2, Desert 9 → 47 cold-biome regions; no centroid beyond \|lat\| 0.717 | ran `gdbg/Tools/Atlas/VaelenAtlas --size 128 --prehistory 1 --years 1 --no-tiles --out <scratch>/p18-synth-gen128.json`, python over `regions[].tile / frame.width` |
| Baseline the phase must keep alive | 36374 living, 65 regions peopled, 6459 land tiles at 128/420 | Docs/DECISIONS.md:7078, :7248 |
| PersonNeeds {Food 200, Health 200, Rest 200, Hungry 0, uint32 Reserved 0}, static_assert 8; DailyRegion is a rule "because a component field joins the state digest of every world that declares the module" | true | Source/VaelenPopulation/Public/Vaelen/Population/Needs.h:36-44, :66-75; DeathCause {Natural, Famine, Starvation, Plague} :103-109 |
| NeedSystem judges only regions carrying RegionDetail, reads blows off the log, frail ×1.3, one death path with Cause and CauseEvent; newcomers start whole | true | Source/VaelenPopulation/Private/Needs.cpp:55-63, :69-87, :123-130, :188-190, :195, :228-241; ShareOfDay :393-405; ColonyDaySystem :407-438 |
| A fifth DisasterKind resizes DisasterState (static_assert 32 + 24·MaxPending), RegionHazard::Risk and both rule arrays, and the registry digest folds Size/Alignment | true | Source/VaelenSim/Public/Vaelen/Sim/Disasters.h:38-45, :69, :89-92, :107, :112; Source/VaelenSim/Private/ComponentType.cpp:65-74; omen loop Disasters.cpp:354-362; Kill :59-84, coarse only :279-281 |
| The image header folds Types+Map layout; the state digest hashes the header; WorldMap::LayoutDigest folds names and element sizes and no extents; the load Resets a begun map to the image's grid after `Ar.Fail()`, and :253 answers Truncated when the archive failed | true | Source/VaelenSim/Private/Snapshot.cpp:435-437, :253, :565-569, :590-606, :657-684; Source/VaelenSim/Private/WorldMap.cpp:29-38, :111-113; Archive.h:122; WorldMap.h:98 `IsReady()` |
| The goldens are never regenerated; V3RoundTrips pins VERSION == 3, the README digest, and a byte-identical re-save into a BEGUN world; Test_WorldMap static_asserts VERSION == 3 | true | Tests/Run/Golden/README.md:3-9, :18-21; Tests/Run/Test_Golden.cpp:68-82, :90-91, :100-118, :122-142; Tests/Sim/Test_WorldMap.cpp:18 |
| The HOST section is four one-byte flags after Size/PreHistory/Years/Seed, refused unless exactly 24 bytes; each flag refused by name; its length 24 and digest are FROZEN three times in C++ and three in the README | true | Source/VaelenRun/Private/Checkpoint.cpp:155-186 (:173); Aelvor.cpp:853-870, :928-946; Tests/Run/Test_Containers.cpp:86, :101, :116; Tests/Run/Containers/README.md:61, :73, :86 |
| Options and the Stream precedent; optional types declared after Polity; PreHistory's six types declared BEFORE the fifteen wiring types; the wiring guard names optional entries one by one | true | Source/VaelenRun/Public/Vaelen/Run/Aelvor.h:73-92; Aelvor.cpp:55, :62-99, :131-133; Tools/check_world_wiring.py:34-37, :62-95 |
| View leaves: RegionView one Reserved, hashed as sizeof(RegionView) bytes; WorldView.Reserved; LifeView FOUR reserved words; TileView 8 bytes with no spare byte; the panel digest is HashBytes over the TEXT only; Number() is unsigned; the HUD draws Lines and composes nothing | true | Source/VaelenView/Public/Vaelen/View/Frame.h:49, :59-60, :71, :85; Frame.cpp:161-174; Life.h:86, :100-101, :119, :122-127; Land.h:22, :68-76; Panel.h:50-63, :108-111; Panel.cpp:85-90, :398, :503-516; Source/VaelenUI/Public/VaelenHUD.h:4-7 |
| The harvest: drought Blow scan, Kept = 1000 − cut, coarse and Reap branches, Lose through MoveStock with the blow as cause, ration written, timber burnt at People/10, cloth worn at People/25; the three-century starvation recorded | true | Source/VaelenEconomy/Private/Production.cpp:89-112, :260, :271-273, :289-293, :344-348, :379-389, :403-404, :419-421; Production.h:67-70, :91, :94; Economy links Population (Source/VaelenEconomy/CMakeLists.txt:30) |
| Coarse demography is capacity-driven (growth 25‰ × room, decline 300‰ of excess); capacity per tile by biome | true | Source/VaelenSim/Public/Vaelen/Sim/Population.h:120-137; Population.cpp:145, :343-369 |
| LOD periods {1, 4, 24, 720, 8640}; a system's stream is re-derived per RunTick from (seed, name hash, tick); ties by name hash; Season = Month/3 is a pure function of the tick; <chrono>/<ctime> banned in the kernel | true | Source/VaelenSim/Public/Vaelen/Sim/System.h:37-44, :80, :143; Scheduler.cpp:92-108, :228; SimClock.h:35, :77-92, :104; Tools/check_kernel_purity.py:24-34, :118-124, :158-168 |
| Shelter, fuel, cloth: no dwelling kind exists (Work = Granary, Mill, Smithy, Wall; FamilyInfo has none); a SettlementInfo stands per region; timber and cloth are stocks | true | Source/VaelenInfrastructure/Public/Vaelen/Infrastructure/Buildings.h:44-51; Families.h:35-46; Source/VaelenEconomy/Public/Vaelen/Economy/Trade.h:57-68; Stocks.h:39-49, :73-77 |
| The played person pays the year AND the day: no DailyRegion is set by VaelenRun; Work hungers 12 / tires 15, Rest 40, Eat 60 | true | `grep -rn DailyRegion Source/VaelenRun/` → nothing; Source/VaelenPlayer/Private/Doings.cpp:157-168; Doings.h:52-56; Hours.h:83 (SimLod::Aggregate) |
| Recorded streams: FOUR files; the 256 month (09-16) and the 128 lived walk (09-21) came off the engine; the 128 walk was written by `--walk`; StreamHeader carries no Options, Atlas flags are "told, not read" | true | `ls Tests/Run/Streams/`; Tests/Run/Streams/README.md:9-24, :69-71; Source/VaelenPlayer/Public/Vaelen/Player/Stream.h:110-118; Tools/Atlas/Main.cpp:556-560; Tests/Run/CMakeLists.txt:357-361 |
| Frozen pins the flip will move: Atlas.Frozen128 frame/ground, PanelFrozen row, the three replay lines, Test_Panel, Test_ViewGate, Test_Aelvor, Test_Needs, Test_Production, the 17 gates of run_gates.sh | true | Tests/CMakeLists.txt:105-108, :132-136; Tests/Run/CMakeLists.txt:66, :180, :242; Tests/View/Test_Panel.cpp:35-36; Test_ViewGate.cpp:62-63; Tests/Run/Test_Aelvor.cpp:34-35; Tests/Population/Test_Needs.cpp:30-31; Tests/Economy/Test_Production.cpp:40-41; Tools/run_gates.sh:41-44, :52-61 |
| Generation-stage digests that must NOT move | Test_Climate.cpp:22-24 (temperature/moisture/biome at 256) and the WorldGen/WorldPipeline/Hydrology/Regions/Deposits suites, 14 sites | Tests/Sim/Test_Climate.cpp:20-25; judges' per-file `grep -rPc` |
| The tenth door is open at the kernel and reachable only by a direct LoadSnapshot; its test says it closes "as its own commit or with the v4 bump" | true | Tests/Run/Test_RefusalsAreTheCachesSafety.cpp:193-260 (:205-209) |
| Tools/Atlas mentions no climate; `--panel` prints Lines and the panel digest; the checker validates four tile columns and `--expect frame=/ground=` | true | `grep -ni climate Tools/Atlas/Main.cpp` → nothing; Main.cpp:3171-3184; Tools/check_atlas_output.py:41-59, :370-380 |

### The shape the panel agreed on

- **18.01 first, unconditionally: the instrument, with its known answer in git** (discipline angle, grafted by all three judges). `Tools/frozen_census.py` classifies every sixteen-hex site (WORLD by kind — state, log, frame, life, panel, section, trailer — GEN, HASH, SEED, SYNTHETIC, RECORD) from an explicit table named one by one, diffs two revisions by class, and its self-test must report 55 removed / 50 added tokens in 19 test files over `be9df8d` and 0 over HEAD..HEAD. It REPLACES Phase 17's clause (i) grep in every clause of this gate, because that grep prints 0 over the commit that moved 46 constants.
- **The switch exists before the thing it switches** (discipline angle): `Options::Climate = false`, a fifth HOST byte with a 24/25-byte reading rule, `AdoptResult::ClimateDiffers`, `--climate` in Atlas — its own small counted commit, because the 24-byte HOST length and digest are frozen at Test_Containers.cpp:86/:101/:116 (the discipline angle's own 'WORLD 0' claim for this step was false).
- **The current temperature is a FUNCTION, the year a closed form** (physics angle, unanimous on Q1): `TemperatureOn(Mean, Latitude, DayOfYear)` = the mean layer + a triangle wave equal to `SeasonalOffset` at the four season midpoints; `ShapeYear` gives frost days, cold sum and growing days per region as arithmetic series, O(regions) a year, one Fix64 Div each; `YearVariation` is a `Noise::LatticeHash` of (seed, year, region), not a draw. No layer: a layer's name would enter `WorldMap::LayoutDigest`, the header and every state digest before a consumer exists.
- **Display at task four** (display angle, judge 2's graft): the leaves and the page carry the figures gated on `ViewSources::HasClimate`, with a signed `Page::Tenths` writer (Panel's `Number()` is unsigned), a `RowKind::Weather` appended after `Digest`, a 4-byte-per-tile `ClimateView` for Phase 19, and the `LogVaelenClimate` line — so the owner's screenshot exists before any winter does.
- **Warmth is CHILL, in its own component, declared only in a climate world** (discipline angle over the physics angle's carve, decided robust > simple): `PersonWarmth {Chill, ColdYears, …}` keeps every pre-phase digest still by construction (ADR-0090 point 4 rejected writing later-phase state into a VALIDATED struct's reserved words), where a carved `PersonNeeds::Reserved` keeps them still only by promise. Zero means warm.
- **A winter has a calendar, not an omen** (physics angle, with the demography angle's two grafts): NOT a `DisasterKind` (a fifth kind resizes `DisasterState` in every world, option or not, and inserts a draw in the omen loop). One yearly `Economy::WinterSystem`: severity 0..3 from the closed form's cold sum, fuel taken from the timber stock through `Lose()` so the ledger closes, a grain cut `{50, 120, 250}‰` on the common and house stores with the winter as cause, coarse deaths per culture through the `Kill` helper made public, chill on detailed persons, and TWO sentences — 'a hard winter is coming to X' at the year's turn (the year is deterministic, so the forecast costs no draw) and 'a hard winter lay on X; N died of the cold'.
- **The harvest takes the growing season, and the pre-history is measured alive, not assumed** (physics angle): `Grow = min(1000, GrowingDays × 1000 / 180)` multiplies `Kept` at Production.cpp:260 so both branches take it; grassland at |lat| 0.489 has 225 growing days (full), tundra at mean −2 has 97 (539‰) — a difference the page shows as 'outlook'. `Run.Climate` pins AELVOR 128/300+120 with the climate at ≥ 90 % of 36374 and with the murderous-rules control that must empty the north.
- **The day** (physics angle + demography graft): the colony and the played person take the year's exposure in `ShareOfDay` steps on frost days, Work chills and Rest warms in `Doings.cpp`, so the number on the page moves between screenshots.
- **The tenth door closes at the reader, for free, before the re-freeze** (physics angle, corrected by judges 1 and 3): `WorldMap::Serialize` refuses a begun map of another grid by returning false WITHOUT `Ar.Fail()`, so Snapshot.cpp:253 answers `WorldShapeDiffers` by name; no digest folds anything new. Folding extents into the digest (a v4 bump) is an owner question, not a task.
- **ONE re-freeze commit, its footprint predicted and printed** (all three judges): the default flips, `WinterSystem` and `PersonWarmth` enter all four wirings at one position, every WORLD literal is re-frozen with counted values in the message (the be9df8d form), the containers regenerate by their recorded command, the goldens are untouched (loaded as `Climate = false`), the two engine-recorded months replay with `--no-climate`, and the census proves the ground digest, the 14 GEN digests and the 83 HASH constants unmoved by name.

### The re-freeze, as one paragraph

Three counted commits move literals and two of them move digests; nothing else in the phase moves either, and the instrument that says so is built first. (1) 18.01 lands Tools/frozen_census.py, classifying all 414 sixteen-hex sites (Tests 252, Source 148, Tools 14; 391 `ull`) plus 43 CMake tokens of 18 values and 33 README rows by class and kind, proven on be9df8d (55 removed / 50 added tokens in 19 test files; the `\b` regex reports 0 and is kept as the pre-fix arm) and on HEAD..HEAD = 0; it replaces Phase 17's clause (i) in every clause of this gate. (2) 18.02 lands the switch before the climate — Options::Climate = false, a fifth HOST byte with a 24/25-byte reading rule, ClimateDiffers, --climate — and regenerates the container BYTES: the census must print exactly WORLD 3 moved, all of kind SECTION (Test_Containers.cpp:86/:101/:116 and the README rows), and the three image trailers asserted unchanged by name; the old played-16.container is kept as host24-16.container. (3) 18.03-18.09 declare WarmthTypes and add WinterSystem only behind the option, named in check_world_wiring.py's OPTIONAL lists, fill view words only under ViewSources::HasClimate, pack RegionView's one Reserved word and LifeView's four, append RowKind::Weather after Digest, and close the tenth door at the reader without Ar.Fail(); each task ends with run_gates.sh at 0 failing of 17, full ctest green and a census diff of WORLD 0 / GEN 0 / HASH 0 — while each task's climate arm REQUIRES a digest to differ, so the instrument is seen moving; 18.07 pins the climate world behind the switch by its EventLog digest and counts, figures no later commit may move. (4) 18.10 is ONE commit in the be9df8d form: the default flips to true, WarmthTypes and WinterSystem enter all four wirings at one position and the OPTIONAL entries are removed, every WORLD literal is re-frozen with people at 128/420, cold deaths, hard winters, religions and bondage counted in the message, the containers regenerate by `VaelenAtlas --containers`, the goldens are NOT regenerated (OptionsOf sets Climate = false explicitly; no layer and no type enters their worlds, so Golden.V3RoundTrips is a clause, not a casualty), the two engine-recorded months and the Atlas-written walk replay with --no-climate and keep their pinned lines, a new stand-in stream pins the shipped world as Replay.Climate, and ADR-0154's prediction table — written BEFORE the run: file:line, old value, kind, why — is checked by the census after it, with the ground digest 0x8f7f4948f49b6e86, the 14 generation sites, the 83 hash sites and 18.07's log pins predicted UNMOVED by name and one gate re-run with the flag forced off on its old literal, so the diff is the climate and only the climate. Folding the map's extents into the layout digest does not share this commit and is the owner's question.

### The breakdown

| Task | Deliverable | Test (with its control) | Why |
|---|---|---|---|
| 18.01 | **The instrument, before anything moves: a classified census of every frozen literal, with the ADR-0131 re-freeze as its known answer.** `Tools/frozen_census.py` over Tests/, Source/, Tools/ (`0x[0-9a-fA-F]{16}(?![0-9a-fA-F])` in .cpp/.h/.py), Tests/CMakeLists.txt, Tests/Run/CMakeLists.txt, Tests/Run/*.cmake (bare `[0-9a-f]{16}`) and the three READMEs. Every site classified by an EXPLICIT table named one by one (the check_world_wiring.py rule, no widening pattern): WORLD sub-kinded state / log / frame / ground / life / panel / section / trailer / count, GEN (the 14 generation-stage sites: Test_WorldGen.cpp:22-24, Test_Climate.cpp:22-24, Test_WorldPipeline 3, Test_Hydrology 3, Test_Regions 1, Test_Deposits 1), HASH (Test_Hash 39, Test_Random 24, Test_Ids 6, Test_Noise 5, Test_FixedPoint 3, Test_Harness 4, Test_Assert 1, VaelenTest.h 1, Hash.h, Random.cpp, Noise, FixedPoint.h, EventBus.h, EventTypeNames.h 115, the salts, Atlas/Main.cpp splitmix, gen_event_names.py), SEED (0x000041454c564f52), SYNTHETIC (check_atlas_output.py), RECORD (README rows, VaelenViewActor.cpp:427). Modes: `--check` (an unclassified site exits 1 naming file:line; per-class totals printed), `--diff A B` (sites whose VALUE changed between `git show A:path` and `B:path`, file:line old → new, totals per class and kind), `--self-test`. CTest `Kernel.FrozenCensus` and `Kernel.FrozenCensusSelfTest` beside Kernel.WorldWiring (Tests/CMakeLists.txt:34-38). The census at the phase's start written into ROADMAP section 25. | `ctest -R '^Kernel\.FrozenCensus'`. Self-test, three arms in one run: (1) a temp tree with one planted `0x0123456789abcdefull` in a file the table does not name is REFUSED naming file:line; (2) `--diff be9df8d^ be9df8d` reports 55 removed / 50 added WORLD tokens in exactly 19 test files, GEN 0, HASH 0 — the diff's own measured figures (the commit MESSAGE's '44 digests' is a count of constants, which the diff cannot reproduce: 50 paired, 5 dropped, and the self-test says so); (3) `--diff HEAD HEAD` reports 0 in every class. CONTROL and how it fails: run arm (2) with Phase 17's `\b` regex substituted and require it to report 0 — the blind instrument shown blind, kept permanently as the pre-fix arm; strip Test_HistoryGate.cpp:28-31 from the table and `--check` must exit 1 naming those four sites; mark Test_Hash.cpp as WORLD and the self-test must refuse a table that classifies by file name alone (arm (2) would report HASH moved 0 while --check passes). | Measured here: `git diff be9df8d^ be9df8d -- Tests/ Source/ Tools/ ¦ grep -E '^-.*\b[0-9a-f]{16}\b' ¦ wc -l` → 0 over the commit that re-froze 46 constants, while the lookahead grep finds 55 removed and 50 added; 391 of the tree's 414 sites carry `ull` (histogram 20 bare / 3 ll / 391 ull). Docs/ROADMAP.md:6332 and :6353 rest Phase 17's clause (i) on that grep; three of four proposals rested this phase's clauses (g) and (i) on it. ADR-0149 (DECISIONS.md:10355+): an instrument is guilty until it has failed on purpose, and this one has a real known answer in git. The precedent for 'instrument first' is 16.01 and 17.01 (ROADMAP:5767). |
| 18.02 | **The switch that switches nothing yet: Options::Climate in the HOST section, refused by name, in its own counted commit.** `Run::Options::Climate = false` after Stream (Aelvor.h:73-92) with Stream's comment reused; `--climate` in Tools/Atlas ParseOptions beside `--stream` (Main.cpp:689-693), told not read like it; `PutOptions` writes a fifth flag byte (Checkpoint.cpp:165-168) and `GetOptions` (:171-176) accepts 24 bytes as Climate = false and 25 as written, refusing any other length; `AdoptResult::ClimateDiffers` beside StreamDiffers (Aelvor.cpp:928-946, named at :853-870). `ViewSources::HasClimate = false` (Take.h:70-101) and `Aelvor::Sources()` leaving it false (Aelvor.cpp:595-612). The container corpus regenerated by `VaelenAtlas --containers Tests/Run/Containers/` (HOST 24 → 25 bytes, every later offset +1, README rewritten by the tool); the OLD `played-16.container` kept byte for byte as `Tests/Run/Containers/host24-16.container` with its own README row — the first real older-format instance in the tree. | `ctest -R '^Run\.Checkpoint$¦^Run\.Containers$¦^Atlas\.ContainersRegenerate$'`. `Run.Checkpoint` gains `TheClimateIsInTheHostSection`: a container written with Climate = true adopted by a Climate = false host answers `ClimateDiffers` with the target's tick and digest equal before and after (VT_CHECK_DIGEST_EQ); `host24-16.container` adopted by a Climate = false host → Ok, by a Climate = true host → ClimateDiffers; a 26-byte HOST → NoHostSection. `Run.Containers` re-frozen for the three HOST rows (length 25, new digests) and EXTENDED: the three image trailers asserted EQUAL to their old literals by name (d17d7fd9a6f09ea6, 64d11b40b612581c, 2ec516c4d275ab6f) — bytes moved, no world did. CONTROL: a scratch build that writes the byte and does not read it (GetOptions ignoring At[24]) must answer Ok in the first case — ADR-0150's silent row reproduced on purpose; `frozen_census.py --diff <18.01> <18.02>` must print exactly WORLD 3 moved (all of kind SECTION, Test_Containers.cpp:86/:101/:116), RECORD 3+, trailer 0, state 0, log 0 — a diff reporting WORLD 0 did not read the file the corpus pins. | ADR-0150 (DECISIONS.md:10434+): a host option that changes the world and is not in the save is the defect; `Options::Stream` was invisible to every guard because it declares no component type. Climate WILL declare a type (18.05), so a mismatch would be refused as `LayoutDiffers` — a fault of the state rather than the world, safe by accident. `GetOptions` refuses any Size != 24 (Checkpoint.cpp:173), so a fifth byte without the 24-byte rule turns every existing container into NoHostSection. The HOST section's length and digest are frozen three times in C++ (Test_Containers.cpp:86, :101, :116) and three in the README (:61, :73, :86), which is why this is a counted commit of its own and not a zero-literal task, and why it lands before the climate rather than inside the largest commit of the phase. |
| 18.03 | **The current temperature is a function, and the region's year is a closed form.** `Vaelen/Sim/Climate.h` (VaelenSim; no layer, no state): `Fix64 DayOffset(Fix64 Latitude, uint32 DayOfYear, uint32 DaysPerYear)` — a triangle wave of amplitude 4 + 16¦lat¦ (WorldGen.cpp:415), equal to `SeasonalOffset` at days 45/135/225/315 (0, +A, 0, −A), linear between, integer-day breakpoints; `Fix64 TemperatureOn(Fix64 Mean, Fix64 Latitude, uint32 DayOfYear)`; `Fix64 TileTemperatureOn(const WorldMap&, const WorldLayers&, uint32 Tile, uint32 DayOfYear)` reading the mean layer and `LatitudeOfRow(Grid, Tile / Width)`; `struct YearShape {uint32 FrostDays, GrowingDays; Fix64 ColdSum, Coldest, Warmest}` from `ShapeYear(Mean, Latitude, const ClimateRules&)` as arithmetic series (days below a line = 180(c+1) clamped, c = (Line − Mean)/A; ColdSum the sum of daily deficits); `Fix64 YearVariation(uint64 Seed, uint64 Year, uint32 Region, Fix64 Amplitude)` via `Noise::LatticeHash` (WorldGen.cpp:480's precedent), ±3 °; `RegionYear(const World&, const WorldSetup&, uint32 Region, uint64 Year, const ClimateRules&)` at `RegionInfo::CentroidTile` (Regions.h:38) — the ONE function Production, Winter and the view all call; `ClimateRules {ColdLine 0, GrowLine 5, GrowFullDays 180, HardYearDegrees 3, SeverityDegreeDays {150, 600, 1500}}` (a RULE, no digest). `SeasonalOffset` stays and its comment says it is the four midpoint samples. ADR-0151. | `ctest -R '^Sim\.Climate$'` (suite exists). Cases: DayOffset(lat, 45 + 90·s) == SeasonalOffset(lat, s) exactly on the raw Fix64 for lat in {0, ½, −½, 1} and s in 0..3; consecutive days differ by exactly 2A/90 in magnitude; ShapeYear agrees with the 360-term daily sum within one day and one degree-day for twelve (mean, latitude) pairs, the sums PINNED as computed here: pole 315 frost / 5513 degree-days / 1 growing, row 32 of 128 (mean 7.68, A 11.94) 65 / 137 / 221, equator 0 / 0 / 360, tundra mean −2 at ¦lat¦ 0.7 203 / 1752 / 97, grassland mean 8 at ¦lat¦ 0.489 59 / 111 / 225; `TileTemperatureOn` over AELVOR 256 on day 315 is below 0 on every Ice and Tundra tile and never on a Tropical, Savanna or Desert tile; `YearVariation` reproduces itself, is bounded, and differs between at least two of ten years for region 1. CONTROL (ADR-0149): the 360-term sum with the day shifted by ONE must differ from the closed form by more than the tolerance at row 32 (the instrument sees a day); amplitude 0 must report 0 or 360 days and ColdSum 0 (a self-check that fails when A is not read); the frozen generation digests of Test_Climate.cpp:22-24 unchanged. Failing on purpose: flip the sign of the winter half of DayOffset → the day-315 equality fails. | `SeasonalOffset` exists (WorldGen.h:136, WorldGen.cpp:413-424) and nothing but Test_Climate.cpp:79-84 calls it; the mean layer already holds band, lapse and noise (WorldGen.cpp:521-529), so elevation is not an input. A layer would be 131072 bytes per season at 128 and 524288 at 256, serialised into every image (WorldMap.cpp:84-114), and its name would move `WorldMap::LayoutDigest` (:29-38) → the header (Snapshot.cpp:435) → every state digest (:657-684) before a consumer exists. The closed forms make the yearly systems O(regions) — one Fix64 Div per region (WorldGen.cpp:397) instead of 360 × tiles. The physics angle's hand figures were off on the cold sum (152 for 137) and its exact-equality pin would have reddened the instrument on its first run (judge 3), which is why the discrete sums are pinned and the closed form is held to a tolerance. |
| 18.04 | **The page says the weather, the leaves carry it, the Atlas prints it — gated, so nothing moves without a climate.** Frame.h: `WorldView.Reserved` → `uint32 Season` (0 = no climate, 1..4 spring..winter); `RegionView.Reserved` → `uint32 Climate` packed int8 Now ¦ int8 Coldest<<8 ¦ int8 Warmest<<16 ¦ (Outlook% ¦ Hard<<7)<<24 with `RegionClimateOf(const RegionView&)` unpacking — twelve 32-bit words still, the static_assert at :59-60 untouched, zero without a climate. Life.h: Reserved0 → `uint32 Season`, Reserved1 → `int32 Degrees` (tenths, the played region's centroid today), Reserved2 → `uint32 Chill`, Reserved3 → `uint32 Winter` (severity), sizes unchanged. NEW leaf `Vaelen/View/Climate.h`: `TileClimate {int8 Now, int8 Winter, int8 Summer, uint8 Flags}` (Frost = 1 when Now < 0, Growing = 2 when Now ≥ GrowLine; static_assert 4), `ClimateView {Tick, Year, Day, Season, Width, Height, Reserved[2], std::vector<TileClimate>}`, `TakeClimateView` in Take.h calling `TileTemperatureOn` per tile and COPYING, `MeasureClimateView → {Tiles, Frost, Growing, Coldest, Warmest, Bytes, Digest}`; `ViewSources::HasClimate` + `ClimateRules Climate` (the HasBondage pattern, Take.h:75); Probe_ViewLeaf.cpp includes Climate.h; `Tools/check_ui_fence.py` allows it. Panel.h: `RowKind::Weather` appended after `Digest`, before `Count` (Digest keeps ordinal 9); Panel.cpp: `Page::Signed(int64)` and `Page::Tenths(int32)` (sign, integer part, '.', one digit) beside the unsigned `Number()` (:85-90); the row written after Date only when `Life.Season != 0`: `winter day 5 of 90 -12.3 deg here chill 40 coldest -21 warmest 14 outlook 54% a hard winter is coming`; the Body row (:272-280) gains ` chill N` under the same guard. Tools/Atlas: `--climate` sets HasClimate; `LogVaelenClimate: AELVOR %u seed %012llx: day %u of year %u %s; coldest %d warmest %d; frost %u of %u tiles; hard winters %u, cold deaths %u; climate %016llx` (the MeasureClimateView digest; the winter counts 0 until 18.06) and a `climate` JSON object beside `frame`/`ground`; `check_atlas_output.py` gains `--expect climate=0x…`, a rule that a `--no-climate` document carries no `climate` object and a climate one carries a non-zero digest whose frost count equals the log line's, plus two `breaks()` self-test cases; `--panel` prints the row. VaelenHUD.h untouched. | `ctest -R '^View\.Climate$¦^View\.Frame$¦^View\.Life$¦^View\.Panel$¦^View\.Leaf$¦^Atlas\.OutputSelfTest$¦^Atlas\.PanelFrozen$'`. View.Climate (new): sizeof(TileClimate) == 4 and ClimateView's header padding-free; over AELVOR 128 with HasClimate on, day 315: every Ice/Tundra tile carries Frost and no Tropical/Savanna/Desert tile does, the Frost count equals the count of tiles with Sim's `TileTemperatureOn < 0` (two instruments), Coldest ≥ −70 (the int8 floor: −15 − 20 − 2 − 6.5 × MaxElevation/1000, asserted against the MEASURED MaxElevation), a take on day 135 and one on day 315 differ on every land tile off the middle rows, the leaf survives the world's destruction. View.Panel: a hand-built LifeView {Season 4, Day 274, Degrees −123, Chill 40} composes exactly the row above at Rows[1] with Kind == Weather and the Digest row still last; Tenths(−5) prints `-0.5`, Tenths(0) `0.0`, Tenths(1234) `123.4`, Signed(−21) `-21`; the page stays ≤ 4096 bytes. CONTROL, both arms in one run: WorldView, LifeView, MapView and PanelView taken with HasClimate = false have digests EQUAL to a take by the pre-phase code path under VT_CHECK_DIGEST_EQ (a zero refused), and the frozen pins hold — frame 0xabc5a5767c6cf9dd / ground 0x8f7f4948f49b6e86 (Test_Aelvor.cpp:34-35, Tests/CMakeLists.txt:107), panel 0x54787451e65766c1 / 0x703c838ca533a095 (Test_Panel.cpp:35-36), `Atlas.PanelFrozen`'s `digest 54787451e65766c1` (Tests/CMakeLists.txt:136), view gate 0x115c2ff70a5327c4 (Test_ViewGate.cpp:62); the checker's self-test refuses a climate object with a zero digest and a `--no-climate` document carrying one. Failing on purpose: write the Weather row when Season == 0 → both frozen pages and Atlas.PanelFrozen go red (the true control — the page digest is over the TEXT, Panel.cpp:398, so renumbering RowKind would not be one); print Tenths through the unsigned Number() → the `-0.5` case fails. | The owner's words are « froid chaud et tout doivent s'afficher » and the only screen is the page; the HUD draws `Lines()` and composes nothing (VaelenHUD.h:4-7), so the row is the whole engine-side change and it lands at task four, before any winter exists, as 14.02-14.06 built the page before anyone played it. `Number()` is unsigned (Panel.cpp:85-90) and a temperature is not — only the display angle read the writer. RegionView has one Reserved word hashed as `sizeof(RegionView)` bytes (Frame.h:49, Frame.cpp:170), so growing the struct — the display angle's 72-byte RegionView — moves the frame digest of every world before the switch; packing into the word costs nothing. TileView has no spare byte (Land.h:68-76) and MapView is not per-frame (Land.h:22), so the per-tile figure Phase 19 colours by is a 4-byte leaf taken once a day (64 KiB at 128, 256 KiB at 256) fed through the same per-instance custom-data path the biome uses (VaelenViewDrawer.cpp:88-90, :154, :220). LifeView has four reserved words (Life.h:86, :100-101, :119), not three. The Atlas line is the proof Phase 19's screenshot is checked against, as `LogVaelenPlay` is (Streams/README.md:9-24). |
| 18.05 | **Who is cold: the chill as a component declared only in a climate world, the cause, and the yearly judgement.** `Vaelen/Population/Warmth.h`: `PersonWarmth {uint8 Chill = 0; uint8 ColdYears = 0; uint8 Clad = 0 (named for cloth, unused); uint8 Reserved = 0; uint32 Reserved2 = 0}` (8 bytes, static_assert; CHILL, so zero means warm), `WarmthTypes::Declare(World&)` on person entities, declared in every wiring only when the climate is asked for, after Polity and before Colony (the position named in `check_world_wiring.py` OPTIONAL_DECLARES with its reason until the flip); `WarmthRules {ChillLine 100, ColdDamage 40, ChillRecovery 200}`; `ChillPerson / WarmPerson(World&, const PersonTypes&, const WarmthTypes&, uint32 Person, uint32 Amount)` beside FeedPerson/HungerPerson (Needs.h:184-195 pattern); `DeathCause::Cold = 4` (Needs.h:103-109) and `" of the cold"` in PersonHistory.cpp:88-105; `WinterPayload {Region, Severity, ColdSum, Deaths}` with `WinterForeseenEvent = MakeEventType<WinterPayload>("WinterForeseen")` and `WinterEvent = MakeEventType<WinterPayload>("Winter")` declared in Warmth.h (Population declares, Economy publishes, as Sim declares DisasterStruckEvent for everybody); `NeedSystem::ObserveWinter(WarmthTypes, WarmthRules)` after ObserveRation (Needs.h:123-134); in the per-person loop (Needs.cpp:182-240) after hunger and before plague: Chill > ChillLine → ColdYears++, Health −= Extra(ColdDamage + Below(deficit + 1)) through the frail lambda (:189-190), Cause = Cold, CauseEvent = the region's WinterEvent found the way Blows are (:69-87); else Chill −= ChillRecovery (floor 0), ColdYears = 0; newcomers get PersonWarmth{} where they get PersonNeeds{} (:123-130). `NeedStats` gains Cold, ColdDeaths. `Tools/gen_event_names.py` re-run (117 names). | `ctest -R '^Population\.Warmth$¦^Population\.Needs$¦^Kernel\.EventTypes$'` (new Tests/Population/Test_Warmth.cpp). Cases: a hand-built detailed region where three persons are chilled past the line and a WinterEvent is planted: every death carries `PersonPayload::Other == 4` and the winter's event id as Cause, the frail (age 3 and 70) take 40 + 30 % more, ReconcileRegion ran; a region with Chill above the line and no WinterEvent in the log dies with Cause 4 and an invalid CauseEvent (the cold is real even when unnamed); ChillPerson saturates at 255 and WarmPerson floors at 0, both returning what they moved; a NeedSystem never told ObserveWinter over the 128 cell still gives VAELEN_NEEDS_FROZEN_128 / ALIVE 1497 (Test_Needs.cpp:30-31) unchanged. CONTROL: the identical cursed run with ChillLine = 255 kills nobody and leaves every Health byte equal to the food-only run to the unit (ADR-0149 rule 2); a scratch build declaring WarmthTypes in a world NOT asked for the climate must move that world's state digest — the reason the type is optional, seen; `Kernel.EventTypes` run before regenerating the table must fail (the generator's own control, Tests/CMakeLists.txt:60-63). Failing on purpose: publish the death with Cause 3 → the cause assertion names Plague. | PersonNeeds is a Phase 04 VALIDATED 8-byte struct whose Reserved is hashed by the pool (Needs.h:36-44); ADR-0090 point 4 (DECISIONS.md:5360+) refused writing Phase 11 state into DepositInfo's reserved words because it 'makes the world-generation digest a function of Phase 11' — the physics angle's carve keeps the digest still by PROMISE (keep it zero), a type declared only with the option keeps it still by CONSTRUCTION (Aelvor.cpp:77-99), and robust beats simple. Rest is Phase 10's (Doings.cpp:158, :162). NeedSystem owns the one death path with a cause and a reconciliation (Needs.cpp:228-241) and the frail rule (:189-190); a second killer would be a second ledger. Death-cause words exist for Famine, Starvation and Plague only (PersonHistory.cpp:88-105). Events are declared by the layer below their publisher throughout (Disasters.h:140). |
| 18.06 | **The winter, yearly, as a consequence: fuel through the ledger, grain from the stores, chill on the people, deaths where nobody is detailed, and two sentences.** `Vaelen/Economy/Winter.h`: `Economy::WinterSystem` (GetName "Winter", SimLod::World, dependencies {"Lod"}; Production RunAfter "Winter"; NeedSystem already RunAfter Production) with `WinterRules {DegreeDaysPerTimber 200, TimberPerPersons 10, ClothWarmthPerMille 300, ShelterPerMille 400, WinterGrainPerMille {50, 120, 250}, ColdDeathsPerMille {0, 2, 8, 20}, ChillPerDegreeDay …}`. At the year's turn, per region in index order, coarse and detailed alike: `RegionYear(Year − 1)` for the winter just lain (Year 0 skipped) and `RegionYear(Year)` for the one coming; Severity 0..3 by SeverityDegreeDays. STORES: fuel = ColdSum / DegreeDaysPerTimber × People / TimberPerPersons timber taken from the common stock through `Lose()` (Production.cpp:344-348's form, so Test_Ledger's Dark == 0 holds), Covered = taken / wanted; a winter of severity ≥ 1 loses WinterGrainPerMille[s] of the common grain and of every HouseStock with the WinterEvent as cause (the demography angle's graft; grain is what section 24 means by stores). EXPOSURE ‰ = (1000 − Covered) × (1000 − Shelter (a SettlementInfo stands in the region, Trade.h:57-68) − Cover (cloth stock ≥ People/ClothWearPerPersons))/1000. Detailed persons not of `NeedRules::DailyRegion` and not the played person's region: `ChillPerson(Exposure × ColdSum / 20000, capped)`. Coarse regions: `History::KillShare` (Disasters.cpp:59-84 made public, Disasters calls it too, byte-identical) removes Total × ColdDeathsPerMille[s]/1000 per culture, never in a detailed region (:279-281's rule). Publishes `WinterEvent {Region, s, ColdSum, Deaths}` for the winter lain (s ≥ 1) and `WinterForeseenEvent` for the coming one (s ≥ 2; deterministic, no draw). HistoryText.cpp after :449-465: 'a hard / a great / a terrible winter lay on <region>; N died of the cold' and 'a hard winter is coming to <region>'; the stock sentence 'the winter took N grain from the stores of <region>' by the economy chronicle. Wired behind Options::Climate in Aelvor.cpp and Tools/Atlas only, named in OPTIONAL_SYSTEMS until the flip. | `ctest -R '^Economy\.Winter$¦^Economy\.Ledger$¦^Sim\.HistoryText$'` (new Tests/Economy/Test_Winter.cpp). Hand-built 8×8 world, one region on row 0 and one on row 4: the polar region's ColdSum ≥ 10 × the equatorial one's; with 1000 timber in the polar stock, Covered == 1000, nobody chilled, the timber taken equals ColdSum/200 × People/10 to the unit and appears in the log as a Lose of Timber with the WinterEvent as cause; with 0 timber every detailed person's Chill rose by the same amount and the coarse polar population fell by Total × 20/1000 in a severity-3 year; a severity-2 winter loses exactly 120‰ of the common grain and of every house stock, cause the winter; the WinterEvent's severity equals the closed form's; `StruckAboveFreezing == 0` (no WinterEvent for a region whose Coldest ≥ 0); the text export prints the three sentences and no `?<hex>`; `Economy.Ledger`'s Dark == 0 with a winter in the year. CONTROL: swap the two regions' rows and the sums must swap (latitude is read, not index); ColdLine = −100 must take zero timber, zero grain, chill nobody, kill nobody and publish no event (the instrument measures nothing when there is no cold, rule 1); the same year twice from one snapshot gives identical logs (the variation is a hash, not a draw); rename the system 'AaWinter' (a different tie order, Scheduler.cpp:92-108) and Production must still read the same year. Failing on purpose: take the grain by writing Amount directly instead of Lose → Economy.Ledger reddens; publish Severity 0 unconditionally → the severity case fails. | Not a DisasterKind: `DisasterState::PerKind[Count]` and its 800-byte static_assert (Disasters.h:89-92), `Register`'s sizeof and the registry LayoutDigest (ComponentType.cpp:65-74) mean a fifth kind refuses every image of every world with the option OFF, and the omen loop (Disasters.cpp:354-362) would shift every RNG draw; and a winter comes every year at the same rows, which is not what an omen is (Disasters.h:107-110). Timber is already the region's fuel (Production.cpp:403-404, TimberPerPersons at Production.h:91) and cloth its cover (:419-421, :94); a settlement is the only dwelling the code has (Trade.h:57-68; Buildings.h:44-51 has no house, Families.h:35-46 none). Coarse deaths {0, 2, 8, 20}‰ stay under GrowthPerMille 25 (Population.h:136) so no region is emptied by winter alone. Measured at 128: 36 of 99 region centroids winter under −5 ° and 8 under −15 ° by the existing amplitude, 47 of 99 sit in cold biomes — the winter is not a corner case of the map. Economy links Population (Source/VaelenEconomy/CMakeLists.txt:30), so calling ChillPerson is legal; the physics angle's claim that Economy already writes a person's Food was false (no Economy file names PersonNeeds) and is not the reason. |
| 18.07 | **The harvest has a growing season, and the pre-history is measured alive.** `ProductionSystem::ObserveClimate(const ClimateRules&)` (off = GrowFullDays 0); in Tick, per region, `Grow = GrowFullDays == 0 ? 1000 : min(1000, RegionYear(...).GrowingDays × 1000 / GrowFullDays)` from the SAME `RegionYear` 18.06 calls, and `Kept` at Production.cpp:260 becomes `(1000 − Cut) × Grow / 1000`, so the coarse branch (:271-273) and Reap (:289-293) both take it and the HarvestEvent, RegionRation (:379-389) and NeedSystem's hunger follow unchanged. `Tools/Atlas --census` prints the harvest per mille per region beside the cause table. New `Tests/Run/Test_Climate.cpp` (CTest `Run.Climate`, TIMEOUT 3600, the cost written down): AELVOR 128/300+120 built twice from one seed, Options::Climate off and on. | `ctest -R '^Economy\.Production$¦^Run\.Climate$'`. Production: a polar-row region reaps 0 and publishes a HarvestEvent of 0; an equatorial region reaps exactly the pre-phase figure; a region whose GrowingDays is 90 reaps half, to the unit, in BOTH branches. CONTROL: GrowFullDays = 0 must reproduce every frozen Production figure of the file (VAELEN_PRODUCTION_STOCKS_128 / RATIONS_128, Test_Production.cpp:40-41) to the unit — the rule off is the world before; GrowLine = +100 must reap 0 everywhere. Run.Climate (ADR-0149 rule 2: only the option differs): people at year 420 with the climate within [80 %, 110 %] of without (36374 is the baseline, both printed); no region peopled without is empty with; every region peopled at year 420 published a HarvestEvent > 0 in each of the last ten years; cold-biome regions' living ≥ 0.55 × their capacity (the demography angle's worked equilibrium, written as a PREDICTION before the run); the self-check REQUIRES ≥ 3 peopled regions whose Coldest < −15 ° (8 exist at 128 by the formula) and ≥ 1 WinterEvent of severity ≥ 2 and ≥ 1 region reaping under 1000‰, else it refuses to conclude; the EventLog digest and the counts (winters by severity, cold deaths, grain taken) FROZEN — the layout-independent pins that must survive every later commit of the phase. CONTROL: ColdDeathsPerMille {0, 250, 500, 900} and GrowFullDays 360 must empty at least one northern region and drop the total below 80 % — the instrument can see the world 06.02's first version starved. Failing on purpose: apply Grow to the coarse branch only → the half-harvest case fails in the detailed branch. | The harvest is OnLand × share × HarvestPerWorker × Kept (Production.cpp:260-293) and Kept is the drought's; moisture is in the biome and the biome in the capacity (Population.h:120-133), so the SEASON is the one climate not yet in it. By the closed form the peopled biomes reap in full — grassland at ¦lat¦ 0.489 has 225 growing days ≥ 180 — while tundra at mean −2 has 97 (539‰): a difference the page shows as 'outlook', which the display angle's summer-only factor could not (tundra summer 12.25 ° ≥ its 12 ° line gave 1000 everywhere). The 300 coarse years cannot starve from a harvest at all because PopulationSystem is capacity-driven (Population.cpp:343-369) and NeedSystem judges only detailed regions (Needs.cpp:55-63); Production.h:67-70 records the rule that reaped nothing for three centuries, and this row's control is written so that mistake shows. A two-sided bound catches a climate that does nothing (judge 3). |
| 18.08 | **The day: the chill of the colony and of the played person, a day at a time.** `ColonyDayRules` gains `bool Climate` and the ClimateRules; ColonyDaySystem::Tick (Needs.cpp:407-438) takes, on each frost day of the region's year, `ShareOfDay(FrostDay, FrostDays, YearExposure)` as ChillPerson — the exact-sum schedule of :393-405 — and WarmPerson(ChillRecovery/360 share) on the other days; WinterSystem skips DailyRegion's persons exactly as the yearly food burn does (Needs.cpp:195). `DoingRules` gains `WorkChill = 6` (applied only when `TileTemperatureOn(centroid, today) < 0`) and `RestWarm = 20`; Doings.cpp calls ChillPerson under Work beside :157 and WarmPerson under Rest beside :162; `PlayerDaySystem` (Hours.h:83) applies the colony's ShareOfDay schedule to the played person's region since VaelenRun sets no DailyRegion; the day's temperature the person feels is what 18.04's LifeView.Degrees shows. | `ctest -R '^Population\.ColdDay$¦^Player\.Doings$¦^Player\.Hours$'` (new Tests/Population/Test_ColdDay.cpp; cases in Tests/Player/Test_Doings.cpp and Test_Hours.cpp). Over one year the sum of daily chill taken from a colony person equals the yearly pass's chill for a non-daily person of the same region to the unit; the schedule takes nothing outside the frost days; 90 winter days worked in a region at −12 ° cost exactly 90 × 6 chill, a Rest on a cold day nets −20 + 6, a summer day chills nothing; the same 90 days replayed twice from one stream give the same Chill and life digest. CONTROL: at the equator both sums are 0 AND the test asserts the polar half's FrostDays > 0 (rule 1); the same runs with Climate = false leave Chill at 0 every day and every other need byte equal to the pre-phase run (rule 2); ShareOfDay called with 91 days for a 90-day season sums to 61 and the exactness check reddens. Failing on purpose: use `Day % 360` off by one in the schedule → the two sums differ; chill every day regardless of temperature → the summer assertion fails. | Needs.h:196-215 and Needs.cpp:393-438 are the precedent: a person living at the day spends the year in 360 exact steps and the yearly pass skips them; Hours.h:12-16 and :83 say the played person's day is SimLod::Aggregate; the verbs already spend and restore the body (Doings.cpp:157-168, Doings.h:52-56) and no DailyRegion is set by VaelenRun, so the played person pays the year and the day as with food. Without this row the played person would be struck once at the year's turn by a winter they are standing in every day, and the chill on the page would hold still for 360 days between the owner's screenshots — the discipline angle's plan had exactly that defect (judge 2). |
| 18.09 | **The tenth door closes at the reader, for free, and bisects alone.** WorldMap.cpp:100-114: before `Reset(Config)` on load, `if (IsReady() && Config.Grid() != Bounds) return false;` — returning false WITHOUT `Ar.Fail()`, so Snapshot.cpp:253 answers `WorldShapeDiffers` rather than `Truncated` (the :600-606 promotion needs LayoutDiffers, which is FALSE for two maps of the same layers — that is defect 5). A set image into a begun map of another shape is refused; an unset target still takes any image. No digest folds anything new: the layout hash (Snapshot.cpp:435) is untouched, so no image byte and no frozen literal moves. `Golden.TheLayoutDigestCannotTellTwoMapSizesApart` rewritten as `TheDoorTellsTwoMapSizesApartThoughTheDigestCannot` (the equality of the two layout digests stays asserted as a fact); `RefusalsAreTheCachesSafety.TheTenthDoorIsOpenAndPinnedHere` rewritten as `TheTenthDoorIsClosed` (Test_RefusalsAreTheCachesSafety.cpp:193-260 inverted: Got == WorldShapeDiffers by name, Width still 16, Header().Size 16, digest before == after via VT_CHECK_DIGEST_EQ, DiplomacySystem's region count unchanged); ADR-0150's 'safe by accident' paragraph and ROADMAP:6362 amended. | `ctest -R '^Run\.RefusalsAreTheCachesSafety$¦^Golden\.'` plus `python3 Tools/frozen_census.py --diff <18.08 head> <18.09 head>` printing 0 in every class. Golden.V3RoundTrips unchanged and green: the three v3 images still load Ok into BEGUN worlds of their own size and re-save byte-identical (Test_Golden.cpp:100-118). CONTROL: a raw `World` with the types declared and the map UNSET (not a never-Begun Aelvor — LoadSnapshot needs the registry, Test_Golden.cpp:100-103) still accepts the 32-tile image at the kernel door, so the check is on the map's readiness, not the declaration (the declaration is Adopt's WorldSizeDiffers, ADR-0150); a scratch build that calls `Ar.Fail()` before returning must answer Truncated, so the word is seen to depend on the omission. Failing on purpose: compare `Config.Grid() != Config.Grid()` → TheTenthDoorIsClosed fails naming WorldShapeDiffers as the expected answer. | The door was left open because closing it by folding extents into the digest re-freezes everything (Test_RefusalsAreTheCachesSafety.cpp:205-209; ROADMAP:6362 planned it into Phase 18's re-freeze). But the open door IS WorldMap.cpp:111 Resetting a begun map to the image's grid after failing the archive; refusing there is a reader-side check that moves no byte, so it lands alone and bisects alone, and Golden/README.md:4's 'never regenerated' stays true. Both judges who read the load path found the physics angle's own wording would have answered `Truncated` (Archive.h:122 `Fail()` sets Error; Snapshot.cpp:253 tests it first); this row is that correction. Whether the DIGEST should also tell sizes apart (a v4 bump, Test_Golden.cpp:90-91 and Test_WorldMap.cpp:18 both pin VERSION == 3) is the owner's question below, not this phase's task. |
| 18.10 | **The switch and the re-freeze, in one commit, its footprint predicted and printed.** `Options::Climate = true` (Aelvor.h, a comment in the Stream register); `WarmthTypes` declared and `WinterSystem` added UNCONDITIONALLY in all four wirings at the same position — Aelvor.cpp (after Polity :76, before Colony :81), Tools/Atlas/Main.cpp, VaelenAtlasActor.cpp and VaelenViewActor.cpp (parsed against Tools/EngineShim, not built here) — with `ObserveWinter`/`ObserveClimate` told to Needs, Production and ColonyDay in all four, and the OPTIONAL entries REMOVED from check_world_wiring.py so it requires them; `bClimate` on the two actors; `--no-climate` replaces `--climate` in Atlas; `Aelvor::Sources().HasClimate = Given_.Climate`. `Test_Golden.cpp:68 OptionsOf` sets `Climate = false` explicitly and the Golden README says the images are of the pre-winter era. The three replay gates and Run.Gate/Run.Gate.Lived/SaveFuzz pass `--no-climate` in `-DMORE` (as :177/:240/:367 pass --stream/--lively), so the two engine-recorded months (Streams/README.md:9-24, 09-21) and the Atlas-written walk keep their pinned lines; a new stand-in stream on the climate world (`--stand`, 14.10's) → `Replay.Climate` with four pinned digests; `Atlas.Climate128`'s `--expect climate=0x…` frozen. The container corpus regenerated by its recorded command. EVERY WORLD-class literal re-frozen: the 17 gates of run_gates.sh:41-44, Atlas.Frozen128's frame (its ground must not move), Atlas.PanelFrozen, Test_Panel PLAYED, Test_ViewGate, Test_Aelvor, Test_Needs, Test_Production and the rest the census lists, with the counted values beside each digest in the commit message (the be9df8d form: people at 128/420, cold deaths, hard winters, religions, bondage). The PREDICTION TABLE (file:line, old value, kind, why it moves; ground digest 0x8f7f4948f49b6e86, the 14 GEN sites, the 83 HASH sites, 18.07's log digest and counts predicted UNMOVED by name) written into ADR-0154 BEFORE the run. ROADMAP section 25 with the rows AS BUILT and the gate read clause by clause; STATUS refreshed (Phase 18 VALIDATED headless, the two actors UNVERIFIED (engine) until Phase 19's first sitting). | `Tools/run_gates.sh linux-clang-debug` → `GATES-DONE 0 failing (of 17)`; `Tools/verify_fast.sh` clean; `python3 Tools/frozen_census.py --diff <18.09 head> HEAD` prints the prediction table's rows and nothing else: WORLD state/log/frame/life/panel/trailer/section/count moved, ground 0 (0x8f7f4948f49b6e86 named unmoved), GEN 0, HASH 0, SEED 0; `git show HEAD -- Tests/Sim/Test_Climate.cpp Tests/Sim/Test_WorldGen.cpp Tests/Sim/Test_WorldPipeline.cpp Tests/Sim/Test_Hydrology.cpp Tests/Sim/Test_Regions.cpp Tests/Sim/Test_Deposits.cpp ¦ grep -cP '^-.*0x[0-9a-f]{16}'` → 0 (generation untouched); `git show HEAD -- Tests/Run/Test_Climate.cpp ¦ grep -c VAELEN_CLIMATE_LOG` → 0 (18.07's layout-independent pins survive); `ctest -R '^Replay\.¦^Run\.Gate¦^Golden\.¦^Run\.Containers$¦^Atlas\.ContainersRegenerate$¦^Kernel\.WorldWiring$¦^Kernel\.EventTypes$'` green with the OLD replay lines and no golden byte changed (`git show --stat HEAD ¦ grep -c Golden/` → 0). CONTROL: `run_gates.sh --self-test` still goes red (run_gates.sh:52-61); before re-freezing, `Population.PopulationGate` is run with Options::Climate forced false and must still pass on its OLD literal (only the climate moved, ADR-0149 rule 2); the actors' wiring is committed with one of the four missing in a scratch build and `Kernel.WorldWiring` must print the position. Failing on purpose: re-freeze one gate to a digit-changed value → that gate alone is red. | Section 24 (ROADMAP:6420-6427): 'It moves every frozen digest in the repository, so it lands with its own re-freeze, like ADR-0131'; be9df8d is the form (one commit, counted values in the message), and ADR-0131 (DECISIONS.md:6801+) had to recover its 28/18 split after the fact because two changes shared that commit — this one carries ONE variable and the census prints its set, which is why the door (18.09) and the HOST byte (18.02) landed apart. ADR-0135 (DECISIONS.md:8961+, :9005): an option the actors do not share makes the engine's frame incomparable to the headless one (0xabc5a5767c6cf9dd vs 0x210a870a93735064 for one missing system), so the actors flip in the same commit. The Stream precedent (Aelvor.h:83-91) is why a flag exists and why the recorded months stay in the world they were played in: 'a world with it set is a different world from the same seed'; a .stream carries no Options (Stream.h:110-118, Tests/Run/CMakeLists.txt:357-361). The goldens are never regenerated (Golden/README.md:4) and need not be: no layer and no type enters a world loaded with Climate = false, so their layout digest still matches. |

### The gate

Twelve clauses, each naming a command. `frozen_census.py` is 18.01's and replaces the `\b` grep in every clause that
counts literals; `<18.0N head>` is the commit that closes that task, written into the clause when it exists.

| clause | command |
|---|---|
| (a) the instrument has failed on purpose: every sixteen-hex site classified, the ADR-0131 commit reported as 55/50 tokens in 19 files, the blind regex reported as 0 in the kept pre-fix arm, HEAD..HEAD reported as 0 | `ctest -R '^Kernel\.FrozenCensus'` |
| (b) the switch is in the save: ClimateDiffers by name with the target untouched; host24-16.container reads as climate-less and is refused by a climate host; a 26-byte HOST is NoHostSection; the three containers regenerate byte for byte and their image trailers d17d7fd9a6f09ea6 / 64d11b40b612581c / 2ec516c4d275ab6f did not move through the HOST byte | `ctest -R '^Run\.Checkpoint$¦^Run\.Containers$¦^Atlas\.ContainersRegenerate$'` |
| (c) nothing moved before the switch: WORLD 0 (after 18.02's three predicted SECTION sites), GEN 0, HASH 0 over 18.02-18.09, and the seventeen gates green at every one of those commits | `python3 Tools/frozen_census.py --diff <18.02 head> <18.09 head> && Tools/run_gates.sh linux-clang-debug` |
| (d) the temperature is a function and its year is a closed form: DayOffset equals SeasonalOffset at the four midpoints on the raw Fix64; the pinned discrete sums (pole 315/5513, row 32 65/137/221) within a day and a degree-day of the closed form; the day-shifted control differs; amplitude 0 self-check; the generation digests of Test_Climate.cpp:22-24 unchanged | `ctest -R '^Sim\.Climate$'` |
| (e) the page says the weather and computes nothing: TileClimate 4 bytes, leaves padding-free and World-free; Frost count == Sim's count; '-0.5' printed by the signed writer; the Weather row present with a climate and absent without; the pre-phase frame, ground, panel and view-gate digests EQUAL under VT_CHECK_DIGEST_EQ with HasClimate off | `ctest -R '^View\.Climate$¦^View\.Frame$¦^View\.Life$¦^View\.Panel$¦^View\.Leaf$¦^Atlas\.PanelFrozen$¦^Atlas\.OutputSelfTest$'` |
| (f) the chill is a need with a cause and a zero default, and the day is cold: every cold death carries Cause 4 and the winter's event id; ChillLine 255 leaves Health equal to the food-only run; a colony's 360 daily chills sum to the yearly pass's to the unit; the equatorial half is 0 and the polar half's FrostDays > 0 asserted; 90 worked winter days cost exactly 540 chill and a summer day nothing | `ctest -R '^Population\.Warmth$¦^Population\.Needs$¦^Population\.ColdDay$¦^Player\.Doings$¦^Player\.Hours$'` |
| (g) the winter takes fuel and grain through the ledger and the harvest takes the season: polar ColdSum ≥ 10 × equatorial; timber taken == ColdSum/200 × People/10 and grain 120‰ at severity 2, both named in the log, Dark == 0 still; StruckAboveFreezing == 0; ColdLine −100 takes nothing; GrowFullDays 0 reproduces every frozen Production figure; a 90-day region reaps half in both branches; the three sentences and no ?<hex> | `ctest -R '^Economy\.Winter$¦^Economy\.Ledger$¦^Economy\.Production$¦^Sim\.HistoryText$'` |
| (h) the pre-history is alive with the climate on: AELVOR 128/300+120 with and without Options::Climate, nothing else differing — people within [80 %, 110 %] of 36374, no peopled region emptied, cold-biome regions ≥ 0.55 × capacity as predicted, ≥ 3 regions under −15 ° and ≥ 1 winter of severity ≥ 2 required by the self-check, the log digest and counts frozen; the murderous-rules control empties a northern region | `ctest -R '^Run\.Climate$'` |
| (i) the headless proof line: `LogVaelenClimate` with a frost count equal to the JSON's, `--expect climate=0x<frozen>` passing, `--no-climate --empty --panel` still printing `digest 54787451e65766c1`, the checker refusing a zero climate digest and a climate object on a --no-climate document | `ctest -R '^Atlas\.Climate128$¦^Atlas\.PanelFrozen$¦^Atlas\.OutputSelfTest$¦^Atlas\.Frozen128$'` |
| (j) the tenth door is closed at the reader and the goldens still load: a 32-tile image into a BEGUN 16-tile world answers WorldShapeDiffers by name with the target's width, header and digest unchanged; the two layout digests still equal and said so; a raw world with an unset map still takes the image; the three v3 goldens Ok and byte-identical on re-save with no golden byte changed in git | `ctest -R '^Run\.RefusalsAreTheCachesSafety$¦^Golden\.' && git show --stat <18.09 head> ¦ grep -c Golden/` |
| (k) exactly the predicted digests moved at the flip and the rest did not: the census diff equals ADR-0154's table row for row; ground 0x8f7f4948f49b6e86, the 14 GEN sites, the 83 HASH sites and 18.07's VAELEN_CLIMATE_LOG pins unmoved by name; Population.PopulationGate with Climate forced false still passes on its old literal; the two engine-recorded months and the walk replay to their old lines under --no-climate | `python3 Tools/frozen_census.py --diff <18.09 head> <18.10 head> && ctest -R '^Replay\.¦^Run\.Gate' && Tools/run_gates.sh linux-clang-debug` |
| (l) the four wirings, the event table, the fence and the kernel's purity: WarmthTypes and WinterSystem at the same position in Tools/Atlas, Run::Aelvor and both actors with no OPTIONAL entry naming them; 'Winter' and 'WinterForeseen' in EventTypeNames.h; Climate.h a leaf under the fence; no float, chrono or clock in Climate.h/.cpp, Winter.h/.cpp, Warmth.h/.cpp; run_gates.sh --self-test still red; verify_fast clean at every commit of the phase | `ctest -R '^Kernel\.WorldWiring$¦^Kernel\.EventTypes$¦^Kernel\.UiFence$¦^Kernel\.Purity$' && Tools/run_gates.sh linux-clang-debug --self-test; Tools/verify_fast.sh` |

### What is NOT in Phase 18, and why

- **Folding the map's extents into WorldMap::LayoutDigest (a v4 image, a kept v3 fold, Save.CorpusMigrates)** 18.09 closes the tenth door at the reader with no byte moved (WorldMap.cpp:111, Snapshot.cpp:253); changing what the digest folds moves every state digest through the header (Snapshot.cpp:435, :671-673), Test_Golden.cpp:90-91 and Test_WorldMap.cpp:18 both pin VERSION == 3, and the goldens' 'state digest' column would change meaning while the bytes may not (Golden/README.md:4). Two proposals planned it without naming those pins; it is an owner question below, and if wanted it is its own re-freeze commit after this phase's, so the census can prove a state-only footprint apart from the climate's.
- **A DisasterKind::Winter with omens and strikes** Measured out: DisasterKind::Count sizes DisasterState::PerKind (static_assert at Disasters.h:92), RegionHazard::Risk (:69) and both rule arrays (:107, :112); a fifth kind moves the registry LayoutDigest (ComponentType.cpp:65-74) of every world with the option OFF and inserts a draw in the omen loop (Disasters.cpp:354-362). The chronicle gets winters through the WinterEvent and WinterForeseen sentences instead.
- **A per-tile current-temperature map LAYER, or cached per-season layers** It is a pure function of the mean layer, the row and the day (WorldGen.h:41, :124, WorldGen.cpp:413-424); a layer's name enters WorldMap::LayoutDigest (:29-38), the header and every image byte (WorldMap.cpp:84-114); the per-tile figure Phase 19 needs is the 4-byte ClimateView leaf taken once a day.
- **Seasonal MOISTURE, snow as precipitation, sea ice and frozen rivers as hydrology facts, a changed biome** Moisture stays the annual value of WorldGen.cpp:533+ and ClassifyBiome reads the annual MEAN (:427-462); frost on sea tiles is displayed from the temperature alone (sea tiles carry the latitude band, WorldGen.cpp:525) and Phase 19 paints snow from TileClimate.Flags without the kernel knowing. Changing CapacityPerTile or the biome thresholds moves the Phase 02 VALIDATED generation digests (Test_Climate.cpp:22-24) for no display gain.
- **Shelter as a building kind, a hearth, cloth allocated per person, a ninth verb** No dwelling exists (Buildings.h:44-51: Granary, Mill, Smithy, Wall; Families.h:35-46 has none) and ADR-0090 point 5 says a fifth Work would raise one in every world ever made — a re-freeze of every Infrastructure digest. Shelter is the settlement (Trade.h:57-68), cover is the cloth stock read as is (Production.h:94), and the eight verbs are fixed (Panel.h:43); PersonWarmth::Clad is named for cloth and unused.
- **The engine-side colouring of tiles by temperature, snow, the sky, the shoulder-camera weather, and SEEING the Weather row** Phase 19 WORLD IN 3D, one session per task on the owner's machine under ENGINE_HANDOFF.md:65 (report, do not repair); this phase ships the leaf (ClimateView), the row and the LogVaelenClimate line the screenshot is checked against, and the actors' wiring parsed against Tools/EngineShim.
- **Marching, trade and sieges slowed by winter; roads closing** March.h's 'one hop a season' stays a count; each is a correct consequence and each is a re-freeze of the Military/Economy gates on its own, and none of them is displayed.
- **Filling the Cause edge across publishers and log tiering** Phase 17's deferrals stand (ROADMAP:6378-6382); this phase adds exactly the cause edges it needs (foreseen → winter, winter → stock taken / death of cold); the WinterSystem reads the log once a year as Production does (Production.cpp:89-112).
- **Re-recording the engine-printed replay lines with the climate on** Streams/README.md:9-24 and :69-71: the 256 month and the 128 lived walk came off the engine, the 128 walk off `--walk`; a .stream carries no Options (Stream.h:110-118), so they replay with `--no-climate` in the world they were lived in and keep their pins; the first walk recorded WITH a winter is Phase 19's first sitting.
- **Tuning cloth or timber PRODUCTION for the cold, or a stochastic hard-winter draw beyond the ±3 ° hash variation** The stocks are read as cover and fuel with today's rules (Production.h:91-94); tuning them is a Phase 20 measurement, not a display; a drawn winter is the omen shape the owner may ask for later, in one task with its own re-freeze.

### Open questions only the owner can answer

1. Should the layout DIGEST also tell two map sizes apart (fold Width/Height under a v4 image with a kept v3 fold, Save.CorpusMigrates), now that the door itself closes for free at the reader in 18.09? It is its own re-freeze of every state digest (Snapshot.cpp:435, :671-673) and changes what the goldens' 'state digest' column means while the bytes stay (Golden/README.md:4; Test_Golden.cpp:90-91 and Test_WorldMap.cpp:18 pin VERSION == 3). Question 4 of Phase 17 (ROADMAP:6384-6390) is the same door.
2. Should the two engine-recorded months (aelvor256-2026-09-16, aelvor128-played-2026-09-21) stay pinned forever as --no-climate replays of the world they were lived in, or be re-recorded on the owner's machine with the climate on in Phase 19's first sitting — and should StreamHeader gain a flags word so a walk can SAY which world it was lived in (a stream-format change touching the pinned reader), instead of the flags staying 'told, not read' (Main.cpp:556-560)?
3. The sentences: the page ('winter day 5 of 90 -12.3 deg here …') and the chronicle ('a hard winter lay on X; N died of the cold', 'a hard winter is coming to X', 'the winter took N grain from the stores of X') are English prose in a French-speaking owner's project; they settle at 18.04/18.06 and every later wording change moves the panel digest and the text-export pins. Are these the words?
4. Should a hard winter also be DRAWN (an omen-style chance of a killing winter beyond the ±3 ° hash variation), so that two identical regions can suffer differently in one year? It is one task with its own re-freeze after this phase; the deterministic winter is what this phase displays.
5. Shelter: should a House become a building kind (a fifth Work moves every Infrastructure digest, ADR-0090 point 5) or a family's own fact, so that roof and hearth can weigh on the chill per household rather than per settlement? The settlement is the shelter until then.
6. The Weather row's width (~90 characters at GEngine->GetSmallFont()) and its place as the page's second line: is that where the owner wants « froid chaud » on the first screen, or on the map itself first (Phase 19's colouring)?

### What this plan corrects in the record

- Section 24 said the phase "moves every frozen digest in the repository, so it lands with its own re-freeze, like ADR-0131",
  and that the defect-5 door "should share the commit". The panel measured both: the door closes at the READER
  (`WorldMap.cpp:111` resets a begun map to the image's grid after the archive failed) with no byte moved, so it lands alone
  (18.09) and bisects alone; and the re-freeze is ONE commit (18.10) whose footprint a classified census predicts and prints,
  with the ground digest, the fourteen generation digests and the hash constants named UNMOVED - not "every digest".
- Phase 17's clause (i) rested on a grep that cannot see `0x…ull`. Its conclusion is re-established above with a suffix-aware
  grep; 18.01 builds the instrument that makes such a claim fail on purpose, with the ADR-0131 commit as its known answer.
- ADR-0151 to ADR-0154 are written in `Docs/DECISIONS.md` as PROPOSED, each applied by the task that names it.

### 18.01 AS BUILT, 2026-09-24

`Tools/frozen_census.py`, 106 files named one by one in its table, and the
census at the phase's start:

```
[frozen-census] 514 sites in 106 files: WORLD 170, GEN 14, HASH 244, CONST 15, SEED 11, SYNTHETIC 8, RECORD 52
[frozen-census] by kind: WORLD/state 92, WORLD/log 23, WORLD/digest 17, WORLD/life 10, WORLD/section 10,
                WORLD/trailer 9, WORLD/panel 7, WORLD/frame 1, WORLD/ground 1; GEN/state 14; HASH/digest 228,
                HASH/state 10, HASH/seed 6; RECORD/note 33, RECORD/section 10, RECORD/trailer 6, RECORD/digest 3;
                CONST/digest 13, CONST/note 2; SEED/seed 11; SYNTHETIC/digest 5, /frame 2, /ground 1
```

514 and not the panel's 414 because the panel counted `0x` tokens in code only;
the census also reads the 43 bare tokens of the two test CMakeLists and the
drivers, the 33 rows of the three READMEs, and the tool's own three examples -
and it agrees with `grep -Po` token for token on every one of the 106 files
(the reconciliation was run before this was written: 0 disagreements).

THE KNOWN ANSWER. `--diff be9df8d^ be9df8d`, the ADR-0131 re-freeze:

```
[frozen-census] be9df8d^..be9df8d: 55 removed, 50 added, in 19 file(s)
[frozen-census]   WORLD -55/+50: digest -7/+6, log -14/+14, state -34/+30
[frozen-census]   unmoved: GEN, HASH, CONST, SEED, SYNTHETIC, RECORD
```

The panel's figure exactly, and pinned in the self-test - from a checked-in
fixture of that commit's literal lines (`Tools/CensusFixtures/adr-0131.diff`,
124 lines), because the CI clones at depth 1 and cannot show `be9df8d`; where
the history IS present the fixture is regenerated from git and must be
byte-identical, and it is. The blind `\b` regex over the same lines reports 0,
and that arm is kept permanently.

PHASE 17, RE-READ BY THE INSTRUMENT: `--diff 6ee00b6 8c0a4e4` prints 0 removed
and 167 added in 7 files - WORLD +16 (the corpus's ten section digests and six
trailers), HASH +120 (the event-type table and the FNV constants), SEED +10,
CONST +5, RECORD +16 - GEN and SYNTHETIC unmoved. Clause (i) held. And today's
three commits after the close: `--diff 8c0a4e4 HEAD`, 0 removed, 3 added, all
HASH (the digest of no bytes, twice in the harness test and once in the harness).

THE CONTROLS, ELEVEN, EVERY ONE FAILED ON PURPOSE OR SHOWN ABLE TO: the pin
moved to 54 fails one control by name; the code regex made blind (`\b0x...\b`)
fails six at once - the planted refusal, the known answer (-0/+0 in 0 files),
the raw count, the fixture's regeneration, the struck-out file and the HASH
mutation - which is the shape of an instrument that cannot see: green on a
healthy tree and wrong about everything the moment it is asked a question.

`Kernel.FrozenCensus` and `Kernel.FrozenCensusSelfTest` beside `Kernel.WorldWiring`;
`Tools/verify_fast.sh` runs `--check` as its eighth check, so a literal in a file
the table does not name is refused before a push. Gate clause (a) is met by the
self-test; clause (c)'s baseline is the census above.

### 18.02 AS BUILT, 2026-09-24

`Options::Climate = false` after `Stream`, with Stream's own reasoning reused:
a flag that changes the world and is not in the save is the defect (ADR-0150),
so the flag is in the save BEFORE the world it will change exists. `PutOptions`
appends a fifth byte (never inserts: Checkpoint.cpp's own rule), `GetOptions`
reads 24 bytes as `Climate = false` and 25 as written and refuses any other
length, `AdoptResult::ClimateDiffers` is the ninth refusal by name, `--climate`
is told to Atlas at all ten sites that tell it `--stream`, `--inspect` prints
`Climate` in the wiring, `ViewSources::HasClimate` exists and every source
leaves it false, and the engine's headless check line adds `--climate` when
the host was given it.

THE CORPUS MOVED BY ONE BYTE EACH AND NO WORLD MOVED. `VaelenAtlas --containers`
regenerated: 77686, 80863 and 182720 bytes (each +1), HOST 25 bytes with new
section digests `4a4c61d69390db4b`, `d4f215b4679211f7`, `0df7628587f8e927`,
the STREAM offset one further on, and the three image trailers exactly as they
were - `d17d7fd9a6f09ea6`, `64d11b40b612581c`, `2ec516c4d275ab6f` - now
`static_assert`ed in the corpus table by name, so a regeneration that moved one
is caught by that line and not by a table quietly re-pinned.

THE FIRST OLDER-FORMAT INSTANCE IN THE TREE: `played-16.container` as it was
before the byte, kept as `host24-16.container`, never regenerated, a fourth
row of the corpus table (HOST 24 bytes, `8616198be3fd64ad`, every offset after
it one less, the same trailer), inspected by `Atlas.Inspect.host24-16` to the
same header and trailer as `played-16`, and required by
`Atlas.ContainersRegenerate` to DIFFER from the `played-16` the tool writes
today - the day they agree, the fifth byte is gone.

`Run.Checkpoint.TheClimateIsInTheHostSection`: a container of a climate world
carries a 25-byte HOST whose fifth byte reads back; a host that did not ask for
a climate is refused `ClimateDiffers` by name and left un-begun with its empty
world untouched; the host it is of takes it up; the reading rule on the bytes
alone through a hand-built view - 24 reads as the four flags and Climate false,
25 as written, 26 and 23 as no HOST section; and THE CONTROL, ADR-0149 rule 2,
inverted from Stream's: two worlds identical but for the flag, ten day turns,
are THE SAME WORLD under `VT_CHECK_DIGEST_EQ` on state and log, because nothing
reads the flag yet - the day something does, that arm turns, and 18.10 rewrites
it into Stream's "must part". `TheHostsDeclaredWorldIsCheckedAgainstTheSave`
gains the ninth mismatch: 9 of 9 by name, five flags carried.

FAILED ON PURPOSE: `GetOptions` writing the byte and never reading it - the
plan's own control, ADR-0150's silent row reproduced. SIX checks fire, all in
the new case: the fifth byte does not read back, the cold host answers `Ok`
where `ClimateDiffers` was wanted and is left BEGUN with its digest moved (the
half-restore the refusal exists to prevent, seen), the host the save is of is
refused, and the 25-byte reading rule fails. The ninth mismatch in the older
case still passes under that defect - a host asking for a climate offered a
climate-less save is refused either way - which is exactly why the new case
exists: the silent direction is the cold host taking a warm save.

26 of 26 touched entries green on gcc debug (SaveContinue, SaveFuzz, Migrate,
the stores, the refusals, the inspector, the corpus), the corpus entries on
gcc release; verify_fast clean, eight checks.

THE CENSUS OVER THE COMMIT, `frozen_census.py --diff HEAD~1 HEAD`, and it is
not the "WORLD 3, all SECTION" the plan predicted - it is that plus what the
task added, and the instrument says which is which:

```
[frozen-census] HEAD~1..HEAD: 4 removed, 22 added, in 3 file(s)
[frozen-census]   WORLD -2/+11: section -2/+6, trailer -0/+5
[frozen-census]   SEED -0/+4: seed -0/+4
[frozen-census]   RECORD -2/+7: section -2/+6, trailer -0/+1
[frozen-census]   unmoved: GEN, HASH, CONST, SYNTHETIC
```

Two HOST digests removed and not three, because the third - played-16's old
`8616198be3fd64ad` - SURVIVES in the kept older container's row; the six
sections added are the three new HOST digests and the kept row's three that
now stand twice; the five trailers are the three `static_assert`s and the kept
row's; the seeds are the kept row's and its README and inspect entries. No
trailer removed, no state, no log, no GEN, no HASH: the byte moved sections and
nothing else, and the census is what says so rather than the commit message.

### 18.03 AS BUILT, 2026-09-24

`Vaelen/Sim/Climate.h` and `Climate.cpp` in VaelenSim, listed in its CMake:
no layer, no component, no state, no draw. `SeasonalAmplitude` (4 + 16|lat|,
SeasonalOffset's), `DayOffset` (the triangle wave, 0 at mid-spring, +A at
mid-summer, 0, −A, linear between - EXACT ON THE RAW VALUE at the four season
midpoints, since each quarter ends in A·q/q), `TemperatureOn`,
`TileTemperatureOn` (the layer, the row, the day; 0 off the map),
`ShapeYear` (frost days, growing days, cold sum, coldest, warmest),
`YearVariation` (a lattice hash of seed, year and region, scaled; never the
generator), `RegionYear` and `ShapeRegionYears` (the centroid tile's year,
the world's own calendar, one pass over the region pool), `ClimateRules`
(a rule, in no digest).

THE ONE DEVIATION FROM THE ROW, recorded in ADR-0151's status: the year is the
360-day sum and not an arithmetic series - the sum is the definition, costs
nothing, and the panel's closed-form hand figures had been wrong once.

THE PINS ARE THE PANEL'S FIGURES, computed independently in Python from the
same wave before the test was written and then in Fix64 by the test: the pole
315 frost / 1 growing / 5512 degree-days (the panel's 5513 was rounded, this
is floored), row 32 of 128 65 / 221 / 136, the equator 0 / 360 / 0, tundra at
|lat| 0.7 203 / 97 / 1751, grassland at |lat| 0.489 59 / 225 / 111; the pole's
extremes −35 and +5 exactly; the saturations (mean +100: no frost, 360
growing, no cold; mean −100: 360 frost, cold sum 36000 EXACTLY because the
offsets of a year sum to zero, which is asserted for five latitudes); a
zero-day year shapes to nothing. Over AELVOR 256 on day 315 every Ice and
Tundra tile is below freezing and no Tropical, Savanna or Desert tile is,
summer and winter differ on every one of the 65536 tiles, more tiles freeze
than are ice or tundra, and the 02.04 temperature and biome digests are
unchanged. Over a 64-tile pipeline world every region's year agrees between
the one-pass and the single call, two years of one region differ by the
variation and by nothing else (amplitude 0 makes them equal), region 0 and a
region past the count are all-zero, and region 1's shape is recomputed by
hand from the layer, the row and the hash.

FAILED ON PURPOSE, twice: the winter half's sign flipped - 26 checks in three
cases, the midpoint equality at season 3 for every latitude, the year's sum,
every pinned shape, the saturations and the mid-winter freeze among them;
the tile reading the mean and ignoring the day - "summer and winter differ on
every tile" fails (the Ice/Tundra check does not, because their MEANS are
below freezing already: the mean alone is the world before this task, and
only the day tells them apart). 11 of 11 cases, 171 checks, on gcc debug and
gcc release; verify_fast clean - after the census REFUSED the new file: the
"CLIMATE" salt of `YearVariation` is a sixteen-hex literal in a file the table
did not name, exactly the refusal 18.01 was built to make, and
`Climate.cpp` is named HASH now.

### 18.04 AS BUILT, 2026-09-25

THE PAGE SAYS THE WEATHER, and it says nothing of it without a climate. The
leaves grew inside the words they already had, so no frozen digest moved:
`WorldView::Reserved` is `Season` (0 without a climate, 1 spring .. 4
winter), `RegionView::Reserved` is `Climate`, a packed word - today's degrees
at the centroid, the year's coldest and warmest, the harvest outlook in
percent, a hard-winter bit - with `RegionClimateOf` / `PackRegionClimate`
beside it and the padding `static_assert` untouched; `LifeView`'s four
reserved words are `Season`, `Degrees` (tenths of a degree where the played
person stands), `Chill` (0 until 18.05) and `Winter` (this year's severity
there). `Vaelen/View/Climate.h` is a NEW leaf: `TileClimate` four bytes a tile
(today, mid-winter, mid-summer, two flags), `ClimateView` taken once a day,
`MeasureClimateView`; it passes the leaf probe and the UI fence.
`RowKind::Weather` is appended AFTER `Digest`, so `Digest` keeps its ordinal;
`Page::Signed` and `Page::Tenths` exist because `Number()` takes a `uint64`
and a temperature is not one. The row, after the date and only when
`Life.Season != 0`:

```
winter  day 5 of 90  -12.3 deg here  chill 40  coldest -21  warmest 14  outlook 54%  a hard winter lies on the land
```

- "deg here" and the region's figures only where somebody stands; a page
  with nobody played says `spring  day 1 of 90` and no more;
- "a hard winter is coming" in the three seasons before it and "lies on the
  land" during it - the plan's example said "coming" of winter's fifth day,
  and the row disagrees with the plan on purpose;
- the body row gains `  chill N` under the same guard.

The kernel gained two readers the view needed, in `Sim/Climate.h`:
`WinterSeverity` (0..3 by the rules' three bands) and `RegionCentroidTile`.
`ViewSources` carries `ClimateRules Climate` beside `HasClimate`, the host's,
as `OrderRules` are. Tools/Atlas: `--climate` tells every take (the tool's
own run through `WithClimate`, the Aelvor paths through `SourcesFor`),
prints the proof line and writes a `climate` JSON object, absent without the
flag:

```
LogVaelenClimate: AELVOR 128 seed 41454c564f52: day 1 of year 420, spring; coldest -26 warmest 28; frost 8381 of 16384 tiles, 6448 growing; hard winters 0, cold deaths 0; climate 59615fa1f5d24bd1
```

`Atlas.Climate128` runs it and `Atlas.ClimateFrozen128` pins `climate=` and
the ground - the frame is NOT pinned, because 18.05-18.09 fill the words this
task left at zero. `check_atlas_output.py` holds a climate object to its
ground (tiles, a season the calendar has, frost and growing that fit and do
not overlap, a non-zero digest) with six new self-test cases; a document
without the object reads exactly as it did.

MEASURED: with the flag on, the frame digest of AELVOR 128/120 is
`a1ebd60d1d606a50` against `abc5a5767c6cf9dd` without - the view sees the
climate - and mid-winter and mid-summer differ on every one of the 16384
tiles; 8381 tiles freeze on the first day of spring.

THE CONTROLS. `View.Climate.WithoutAClimateEveryViewIsTheWorldBeforePhase18`:
season 0, every region word 0, the life's four words 0, no weather row, no
chill on the body row, an empty leaf; frame, life and page taken twice with
the flag off EQUAL under `VT_CHECK_DIGEST_EQ`; and with the flag on the same
world reads differently, with every region carrying a word. The frozen pins
held on every run of this task: `Test_Panel`'s two pages, `Atlas.PanelFrozen`,
`Atlas.Frozen128`'s frame and ground, `Test_Aelvor`, `View.ViewGate`.
`TheLeafIsFourBytesATileAndReadsTheKernel`: two instruments - the leaf's frost
count against the kernel's `TileTemperatureOn` over every tile, every byte
the kernel's floored, mid-winter and mid-summer differing on every tile, the
copy outliving its world. `TheRegionWordIsTheKernelsFigures`: every region's
word unpacked equals the kernel's five figures; the packing clamps -200 to
-128 and 250% to 100. `Panel.TheWeatherRowIsComposedFromTheLeavesAndSaysTheSign`:
the exact row from a hand-built life and frame; -0.5, 0.0, 123.4 through the
row; coming in autumn, lying in winter; nobody played; no climate.
`Climate.SeverityBandsAndTheCentroidAreTheKernels`: 149/150/599/600/1500,
bands read, the pole a 3 and the equator a 0, region 2's centroid the pool's.

TWO TEST DEFECTS OF MY OWN, both found by the tests failing on their first
run, both in the tests: the 64-tile world took nobody up under the default
rules, so the row rightly said only the season and the case had measured a
page with nobody on it - it now REQUIRES a taking; and the pinned row said
"coming" of winter's fifth day. FAILED ON PURPOSE, twice: the weather row
written when `Season == 0` - seven instruments in three binaries go red at
once: five cases of `Test_Panel` (the three-views page, both frozen pages, the
page too long, and the row's own case), `Atlas.PanelFrozen`, and the
without-a-climate control of `View.Climate`, which is the control the plan
named as the true one (the page digest is over the TEXT); the sign dropped
from `Tenths` - exactly the -12.3 and -0.5 checks fail, and the 0.0 and 123.4
ones rightly hold.

And the census learnt to read the `0x` tokens of the CMake drivers, which its
bare pattern had skipped by design: the `--expect frame=0x...` pins of
`Atlas.Frozen128` were sites it could not see, and the new `climate=` pin
would have been another. 543 sites now.

### 18.05 AS BUILT, 2026-09-25

**Who is cold: the chill as a component declared only in a climate world, the
cause, and the yearly judgement.** STATUS: PROTOTYPE (Phase 18), headless.

`Vaelen/Population/Warmth.h`: `PersonWarmth {Chill, ColdYears, Clad,
Reserved, Reserved2}`, eight bytes, static_asserted, ZERO MEANS WARM
(ADR-0153, now APPLIED); `WarmthTypes::Declare` registers `PersonWarmth` on
person entities; `WarmthRules {ChillLine 100, ColdDamage 40, ChillRecovery
200}`; `WinterPayload {Region, Severity, ColdSum, Deaths}` with
`WinterEvent = "Winter"` and `WinterForeseenEvent = "WinterForeseen"`
declared here for Economy to publish in 18.06, as Sim declares
`DisasterStruckEvent` for everybody; `ChillPerson` / `WarmPerson` declared
here and defined in Needs.cpp beside `FeedPerson`, on the same living-person
lookup - they saturate at 255, floor at 0, return what they moved, and move
nothing for an unknown, dead or uncarried person; `MeasureWarmth` with
`WarmthStats {WithWarmth, Cold, ChillSum, ColdDeaths}`. `DeathCause::Cold =
4`, `" of the cold"` in PersonHistory.cpp. `NeedSystem::ObserveWinter(
WarmthTypes, WarmthRules)`: at the year's turn newcomers get `PersonWarmth{}`
where they get `PersonNeeds{}`; this year's `WinterEvent` of each detailed
region is found the way the blows are (the latest within the year names the
death; none is a valid cause too); and per person, after hunger and before
plague, a chill above the line counts a cold year and costs `ColdDamage +
Below(excess + 1)` through the frail lambda, the blow that ends a life naming
the winter - then the year spends `ChillRecovery` of EVERYONE's chill.
`NeedStats` gains `ColdDeaths`. Wired in `Run::Aelvor` and `Tools/Atlas`
behind `Options::Climate` / `--climate`, declared after `PolityTypes` and
BEFORE `ColonyTypes` (the KernelRun constructor now takes the flag, so the
declaration is in the constructor where the others are), told to the need
system beside `ObserveRation`; `check_world_wiring.py` names `Warmth`
optional at that position with its reason (14 declarations optional now).
`ViewSources` gains `HasWarmth` + `WarmthTypes` - separate from `HasClimate`,
because Aelvor declares the type from this task on while its `HasClimate`
waits for 18.10, and a take must never read a pool that was not declared -
and `TakeLifeView` fills `LifeView::Chill`, the word 18.04 left at zero.
`gen_event_names.py --write`: 117 names; `Test_EventTypes` pins 117.

TWO DEVIATIONS FROM THE ROW, both recorded on ADR-0153. (1) The panel's row
recovered the chill only BELOW the line (`else Chill -= ChillRecovery`).
Nothing in the phase warms an ordinary detailed person otherwise - 18.06 only
chills, 18.08 warms the colony and the played person by the day - so one hard
winter's 150 of chill would have been permanent: judged cold every year,
never spent, dead within three years of the first hard winter for everyone
nothing warms, while the coarse rule of 18.06 kills at most 20‰ a year and
18.07's own prediction wants cold-biome regions at ≥ 55 % of capacity. The
year now spends the chill of everyone it judged, cold or not, as the ration
spends hunger: a chill is the burden of the winter that gave it, and the next
winter chills again (255 spent to 55, so a terrible winter is remembered a
little). Deliberate failure C below is the row's rule, seen. (2) The count of
persons above the line is `WarmthStats::Cold` from `MeasureWarmth`, not
`NeedStats::Cold`: `MeasureNeeds(W, Persons, Needs, Region)` cannot see a
type its caller never declared, and widening its signature would touch every
caller for a figure the warmth measure owns anyway; `ColdDeaths` is in both,
from the log. Also: the row's "the 128 cell never told still gives
VAELEN_NEEDS_FROZEN_128" is `Population.Needs` itself, unchanged and green,
rather than a second 128/300+200 run in this file.

`Tests/Population/Test_Warmth.cpp`, six cases, 168 checks, AELVOR 64/120:
`DefaultsAndTheComponentAreSane`; `TheChillSaturatesTheWarmthFloorsAndNobody
ElseIsTouched` (before the first turn nobody carries warmth and the verbs say
0; after it 602 of region 36 carry it warm; 250 then 5 then 0 up, 255 then 0
down; unknown, dead, and the 464 people of region 32 promoted after the turn
all 0; one chill is nobody else's); `TheColdKillsWithACauseAndTheWintersName`
(ColdDamage 255 so the deaths are certain and the case is about the cause: a
winter planted at the turn where 18.06 will publish it, three frozen through,
three deaths of the cold each naming that winter and nothing else dying of
anything but age; the counts reconciled; `CountCausedBy(Winter) == 3`; a year
later three more die of the cold with NO cause event - real even unnamed - and
the old winter still names three); `TheFrailTakeMoreAndTheYearWarmsWhomIt
Judged` (a calm world so every person eats and heals alike: the control at
255 stands exactly ON the line, the hale one over it ends 41 lower, the frail
52 lower - 40 + a draw below 2, and 30 % more; ColdYears 1/1/0; every chill
spent; the next year the streak ends and 40 comes back); `TheChillIsState
AndSurvivesAnImage` (77 through a snapshot, three more years equal in state
and log, and a world that never declared the type refuses the image);
`AWinterThatChillsNobodyLeavesEveryNeedByteAsItWas` (ADR-0149 rule 2, three
runs of six cursed years: never told, told with nobody chilled, and told with
the line at 255 and one person frozen through every year - 364 people, 0 need
bytes differ, both logs equal to the never-told one, the chill schedule 255 →
55 to the unit on the three carried through alive, `Cold == 0`, and the
state digests part on the declared type alone - the reason it is optional,
seen).

THE ARM THAT TURNED. `Run.Checkpoint`'s 18.02 control said two worlds
identical but for the flag are THE SAME WORLD "until something reads it, when
this arm turns". This task reads it: the arm now requires the state digests to
PART (the layout) while the logs still agree (nothing chills anyone, no draw
below the line), which is the shape 18.10 will finish into Stream's must-part
control on both.

THE CONTROLS FIRED. `gen_event_names.py --check` before `--write`: STALE,
`+ Winter`, `+ WinterForeseen`, exit 1. `check_world_wiring.py` with the
`Warmth` entry removed: "16. Warmth  -  -  Warmth", the position printed, the
actors' columns empty, exit 1; with it, 4 wirings agree. FAILED ON PURPOSE,
three times, each restored and the suite 6/6 after: (A) the cold death
published with Cause 3 → "person 1 died of plague" three times, Cold 0 of 3,
both ColdDeaths 0 of 3; (B) one draw taken below the line too → 376 people
against 364, 348 need bytes differ, the logs part (b338f777783ac358 against
da9844363fb37789) - the rule-2 instrument sees one wasted draw; (C) the chill
spent only below the line, the row's rule → Chill 101 kept, ColdYears 2,
Health 214 where 254 was due: the permanent winter.

NO FROZEN DIGEST MOVED: nothing is declared without the flag, and with it
nobody is chilled yet. Census: HASH +2 (the two table rows), WORLD 0, GEN 0.

### 18.06 AS BUILT, 2026-09-25

**The winter, yearly, as a consequence: fuel through the ledger, grain from
the stores, chill on the people, deaths where nobody is detailed, and the
words.** STATUS: PROTOTYPE (Phase 18), headless.

`Vaelen/Economy/Winter.h`: `Economy::WinterSystem` ("Winter", SimLod::World,
dependencies {"Lod"} plus `RunAfter("Stocks")` from the wirings, so the
houses are settled before the winter takes from them; `Harvest->RunAfter(
"Winter")` so the harvest comes after; the need system already ran after the
harvest) with `WinterRules {DegreeDaysPerTimber 200, TimberPerPersons 10,
ClothPerPersons 25, ClothWarmthPerMille 300, ShelterPerMille 400,
DegreeDaysPerChill 20, WinterGrainPerMille {50, 120, 250},
ColdDeathsPerMille {0, 2, 8, 20}, DailyRegion 0, Climate}`. At the year's
turn, per region in index order, three passes of the ONE `ShapeRegionYears`
everybody reads (the winter lain, the one coming, and the region's USUAL year
with the variation off - the climate the news is measured against); then per
region: the coarse dead by `ColdDeathsPerMille[s]` through `History::
KillShare` - the disasters' own `Kill`, made public and byte-identical - with
`TrimBelieversToTheLiving` (the same block, made public) so believers never
exceed the living; the `WinterEvent {Region, Severity, ColdSum, Deaths,
People, Usual}` for s ≥ 1 (24 bytes, two words more than the row: who lived
there when it lay, and what its usual severity is); the fuel `ColdSum /
DegreeDaysPerTimber × People / TimberPerPersons` taken from the common
timber through `MoveStock` with the winter as cause, and what could not be
taken is the exposure; the grain of severity s taken from the common stock
and from every house, the winter as cause; the chill `Exposure × ColdSum /
1000 / DegreeDaysPerChill` on every person of a detailed region not living
by the day, written through the warmth pool in one pass (not `ChillPerson`
per person, which is a pool walk each); and `WinterForeseen` for the year
coming when it is s ≥ 2 AND harder than usual. `MeasureWinters` reads it all
back from the log. Wired behind `Options::Climate` / `--climate` in Aelvor
and the Atlas, named optional in `check_world_wiring.py` until the flip.
`EconomyChronicle` subscribes to `StockTaken` and keeps the one whose cause
resolves to a winter, from a common stock, of grain, of twenty units or more
(`RecordWinters`, `WinterGrainFloor`): "the winter took N grain from the
stores of <region>." HistoryText.cpp: "a hard / a great / a terrible winter
lay on <region> and N died of the cold." and "a hard / a terrible winter is
coming to <region>."

THREE DEVIATIONS FROM THE ROW, recorded on ADR-0152 (APPLIED). (1) The two
winter events are declared in `Vaelen/Sim/Climate.h`, not in Population:
the row put the words in Sim's HistoryText.cpp, and Sim cannot read a type a
higher layer declares - the Sim chronicle records only Sim events and the
higher layers' chronicles describe their own. Population's Warmth.h keeps
the three names by `using`, so 18.05's reader is unchanged; the event table
is the same 117 names at the same hashes (moved, not added). (2) The
chronicle would have recorded every yearly winter of every cold region -
measured at 128: 43 Winter events at one turn against a chronicle of 179
lines in 300 years - so `History::Chronicle` gained a keep-predicate
(`Chronicle_(TypeHash, Keep)`) and PreHistory subscribes Winter with
`WorldGen::WinterIsHistory`: a winter harder than the region's usual one, on
a peopled region; WinterForeseen is published only under the same rule. The
tundra's terrible winter every year is the climate; the great winter on a
grassland is the news. (3) The yearly pass skips `WinterRules::DailyRegion`
only; the played person's region is 18.08's to name, when the system that
chills it by the day exists. Also: the row's 'swap the two rows' and
'rename the system' controls are not built - the world is generated, not
hand-built, so the latitude claim is checked as "every published winter is
the closed form's, to the unit, and the coldest peopled region's cold sum is
at least ten times the warmest's"; and the order Production reads the winter
in is a declared dependency (`RunAfter("Winter")`), not a tie the scheduler
breaks by name.

`Tests/Economy/Test_Winter.cpp`, seven cases, 295 checks, AELVOR 64/120 for
the light ones and 128/300 where the numbers need people: `DefaultsAndThe
PayloadAreSane`; `TheColdSumFollowsTheLatitudeAndTheEventTheSeverity` (at 64
the coldest peopled region has 370 degree-days and the warmest 0; 23 winters
at one turn, every one the closed form's severity and cold sum, none on a
region whose coldest day was above freezing, none on region 0; 2835 winters
in 121 years, 1708 grain taken); `TimberCoversTheColdAndTheLedgerNamesIt`
(128: region 9, 173 people at the winter, cold sum 1223 → 102 timber
wanted, 102 taken, named by the winter, nobody chilled; CONTROL without
timber: every one of 172 persons chilled by exactly 80 - (1000 − 300 of
cloth) × 2302 / 1000 / 20 - and nothing taken); `AGreatWinterTakesItsGrain
FromEveryStockAndTheChronicleSaysSo` (a probe learns the cold sum, the run's
bands make the winter a great one: the common stock 1094 → 131 taken, 16
houses to the unit at 120‰ each, 0 wrong, and the chronicle line "the winter
took 131 grain from the stores of Ussiho."); `TheCoarseColdDieByTheShareAnd
TheFaithsFollow` (128: 43 winters at the turn, 4 with coarse deaths, each
payload's deaths the share of its people to the unit and believers ≤ living
after); `NothingHappensWhereThereIsNoCold` (ADR-0149 rule 1: ColdLine −100
takes no timber, no grain, chills nobody, kills nobody, publishes nothing,
and is the world without the system under VT_CHECK_DIGEST_EQ on state AND
log; the same seed with the cold is another world); `TheSameYearTwiceFrom
OneImage`. `Sim.HistoryText` gains `TheWinterHasItsWordsAndOnlyTheUnusualOne
IsHistory`: four winters published by hand - the usual terrible one, a great
one where a hard one is usual, a terrible one on nobody, a hard one coming -
exactly two records kept (the harder one and the foreseen), the five
sentences exact, no "something happened". `Economy.Ledger` gains `TheWinter
TakesThroughTheSameLedger`: the accounting case's body became a helper called
twice, and on a cold region of the winter world (region 23, 357 people) the
winter took in 2 events and Dark == 0. Two test defects of my own, both on
first run: a region promoted by hand is let go by the bridge at the next turn
unless it is WANTED (15.03) - the helper now asks `RequestDetail` too; and
the fuel is judged on the people the winter FOUND (the payload's), because
the year's births come before it in the same tick.

THE CONTROLS. `NothingHappensWhereThereIsNoCold` is ADR-0149 rule 1 to the
digest; `TheColdSumFollows...` is the latitude read (the closed form's
figures at every region, none above freezing); the great winter's bands are
set from the region's own cold sum so severity 2 is a fact and not a hope;
`TheCoarseColdDie...` requires a turn with coarse deaths somewhere, else it
refuses to conclude; the Ledger's winter case is the ledger's own instrument
pointed at the winter. FAILED ON PURPOSE, three times, each restored and its
suite green after: (A) the grain taken by writing `Amount` directly instead
of through `MoveStock` → `Ledger.TheWinterTakesThroughTheSameLedger` red on
`Dark == 0` while the old case stays green - the ledger sees the unnamed
unit; (B) a Winter event published at severity 0 too (`if (true)`; the row's
`Severity >= 0` does not compile under -Wtype-limits) → the severity case
names every region it wronged, "region 14: severity 0, event published" and
on; (C) the chronicle's predicate saying yes to the usual winter (`>=`) →
the HistoryText case red three ways: the usual one kept, 3 records for 2,
the record pool one too long.

THE ARM TURNED AGAIN. `Run.Checkpoint`'s control on two worlds identical but
for the flag lost its log half here: the flag now wires a winter that
publishes and takes through the ledger from the first year, so the two LOGS
part as the states did in 18.05. That is the Stream-style "must part"
control on both, arrived two tasks before 18.10 planned it; and
`Population.Warmth`'s payload pin moved from 16 to 24 for the two words.

NO FROZEN DIGEST MOVED: nothing is wired without the flag, the chronicle's
new subscriptions record nothing in a world that publishes no winter, and
the ledger's still and living pins held. Census: 545 sites, unmoved.

### 18.07 AS BUILT, 2026-09-25

**The harvest has a growing season, and the pre-history is measured
alive.** STATUS: PROTOTYPE (Phase 18), headless.

`ProductionSystem::ObserveClimate(const ClimateRules&)`: per region, from the
SAME `ShapeRegionYears` the winter and the view read, over the year just
ended (the season the harvest grew in), `Grow = min(1000, GrowingDays × 1000
/ GrowFullDays)`, and `Kept = (1000 − Cut) × Grow / 1000` at the one line
both the coarse branch and `Reap` read, so the two branches cannot disagree.
Never told, `GrowFullDays 0`, and year 0 are all a full thousand - the world
before. Told in Aelvor and the Atlas beside the winter, behind the option.
`Tools/Atlas --census --climate` prints a `season:` line per peopled region
(growing days, the harvest per mille, coldest, cold sum) after the cause
table; the `LogVaelenClimate` line now counts the great and terrible winters
and the dead of the cold (coarse and person) instead of the two zeros 18.04
left: at 128/120, "hard winters 12835, cold deaths 1581".

`Economy.Production` gains two cases. `TheGrowingSeasonScalesTheHarvestIn
BothBranches`: four worlds from one seed, the season told after the
pre-history so the first turn reaps the same fields under four rules - never
told; GrowFullDays 0, equal to it everywhere to the unit; GrowFullDays twice
the busiest region's 265 growing days, where the busiest region (detailed,
109 houses) reaps 3201 of 6512, half within its houses' rounding, and 28
coarse regions reap their share to the unit; and a growing line of +100,
where all 29 peopled regions reap nothing. `TheFrozenFiguresHoldWithThe
SeasonOff`: told GrowFullDays 0 from the first tick, the 06.02 pins
`VAELEN_PRODUCTION_STOCKS_128 / RATIONS_128 / GRAIN_128` hold.

`Tests/Run/Test_Climate.cpp` (CTest `Run.Climate`, TIMEOUT 3600, COST 6000):
AELVOR 128/300+120 built twice, `Options::Climate` off and on. Measured:
36374 people without the climate, 36032 with (99 %); winters 5148 / 6933 /
5902 by severity, 143 foreseen, 1581 dead of the cold, 60628 timber and
38427 grain taken. By biome, with against without: tundra 1082 of 1580
(68 %), boreal forest 3570 of 3701 (96 %), cold steppe 99 %, the temperate
and warm biomes 97 % to 116 %.

THE PANEL'S PREDICTIONS FAILED ON THE FIRST RUN, and the figures said why.
"No region peopled without is empty with": two emptied - region 3 (26 people,
tundra) and region 80 (32 people, boreal, a coldest of -5) - while their
neighbours kept theirs; after the first divergence the small regions follow
the chaos of small numbers, not the climate. "Cold-biome regions at 55 % of
their capacity or more": the tundra sits far under its capacity WITHOUT any
climate (57 of 234, 26 of 92), so the clause measured the pre-history, not
the winter. And the arithmetic confirms the rest: coarse growth is logistic
at 25 ‰ of the room left, so a yearly drain of d ‰ settles a region at
1 − d/25 of its capacity - 92 % under hard winters, 68 % under great ones,
20 % under terrible ones. The bounds that stand are the ones a world can
answer: no region of a hundred or more emptied; nine tenths of the peopled
regions still peopled; the tundra between 50 % and 90 % of its people
without the climate (two-sided: it pays, and it survives), the boreal forest
and the cold steppe at 80 % or more; and the harvest judged on peopled turns
only (a region settled mid-window has fewer turns to judge) - above zero in
at least half of them, and in all of them where ninety days or more grow.
The world total stays within [80 %, 110 %].

THE SELF-CHECK refuses to conclude over a world without cold: ≥ 3 peopled
regions with a coldest day under −15 °, ≥ 1 great winter, ≥ 1 region reaping
under a full harvest, grain taken > 0. THE PINS, layout-independent:
`VAELEN_CLIMATE_LOG_128 0xc5acefba48cd0fb5`, 12835 great and terrible
winters, 1581 dead of the cold, 38427 grain taken; a zero pin is refused.

THE CONTROL, the row's: `Economy.Winter.AHarshWinterEmptiesTheNorthAndThe
BoundSeesIt` - ColdDeathsPerMille {0, 250, 500, 900} and GrowFullDays 360 -
leaves 10248 people against 19781 calm (51 %) and empties 8 of 29 peopled
regions: the bound and the never-emptied claim would both go red. FAILED ON
PURPOSE: the season applied to the coarse branch only → the season case red
twice, "the busiest region 26 reaped 6512 in full and 6512 at half" and 28
of 29 reaping nothing at +100 where 29 were due.

NO FROZEN DIGEST MOVED: nothing is told without the flag. Census: WORLD +1
(the `Run.Climate` log pin; its three counts are integers the census does
not read); nothing removed.

### 18.08 AS BUILT, 2026-09-25

**The day: the chill of the colony and of the played person, a day at a
time.** STATUS: PROTOTYPE (Phase 18), headless.

Sim/Climate.h: `RegionYearBasis` (the mean-with-variation, the latitude and
the calendar RegionYear shapes a year from), `ColdSumThrough` (the cold sum of
days [0, d], summed in ShapeYear's order, so the last day's is the year's to
the raw value) and `ChillOfDay` - floor(floor(cold sum through today) ×
Exposure / 1000 / DegreeDaysPerChill) minus the same through yesterday: the
exact-sum schedule of `ShareOfDay`, for a cold that falls on the frost days
only. A year of days sums to what the yearly winter (18.06) puts on a person
at the same exposure, to the unit, and a day that is not a frost day takes
nothing. `ColonyDaySystem::ObserveCold(Setup, Warmth, ClimateRules, Exposure,
DegreeDaysPerChill)` chills the colony's living persons by today's share
beside the food; `WinterRules::DailyRegion` already keeps the yearly winter
off them. `DoingRules` gains `WorkChill 6` and `RestWarm 20`, and
`Doings::ObserveWarmth(Warmth, ClimateRules)`: a day of work on a day below
the cold line at the region's centroid (today's date - what the page's "deg
here" reads) chills by WorkChill; a rest warms by RestWarm, floored at warm.
Aelvor tells the verbs the warmth when both Play and Climate are asked for.

`Tests/Population/Test_ColdDay.cpp` (`Population.ColdDay`, 422 checks):
`TheDaysOfAYearSumToTheWintersChillExactly` - five places (the pole 5512
degree-days, tundra 1751, grassland 111, a mild coast 607, the equator 0) at
four exposures (1000, 700, 300, 1): the last day's cold sum IS the year's to
the raw value, the 360 days sum to the winter's chill to the unit, no chill on
a day at or above the line; CONTROL, rule 1: the pole has frost and a chill,
the equator none on any day; the day wraps; zero days or zero degree-days
take nothing. `AColonyIsChilledADayAtATimeAndTheYearAgrees` - AELVOR 128/300,
the coldest peopled region (9: 245 frost days, cold sum 2302) living at the
day at exposure 300: all 301 persons alive through year 301 took exactly 34,
a day at a time; CONTROL, rule 2: the same colony not told the cold chilled
nobody, and its 306 need records and its whole log equal the cold one's.
`Player.Doings.AColdDaysWorkChillsAndARestWarms`: with a line every day is
below, a day's work takes the chill from 0 to 6 and a rest back to 0; with a
line no day is below, the work chills nobody; a world not told the warmth has
none to move.

FAILED ON PURPOSE, three times, restored: (A) each day's deficit floored on
its own instead of the running sum - the pole's year sums to 135 against the
winter's 275, 55 against 192, 0 against 82: the schedule that is not exact
loses the cold of every mild frost day; (B) a chill every day whatever the
temperature - 635 against 275 and 45 chills on days above the line; (C) work
chilling whatever the day - the mild world's person takes 6.

DEVIATIONS FROM THE ROW. The colony's exposure is a rule (1000 unless told):
the fuel the winter takes is the year's, and a day does not know it. The
played person's region is NOT chilled by the day: PlayerDaySystem is in
Player, the winter in Economy, and nothing below Player can tell who is
played, so skipping them in the yearly pass would need a mark the phase does
not have. The played person is chilled at the year's turn like their
neighbours, and by the day only through the verbs. Written down for 18.10's
read and Phase 19.

NO FROZEN DIGEST MOVED: every addition is behind a setter a world without the
climate never calls.

### 18.09 AS BUILT, 2026-09-25

**The tenth door closes at the reader, for free, and bisects alone.** STATUS:
VALIDATED headless (the kernel reader; no engine code involved).

`WorldMap::Serialize`, loading: before `Reset`, `else if (IsReady() &&
WorldGrid{Width, Height} != Bounds) return false;` - without `Ar.Fail()`, so
`LoadSnapshot` answers `WorldShapeDiffers` (Snapshot.cpp tests the archive's
error first and would say `Truncated`) and its rollback puts the target back.
An unset map still takes any image. No digest folds anything new: no image
byte, no trailer, no frozen literal moved (census 0 in every class).

`Run.RefusalsAreTheCachesSafety.TheTenthDoorIsOpenAndPinnedHere` is now
`TheTenthDoorIsClosed`: a begun 16-tile world refuses the 32-tile image by
name, stays 16 wide, its Aelvor still declares 16, and its state digest, log
digest and region count are the ones it had (VT_CHECK_DIGEST_EQ). CONTROL: an
Aelvor that declares everything and has not begun - its map unset - still
takes the image at the kernel door and is 32 wide after, so the check is on
the map's readiness, not on the declaration. `Golden.TheLayoutDigestCannot
TellTwoMapSizesApart` is now `TheDoorTellsTwoMapSizesApartThoughTheDigest
Cannot`: the equality of the two layout digests is still asserted as a fact,
and full-32's image offered to a begun full-16 answers `WorldShapeDiffers`
with full-16 unchanged. ADR-0150's "safe by accident" section amended.

FAILED ON PURPOSE, twice, restored: the door comparing the map with itself
(`Bounds != Bounds`) - the 16-tile world answers `Ok`, is 32 wide after and
its digest moves (b37935003c9dc7ee against 387f0d4c33a1337e); the door failing
the archive as it refuses - the answer is `Truncated`, so the word is seen to
depend on the omission.

Clause (h) of Phase 17's gate said the tenth door was open and would close
"with the re-freeze". It closed alone, for free, as section 25 planned; the
note at line 6551 of this file is now history.

### 18.10 AS BUILT, 2026-09-25

**The switch and the re-freeze, in one commit, its footprint predicted and
printed.** STATUS: VALIDATED headless; the two actors UNVERIFIED (engine).

`Options::Climate = true` (Aelvor.h) and the Atlas's `--climate` on by default,
with `--no-climate` for the world before Phase 18; `Aelvor::Sources()` tells the
view `HasClimate = Given_.Climate`. Both engine actors now declare `WarmthTypes`
after `PolityTypes`, build `WinterSystem` after the stocks
(`RunAfter("Stocks")`, `ObserveSettlements`), tell the harvest the season and
the need system the winter, and the view actor's sources say `HasClimate` and
`HasWarmth` - parsed against the shim, 14 translation units, 0 errors. The two
`OPTIONAL` entries are gone from `check_world_wiring.py`: the four wirings
agree with the climate in all of them. `Test_Golden`'s `OptionsOf` sets
`Climate = false` (the goldens are images of the world before and are never
regenerated); the four CMake drivers that replay a recorded month
(`Gate.cmake`, `ReplayPlayed.cmake`, `ReplayWithoutWiring.cmake`,
`SaveFuzz.cmake`) default to `ERA=--no-climate`, so the engine-recorded months
and the walk replay to their old lines. `Replay.Climate` is new: a thirty-day
stand-in written by `--stand` in the climate world (`aelvor128-climate-stand-
2026-09-25.stream`), replayed with `-DERA=--climate` to four pinned digests;
the same stream replayed with `--no-climate` plays another person. The
container corpus was regenerated by its recorded command (twice, byte for
byte the same) and re-pinned; `host24-16.container` is kept, and is now also
the pre-climate played-16. `Atlas.Runs128Before`, `Atlas.Frozen128Before` and
`Atlas.PanelFrozenBefore` hold the world before under `--no-climate` to the
frame `abc5a5767c6cf9dd` and the page `54787451e65766c1` it had.

RE-FROZEN, with the values beside them: the ADR-0135 frame at 128/120
`abc5a5767c6cf9dd` -> `ec18241b89c3d246` (`Atlas.Frozen128`, `Test_Aelvor`);
the empty page `54787451e65766c1` -> `d7e7149e65ceb69a` (`Atlas.PanelFrozen`,
`Test_Panel`), the played page `703c838ca533a095` -> `777351768a3a4fc6`; the
corpus trailers `d17d7fd9a6f09ea6 / 64d11b40b612581c / 2ec516c4d275ab6f` ->
`a002a2992df640fe / 333beace65e0feaa / a066899eaa656f2e`, and their section
digests. Counted, as be9df8d did: at AELVOR 128/300+120 the climate world has
36032 people against 36374 (99 %), 5148 / 6933 / 5902 winters by severity,
1581 dead of the cold, 38427 grain and 60628 timber taken by the winters; the
empty play's log under the flip is `c5acefba48cd0fb5`, which is exactly
`Run.Climate`'s pin - the default world and the gate's climate world are one.

TESTS THAT TOOK THE CLIMATE WORLD AND NEEDED TO SAY WHICH WORLD THEY MEANT.
Three `Run.Checkpoint` cases on (32, 10+10, lively) worlds found nobody to
take up once the winter was on - demography, not the save - and now name
`Climate = false`; the mismatch case's host is now the one WITHOUT a climate,
and the carried HOST flags read the climate on. `View.Climate`'s
without-a-climate control names the world before and sets `HasClimate` false
explicitly. `Run.Climate`'s baseline names `Climate = false`.

THE CONTROLS. The wiring check with one actor missing the winter prints the
position ("9. WinterSystem ... ProductionSystem") and fails; with it, 4 agree.
FAILED ON PURPOSE: one re-frozen pin with a digit changed (`frame=0x...247`) -
`Atlas.Frozen128` alone red of the five Atlas entries around it.

ALSO FOUND ON THE FLIP'S FIRST BROAD RUN, AND NOT THE FLIP'S: `Politics.Reach`
loaded a 128-tile image over a begun 112-tile world, which 18.09's door now
refuses. 18.09's verification had not run the Politics suite; fixed and pushed
on its own (19b0ebc) before this commit.

The census read against ADR-0154's prediction table is in the ADR: every
moved site predicted, nothing predicted unmoved moved, one prediction wrong in
the safe direction (ViewGate wires its own world and did not move).

FOUND AT THE FLIP, AND FIXED IN IT: `VaelenAtlas --golden` built its worlds
from `Options`' defaults and so wrote three CLIMATE images after the flip - no
entry runs the writer, so nothing was red. It now names `Climate = false`, and
was measured writing the three goldens byte for byte (`cmp`); with the line
turned to `true` all three differ. The Golden README says which era its
images are of.

WHAT THE SEVENTEEN GATES DO NOT SEE. The row planned "the 17 gates re-frozen";
none moved, and not by luck: the twelve system gates wire their own worlds
(the AELVOR seed, not `Run::Aelvor`), and the five recording gates replay
with `--no-climate`. So the seventeen say the world before the winter is
untouched - which is what they are for - and say nothing of the world with
it. The default world is held by `Run.Climate`, `Replay.Climate`,
`Atlas.Frozen128`, `Atlas.ClimateFrozen128`, `Atlas.PanelFrozen`, `Run.Aelvor`
and `View.Panel`, all in every CI leg; `Replay.Climate` joins the gate list
(eighteen from here), because the gate list is what a phase is closed on.

### The Phase 18 gate, read clause by clause on 2026-09-25

Run on the tree of this commit: the clause suites on the gcc debug tree
(33 of 33, 442 s), the touched entries on the gcc release tree (29 of 29), the
seventeen gates on a freshly configured `out/build/linux-clang-debug`.

| clause | state |
|---|---|
| (a) `Kernel.FrozenCensus` | **met** — green; the ADR-0131 commit reported as its known answer, the blind regex's 0 kept as the pre-fix arm (18.01) |
| (b) `Run.Checkpoint`, `Run.Containers`, `Atlas.ContainersRegenerate` | **met, with the trailers moved at the flip as they must** — ClimateDiffers by name, host24-16 adopted by a climate-less host and refused by a climate one, the 26-byte HOST refused; the three regenerate byte for byte. The clause's trailers `d17d7fd9a6f09ea6 / 64d11b40b612581c / 2ec516c4d275ab6f` held through the HOST byte (18.02, measured then) and moved at 18.10 to `a002a2992df640fe / 333beace65e0feaa / a066899eaa656f2e`, in the census; `64d11b40b612581c` survives as host24's |
| (c) nothing moved before the switch | **met for the literals, NOT met as written for the gates** — `frozen_census.py --diff 5292edd 19b0ebc`: 0 removed in every class, 12 added (the 18.04 climate and ground pins, 18.07's log pin, three event-name hashes, six synthetic checker values). The seventeen gates were NOT run at every commit 18.02-18.09: each task ran the suites it touched plus the census, and the gates ran at 18.10. They wire their own worlds (above), so no task of 18.02-18.09 could have moved them without moving a census site - but the clause asked for the run, and it was not made. And one commit of the range left a suite red: 18.09 (3cc1831) left `Politics.Reach` failing until 19b0ebc, because 18.09's verification did not run the Politics suite |
| (d) `Sim.Climate` | **met** |
| (e) `View.Climate`, `View.Frame`, `View.Life`, `View.Panel`, `View.Leaf`, `Atlas.PanelFrozen`, `Atlas.OutputSelfTest` | **met** — the pre-phase frame and panel equal under `HasClimate` off, now named explicitly since the default is on; `Atlas.PanelFrozenBefore` still prints `digest 54787451e65766c1` under `--no-climate` |
| (f) `Population.Warmth`, `Population.Needs`, `Population.ColdDay`, `Player.Doings`, `Player.Hours` | **met, with one deviation written down at 18.08** — the played person is chilled by the year, not by the day |
| (g) `Economy.Winter`, `Economy.Ledger`, `Economy.Production`, `Sim.HistoryText` | **met** |
| (h) `Run.Climate` | **met as re-drawn at 18.07** — the panel's "no peopled region emptied" and "cold regions ≥ 0.55 × capacity" failed on the first measurement and were replaced by two-sided bounds by biome (18.07 AS BUILT has the figures and the logistic 1 − d/25); 99 % of 36374, the log `c5acefba48cd0fb5` pinned, the harsh control empties 8 regions |
| (i) `Atlas.Climate128`, `Atlas.PanelFrozen`, `Atlas.OutputSelfTest`, `Atlas.Frozen128` | **met** — `--expect climate=0x59615fa1f5d24bd1` unmoved through the flip; the Before entries hold the old frame and page |
| (j) `Run.RefusalsAreTheCachesSafety`, `Golden.*` | **met** — `git show --stat 3cc1831 \| grep -c Golden/` → 0, and 0 at 18.10; the three goldens re-written byte for byte by `--golden` |
| (k) the census over the flip | **met** — `--diff 19b0ebc` (18.09 head) `..` this commit: 24 removed, 33 added in 7 files, WORLD −14/+22, RECORD −10/+11, GEN/HASH/CONST/SEED/SYNTHETIC unmoved; row for row against ADR-0154's table, one prediction wrong in the safe direction (ViewGate). Ground `0x8f7f4948f49b6e86` unmoved and still asserted; `git show HEAD -- Tests/Sim/Test_{Climate,WorldGen,WorldPipeline,Hydrology,Regions,Deposits}.cpp \| grep -cP '^-.*0x[0-9a-f]{16}'` → 0; `VAELEN_CLIMATE_LOG` lines removed → 0. `Population.PopulationGate` passes on its old literal with the climate on, because it never had the climate; the recorded months replay to their old lines under `--no-climate` |
| (l) `Kernel.WorldWiring`, `Kernel.EventTypes`, `Kernel.UiFence`, `Kernel.Purity`; `--self-test`; `verify_fast` | **met** — four wirings agree with no OPTIONAL entry for the winter; `verify_fast` clean at this commit and at every commit of the phase; `--self-test`'s counting arm run on the eighteenth entry with the impossible gate appended: `GATES-DONE 1 failing (of 2)`, `SELF-TEST OK: the list can go red` (the full list's arm is the same loop, unchanged) |
| the gates | **met** — `Tools/run_gates.sh linux-clang-debug`: `GATES-DONE 0 failing (of 17)` in 4012 s on a freshly configured `out/build/linux-clang-debug` at this commit's sources; `Replay.Climate`, added as the eighteenth after that run, passed alone through the script (`GATES-DONE 0 failing (of 1)`) |

**Phase 18 is CLOSED headless: eleven clauses met, (c) met for what it
measures and not as written, said above, not re-worded.** The two actors'
climate wiring is parsed against the shim and UNVERIFIED (engine) until
Phase 19's first sitting.

## 26. Phase 19 - WORLD IN 3D: task breakdown

Proposed by a four-angle panel on 2026-09-25 at HEAD `d339068` (18.10). The four angles were engine-contract-first, player-experience-first, kernel-and-view-leaves-first and verification-discipline-first. Three judges scored the plans, each on a separate lens. **The engine-contract angle won two lenses of three**, so it is the spine of this plan. Its strengths:
- the walker is confined to the region the world says the person is in, and crosses only by `Move`;
- the geometry is built in integers in a pure module and digested;
- the shim grows to every Unreal API the phase uses before any of them is relied on;
- no frozen WORLD, GEN or HASH literal moves.

**The discipline angle won the third lens by finding the measurement that decides the phase.** `git diff 867a129 HEAD`, taken over the four engine modules since the last UBT build (15.10, 2026-09-21), holds **410 non-comment lines in 7 files that no compiler has read**. Five of those files still say VALIDATED:
- `VaelenWorldSubsystem.cpp:10`
- `VaelenWorldSubsystem.h:20`
- `VaelenPlayCommands.cpp:14`
- `VaelenViewActor.cpp:3`
- `VaelenAtlasActor.cpp:3`

ENGINE_HANDOFF.md:244-246 says the 16.14 additions carry `UNVERIFIED (engine)`, and they do not. Phase 19 adds dozens of engine APIs this project has never compiled. So the phase opens with instruments that can see that drift. Its first sitting builds the tree as it stands, before any Phase 19 engine line lands, so the first UBT error has one cause and not two.

The measurement that decides the ground is the tile scale. At a height-to-width ratio of 1/1000 (250 m tiles at a quarter of the relief, or 1 km tiles at true relief):
- 0 of the 12,395 adjacent land-tile pairs at 128 are steeper than CharacterMovement's 44.76° floor, and 0 of the 50,490 pairs at 256;
- at 250 m tiles and true relief, 812 pairs at 128 are too steep.

The judges' scores, each on its own lens (grafts listed in the rows that take them):

| lens | engine | player | kernel | discipline | winner |
|---|---|---|---|---|---|
| Feasibility and owner cost | **8.5** | 6.5 | 5.5 | 6 | engine |
| Architecture and determinism | **8.2** | 4.6 | 7.4 | 6 | engine |
| Verification honesty (ADR-0149) | 8 | 5 | 7 | **8.5** | discipline |
| total | **24.7** | 16.1 | 19.9 | 20.5 | engine, 2 of 3 |

Every wrong claim the judges found was re-checked against the file here: 11 on the feasibility lens, 15 on architecture and 12 on verification, with overlaps between the lenses. All of them stand except one: discipline's "VALIDATED" point is right in substance and slightly overstated in wording. The spine had three wrong claims of its own, plus one internal contradiction that no judge caught. All are corrected below.

### The measurement table (every figure re-measured or re-read for this synthesis)

| figure | value at `d339068` | evidence |
|---|---|---|
| Engine code never compiled | 10 files and 556 insertions since the last UBT build. **410 non-comment lines in 7 files**: CheckpointStore .h/.cpp, PlayCommands, Subsystem .h/.cpp, ViewActor.cpp, AtlasActor.cpp. `VaelenViewDrawer.cpp`/`.h` and `VaelenViewActor.h` changed in comments only | `git diff --stat 867a129 HEAD -- Source/Vaelen Source/VaelenPresentation Source/VaelenGame Source/VaelenUI`; `867a129` is "15.10: the gate is met" (2026-09-21) |
| STATUS lines against the truth | 5 files say VALIDATED over that code (lines above). Only `VaelenCheckpointStore.h:17` and `.cpp:10` say `UNVERIFIED (engine)`. ENGINE_HANDOFF.md:105 ("No file … carries STATUS: UNVERIFIED any more") and :244-246 both contradict the tree. The four engine modules hold **28** files | `grep -n STATUS`; `find … -type f \| wc -l` |
| The engine plays the climate world | `Options::Climate = true` (Aelvor.h:105). `Begin` sets Size, Years, Play and Stream only (VaelenWorldSubsystem.cpp:124-128) | read |
| Latent defect | `HeadlessCheck` prints `--climate` when the container has it and nothing otherwise (VaelenWorldSubsystem.cpp:405-408). The Atlas default has been the climate since 18.10 (Main.cpp:516, :734-739), so a pre-climate container prints a check that rebuilds the wrong world | read |
| Elevation unit | metres. The lapse rate is (above sea / 1000) × LapseRate (WorldGen.cpp:524-526). TileView holds Q16.16 (Land.h:70). Land at 128 runs from 0.005 m to **2025 m**, median 644 m; sea tiles run from −6125 m to −0.59 m, so AELVOR's sea level is 0. **MapView carries no sea level** (Land.h:81-89) and **no metres-per-tile exists anywhere** | scratch `p19/a128.json`, `elevationScale 65536` |
| Adjacent land-tile height step | at 128: median 82 / p99 430 / max 724 m over 12,395 pairs. At 256: 47 / 231 / 447 m over 50,490 pairs | python over `tiles.elevation` |
| Pairs steeper than 44.76° (and than 30°) at 128 / 256 | 100 m ×1: 5222 (7771) / 9109. 250 m ×1: 812 (3139) / 339. 500 m ×1: 59 (477) / 0. **1000 m ×1: 0 (21) / 0 (0). 250 m ×0.25: 0 (21) / 0 (0).** 200 m ×0.5: 158 (1038) / 4 | same data; tan 44.76° = 0.9923 |
| Regions | 128: 99 regions, every land tile in one; tiles per region min/median/max 1 / 72 / 157; at most 8 land neighbours (= `MostNear`, Life.h:33); a region plus its neighbours holds at most 981 tiles; 223 river and 298 lake tiles. 256: 126 regions, 1 / 121 / 658, degree 8, ring 4099, 444 river, 1551 lake | same data |
| Buildings in the played world | none. `Infrastructure` appears 0 times in Aelvor.cpp, Tools/Atlas/Main.cpp and both actors. `Work` is Granary/Mill/Smithy/Wall (Buildings.h:44-51); `PlaceInfo.Tile` (Places.h:52) is declared in no wiring. No dwelling exists | grep; read |
| Where a person is | a region and nothing smaller (PersonView Folk.h:50-54; PersonInfo Persons.h:46-49). The drawer invents the spot and says so (VaelenViewDrawer.h:163-172, applied at VaelenViewDrawer.cpp:392-395) | read |
| The move | `Door::Mean` queues (Door.h:65). The day turns at Door.h:80. Only to an adjacent **detailed** region (Doings.cpp:84-90; Near filled at Life.cpp:198-206) | read |
| Climate in the engine | nobody reads it. `TakeClimateView`'s only caller is Main.cpp:3530. `LogVaelenClimate` is printed only in `RunAtlas` (Main.cpp:3538-3545), never by `RunReplay` (:3210-3399) | grep |
| What the subsystem gives out | World, People, Life, Chronicle, Panel (VaelenWorldSubsystem.h:150-154). It holds the ground (.cpp:50, taken at :142) and exposes it to nobody. `TakeAll` (:65-76) takes no ClimateView and no NetView | read |
| Two worlds | `AVaelenViewActor` builds its own world (VaelenViewActor.cpp:372-396); the host plays another (VaelenWorldSubsystem.cpp:118-145). They share the ground and not the people | read |
| Keys | W R E T **S** G K M Tab Space F9 (VaelenPlayerController.cpp:53-63; S = Speak at :57); cursor shown (:64). The page's letters `{'T','W','R','E','M','S','G','K'}` (Panel.cpp:218) are printed into the digested text (:386-387, digest :467). Enhanced Input is enabled (Vaelen.uproject:223; DefaultInput.ini:1-4) and no C++ uses it | read |
| The look of a level camera | `RegionTheCameraIsOver` returns 0 when the camera does not look down (VaelenPlayerController.cpp:142). A look at 0 is recorded as "looking nowhere" (Door.h comment at Look). 15.10 measured that the look changes the world (ROADMAP:4955) | read |
| Plugins, content, map | EnhancedInput and ModelingToolsEditorMode only; **no ProceduralMeshComponent** (Vaelen.uproject:221-233). `git ls-files Content` gives `.gitkeep` alone, and `/Game/M_VaelenTile` (VaelenViewActor.cpp:324) is on one disk. The game map is `/Engine/Maps/Entry` (DefaultEngine.ini:3) | read |
| Shim and module lists | 36 shim files. `Super` is inherited from `AActor`, "exactly right for an actor derived straight from AActor … the day one derives from another … this file is what gets fixed" (Tools/EngineShim/GameFramework/Actor.h:18-26). `ENGINE_MODULES` = 4 (parse_engine_modules.py:56), `UI_MODULES` = {VaelenUI} (:67). **VaelenPresentation is absent from `ExtraModuleNames`** in both targets (Vaelen.Target.cs:15, VaelenEditor.Target.cs:15). CI asserts 13 kernel modules (kernel-ci.yml:135) | read |
| The fence | ROOTS = VaelenUI, and VaelenGame except Private (check_ui_fence.py:70-73). TOKENS refuse `FPlatformTime` :112, `DeltaSeconds` :114, `Tick(` :115. VaelenPlayerController.h:58: "There is NO Tick in this module and there must not be" | read |
| Float in the kernel | **18** `float`/`double` code tokens in VaelenCore (Random.h:78-93, CoreTypes.h:71-72, Random.cpp) and **0** in the other 12 modules. The word "double" also appears in prose in Polities.h:147 and Living.h:24. No purity rule checks this (R0-R7, check_kernel_purity.py:66-73) | token count with comments stripped |
| Frame time on the owner's T400 | from above, over the 13.09 scene: 8.33 ms. **At ground level: 30.4 ms, GPU-bound, 954.8 K prims.** The template map with the HUD and nothing drawn: 28.15 ms (ROADMAP:4641-4644) | read |
| Census at the start | 555 sites: WORLD 192, GEN 14, HASH 247, CONST 15, SEED 15, SYNTHETIC 14, RECORD 58 | `python3 Tools/frozen_census.py --check` |
| Names already taken | `Replay.Walked` (Tests/Run/CMakeLists.txt:195). There are 18 gates today (run_gates.sh:44-47) | read |

### The shape the panel agreed on

- **The walker belongs to the host; the person belongs to the world (ADR-0155).**
  - The capsule's floating-point position is never recorded, never saved and never read by the kernel.
  - A collision fence confines the capsule to the walkable tiles of `LifeView.Region` (Life.h:67): land minus lakes.
  - Leaving takes `M` while facing a `Near` neighbour at the fence. The page's `Press` answers first, then `Mean`, exactly as today (VaelenPlayerController.cpp:217-224).
  - The world moves the person at the day turn. Then the walker is placed on a deterministic arrival tile.
  - The daily look is the walker's region. By construction that equals `Life.Region`, so a shoulder camera never records "looking nowhere".
  - A walk is therefore a stream like 14.10's and 15.10's, and it replays headlessly.
- **No Tick anywhere in our code.**
  - Enhanced Input fires the move handler while a key is held, and CharacterMovement ticks inside the engine.
  - The new actor module, VaelenWalk, is fenced like VaelenUI. On top of that it refuses every call that moves the world.
  - The controller in VaelenUI stays the only caller of the door. This resolves the discipline plan's contradiction, which put a per-tick fence in VaelenUI, and it does not weaken the fence the way the kernel plan's "ticking module" would.
- **Geometry is built in integers from view leaves, in a pure module, VaelenScene (ADR-0156).**
  - It is CMake-built, purity-checked with a new rule R8, digested, and pinned on gcc, clang and MSVC. The Atlas prints it in exactly the format the engine prints.
  - The engine converts int32 to float, uploads the arrays and draws them.
  - Everything the scene invents says so in its header: sub-tile relief, lake surfaces, houses, figure slots.
- **The kernel exposes nothing new, and no view struct changes.** The subsystem gains read accessors, and the page gains a host-chosen key table whose default is byte-identical.
- **Every engine line is composed by the same code the Atlas calls.** It is brought back in a committed log and re-read by a CTest entry (ADR-0159). No engine clause closes by writing in a document.

### What moves, as one paragraph

Nothing of WORLD, GEN or HASH at any commit: the census `--diff` at every task head shows **0 removed in every class**. The additions are new pins in named kinds, each added to the census table by the task that makes it:
- WORLD/terrain, which moves only with the ground;
- WORLD/scene;
- WORLD/sky;
- WORLD/panel, the walk-key page only;
- RECORD/session, the lines brought back from the owner's machine.

The default page keeps its bytes: `VAELEN_PANEL_FROZEN_EMPTY 0xd7e7149e65ceb69a` and `…PLAYED 0x777351768a3a4fc6` (Test_Panel.cpp:35-36), `Atlas.PanelFrozen`, and `Replay.Played`'s `panel 7de2c5faf3cc1813` (Tests/Run/CMakeLists.txt:69) are asserted unchanged in 19.10.

**The gates run at the heads of 19.05, 19.10 and 19.12. The touched suites and the census run at every commit.** This is said in advance because Phase 18's clause (c) promised every commit and was "met for what it measures and not as written" (ROADMAP:7403-7404).

### The breakdown

| Task | What | Verified by (CONTROL, failing on purpose) | Why |
|---|---|---|---|
| 19.01 | **The instruments come first: STATUS drift, a shim ledger, a build ledger and a session reader, each with a known answer in git.**<br>• `Tools/check_engine_status.py` over `ENGINE_MODULES` (parse_engine_modules.py:56). Every file must carry `UNVERIFIED (engine)`, or `BUILT`/`VALIDATED <build-id>` naming a row of the new `Tools/engine_builds.txt` (date, commit built, what ran). The four past builds are entered as RECONSTRUCTED (13.06 on 09-10, 13.09 on 09-14, 14.08-14.10 on 09-16, 15.10 = `867a129`). A file claiming a build whose non-comment tokens changed since that commit is refused by name.<br>• `Tools/check_shim_ledger.py`: every shim declaration carries `// SEEN <build>` or `// BELIEF <task>`, and a BELIEF that no Source file uses is refused.<br>• `Tools/check_session.py`: per sitting, a table of expected line patterns and the headless command that must print each line byte for byte. Logs are committed as `Tests/Run/Sessions/<id>-<date>.log`.<br>• All three run in CTest and in `verify_fast.sh`.<br>• In the same commit: the five files gain the `UNVERIFIED (engine)` mark for their 16.14, 18.02 and 18.10 additions, as ENGINE_HANDOFF.md:244-246 says they already carry; the stale labels are corrected (VaelenUI.Build.cs:6 says "NOT yet run" over a module run on 09-16; VaelenPresentation.Build.cs:3-7 says PROTOTYPE); ENGINE_HANDOFF.md:78's "seventeen frozen gates" becomes eighteen. | `ctest -R '^Kernel\.(EngineStatus\|ShimLedger)$\|^Session\.SelfTest$'`.<br>**Known answers:**<br>• Before re-marking, the status checker names exactly the 5 files of the table.<br>• The ledger's `--diff 867a129 HEAD` lists the declarations added since the last build as BELIEF. Their count is written as a prediction before the first run; the discipline proposer counted 10, from `c146c43`.<br>• The session reader accepts the 2026-09-16 pair (Tests/Run/CMakeLists.txt:68-70) against `--replay aelvor256-2026-09-16.stream --panel --want-bound 0 --no-climate`.<br>**CONTROL:** the three comment-only files are NOT flagged. The checker reads code, not dates.<br>**Failing on purpose, in a temp tree:**<br>• a code token changed in `VaelenHUD.cpp` is refused as stale, while a changed comment is accepted;<br>• an untagged shim declaration is refused with its file:line;<br>• `SEEN` naming an unknown build is refused;<br>• one hex digit changed in a log is refused, naming the column; a missing line is refused as `missing`. | The phase's every claim is "parsed here, seen there", and STATUS is its only record. 5 of 28 files already claim more than was built. The shim is compiled against, so a wrong entry turns CI greener, not redder. ADR-0149: an instrument is guilty until it has failed on purpose, and these have answers in git, as 18.01's did. |
| 19.02 | **The shim grows to the engine contract, `Super` becomes exact, and the module lists are checked.**<br>New shim headers, each naming the UE 5.6 header it stands for, every entry `// BELIEF 19.02`:<br>• `GameFramework/Pawn.h`, `Character.h`, `CharacterMovementComponent.h` (`MaxWalkSpeed`, `SetWalkableFloorAngle`, `bOrientRotationToMovement`);<br>• `Components/CapsuleComponent.h`, `GameFramework/SpringArmComponent.h`, `Camera/CameraComponent.h`;<br>• `ProceduralMeshComponent.h` (`CreateMeshSection_LinearColor`, `ClearAllMeshSections`, `bUseComplexAsSimpleCollision`, `bUseAsyncCooking`, `FProcMeshTangent`); the ISM header split from the HISM one;<br>• `EnhancedInputComponent.h` (`BindAction` with `ETriggerEvent` and a `const FInputActionValue&` handler), `EnhancedInputSubsystems.h`, `InputAction.h`, `InputMappingContext.h` (`MapKey`), `InputActionValue.h`, `InputModifiers.h` (Negate, SwizzleAxis), `Engine/LocalPlayer.h`;<br>• Directional/SkyLight/SkyAtmosphere/ExponentialHeightFog components; `UWorld::LineTraceSingleByChannel` with `FHitResult`; `DECLARE_MULTICAST_DELEGATE`; `FKey` from a name; `UEngine::VertexColorMaterial`.<br>**Exact `Super`:** the stub writer reads `class X_API Name : public Base` and writes a `GENERATED_BODY()` that expands to `using Super = Base; using ThisClass = Name;`.<br>**`Tools/check_modules.py`:** every `Source/*/*.Build.cs` must be in Vaelen.uproject; in both targets' `ExtraModuleNames` or named as an exception; in kernel_modules.txt if and only if it has a CMakeLists.txt; in `ENGINE_MODULES` if and only if it does not. Every plugin a Build.cs names must be enabled. Once its known answer has been shown, VaelenPresentation is added to both targets. | `python3 Tools/test_engine_shim.py && python3 Tools/check_modules.py --self-test && ctest -R '^Kernel\.ModuleLists$'`.<br>**New mutations, each caught:**<br>• `CreateMeshSection_LinearColor` called with 7 arguments;<br>• a `BindAction` handler with the wrong signature;<br>• `MaxWalkingSpeed` misspelt;<br>• `MapKey` on a const context;<br>• `Super::Only()` where `Only` exists on the intermediate base: red under the inherited `Super`, green under the exact one.<br>**CONTROL:** the healthy tree parses first, and the existing mutations are still caught.<br>**Known answer:** on HEAD, `check_modules.py` reports exactly "VaelenPresentation absent from ExtraModuleNames" for Vaelen.Target.cs:15 and VaelenEditor.Target.cs:15.<br>**Failing on purpose:** a temp Build.cs naming ProceduralMeshComponent while the uproject lacks the plugin is named; a module missing from kernel_modules.txt is named. | ACharacter is the first class in the project that does not derive straight from a shim base (Actor.h:18-26). 14.08 cost three defects that nothing headless could see (ENGINE_HANDOFF.md:156-173). The target lists have already drifted without anyone noticing. Instrument first, as 16.01, 17.01 and 18.01 did. |
| 19.03 | **S1: the tree as it stands, built once, before any Phase 19 engine line.**<br>• `HeadlessCheck` prints `--no-climate` when `!Given.Climate` (VaelenWorldSubsystem.cpp:405-408).<br>• A Phase 19 section in ENGINE_HANDOFF.md: what to type and what to bring back.<br>• Tag `p19-s1`.<br>No VaelenScene, VaelenWalk or subsystem addition lands before this sitting. | **Session S1**, first line `git rev-parse HEAD` equal to the tag:<br>(1) the UBT result, and the first error verbatim if any (report it, do not repair it);<br>(2) `Vaelen.View 128 120` → `AELVOR digests: frame ec18241b89c3d246, ground 8f7f4948f49b6e86` (VaelenViewActor.cpp:452-453). This is Phase 18's pending engine line (ROADMAP:7404-7406; ENGINE_HANDOFF.md:50-55);<br>(3) ENGINE_HANDOFF's 16.14 steps (from :240);<br>(4) `Vaelen.Play 128 120 1`, three `Vaelen.Day`, `Vaelen.Stream.Write`: the three LogVaelenPlay lines and a screenshot of the page's Weather row, never yet seen on an engine screen;<br>(5) `stat unit` at ground level over `Vaelen.View 128 120` and over `Vaelen.Play`. This is the baseline for owner question 4.<br>`Session.P19S1` re-reads the committed log: (4) equals `VaelenAtlas --gate <file> --want-bound 0` byte for byte after the prefix.<br>**CONTROL:** copy `Tests/Run/Containers/host24-16.container` into `Saved/Vaelen`, then `Vaelen.Load host24-16`. The check line must say `--no-climate`, and the headless side must adopt it. Line (2) is the Phase 13 VALIDATED path, so a mismatch elsewhere isolates newer code.<br>**Failing on purpose:** the log with one digit changed turns `Session.P19S1` red; the same stream replayed with `--no-climate` must NOT match.<br>**Afterwards:** `engine_builds.txt` gains `s1`, the checker moves the 7 files to VALIDATED `s1`, and the beliefs it exercised become SEEN. | 410 lines from three phases are waiting for a compiler. Landing Phase 19 code first would leave the first UBT error with two possible causes. The defect at :405-408 appears only after 18.10's flip and cannot be seen by parsing. VaelenGame must build before the walk can. |
| 19.04 | **One composer for every engine line, and the replay prints the climate.**<br>• New leaf `Vaelen/View/Proof.h` / `Proof.cpp`: `uint32 ClimateLine(const ClimateLineFacts&, char* Out, uint32 Bytes)`, all or nothing like `Lines` (Panel.h:132-138). The facts are Size, Seed, Day, Year, Season, `ClimateViewStats`, HardWinters and ColdDeaths.<br>• Main.cpp:3538-3545's `printf` is replaced by it.<br>• `RunReplay` (Main.cpp:3210-3399) prints the line at the replay's end when the era is the climate.<br>• Proof.h joins the fence's ALLOWED list (check_ui_fence.py:75-79) and the View.Leaf probe. | `ctest -R '^View\.Proof$\|^Atlas\.Climate128$\|^Atlas\.ClimateFrozen128$\|^Replay\.Climate$\|^Atlas\.OutputSelfTest$'`.<br>• `View.Proof` composes from hand-built stats and requires the literal. With the true stats, the line must end `climate 59615fa1f5d24bd1`, the value `Atlas.ClimateFrozen128` pins (Tests/CMakeLists.txt:132).<br>• `Replay.Climate` gains a required climate line; its three pinned lines are unchanged, because it matches line by line (ReplayPlayed.cmake:60).<br>**CONTROL:** `Atlas.ClimateFrozen128` is unchanged, so the refactor moved no byte; `--no-climate` prints no climate line.<br>**Failing on purpose:** an unsigned writer turns View.Proof red on `-26`. | Phase 18 said the screenshot would be checked against `LogVaelenClimate` (ROADMAP:6613), and no engine code prints it. Composing it once, for both sides, is the lesson of 14.10, where the lines were compared as files. |
| 19.05 | **The ground, built in integers from the ground leaf, in a pure module.**<br>• **Module:** `Source/VaelenScene` (kernel_modules.txt goes to 14, and kernel-ci.yml:135's 13 goes to 14; CMake; Build.cs; uproject PreDefault after VaelenView; both targets; ENGINE_HANDOFF's do-not-fix list at :70-74). The fence gains `("VaelenScene", ())` under the UI rule set, so its includes are Core plus the View leaves only.<br>• **Purity rule R8 no-float** in check_kernel_purity.py: no `float`/`double` code token in any kernel module, comments stripped. VaelenCore's Random and CoreTypes sites are the one named exemption.<br>• **Scale (question 1):** `Vaelen/Scene/Terrain.h`: `SceneScale {CmPerTile 25000, ReliefPerMille 250, Steps 8, SeaFloorCm -5000, RiverCm 300, DetailCm 200}`. That is ratio 1/1000, whose slopes are the 1 km-at-true-relief figures of the table at a quarter of the walking distance.<br>• **The lattice:** a global lattice whose every `Steps`-th point is a tile centre. A land tile's centre Z = Elevation × ReliefPerMille exactly. Sea tiles sit at SeaFloorCm under a sea plane at 0; MapView has no sea level, so the Land flag decides (Land.h:46). Lake tiles are clamped under a lake surface. River centres are lowered by RiverCm. Between centres: integer bilinear, one fixed diagonal split. Detail is hashed from the global lattice point, bounded by DetailCm, and 0 on tile centres. Chunks are 16×16 tiles. Normals come from int64 cross products and are stored as int16. The biome palette is RGBA8, asserted against `BiomeKinds` (Land.h:66).<br>• **What is invented, and says so:** the lake surface is the lowest non-lake land neighbour of the lake's component.<br>• **Functions:** `HeightAt(x, y)` is the same triangle interpolation as the mesh. `PointOfTile`/`TileOfPoint` in int64 cm are half-open and tested against `RegionUnderGround`'s +0.5 (VaelenWorldSubsystem.cpp:219-220). `MeasureTerrain` gives vertices, triangles, z range, steep triangles and a digest.<br>• **Atlas:** `Vaelen/Scene/Lines.h` `TerrainLine`, and Atlas `--scene-terrain R\|all` prints `LogVaelenScene: AELVOR 128 seed 41454c564f52 region R: chunks C, vertices V, triangles T, z [a, b] cm, steep S of E; terrain <hex>`, with `--expect terrain=`. `--scene-dump` plus a standard-library `Tools/scene_preview.py` writes a hill-shaded PNG, so the ground can be looked at on any machine. | `ctest -R '^Scene\.Terrain$\|^Atlas\.SceneTerrain128$\|^Kernel\.Purity$\|^Kernel\.PuritySelfTest$'` on every CI leg, `windows` included (kernel-ci.yml runs the MSVC suite at :156), and the MSVC leg must pin the same digest.<br>**Scene.Terrain**, over every region at 128 and at 256:<br>(1) every land tile centre, outside lakes and rivers, has Z == Elevation × ratio exactly;<br>(2) seam vertices are equal on both sides, and the map built as one chunk set and as a partition gives the same digest;<br>(3) every interior edge belongs to exactly two triangles;<br>(4) triangles steeper than 44.76° are counted and must be ≤ the prediction written before the first run. The tile-pair figure is 0 at 128 and at 256, but a triangle combines both axes, so the prediction says by how much the count may exceed it;<br>(5) `PointOfTile` then `TileOfPoint` is the identity on every tile, and agrees with RegionUnderGround's formula on a 5×5 grid of points per tile, edges included;<br>(6) `HeightAt` at 10,000 seeded points equals an independent triangle interpolation (two instruments);<br>(7) the mesh is built after its world is destroyed.<br>**CONTROL:** ReliefPerMille 0 and DetailCm 0 give every land Z = 0 (the instrument can see relief); `--climate` and `--no-climate` give one terrain digest; ground `8f7f4948f49b6e86` is still printed.<br>**Failing on purpose:**<br>• corners computed per chunk → the seam clause names a lattice point;<br>• the +0.5 dropped (the 15.10 defect) → (5) red;<br>• ratio 1/250 → (4) red with its count (812 pairs at 128);<br>• a `float` planted in a temp VaelenScene → R8 names its file:line;<br>• R8's exemption removed → the 18 VaelenCore sites are named, while the prose "double" in Polities.h:147 and Living.h:24 is not (the comment control). | The ground leaf already carries everything terrain needs (Land.h:44-89), so the kernel exposes nothing. Integers make the geometry digestible on every compiler, so the only float step is the engine's conversion, which is exact below 2^24 cm per axis. The ratio decides slope and the tile size decides pace; both are rules, not kernel facts. |
| 19.06 | **S2: the engine contract, run once before the scene is built on it.**<br>**Engine module `Source/VaelenWalk`, actors only.** Deps: Core, CoreUObject, Engine, ProceduralMeshComponent, VaelenCore, VaelenView, VaelenScene, VaelenGame.<br>• `AVaelenLand`: PMC sections for the played region's chunks and its ring at `Steps`, far land at Steps 1; collision only on the chunks the played region touches; `GEngine->VertexColorMaterial` (believed) unless M_VaelenTile exists.<br>• `AVaelenSky`: directional light, real-time sky light, sky atmosphere and height fog made in C++, because `/Engine/Maps/Entry` has no light.<br>• `AVaelenWalker : ACharacter`: capsule; CMC at 44.76° and 500 cm/s; a 300 cm spring arm with `bUsePawnControlRotation`; a camera. **No Tick override.**<br>**VaelenUI:**<br>• `AVaelenWalkController : AVaelenPlayerController`: Enhanced Input Move/Look actions and a mapping context **made at runtime** (Z/Q/S/D and the arrows with Swizzle/Negate, Mouse2D), added through `UEnhancedInputLocalPlayerSubsystem`. The handler calls `AddMovementInput`. Verbs are not bound in walk mode until 19.10.<br>• `AVaelenWalkGameMode` uses that controller, the walker and AVaelenHUD.<br>**VaelenGame:**<br>• `Ground()`, which exposes the map already held (.cpp:50);<br>• `Climate()` and `Net()`, taken in `TakeAll` once a day;<br>• `OnViewsTaken`, broadcast after `Held->TakeAll()` in Begin (:143) and AdvanceDay (:287);<br>• the climate line through Proof.h, printed by `Vaelen.Play` and `Vaelen.Day`. Its facts come from Private, which may name Run (check_ui_fence.py:64-65).<br>• Console: `Vaelen.Walk <size> <years>` begins with the daily cadence and possesses the walker at the played region's centroid tile (Frame.h:39). `Vaelen.Probe N [biasMm]` compares N line traces with `HeightAt`.<br>**Tools:** ROOTS gains `("VaelenWalk", ())` with the UI tokens **plus** per-root tokens refusing `Mean(`, `Watch(`, `AdvanceDay(`, `TakeSomebodyElse(`, `Save(`, `Load(`. `UI_MODULES`, `ENGINE_MODULES`, the uproject (module plus PMC plugin) and both targets gain VaelenWalk. | **Headless:** `Tools/verify_fast.sh` (the parse includes VaelenWalk) and `ctest -R '^Kernel\.(UiFence\|UiFenceSelfTest\|ModuleLists\|EngineStatus\|ShimLedger)$'`. Self-test witnesses: a `Tick(` in a copy of VaelenWalk is refused; `Mean(` in VaelenWalk is refused; the prose control "Meaning … Ticker" passes. New files say `UNVERIFIED (engine)`, as the checker requires.<br>**Session S2** (tag `p19-s2`):<br>(1) rev-parse;<br>(2) UBT;<br>(3) `Vaelen.Walk 128 120` → the LogVaelenScene terrain line for region R, and `LogVaelenClimate`;<br>(4) `Vaelen.Probe 64` → `max \|trace−builder\| X cm, misses M`;<br>(5) Z, Q, S, D pressed once each → four `LogVaelenWalk: key <FKey> -> move (x,y)` lines;<br>(6) walk up the steepest triangle the line names;<br>(7) `stat unit` at eye level and from 30 m;<br>(8) two screenshots.<br>`Session.P19S2` requires (3) to equal `VaelenAtlas --size 128 --years 120 --scene-terrain R` and the Atlas climate line byte for byte, and (4) ≤ 1 cm with 0 misses.<br>**CONTROL:** `Vaelen.View 128 120` in the same sitting.<br>**Failing on purpose, in the engine:** `Vaelen.Probe 64 50` offsets every trace by 5 cm and must print a max of 5.0. A probe that cannot fail is not a probe. | Every API the phase rests on runs once, early: PMC and its complex collision under CMC, mapping contexts made without assets, ZQSD on AZERTY (believed: UE's letter keys follow the layout), a lit sky in a map with no light, and the vertex-colour material. If any fails, 19.07-19.10 still stand headless, and only the engine side is redesigned. |
| 19.07 | **The fence and the walk contract, proven headless: the body is not an input.**<br>`Vaelen/Scene/Fence.h`:<br>• `WalkableTiles(Map, Region)`: the region's land minus Lake;<br>• `BuildFence`: edges between walkable and non-walkable tiles, merged into closed loops, emitted as 4 m collision-only quads;<br>• `Arrival(Map, From, To, Point)`: the walkable tile of To nearest the point, ties by index;<br>• `Inside`;<br>• `RegionAt(Map, Scale, Xcm, Ycm)`;<br>• `CrossingOf(Map, Life, Point, Yaw)`: the region across the fence ahead, **only if it is in `Life.Near`** (Life.h:115), otherwise 0 with a reason;<br>• `PlaceAfterDay(Map, Before, After, Point)`.<br>New `Tests/Run/Test_Walk.cpp` (CTest `Run.Walk`) is an engine-free host: Aelvor with Play, Stream and Climate; a Door; a body stepped in fixed sub-tile steps through the fence. It follows the controller's order (M → `CrossingOf` → `Press` → `Mean` only on None, VaelenPlayerController.cpp:217-224) and the subsystem's order (`Look(RegionAt(body))`, then `Day()`, VaelenWorldSubsystem.cpp:283-285), then `PlaceAfterDay`. It writes the stream and replays it with `Run::Replay` (Door.h:164), as `Door.TheEngineHostsOwnOrderReplaysToItself` does (named at VaelenWorldSubsystem.cpp:277).<br>Atlas `--walk3d <script>` writes the same kind of stand-in stream. | `ctest -R '^Scene\.Fence$\|^Run\.Walk$'`.<br>**Scene.Fence**, every region at 128 and 256:<br>• loops closed;<br>• every edge separates walkable from non-walkable;<br>• the perimeter counted independently from the grid equals the edge count (two instruments);<br>• `Arrival` lands inside To, next to From when they share a border;<br>• `Inside(PointOfTile(t))` if and only if t is walkable.<br>**Run.Walk:** the replay equals the host on four digests with Wrong 0.<br>**CONTROLs:**<br>(a) two walks with the same crossings on the same days and different paths inside the regions give **byte-identical** encoded streams and equal digests;<br>(b) M at a non-Near border answers TooFar from the page, and the stream is byte-identical to the walk that never tried;<br>(c) a Move with too few hours answers Costly and records nothing;<br>(d) every recorded look equals that day's `Life.Region`.<br>**Failing on purpose:**<br>• one crossing dropped → the life digest differs;<br>• a look taken from a hashed position → (a) red;<br>• lakes counted walkable → Scene.Fence names the 298 / 1551 lake tiles;<br>• `PlaceAfterDay` skipped → (d) red. | Orders apply at the day turn (Door.h:80), so this is the whole "second source of truth" risk, closed by a test rather than a promise. The look changes the world (ROADMAP:4955), and a level camera records region 0 (VaelenPlayerController.cpp:142). Near lists every border: degree ≤ 8 at 128 and 256, and MostNear is 8. |
| 19.08 | **Towns, houses, roads and figures: what the scene invents, from what the views hold.**<br>`Vaelen/Scene/Layout.h` `BuildLayout(Map, WorldView, NetView, PeopleView, LifeView, Scale, Day, SceneLayout&)`:<br>• a square at `CentroidTile` where `Settlement != 0` (Frame.h:39, :44);<br>• one house per distinct living family in the region (`PersonView.Family`, Folk.h:54; `IsAlive`, :87), plotted from `HashCombine(Seed, Family)`. A family yields only to lower-indexed families, so a house never moves when a later family appears or dies. Regions not detailed get ⌈People/5⌉ houses;<br>• rejection on sea, river, lake, off-region, outside the fence, or slopes over 20° (`HeightAt`);<br>• roads by integer A* over walkable tiles between the centroids of open routes (Net.h:40), ties broken on tile index;<br>• the colony pit where `ColonyIn` finds one (Net.h:91);<br>• figures for every living person of the drawn detailed regions except the played person, at a slot from `HashCombine(Identity, Day)` (VaelenViewDrawer.cpp:392-395's rule, made integer and daily), with Company members flagged (Life.h:120);<br>• `AimAt(layout, point, yaw)`: the nearest Company figure within 3 m and ±30°, ties broken by index.<br>The header says in capitals what is invented (VaelenViewDrawer.h:163-172's rule). `LayoutLine`; Atlas `--scene-layout`. | `ctest -R '^Scene\.Layout$\|^Atlas\.SceneLayout128$'`:<br>• nothing on water, a lake, another region or an unwalkable slope; no two house boxes overlap;<br>• houses == distinct living families counted independently from PeopleView (two instruments); figures == the living in the drawn regions minus one;<br>• day d and d+1 differ in figure slots, and the same day twice is identical;<br>• removing the highest-indexed family moves no other house;<br>• it is built after the world is destroyed;<br>• AimAt picks the nearer of two, never one behind, never someone outside Company.<br>**CONTROL:** an empty PeopleView gives 0 houses and 0 figures with the terrain still built; Settlement 0 gives no square.<br>**Failing on purpose:** no water rejection → houses on the 223 river and 298 lake tiles; a slot from Identity alone → the d/d+1 case red; houses seeded by rank → the stability case red. | The simulation holds no house (Buildings.h:44-51), holds its works in a module no world wires, and places people by region only. An invented position is honest only if it is a function of the views, the same on both machines, and stable under births and deaths. |
| 19.09 | **The cold and the heat can be seen: snow, grass, sun, breath.**<br>`Vaelen/Scene/Sky.h`:<br>• `SnowOf(TileClimate)`: the Frost flag is required (Climate.h:25); 255 at `Now` ≤ −5, a ramp to 0 at 0;<br>• `GrassOf`, from the Growing flag;<br>• both blended into the terrain vertex colours in integers;<br>• `SunOf(Life, row)`: azimuth and elevation in tenths of a degree from `Awake`/`Spent` (Life.h:81-82) and `Season` (:86), from an integer sine table at the played region's centroid row. **The world's hours, never a frame clock**;<br>• Breath when `Degrees < 0` (Life.h:100) and Shiver from `Chill` (:101).<br>`SkyLine`. Atlas `--replay … --scene` prints the terrain, layout and sky lines at the replay's end. | `ctest -R '^Scene\.Sky$\|^Atlas\.SceneSky128$'`:<br>• snow tiles == `ClimateViewStats.Frost` over the window (Climate.h:60; two instruments);<br>• days 135 and 315 differ on every chunk away from the equator rows;<br>• the sun rises, then falls, over Spent 0..Awake; the summer noon sun is higher than the winter one on the same row.<br>**CONTROL:** an empty ClimateView gives exactly 19.05's colour digest and no snow.<br>**Failing on purpose:**<br>• snow from `Winter` instead of `Now` → the day-135 case red;<br>• an hour from `Tick % 24` → the "moves only when hours are spent" case red;<br>• a frame-clock sun planted in VaelenWalk → `Kernel.UiFence` refuses it (check_ui_fence.py:112-114). | « froid chaud et tout doivent s'afficher ». Today only the HUD's text row shows the climate, and the leaf built for this (Take.h:134) has no engine reader. The world has no clock inside a day (ADR-0138). |
| 19.10 | **The keys belong to the host, and the page says them.**<br>• Panel.h gains `PanelKeys {uint8 Keys[PanelVerbs];}`. `DefaultKeys` is Panel.cpp:218's table. `WalkKeys` is the same with **Speak on 'F'** (question 2).<br>• A `TakePanel(…, const PanelKeys&, Out)` overload; the four-argument form uses DefaultKeys.<br>• `ValidKeys(keys, reserved)` refuses duplicates and reserved letters, naming the letter.<br>• Atlas `--keys XXXXXXXX` is told, not read, like `--want-bound`, and reaches the drivers through `MORE` (ReplayPlayed.cmake:33).<br>• The subsystem holds the host's keys, and every retake uses them.<br>• `AVaelenPlayerController` binds the eight verbs from `Panel().Verbs[i].Key` instead of eight literals (VaelenPlayerController.cpp:53-60). | `ctest -R '^View\.Panel$\|^Atlas\.PanelFrozen$\|^Atlas\.Keys128$\|^Replay\.Played$'`.<br>**CONTROL:** with DefaultKeys, Test_Panel.cpp:35-36's pins, `Atlas.PanelFrozen` and `Replay.Played`'s `panel 7de2c5faf3cc1813` are unchanged under `VT_CHECK_DIGEST_EQ`, and census `--diff` shows 0 removed.<br>• The WalkKeys page differs in exactly one row (`[F] speak`) and gets a new WORLD/panel pin.<br>• `Atlas.Keys128`: one stream replayed with and without `--keys` differs **only** in the panel digest; state, log and life are equal.<br>**Failing on purpose:** `ValidKeys("TWREMSGK", "ZQSD ")` is refused, naming S; composing while ignoring the table turns the one-row case red; one byte of DefaultKeys changed turns `Atlas.PanelFrozen` red. | S is Speak (VaelenPlayerController.cpp:57), and the page prints its letter into digested text (Panel.cpp:386-387). Renaming it in place would move every panel pin, including two that came off the owner's machine. A table the host chooses moves none. Binding from the page makes 14.09's "cannot drift" true instead of eight literals. |
| 19.11 | **S3: the world drawn is the world built, in both seasons.**<br>`AVaelenScenery` (VaelenWalk) draws the layout as ISMs from `/Engine/BasicShapes`:<br>• houses: Cube plus Cone, with collision;<br>• figures: Cylinder plus Sphere, NoCollision, Company figures distinct;<br>• the square, the roads, the pit.<br>`AVaelenLand` repaints snow and grass. The sun comes from `SunOf`. The sea plane is at 0 and the lake planes at their invented surfaces. The fence is a collision-only section. Everything rebuilds on `OnViewsTaken`, **never on a frame**, and the walker is put back by `PlaceAfterDay`, counted.<br>The walk controller uses WalkKeys:<br>• M at the fence → `CrossingOf`, with Tab as fallback;<br>• Speak, Give and Take → `AimAt`, with Tab as fallback;<br>• Space turns the day with the look = `RegionAt(walker)`;<br>• one line a day: `LogVaelenWalk: day D tile T region R life L looked K`.<br>`Vaelen.Scene` prints the three LogVaelenScene lines. | **Session S3** (tag `p19-s3`):<br>• `Vaelen.Walk 128 120`, `Vaelen.Scene`, `Vaelen.Day 10`, `Vaelen.Scene`, `Vaelen.Stream.Write`;<br>• days into the first frosts: a screenshot and `Vaelen.Scene`; a summer screenshot;<br>• `stat unit` at eye level in the settlement with the HUD on;<br>• four walks into the fence, each printing `blocked`.<br>`Session.P19S3`: `VaelenAtlas --replay <S3 stream> --panel --want-bound 0 --stream --keys TWREMFGK --scene` prints the Scene, Climate and Play lines **byte-identical as files**, and every LogVaelenWalk line has region = life, with looked = the previous line's region (19.11b: the look is taken before the turn, so on a crossing day the three cannot be equal). The instance counts drawn equal the counts in the layout line.<br>**CONTROL:** `Vaelen.View 128 120` in the same sitting.<br>**Failing on purpose (headless):** the same replay with the scene day offset by one prints a different layout digest; a log with one looked ≠ region is refused. | The map the owner walked over in 14.10 and 15.10 was another world instance (VaelenViewActor.cpp:372-396 against VaelenWorldSubsystem.cpp:118-145). A world one walks through must be the played one, read only through the subsystem's leaves. |
| 19.12 | **S4: a life on foot, replayed by nobody, and the gate.**<br>• The stream is checked in as `Tests/Run/Streams/aelvor128-onfoot-<date>.stream`. The climate stand-in stays as its headless twin, and Streams/README.md:285-291 is amended to say so.<br>• `Replay.OnFoot` (ReplayPlayed.cmake, `-DERA=--climate`, `-DMORE="--stream --keys TWREMFGK"`) and `Run.Gate.OnFoot` become gates 19 and 20 in run_gates.sh:44-47. The name is `OnFoot`, not `Walked3D`: `^Replay\.Walked` would also match the taken `Replay.Walked`.<br>• `Vaelen.Stream.Write` adds `LogVaelenWalk: N days on foot, C crossings, R refused, A aimed, F fence contacts, P put back`.<br>• STATUS is closed by the checker, not by hand. ENGINE_HANDOFF gets a Phase 19 section; ARCHITECTURE's module map is updated; ADR-0155 to ADR-0159 are applied. | **Session S4** (tag `p19-s4`): `Vaelen.Walk 128 120`, at least 30 days:<br>• every verb at least once;<br>• at least 2 crossings by M at the fence and at least 1 refused crossing (TooFar, no record);<br>• at least 1 Speak aimed at a figure (not with Tab);<br>• days into winter;<br>• `Vaelen.Stream.Write`, and a screenshot whose last page row is the panel digest, and `stat unit`.<br>`ctest -R '^Replay\.OnFoot$\|^Run\.Gate\.OnFoot$\|^Session\.P19S4$'`: the replay gives `N of N answered identically, D of D days`, both lines are byte-identical, P == 0, C ≥ 2, A ≥ 1.<br>**CONTROL:** Replay.Played, Lived and Climate are unchanged; the replay without `-DERA=--climate` must fail; without `--keys` it differs only in the panel.<br>**Failing on purpose:** one recorded look's region edited in a copy → a different state digest; one life digit changed turns `Replay.OnFoot` alone red; `run_gates.sh --self-test` is still red. | The world is a function of what came through the door (Door.h:9). The walker's path is not recorded, so no frame rate can reach the world. Phase 18's "the first walk recorded WITH a winter is Phase 19's first sitting" is paid here. |

### The sittings, in one table

Four sittings are planned, one per engine task. The budget is six, because 14.08 needed three fixes that nothing headless could see: a failed build becomes a repeat sitting of the same task. Every sitting opens with `git rev-parse HEAD` equal to its tag, and its log is committed and re-read by `Session.P19Sn`.

| sitting | task | decisive because | compared against |
|---|---|---|---|
| S1 | 19.03 | 410 unbuilt lines get one cause; Phase 18's and 16.14's engine lines close; the frame-time baseline | `Vaelen.View`'s `ec18241b89c3d246 / 8f7f4948f49b6e86`; `--gate <stream>`; the host24 load says `--no-climate` |
| S2 | 19.06 | PMC, CMC, runtime Enhanced Input, C++ sky and ZQSD on AZERTY run once before four headless tasks build on them | `--scene-terrain R`; the Atlas climate line; the probe ≤ 1 cm, with the forced 5.0 |
| S3 | 19.11 | the engine draws exactly the scene the builders built, from the played world, summer and winter | `--replay <S3> --scene --keys …`, as byte-identical files |
| S4 | 19.12 | a life played on foot is a stream and replays exactly | `Replay.OnFoot`: four digests |

### The gate

Fourteen clauses, each naming a command. `<19.xx head>` is the commit that closes that task. The gates run at the heads of 19.05, 19.10 and 19.12; the touched suites and the census run at every commit.

| clause | command |
|---|---|
| (a) the instruments have failed on purpose and hold their known answers: the 5 files, the 3 comment-only controls, the ledger's predicted beliefs, the 2026-09-16 pair, VaelenPresentation's missing target entry, the exact-`Super` mutation | `ctest -R '^Kernel\.(EngineStatus\|ShimLedger\|ModuleLists)$\|^Session\.SelfTest$' && python3 Tools/test_engine_shim.py && python3 Tools/check_modules.py --self-test` |
| (b) S1: the tree as it stood was built; the ADR-0135 pair came from the engine; the host24 check says `--no-climate`; the stream replays | `ctest -R '^Session\.P19S1$'` |
| (c) one composer: the Atlas refactor moved no byte, and the replay prints the climate | `ctest -R '^View\.Proof$\|^Atlas\.ClimateFrozen128$\|^Replay\.Climate$'` |
| (d) the ground: exact centres, seams, watertight, partition-free, steep triangles within the prediction, one point↔tile arithmetic, R8 with its exemption, the same digest on MSVC (CI run id written in) | `ctest -R '^Scene\.Terrain$\|^Atlas\.SceneTerrain128$\|^Kernel\.Purity$\|^Kernel\.PuritySelfTest$'` on every CI leg |
| (e) S2: terrain and climate lines byte-equal, probe ≤ 1 cm with 0 misses, the forced bias printing 5.0, four ZQSD lines | `ctest -R '^Session\.P19S2$'` |
| (f) the body is not an input: closed fences, perimeter by two instruments, byte-identical streams for two wanderings, TooFar and Costly recording nothing, look = life every day | `ctest -R '^Scene\.Fence$\|^Run\.Walk$'` |
| (g) the layout invents only for what exists: nothing on water or off-region, houses == families, stable under a later death, AimAt inside Company | `ctest -R '^Scene\.Layout$\|^Atlas\.SceneLayout128$'` |
| (h) the cold is seen: snow tiles == frost tiles; no climate, no snow; the sun follows the hours | `ctest -R '^Scene\.Sky$\|^Atlas\.SceneSky128$'` |
| (i) the keys are the host's: default page digests unmoved; walk page one row apart; `--keys` moves only the panel | `ctest -R '^View\.Panel$\|^Atlas\.PanelFrozen$\|^Atlas\.Keys128$\|^Replay\.Played$'` |
| (j) the fences and the wirings: VaelenScene and VaelenWalk fenced, with a planted `Tick(` and `Mean(` refused; the parse clean; the four wirings untouched | `python3 Tools/check_ui_fence.py --self-test && ctest -R '^Kernel\.(UiFence\|WorldWiring)$' && Tools/verify_fast.sh && git diff --quiet d339068 HEAD -- Tools/check_world_wiring.py Source/VaelenRun/Private/Aelvor.cpp` |
| (k) S3: the drawn scene is the built scene in both seasons; four `blocked` lines; region = life on every line, looked = the region of the line before | `ctest -R '^Session\.P19S3$'` |
| (l) S4: a walked life replays identically, P == 0, C ≥ 2, A ≥ 1 | `ctest -R '^Replay\.OnFoot$\|^Run\.Gate\.OnFoot$\|^Session\.P19S4$'` |
| (m) nothing frozen moved; nothing claims more than was built; the gates green and still able to go red | `python3 Tools/frozen_census.py --diff d339068 <19.12 head> && python3 Tools/check_engine_status.py && python3 Tools/check_shim_ledger.py --expect-beliefs 0 && Tools/run_gates.sh linux-clang-debug && Tools/run_gates.sh linux-clang-debug --self-test` |
| (n) frame time at eye level in the settlement at 128 meets the owner's target (question 4) and is not worse than S1's ground-level baseline | `python3 Tools/check_session.py p19-s4 --frame-target <Q4> --baseline p19-s1` |

### What is NOT in Phase 19, and why

- **Buildings the simulation holds (granary, mill, smithy, wall; places on tiles).**
  - VaelenInfrastructure is wired in none of the four wirings (Aelvor.cpp:63-107; grep gives 0).
  - Wiring it adds types and systems to every played world, which moves every WORLD digest, and needs a HOST byte. It is a switch-and-flip pair like 18.02/18.10.
  - Even wired, it holds no house (Buildings.h:44-51). This is question 7.
- **A kernel position for people below the region.** It would change `PersonInfo` and every state digest, and as an input the stream format too. Positions are invented and say so (ADR-0156).
- **Travel within a day, or an automatic day.** A move lands at the day turn (Door.h:80), and the fence refuses clocks (check_ui_fence.py:112-114). This is question 8.
- **Skeletal characters, animation blueprints, the Mannequin, Landscape, Nanite, World Partition.** These are content, nothing headless can check them, and `Content/` holds `.gitkeep` alone. Figures are engine basic shapes. These are questions 5 and 6.
- **NPCs walking.** Cosmetic motion needs a frame clock. Figures change place once a day.
- **A water leaf (lake spill level, flow, river width).** MapView has no sea level and TileView no spare byte (Land.h:68-76). Lake surfaces are invented from the lowest shore, and AELVOR's sea sits at 0 by measurement. A `WaterView` leaf would move no digest and can come when flowing rivers are wanted.
- **A fifth wiring, or moving the Phase 13 actors onto the live world.** The scene reads only the subsystem's views, and the map actors stay the map.
- **Saving the walker's position.** It is host state; on load, the walker arrives at `Arrival` on the played region.
- **Re-recording the 09-16 and 09-21 months.** They stay `--no-climate` replays; the first climate month is 19.12's.
- **New verbs, combat, inventory.** The eight verbs are fixed (Panel.h:43).

### Open questions only the owner can answer

1. **Scale.** No tile size exists anywhere, and slope depends only on the height-to-width ratio.
   - The proposal is 250 m tiles at a quarter of the relief: 0 unwalkable tile pairs at 128 and 256, 21 steeper than 30° at 128. A median region (72 tiles, about 8.5 across) is about 2.1 km, some 7 minutes at 5 m/s.
   - The same slopes come from 1 km at true relief, at four times the walking distance.
   - 200 m at half relief gives 158 unwalkable pairs at 128.
2. **Keys.**
   - ZQSD and the arrows move and the mouse looks.
   - In walk mode, Speak moves from S to F.
   - Space still turns the day, so there is no jump.
   - Are these the letters? Should QWERTY WASD also be bound, knowing that W is Work?
3. **Crossing.** An explicit M at the fence (proposed), or an automatic Move when the walker presses into a `Near` region? Either way it lands at the day turn.
4. **Frame-time target at ground level on the T400.** The measured baselines are 30.4 ms over the 13.09 scene, and 28.15 ms for the template map with the HUD alone (ROADMAP:4641-4644). The spine's "≥ 60 fps" was not a measured possibility.
5. **Content in git.** M_VaelenTile lives on one disk. May `.uasset` files be committed (Git LFS?), or should Phase 19 stay asset-free, with `VertexColorMaterial` and the basic shapes?
6. **Animated characters** (the UE5 Mannequin and its Animation Blueprint): a sitting in Phase 19, or a phase of their own?
7. **Wire VaelenInfrastructure into the played world?** It is its own re-freeze of every WORLD digest, plus a HOST byte, after this phase.
8. **Should time pass while you walk** (a day every N minutes, recorded as DayTurned), or should the day stay on a key?
9. **Start mode.** Should the game open in the walker (`AVaelenWalkGameMode`) or on the Phase 13 map?
10. **Phase 18's question 2, now pressing.** Should `StreamHeader` carry an era word? Every Phase 19 walk is a climate world, and the replay drivers default to `--no-climate` (ReplayPlayed.cmake:29-30).

### What this plan corrects in the record

- **Section 24 and ROADMAP:89 say "buildings from Infrastructure".** No wiring declares any Infrastructure type (grep gives 0; Aelvor.cpp:63-107), and no dwelling exists (Buildings.h:44-51). Houses are drawn from families, and say so.
- **"Terrain from `TileGrid` and `Hydrology`" needs no kernel reach.** MapView carries elevation in metres and the River/Lake flags (Land.h:44-89). **"Persons as characters":** a person has a region and nothing smaller (Folk.h:50-54).
- **Phase 18 (ROADMAP:6613) says it ships "the LogVaelenClimate line the screenshot is checked against".** No engine code prints that line or takes a ClimateView (the only caller is Main.cpp:3530), and `--replay` never prints it (Main.cpp:3210-3399). 19.04 and 19.06 add both.
- **ROADMAP:89's "100+ fps"** was read from above: 8.33 ms in the editor viewport. At ground level the scene costs 30.4 ms, GPU-bound, and the template map with the HUD alone costs 28.15 ms (ROADMAP:4641-4644).
- **Engine STATUS claims more than was built.**
  - ENGINE_HANDOFF.md:244-246 says the 16.14 additions carry `UNVERIFIED (engine)`, and they do not.
  - ENGINE_HANDOFF.md:105's "no file carries UNVERIFIED any more" is stale (VaelenCheckpointStore.cpp:10).
  - The two actors say VALIDATED over the 18.10 changes, while ENGINE_HANDOFF.md:55 says they are UNVERIFIED.
  - ENGINE_HANDOFF.md:78 says seventeen gates; there are eighteen.
  - VaelenUI.Build.cs:6 and VaelenPresentation.Build.cs:3-7 claim less than was run.
  - No commit is recorded beside any UBT result.
- **VaelenWorldSubsystem.cpp:405-408 prints a wrong headless check** for a pre-climate container since 18.10. Fixed in 19.03.
- **The targets' `ExtraModuleNames` omit VaelenPresentation** (Vaelen.Target.cs:15, VaelenEditor.Target.cs:15). Nothing checked it; 19.02 does.
- **"No float in the kernel" is a convention.** VaelenCore holds 18 code tokens (Random.h:78-93, CoreTypes.h:71-72), so the player plan's whole-kernel R8 would be red at HEAD. The 19.05 rule names the exemption.
- **VaelenViewDrawer.h:67-72 counts TileView units as metres.** TileView is Q16.16 (Land.h:70). The highest land, about 2025 m, is about 1.3 × 10⁸ units.
- **Section 24's "one session per task"** holds. Measured by task, it means 8 headless tasks of 12 and 4 sittings.
- **The panel's own wrong claims, corrected here:**
  - The player plan put S/Speak at VaelenPlayerController.cpp:34 and the bindings at :30-40; they are at :57 and :53-63. It put RegionTheCameraIsOver at :91-115 (it starts at :117) and Tab-cycling at :160-163 (it is at :100-113).
  - TileSize is at VaelenViewDrawer.h:64, not :223. The invented-position rule is at :163-172, not :322-331; the engine plan made this mistake too. The file has 205 lines.
  - Folk.h has 117 lines, and the cited :135-174, :234 and :267 do not exist: Family is at :54 and IsAlive at :87. Frame.h has 127 lines: Settlement is at :44, not :224. View Climate.h has 69 lines: Frost is at :25 and TileClimate at :30, not :141-179. Net.h has 104 lines: ColonyView is at :54, not :282-288.
  - The discipline plan's "29 files" is 28. Its per-tick `Walk::Fence` inside VaelenUI contradicts check_ui_fence.py:115. Here the fence is collision geometry and the check runs on `OnViewsTaken`.
  - The engine plan had four defects:
    - its corner-mean terrain could not pass its own clause (1), because a tile centre would be a weighted mean of nine tiles;
    - its S3 replay would have differed on the panel digest without `--keys`;
    - its accessors omitted `Net()`, which the layout needs;
    - its "≥ 60 fps" was a hard clause with no measurement behind it.
- **ADR-0155 to ADR-0159 are written in `Docs/DECISIONS.md` as PROPOSED**, each applied by the task that names it.

### Found after the Phase 18 close, on CI run 297

Six entries were red on every release leg: `Atlas.Inspect.{bare-16, played-16,
full-32}` and `Atlas.Causes.{bare-16, played-16, full-32}`. They pin what the
inspector and the cause census read out of the container corpus, which 18.10
regenerated in the climate world - and neither family was in 18.10's
verification set (the gate clauses named `Run.Containers` and
`Atlas.ContainersRegenerate`, which were green). Re-pinned with the corpus's
own figures; full-32's census moved from 7 caused events of 577 (1.21 %) to 49
of 701 (6.99 %) - the winter's cause edges, foreseen -> winter -> stores taken
and dead of the cold - and its widest fan-out from 1 to 2. `host24-16` kept its
old lines: it is the world before. The lesson is 18.10's clause (k): "the census
diff equals the table" measured the literals; these were pins written as prose
in CMake strings, which the census reads only when they are sixteen hex digits.

### 19.01 AS BUILT, 2026-09-25

**The instruments first: every engine STATUS held to a build, every shim
belief counted, every sitting closed by a log CTest re-reads.** STATUS:
VALIDATED headless (the instruments); what they measure is the engine's.

BUILT. `Tools/engine_builds.txt`, five rows, all RECONSTRUCTED from the
commits that reported them (b0907 83f878e, b0910 7f4fd51, b0914 bca6745,
b0916 9059709, b0921 867a129) - no sitting before Phase 19 printed its commit.
`Tools/EngineBuilds/<id>.txt`, each derived from git by
`check_engine_status.py --record <id>` and never by hand: a code fingerprint
(comments stripped, then tokens, sha-256) for every engine file at that
commit, and the shim names that build's engine code used, of the shim of
that commit. `Tools/engine_ledger.py` is the shared reader. Committed rather
than recomputed because the CI clones at depth 1; where the history exists
the self-test re-derives all five byte for byte.

`Tools/check_engine_status.py` (`Kernel.EngineStatus`, `…SelfTest`): the
first `// STATUS:` of each of the 28 engine files names VALIDATED, BUILT or
PROTOTYPE with a `// BUILD: <id>` whose record holds the file and whose code
fingerprint is the file's, or UNVERIFIED (engine) / INCOMPLETE. The Build.cs
files are held too; `Vaelen.Build.cs` had no STATUS line and has one.

`Tools/check_shim_ledger.py` (`Kernel.ShimLedger`, `…SelfTest`) and
`Tools/shim_beliefs.txt`: a shim name the engine code uses and no build's
record has seen must be listed with its task; a listed name a build has seen,
or no engine file uses, is refused. `--diff A B` needs git.

`Tools/check_session.py` (`Session.SelfTest`) and `Tests/Run/Sessions/`:
`s0916.session` and its log, the two lines the owner pasted on 2026-09-16
(no raw log of that sitting was kept; the session says so and names no
`head`). All three tools are in `verify_fast.sh`.

MARKED. The five files whose code moved past b0921 now say
`UNVERIFIED (engine)` and name what moved (16.14's store in the subsystem and
the play commands, 18.02's host byte, 18.10's climate wiring in both actors),
with `// BUILD: b0921` as the last build of an earlier form; their earlier
records stay below as `UNTIL 19.01:`. Twenty files gained `// BUILD: b0921`.
`VaelenUI.Build.cs` said "NOT yet run" over a module a month was played
through; `VaelenPresentation.Build.cs` said PROTOTYPE, NOT YET RUN, four builds
late - both corrected. ENGINE_HANDOFF: eighteen gates, and the two paragraphs
that said files carried marks they did not.

KNOWN ANSWERS, predicted in writing before the first run:
- Every engine file claimed VALIDATED at b0921: refused for exactly the five
  moved files and the two 16.14 wrote after it (VaelenCheckpointStore.cpp/.h,
  in no build); the three whose comments alone changed are NOT named (the
  CONTROL - the checker reads code, not dates). Predicted: the five and the
  three. Met on the first run.
- `check_shim_ledger.py --diff 867a129 HEAD`: 13 names (Delete, Directory,
  FileExists, FindFiles, GetCleanFilename, IFileManager, LoadFileToArray,
  MakeDirectory, SaveArrayToFile, TCHAR_TO_UTF8, begin, end, push_back).
  Predicted 8 to 25 - met; the prediction's "at least FFileHelper, FPaths,
  FScopeLock, FCriticalSection" was WRONG on all four: the engine code used them
  before 15.10. The check itself counts 15: the diff cannot see Move and Bytes,
  names the engine code used before as OTHER things (the verb; a tally) and
  which the shim acquired only in 16.14. Two instruments, the gap explained.
- The session reader accepts the 09-16 pair against
  `--replay aelvor256-2026-09-16.stream --panel --want-bound 0 --no-climate`.

FAILED ON PURPOSE. In temp trees (the self-tests): one code token changed in
VaelenHUD.cpp refused as changed since b0921, a changed comment accepted; a
BUILD naming no row, a file with no STATUS, VALIDATED with no BUILD - each
refused; an unlisted belief refused naming its engine file:line, a seen name
listed as a belief refused, a listed name nobody uses refused, a new shim
class and member used by engine code and listed nowhere refused by both names
and accepted once the use is only a comment; one hex digit changed in the log
refused naming the column, a missing line refused as missing, a log opened on
another commit refused, the engine's timestamp and Display prefix ignored, and
the same log against the stream replayed with `--climate` refused. In the real
tree, through CTest: `const` → `const volatile` in VaelenHUD.cpp and
IFileManager struck from the list turned `Kernel.EngineStatus` and
`Kernel.ShimLedger` red with those two sentences; restored from a copy.

DEVIATION FROM THE ROW, and why. The row asked for `// SEEN <build>` or
`// BELIEF <task>` on every shim declaration. Built instead: SEEN is DERIVED -
a name is seen when a build's engine code used it, read from git at that
build's commit - and only beliefs are written down, in one list. A hand tag
on 1313 lines would be a claim; the derivation is a measurement, and it cannot
say SEEN about a name no build compiled. It reads names, not meanings, so it
over-counts (Bytes, Directory, begin, end and push_back are the store's own
variables or std::vector's) and never under-counts; the list says which.
The row's "SEEN naming an unknown build" has no place to occur; its
counterpart, a BUILD naming no ledger row, is refused.

Census: 0 in every class (no literal of the classified kinds added).

### 19.02 AS BUILT, 2026-09-25

**The shim grows to the engine contract, Super becomes exact, and the module
lists are held together.** STATUS: VALIDATED headless (the parse, the probe,
the lists); every new shim entry is a BELIEF until sitting S2 compiles a use.

THE SHIM. Twenty-four new headers, each naming the UE 5.6 header it stands for
and saying it is a belief: Pawn, Character, CharacterMovementComponent,
CapsuleComponent, SpringArmComponent, CameraComponent, ProceduralMeshComponent
(with FProcMeshTangent), InstancedStaticMeshComponent (split from the HISM
header, which now includes it), the six Enhanced Input headers
(EnhancedInputComponent with three handler shapes and ETriggerEvent,
EnhancedInputSubsystems, InputAction, InputActionValue with Get<T>,
InputMappingContext with a non-const MapKey, InputModifiers with Negate and
SwizzleAxis), LocalPlayer, the light, sun, sky-light, atmosphere and fog
components, EngineTypes (ECollisionChannel), HitResult, CollisionQueryParams
and Material. Existing headers gained, each line marked 19.02 BELIEF:
SetupAttachment's socket name and two rotation setters, the controller's
GetLocalPlayer/GetPawn/Possess/control rotation, DefaultPawnClass, FKey from an
FName and the walk's keys (Z Q D F, the arrows, Mouse2D), UEngine's
VertexColorMaterial, UWorld::LineTraceSingleByChannel, Cast<To, From>, and a
multicast delegate with DECLARE_MULTICAST_DELEGATE.

EXACT SUPER. GENERATED_BODY() now pastes CURRENT_FILE_ID, its line and
_GENERATED_BODY, as UnrealHeaderTool's does, and the stub
parse_engine_modules.py writes for each .generated.h defines that name per
class from the header's own text: `public: using Super = <base as written>;
using ThisClass = <class>; private:` for a UCLASS, Super alone for a USTRUCT
with a base. Read back from the stubs: AVaelenHUD's Super is AHUD, the
subsystem's UGameInstanceSubsystem, the controller's APlayerController - no
longer an inherited AActor. `--super inherited` keeps the old behaviour for
the test that shows the difference.

THE CONTRACT PROBE, not in the row and needed by it: `Tools/ShimProbe` -
a walker (ACharacter, capsule, movement at 44.76 deg and 500 cm/s, a 300 cm
spring arm, a camera on its socket, `Jump` calling `Super::Jump()`), a
controller that makes its actions and its Z/Q/S/D + mouse mapping context at
run time and binds them with Enhanced Input, and a land actor (a procedural
mesh section with collision, the vertex-colour material, an ISM, the sun, sky,
atmosphere and fog in C++, a line trace, a delegate broadcast). Parsed with the
engine modules (17 TUs), never built, and outside ENGINE_MODULES, so the STATUS
check and the ledger do not count it: a name only the probe uses becomes a
belief the day 19.06's engine code uses it.

MODULE LISTS. `Tools/check_modules.py` (`Kernel.ModuleLists`, `…SelfTest`):
every Build.cs in the uproject and both targets, kernel_modules.txt iff a
CMakeLists.txt, ENGINE_MODULES iff not, every plugin module a Build.cs names
enabled. KNOWN ANSWER, met on the first run at HEAD: exactly "VaelenPresentation
absent from ExtraModuleNames" at Vaelen.Target.cs:15 and
VaelenEditor.Target.cs:15. Both targets now name it - an engine configuration
change nothing here can build, first compiled at S1 (19.03).

FAILED ON PURPOSE. test_engine_shim.py: 23 mutations, each refused - the 16
before, plus a mesh section with seven arguments, a Triggered action bound to a
method of the wrong shape, MaxWalkingSpeed, MapKey into a const context,
ETriggerEvent::Pressed, a class whose GENERATED_BODY() has no .generated.h, and
the healthy tree under the inherited Super (refused exactly at
`Super::Jump()`: "no member named 'Jump' in 'AActor'"). check_modules.py: the
known answer, a plugin module not enabled, a kernel module missing from
kernel_modules.txt, an engine module nothing parses, a Build.cs listed nowhere
(four refusals). CONTROL: the healthy tree parses first in every run.

THE LEDGER SAW THE SHIM GROW. The first run after the new headers refused
seven names - C, File, Line, To, Options, None, Started - the engine code's
own, which the shim had just started to spell. Five were parameter names of
mine (a paste macro, Cast's template parameters, AddMappingContext's options)
and were renamed; None and Started are ETriggerEvent's own enumerators and are
listed as what they are, NOT shim uses. 17 beliefs. The instrument did its
job on its own authors on the first day.

DEVIATIONS. Shim entries are not tagged `// BELIEF 19.02` one by one: each new
header says it, and the ledger (19.01) counts a belief when engine code uses it.
The probe and two mutations (Pressed, a missing .generated.h) are additions.

Census: 0 in every class.

### 19.03 AS BUILT (the headless half), 2026-09-25

**S1 is written down; the sitting is the owner's.** STATUS: INCOMPLETE -
the code change and the protocol are here, the build is not.

`HeadlessCheck` (VaelenWorldSubsystem.cpp) now names the era both ways,
`--climate` or `--no-climate`: since 18.10 the Atlas's default is the climate,
and a container of the world before printed a check that rebuilt the wrong
world. Parsed, not compiled; the file's STATUS line names it among what moved
since b0921. ENGINE_HANDOFF gains "PHASE 19 - sitting S1": check out the
commit of 19.03 (found by its subject, so the branch may go on without the
build seeing it - no tag is pushed), print `git rev-parse HEAD` first, build,
`Vaelen.View 128 120` (the ADR-0135 pair since 18.10, `ec18241b89c3d246 /
8f7f4948f49b6e86`, never yet printed by an engine), the 16.14 steps (whose
check line now ends with the era), `Vaelen.Play` three days and a screenshot
of the Weather row, `stat unit` at ground level twice, and the control: 
`host24-16.container` loaded must print a check ending `--no-climate`.

What closes it, when the log comes back: `Tests/Run/Sessions/s1-<date>.log`
and `s1.session` (with `head`), `Session.P19S1` re-reading step 4 against
`VaelenAtlas --gate <stream> --want-bound 0`, a RECORDED row `s1` in
Tools/engine_builds.txt, and the STATUS lines moved to it by the checker.

### 19.03b, 2026-09-25: S1's first error, repaired here

**The sitting did its job on its first attempt: it stopped at step 1 with one
cause.** The editor build of `c000399` failed (`OtherCompilationError`) on
MSVC C2487 in `Source/VaelenRun/Public/Vaelen/Run/Aelvor.h`, lines 264, 318,
331, 334 and 338: `Generations`, `AdoptResultToString`, `Adopt`,
`GetRunState` and `SetRunState`, members of `class VAELEN_RUN_API Aelvor`,
each carrying `VAELEN_RUN_API` again since Phase 16. The macro is
`__declspec(dllexport)` only when UBT builds the module as a DLL; every
headless leg - the Windows MSVC one included - sees it empty or as a
visibility attribute, so nothing here could refuse it. The owner reported and
did not repair (the standing rule); the five macros are removed here.

WHAT KEEPS IT OUT NOW: `Kernel.DllApi` (`Tools/check_dll_api.py`) reads every
header under Source/ the way that build does - comments and strings blanked,
an exported class's body found by its braces, any `*_API` declared directly
in it refused - and its self-test is shown failing on purpose: on the
committed `Aelvor.h` of `c000399` it names exactly the five lines MSVC named,
and no others in 146 headers. Also in verify_fast.

WHAT IT DOES NOT SEE: every other way a DLL build differs from a static one
(an exported class's implicit members over an incomplete type, a template
exported across a module). None is known; the retake will say.

The retake builds `19.03b` - the branch's head at that moment, so 19.04 to
19.08 come with it (ENGINE_HANDOFF says so, and asks which module a first
error is in).

### 19.04 AS BUILT, 2026-09-25

**One composer for every engine line, and the replay says the weather.**
STATUS: VALIDATED headless.

`Vaelen/View/Proof.h` / `Proof.cpp`, a leaf: `ClimateLineFacts` (size, seed,
day, year, season, the ClimateView stats, hard winters, cold deaths) and
`ClimateLine(Facts, Out, Bytes)`, all or nothing like `Lines()`, its own
bounded writer, ClimateLineBytes 320 (the widest line is 270). The Atlas's
printf is gone: `PrintClimateLine` measures and calls the leaf, and the replay
(`RunReplay`) now prints the same line at its end when the world is the
climate's - nothing when it is not, so the months of the world before read as
they did. Proof.h joins the UI fence's allowed leaves and the View.Leaf probe;
the engine's `Vaelen.Play` calls it from 19.06.

MEASURED. The line the Atlas prints at 64/60+10 is byte-identical between the
binary before 19.04 and after (`cmp`), and `Atlas.ClimateFrozen128` holds its
digest unchanged. `View.Proof`: the literal of hand-built facts (coldest -26),
the composer against the old format string through snprintf on 1000 seeded
fact sets including every field's extremes (two instruments, 1000 of 1000),
the widest line, and all-or-nothing at one byte short and exactly enough.
`Replay.Climate` now also requires `LogVaelenClimate: AELVOR 128 seed
41454c564f52: day 31 of year 420, spring; coldest -20 warmest 29; frost 6844 of
16384 tiles, 7652 growing; hard winters 12864, cold deaths 1589; climate
bf25b48823dbd83a` (ReplayPlayed.cmake takes an optional CLIMATE, length-checked
like the others); `Replay.Played` unchanged.

FOUND ON THE WAY. The first ClimateLineBytes, 256, was too small for the
widest line: the composer refused to write (all or nothing) and View.Proof's
equivalence case caught it on the extreme fact set. The day printed is
`Day + 1` in uint32, as the format it replaced.

FAILED ON PURPOSE. Coldest written through the unsigned writer: View.Proof
red on the literal and on the equivalence; one digit of the pinned climate
digest changed: Replay.Climate red, "the replay did not print". Both restored.

Census: +1 WORLD/digest (Replay.Climate's line, Tests/Run/CMakeLists.txt), +1
SYNTHETIC (Test_Proof.cpp's sample digest, classed as such); 0 removed.

### 19.05 AS BUILT, 2026-09-25

**The ground, built in integers from the ground leaf, in a pure module.**
STATUS: VALIDATED headless on gcc and clang; MSVC's digest is CI's to show;
the winding of the triangles is a BELIEF about Unreal until S2 looks from above.

`Source/VaelenScene` - the fourteenth kernel module (kernel_modules.txt,
CMake, a Build.cs, the uproject before VaelenRun, both targets, kernel-ci.yml's
count 13 -> 14, ENGINE_HANDOFF's do-not-fix list), fenced by
check_ui_fence.py like the UI: its includes are Core, the view leaves and its
own headers, and nothing names a world. `Vaelen/Scene/Terrain.h`:
`SceneScale` (250 m tiles, relief 250 per mille, 8 steps, sea floor -5000 cm,
lake depth 200, river 300, detail 200), `BuildGround` from a MapView (one
height per tile: land = the kernel's metres x 100 x relief / 1000, floored;
sea = the sea floor; a lake's floor 200 cm under its component's lowest shore
- invented, and said so; a river's bed 300 cm down), `LatticeZ` (bilinear
between centres, integer, a hashed wrinkle on land only and never on a
centre), `HeightAt` on the mesh's own triangles, `PointOfTile` / `TileOfPoint`
(half-open, the engine's +0.5), `BuildPatch` / `BuildChunk` (16-tile chunks,
any stride dividing the steps, int16 normals from int64 differences and an
integer square root, RGBA8 from the biome or the water, a static_assert on the
twelve biomes), `IsSteep` (44.77 deg as 119 K^2 < 121 (dx^2 + dy^2), exact on
the reduced normal of a lattice triangle), `MeasureTerrain` and `TerrainLine`.

Purity rule R8, no-float: no float or double code token in any kernel module;
the one exemption is NAMED, by file: VaelenCore's Random.h, Random.cpp and
CoreTypes.h, the tools' door. The census gained the kind WORLD/terrain.
Atlas `--scene-terrain R|all` prints the line; `--scene-dump FILE` writes the
ground hill-shaded as a PGM picture (looked at once: the continent, its lakes,
the sea - the relief is faint at this scale, as the scale says it should be).

PREDICTED IN WRITING FIRST, then measured:
- steep triangles at most 0.1 % of the map: 0 of 2,097,152 at 128 and 0 of
  8,388,608 at 256 - met. The counter was then shown to count: at ratio 1/250
  (62.5 m tiles) the same map's mesh has 12,529 steep of 131,072.
- the ground digest unmoved: the scene reads the map, `8f7f4948f49b6e86` still.
- R8 without its exemption: 18 lines, all in the three VaelenCore files; 0
  elsewhere, VaelenScene included; the prose "double" of Polities.h and
  Living.h not flagged - met, now a self-test known answer.
- --climate and --no-climate give one terrain digest - met
  (`Atlas.SceneTerrain128Before`).

PINNED: `LogVaelenScene: AELVOR 128 seed 41454c564f52 region all: chunks 64,
vertices 1065024, triangles 2097152, z [-5000, 50636] cm, steep 0 of 2097152;
terrain 105208c54e3c6ea9` (Atlas.SceneTerrain128), the same digest from
Scene.Terrain's own path and from the clang build. At 256: terrain
5b29727b01436706, z up to 51790 cm. Region 9 at 128: 2 chunks, terrain
05f5e0cefbe78608.

Scene.Terrain, 10 cases, 1.19 M checks at 128 and 256: every centre the
kernel's height (5938 land, 9925 sea, 298 lake, 223 river tiles at 128 - every
kind exercised), no neighbouring land pair too steep (and the instrument sees
slope at 1/250), a 32-tile patch and its four chunks agree on every vertex
byte for byte, the far lattice stands on the near one's points, every chunk a
closed disc (V - E + F = 1, border 4 x side), 128 x 128 x 25 points in the tile
the engine's own formula names, HeightAt equal to the plane of the built
mesh's triangle at 10,000 seeded points, no relief no height (and the wrinkle
alone moves the digest), the ground outlives its world, the line all or
nothing. CONTROL: the ground the scene read is the pinned one.

FAILED ON PURPOSE, each restored: corners offset per chunk -> the shared-point
case names the vertices; the +0.5 dropped -> the engine's tile disagrees;
ratio 1/250 as the default -> the pair and the triangle counts go red; a
`float` planted in Terrain.cpp -> R8 names Terrain.cpp:114.

DEVIATIONS. No `scene_preview.py`: the Atlas writes the PGM itself, which any
viewer opens. The lake surface is the lowest land SHORE's raw height; the
kernel keeps no spill level (owner question: a water leaf).

### 19.07 AS BUILT, 2026-09-25

**The fence and the walk contract, proven headless: the body is not an
input.** STATUS: VALIDATED headless.

`Vaelen/Scene/Fence.h`: `IsWalkable` (the region's own land and river tiles,
not sea, not lake), `RegionAt`, `Inside`, `BuildFence` (unit edges between a
walkable tile and what is not, wound one way), `CrossingOf(Ground, Life,
Ahead)` (Crossing only towards a region in `Life.Near`; otherwise Home,
OffMap, Water or NotNear, and nothing is sent), `Arrival` (the nearest
walkable tile of the region, ties by index), `PlaceAfterDay`.

Scene.Fence, every region at 128 and 256: every edge walkable on one side and
not the other, every corner met an even number of times (closed loops), the
length equal to an independent row-and-column scan (4132 edges over 99 regions
at 128, 9214 over 126 at 256; 348 and 1142 against a lake - the walker does not
walk on water), Inside exactly on the walkable tiles, an arrival from a border
tile always four-adjacent to it, and CrossingOf's five answers.

Run.Walk, an engine-free host in the controller's and the subsystem's order,
90 days at AELVOR 128/100 in the climate world: 13 Moves sent at the fence, 13
crossings at the turn, 13 put-backs, 89 looks all equal to that day's region
of the life (one day skipped for a taking, 15.10's rule), and the stream
replays with no position to the recorded state (90a0ba18ecbec67f).
CONTROLS: another wandering with the same crossings records the SAME stream,
byte for byte; facing a region the life does not list, the fence refuses and
the stream is unchanged; and the fence is what does it - a host that sends
that Move anyway records it, and the world refuses it TooFar 13 times.

CORRECTED IN THE PLAN: the row said the PAGE answers TooFar for a non-Near
region. It does not: `Press` checks the verb and the hours, never the target
(Panel.cpp); TooFar is the world's, at the turn. The fence is the only thing
that keeps such a Move out of the stream, and the test now shows it.
FAILED ON PURPOSE: no put-back after the day -> a look off the life's region;
a look taken from where the body happens to be -> the looks and the two
wanderings' streams differ. Both restored.
DEFERRED: Atlas `--walk3d` (a stand-in stream written by the Atlas) - Run.Walk
holds the contract; the stand-in lands with 19.11 when there is a scene to
replay it against.

### 19.08 AS BUILT, 2026-09-25

**Towns, houses, roads and figures: what the scene invents, from what the
views hold.** STATUS: VALIDATED headless on gcc and clang.

`Vaelen/Scene/Layout.h` (`BuildLayout(Ground, WorldView, NetView, PeopleView,
LifeView, Day, SceneLayout&)`), its header saying in capitals what is invented:
a square near the centroid of a region with a settlement; one 8 m house per
living family of a detailed region and ceil(people / 5) in a coarse one, each
plotted from a hash of its key and re-tried (64 plots) away from water, other
regions, slopes over 20 deg and the houses of lower-indexed families; a road
per open route by integer A* over land and river tiles; a pit where a colony
works; a figure for every living person of a detailed region but the played
one, at a slot hashed from their identity and the day. `AimAt` picks the
nearest companion within 3 m and 30 deg. `MeasureLayout`, `LayoutLine`, Atlas
`--scene-layout DAY`; the scene's line writer is now one private header.

MEASURED at AELVOR 128 after 60+10 years, day 100: 3 squares, 565 houses
(0 unplaced), 779 figures, 16 roads over 282 tiles, layout 8542fca56e445402 -
the same digest from Scene.Layout (Run::Aelvor's wiring), from the Atlas's own
wiring and from the clang build; with --colony, 1 pit. Pinned by
Atlas.SceneLayout128. (Re-pinned 6917612c1344027f on 2026-09-27, the counts
unmoved, when the slope rule took in a house's diagonals - and asserted by
Scene.Layout from that day, which had only logged it: see "VaelenScene
reviewed".) Scene.Layout, 6 cases: nothing on water or in another
region (every house's four corners on its tile's land), no two houses
overlapping, every road step a neighbour on land or river; houses + unplaced
equal to the families and coarse shares counted independently, figures equal
to the living of the detailed regions; day 100 twice identical and day 101
moving at least 90 % of the figures and no house; the highest family of the
fullest region struck and no other house moved. CONTROL: no people, no
family house and no figure; no settlement, no square. AimAt: the nearer of
two companions ahead, one behind, one at 90 deg, none out of reach or out of
company.

FAILED ON PURPOSE, each restored: water tiles allowed -> 531 failures; a
figure's slot from its identity alone -> the day case red; a house plotted
from its region's family count -> 152 houses moved by one death. Census kind
WORLD/layout.

### 19.09 AS BUILT, 2026-09-25

**The cold and the heat can be seen.** STATUS: VALIDATED headless; what it
looks like is sitting S2's.

`Vaelen/Scene/Sky.h` / `Sky.cpp`: `SnowOf(TileClimate)` - 0 without the
Frost flag whatever the byte says, 255 at `Now` <= -5 (`FullSnowDegrees`),
a ramp 51..214 from -4 to 0 (never none while it freezes); `GrassOf` from the
Growing flag, 0 under frost; `ApplyClimate(Ground, ClimateView, TerrainMesh&)`
repaints a built mesh's vertex colours in place from the tile each vertex took
its colour from (Terrain.cpp's rule mirrored: U / Steps clamped to the map),
the sea untouched, an empty view leaving the mesh byte-identical; `SunOf(Row,
Height, DayOfYear, Spent, Awake)` - a 91-entry integer sine table, the
declination 23.4 deg x sin(day - 45) so mid-summer (day 135) is the top,
noon's height 90 deg less the angle between the row's distance to the equator
and the declination, the arc east (900) to west (2700) over Spent/Awake and
the height rising and falling as the sine of it, Awake 0 = night; `BodyOf(Life)`
- Breath when `Degrees < 0`, Shiver = min(255, Chill), nothing for nobody or
the dead. `MeasureSky` digests every land tile's snow and grass with the sun
and the body; `SkyLine` says it in the engine's words, the day counted from
1 as the climate line counts it.

DEVIATIONS from the plan row, said out loud: the sun takes `Spent` and
`Awake` directly, not the `Season` field (the day of the year is finer than
the season and the climate leaf carries it); the "moves only when hours are
spent" instrument is `Sky.TheSunMovesWithTheHoursSpentAndOnlyWithThem`
(the same life with another Tick, Year and DaysLived gives the same digest;
another Spent does not); the frame-clock refusal by `Kernel.UiFence` is
19.06's, when VaelenWalk exists.

Atlas: `--scene-sky HOUR` on a fresh world (nobody played, sixteen waking
hours, the sun over region 1's centroid row) and `--replay ... --scene`, which
prints the terrain, layout and sky lines the replay came to - the layout on
the life's day of the year (counted from 1, as every line now counts it), the
sun at the hour the stream left the played life. `ReplayPlayed.cmake` takes
TERRAIN / LAYOUT / SKY like CLIMATE.

Pinned: `Atlas.SceneSky128` - `sky day 1: snow 1789 of 16384 tiles, growing
3877, sun azimuth 1800 elevation 95, breath 0 shiver 0; sky b6f8dce3d92162c3`,
the same digest from `Scene.Sky` by Run::Aelvor's wiring; `Atlas.SceneSky128Before`
(CONTROL): the world before the winter prints no sky line. `Replay.Climate`
now holds the three scene lines of the recorded month too:

    LogVaelenScene: AELVOR 128 seed 41454c564f52 region all: chunks 64, vertices 1065024, triangles 2097152, z [-5000, 50636] cm, steep 0 of 2097152; terrain 105208c54e3c6ea9
    LogVaelenScene: AELVOR 128 seed 41454c564f52 layout day 31: squares 46, houses 7039 (unplaced 0), figures 1960 (company 16), roads 84 over 1236 tiles (unrouted 2), pits 0; layout 6e23ade67f848db7 (ead1d4340f2cdd08 until 2026-09-27: the diagonals)
    LogVaelenScene: AELVOR 128 seed 41454c564f52 sky day 31: snow 1116 of 16384 tiles, growing 4475, sun azimuth 1012 elevation 45, breath 1 shiver 0; sky 8f48a6844f33fc3f

- the terrain digest is `Atlas.SceneTerrain128`'s, since the ground is the
map's and not the year's; the stream left Dokdahum 1 of 16 hours into day
31, so the sun stands 4.5 deg up in the east (azimuth 101.2), and region 2
is below zero that morning: breath 1, the first time a line of this project
says what a played body feels of the weather.

`Scene.Sky`, 5 cases, 32211 checks: snow by the tile (none without the flag
at -20; 255 at -5 and -30; -1 thinner than -4, both between), the day's snow
count equal to the land tiles below zero counted from the bytes - today,
mid-winter and mid-summer views rebuilt from the leaf's own Winter/Summer
bytes with the kernel's lines (0 and 5 deg) as the second instrument -
winter whiter (2561 vs 0) and summer greener (6448 vs 3113); every vertex
under full snow the snow's colour whatever its biome, 2226 of them, every
sea vertex untouched, and all 64 chunks byte-identical without a climate
(CONTROL, 19.05's digest); the sun at 0 on the horizon, rising through 8 of
16 hours and falling to 0 at 16, south at 8, mid-summer's noon 46.8 deg above
mid-winter's on every row beyond the tropic and no lower on any, the equinox
halfway; the sun moving with the hours spent and with nothing else; breath
and shiver, and none for nobody or the dead (CONTROL).

FAILED ON PURPOSE, each restored: snow from the Winter byte instead of
today's flag -> 6 checks red (the -5/-30 tiles, today's count, summer's
count); a sun without seasons (declination 0) -> the 46.8 deg rows red; the
sea painted too -> every sea vertex red. Census kind WORLD/sky.

### 19.10 AS BUILT, 2026-09-25

**The keys belong to the host, and the page says them.** STATUS: VALIDATED
headless for the page, the Atlas and the pins; the engine half (the
subsystem's table, the controller bound from it) is UNVERIFIED (engine) until
a sitting builds it - S1 is pinned to 19.03b and does not see it.

`Vaelen/View/Panel.h`: `PanelKeys {uint8 Keys[8]}` in Intent order;
`DefaultKeys` is 14.09's table byte for byte (T W R E M S G K) and `WalkKeys`
puts Speak on F; `ValidKeys(Keys, Reserved, Named)` refuses a byte that is no
capital letter, a repeat or a reserved letter, naming it; `KeysText` /
`KeysFromText` for a command line. `TakePanel(..., const PanelKeys&, Out)`;
the four-argument form composes with DefaultKeys, so every caller and every
pin before 19.10 reads as it did. The letter is printed on the page and
nowhere else in the world, which is the whole point: a host's table moves
the page's digest and nothing else's.

Atlas `--keys LLLLLLLL`, told like `--want-bound` (eight distinct capital
letters, refused by name otherwise: `--keys TWREMSGT` -> "refused at T");
the three pages the Atlas composes take it, and `ReplayPlayed.cmake` passes
it through MORE as a CMake list (`"-DMORE=--keys;TWREMFGK"`).

Engine half, parsed against the shim: `UVaelenWorldSubsystem::Keys()` - a
plain member, not in Held, because `SetupInputComponent` binds before any
world is begun - composes every page the host takes and, when it is not
DefaultKeys, adds ` --keys LLLLLLLL` to the `check it headless` line (the
default is silent, so every check line printed before 19.10 reads as it
did); `AVaelenPlayerController::SetupInputComponent` binds the eight verbs
from that table through `FKey(FName("T"))` instead of eight `EKeys::`
literals - FKey(FName) is a 19.02 belief, now listed in the shim ledger under
19.10. DEVIATION from the plan row: the host holds DefaultKeys, not WalkKeys,
until 19.06 puts ZQSD on the keyboard - one change per sitting, so S2 can see
the binding-from-the-table work on an unchanged page before the page moves.

Pinned: `View.Panel` - the walk's thirty-day page 77038fcf880e61c7, one row
of text moved (`[S] speak` -> `[F] speak`) and the digest row after it;
`Atlas.Keys128` - the recorded month replayed with `--keys TWREMFGK` comes to
`Replay.Climate`'s state a56776c2166d6de1, log 1ae67b101be35733 and life
7406a01f544161f6 and to another page, 9a400aead6539225. CONTROL: the
four-argument page is the DefaultKeys page every byte (memcmp), the empty
and played pins (`Atlas.PanelFrozen` d7e7149e65ceb69a, `View.Panel`'s
0x777351768a3a4fc6) unchanged; census `--check` classifies the one new
literal as WORLD/panel and nothing is removed.

FAILED ON PURPOSE, each restored: `ValidKeys` ignoring Reserved -> the
DefaultKeys-for-a-walker case red (2 checks); the page ignoring the table ->
6 checks red (Speak's key, the one moved row, the digests equal); one byte
of DefaultKeys changed (Wait on Y) -> `Atlas.PanelFrozen` prints `[Y] wait`
and digest 347abd90b8627c51, both frozen `View.Panel` cases red. The first
two attempts of the first two did not compile (an unused parameter under
-Werror) and the old binary passed: a sabotage that does not build proves
nothing, so they were redone with the parameter kept.

### Found on CI run 306 (19.09), 2026-09-25: the stubs step counted six and the parse wrote nine

The first complete run since 18.09 - 300, 301, 302 and 305 were cancelled by
the push after each - went red on ONE step of the `engine modules parse` job,
`Generated stubs`: 19.02 added `Tools/ShimProbe` with three `.generated.h`
includes and taught `parse_engine_modules.py` about it (PROBE_MODULES), and
the CI step that holds the two readers to one number still grepped
`Source/Vaelen*/` only - WANTED 6, the parse wrote 9, MADE 0, `exit 1`.
Every other leg of 306 built, and the clang release leg passed its whole
suite before the fix landed. A sibling session (`claude/sleepy-davinci-ncmijd`,
PR #1) had merged this base, hit the same red and written the fix, workflow
only: the grep covers the probe too. Ported here as-is (`ce50ed9`,
cherry-picked with its source named), reproduced first on this tree (old
glob WANTED=6 MADE=0, new glob WANTED=9 MADE=1). `verify_fast` does not run
that step: a clean verify_fast is not evidence that this job passes, which
that commit's message says and this note repeats.

### Found by the 19.10 audit, 2026-09-25: the engine store's failure arm could lose a save

The editor-build audit (a read-only fleet over the engine tree, every finding
refuted by two skeptics) confirmed one thing in code no build has run:
`FVaelenCheckpointStore::Write` (16.14) said the replace was "one step the
filesystem makes whole or not at all" and, when `IFileManager::Move` failed,
deleted the temporary too. Unreal's `FFileManagerGeneric::Move` with Replace
is a DELETE of the destination and then a rename: after a failed rename the
old save is gone and the temporary is all there is, and the store then
deleted that. Fixed here by keeping the temporary (`<name>.writing`, whole,
hidden from listings) and returning CannotWrite; the comment now says what
the engine does. NOT closed: the subsystem's promise that a write cannot
destroy the last good save holds for the bytes, not yet for the name - a
rename-aside (`<name>.previous` before the replace, hidden by the name rule
like `.writing`, restored by Read when the name is missing) would close it,
and needs the kernel's `IsUsableCheckpointName` and both stores. Phase 16's
gate stays open on it. UNVERIFIED (engine) as the file was; S1 builds 19.03b
and does not see it. CLOSED by 16.15 the same day (below): the aside in both
stores, `Run.SaveAside` holding the stdio one to it on real files.

The same audit REFUTED, by the owner's own build, its one predicted compile
error: C4459 on the locals named `Where` in VaelenPlayCommands.cpp - the file
is byte-identical between 19.03b and HEAD, and 19.03b compiled on
2026-09-25. Three lenses closed negative: no unity build in either target,
the module-relative private include of VaelenScene resolved by UBT, the
19.10 `Keys_` member UHT-safe.

### 19.06 AS BUILT (the headless half: written, fenced, parsed), 2026-09-25

**S2: the engine contract, run once before the scene is built on it.**
STATUS: UNVERIFIED (engine) - eleven new engine files and four changed
ones, parsed against the shim (24 translation units, 0 errors), never
compiled. Sitting S2 builds them; ENGINE_HANDOFF "PHASE 19 - sitting S2".

`Source/VaelenWalk/`, an engine module of actors and two commands:
`AVaelenLand` uploads VaelenScene's ground as procedural-mesh sections, one
per chunk - the chunks touching the played region at the full lattice with
collision (exactly the chunks `--scene-terrain R` measures, so the line it
prints is the Atlas's bytes), the far land at stride Steps without; the
day's snow and grass on the near chunks (19.09), repainted on the
subsystem's `OnViewsTaken`; M_VaelenTile when it is on the disk, else
`GEngine->VertexColorMaterial` (a belief). `AVaelenSky`: a directional
light, a real-time sky light, an atmosphere and a height fog made in C++,
the sun aimed from `Scene::SunOf` at the life's hour - the world's hours,
never a frame clock. `AVaelenWalker`: a character, capsule 42/96, 500 cm/s,
the walkable floor at Terrain.h's 44.76 deg, a 300 cm arm and a camera, NO
Tick. `AVaelenWalkGameMode` names the HUD of 14.09, the walk controller and
the walker; chosen by the map URL (`?game=/Script/VaelenWalk.VaelenWalkGameMode`),
so no config line changes on the owner's machine. `Vaelen.Walk <size>
<years>` begins with the daily cadence, spawns the land and the sky, stands
the walker on the played region's centroid tile and prints the terrain,
climate and sky lines; `Vaelen.Probe N [biasMm]` traces N hashed points
against the builder's HeightAt and prints the widest gap and the misses -
with a bias the gap must show it.

VaelenUI: `AVaelenWalkController : AVaelenPlayerController` - Z/Q/S/D, the
arrows and the mouse mapped at run time with Enhanced Input (no asset,
ADR-0157) on top of 14.09's keys; every step checked against the fence
(`Scene::Inside`, ADR-0155) where it would land, and not taken when it
leaves the played region's walkable tiles; the day turn's look answered
from the region under the walker's feet (`Scene::RegionAt`), reach 1 -
`RegionTheCameraIsOver` is virtual for it. VaelenGame: `Ground()`,
`Scene()` (the ground cut once at Begin), `Climate()`, `Net()`, `Seed()`,
`Size()`, `OnViewsTaken` (Begin, AdvanceDay, Load), and `ClimateLine()`
composed by Proof.h from the same facts the Atlas measures - printed by
`Vaelen.Play`, `Vaelen.Day` and `Vaelen.Walk`.

DEVIATIONS from the plan row, said out loud: the game mode and the two
commands live in VaelenWalk, not in VaelenUI and VaelenGame - VaelenWalk
depends on both, and neither may depend on it; the near chunks are the
touching chunks only (no ring at the full lattice), so the engine's terrain
line IS `--scene-terrain R`'s; the host's key table stays DefaultKeys, so
S is south AND Speak until the first walk sitting says which the owner
wants (19.10's deviation, kept); the move log is Verbose (`Log
LogVaelenWalkKeys Verbose` shows it), because Triggered fires every frame a
key is held.

Held by: `Kernel.UiFence` reads VaelenWalk with the UI's rules and six more
words it may not say (Mean, Watch, AdvanceDay, TakeSomebodyElse, Save, Load
- ROOT_TOKENS), its self-test failing on purpose on each and on a Tick, its
control passing on "Meaning" and "Ticker"; `Kernel.ModuleLists` (19 modules
agree; the plugin control is now the uproject forgetting
ProceduralMeshComponent); `Kernel.EngineStatus` (41 files, the known answer
grown to 24 moved-or-new); `Kernel.ShimLedger` (112 beliefs, the 94 of the
walk listed by name with what each is for; the self-test's synthetic method
renamed, since its old name became a real belief). One shim line added:
`UWorld::GetFirstPlayerController`.

### Found on CI run 309 (19.10), 2026-09-25: a known answer nobody re-measured

The first run to reach every leg's suite since 18.09 came back 247 of 248
on the four release and noasserts legs: `Kernel.EngineStatusSelfTest`. Its
known answer - the seven engine files whose code moved since b0921, "a
measurement of git" - was measured at 19.01 and not again: 19.10 moved
VaelenPlayerController.cpp (the verbs bound from the table) and the self-test
went red on the CI alone, because `verify_fast` runs the check and not its
self-test, and the Kernel ctest group was run here after 19.03b and not after
19.10. 19.06's commit re-measures it (24 files: nine moved, fifteen new) and
says in the docstring that a task moving engine code adds its files. THE
LESSON, written where the next one will read it: a self-test with a known
answer is re-run in ctest after every engine-code change, not only after the
change that first wrote it - `ctest -R '^Kernel\.'` is thirty seconds.

### 19.09b, 2026-09-25: what the review of 19.09 found, and what moved

The fleet's three-lens review of 19.09 (integer math, determinism, test
strength), every finding put to a refuter, confirmed one defect, one latent
overflow and five holes; all repaired here, the digests re-pinned once.

THE DEFECT: `MeasureSky` counted grass on every non-sea tile while
`ApplyClimate` greened land alone - the line said one thing and the mesh
another (3877 growing counted, 3454 painted at 128 on day 1). One rule now
serves both (`Fits`, `SnowOn`, `GrassOn`): snow on every tile but the sea,
grass on the land, and a view that does not fit the ground paints nothing
and counts nothing (Tiles = 0). Re-pinned: `Atlas.SceneSky128` growing 3454,
sky 160cbcc697d9dc4e (the same from `Scene.Sky` by the other wiring);
`Replay.Climate`'s sky line growing 4019, sky 84ceea193452087c. The terrain
and layout lines did not move.

THE LATENT OVERFLOW: a vertex's X is an int32 of centimetres, and
`IsUsableScale` allowed 2148 tiles at 1e6 cm - the refuter reproduced a
vertex wrapped to the far side of the map, taking another tile's colour.
`BuildGround` now refuses a map whose far edge does not fit (`Scene.Terrain`:
2148 x 1 at 1e6 refused, 2146 built - the CONTROL). No real map is near it.

THE HOLES, closed: `TheMeshTurnsWhite...` now compares EVERY on-map vertex
with what Before and its tile say (full snow the snow's colour, thin snow
the blend channel by channel, bare land greener by GrassOf, a lake or a
river untouched, the sea untouched) - 2226 white, 605 thin, 3155 greened,
1236 kept; the sun's azimuth must grow with every hour (a sun running west
to east passed before); the body reaches the stats and the digest (a
chilled life: breath 1, shiver 12, another digest, the same snow); the
equinox invariant on every row, exact within the tropics too (2E = S + W +
2(23.4 - L)); today's snow has a floor and a ceiling; the kernel's flags
confronted with the bytes on every tile; `GrassOf` under frost; `SunOf`
held to its domain (a row past the map, a day past the year, hours past the
day) with int64 where the review found a signed overflow reachable only from
outside. Sky.h's story of snow at the line now matches the code (51 at a
fraction below zero, 91 at -1). The Atlas prints the three scene lines from
three buffers sized by their own constants and finds the sun's row by one
helper (`SunRowOf`, by index).

FAILED ON PURPOSE, each restored: the count greening lakes again -> the
land count and the digest red; the paint greening lakes -> the untouched
vertices red; the far-edge guard removed (the variable kept, so it builds:
the first attempt did not, and an unbuilt sabotage proves nothing) -> the
refusal red; the row clamp removed -> the domain case red. Scene: 26 cases,
1 494 145 checks.

## 27. The path to a first sale, judged on 2026-09-25 - PROPOSED, the owner decides

Asked by the owner on 2026-09-25 ("le but est de pouvoir produire le jeu et
le mettre commercial"), a read-only fleet wrote three proposals from three
stances and one judge re-read the repository before deciding. The whole text
is `Docs/Reviews/commercial-path-2026-09-25.md` (116 kB, unedited: data, not a
decision). What it says, compressed, and what it changes about sections
20-22 if the owner takes it:

THE THESIS: the owner is the critical path, not the code - one sitting per
~3 days, each a build-report-fix loop - so every sitting from here carries a
product check, and the headless side prepares the next sitting rather than
the next phase.

THE ORDER (owner sittings in capitals):
0. Today, headless: the S1-close kit (session file, ledger row, the reader's
   entry the day the log lands) and ENGINE_HANDOFF amended - NO REBUILD,
   steps 2-6 on the 19.03b already compiled, plus a renderer A/B typed at
   the console over the same view (`stat unit` before and after
   `r.DynamicGlobalIlluminationMethod 0`, `r.ReflectionMethod 0`,
   `r.VolumetricCloud 0`, `sg.PostProcessQuality 1`): DefaultEngine.ini
   still carries Phase 00's provisional Lumen, Nanite and VT, and the T400
   reads 28 ms with the HUD alone.
1. S1-CLOSE (~1 h, no build): steps 2-6 + the A/B; the log adopted the same
   day; the seven files to VALIDATED; the clause (n) baseline written down.
2. Headless: the bound start as the world offers it today
   (`Rules.WantBound = 1`, falling back to 0 with a printed line), a
   `Replay.Bound` stand-in; the colony question timeboxed to a day with the
   40-second Atlas cell (why Play+Colony offers nobody bound at 128).
3. S2 (19.06 at its commit, exactly as written, budget 2 sittings) plus one
   report-only step: the Game target's first link ever.
4. Headless while S2 waits: 19.11/19.12's headless halves (scenery ISMs from
   /Engine/BasicShapes, WalkKeys with M -> CrossingOf, the one-a-day
   LogVaelenWalk line, `Replay.OnFoot`, `Run.Gate.OnFoot`, gates 19-20).
5. ONE counted world-moving commit before S3, in the 18.10 form: the scale
   (Q1, decided from S2's walk), WalkKeys (Q2), the game mode by config (Q9),
   the renderer config S1 measured, LivelyFrom = play as a host-asked option
   with a written prediction (Begin <= 1.2x Play-only, RSS <= 200 MiB,
   hearsay reaching the played person within 90 days).
6. S3 (19.11 as written, budget 2): a bound life, the scene from the played
   world, both seasons, the frame reading in a settlement - clause (n).
7. Headless for S4: the front end as Canvas text pages (title, pause, a
   loading page before a BLOCKING Begin), F5/F8 autosave every ten day turns,
   the `.previous` rename-aside in both stores with `Run.SaveAside`,
   `check_cook.py`, the UAT Development line, `Run.Soak` (3 years at 128:
   ms/day, RSS, container size).
8. S4 (19.12 + the product, budget 2): the first packaged Development build,
   a 30-day life on foot from the title page, Save/Quit/Continue.
9. In parallel from S2, the owner's hours: Steamworks account, store page
   that says exactly what the build is, CompanyName, EULA, the name checked;
   after S4, 2-3 strangers play the package - the only evidence for "would a
   stranger pay".
10. S5: the Shipping package (console gone: the front end must suffice; the
    noasserts CI presets already model the kernel under it), a second Windows
    machine, a 30-minute life replayed headless, the upload, Early Access.

THE CUTS: Phase 20 reduced to `Run.Soak`; Phase 21 (modding) entirely;
Phase 22 reduced to the four ship items above; Phase 16's migration half
("saves are per build until 1.0"); Lively over the pre-play years, never
(20.3 min, 3.3 GB at 128); no audio, no animated characters, no
localisation, no controller, no 256 worlds in the shipped build, no UMG, no
LFS unless a playtest names the look as the blocker.

THE RISKS, first three: 24 engine files never compiled and 112 beliefs (the
sittings, pinned by subject, REPORT not repair); the premise not in the
world as measured (WantBound=1 with the colony offers nobody at 128 - a
measured timebox, then the cheapest fix; MEASURED 2026-09-27, below: the
colony's ground has a culture that binds nobody, and the subsystem's world,
which has no colony, offers person 3580 bound); the fun unproven (a page that
reads "X ate" sixteen times after 30 days - LivelyFrom with a prediction,
then strangers).

THE ESTIMATE: 5-8 owner sittings (median 6-7), S1-close..S4 inside Phase 19's
budget of six, S5 outside it; ~15 headless days on this side, most of them
inside the sittings' fix loops.

WHAT IS DECIDED HERE, on this side, without waiting: step 0 (this commit).
Everything from step 2 on that moves a pin, a HOST byte or a config line is
the owner's, and section 26's questions Q1, Q2, Q9 are answered by the
proposal, not by the owner, until the owner says so.

### 19.11 AS BUILT (the headless half: written, fenced, parsed), 2026-09-25

**S3: the world drawn is the world built, in both seasons.** STATUS:
UNVERIFIED (engine) - two new engine files and five changed, 25 translation
units parsed, never compiled. Sitting S3 builds them (ENGINE_HANDOFF).

`AVaelenScenery` (VaelenWalk) draws the subsystem's layout and nothing
else, as instanced meshes of `/Engine/BasicShapes` (a belief): a house a
cube with a cone on it (8 m, collision), a figure a cylinder with a sphere,
the company's a size larger and on components of their own so the count
says who can be spoken to; a square a slab, a road a slab per tile, a pit a
wide low cylinder. The sea a plane at 0 and every lake tile a quad at its
invented surface, procedural-mesh sections without collision, drawn once.
`Drawn()` counts the instances for `Vaelen.Scene`, which prints the three
LogVaelenScene lines of the world as it stands (terrain from the land,
layout from the subsystem's layout on the life's day, sky at the life's
hour) and a `drawn houses H figures F (company C) squares S road tiles T
pits P` line - Session.P19S3 holds the counts equal to the layout line's.

ONE LAYOUT for the drawer and the aimer: the subsystem lays the scene out
once per retaking (`Layout()`, on `Life.Day + 1` as `--replay --scene`
does), so the figure drawn in front is the figure `AimAt` names.
`AVaelenPlayerController` gains three hooks - `TargetFor`, `AfterTheDay`,
`AfterStreamWritten` - the base leaving Tab's target and doing nothing after
the day; the walk controller answers M at the fence with `CrossingOf` (the
region one step ahead when the life lists it Near, else Tab's), Speak, Give
and Take with `AimAt` (else Tab's), puts the walker back with
`PlaceAfterDay` after every turn, counted, and says the one line of the
day: `LogVaelenWalk: day D tile T region R life L looked K`. The fence is
also a collision-only, invisible section of walls on the land, from 2 m
under to 4 m over the edge, rebuilt when the life's region changes - belt
and braces over the controller's step check. `Vaelen.Stream.Write` gains
19.12's `LogVaelenWalk: N days on foot, C crossings, R refused, A aimed, F
fence contacts, P put back`.

DEVIATIONS, said out loud: the host's keys stay DefaultKeys (S is south AND
Speak) until the owner answers Q2 - the one counted commit of ROADMAP 27
step 5 is where WalkKeys lands; `Vaelen.Scene` prints the sky line too, and
an instances line the plan row did not name.

Held by the fence (33 files), the module lists, the status ledger (26
moved-or-new), the shim ledger (10 more beliefs, five of them coincidences
named as such).

### Found on CI run 312 (docs, 2abfdef), 2026-09-25: the Windows leg's long pole sat a quarter of a second past its timeout

The first Windows MSVC Debug leg to run to its end since 19.01 (every one
between was cancelled by the next push) came back 233 of 234: `Run.Door
(Timeout)` at 1800.26 s against the directory's default of 1800. Not a
regression: on run 308 - the PR branch's leg, green, the same day, the same
runner class - the same test passed in 1747.83 s, 52 s under the line.
Between the two trees `Test_Door.cpp`, `Door.cpp` and `Aelvor.cpp` are byte
for byte the same; `Aelvor.h` differs by 19.03b's five struck macros and the
Run module by nothing else of ours (19.09, 19.10 and 19.09b are Scene, Panel
and the Atlas, and the Door suite takes no panel). On the gcc debug build
here the suite passes in 845 s - the MSVC Debug leg is twice as slow, as it
has been on every long pole. The one change: `Run.Door` gets the
3600 s the other long poles of `Tests/Run` (`Run.Walk`, `Run.Aelvor`,
`Run.Climate`) already carry, with the two measurements written beside it.
A regression worth a timeout is a test twice as slow, not one 3 % slower on
a leg that already runs 118 minutes; the leg's own `timeout-minutes: 180`
still bounds it. Run 313 (19.11) carries the same tree for the suite and is
expected to hit the same edge; the push of this note supersedes it.

CI run 314 (3de6a3c), read 2026-09-25 21:05 UTC: ten legs of ten green.
On the Windows leg `Run.Door` passed in 1867.02 s - the third measurement,
and above the old line by 67 s, so the margin was needed and not merely
prudent; the leg's suite 235 of 235 in 6981.79 s. The first fully green run
of this branch since 19.01's 297: every one between was cancelled by the
next push or cut at this edge.

### 16.15, 2026-09-25: the last good save keeps its name - the rename-aside in both stores

What the 19.10 audit left open, closed headless. 16.07's promise was that a
write which fails leaves the previous checkpoint WHOLE, and `Run.Store` holds
the stdio store to it for a disk that fills while the temporary is written.
The audit read the engine's replace and found the other half unkept: the
engine's `Move` with Replace deletes the old file and then renames, so a
rename that fails after the delete leaves the old save nowhere and the new
one under `.writing` - the bytes safe, the NAME not, and `Read` answering
NotFound over a folder that holds two whole saves. (The C library's `rename`
on Windows refuses an existing destination outright: the stdio store, which
only CI's Linux and macOS legs ever asked to overwrite a name, had the same
window by another door.)

THE RULE, in `Vaelen/Run/Store.h` where the `.writing` rule is: every store
sets the old save ASIDE as `<name>.previous` (`PreviousSuffix`, refused by
`IsUsableCheckpointName` like `.writing`) before the new one is moved into
the empty place, and forgets the aside afterwards. Should the second move
fail, the old save is whole under the aside and the new one whole under the
temporary, both kept; should the first fail, nothing has moved and only the
temporary goes. `Read` of a name that is missing while its aside is there
renames the aside back and reads it; `List` shows such a save under its own
name (and reads it, which restores it); `Forget` takes the name, the aside
and the temporary alike, so a forgotten save cannot come back. An aside
whose name IS there is a write in the middle of its replace, or one that
failed to forget, and is not a second save. Both stores line for line:
`Tools/Store/StdioCheckpointStore.h` (a `Rename` seam, so a test can make
the one rename fail that no disk will) and the engine's
`VaelenCheckpointStore.cpp` (UNVERIFIED (engine) as before, parsed: 25 TUs;
the sitting of 16.14 exercises it the day `Vaelen.Save` writes a name
twice).

`Run.SaveAside`, six cases, 81 checks, on real files in a directory of its
own: the rule hides the suffix and the store refuses it by name; the
ordinary replace leaves the new bytes, no aside and no temporary (CONTROL);
the replace that fails halfway answers CannotWrite, leaves the name empty,
the old save under the aside and the new under the temporary, a COLD store
lists one save under the player's name with the OLD tick, reading restores
the name, and the next write of the name goes through; the window as a
crash leaves it, laid out by hand with no store object, reads back the old
bytes and restores the name, while an aside whose name is there is left
alone (CONTROL); `Forget` takes all three and NotFound only when none was
there; and THE PRE-FIX ARM, a store that replaces as the engine's Move did
(delete, then a rename that fails): NotFound for a name whose bytes are
whole on the disk, and nothing for the fixed store to restore either, since
the old save was deleted and not set aside - the fix is in the write, and
this shows it is not in the read.

Failed on purpose, each built and each restored: Read never restoring the
aside (6 checks red across two cases), the name rule accepting `.previous`
(6 red: the rule case and the listing showing the aside as a second save),
Forget leaving the aside (4 red), Write replacing in place with no aside
(2 red: the window has the old save under its name and no aside, so the
failing arm is not the one this test guards). `Run.Store`,
`Run.StoreColdProcess` and `Atlas.InspectDir.ColdProcess` unchanged and
green; `Run.Registry` counts the new suite. The shim ledger refused one name
on the first run, `erase` - `std::vector::erase` after `std::unique` over the
engine store's names, which the shim's TArray also uses inside - listed as
the coincidence it is, beside `begin` and `end` (123 beliefs). CI run 316
green on 01e6bcf, ten legs of ten: `Run.SaveAside` 1.48 s on the Windows
leg, whose C library refuses a rename over an existing name - the first time
a CI leg overwrote a save by name and the aside carried it. Phase 16's gate gains row (n),
met; clause (j)'s migration half and 16.14's sitting remain what keep the
phase from CLOSED.

## 28. Phase 20 - STRESS TEST: opened with the soak

Phase 20 is where the questions the earlier phases wrote down and did not
answer go: the log that grows without bound (Phase 16's close, ROADMAP
section 22: 49 `Log().All()` call sites, a dozen scanning the whole log
every tick), the 500-year AELVOR 256 and its 182 MB save, the cost of a day
after years of play. Section 27 proposes reducing the phase to one soak; the
owner has not decided, and the soak is the instrument either path needs
first, so it is built and the phase is OPENED by it rather than planned
around it. The breakdown of the rest waits on what the soak says and on the
owner's answer to section 27.

### 20.01, 2026-09-26: the soak - three years of the product's world, played a day at a time

`Run.Soak` (`Tests/Run/Test_Soak.cpp`): the subsystem's own world
(`VaelenWorldSubsystem::Begin` - 128 tiles, 300+120 years, Play and Stream,
the climate the default), played through the door for three years of 360
days with Run.Door's round-robin of the eight verbs, a container built and
READ BACK every year, one measurement line per year. LOGGED and not
asserted (ADR-0109): the day's mean and worst cost, the process's resident
set (Linux, from /proc; said as unmeasured elsewhere), the container's size
and build time, the log's event count, the living, the played life. ASSERTED,
because it does not depend on the machine: 1080 days turned and 1080
commands on the tape; people alive every year; every year's container reads
and its trailer is the world's own digest; and THE PIN - the state after
three years, `16954db42400b164`, the same on gcc debug and release here and
required of every CI leg, so that a thousand days of play through the door
are held to determinism as a month is.

What it measured, gcc release (debug in brackets), 2026-09-26:

| | day mean | day max | resident | container | log events | alive |
|---|---|---|---|---|---|---|
| day 0 | | | 34 MiB after Begin (17.9 s), 108 with the container | 26 222 KiB in 209 ms | 221 169 | |
| year 1 | 0.1 ms (0.3) | 43 ms (74) | 108 MiB | 26 481 KiB | 222 885 | 36 256 |
| year 2 | 0.1 ms | 45 ms | 109 MiB | 26 760 KiB | 224 676 | 36 411 |
| year 3 | 0.1 ms | 45 ms | 109 MiB | 27 006 KiB | 226 704 | 36 298 |
| year 3 over year 1 | x1.03 | | +1 MiB | x1.02 | x1.02 | |

Ten years, run once here at release for the record (the CTest entry runs
three): day mean x1.04, resident +4 MiB, container x1.08 (28 562 KiB), log
x1.07 (239 295 events), 36 878 alive; the played person died in year 10 and
the door took up 5501 in region 9. So at this wiring THE LOG QUESTION IS
NOT URGENT: 1 700 events a year on a base of 221 000, the container growing
2 % a year, the day's cost flat. The wiring matters - Lively is not in it,
the colony is not, and 256 is not - and those are the soak's next cells,
each a decision of the owner's (section 27 cuts Lively from the shipped
build). The whole suite costs 19 s at release and 30 s at debug: three
years of play are cheaper than one generation, which is the lesson of
Phase 15's streaming in one number.

THE INSTRUMENT LIED FIRST, twice, and both are written into the test. The
first version built the year's container into a fresh vector and read
resident memory the year after: +50 MiB over three years, which was the
allocator keeping three freed 26 MiB buffers and not the world. One buffer
now serves the whole soak, built once before year 1 so every reading holds
it. The second version reused that buffer without clearing it and the
container DOUBLED every year until its own reader refused it:
`BuildCheckpoint` appends to `Out`, as `SaveSnapshot` does, and its contract
now says so in the first sentence rather than the third. Resident growth is
+1 MiB over three years measured properly, and +50 MiB measured the way a
reasonable person would first measure it.

Failed on purpose, each built: one digit of the pin (1 red), a year one day
short (the days, the tape and the pin: 3 red), the yearly trailer compared
with the wrong digest (3 red). `Run.Soak` TIMEOUT 3600, COST 4000, declared
with the other long poles though it is not one. The frozen census names the
file (WORLD: 572 sites in 112 files, WORLD 208); Kernel 17/17, verify_fast
clean, clang syntax with the build's flags. CI run 317 green on 550f4a1,
ten legs of ten, the pin met on every compiler.

### 19.11b, 2026-09-26: the engine code reviewed before it is built - 22 findings, all repaired

The 3 745 lines of engine code written since the last owner build (19.06,
19.10, 19.11, 16.15's store) had been parsed against the shim and never
compiled. A read-only fleet - six lenses (the real UE 5.6 API the shim
cannot see, UHT and UBT rules, runtime lifecycle, the layering rules, the
contract the docs state, the holes no headless check covers) over every
file, then three refuters per finding on three lenses of their own, a
finding surviving on a majority - returned 35 findings, 25 unique, 22
standing and 3 refuted (81 agents). Every standing one is repaired here,
and the Docs/Reviews record is this section.

THE ONE THAT STOPS THE BUILD. `AVaelenScenery`'s helper read
`Owner->RootComponent` from a free function; `AActor::RootComponent` is
PROTECTED in the engine, and the shim declared it public, so the parse
accepted a line MSVC refuses (C2248). The helper now takes the parent it
attaches under; the shim declares `RootComponent` protected with the
engine's `GetRootComponent()` public, and `Tools/test_engine_shim.py` gains
the mutation (a free function reading it must be refused: 24 mutations,
all caught). Sitting S3 would have ended at its first line.

THE ONES THAT WOULD HAVE SPENT THE SITTING (S2):
- The walker spawns at the origin over no floor and falls; the engine
  destroys it past KillZ about four minutes in, and `Vaelen.Walk` typed
  later found no pawn and said nothing. It asks the game mode to
  `RestartPlayer` when the pawn is gone, stops the fall's speed once
  placed, and says so when there is still no walker.
- `SetMaterial(0, ...)` painted section 0 of sixty-four: every other chunk,
  the near ones under the walker included, drew with the engine's default
  material, which ignores vertex colours. A material per section, in
  Upload; the water's two sections had none at all and now have.
- Every `CreateMeshSection` re-cooks the collision of every section that
  has it, and Repaint cleared and re-created each near section: two cooks
  of every near chunk per chunk per day. Repaint updates the colours in
  place (`UpdateMeshSection_LinearColor`, no positions, no cook), and Build
  uploads the far chunks first so the near ones cook once.
- The fence walls were sized from an edge's two corners; on a slope the
  ground between rises over or falls under the wall. Every wall spans the
  near ground's whole height range, on a component of its own that the
  camera arm and `Vaelen.Probe`'s traces ignore.
- The near chunks were built once for the Begin region and never rebuilt:
  after a crossing the body was put back on far land without collision.
  `OnViewsTaken` rebuilds the ground when the life's region changed.
- `Vaelen.Walk` stood the walker on the region's centroid tile, lake or
  not; it goes through `PlaceAfterDay` first, Run.Walk's rule.
- S2's headless twin for the climate line was the Atlas's plain world
  (no Play, no Stream), and `Vaelen.Walk`'s world has both: measured,
  1581 cold deaths against 1582 at 128 - one world, two lines. The twin is
  now `--empty --stream --climate --want-bound 0 ... --scene --scene-terrain R`,
  and the replay path prints one region's terrain line beside the whole
  ground's for it (Scene::MeasureChunks, the one measure the Atlas and the
  engine now share).
- `Vaelen.Scene` printed the played region's terrain line where
  `--replay --scene` prints the whole ground's: never the same bytes. It
  prints both.
- `Vaelen.Stream.Write` could not print the on-foot summary: only F9
  reached the controller's hook. The subsystem broadcasts OnStreamWritten
  and the controller follows it; F9 and the command print the same line.
- The put-back after a day followed Space alone; `Vaelen.Day` and
  `Vaelen.TakeUp` moved the life without it. The subsystem broadcasts
  OnViewsTaken after a take-up too, the base controller gains
  AfterViewsTaken, and the walk controller puts the body back, and counts
  the crossing and the refusal, at every retaking from where the body
  STOOD - which also counts a crossing on the first turn, which the
  before/after pair around Space missed.
- `Load` retook the map view and never cut the scene's ground: a loaded
  world had an empty Scene() and Layout(). It cuts it as Begin does.
- The gate's `region = life = looked` cannot hold on a crossing day (the
  look is taken before the turn); the clause now reads R == L with K the
  previous line's R, in the row, the gate and the handoff.
- `check_session.py` read a log line from its FIRST category; the engine
  writes `<Category>: <message>` and every composed line's message begins
  with its own `LogVaelenX: `, so a raw Vaelen.log reads
  `LogVaelenWalk: LogVaelenScene: ...` and no S1/S2/S3 line could ever have
  matched. It reads from the last category, and the self-test dresses a
  control the way the engine writes and shows the first-category reading
  refusing it.

REFUTED, and why: the material's raw pointer would be collected at the
first LoadMap (the same asset is held by VaelenViewActor's finder too);
M at the fence facing a non-Near region sends Tab's target instead of
nothing (that is what row 19.11 orders); `Vaelen.Probe` traces meeting
houses and the capsule (S2 runs before the scenery exists, and the walls
now ignore visibility).

CI run 318 green on f0c75b1, ten legs of ten. The S2-close kit followed on
2026-09-27: `Tests/Run/Sessions/s2.session` (the twin above, region 26 - where
the played life of the 128/120 world stands at Begin, Run.Soak's world - the
head of 19.11b, two line prefixes), proven with a stand-in log made of the
twin's own lines dressed `[ts][f]LogVaelenWalk: LogVaelenScene: ...` as the
engine writes; every self-test control held, the other-world arm (the plain
`--scene-terrain 26` run) refused as it must. The control that changes one
hex digit took its digit from the head line on the first session that has
one and refused for the wrong reason; it takes it from an expected line
now, and the committed s0916 pair still holds every control.

Held after: 25 TUs parse against the tightened shim; the ledger 130
beliefs (eight new: the mesh update, the channel response and its enum,
the camera channel, GetAuthGameMode, RestartPlayer,
StopMovementImmediately, a coincidence `Mode`; `ClearMeshSection` and
`AGameModeBase` struck - one no longer used, one a build had seen); the
fence, the module lists, the status ledger; Scene and Atlas entries green
on gcc debug and release with `Replay.Climate`'s three scene lines
unmoved. ENGINE_HANDOFF: S2 builds the commit of 19.11b, and S3 runs on
that build. Two sittings' worth of dead ends, found by reading.

### The shim audited, 2026-09-27: 43 headers read against UE 5.6 by 52 agents - 4 confirmed, 2 refuted, all four applied

19.11b's review had just shown what one false declaration in the shim costs:
`ClearMeshSection` parsed here and does not exist there, and the sitting
that would have found it is the owner's. So before S2 the whole of
Tools/EngineShim was read against the engine's own headers - one auditor
per shim header (43), then three refuters on each claim, an audit of what
is claimed and of what is missing. Six claims came out; two were refuted
on reading (an `FString ==` case-insensitive in the engine and sensitive in
the shim, harmless because every comparison of ours is of equal spellings;
the other a duplicate of the material finding keyed on another file). The
four that stood, each now applied AND each now a mutation of
Tools/test_engine_shim.py (27, from 24) that the pristine tree parses and
the broken one does not:

1. **`TActorIterator` on a null world is a fatal assert in the engine**, in
   the constructor, before any `operator bool` is asked (medium). The shim
   stood it and answered false, and two console commands of VaelenWalk -
   `Vaelen.Probe` and `Vaelen.Scene` - built the iterator (`LandOf`,
   `SceneryOf`) BEFORE testing the world for null. Both helpers now return
   null on a null world, first; the shim's constructor says the
   precondition and takes `const UWorld*` as the engine's does. A parse
   cannot see the order of a test and a construction, so this one is
   documented in the shim rather than mutated.
2. **`SetCollisionEnabled`, `SetCastShadow` and the channel responses are
   `UPrimitiveComponent`'s**, and the shim had them on every
   `USceneComponent` - so a call on a light, a fog, a camera or a spring
   arm parsed here and fails there (low). New
   `Tools/EngineShim/Components/PrimitiveComponent.h`; the ISM, the capsule
   and the procedural mesh derive from it (the engine's intermediate
   classes named in comments, not shimmed); the lights, the sky, the
   fog, the camera and the arm stay scene components. Mutation:
   `Sun->SetCastShadow(false)` on the probe's directional light - caught.
3. **`Engine/Engine.h` only forward-declares `UMaterial`** in the engine
   (medium); the shim's included Materials/Material.h, so the three files
   that hand `GEngine->VertexColorMaterial` (a `TObjectPtr<UMaterial>`) to
   `SetMaterial` (a `UMaterialInterface*`) would compile here and not
   under MSVC, where the derived-to-base conversion needs the complete
   type. The shim's Engine.h forward-declares now, and VaelenLand.cpp,
   VaelenScenery.cpp and the probe's ShimProbeLand.cpp include
   Materials/Material.h themselves. Mutation: that include removed from
   the probe - caught. THIS IS THE ONE THAT WOULD HAVE COST S2: 19.06's
   land is one of the three files.
4. **`APlayerController::SetupInputComponent` is protected** in the engine
   and was public in the shim (low): an override is fine either way, a
   call from outside a controller is not. Protected now. Mutation: a free
   function calling it - caught.

Held after: 25 TUs parse against the tightened shim; the shim self-test
27 mutations all caught, control clean, the reverse control still
refusing; the ledger 130 beliefs, no name added and none struck (the
verbs moved between shim classes are the same names); the fence, the
module lists, the status ledger, the census 572 sites; the 17 Kernel
entries; verify_fast clean. Nothing of the kernel moved. S2 builds THIS
commit now, not 19.11b's, for finding 3; ENGINE_HANDOFF step 0 and
s2.session's `head` say so.

### VaelenScene reviewed, 2026-09-27: 96 agents on 19.05 to 19.09 - 25 findings applied, 4 refuted, two pins moved

The scene module (Terrain, Fence, Layout, Sky; 2,126 lines of code and
headers, 2,223 of tests, after the review) read by six finders, one lens each - integer math,
determinism, the day-turn's cost, the strength of the tests, the contract
against the docs, the edges the engine reaches - and every claim put to
three refuters (code as written, the numbers re-measured, the docs and
the pins). 29 distinct claims; 25 stood, 4 fell. All 25 applied here, and
every new instrument shown failing on purpose (ADR-0149) in two
sabotaged builds recorded below.

**The code (VaelenScene, and its use by VaelenWalk and VaelenUI):**

- **The 20-degree rule held a house's axes only** (Layout.cpp `Level`;
  medium). Along X and along Y at most 291 cm over 8 m - and up to 27
  degrees on the diagonal, measured 69 houses over 20 degrees on the
  `Vaelen.Walk 128 120` world, the steepest 29.7. The roadmap promised
  20. Now the two diagonals too, at 291 * sqrt 2 held exactly as squares.
  THIS MOVED THE LAYOUT DIGESTS, the counts unmoved: Atlas.SceneLayout128
  8542fca56e445402 -> 6917612c1344027f (and Scene.Layout, which now
  asserts it), Replay.Climate's LAYOUT line ead1d4340f2cdd08 ->
  6e23ade67f848db7. Two pins, one cause, one commit.
- **The walk opened in the dark** (Sky.cpp `SunOf`; medium). A played life
  has Awake 0 from its taking-up to its first day turn, and SunOf called
  Awake 0 night - so `Vaelen.Walk`'s first sky, and AVaelenLand's after
  Begin, had the sun at elevation 0 and the light off, whatever the day.
  Now `SunOfLife`: a life alive without hours yet stands at the day's
  first hour, dawn in the east; nobody, and a dead life, are night - and
  night is UNDER the horizon (elevation -100; it was 0, which no light
  could tell from dawn), the engine's sun on from the horizon up.
  MeasureSky and AVaelenLand go through the one function. No pinned
  line reads Awake 0 (the Atlas's sky pins set 16, Replay.Climate's sky
  is day 31); the S2 twin's sky line, in no kit, now says `azimuth 900`.
- **The day turn's one growing term** (Layout.cpp `Overlaps`; medium).
  Every plot asked every house of its region, H^2/2 a region, and the
  houses follow the coarse population, which grows with the years: 34 ms
  at 256 after 800 years. Houses are bucketed by land tile now, and a
  plot asks its own tile's bucket alone - by the slot it was drawn from,
  no search - since a house's centre is 4 m inside its tile and two
  houses in different tiles are 8 m apart on the axis that parts them
  (a tile narrower than a house asks its neighbours too). The same
  predicate: every house that could overlap is among those asked.
  Digest-neutral, proven by the pins above and the S2 twin's lines. A
  first version found the neighbouring tiles by binary search and was
  SLOWER than the scan it replaced (31.9 ms against 22.6 at 256/420
  years): nine searches a plot cost more than four hundred comparisons.
  MEASURED with the review's own harness, AELVOR 256 after 300 + 120
  years, best of five: BuildLayout 22.6 ms before, 15.3 ms after - WITH
  the diagonal rule's four extra HeightAt a plot (about 6.6 ms of the
  23,415 plots) inside it; at 128, 5.8 ms before, 5.0 after.
- **`Middle` rescanned the whole map per call** (201 x 65536 tile visits
  at 256, 6.3 ms; 27.7 ms at 512) and **`Path` zero-filled two N-word
  arrays per road** (2 MB a road at 512). Each region's middle is found
  once over its own land (ascending, the same first minimum), and the
  A*'s arrays are kept across roads and reset on the tiles touched.
  Digest-neutral, the same pins.
- **`Repaint` rebuilt each near chunk at the full lattice every day**
  (VaelenLand.cpp; 2.5 ms a chunk) to recolour it. The near chunks' bare
  meshes are kept from Build and the snow painted on a copy.
- **`TActorIterator`-style edges of the scene:** `BuildChunk` guarded on
  `CX * 16` in uint32 - CX = 2^28 wrapped to chunk 0 and answered true;
  guarded on the chunk index now. `TerrainStats`' vertex and triangle
  tallies were uint32 and a map BuildGround admits (8192 a side) has 2^33
  triangles; uint64 now, the line printed through uint64 already.
  `LatticeZ` read "is this a tile centre" AFTER the rim's clamp, so the
  west and north outer half tiles lost the wrinkle on every centre row
  and column while the east and south kept it - cosmetic, latent (AELVOR's
  rim is sea, no digest moved), fixed and instrumented on a hand-drawn
  all-land map. `Placed` is hashed raw and had no `static_assert` on its
  size where `TerrainVertex` has one; it has.
- **Region 0 meant three things** (VaelenLand.cpp `Build`): the scene's
  "whole map", the fence's "no tile", and the engine's near loop's "every
  chunk holding sea" - 59 of 64, cooked, under a line that would say
  "all". One rule now, `Scene::ChunkHolds`, used by MeasureChunks and by
  the engine's near chunks alike; Build refuses region 0 and `Vaelen.Walk`
  says "nobody is played ... Vaelen.TakeUp first" instead of building.
- **The engine's `static_cast<int64>` of a double truncates toward zero**
  where TileOfPoint floors: a floor only at X >= 0. `Cm()` floors, at the
  controller's five sites. **The walker's 106 cm** was 96 + 10 written by
  hand in two modules: `VaelenWalkBody` (VaelenUI's header, since
  VaelenWalk depends on it) holds the capsule and the clearance, and the
  walker, the controller and Vaelen.Walk read it.

**The tests (Tests/Scene; 32 cases from 26, 1.58 M checks):**

- Test_Layout: the layout digest ASSERTED (it was logged, and the CMake
  comment "the same digest by another wiring" described a check that did
  not exist); the slope rule asserted for every house on the real ground
  and on one four times steeper, where the rule is shown to have had plots
  to refuse; the roads' endpoints in their route's regions and each road
  as long as a breadth-first search's shortest walk; `Roads + Unrouted ==
  Net.Open`; a colony's pit, on the region's middle, the very tile of its
  square (the pit branch ran under no pinned world); the played person
  standing nowhere and the company flagged, through the life and through
  the world's Played alike; AimAt's cone at 29.7 and 30.1 degrees, its
  reach at 300 and 301 cm, its tie in both orders (the four figures it had
  sat at 0, 5, 90 and 180 degrees, and a cone of 60 answered them all the
  same); floors under two loops that could run zero times.
- Test_Terrain: the lake surface - the one thing 19.05 invents - asserted
  from a flood fill of the map's own lake flags, and by a hand-drawn
  five-by-five map with the answers worked out by hand (the old clause
  compared a centre to the bound it is DEFINED as, and could not fail);
  HeightAt against the triangle the mesh's OWN index list holds under the
  point, the outer half tiles sampled (the old second instrument
  hard-coded the diagonal, and a mesh cut the other way would have passed
  it); the winding consistent - every interior edge walked once each way,
  a triangle turned over caught in-test where the unordered count is
  blind; `MeasureChunks` by region against a plain scan, region 9 at 128
  pinned (05f5e0cefbe78608, two chunks) and the engine's line rule under
  a headless test at last; IsSteep's threshold by known answers (0.9917
  not steep, 0.9918 steep); the 64-bit tally; the rim's wrinkle on all
  four sides; the two whole-map terrain digests pinned in the test.
- Test_Fence: each edge IS the side between its two tiles (a centimetre
  either way from its middle); every region of the frame has a walkable
  tile (the premise `PlaceAfterDay` rests on, a measured fact now); the
  sea search's floor.
- Test_Sky: night under the horizon, a life's dawn; the paint at the full
  lattice on the map's south-east chunk, the far edge included; a
  known-answer control on a four-by-four all-land map with frost on its
  last tile - 81 white points, 17 of them past the map's edge.

**Shown failing on purpose (ADR-0149), two sabotaged builds, the
variables kept:** (1) Level never refusing, a cone of 60 degrees, the
company flag never set, the played person standing like anybody, roads
over land alone, the north and south sides' corners swapped, the rim
left unpainted, no dawn, night at 0 - Layout 5 cases of 9 failed
(766 slope failures, 4 shortest-path, 6 played-and-company, 2 cone, the
pin), Fence 1 of 4 (16,084 side failures), Sky 1 of 5 (the 4 sun
checks); the rim control needed the hand-drawn map to bite (AELVOR's rim
is sea, painted the same either way) and fails with it: 64 white of 81.
(2) The quad cut on the other diagonal, the region next door counted in,
the highest shore for the lowest, the threshold at 131, the tally in 32
bits, the chunk guard on the wrapped product, the centre read after the
clamp - Terrain 7 cases of 14 failed, each the one aimed at (3,963
triangle failures, 1,933 lake, 14 chunk, 3 tally, the rim, the two known
answers, the pins). Every case passes on the restored tree.

**Refuted (4):** AimAt's int64 squares overflow only 30,000 km from a
figure (the map is 32 km); `PlaceAfterDay`'s two-cause false is the
documented contract and no map has a region without a walkable tile
(now asserted); the two header comments were the project's own
convention, the unassigned land they described does not exist on any
map; and the engine's "region 0 as every chunk" was a second reading of
the finding above, moot once fixed. One of the 25 was found by two
lenses at once (the rim).

**Held after:** the four Scene suites (33 cases), Atlas.SceneTerrain128
and its Before, Atlas.SceneLayout128 (re-pinned), Replay.Climate
(re-pinned LAYOUT, TERRAIN and SKY unmoved), the S2 twin's climate and
terrain lines byte for byte (`cold deaths 1582`, region 26
7fce7d5a0851289f, all 105208c54e3c6ea9); 25 TUs parse, the ledger 130,
the fence, the census. S2 builds THIS commit (`^VaelenScene reviewed`):
it carries the shim audit's include and the engine changes above.

CI run 323 green on 71702f2, ten legs of ten: the two moved layout pins
agree on every compiler.

### 22.01, 2026-09-27: the front end as pages of text - title, loading, pause; F5, the autosave, Continue

Section 27's step 7, headless for S4: the product's first screen without an
asset, a Blueprint or UMG, in the words the HUD already draws with. STATUS:
UNVERIFIED (engine) - parsed against the shim (25 TUs, 29 self-test
mutations, 140 beliefs: ten new), never compiled; sitting S4 builds it.

**What a player meets.** The HUD draws the front end's page BEFORE the
world's page (Vaelen/View/Panel.h's, digested and pinned; the front end's
rows are host text and pinned by nothing):

- **Title** (no world begun): `Enter` a new world (AELVOR 128, 120 years);
  `F8` continue from the newest save - named on the page with its tick, or
  "no save yet"; `Escape` quit.
- **Loading**: drawn on the frame of the key, and the console lines the page
  chose run on the NEXT frame (the one deferral in the UI, a next-tick
  timer: it fires once, and the world moves on the same `Vaelen.Play` or
  `Vaelen.Walk` line a sitting would type - ADR-0138 holds, nothing moves on
  a frame). Through the console on purpose: the UI names no module that
  holds a world (the fence), and a typed line and a pressed key are one line.
  The base controller runs `Vaelen.Play 128 120 1` and `Vaelen.Load <save>`;
  the walk's runs `Vaelen.Walk 128 120`, and for Continue `Vaelen.Load <save>`
  then `Vaelen.Walk` - which now WALKS a world already begun (builds the
  ground, the sky, the scenery and places the walker around it) instead of
  refusing to begin a second; the walk loads nothing itself, as the fence
  says.
- **Playing**: the world's page as before; `Escape` pauses, `F5` saves as
  `quick` (the store keeps the one before as `quick.previous`, 16.15).
- **Paused**: year, day and days lived; `Escape` back; `F5` save; `F9` the
  stream; `F10` quit. While paused no verb, no day turn, no Tab and no step
  or look of the walker reaches the world - the stream is exactly what it
  would be without the pause, since a pause is no input.

**The autosave** (VaelenWorldSubsystem::AdvanceDay): every ten DAY TURNS,
after the views are retaken, `Save("autosave")` - counted in turns and not
in frames or seconds, so the same play autosaves at the same days
(`Vaelen.Day 100` counts a hundred at once and saves at most once, at its end); `SetAutosaveEvery(0)`
turns it off (a batch of N days at the console counts once); `LogVaelenWorld:
autosave <path>` or the refusal by name. The
store's rename-aside keeps `autosave.previous`. Cost: a container of the
128 Play+Stream world is tens of megabytes (16.01, 20.01), a fraction of a
second every ten Space presses; measured only on the owner's disk.
`NewestSave` picks the highest TICK from the containers' own headers (the
lowest name at a tie): no clock, no file time.

**What S2 and S3 see of it.** At launch the title page is up; typing
`Vaelen.Walk 128 120` at the console still works and prints the same lines
(the page goes away once a world is begun) - or `Enter` does the same. The
one key that changed meaning is `Escape`: it pauses the world (and, on the
title page, quits) - the console's own key is untouched.

**Beliefs (ten), until S4 compiles them:** `EKeys::Enter`, `Escape`,
`F5`, `F8`, `F10`; `UEngine::Exec(UWorld*, const TCHAR*)` (the engine's
third parameter defaults to the log); `UWorld::GetTimerManager()` and
`FTimerManager::SetTimerForNextTick(Obj, &Class::Method)`;
`APlayerController::ConsoleCommand` (quit goes through the console's own
`quit`, as the engine's QuitGame does); `AHUD::GetOwningPlayerController()`.
Two new self-test mutations: a key the engine does not have (`F13`), and
the deferral asked of the actor rather than the world's timers - both
caught.

**Reviewed the same day by two read-only agents** (one against the UE 5.6
API, one adversarial on the pages' logic); what they found and what moved,
before the second push:

- The title page asked the store for the newest save ON EVERY FRAME, and
  the engine store's List reads and digests every container whole: a
  hundred megabytes a frame with two saves. The controller composes the
  page's rows once, when the page changes (`RefreshFront`), and the HUD
  draws them as it draws the panel's - it composes nothing, as its header
  promised since 14.09; the pause row's year and day are the controller's
  now. What remains: List still reads every save whole, once per launch -
  26 MB a save at the ship cell, minutes at the 2.37 GB Lively cell -
  where Store.h promised a header read. Follow-up: a header-only List (a
  `ReadCheckpointHeader` in VaelenRun, a partial read in both stores).
- `FPlatformMisc::RequestExit` closes the whole EDITOR under play-in-editor;
  quit goes through `ConsoleCommand("quit")`, which the editor turns into
  "stop playing" and a package into an orderly exit. Under play-in-editor,
  `Escape` (Stop) and `F8` (Eject) are the editor's before the game sees
  them: the pause and Continue exist under `-game` and in a package, where
  the sittings run; Enter, F5, F9 and F10 are free everywhere.
- `Vaelen.Day 100` turns the day one at a time to time each turn, and would
  have autosaved ten times inside one typed line: it counts once now
  (`AdvanceDay(1, false)` in its loop, `CountForAutosave(N)` after), so a
  batch saves at most once, at its end; a hundred presses of Space save at
  every tenth. Negative days count for nothing.
- `.stream` files sit in the same folder and pass the name rule; the store
  listed them at tick 0, and on a first launch after an F9 the title page
  would have offered one. `NewestSave` skips what this build could not read
  as a container (version 0).
- The walk's "landed" asked for the body PLACED, which the retaking sets
  and which can come before Vaelen.Walk respawns a walker that fell while
  the title page was up: it asks for a body only.
- "A few seconds" for a Begin measured at 17.9 s release (20.01), so a
  Development build's half a minute of a frozen window: the page says so.
- Newest is the highest TICK, and ticks are not comparable across worlds:
  after experiments at another size the title offers the older world's
  later save; the page prints the name and the tick, and the rule stays
  clockless on purpose.

**What is not here, on purpose:** a quit-to-title (the host holds one
world, Begin's rule; quit and Continue is the loop), a save chooser (the
newest save is the one a player wants; `Vaelen.Saves` lists them), any
font, colour or layout beyond the rows of 14.09 - polish is Phase 22's
remainder after a stranger has played.

### 22.02, 2026-09-27: a listing reads heads and trailers, not files

The follow-up 22.01's review named. `StoreEntry` promised its fields "from
the container's own header, so a chooser can show a save's tick and version
without loading two gigabytes to find out" - and both stores loaded every
save whole and digested it, 26 MB a save at the ship cell, minutes at the
2.37 GB Lively cell; the title page pays one listing per launch.

- **`ReadCheckpointHeading`** (VaelenRun): the head and the section table
  from a container's first bytes - at most `CheckpointListingBytes`, under
  two kilobytes (the head, 56 bytes, and 64 rows of 30, the table's cap) -
  and nothing else: no trailer, no section digest, no payload. The
  refusals a whole read gives from the head alone (magic, version, inner
  version, a required flag, the table's count and order), Truncated when
  cut inside the table; the STATE row's offset and length, where the
  image's trailer lies. A listing BELIEVES the head; Read verifies.
- **`ICheckpointStore::ReadPart`** (Offset, Length): the stdio store
  seeks; the engine's opens an `FArchive` through
  `IFileManager::CreateFileReader` and seeks (seven beliefs: the reader,
  its class, Seek, TotalSize, Serialize, IsError, and FileSize for the
  size - 147 in the ledger). A store with no better way inherits a default
  that reads whole and copies the part.
- **`DescribeSave`**: ONE describer for both stores' `List` (16.14's lesson
  again: one reader) - two partial reads, the head and the trailer's eight
  bytes, and the size as the disk gives it. What is not a container this
  build reads is listed by name and size with every field 0, so the title
  page's `NewestSave` skips it (22.01's rule, version 0).

MEASURED by the store's own count of bytes pulled off the disk (Run.Store,
`AListingReadsHeadsAndTrailersAndNotFiles`): a listing of two saves reads at
most 2 x (1976 + 8) bytes where each save is many times that, and says of
each exactly what a whole read says (tick, version, sections, the image
trailer); the CONTROL, a Read, costs the file. A flipped payload byte is
nothing to the listing and Corrupt to Read - the division of labour,
asserted. Run.Checkpoint, `TheHeadingIsReadFromTheFirstBytesAlone`: field
by field against ReadCheckpoint, exactly the head and table's bytes
suffice, one fewer is Truncated, each refusal by name, and the trailer
flipped is Corrupt to the whole read and nothing to the heading.

**Shown failing on purpose (ADR-0149), one sabotaged build:** ReadPart
reading the whole file and copying (the bytes count: caught), the trailer
read at the STATE section's start (the digest: caught), a cut table read
as a shorter one (Truncated expected: caught; and the cut file listed with
fields set: caught). Every case passes restored.

Shim: one new self-test mutation (the reader asked of FFileHelper, which
has none - caught, 30). ENGINE: UNVERIFIED until S4 compiles the seven.

Found by Run.Shuffled the same hour, before the push held: the first HALF
of a save - head and table whole, payload cut - described as a save of
version 2 where the whole read had said Truncated, and Run.StoreColdProcess's
control (a half file under a plain name lists with no version) caught it.
The heading now says where the last section ends (`PayloadEnd`), and a
file shorter than its own table claims is listed by name and size with
every field 0. Run.Store holds the half file beside the stray and the cut.

### 22.03, 2026-09-27: `check_cook.py` - a package checked against what the code asks of it, and the UAT line

Section 27's step 7, the last headless item before S4's package. A package
that starts and draws no house is worse than one that refuses to start: the
scenery finds its shapes by NAME at construction (`/Engine/BasicShapes/Cube`,
ConstructorHelpers), the ground paints with the engine's vertex-colour
material when M_VaelenTile is not on this disk, the default map is the
engine's Entry - strings in .cpp files, none of them an asset the cooker can
see from a map. `Tools/check_cook.py <staged directory>` reads the two
manifests UnrealAutomationTool stages with every build (one line per file,
UFS and NonUFS) and refuses a package missing any file the code names.

What is required is DERIVED, not listed: every `/Engine/...` literal the
engine modules' sources name (today the four basic shapes, their material,
the vertex-colour, grid and default materials) as `Engine/Content/<path>.uasset`;
the GameDefaultMap of DefaultEngine.ini as a `.umap`; the three
Config/Default*.ini and the .uproject; an executable, Development or
Shipping by name. Every `/Game/...` literal is optional and noted absent
(the code falls back). Backslashes, case and a manifest named instead of
its folder are all the same package. `Kernel.CookSelfTest`: the complete
package accepted, each required file missing refused by name, no executable
refused, the Shipping name accepted, the optional asset a note, a folder
without manifests refused as not a staged build - fourteen controls.

The UAT line and the check are ENGINE_HANDOFF's S4 step 0. If the shapes
come back refused, the cooker did not follow the CDO's finder: the config
line `+DirectoriesToAlwaysCook=(Path="/Engine/BasicShapes")` under
`[/Script/UnrealEd.ProjectPackagingSettings]` in DefaultGame.ini is the
fix, and a config line is the owner's (section 27).

### Section 27 step 2 measured, 2026-09-27: why Play+Colony offers nobody bound at 128 - the colony's ground, not the world

The timebox was a day; the answer took an afternoon and one instrument. The
question section 27 asked (step 2, and the second of its three risks): the
premise of the game is a bound life, `StartRules{}` asks for one, and the
40-second Atlas cell that carries the colony (Play+Stream+Lively+Colony, the
`full-*` goldens) is offered nobody at 128. WHY, measured on the two worlds
of the question, from one seed, with a scratch probe against the release
libraries and then `Run.Bound` (`Tests/Run/Test_Bound.cpp`), which pins it:

| world (AELVOR 128, 300+120 years) | detailed region | its culture / bondage bits | alive | aged 16-40 | bound | bound in the window | `TakeUp(WantBound=1)` |
|---|---|---|---|---|---|---|---|
| Play+Stream (the SUBSYSTEM's world, no colony) | 26, the busiest | 1 / 7 (debt, capture, birth) | 1428 | 522 | 119 | 45 | person 3580, bound |
| Play+Stream+Colony (the Atlas cell; Lively changes nothing) | 75, the busiest WITH ORE, the colony founded there | 3 / 0 (none) | 1359 | 503 | 0 | 0 | nobody |

**THE CAUSE IS TWO RULES MEETING.** `Aelvor::Begin` details one region for
the pre-play years: the busiest, or with `Options::Colony` the busiest that
has ore under it, because a colony is people put on rock (`BusiestWithOre`,
copied from the Atlas). On AELVOR 128 those are different regions, 26 and
75, and the two belong to different cultures. A culture's customs
(`NormSet::BondageAllowed`, 05.04) say which bondage institutions it
allows, each of the three drawn at 500 per mille from the culture's
identity: of AELVOR's five cultures, culture 1 allows all three, culture 2
allows debt and birth, and cultures 3 and 4 allow NONE. Every entry
`Bondage.cpp` has asks the culture first - debt (`Allows(Culture, Debt)`),
birth (`Allows(Culture, Birth)`), capture - and the promotion path binds
only what an earlier detail left in the region's strata, which a first
detail has none of. Region 75 is 1359 people of culture 3: nobody there can
be bound by any rule the kernel has, in 120 years or a thousand. Not the
size (the window holds 503 lives), not the age window, not the colony's
hands (1100 of them, 463 lifted): the ground the colony rule chose, and
the customs of the people on it. The Lively cell reads the same numbers.

**AND THE PRODUCT'S WORLD IS NOT THAT CELL.** `VaelenWorldSubsystem::Begin`
asks for Play and Stream and never the colony (`Source/VaelenGame/Private/VaelenWorldSubsystem.cpp`),
so the game's world details region 26, where 119 are bound after 120 years
and 45 of them are inside the default window: the premise IS in the
product's world as it is built today. Only the host's `Rules.WantBound = 0`
line (twice: Begin and the load path) hides it, and that line is the
owner's by this section's own rule. Section 27's risk sentence ("the
premise not in the world as measured") was written from the Atlas cell and
is narrower than it read: it is the COLONY cell that lacks the premise.

**THE CHEAPEST FIXES, for the owner to choose from - none applied, none
moves a pin here:**

1. *Ship the world as measured*: the subsystem's `WantBound = 1` with the
   printed fallback to 0 that step 2 already names. Two host lines. The
   game then starts person 3580 of region 26, bound, aged in the window; a
   map that holds nobody bound falls back and says so in the log. No kernel
   digest moves. This is the fix section 27 assumed and it is enough for
   S3's "a bound life" clause.
2. *If the colony must be in the shipped world*: `BusiestWithOre` picks,
   among the ore regions, the busiest whose MAJORITY CULTURE allows debt
   bondage. Measured at the moment of the choice (year 300): region 63
   (921 people, culture 2) instead of 75 (1385). One kernel rule in
   `Aelvor.cpp` and the Atlas's copy; every Colony world's digests move
   (the `full-*` goldens, `Run.Aelvor`'s colony day, the gate cells), so it
   is a re-freeze commit in the 18.10 form and the owner's to authorise.
3. *Or the colony holds its hands*: 11.04 already says "a region that
   keeps people bound with nobody to hold them is what a colony IS", and
   `BondState::Holder = 0` means the region itself. Founding a colony
   could bind its hands to the region (a Promotion entry with holder 0,
   custom or no custom). A design change to Bondage or Mining with a
   Phase 11 gate behind it; the most game-like answer and the most
   expensive.

The instrument stays: `Run.Bound` costs two 128 worlds, which `Run.Climate`
already pays on every leg (measured here: 42 s on gcc release, 82 s on gcc
debug, timeout 3600 as its sibling's), and pins the region, the culture, its bits, the
seven counts and the person, so that the day one of the three fixes lands
the suite names what moved. Sabotaged on purpose on the release build
(ADR-0149, the variable kept): the expected bits of region 75 set to 1 -
`R.BondageBits == 1` refused with the actual 0; the expected person set to
3579 - refused with 3580; and the control's `WantBound = 0` set to 1 -
`Taken != 0` refused, since region 75 offers nobody bound. All three back; `Run.Bound` 2 of 2 on release and debug after, `verify_fast`
clean. CI: run 328 on c8ac9bf was in progress when this pushed and is
cancelled by it, as 327 was; the run on this commit is the one to read.

**`Replay.Bound`, the same afternoon: the premise held by an entry.** Step 2
also asked for the bound start's stand-in, and the measurement above says
where one can be written: `VaelenAtlas --stand --size 128 --years 120
--want-bound 1` (the climate world, Play only, as the 18.10 stand-in) takes
up Erdass of Krukraldord, 40, bound to Okigerdo, and writes thirty days and
32 intents - `Tests/Run/Streams/aelvor128-bound-stand-2026-09-27.stream`.
`ReplayPlayed.cmake` learns `WANTBOUND` (default 0, the literal every entry
passed until now) and `BOND`, the page's own row about the bond, so that a
replay held to a bound life is held to the life BEING bound and not only to
four digests. `Replay.Bound` (-DERA=--climate -DWANTBOUND=1) pins Erdass's
month: state fa3a942904aaeb26, log 0ccf228b6b72f976, life 8818b318eb76441b,
panel 41268c2b1206c449, the climate line Replay.Climate's (the same world on
the same day), 19 taken and 13 refused by the world - "could not eat:
nothing to do it with", what a bound life at 128 is like today, pinned
rather than argued. THE CONTROL, `Replay.Bound.AsFree`: the same tape
without the rule is REFUSED by the replay (exit 1, one wrong taking: the tape
says Erdass, a host asking for whoever comes offers Dokdahum), and the month
it prints on the way is Dokdahum's, Replay.Climate's four digests exactly -
the thirty-two intents are the same, who lives them is the host's rule alone,
told to the replay and never read from the tape (Door.h). The driver learns
`WRONG` for it: a refusal pinned by its reason, so a replay that read the
rule from the tape and ran clean fails the control. The first version of
this control expected the free month to run CLEAN and was red on its first
run - the refusal is the better control and is what is kept.
Replay.Bound joins the gate list as the nineteenth, the only entry with the
premise in it. Sabotaged five ways through the driver on the release build:
WANTBOUND dropped against the bound line, one recorded Give re-aimed
(4714 -> 4715), one life digit changed, the bond row expected for another
holder, a BOND too short to be a row - each refused by name; and the control
replayed WITH the rule runs clean and fails the control for it.

**The bound life's larder, measured the same evening (the third risk, the
fun).** Replay.Bound's month reads "could not eat: nothing to do it with"
six times, and a page that says so six times in thirty days is the risk
section 27 names third. Measured with two scratch probes against the release
libraries, on the --stand world (Play, climate on) at the moment of the
start: Erdass (person 3610, family 393, twelve alive at the table) is taken
up with a house stock of 0 grain and a region stock of 0, where Dokdahum
(family 39) starts with 103. The verbs are sound - a day of work brings 2
grain into the house, a meal takes 1, and nothing between days takes it
back, so Erdass eats on any day after a day of work (10 days driven by hand:
day 1 refused, every meal after a work day taken). The six refusals are the
stand-in writer's order (Eat on days before any Work), not the world's. But
the EMPTY LARDER is the world's, and it is not the rule for the bound: of
the 46 bound aged 16-40 in region 26, 7 start with nothing in the house
(median 60 grain, mean 68.5, households of 16), against 43 of 472 free
(median 84, mean 89.9). Erdass is one of the seven because TakeUp takes the
LOWEST person index the rules allow (Start.cpp), and 3610 is the lowest
bound index in the window. So the premise life the product would start
today is, by an accident of index order, one of the poorest houses of the
region - "you own nothing, and the house owns nothing either" - and the
first page a stranger reads says so. Whether that is the game (work first,
eat after: the premise made concrete on day one) or a bad first page is a
design decision and the owner's; the cheapest lever if it is the latter is
in the start rules (a preference among the offered, as PreferOre already is
- a house with grain, or the poorest on purpose), which moves the person
every bound entry pins and is therefore a re-freeze. Not touched.

The `--empty` play was the wrong instrument for this question and is
written down as such: it takes nobody up by design (14.03), so its "0
taking(s)" says nothing about the offer. The probe read the offer.

### The page's wording, 2026-09-28: "could not eat", and the view digests that moved with it

Replay.Bound's page read "Erdass could not ate: nothing to do it with" six
times, and Test_Panel pinned "Eikha could not walked: too far to walk" as
the row a refusal makes. `PlayerHistory.cpp` had one verb table, `Told` -
the past tense, "ate", "walked", "took from" - and used it after "could
not". A stranger reads that row first (section 27, the third risk), so the
refused sentence now takes `Meant`, the infinitive: "could not eat", "could
not walk", "could not take from". Nothing in the world moved: the chronicle
composes its text from the event log at read time, so every STATE and LOG
digest in the tree is the same byte, and the release suite says so - 244 of
254 entries green with no pin touched, and the 10 red ones exactly the
entries that hash a VIEW's text:

| moved | before | after | why |
|---|---|---|---|
| `VAELEN_LIFE_FROZEN_TEXT` (Player.LifeHistory) | 3727cebce1fc782c | 7b2fd0311b38a004 | the exported life's twelve records, one of them a refusal |
| `VAELEN_PANEL_FROZEN_PLAYED` / `_WALK` (View.Panel) | 777351768a3a4fc6 / 77038fcf880e61c7 | fbc0e50f6b16ee9c / 890302c885b31b9d | the page's refused row |
| Replay.Played, life | 654e2de6455d8b7a | 3039c736974e7503 | the life view carries the chronicle's text; state, log, PANEL unmoved |
| Replay.Climate, Atlas.Keys128, Replay.Bound.AsFree, life | 7406a01f544161f6 | b351e2246441036a | as above; both pages unmoved |
| Replay.Bound, life and panel | 8818b318eb76441b / 41268c2b1206c449 | 313303cf74469015 / 64a084c49b348f45 | the only page in the tree with a refusal among its last rows |

**The engine's log of 2026-09-16 cannot be rewritten**, and Session.SelfTest
compares it to the headless line byte for byte, life digest included. The
session reader learns one key, `moved <old> <new>`: a VIEW digest the log
carries for a wording the view no longer has, read as the new one - that
16-hex token exactly, nothing else on the line. `s0916.session` carries
`moved 654e2de6455d8b7a 3039c736974e7503` with the reason beside it, and the
self-test holds the key to two new controls: with the `moved` taken out the
log is refused at that digest (the substitution does work), and a `moved`
naming a wrong new value is refused (it does only the work it says). The
world's digests never move this way, and a session that said so of them
would be refused by the same control. Streams/README.md and ENGINE_HANDOFF
keep the line the engine printed and say what its life digest reads as now.

### Found on CI run 332 (05f2ca7), 2026-09-28: the parse job's long pole sat 39 seconds past its timeout

Run 332 came back nine legs of ten green - Windows, macOS, both releases,
both noasserts, both debugs, the format - and "cancelled" as a whole because
`engine modules parse (clang 18)` was cancelled by its own `timeout-minutes:
10`: the shim self-test (30 mutations since 22.02, each a compile of the
engine modules) took 9 min 21 s on that runner, against 6 min 13 s on run
331's, and the `Kernel modules` step after it was cut at 02:03:10, ten
minutes to the second after the job began. Not a regression of ours: the
same self-test, the same mutations, a slower runner - the same class as run
312's Windows edge. The job gets 20 minutes, with the two measurements
beside it, and the leg's suite is untouched.

CI so far this stretch: run 325 green (ed087b9, 22.01); run 329 green
(7f2aaa4, Run.Bound on ten legs); run 332 nine of ten on 05f2ca7 (the
wording re-pins: Replay.Bound, Replay.Bound.AsFree, Session.SelfTest with
`moved`, the two pages and the life text all green on every leg that ran
its suite), the tenth cancelled by the timeout above; 327, 328, 330 and 331
cancelled by the pushes after them.

CI run 333 (c306851), read 2026-09-28 07:46 UTC: ten legs of ten green, the
parse job in 7 min 44 s under its new line. The first fully green run since
329, with Replay.Bound, Replay.Bound.AsFree, the `moved` session key and the
re-pinned pages and life texts on every compiler.

### The eleventh leg, 2026-09-28: MSVC release, the configuration that ships, run by CI at last

CI run 334 (9135c95): ten legs of ten green, as 333 was. And then the
review of 2026-09-14 (section "eight CTest legs named") said it in one
clause and nothing followed: `windows-msvc-release` has had a preset since
Phase 00 (`CMakePresets.json:150,226`, RelWithDebInfo) and no job ran it.
The product ships MSVC with the optimiser on - the Shipping package is this
kernel under the noasserts presets' flags - and every frozen digest in the
tree had been agreed by MSVC Debug, Linux release, Linux noasserts and
AppleClang, never by the compiler and optimiser a stranger's copy carries.
Fix64, the seeded PRNG and `-ffp-contract=off` are how the kernel keeps
ten compilers on one digest; an optimiser nobody ran is the one place they
had not been asked.

The Windows job becomes a matrix of two presets: `windows-msvc-debug` as
it was (`-E Shuffled`, the leg already runs an hour) and
`windows-msvc-release`, the whole suite with the shuffles, since release is
the fast leg. Eleven jobs, nine of them CTest. The first run says what it
costs; the leg's `timeout-minutes: 180` bounds it as the others'. If a
digest differs there, that is the finding this leg exists for, and it is
worked as a defect of ours before anything else ships.

CI run 335 (5151013), read 2026-09-28 21:46 UTC: eleven legs of eleven
green. The release leg's first numbers: build 8 min 32 s, the whole suite
with the shuffles 35 min 59 s, 45 minutes end to end - against 1 h 59 min
for the MSVC debug suite without them, and 27 minutes for gcc release on
Linux. Every frozen digest in the tree now agrees under the compiler and
optimiser the product ships with; nothing moved.

### The bound life played three years, 2026-09-29: the premise is a row on the page and nothing else

CI run 336 (cae78ef): eleven of eleven green. Then the question the two
larder probes left open, measured the same way: what does the premise life
come to when it is PLAYED - not thirty days of a stand-in but the three
years Run.Soak gives the free life, in the product's world (Play+Stream, the
climate, 128/300+120), by the same round-robin of the eight verbs through
the Door. A scratch probe against the release libraries; the free control
comes to Run.Soak's own pin, `16954db42400b164`, so the probe is the soak.

| three years by the round-robin | bound (WantBound 1) | free (WantBound 0, Run.Soak's life) |
|---|---|---|
| who | Esvuhurdu, person 3580, family 65 (30 at the table), region 26, held by 2892 | Dikrisso, person 3575, family 316 (22), region 26 |
| alive / food / health / rest after 3 years | 1 / 255 / 255 / 255 | 1 / 255 / 255 / 255 |
| meals refused | 0 of 135 | 0 of 135 |
| house grain, year 1 / 2 / 3 | 64 / 114 / 154 | 94 / 137 / 185 |
| bond after 3 years | still Bonded to 2892, who is alive | free |
| state | `6e9f76c02755513c` | `16954db42400b164` |

The bound life is as safe as the free one: it eats every meal, its house
grows by fifty grain a year, nobody frees it, nobody hardens it (fifteen
years for that), the holder outlives the three years. And that is the
finding: **in the product's wiring the bond is read by nothing that plays.**
`Start.cpp` records it and the page prints "bound to Okigerdo since year
420"; `Bondage.cpp` rolls manumission and flight once a year and hardens
after fifteen; `Production.cpp` reads a bond only where ore is mined (the
colony's hands); `Judgement.cpp` binds and frees by a verdict, and it is
Lively's, which the product does not wire. No verb costs a bound life more,
no holder asks for a day's work or a share of the grain, no page row moves
from year to year. A stranger who takes the bound start and plays a season
sees "bound to X" on day one and the same row on day 1080, with nothing
between that the free start did not also show. The larder measured the day
before was the accident of an index; this is the design: the premise
section 27 sells is, today, a label.

What follows is the owner's, and it is the third risk's answer rather than
the second's: the cheapest thing that makes the bond PLAY is one rule in
`Doings.cpp` - a holder's share of a bound life's day of work (the yield
split, `WorkYield` 2 becoming 1 to the house and 1 to the holder's), which
the page can say in one row ("worked, 4 hours of it; 1 grain to Okigerdo")
and which gives the second row of the page a reason to exist - and its
mirror, a way out (the debt paid, `BondExit::Manumission` by the played
person's own grain rather than the yearly draw). Both move the state
digest of every played world and the life digest of every bound page; both
are a Phase 10/11 design decision; neither is written. The 3-year probe
stays in the scratchpad: the numbers above are its output and the free
column pins it to Run.Soak.

### Section 27 fix 1 applied, 2026-09-29: the host takes a bound life first, and says when it cannot

Five "continue"s after the measurement and its three fixes were put to the
owner, with no word against any of them: the proposal answers, as section
27 says of Q1, Q2 and Q9, until the owner says otherwise. Fix 1 was the
cheapest and the one step 2 had named from the start - "Rules.WantBound =
1, falling back to 0 with a printed line" - and it is applied:

- `UVaelenWorldSubsystem::Begin` builds its door with `StartRules{}` (a
  bound life aged 16 to 40) and takes up; when the world offers nobody it
  prints `LogVaelenWorld: nobody bound to take up on AELVOR N; whoever the
  world offers instead (--want-bound 0 headless)`, builds a second door
  with `WantBound = 0` and takes up with that. The first door recorded
  nothing (`Door::TakeUp` writes a taking only for a person), so the second
  door's tape is the whole tape and its rules are what a save carries and
  a replay is told. The untaped load path keeps `WantBound = 0`, since a
  save without a tape carries a life already taken up and those rules take
  nobody up.
- `Run.Soak`, the headless twin of the subsystem's world, begins its life
  the same way and now plays Esvuhurdu, person 3580, bound to 2892, three
  years: its pin moves from Dikrisso's `16954db42400b164` to
  `6e9f76c02755513c`, the value the scratch probe of "The bound life played
  three years" had measured the day before, so the pin was predicted
  before the test was run. The fallback arm is the one `Run.Bound`'s colony
  world exercises (nobody bound, whoever comes offered): both arms have a
  test.
- ENGINE_HANDOFF: S3's twin becomes `--want-bound 1` unless the fallback
  line is in the log; S4 says whose life Enter begins. S1 and S2 are built
  on commits before this one and their twins keep `--want-bound 0`.

What this does NOT do: make the bond play. "The bound life played three
years" stands - the premise is on the page from day one now, and it is
still a row. The rule that makes it cost or offer something is the design
decision named there, and it stays the owner's.

### The bond that plays, 2026-09-30: a prototype behind two rules at zero, and what turning them on moves

"The bound life played three years" ended on the bond being read by nothing
that plays, and named the two cheapest rules that would read it. Seven
"continue"s later they are built - as a PROTOTYPE behind two `DoingRules`
fields that default to 0, so that no world moves until a host asks, and
the owner's decision is a default flipped with the prediction below
already measured.

**The rules** (`Vaelen/Player/Doings.h`):

- `HolderShare` - of a bound life's day of work, this many grain go to the
  holder's house instead of their own, capped at `WorkYield`; the rest is
  theirs. Published as `WorkSharedEvent` (Person, Work, the holder, the
  grain) with the act as cause, which the life's chronicle records and the
  page tells as its own row: "1 grain of Erdass's work went to Okigerdo."
  A dead or absent holder shares nothing.
- `DebtPrice` - a Bonded (not Enslaved: 05.04's hardening is past paying)
  life that GIVES its holder at least the price in one gift is freed the
  same day, `BondExit::Manumission` with the gift as cause. The page's
  "bound to X since year N" row becomes "freed of X" - `Life.cpp` reads
  the bond as it IS, not only as it began - and the life's chronicle can
  record how the bond ended ("was set free.", "fled the bond.", "was freed
  by the holder's death.") behind a third rule at zero,
  `LifeChronicleRules::RecordBondExits`, because the yearly bondage frees
  people in every world: recorded unconditionally, the colony gate's
  century moved (its played life is freed in it, 20796fed5720627b against
  915df627394d53c5) - the second thing the defaults had to be taught.
- `Doings::ObserveBonds(BondageTypes)` tells the doings where the bonds
  are; untold, both rules are inert. `Aelvor` tells them. Nothing else
  changed in any wiring.

**Nothing moved at the defaults**, and that was not free: the first build
moved the STATE digest of every replayed month (Replay.Climate and
Replay.Bound red, log and life the same). The life chronicle creates its
state entity on the first event it hears, and the two events it now
subscribes to - the bond's end, anybody's, from the yearly bondage - arrive
years before a life is played. The entity moved, and every entity index
after it. Those two now create nothing unless they matter; the old three
create it where they always did. Then the whole release suite, 254
entries, ran with the rules at zero: 253 green, no pin moved; the one red
was `Kernel.EventTypes`, the generated table of event names one short of
the tree (`WorkShared`), regenerated with `gen_event_names.py --write`, and
`Run.EventTypes`' count pin moved 117 -> 118 with the name written beside
it. Every gate that plays a life - Player, Colony, Gameplay, the soak, the
five replays - came to the digest it had.

**Turned on** (`HolderShare = 1`, `DebtPrice = 20`, measured on gcc debug,
the defaults put back after):

| entry | at the defaults | with the rules on |
|---|---|---|
| Replay.Bound, state / log / life / panel | fa3a942904aaeb26 / 0ccf228b6b72f976 / 313303cf74469015 / 64a084c49b348f45 | 1b1c9315233bc67f / ffaa210cb64fd386 / 6f966c69c941d2e8 / 94fc1d4c23070042 |
| Replay.Bound, the page's rows | "Erdass worked, 4 hours of it." | "Erdass worked, 4 hours of it." then "1 grain of Erdass's work went to Okigerdo." - after each of the five days of work |
| Run.Soak, the state after three years of the bound life | 6e9f76c02755513c | f1fd01a63ba1fbe8 |
| Replay.Played, Climate, Lived, Walked, Atlas.Keys128 (free lives) | unmoved | unmoved - the rules read a bond, and there is none |

So the flip costs exactly the pins of the played BOUND worlds - the bound
month and the three-year soak here, and whatever bound month the owner's
S3 and S4 sittings record - and nothing of the free ones or of the world
before play. What it buys is the bond on the page every fifth row, and a
way out the player decides: twenty grain given to the holder in one gift,
which at two grain a day of work is ten days of a bound life's labour
after its own meals. Whether 1 and 20 are the numbers, and whether the
holder should ask for more than grain, is design; the instruments are
`Player.Doings` (the share with three controls: off, freed, capped; the
price with four: four is not five, the wrong person, Enslaved, off),
`View.Panel`'s freed row, and `Player.LifeHistory`'s bond's end (recorded
with the rule, not at the default, not for somebody else's bond). Sabotaged
on the debug build, the variable kept: the holder's house never credited
(two checks red), the price to be exceeded rather than met (the five-gift
case red), the freed row keyed on the wrong bond (its case red), the bond's
end recorded whatever the rule says (the default control red). All four
back.

### The bond plays, 2026-09-30: the host's numbers on, two pins moved as predicted

CI run 342 (9495b21): eleven legs of eleven green with the three rules at
zero. Eight "continue"s, the prototype in the tree and its cost measured:
the proposal answers. The rules are ON in the host's wiring - `Aelvor.cpp`
builds its doings with `HolderShare 1`, `DebtPrice 20` and its life
chronicle with `RecordBondExits 1` - and nowhere else: the kernel's defaults
stay 0, every gate and Atlas cell keeps its digests, and what moves is the
played BOUND worlds of this wiring. The release suite's every entry that
plays a life was run first (seventeen: the replays, the gates, Run.Aelvor,
Run.Door, Run.Walk, Run.Bound, the soak, the session self-test): fifteen
green untouched, two red - exactly the two the section before predicted,
and to exactly the values it measured:

| entry | before | with the bond playing |
|---|---|---|
| Replay.Bound state / log / life / panel | fa3a942904aaeb26 / 0ccf228b6b72f976 / 313303cf74469015 / 64a084c49b348f45 | 1b1c9315233bc67f / ffaa210cb64fd386 / 6f966c69c941d2e8 / 94fc1d4c23070042 |
| Run.Soak, Esvuhurdu's three years | 6e9f76c02755513c | f1fd01a63ba1fbe8 |

Replay.Bound.AsFree, Replay.Played, Climate, Lived, Walked, Atlas.Keys128,
Run.Gate, Run.Gate.Lived: unmoved - a free life plays as it did. The same
tape, the same 32 intents, the same 19 taken and 13 refused; the page now
reads "1 grain of Erdass's work went to Okigerdo." after each of the five
days of work, and a gift of twenty grain to Okigerdo would end the bond,
which no recorded month yet makes. The product's world: Enter on the title
page begins Esvuhurdu's life bound to 2892, and the bond is on the page a
row in five from the first day of work. The numbers are the first cut and
the owner's to tune; the flip is one place, and the pins are the record of
what it costs.

### Found on the owner's build of 3ee975a, 2026-09-30: two errors the parse had passed

The owner built the commit of "The bond plays" on the machine that has the
engine (UE 5.6, MSVC, Win64 Development Editor) and brought back
`Result: Failed (OtherCompilationError)` with two errors, both in modules
this side owns:

| where | error | cause | fix |
|---|---|---|---|
| `UnrealEditor-VaelenGame.dll`, from `VaelenWorldSubsystem.cpp.obj` | LNK2019 ×2, `__imp_?MeasureNeeds@Population@...`, `__imp_?MeasureWinters@Economy@...`, unresolved in `UVaelenWorldSubsystem::ClimateLine` (LNK1120) | 19.04's ClimateLine() calls both measures itself; `VaelenGame.Build.cs` named VaelenRun and let its public dependencies carry the rest. A modular MSVC build imports a symbol only from a module the .Build.cs NAMES; the monolithic headless link and the clang parse both passed | `VaelenPopulation` and `VaelenEconomy` named in VaelenGame's public dependencies, the header comment rewritten to say why the fence still stands |
| `VaelenPlayerController.cpp(95,29)` | C4456 as error: the `World` of line 95 shadows line 72's | 19.11b's signal hookup declared a second `World` in the scope of 19.10's | the inner one is `Signals` |

The instrument that should have caught the second: `Tools/parse_engine_modules.py`
parses every engine module with clang and `-Werror`, and clang does not warn
on a shadowed local unless asked. It is asked now: `-Wshadow` sits in its
flags, and on the tree as the owner built it the parse reports exactly
`VaelenPlayerController.cpp:95:29: error: declaration shadows a local
variable [-Werror,-Wshadow]` and every other module OK - the instrument shown
red on the fault before the fix (ADR-0149), green after. The first error has
no headless instrument: nothing on this side links modules as DLLs, and the
dependency the .Build.cs must name is a fact about UnrealBuildTool. What
stands in for one: the rule, written where the next reader looks, that a
module which calls a kernel function DIRECTLY names that function's module.
`Tools/verify_fast.sh` clean (parse 0 errors, wiring, fence, engine status,
census). The commit of this note is the one to build; CI runs 339 (f5ea470)
and 342 (9495b21) green, eleven legs each; run 343 (3ee975a) in flight.

### Sitting S4 played, 2026-10-01: the bound life taken up on the machine, and a hint that lied

The owner built d96a418 (the repair; build b1001 in the ledger, RECONSTRUCTED:
no rev-parse line came back) and launched play-in-editor in the PLAY mode -
the default game mode, so Enter ran `Vaelen.Play 128 120 1`, not the walk,
and `Vaelen.Scene` answered "no scene". What the log holds, committed as it
was pasted (`Tests/Run/Sessions/s4-2026-10-01.log`, the engine's own start-up
cut and said so):

| what | the machine printed | headless |
|---|---|---|
| the life taken up | `person 3580 in region 26, 36086 alive` - no "nobody bound" line: Esvuhurdu, BOUND, the premise of section 27, taken up on the machine for the first time | Run.Bound: 3580, region 26 |
| the climate line | `... hard winters 12835, cold deaths 1582; climate 59615fa1f5d24bd1` | the Atlas `--empty --stream --climate --want-bound 1 --size 128 --years 120`: the same bytes. `Session.P19S4` holds it, its controls green (a digit changed is refused; another world's command is refused) |
| 67 days played | 44 intents, 39 taken, 5 refused, 0 dropped; work 7 eat 7 wait 15 speak 1 take 6 move 8; state 30738d82f2ce26b6, log fc30847387ad85d0, life 0a5ef7a8efee89af, panel 76068ef3eb7328b3 | NOT re-read: the stream file (`Saved/Vaelen/41454c564f52-128.stream`) has not come back. When it lands under Tests/Run/Streams the two LogVaelenPlay lines join s4.session, replayed with `--want-bound 1` |
| the queue | eight `wait` queued, then "the queue is full" eight times before Space turned a day | by design (14.09: eight slots) - but the page should say the queue is full before the ninth key, not the log alone; noted for the front end |
| the share row | not brought back (the log does not carry the page) | Replay.Bound pins the headless twin's |

Found in that log, this side's: the third `LogVaelenPlay` line said `replay
with VaelenAtlas --gate <file> --want-bound 0` - a literal written in 15.10,
when every door took whoever came - for a tape whose taking names a bound
life. A replay told so refuses the tape (`Replay.Bound.AsFree` is exactly that
refusal, exit 1). `UVaelenWorldSubsystem::WantBound()` now answers from the
door's rules and the line prints it; `VaelenPlayCommands.cpp` goes back to
UNVERIFIED for that line, `VaelenPlayerController.cpp` and
`VaelenGame.Build.cs`, unchanged since d96a418, are BUILT at b1001. Two
engine lines to keep in view, neither this project's code: the editor's
`CDO Constructor (VaelenLand): Failed to find /Game/M_VaelenTile` (the
material on one disk, open question 5 of Phase 19 - answered below) and
seven `LogAutomationTest: Error: Condition failed` at start-up, before any
Vaelen module ran, from the engine's plugins on UE 5.6.1.

## 29. Phase 23 - THE LOOK: task breakdown

The owner, 2026-10-01: "je veux du visuel 3d bien incroyable comme on avait
dit, ça traîne trop". What stands today, from the sittings and the code: a
ground of 1 km tiles painted one flat biome colour per vertex through the
engine's `VertexColorMaterial`, a sun, a sky atmosphere and a height fog made
in C++, houses and figures as the engine's four basic shapes, water as a
procedural mesh - and no asset in git at all (`Content/.gitkeep`). The
machine that shows it: an NVIDIA T400 4GB on a 2021 driver, D3D11 forced,
SM5 - no Lumen, no Nanite, no virtual shadow maps whatever DefaultEngine.ini
says; 30 ms a frame at ground level over the 13.09 scene. "Incroyable" on
that card is light, silhouette, density and weather done well, not features
the card cannot run.

**Decisions, this side's, standing until the owner objects:**

1. **Assets are committed.** Open question 5 of Phase 19 is answered: materials
   and the few meshes this phase makes live under `Content/Vaelen/` as
   `.uasset` files, binary, in git without LFS (tens of kilobytes each), and
   every one of them is the OUTPUT of code in this repository - a commandlet
   builds them, so a lost asset is rebuilt, never redrawn by hand.
2. **The look is computed, not painted.** Where a tree stands, how tall it is,
   which way a roof faces: integers in VaelenScene, hashed from the tile and
   the seed, digested and pinned headless like the layout (ADR-0149). The
   engine draws what the builders built; a screenshot is the sitting's proof
   and never the test.
3. **The frame budget is the T400's.** Every task states its instance count
   and keeps `stat unit` under 33 ms at 1080p on that card, or ships a
   `Vaelen.Look <0-2>` level that does.

| task | what | proof |
|---|---|---|
| 23.01 | **Materials built by code.** New Editor-only module `VaelenEditor` (`Source/VaelenEditor`, Editor target only; the parse skips it, the shim does not know editor APIs) with a commandlet `VaelenMaterials` that builds, from `UMaterialExpression` graphs, and saves under `Content/Vaelen/Materials/`: `M_Ground` (vertex colour as the base, a slope mask from the vertex normal blending a grey rock above 35°, the snow the climate painted kept white, two octaves of `Noise` for grain and a cheap normal from it, roughness 0.9, no texture); `M_Water` (translucent, two panned noise normals, depth fade at the shore, fresnel to the sky); `M_Flat` (opaque, per-instance custom data tints an ISM: trunks, crowns, walls, roofs); `M_Leaf` (masked, two-sided, noise-cut quads). Run once: `UnrealEditor-Cmd.exe Vaelen.uproject -run=VaelenMaterials`; the four `.uasset` are committed with the log of the run. `AVaelenLand` takes `M_Ground` when it exists, the vertex-colour material otherwise (today's rule). | the commandlet prints one line per material with the expression count and the saved path; `Tools/check_cook.py` learns the four paths; the sitting brings the run's lines and one screenshot of a hill |
| 23.02 | **Forests.** `Vaelen/Scene/Flora.h` (pure): `PlantTrees(Ground, Region, Ring, Flora&)` - per land tile of a forest biome a hashed set of trees (Boreal 14/tile, Temperate 12, Tropical 16, Scrubland 3, Savanna 2, the rest 0; the ring at a quarter), each `{X, Y, Z, Kind, HeightCm}` in integers, positions from `Hash(seed, tile, i)`, none on a road, a square, a house plot or water; `MeasureFlora` digests it. `AVaelenScenery` draws them as two ISMs (trunk: cylinder; crown: cone for boreal, sphere for the rest) with `M_Flat` and per-instance tint by biome and season (19.09's snow whitens crowns). Budget: ≤ 24,000 instances for a region and its ring; `Vaelen.Look 0` halves densities. | `Atlas --scene-flora R` prints `LogVaelenFlora: AELVOR S seed X region R: N trees (boreal B temperate T tropical P scrub S savanna V), digest D`; `Atlas.SceneFlora128` pins region 26; a sabotage moving one tree one centimetre is refused; the sitting's line equals the Atlas's |
| 23.03 | **Light and air.** `AVaelenSky`: the sun's colour and intensity by elevation (warm and 3 lux at dawn, white and 10 lux at noon; off under the horizon), the sky light's intensity following it, the fog's inscattering taken from the atmosphere (`bInscatteringColorFromAtmosphere`), a `UVolumetricCloudComponent` on the engine's own cloud material at `Vaelen.Look 2` only (the T400 pays ~6 ms for it). A post-process volume made in C++ (`APostProcessVolume`, unbound): exposure min/max 0.5-4, bloom 0.3, SSAO on, motion blur off, vignette 0.3, a 10% contrast lift. | engine-only (no kernel byte moves); `Vaelen.Look` prints its level and the five settings it set; the sitting brings dawn and noon screenshots and `stat unit` at both |
| 23.04 | **Water that reads as water.** The scenery's water sections take `M_Water`; the sea's plane extends to the horizon of the ring; the shore is the ground's (no new geometry). | the water digest unmoved (geometry untouched); screenshot at a lake |
| 23.05 | **Houses with roofs, towns with a shape.** A house is a cube body and a cube rotated 45° about its long axis, scaled flat, half sunk into the body - a gabled roof from the shapes we have; the long axis follows the road the layout placed it on; walls tinted by culture (the view's `Culture` byte), roofs darker. Squares get a well (cylinder) and figures stand on the square's edge, not its centre. | `MeasureLayout` gains the roof axis (one byte per house) and its pin moves ONCE, with the table of what moved; screenshot of a town |
| 23.06 | **Grass under foot.** Within 60 m of the walker, masked quads (`M_Leaf`) on hashed positions, tinted by the tile's biome and whitened by snow, re-planted when the walker crosses a tile; wind in the material (world-position sine), nothing on the CPU per frame. ≤ 6,000 quads; `Vaelen.Look 0` none. | engine-only; `stat unit` at eye level with and without (the sitting) |
| 23.07 | **The screenshot gate.** `Vaelen.Shot <name>` writes `Saved/Screenshots/<name>.png` through `FScreenshotRequest`; sitting S5 brings six (dawn hill, noon town, lake, forest edge, winter, night) and ROADMAP keeps them under `Docs/Shots/` - the only pictures in the repository, dated, each beside the digest line of the world it shows. | the pictures are the proof of the phase to the owner; the digests beside them are the proof to the tests |

Order: 23.03 first (no asset, no kernel byte: the same scene lit well is a
different scene), 23.01 and 23.02 together (the material and the trees are
what the eye sees next), then 23.05, 23.04, 23.06, 23.07. Each task is one
commit to build, and the sitting's two lines or two pictures close it.

### 23.03 built, 2026-10-01: the light and the air

CI run 344 (d96a418) and run 346 (2bffb48, carrying the S4 session commit
whose own run 345 the push cancelled): eleven legs of eleven green, both.

The first task of THE LOOK, engine-only but for one pure function, so no
frozen byte moves. `Scene::LightOf(Sun)` (Sky.h) says in integers what the
sun's height lights the scene with: nothing under the horizon and a
twentieth of a sky light; from the first tenth of a degree to thirty, amber
(255, 150, 80) warming to the 19.06 white (255, 243, 230), two lux growing
to ten, the sky light three tenths growing to one; past thirty degrees,
noon's light however high. `Scene.Sky` holds it: monotone up the ramp, amber
at dawn (red over blue by more than 150), near white at noon (within 25),
and two CONTROLs - a sun at 85 degrees is lit as one at 30, and the azimuth
lights nothing. Shown red on purpose on the debug build with the ramp's two
channels inverted (whitening at dawn): five refusals at Test_Sky.cpp:517;
green again with the ramp put back.

The engine side, parsed and NOT yet built (sitting S5): `AVaelenSky::Aim`
applies LightOf to the sun, the sky light and the fog (the sun's colour
along its direction, the sky's blue-grey elsewhere, both dimmed with the sky
light); the haze is thinner than 19.06's (0.012 against 0.02, which greyed
the ring at 30 m), falls off with height, starts past the walker's tile and
never closes; a `UPostProcessComponent` on the sky actor grades the whole
screen (exposure held between half a lux and four so dawn is dim and noon is
bright, bloom 0.3, ambient occlusion 0.6, no motion blur, vignette 0.3, a
tenth of contrast); a `UVolumetricCloudComponent` on the engine's own simple
cloud material (`/Engine/EngineSky/VolumetricClouds/m_SimpleVolumetricCloud_Inst`,
now a path check_cook holds the package to) from 2 km up. `Vaelen.Look
[0-2]` sets the level and prints what it SET: `LogVaelenLook: level N:
clouds on/off/no material, volumetric fog on/off, ambient occlusion A,
exposure 0.5-4.0 lux, bloom B` - 0 is the T400 at ground level (nothing
extra), 1 the default, 2 the full air (volumetric fog and the clouds).
Thirty-three shim names are beliefs again (`Tools/shim_beliefs.txt`, task
23.03): the grade's settings and override bits, the fog's six setters, the
cloud component, `SetVisibility`, `FVector4`, and a scalar product on
`FLinearColor`; the sitting that builds them drops them. ENGINE_HANDOFF
sitting S5 says what to bring back: the three Look lines, `stat unit` at
each level, and a screenshot beside its sky line at launch (dawn) and after
the day turned.

### 23.02 built, 2026-10-02: forests, planted in integers and drawn as instances

CI run 347 (58493e5, 23.03): eleven legs of eleven green.

`Vaelen/Scene/Flora.h` (pure, VALIDATED headless): `PlantTrees(Ground,
SceneLayout, Region, FloraRules, Flora&)` puts a tree on every land tile of
the played region at its biome's density and on the other tiles of the
chunks the region touches (the land's near chunks, `ChunkHolds`) at a
quarter of it - boreal 40 a tile, temperate 32, tropical 48, scrubland 6,
savanna 4, grassland 3 and cold steppe 1 (the scattered trees a plain reads
as alive by), the rest none; never on water, a road's tile, under a house,
a square or a pit; each at a point hashed from its tile and index (the
layout's own formula), on the ground's height, of its biome's kind
(conifer, broadleaf, palm, shrub) and a hashed height. A cap of 24,000
scales every tile by the same ratio and the line says what it dropped.
`MeasureFlora` digests the 16-byte trees; `FloraLine` prints `LogVaelenScene:
AELVOR S seed X flora region R: trees N (conifer C, broadleaf B, palm P,
shrub S), ring G, dropped D; flora <16 hex>`.

Measured at region 26 of AELVOR 128 after 60 + 10 years, day 100 (the
world of Atlas.SceneLayout128), with the plains bare and then with them
scattered:

| rules | trees | of which ring | digest |
|---|---|---|---|
| forests alone | 1247 (conifer 730, broadleaf 432, shrub 85) | 1111 | dba16077d081ac2c |
| plains scattered (the rules as committed) | 1266 (shrub 104) | 1111 | 982297351bd5dfb9 - PINNED in `Scene.Flora` and `Atlas.SceneFlora128` |

Region 26 itself is plain: of its wood 155 trees stand on its own tiles and
1111 on the ring - the forests are its neighbours'. `Scene.Flora` holds
every tree to the rules (on land of a biome that grows it, in a near chunk,
on no excluded tile, at HeightAt, ring-flagged exactly when another
region's; the per-tile counts the rules' when nothing was dropped; the
same bytes twice; another region another wood; region 0 nothing) and the
cap (thins every tile alike, drops at most the integer remainder, keeps a
tree where it stood or drops it and never moves it; a cap the wood fits
under drops nothing and is the same wood). Shown red on purpose on the
debug build with every tree one centimetre east (the pin refused); green
with it put back. `--scene-flora R` prints the line standalone on the
`--scene-layout` day and, with `--scene`, the played region's.

The engine side, parsed and not built (sitting S5): the subsystem plants
the wood at every retaking beside the layout (`Wood()`); `AVaelenScenery::
DrawFlora` draws it as four instanced components of the basic shapes - a
cylinder trunk and a cone for a conifer, a sphere crown for a broadleaf,
a flat sphere high on a thin trunk for a palm, a low sphere for a shrub -
with three floats of per-instance custom data carrying the kind's tint
for the material 23.01 brings (the engine's default material until then,
which is grey: the wood will be SHAPES first and colour with 23.01), and
redraws only when the wood's digest moved. `Vaelen.Scene` prints the
flora line and `trees N` in its drawn line; `Session.P19S5` will hold the
line to the Atlas's. One shim belief (`Tree`, a coincidence of names).

### 23.01 built, 2026-10-02: the materials, by a commandlet, as assets to commit

Not the editor MODULE section 29 planned: an editor module would enter the
uproject and the editor target (the owner's files) and give the module lists
a seventh place to disagree. The same thing with none of that - a commandlet
inside `WITH_EDITOR` in VaelenWalk (`VaelenMaterialsCommandlet.h/.cpp`), with
`UnrealEd`, `MaterialEditor` and `AssetRegistry` as private dependencies of
the editor target alone (`Target.bBuildEditor`). A cooked game carries
neither the modules nor the file's code. Run once on the machine that has
the editor:

```
UnrealEditor-Cmd.exe <repo>\Vaelen.uproject -run=VaelenMaterials
```

It builds three materials from `UMaterialExpression` nodes through the
editor's own `UMaterialEditingLibrary` (create, connect, recompile), tells
the asset registry and saves them under `Content/Vaelen/Materials/`, one
`LogVaelenMaterials: <name>: N expressions, saved <file>` line each and a
last `3 of 3 materials saved`:

| material | graph | who takes it |
|---|---|---|
| `M_Ground` | the vertex colour (the biome, the snow, the grass that `Scene::ApplyClimate` painted) blended to a rock grey where `1 - normal.z` runs from 0.13 (about 30 degrees) to 0.28 (the 44.76 degree floor), saturated; a simplex noise over world position added as a grain of plus or minus a sixteenth; roughness 0.9; 14 nodes | `AVaelenLand`, before `M_VaelenTile` and the engine's vertex-colour material |
| `M_Water` | translucent; the vertex colour the sections carry; roughness 0.08, specular 0.6, opacity 0.7, so the sky reflects and the bed shows near the shore | the scenery's sea and lake sections |
| `M_Flat` | the base colour appended from three `PerInstanceCustomData` floats (default 0.5: a grey, never black), roughness 0.85, `bUsedWithInstancedStaticMeshes` | the wood's four instanced components (23.02 set every tree's tint by kind) |

The code that uses them falls back when they are not on the disk (the
engine's vertex-colour material, its default), as it did: `check_cook.py`
counts a `/Game` path as optional for that reason, and the ASSETS - three
`.uasset` under Content/Vaelen/Materials, binary, tens of kilobytes - are
the OWNER's to commit after the run, since only that machine can write
them (decision 1 of section 29: committed, and the output of code). The
headless parse sees nothing of the commandlet (the shim has no editor; the
whole file is under `WITH_EDITOR`, which the parse leaves undefined) and
the ledger lists no belief for it: the owner's build is its first
compiler, and the names most likely wrong are `UMaterialEditingLibrary`'s
input names (`"Input"`, `"A"`, `"B"`, `"Alpha"`, `"Position"`), the
`ConstB` members of Subtract and Multiply, and `FSavePackageArgs`. Every
engine-side check passes (parse 26 TUs, fence, status, ledger, modules).

### 23.05 built, 2026-10-02: roofs that face their street, walls of their family

Not as section 29 wrote it: it said `MeasureLayout` would gain the roof's
axis and its pin would move once. The layout's digest is pinned in the
replays too (`6e23ade67f848db7` on the walk of 15.10, `Replay.Walked`) and
every gate that prints the scene, so a byte added to `Placed` would re-pin
the lot for a roof. Instead `Vaelen/Scene/Town.h` (pure, VALIDATED
headless) reads the roof and the wall FROM the layout and the people, by
functions beside it, digested on their own and nothing of the layout
moved: `RidgeOf` runs a house's ridge along the nearest road tile within
two of its own (the road's direction there, the way to its next tile; ties
on the lower index) and, with no road near, along an axis hashed from the
house's key - a street is lined with gables, a lone farm faces whichever
way it was built; `CultureOfHouse` is the family's lowest-indexed living
member's culture, 0 for a coarse region's house or a family nobody living
is of; `LookOfTown` both for every house; `MeasureTown` and `TownLine`
(`LogVaelenScene: AELVOR S seed X town day D: houses H, ridges along y Y
(by a road R), of a culture C (K cultures); town <16 hex>`), printed by
the Atlas beside every layout line and by `Vaelen.Scene`.

Measured on the sixty-year world, day 100: 565 houses, 254 ridges along Y,
324 set by a road, 152 of a culture (one culture - the 128 world after
seventy years has one), town `5bff6255ceba5f21`, pinned in `Scene.Town`
and `Atlas.SceneTown128`. `Scene.Town` holds every house to an
independent search (the nearest road tile within reach and its axis; the
family's first living member), the one-house functions to the whole-town
one, the same bytes twice, and two CONTROLs: a layout with its roads
removed sets no ridge by a road and leaves every hashed ridge where it
was (a road sets a ridge and never moves another); a people view with
nobody gives no wall a culture and moves no ridge. Shown red on purpose
with every road-set ridge turned the other way, green with it put back.

The engine side (parsed, not built - sitting S5): the subsystem keeps the
town beside the layout (`Town()`); the scenery draws a house's walls in
its culture's plaster (six tints by the culture's index, a coarse house
grey) and a gabled roof - the cube turned 45 degrees about the ridge,
8.6 m along it and 3.2 m across, its lower edges sunk into the walls,
thatch dark - a stone well waist-high at every square's middle, the
squares and pits in stone; all through `M_Flat`'s custom data (23.01).
The figures stay where the layout put them: moving them to the square's
edge is a layout change, and the layout is not touched.

### 23.04, 23.06, 23.07 built, 2026-10-02: the water as it stands, grass under foot, the screenshot gate

**23.04 closes with no code.** Section 29 asked for a water that reads as
water and a sea to the ring's horizon: 23.01's `M_Water` (translucent,
smooth, seven tenths opaque, the vertex colour) is on both sections since
that commit, and the sea plane was already one quad over the whole map,
half a tile past its edge (19.11) - sixteen kilometres from the middle,
far beyond the haze. Nothing to add, nothing to pin: the water is geometry
of the scenery alone and has no digest.

**23.06, the grass** (engine, parsed, not built): `AVaelenScenery` plants
blades on hashed points of a 1.5 m lattice within 60 m of the walker - the
engine's plane stood up and scaled (35 to 80 cm, a quarter as wide), two
crossed per point, on land of a biome that grows grass (none on ice,
desert or water; one in four cells on tundra and alpine, up to four in
four on grassland), tinted by the biome and whitened by the day's snow
(`Scene::SnowOf` on the climate leaf), through `M_Leaf` - the fourth
material of the commandlet, masked to a taper, two-sided, bent by a sine
of time and world x times the blade's height in the world position
offset, nothing on the CPU per frame. At most 6,000 blades. THE ONE
PRESENTATION CLOCK OF THE WALK: a half-second looping timer reads where
the walker stands and replants when they have moved 20 m; it reads nothing
of the world and turns nothing (ADR-0138 is about the world's day; the
fence's words are untouched, and this is said here so nobody later takes
the timer for a precedent). `Vaelen.Look 0` clears it. The drawn line
gains `blades N`.

**23.07, the screenshot gate**: `Vaelen.Shot <name>` writes
`Saved/Screenshots/<name>.png` (`FScreenshotRequest`) and prints `shot
<file> of <the sky line>` in one log line, so a picture and the digest of
the world it shows land together. `Docs/Shots/README.md` holds the rule
for the pictures the sittings bring (dated, named, each beside its line;
none yet). Five shim beliefs for the three tasks (the timer, the handle,
the request, the directory).

What sitting S5 now brings back: the build's first error or none; the
commandlet's four lines; `Vaelen.Look` at 0, 1 and 2 with `stat unit`;
`Vaelen.Scene`'s five lines; `Vaelen.Shot s5-dawn` at launch and
`Vaelen.Shot s5-day` after the day turned; the whole log and the two
pictures. With it, 23.01-23.07 are BUILT or refused, and the phase's
pictures exist.

### Found on CI run 351 (7a24a90), 2026-10-02: two readers of the engine tree not told about 23.01

Ten legs of eleven red, one cause twice: the materials commandlet is a new
UCLASS whose header lives in `Private/` (editor-only code has no public
face), and two instruments enumerate the engine tree by their own lists.
`Kernel.EngineStatusSelfTest` holds the set of files newer than build
b0921 as a known answer measured from git (NEW_SINCE_B0921) and refused the
two files it had not been told about - the control doing its job, as its
docstring says it would; the two are named now. The parse job's "Generated
stubs" step counts `.generated.h` includes with a grep over `Public/*.h`
and `Private/*.cpp`, while the parser stubs every include it finds: 15
against 16, the drift that step exists to catch, in the direction it
catches it; the grep reads `Private/*.h` now. `verify_fast.sh` runs the
status CHECK and not its self-test, which is why the tree passed here and
not there: the self-tests are the suite's (`ctest -R SelfTest`), and the
rule stands - a new engine file is named in NEW_SINCE_B0921 the day it is
written. Both reproduced locally and green after the fix; nothing of the
code moved. The run's other 258 entries passed on every leg: Scene.Flora,
Scene.Town, Atlas.SceneFlora128 and Atlas.SceneTown128 agree on MSVC,
AppleClang, gcc and clang, debug and release.

### Q9 answered, 2026-10-02: the game opens in the walk

Section 26's question 9 ("should the game open in the walker or on the Phase
13 map?") is one of the three section 27 lets the proposal answer until the
owner says otherwise, and the proposal's answer was "the game mode by
config". Sitting S4 is why it is applied now: the owner pressed Play in the
editor, got `VaelenUI.VaelenGameMode` (the text page, Enter running
`Vaelen.Play`), and so saw no ground, no sky and none of Phase 23 - while
asking, the same day, for "du visuel 3d bien incroyable". Two lines of
`Config/DefaultEngine.ini`:

| line | before | after | why |
|---|---|---|---|
| `GlobalDefaultGameMode` | `/Script/VaelenUI.VaelenGameMode` | `/Script/VaelenWalk.VaelenWalkGameMode` | Enter on the title page runs `Vaelen.Walk 128 120` (the walk controller's `NewWorldLines`); the walker is the pawn, the page and every key of 14.09 still there |
| `EditorStartupMap` | `/Engine/Maps/Templates/OpenWorld` | `/Engine/Maps/Entry` | Play in the editor plays the open level; on the OpenWorld template that is a landscape, a sun and a sky of its own under ours |

The text mode is one URL away (`Entry?game=/Script/VaelenUI.VaelenGameMode`)
and the change is one revert. Nothing headless reads either line
(`check_cook.py` reads `GameDefaultMap`, untouched; its self-test holds).
CI run 352 (82222d9): ten legs of eleven green, the eleventh (linux-clang-
debug) ended at 151 minutes of its 180 with the Test step still running and
no log to download - a lost runner; re-run once.

### CI made manual, 2026-10-14
CI run 353 (aa10e99, Q9): eleven legs of eleven green - phase 23 and the
game-mode change certified on MSVC, AppleClang, gcc and clang. From this
commit `kernel-ci.yml` runs on `workflow_dispatch` only (the owner's call:
the goal is now the packaged build, section 27 steps 8 and 10). A phase gate
that names "the CI matrix" (section 2, clause 1) is met by a run started by
hand from the Actions tab on the commit to be certified.
### S5 build, first error, 2026-12-10: the custom data's default is `ConstDefaultValue`
The owner's editor build of 2fdea78 (re-cloned to `C:\Dev\vaelen`, engine
`C:\Program Files\Epic Games\UE_5.6`, MSVC 14.51) stopped in
`VaelenMaterialsCommandlet.cpp(210)`: in UE 5.6
`UMaterialExpressionPerInstanceCustomData::DefaultValue` is an
`FExpressionInput` (a pin), and the constant fallback is `ConstDefaultValue`.
Both writes (M_Flat, M_Leaf) now set `ConstDefaultValue`. Editor-only code:
the headless parse never sees this file, so no shim name moves. Two earlier
non-code stops on the same sitting, for the record: a stale `VAELEN_UE_ROOT`
pointing at the old engine folder, and Live Coding held by an open editor.
The build then went green (`Result: Succeeded`, the commandlet the only unit
left to compile). The commandlet's first run saved M_Water and M_Flat and
refused M_Ground and M_Leaf ("the graph could not be wired"): the two graphs
with single-input nodes. `UMaterialEditingLibrary::ConnectMaterialExpressions`
matches a pin by the name the graph shows, and the graph shows a lone
`Input` pin unnamed, so `TEXT("Input")` matched nothing; the ten such wires
now pass `TEXT("")`.
Second run: M_Leaf saved (26 expressions), M_Ground still refused - the one
graph with a lerp and a noise wired by pin name. Those four pins are now set
on the nodes themselves (`Mixed->A.Expression = Vertex`, ...), and `Wire`
names the pin and the node when a connection is refused, so a third refusal
says where.
### S5 played, 2026-12-10: the first walk with the materials, and three things it showed
Build b1210 (44bbb38, Tools/engine_builds.txt) compiled the whole engine
tree, Phase 23 included: the 44 beliefs of 23.01-23.07 are dropped from
`Tools/shim_beliefs.txt`. The commandlet saved 4 of 4 (146f65d, the
project's first assets). The walk ran under `-game`: Enter on the title page,
a world, a house, the hills under the dawn - and, in the owner's two
screenshots:
| seen | cause | fixed by |
|---|---|---|
| the grass as black triangles lying on their sides | the blade's plane stood up by pitch 90 put M_Leaf's V (taper and wind) along the ground | roll 90 and the scale's axes swapped (`AVaelenScenery`); UNVERIFIED until the next launch says the tips point up |
| F5 in the pause page turned the screen to shader complexity | the engine's own F1-F5 view-mode debug bindings, live in every non-Shipping build | `!DebugExecBindings=ClearArray` in DefaultInput.ini |
| "LIGHTING NEEDS TO BE REBUILT (1 unbuilt object)" | the sky light's default mobility, Stationary | the sky light Movable (`AVaelenSky`) |
The scene is dark at launch by design (day 0 opens at dawn, two lux); the
Look lines, `stat unit` and the two shots are still to come back.
### S5, second launch (d007853), 2026-12-10: the log read, five fixes (23.08)
The grass stood upright and upside down (roll 90 put V's zero at the top):
roll -90. The whole log of the first launch, read end to end:
| the log | cause | fix |
|---|---|---|
| `Console object named 'Vaelen.Look' already exists` | VaelenGame's host command (15.x) had the name; the walk's look level never registered | the walk's is `Vaelen.Graphics [0-2]`; its log line is still `LogVaelenLook` |
| `Ensure condition failed ... InstancedStaticMeshComponent.h [Line: 128]` from `AVaelenScenery::Draw` through NavigationSystem | every instance cleared and re-added each day reached the navigation octree | the scenery's instanced components `SetCanEverAffectNavigation(false)` (one shim belief, 23.08) |
| `different number of vertices [Previous: 16641, New: 0]`, four a day | UE 5.6's UpdateMeshSection applies nothing when the count differs, an empty array included: the snow never repainted | `AVaelenLand::Repaint` passes the positions, normals, UVs and tangents again with the colours |
| every instanced shape black at dawn, the ground lit | Phase 00's provisional Lumen, Nanite, virtual textures and distance fields on an SM5 T400 | DefaultEngine.ini: no dynamic GI, SSR, no VSM, Nanite, VT or distance fields |
| `VaelenWalker_0 is stuck ... Component:FenceWalls` | the walker at the region's fence, by design (19.11b) | none |

### S5, third launch (0b1567e, new NVIDIA driver 621.47), 2026-12-10

- Dark scene explained: the sun follows the hours SPENT in the day
  (`Scene::SunOf`), not the days. Space opens a new day at dawn (16 of 16
  hours left), elevation 0, so only the night's sky light. One hour spent
  (speak) lit the scene. Not a bug; the walk opening at dawn is a design
  question still open.
- `viewmode unlit`: the near ground was not drawn at all after the first
  turned day (the sky under the horizon showed where the walker stood),
  while the far chunks were. The full-array `UpdateMeshSection_LinearColor`
  of 0b1567e is the cause; `Repaint` now re-creates each near section as
  `Upload` does, at the cost of one collision cook per near chunk per day.
- Grass: green under `viewmode unlit`, black when lit - its colour reaches
  the material, the light does not. Open; needs a lit screenshot at a high
  sun once the ground draws again.
- `stat unit`: Frame 28-33 ms lit (GPU-bound), 5.5 ms unlit.
- Correction, same day: the near ground was NEVER drawn, day 1 included.
  `chunks 4` is the whole 128 map, so the far hills seen were the same mesh,
  seen from beneath. The 19.05 BELIEF on the winding (Terrain.h,
  counter-clockwise from above) is refuted: Unreal culled every ground
  triangle from above, and the sea plane wound the same way. The upload now
  swaps each triangle's last two corners (`AddTriangles`, VaelenLand.cpp) and
  the water quads follow; the kernel's lists and digests are unchanged.
  UNVERIFIED until the next launch.
- d80f7d5 CONFIRMED (S5, 10:39): the ground and the hills draw from above,
  sun, shadows and all. The winding belief is settled the other way.
- Then two looks: the grass a black spike against a low sun (its normal
  lies flat, the face to the eye its unlit back) - M_Leaf now takes world
  up as its normal (`bTangentSpaceNormal` off), so the commandlet must
  write M_Leaf again; and squares of tile colour 250 m across with hard
  edges - the upload softens the colours over half a tile each way
  (`SoftColours`, UE side only; a faint seam where chunks meet).
  UNVERIFIED until the next launch.
- b127959 + 3adb54a CONFIRMED (S5, 10:45): green lit grass, the ground's
  colours soft across tiles, blue sky and sun. The first clean picture of
  the walk. Seen still: the scene bright to washed out at noon, the figures
  black at a distance.
- Then: the walk's sun never under a quarter of the waking day (eye only,
  `OnViewsTaken`; the kernel's sun and digests untouched), and
  /Game/M_VaelenTile no longer asked for (VaelenLand drops it,
  VaelenViewActor takes M_Ground; check_cook's control follows). UNVERIFIED.
- Next: the first packaged Development build (RunUAT BuildCookRun, then
  check_cook on the package).
