# 東方地霊殿 ～ Subterranean Animism

Agent workflow: follow the highest-priority requirements in [AGENTS.md](AGENTS.md). Use affected exact checks and searchable Markdown knowledge; ordinary notes do not require full CI or replay.

<p align="center">
  <img src="resources/progress.svg" alt="TH11 reconstruction progress">
</p>

This project reconstructs the original Japanese TH11 version 1.00a executable.
Target identity, reviewed boundaries and origins, maintained source, exact
historical code generation, native product closure and runtime validation are
tracked separately. Target and compiler facts come from TH11-local evidence;
TH10 material is a structural reference only.

## Exact target

Supply your own copy at the ignored path `resources/th11.exe`.

| Property | Required value |
| --- | --- |
| Version | original Japanese 1.00a |
| Size | `688,128` bytes |
| SHA-256 | `2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813` |
| MD5 | `6af1e3b37f28293f4fc127ee01d2632c` |
| Image base | `0x00400000` |
| Entry point | `0x00461B1D` |

The pinned [thcrap version database](https://github.com/thpatch/thcrap-tsa/blob/f08b582ce57bce800955dd371fc9a68dbad5b324/base_tsa/versions.js)
identifies this exact SHA-256 as `th11`, `v1.00a`, `(original)`.
The localized `th11c.exe` is a different target.

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/progress.py
```

Original executables, game data, Ghidra databases, decompiler output, compiler
payloads, and generated build artifacts are private and never committed.

## Current status

Current reviewed boundaries, source mappings and exact-byte counts are generated
in [`docs/PROGRESS.md`](docs/PROGRESS.md). Start continuation at
[`docs/RE_HANDOFF.md`](docs/RE_HANDOFF.md); the
[`working knowledge`](docs/KNOWLEDGE_BASE.md) links the detailed topic records.
For an agent handoff, read that resume note before launching builds.
[`ARTIFACTS`](docs/ARTIFACTS.md) explains which private inputs, evidence and
proof families to keep and which caches can be regenerated.

Maintained source covers large actor, damage, projectile, controller and emitter
routines alongside byte-exact function bodies, including `ExecuteAnimationVm`.
The generated ledgers distinguish those results from source coverage. A complete
native Windows i386 product and whole-executable byte equality are still open.

| Current area | Details |
| --- | --- |
| Pause, continue/game-over and replay/record-name editing | [pause menu](docs/PAUSE_MENU.md), [continue menu](docs/PAUSE_CONTINUE_MENU.md) |
| Renderer quad construction/submission | [quads](docs/ANIMATION_QUAD.md), [submission](docs/ANIMATION_VM_DRAW.md), [projection/fog](docs/ANIMATION_PROJECTED_QUAD.md), [immediate modes](docs/ANIMATION_IMMEDIATE_DRAW.md) |
| Secondary script interpreter, stack and threads | [script evidence](docs/SECONDARY_SCRIPT.md) |
| Secondary program installation and context selection | [program evidence](docs/SECONDARY_PROGRAM.md) |
| Secondary extension parser and trace context | [extension evidence](docs/SECONDARY_EXTENSION.md) |
| Actor global references and laser commands | [global readers/destinations](docs/SECONDARY_GLOBALS.md), [lasers](docs/LASER.md) |
| Secondary lifetime, counters and large actor owners | [lifetime evidence](docs/SECONDARY_LIFETIME.md) |
| Secondary actor state, damage and projectiles | [state](docs/SECONDARY_ACTOR_STATE.md), [damage](docs/SECONDARY_DAMAGE.md), [projectiles](docs/SECONDARY_PROJECTILES.md) |
| Player controller, lifetime and emitter reset | [controller](docs/SECONDARY_PLAYER_CONTROLLER.md), [lifetime](docs/SECONDARY_PLAYER_INITIALIZATION.md), [reset](docs/SECONDARY_EMITTER_RESET.md), [pattern callbacks](docs/SECONDARY_PATTERN_CALLBACKS.md) |
| Streaming factories and lifetime ownership | [factory evidence](docs/MUSIC_FACTORIES.md) |
| Direct3D initialization and viewport | [render device](docs/DEVICE_INITIALIZATION.md) |
| DirectSound setup and buffer recreation | [audio device](docs/AUDIO_DEVICE.md) |
| Streaming buffers, decoder state and fades | [streaming evidence](docs/MUSIC_STREAM.md) |
| Audio command queue and streaming worker | [audio queue evidence](docs/SOUND_QUEUE.md) |
| Animation interpolation, layer dispatch and allocation | [interpolation/dispatch evidence](docs/ANIMATION_TWEEN_DISPATCH.md) |
| Renderer lifecycle, VM reclamation and pixel helpers | [lifecycle evidence](docs/ANIMATION_RENDERER_LIFECYCLE.md) |
| Buffered drawing and randomized fan | [fan evidence](docs/ANIMATION_FAN.md) |
| ASCII lifecycle, glyph drawing and formatting | [lifecycle](docs/ASCII_LIFECYCLE.md), [drawing](docs/ASCII_DRAWING.md) |
| Mesh effects and VM factory | [mesh](docs/STAGE_MESH.md), [effects](docs/MESH_EFFECTS.md), [factory](docs/ANIMATION_VM_FACTORY.md) |
| Animation VM interpreter | [execution](docs/ANIMATION_EXECUTION.md) |
| Stage interpreter and interpolation | [script](docs/STAGE_SCRIPT.md), [tweens](docs/STAGE_TWEEN.md), [easing](docs/STAGE_EASING.md) |
| Stage lifecycle/update/drawing/culling | [lifecycle](docs/STAGE_LIFECYCLE.md), [update](docs/STAGE_UPDATE.md), [drawing](docs/STAGE_DRAWING.md), [12-point culling and layer dispatch](docs/STAGE_CULLING.md), [auxiliary stage owner](docs/STAGE_AUXILIARY.md) |
| HUD owning lifetime, initialization and exact VM cleanup | [secondary debug HUD](docs/SECONDARY_DEBUG_LIFECYCLE.md), [spell stage](docs/SECONDARY_SPELL_STAGE.md) |
| Animation resources | [chunks](docs/ANIMATION_CHUNKS.md), [textures](docs/ANIMATION_TEXTURES.md), [pixels](docs/ANIMATION_TRANSPARENT_PIXELS.md) |
| Items and numeric popups | [items](docs/ITEM.md), [popups](docs/SMOLL_SCORE.md), [popup lifetime](docs/REPLAY_FILE_BROWSER.md) |
| Other subsystems | [topic index](docs/KNOWLEDGE_BASE.md#topic-index) |

TH11's PE linker version is **9.0** and its dominant Rich compiler build is
**21022**. The compiler candidate is **VC9 / Visual C++ 2008 RTM**, selected
from TH11-local evidence. TH10's VC7.1 compiler is not used. Tool hashes and
independent normal C/C++, `/GL`, resource, linker, and PDB smoke checks are
tracked in [`config/tools.lock.toml`](config/tools.lock.toml).

```bash
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/replay-exact-units.py --unit publish-stage-mesh
scripts/repo-python scripts/progress.py
```

Canonical normal-COFF units cold-compile maintained C/C++ with the locked VC9
compiler. The Oracle requires a complete compiler-owned function extent and
exhaustive declared relocations, replays their target bindings, and compares
every byte. Artifact receipts bind source inputs, profile, target, tools, and
object hashes. Masked probes do not grant exact credit. Public primary-TU
linked contributions use a separate [VC9 linked Oracle](docs/LINKED_ORACLE.md),
with complete PE/MAP/PDB identity, ownership, artifact receipts and exhaustive
field replay. Owner-qualified EH-static address fields and anonymous
primary-TU data bindings are supported. Standalone static owners, split
ownership, and separate EH handler code remain open.

## Tools and resource limits

Use `scripts/repo-python` for the pinned Capstone interpreter. Direct Ghidra
headless scripts verify the selected tool hashes, executable identity, mapped
samples, and the complete mapped `.text` hash before queries. REA is not used.
The private database is `ghidra-project/TH11`.

Ghidra runs at nice 10 with one CPU affinity, one analysis worker, and a 768 MiB
Java heap limit. JVM and native overhead are additional. Ghidra jobs and
Wine/compiler jobs are serialized. Start with the shared-runtime instructions
in [`docs/SHARED_TOOLS.md`](docs/SHARED_TOOLS.md); detailed reproduction notes
are in [`docs/TOOLS.md`](docs/TOOLS.md).

## Current workflow

Focus on complete functions and byte-exact historical code generation: review
the target, write natural C++, compile, compare full owners/fields, cold-replay
only affected exact units, and commit meaningful progress. Broad behavioral,
fault-injection, randomized/multiframe and caller regression suites are not
routine prerequisites. Native product/runtime and portability work are deferred.

Public CI is `python3 scripts/ci.py`: it checks the complete checkout's syntax,
ledgers, build declarations and private-artifact exclusions with no game or
private toolchain. Run comparator tests when their implementation changes;
`--full` explicitly selects both public Oracle suites.

## Project map

- [`AGENTS.md`](AGENTS.md) — session recovery and evidence rules.
- [`config/target.toml`](config/target.toml) — TH11 identity, PE, and Rich facts.
- [`config/build.toml`](config/build.toml) — explicitly open production graph.
- [`config/match-units.toml`](config/match-units.toml) — exact and frontier build contexts.
- [`docs/RE_WORKFLOW.md`](docs/RE_WORKFLOW.md) — reconstruction loop and gates.
- [`docs/ORACLES.md`](docs/ORACLES.md) — bounded acceptance rules.
- [`docs/RE_HANDOFF.md`](docs/RE_HANDOFF.md) — resume state and next work.
- [`docs/ARTIFACTS.md`](docs/ARTIFACTS.md) — retained private artifacts and cleanup policy.
- [`docs/KNOWLEDGE_BASE.md`](docs/KNOWLEDGE_BASE.md) — durable TH11-local facts.
- [`docs/RENDER_CAMERA.md`](docs/RENDER_CAMERA.md) — camera and batch submission evidence.

## License

Repository-authored code and documentation are provided under the MIT License.
This does not grant rights to the original game or its assets. Infrastructure
adapted from TH10 retains its MIT license and attribution.
