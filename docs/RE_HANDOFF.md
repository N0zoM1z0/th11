# TH11 reconstruction handoff

[PROGRESS](PROGRESS.md) is generated from the ledgers. Reconstruction is
incomplete: a source mapping, a matching extent or a diagnostic field replay
is not byte-exact credit.

## Active owner: `ExecuteSecondaryActorInstruction` (`412E30`)

- Sole active function; do not switch until the complete native owner is exact.
  Source: `src/SecondaryActorInstructions.cpp`, `src/SecondaryActorInstructionCases.inc`.
- Native extent 16,556 bytes (15,780 code + 776 dispatch data), 4,003
  instructions, 467 calls, 135 entries, ECX receiver, frame 0x310.
- The ranked-reader checkpoint reproduces `1AE`, `1B3` and `1B4` across
  407 bytes after pairing 40 address fields. All 25 exact consumers of
  the changed case include passed in 21 contexts (`rank17-applied-affected.log`).
- Case-local spawn requests cold-build to 16,560 bytes, 4,006
  instructions, 467 calls and 135 ordered entries. `19C/1AF` and `19D/1B0`
  have native extents and only four and two x87 operand bytes differ
  after address pairing. Strict comparison rejects the four-byte extent
  excess; all 25 affected exact units passed in 21 contexts
  (`spawn20-applied-reviews.log`, `spawn20-applied-affected.log`).
- In `121/123`, publishing the radial mode before the endpoint pair
  restores two stores. The cold dispatcher changes at exactly four bytes;
  the `121/123` window has 14 stack-slot bytes left and `12D/12F` has 20.
  All 25 affected exact units passed in 21 contexts
  (`tween23-applied-{full-delta,field-review,affected}.log`).
- The real effect chain and the `/GL` marker scanner restore `149`, `1B9`,
  `14B` and `14C`: 279 bytes with 16 independently paired fields. Only the
  frontier link changed. It still has 16,560 bytes, now 4,003 instructions;
  strict comparison still rejects the extent. The decoder loop and code-end
  alignment absorb the four removed bytes (`context27-cold-field-review.txt`).
- All six mesh-constructor call sites now have source. The auxiliary
  caller `40E320` and its table callback `40E450` are exact. An unapplied
  wide probe reproduces the constructor's 389-byte extent and native ABI,
  preserving `1B8`. After pairing all 13 fields, 12 register operand bytes
  differ at the first row guard and the two row-ID stores. See
  `docs/STAGE_MESH.md`.
- The dispatcher links the real 13-slot general callback table at `4A3D64`.
  The selected link no longer sets C2's `FHasMustAlign` from the three
  support locals. This restores EBX inputs to the actor factory and motion
  recomposition. The aligned atan2 and quantizer retain separate `/GL`
  exact proofs; here they are normal COFF support.
- The file-owned emitter factories called by `107` and `111` are now
  strictly exact at `455C30` and `455CD0` (151/167 bytes, 11/14 fields) with
  the real LTCG animation binder. The 22 affected exact units passed in 19
  cold contexts (`.analysis/gpt-6.2-sol-dispatch/positioned-affected.log`).
- The shared spawn and angle tails have native reader ownership. The
  existing variable-index camera probe restores the selector's EBX input and the
  dispatcher's opcode/self/instruction homes at `+0x18/+0x1c/+0x20`.
  All 23 affected exact units passed in 19 cold contexts, including both
  emitter factories (`.analysis/gpt-6.2-sol-dispatch/camera-spawn-motion-affected.log`).
- Case `114` keeps the factory's result as an unsigned ID word. This restores
  all seven hidden-result stack homes and the radial endpoint slots. All 23
  affected exact units passed (`.analysis/gpt-6.2-sol-dispatch/reset114-affected.log`).
- Named VM-manager reloads, record/packet positions and motion-selector
  staging now keep the native `124/125` instruction shape and local branch
  offsets. `12D/12F` still differs in three low spill homes. All 23 affected
  exact units passed (`named-reader-affected.log` in the evidence directory).
- `CreateSecondaryHostObject` (`424DF0`) is exact: separate kind arms
  restore the EDI request and the cold primary proof matches all 171 bytes
  and five fields (`laser6-selected-factory-strict.json`). The dispatcher
  keeps four direct laser calls, improves `101` and `191`, and preserves
  reader counts. All 66 affected units passed in 23 cold contexts
  (`laser6-selected-affected.log`).
- `1AD/1B2` now stores the record values at packet `+40/+44`, correcting
  for the kind push. All four factory calls remain, and all 23 affected
  exact units passed (`packet7-selected-affected.log`).
- Cold `reset10-selected` confirms the native order of all 135 entries.
  Its complete `1A9`, `1AA` and `191` case intervals agree after address
  pairing (`reset10-selected-cold-*-review.txt`). `190` still differs in
  its base calculation. All 23 affected units passed in 19 cold contexts
  (`reset10-selected-affected.log`).
- `AnimationFileView::CreatePositionedVmId` (`455B10`) is exact. The
  direct factory `455A70` now uses a file-view member, a position copy
  and the real layer-22 menu caller. The cold primary proof matches 153
  bytes and 11 fields (`positioned12-canonical-strict.json`). Its cold
  dispatcher link reproduces `108`, `110`, `111` and `172` after address
  pairing. The indexed spawn reader and packet copy also restore the full
  `11C/11E`, `119/11B`, `131/132`, `120/122`, `12C/12E` and `142` windows
  (`spawn14-applied-reviews.log`).
- A single ordered fraction read in `OffsetSecondaryTimer` keeps its
  96-byte body exact and fixes the pre-existing alignment drift in
  `ProcessEndingTextInstructions`. The ending processor now passes its
  1,648-byte, 91-field cold comparison. All 84 affected units in 45 contexts
  passed, including the timer and both positioned animation factories
  (`spawn14-applied-affected.log`).
- The applied `speed11-typed-store` candidate lets VC9 fold the indexed
  speed pair in `195/1A6/1A7`. All three case intervals agree after address
  pairing (`speed11-selected-cold-review.txt`), and the count and
  projection windows still match. All 24 affected exact units passed in
  20 cold contexts (`speed11-selected-affected.log`).
- The opcode union restores the 129-byte entry after diagnostic address
  pairing (`entry8-selected-prefix-review.txt`). The canonical cold
  `418460` callback is exact: 189 bytes and five fields after advancing
  the cursor before the counter. All 23 affected exact units passed in
  19 cold contexts (`entry8-selected-affected.log`).

### Earlier dispatcher checkpoints

- The real packet-reset/vector-copy, laser factory, stage-control and dialogue
  implementations are linked. The 1AD/1B2 output destination is resolved
  before operand reads as native. Using the reset-return object for the
  position reference and factory call restores the four distinct laser
  creation sites, with no duplicated side effects. All 18 affected exact
  units passed cold replay. Keep native evaluation order.
- The unchanged manager adapter now resides in its own source file. In this
  dispatcher context it is normal COFF, while the dispatcher remains /GL.
  This restores ECX and a direct tail transfer at the entry boundary; the
  original TU partition is still unproved. All existing contexts retain both
  sources. The adapter now has a separate strict 11-byte /GL linked proof. Its context uses the real dispatcher as a normal-COFF producer to retain the known ECX entry; the dispatcher frontier itself remains /GL.
- The first ten affected exact units passed the scoped replay after the
  adapter split and record changes. The remaining consumers, and replay
  after the latest 1B3 change, are still open; no full-cohort replay.
- Case 191 now computes its branch-local position before resolving the
  record receiver, as native. Its interval improves from 214 to 235 bytes
  (native 244), including the final LEA of the record receiver for emission.
  Case 1B4 uses the named count fields, resolving the record independently
  for the two reader/store operations. The combination preserves all native
  reader sites (unlike earlier isolated record-address experiments).
- The selected dispatcher context now links the real spell-stage
  initializer and its VM-bind dependency. Including AnimationVm.cpp
  as well duplicated a 111 float-reader site and was rejected. The
  retained context kept all reader counts.
  The initializer still receives its name on the stack rather than
  native EAX; decoder register allocation is unresolved.
- Cases 1B3 and 1B4 now select the reader result per difficulty using
  the current manager rather than a preselected VM or argument index.
  The two speed float spill/reload sequences, the count immediate
  pushes and MOVZX truncations are recovered. Both case intervals match
  native length and instruction counts (160/45 and 139/45). The manager
  loads still occur at different positions. No per-case byte-match claim.
- The two basic laser packet groups (19C/1AF and 1AC/1B1) now use the
  existing LaserLineParams type, constructor and sound/command fields
  instead of a second physical packet view. Selected cold compilation
  retains 16,384 bytes, 4,000 instructions and 466 calls, with all per-case
  reader counts and ECX receiver. The advanced packet reset remains bound
  to the existing exact helper; its factory tail is still merged.
- 14E now links the real slot setup dependency, writing frameLimit and
  both script pointers. The manager is still on the stack instead of
  EDX. The basic packet type checkpoint passed all four directly related
  screen-effect and fallback-reader exact units.
- 1B8 now links a real mesh cleanup using ReleaseVmBindingBlock followed
  by delete. Native 4029A0 calls those same operations, and the selected
  dispatcher passes its mesh in EAX without the former extra stack
  argument. Five packet-position/publication variants were rejected:
  they did not restore the native advanced creation tail. Keep the
  real 410880 initialization boundary rather than inline its constructor.
- All dispatcher selection bands and interpolation cases now read
  g_SecondaryControllerGauge, the existing signed global at 4A5744.
  This removes a duplicate global alias; the selected cold function
  retains its extent, instruction count and all reader sites.
- The 199 pattern setter and 1A8/1AB interpolation branches now use
  direct typed record-field expressions. The 199 interval recovers the
  native 181 bytes/44 instructions/8 calls instead of 169 bytes; its
  stores use the native state-relative offsets. The interpolation
  cases retain the native field addressing, but still share the rank
  load rather than reloading it between stores. Selected owner is
  16,400 bytes/3,999 instructions/466 calls, all reader counts intact.
- Projected and scene-relative spawns now use the real MainRuntime
  camera storage at 4C3280 and the existing shared matrix at 4A5900.
  The temporary renderer/matrix globals are removed; the perspective
  camera selector retains its distinct native identity. Selected cold
  extent, instruction count and reader multiplicities are unchanged.
- Motion reset and vector tween control initialization share the
  animation executor's mutable three-float vector at 4C326C. Remove
  the duplicate dispatcher preset; all reader and owner metrics remain
  unchanged. Real laser initialization context trials did not recover
  the factory ABI or fourth creation call and were not retained.
- The 173 call now resolves the real grouped actor cleanup at 412900:
  state flags eligibility, group match at state+0x11C, optional positioned
  animation, cleanup flag and the captured master timer advance. The
  dispatcher caller retains its native reader/push/call shape. The
  dependency itself is not exact (136 versus 135 bytes in this context).
- The state record array now contains the recovered typed parameter
  storage, with the existing initialization of value208 to -1. Its two
  coordinate arrays at 1414/1474 are named CameraVector members. The
  selected dispatcher code hash is unchanged. The state-constructor and
  two fallback-reader exact units passed the focused replay.
- The 10D and 112 animation replacements now assign the returned
  AnimationVmId object directly to the selected slot. This recovers
  the native hidden-result pointer dereference and the release argument
  staging, while retaining both separate creation/lookup sites. The
  full frame becomes 0x308; the creator's private EDI versus native
  ESI result convention remains open.
- Apply the same typed ID result assignment to 103/106. Both now
  consume the creator's returned pointer, retaining every reader and
  creation site. The selected cold owner is 16,512 bytes, 4,003
  instructions and 466 calls, with the native 0x310 frame and ECX
  receiver. Stack-home offsets, private ABIs and the advanced-packet
  tail remain open; matching frame and instruction count is not exact.
- Both advanced packet branches now use the complete
  SecondaryHostEffectSnapshot type shared by the actual 410880 reset
  dependency. No packet type-punning remains at the reset calls; its
  default float at 2C and full 204-byte clear are unchanged.
  Selected owner retains 16,512 bytes/4,003 instructions/466 calls,
  frame 0x310. Both reset and vector-copy exact consumers passed.
- The 133 motion reset uses named polar and elliptical mode bits in
  the existing 32-bit flags union. Separate mode references recover
  both native AND masks and all four writes; previous raw-mask code
  coalesced them to two writes. Its interval is 197 bytes (native 201,
  previous 194); the receiver lifetime and x87 operand order still
  differ. Selected frame remains 0x310, with all reader sites intact.
  State constructor, reference, motion and fallback-reader exact
  consumers passed the six-unit scoped replay.
- The 190 record reset uses the actual indexed parameter and coordinate
  members rather than a pre-offset record pointer. The native
  state-relative field offsets and count1-before-count0 publication
  are recovered. Its interval is 161 bytes/33 instructions (native
  159/32); the register staging still differs. The nearby 133 interval
  is now 201 bytes, but not a byte match. Selected frame 0x310 and
  all reader counts remain native.
- Object lookup in 19E/19F/1A0-1A3/1C0 now traverses the real
  LaserInf head.next and returns LaserDataInf, sharing the factory's
  global at 4A8E94. Its canonical 31-byte lookup remains exact with
  the updated symbol binding. Use actual position, speed, angle and
  ID members; retain the 45C parameter view until its concrete
  derived-class meaning is established. The full dispatcher retains
  16,528 bytes/4,007 instructions/466 calls.
- Both advanced packet groups publish the flags before their paired
  integer fields, matching the native store ordering. The 1A3 field
  at object+45C is the infinite laser's params.angularVelocity; the
  native unchecked access is retained for that instruction family.
  Selected owner: 16,528 bytes/4,009 instructions/466 calls; all 16
  affected exact units passed (14 contexts). The merged tail remains.
- The 4198C0 vector preset reset now has a standalone 27-byte exact
  linked proof in the real dispatcher context, with three DIR32 fields.
- The 4197B0 host polar member now has a real natural C++ body,
  linked as normal COFF to preserve ECX/RET8. All four affected exact
  units pass; paired FSINCOS remains non-exact. Dispatcher metrics unchanged.
- Motion recomposition 459670 now returns the grouped position sum
  through an inline natural C++ helper, recovering the native 0x1C
  local allocation and XY publication order. Its 189-byte contribution
  still passes the receiver on the stack (native 181/EBX); earlier
  daac3fc achieved EBX before later caller lifetime changes. The separate
  459AA0 polar member is now real C++; advance-motion and vector-reset
  exact units passed. Dispatcher metrics unchanged.
- 12A/12B now starts with the native default motion receiver and
  conditionally switches it; its interval shrinks to 139 bytes
  (native 128), and 133 returns to 201. 417D90 uses the actual stack
  base and frame-relative offset: 61 bytes with only two swapped ADD
  ModRM bytes in three cold contexts. All 17 affected exact units pass.
- The record-emission dependency 40A1F0 now has a strict 136-byte
  exact proof in the actual dispatcher context. The former smaller
  bullet-update context emitted 132 bytes. All four real fields replay
  with zero differences; the individual spawn owner remains open.
- Slot setter 417AD0 now uses direct manager-relative indexed field
  stores at 25D4/25D8/25DC. The 34-byte candidate retains the stack
  manager instead of EDX; record emission and vector reset replay pass.
- Camera selector 401EA0 now reloads activeCamera after the linked real
  perspective-camera call. The EDI camera argument and viewport sequence
  are recovered; constant index specialization still leaves a 57-byte
  candidate versus 62 native. All 19 affected exact units passed.
- Actor creation 4108F0 now uses the whole actor base and native field
  displacements; its cold contribution is 621 bytes (native 621, formerly
  637). The real bullet-to-actor caller is included. The stack request/RET8
  and residual scheduling still differ. All 19 affected exact units passed.
- Creator 4108F0 now uses the full actor base and computes the scene flag
  before clearing the group. Selected owner 621 bytes versus prior637;
  the stack request/RET8 still differs from native EBX/RET4. The selected
  context links the real bullet-to-actor caller at418460 as well. All 19
  affected exact units pass; dispatcher metrics remain unchanged.
- Recovered 14 previously unindexed retained motion accessor bodies at
  4197D0..4198B4: 109 exact C++ code bytes, one shared independent
  /GL context, and one verified NormalizeAngle call. No original
  standalone caller/class/TU identity is asserted.
- The adjacent fourteen unreferenced motion/vector accessors at
  4197D0..4198B4 are now strictly exact (109 code bytes; one linked
  field). Their native source class and TU identity remain unknown.
  The diagnostic context is separate from the full dispatcher.
- The line initializer's real polar member at 4288B0 is now linked.
  Both actual laser initializers are included in the selected dispatcher
  context with no reader or call-count regressions; both existing exact
  line-initialization units pass. The factory ABI and paired FSINCOS
  remain open.
- Bullet spawn 408F20 restores the native ordered x87 distance rejection
  with `cutoff > distance`; canonical 2,008/2,004 bytes and 1,287
  diagnostic differences. The real 40B9D0 polar helper, VM reset and
  sprite transform are linked; all 14 affected exact units passed. The
  selected dispatcher retains all 467 calls and native reader counts.
- Eleven additional retained motion/vector accessors at 419A40..419B0D
  are strictly exact (118 bytes, NormalizeAngle and memset bindings).
  All 25 motion-accessor exact units pass across two cold contexts.
- The additional eleven retained motion field owners at 419A40..419B0D
  are exact; all 25 motion accessors pass cold replay in two contexts.
- Motion quantizer 459A30 is now exact (99 bytes, five reviewed fields).
  Its aligned float intermediate reproduces the original stack frame.
  The split quantizer TU is normal COFF support in existing exact
  contexts; all 40 affected exact units passed. Its primary proof and
  the full dispatcher support remain /GL.
- The existing independent stage-progress probe keeps 419790 generic
  in the dispatcher link. Its complete 16-byte body and 158's EAX
  object/ECX progress argument staging now agree with native (26-byte
  case instead of 19). The input reader's swapped registers remain open.
- Case 1B7 now uses separate conditional Z stores, removing the candidate
  stack float round trip and recovering the native 121-byte case interval.
  The full cold frontier retains 467 calls and every reader count; strict
  extent still fails. Scoped cold replay passed 14 of 19 exact consumers.
  Five remain: copy-secondary-host-vector, reset-secondary-host-effect-snapshot,
  load-secondary-debug-script, apply-menu-joystick-bindings and
  clear-scene-projectiles. The wide-link command hit a tool timeout;
  no pass is claimed for those units. See the dispatcher-affected logs.
- The related VM event callback 418CF0 now has a strict 33-byte exact
  primary-TU proof: the explicitly reloaded global pointer restores both
  DIR32 fields and the animation execution call. All four conversion
  family units passed scoped cold replay.
- The related arc collision sampler 418050 is now exact (284 bytes,
  12 fields). Explicit sample-Y then world-Y access reproduces the
  original x87 ordering. The 348-byte damage sampler also passed the
  two-unit scoped cold replay in the same family.
- The generic setup helper 417AD0 and retained life-slot helper 417AF0
  now have complete strict 30/56-byte exact proofs, using variable-input
  diagnostic callers. The adjacent 417B30 is source-present, 11 bytes
  with two register-encoding differences. The selected dispatcher ABI
  still needs the generic setter boundary.
- The 40B3A0 scene-boundary scan now uses the captured pool for VM
  creation, wide projectile half extents and ordered separation, with
  native minimum/maximum publication, hidden VM-result read and loop
  tail. The real generic drop producer is linked. Cold scan 538 bytes
  versus native 537, 147 instructions/three calls; frame 38 versus 3C
  and private argument placement remain open. Both affected exact units
  passed. Full dispatcher metrics and reader counts remain unchanged.
- Ten retained animation/vector/node owners at 4198E0..419B80 now
  have strict exact proofs (160 bytes, including the D3DXVec3Normalize
  call binding). The adjacent color2 setter 4199D0 is source-present
  but still differs in its argument registers. All ten selected units
  passed their independent cold context.
- The adjacent 561-byte transition selector 417B40 now separates
  the life/time scans from indexed selected-slot paths. Independent
  cold primary-TU contribution is 554 bytes (previously 521), with
  native manager-relative address calculation and life-script indexing
  restored. The two exact copy/snapshot consumers passed; fog tween,
  debug-script load, joystick binding and scene clear remain pending.
- Independent scene scan and group-cleanup link controls improve
  native stack/ABI evidence, but remain nonexact. Keep the selected
  dispatcher frontier and do not introduce padding or synthetic callers
  as claimed native call sites.
- 417B40 uses the existing checksum-style caller-owned quotient/remainder
  idiom, restoring the original single IDIV by 60 and subsequent
  reciprocal hundredths calculation. Cold owner 534 bytes/145
  instructions; full allocation remains nonexact. Copy/snapshot
  exact consumers pass; the four other wide consumers remain pending.
- The pending transition source now uses a paired signed quotient and
  remainder helper, restoring the native IDIV path and second reciprocal
  division. Cold 534 bytes/145 instructions; extent still differs.
  Both copy/snapshot consumers passed again; fog tween, debug-script
  load, joystick binding and scene clear remain pending.
- Layout-compatible member receivers now close the retained frame-script
  setter 417B30 and color2 setter 4199D0, plus the separate next-node
  predicate 419B90. All 15 affected exact units in three cold contexts
  pass. Original class identity and native caller context remain unknown.
- The 192/196 dispatcher branches now use direct indexed record members,
  recovering native state-relative store offsets and both 70-byte
  case intervals. Full cold owner remains 16552/4018 with all reader
  counts and the 133 interval intact. Adapter and integer-value reader
  pass; other affected exact contexts remain pending.
- OffsetSecondaryTimer 459210 now has a strict 96-byte exact proof
  (four fields). Near-unit-scale fraction-first operand reads restore
  the six differing bytes. The existing motion owner and three timer
  wrappers pass; the other 72 shared-source exact consumers are pending.
- The 621-byte actor factory 4108F0 now retains its master snapshot
  in a stack slot, uses EBX for packet fields and writes the observed
  mirrored/scene bitfields. The native in-place scene XOR/OR stores
  return; two RET8 exits still differ from native RET4. The full
  dispatcher cold metrics/readers are unchanged. The adapter and two
  fallback readers passed; 16 other factory consumers remain pending.
- The 457-byte actor effect emitter 4101D0 now reuses the position's
  XY words for the polar result and rounds scaled components before
  origin addition. Cold primary owner 457/123/seven calls, native
  0x1C frame and RET4. Drop-call registers and fields remain open.
  Copy/snapshot exact units passed; four other consumers pending.
- The generic camera selector 401EA0 is independently exact (62
  bytes, one reviewed ApplyPerspectiveCamera binding). The actual
  dispatcher call still specializes index zero; retain the generic
  renderer/index producer context when testing that call boundary.
- Actor detach 410B60 is now exact: 82 bytes/29 instructions, one
  master DIR32 field. Direct manager-relative head/tail source accesses
  restore EDX actor and EAX node roles. Lifetime's three other exact
  units passed; 19 existing wide consumers remain pending.
- The current-VM float reader 417DD0 is exact (14 bytes, one tail
  transfer field). Separate ordered owner/current reads recover the
  EAX chain. Adapter and both fallback reader consumers pass the
  combined detach/reader changes; remaining wide contexts pending.
- The integer reader 417D80 now has a strict 16-byte exact proof
  in its real wide primary-TU context. All 85 dispatcher sites use
  the restored EAX-state/ECX-index boundary; case 170 is native123
  bytes instead of110, and 1A9 improves175 to173. All reader counts
  remain native. Adapter, float reader and both fallback readers pass;
  16 other affected wide exact consumers are pending. The full
  dispatcher remains nonexact at16564/4021.
- The VM float destination 45D740 is exact (89 bytes, two reviewed
  conversion calls). The ordinary const operand reference and typed
  frame-offset expression restore EDX VM/ECX index and all 38 native
  instructions. Eight script/stack units and host real reader pass;
  43 other shared-source consumers pending.
- The host float destination 417DE0 is exact (16 bytes, one tail
  field). Its actual VM producer 45D740 and both host readers also
  match in the cold dispatcher context. Full owner metrics remain
  16564/4021, 467 calls and all reader counts. The adapter and both
  fallback readers pass; remaining wide consumers pending.
- Case 198 now uses direct indexed value204/value208 fields, restoring
  its native 59-byte instruction sequence (previously 63) and 578/57C
  state-relative displacements. Whole cold owner 16548/4019 with all
  467 calls and reader counts; other case intervals also shift. Adapter
  and both integer-reader units passed; remaining consumers pending.
- The VM integer/float reference readers 45D600/45D670 are exact
  (100/145 bytes, four total fields). Typed stack-base arithmetic and
  the explicit minus-one pop branch restore their complete native
  bodies. Twelve existing exact consumers passed; others pending.
- The 1A9/1AA lower count branches now share real conditional branch
  targets rather than a materialized bool. Native condition-code
  join restored, 1A9 173 -> 168 (native165), 1AA118, readers7/4.
  Full cold metrics unchanged at16548/4019/467/frame310; adapter and
  both integer reader units pass. Remaining wide consumers pending.
- Integer destination owners 45D710/417D90 are now independently
  exact (48/61 bytes, zero fields). The actual const operand reference
  restores both native ADD encodings. Fourteen existing scoped
  consumers passed; wider contexts pending.
- The shared speed cases195/1A6/1A7 use direct indexed fields,
  recovering native38C/390 state-relative stores and 74/112-byte
  195/1A6 windows. 1A7 remains130/136; other interval allocation
  shifts remain. Cold owner16548/4021, all467 calls and readers
  unchanged. Both integer destinations are byte-identical in the
  actual dispatcher link; adapter and three reader units pass.
  Other wider consumers still require scoped replay.
- Actor transition417B40 now cold560/150 (native561/150, previous
  534/145). Separate frame-limit field scan, reindexed slot fields
  and common timed miss exit recover the native control/field structure.
  Copy/snapshot exact consumers pass; four other contexts pending.
  Strict extent still rejects; no exact credit.
- VM float argument45D550 now compares the actual operand in place,
  handles the -1 typed pop before the virtual lookup and retains the
  incoming index bits for pop underflow. Cold179/67, all native66
  mnemonics align; one extra index save remains. Whole dispatcher
  remains16548/4021/467 with all reader counts. Twenty selected
  existing exact units pass; other shared consumers pending.
- Actor transition417B40 is now exact:561 bytes/150 instructions,
  eight reviewed global fields. Direct indexed life accesses and
  separate index initialization close the remaining scan/receiver
  differences. Copy/snapshot consumers pass; four others pending.
- Case194 now retains the record index and refreshes its manager
  before each float read. Native74-byte sequence and state-relative
  384/388 stores recovered. Cold dispatcher16532/4018, all467 calls
  and readers preserved; adapter and three reader units pass. Other
  wide consumers remain pending. Strict whole-owner extent still fails.
- Actor radius clear412990 now groups rounded XY displacement into
  one vector, restoring native three float homes. Cold377/110 vs
  native381/111; wide373/110, six more operand-sensitive keys align
  in both contexts. Four clearing exact units pass; others pending.
- Damage position conversion420880 is exact (35 bytes, three double
  constant fields). Input-first signature restores ECX input/EAX
  output and updates its maintained caller. Four existing
  damage-support units pass; wider shared-header consumers pending.
  Cold dispatcher remains16532/4018/467 with all reader counts.
- The 1B6/199 record and shared speed cases now retain explicit
  manager reloads: native49-byte 1B6, native199 float read chains
  (record-stride stack home still differs), shared EBX tail and
  1A7 high-band owner staging. Cold16548/4021/467/frame310; all
  reader counts preserved. Four selected consumers pass; others
  pending. Strict whole-owner comparison still fails.
- Scalar tween duration setter44ED70 is exact (4 bytes, no fields).
  Value-first ordinary signature restores EAX view/ECX duration.
  All15 selected same-context units pass; wider shared consumers pending.
- Drop allocator424230 retains the bounded ordinary scan's independent
  pool-full return and post-timer power read. Cold851 total/830 code/217
  instructions and three RET12 paths, versus native851/829/218.
  Ten item exact consumers pass; six wider consumers pending.
  Native private register assignment and field layout still open.
- Emitter4101D0 has native457/122/7/frame1C in the expanded real
  drop-callee context; category initialization before count pointer
  restores native stack writes. Drop RET12 recovered in this context,
  EAX/ECX remain exchanged. Copy/snapshot pass; four other affected
  wide consumers pending. No exact credit.
- HUD best-time decoder41A250 now has complete151-byte extent and
  all eight native IDIVs, captured spell reload, native output ABI.
  Strict one-field replay leaves13 byte differences confined to
  EDI/ESI restore ordering in invalid path. Rectangle/flush exact
  consumers passed after updating stale a8cbdaf symbols; other
  old flush bindings remain pending.
- Stage-clear value41F510 is exact (37 bytes, no fields). The signed
  quotient/remainder pair restores native IDIV and remainder removal.
  Dialogue decoder and both fallback reader units passed; other
  shared-source consumers pending.
- Global integer reader416EE0 now has the separate first-actor
  world-X conversion arm, full1204-byte extent, table+928, all135
  field count and 247/253 aligned operand-sensitive keys (previous229).
  EAX/EDX master load and shifted fields remain; strict replay fails.
  Float reader1272-byte exact proof passes in same context.
- Secondary-alpha tween setter44F000 is exact (118 bytes, one
  time-scale field) in its independent dynamic caller. Duration,
  mode, initial, target initialization recovers EAX/ECX/DL and
  RET8. Three random-helper units pass; wider contexts pending.
- Primary-alpha setter44F400 is exact (132 bytes, one time-scale
  field) in the real interpreter primary-TU context. Independent
  control zero stores before mode/initial/target recover native
  order and RET12. Seven existing exact units pass; wider contexts
  pending. Alpha2 wide allocation still differs from canonical proof.
- Both RGB tween setters44F080/44F270 now publish complete integer
  color/control vectors. Cold216/47/RET8 (native extent), 31/47
  operand-sensitive keys from13; strict95/99 differences for
  primary/secondary, not exact. Alpha primary and seven other
  selected exact consumers pass. Dispatcher16548/4021/467 unchanged.
  Global integer remote-load and HUD failure-epilogue controls
  remain unresolved; no new variant retained for either.
- RGB tween44F270/44F080 now constructs integer vectors in observed
  channel order. Strict216-byte comparisons leave75/77 differences
  (previous95/99), 33/47 operand keys. Alpha and seven scoped units
  pass; other consumers pending. No exact credit.
- Mirrored spawn104/105 now retains a script-name snapshot with
  original instruction-relative payload reads. Native10/14/18/1C/20
  operand displacements restored,104 233->227 (native222),105 86/82.
  Whole cold16532/4016/467/frame310; all reader counts and three factory
  sites retained. Adapter and three reader units pass; other consumers
  pending. Strict owner still nonexact.
- Next: restore native stack homes, the factory private EDI request ABI, and
  remaining unresolved call identities/private register conventions. See `SECONDARY_HOST_DISPATCH.md` for earlier trials
  and evidence. Strict comparator still rejects the full extent.

## Resume

Read [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md), [ORACLES](ORACLES.md)
and [SHARED_TOOLS](SHARED_TOOLS.md). Inspect `git status --short --branch` and
`git diff` before touching the existing worktree. Verify the original Japanese
v1.00a `resources/th11.exe` and the pinned VC9 RTM 21022 toolchain:

```bash
./scripts/repo-python scripts/verify-target.py
./scripts/repo-python scripts/verify-toolchain.py --check
```

Use direct `scripts/ghidra.py`. Serialize Ghidra and Wine/compiler jobs. Cold
replay the changed unit and exact consumers of changed inputs, not the full
cohort. [ARTIFACTS](ARTIFACTS.md) lists the private state and archive restore
commands. Native product closure and runtime/portability work are separate.

## Previous frontier: `DrawAsciiManager` (`401670`)

- This was the active target at the previous handoff. The notes below are
  historical; the current sole target is `ExecuteSecondaryActorInstruction`.
- Native owner: `0x00401670`, 1,636 bytes (1,612 instruction bytes plus the
  switch-table tail). Native roles: Manager EBX, Record ESI, VM base EBP.
- Best current working-source SHA-256:
  `6cdb88e37ec9bb6917b6a05805c9c7d6dfb318c0c3e058f9b7e1074d11933219`.
  Its final linked PDB contribution is 1,528 bytes; it remains non-exact.
- The positive-count guard plus `do/while` now matches the native outer-loop
  entry and bottom increments. Removing the register animation alias avoids
  disturbing the native Manager-based lookup. The remaining primary mismatch
  is Record EDX versus native ESI; C2 reports EDX/ESI tied at zero cost and
  chooses EDX by class order. The candidate also uses EBP early for
  `cameraMode`, unlike the native stack-home initialization.
- The final-link C2 harness continues through LINK completion, validates PE,
  MAP and PDB, and ties the allocator trace to the final PDB contribution.
  It uses the pinned VC9 C2 backend and captures one `Color` pass for this
  function. See [ASCII drawing notes](ASCII_DRAWING.md#2026-12-07-final-link-c2-trace-and-outer-loop-reconstruction).
- Rejected follow-ups: volatile Record pointer forced stack reloads (1,556
  bytes); non-const pointee and `register` hint did not change allocation;
  hoisting `savedRecord` split the cursor into ECX/EDX (1,476 bytes). The
  1,528-byte do/while candidate remains the rollback point.
- Next: attribute each `REG_COST` node to its C2 symbol and capture
  `Spillcosts` in the completed final link. Explain the EDX/ESI tie from live
  ranges before changing source again. Keep experiments focused on this
  function and do not run a full cold replay.
- Commit format for this work: `gpt-web: ...`.

## Previous frontier: `ExecuteAnimationVm` (`44B4B0`)

- `b3be260` is the committed zero-vector checkpoint: all 415 fields decoded;
  all 27 affected exact units passed in 24 contexts.
- The uncommitted `src/AnimationExecutionInstructions.inc` change joins the
  six native child-translation paths while keeping the separate lookup and
  insertion calls. The cold primary contribution is 11,984 bytes versus
  12,056 native; all 415 fields replay diagnostically, with 11,288 differing
  positions. Strict comparison rejects the extent. A local copy of the source
  and ledger diff is `.analysis/handoff-drafts/AnimationExecution-child-tail.patch`.
- The affected cold replay was still running at handoff. Inspect
  `.analysis/animation-execution-child-tail-cold-and-consumers-20261206.log`
  and `.analysis/animation-execution-child-tail-canonical-20261206.status`
  before starting another compiler job. A status of zero plus the terminal
  27-unit success line permits the source/ledger checkpoint. Investigate any
  failure before committing the source. The next private frame experiment was
  cancelled before launch; its recipe is
  `.analysis/animation-execution-frame-controls-20261206.py`.
- Next: close the `0xE4` versus `0xCC` frame and EBX/EDI VM/cursor inversion.
  The quad slot moves with frame size; the pair and vector-result slots do
  not. See [interpreter notes](ANIMATION_EXECUTION.md#shared-child-translation-2026-12-06),
  the call windows there, and the draft native field contract at
  `.analysis/animation-execution-native-field-contract-20261206.toml`.

## Other useful frontiers

| Owner | Last useful comparison and remaining gap |
| --- | --- |
| `UpdateStage` (`402AA0`) | 1,677 bytes and all 53 field identities; 87 diagnostic differences. Two wave setup fields are early; the radial vertex body matches after replay. [Notes](STAGE_UPDATE.md#current-linked-frontier) |
| `ExecuteStageScript` (`404470`) | 2,736 bytes, frame `0x98`. Private constructed returns leave 39 differences in the caller but change both exact tween helpers. [Notes](STAGE_SCRIPT.md#current-stack-slot-comparison) |
| `CullStageObject` (`403950`) | 1,643 bytes, 11 fields, 46 differences around the first two Z writes. VC9 materializes center Z at lowering. [Notes](STAGE_CULLING.md#cullstageobject-current-code-generation) |
| `WritePauseMenuReplay` (`436420`) | First 633 bytes match; raw-buffer reload and alignment diverge next. Its compressor has 169 diagnostic differences in 795 bytes. [Notes](REPLAY_WRITING.md) |
| `DestroyRuntimeGameScene` (`41FE10`) | Nine differences in 1,203 bytes at the positioned-VM result setup. All four real factory callers recover dynamic arguments, not ECX preservation. [Notes](RUNTIME_GAME_CLEANUP.md) |
| `InitializeRuntimeSession` (`4298C0`) | 14 differences in 738 bytes at the update context store; moving it late changes the entire frame and registration layout. [Notes](RUNTIME_APPLICATION.md#complete-session-callback-registration) |
| `DrawMenuPage0F` (`440520`) / `StepAnimationFloatPairTween` (`44E910`) | Three keyboard-column register bytes in 964 bytes; two x87 operand bytes in 673 bytes. [Menu](MENU_CONTROLLER.md#complete-replay-save-page-draw), [Tween](ANIMATION_TWEEN_DISPATCH.md#current-pair-tween-checkpoint-2026-11-26) |

The uncompiled replay-frame-rate draft is still in
`.analysis/handoff-drafts/ReplayFrameRate.cpp`; it covers `436330` and its
`436D80` draw adapter. The native spans are
`.analysis/replay-owner-436330-span-20261204.txt` and
`.analysis/replay-frame-rate-callback-span-20261204.txt`. Link the real
`AsciiManagerPrint` before drawing conclusions about its private ABI.

## 2026-12-04 GPT-Web continuation

This section supersedes the earlier working-tree note about the child-translation tail: that source/ledger checkpoint is now committed as `68044e6` (`gpt-web: share animation child translation tail`). The focused replay completed with status 0: 27 affected exact units passed across 24 contexts. This does not establish exactness for `ExecuteAnimationVm` itself.

### Current `ExecuteAnimationVm` frontier

- Native owner: `0x0044B4B0`, declared extent 12,056 bytes, including the 416-byte dispatch table.
- Current linked PDB contribution: 11,984 bytes; the complete-owner comparator still rejects it because the declared 12,056-byte contribution is not present as one complete PDB contribution.
- Native prologue: 0xCC local frame; VM pointer in EDI and instruction cursor in EBX.
- Current candidate: 0xE4 local frame; VM pointer in EBX and instruction cursor in EDI.
- The main function remains non-exact. Do not describe the 27 consumer passes as proof of main-function exactness.

### Compiler evidence captured

The pinned VC9 C2 backend was inspected directly, following the debugger-led compiler investigations used in TH075, TH09, and TH10. Relevant backend routines include `ChoosePhysReg`, `StackPacking`, `StkColorCmp`, and `StkStackAlloc`.

A focused `ChoosePhysReg` trace captured 233 allocation choices for `ExecuteAnimationVm`. In the current candidate, `_vmInput` has priority 5473 and is assigned EBX; `_instruction` has priority 3534 and is assigned EDI. The constraint trace shows `_instruction` initially constrained to EBX after frame-pointer constraints, while the split VM live range is admitted to EBX first; the later instruction range is consequently assigned EDI. This is the observed allocator decision, not an inference from the final assembly alone.

The debugger link captured the complete focused allocator trace but terminated with SIGABRT after the trace and did not produce a valid PE image. Therefore the trace is retained as provisional compiler-state evidence; it is not claimed as a successful debug/normal-link equivalence check. The ordinary linked candidate independently confirms the reversed register assignment and 0xE4 frame.

Native factory inspection also confirmed the non-trivial `AnimationVmId` hidden-result path: the native factory at `0x00456020` writes through the ESI-held result buffer, and the cleanup helper at `0x00456520` consumes/clears that same object. The current candidate has the same seven factory calls and five cleanup call sites, including the same two shared cleanup tails. This call-count/tail structure is not the remaining primary mismatch.

Two controlled source probes were negative controls: expressing the parameter directly as `register AnimationExecutionView *self` did not change the prologue, frame, or register assignment; removing `register` from the local `self` was byte-identical to the current candidate. Do not repeat these variants without new evidence.

### Next actions

1. Inspect the already-created `AnimationExecutionSelfReference` probe and record its function size, frame, prologue, and code hash before deciding whether to promote it.
2. Continue with one natural C++ source-shape experiment at a time, using the C2 constraint trace to measure whether `_instruction` can win EBX before the VM live range.
3. Compare the candidate against the native 0xCC frame and EDI/EBX ownership after each focused build.
4. Do not run a full-repository cold replay. After a promising source change, replay only the changed interpreter unit and its affected exact consumers.
5. Keep using `gpt-web: ...` for commits, and checkpoint each substantive source/ledger or evidence improvement.

### 2026-12-04 follow-up: allocator order and rejected source shapes

Further focused experiments kept `ExecuteAnimationVm` as the sole target:

- Binding the four by-value `AnimationVmId` factory results to `const AnimationVmId &` and passing their underlying values to `ClearMissingAnimationId` produced a byte-identical complete linked function. The four stack elements named `childId` are the hidden-result buffers used by the factory ABI; they are not four avoidable copies. The earlier suspicion that these four locals explain the frame delta is rejected.
- A `const AnimationInstruction * const currentInstruction` alias, a raw `unsigned short *` instruction cursor, and a cursor-first declaration all retained the EBX VM / EDI cursor assignment.
- Removing the explicit instruction local caused C2 to use a short-lived ECX cursor temporary. This moves away from the native EBX cursor and is rejected.
- A `do/while` rewrite changed the generated body but retained the 0xE4 frame and reversed EBX/EDI ownership. It is not a candidate fix.
- A distinct derived `AnimationExecutionView` overlay, a `__restrict` parameter/cursor, `/Ob1`, and pointer/reference/const aliases did not produce the required allocator assignment. These are negative controls.

The backend path is now more precisely understood. `Color` invokes `OrderGlobregs`; `OrderGlobregs` applies `CmdSetConstraints` and inserts candidates through `InsertInList`. `InsertInList` sorts by the symbol's `+0x0c` field and uses `+0x44` as a tie-breaker. `ChoosePhysReg` is reached later, after split-point processing. In the current source, `_vmInput` has `+0x0c = 5473` and `_instruction` has `+0x0c = 3534`, so the VM pointer is considered first and receives EBX; the instruction cursor then receives EDI. The next useful experiment must change the live-range/spill-cost inputs that create this ordering, not merely rename or re-alias either pointer.

Do not carry forward the obsolete claim that four child-ID copies account for the extra frame. The current evidence does not establish the cause of the 0x18 frame delta. Continue tracing the stack-color inputs and the source constructs that determine the two global-register priorities.

### 2026-12-04: `/Os` allocator crossover and code-size normalization

The focused profile matrix now establishes a useful but non-promotable
control. Native `ExecuteAnimationVm` is 11,640 code bytes plus a 416-byte
dispatch table, with 3,203 instructions / 262 calls / 147 unconditional
jumps / 259 conditional branches and a `0xCC` frame. Maintained `/O2 /GL`
is 11,568 code bytes plus the same table, with 3,198 / 262 / 142 / 258 and
a `0xE4` frame. Its VM/cursor registers are EBX/EDI. `/Os` flips those
registers to EDI/EBX, but has only 9,856 code bytes, 2,840 instructions,
252 calls and a `0xFC` frame. The C2 trace confirms the flip is driven by
changed priority values: `_instruction` 3,381 -> EBX and `_vmInput` 2,031
-> EDI, versus `/O2` `_vmInput` 5,473 -> EBX and `_instruction` 3,534
-> EDI. `#pragma optimize("s", on)` does not create a hybrid.

`/G5`, `/GB`, and `/Ob3` are no-op controls for this code shape; `/Ob0` and
`/Og-` are far from target; `/Oi-` does not link in the current freestanding
support graph. The normal-COFF control's `0xC8` frame is not a near-match: its
11,560-byte PDB contribution includes the 416-byte table, leaving only 11,144
code bytes and 3,403 instructions, with the VM still in EBX. Corrected
normal-COFF code delta is 496 bytes, not 80; do not compare its full PDB
contribution directly with the native code-only extent.

The `__restrict` parameter still assigns VM/cursor EBX/EDI despite priorities
5,576/3,562; renaming the parameter to `self` leaves priorities 5,473/3,534.
Next step: trace where the C2 `tagSYM +0x0c` priority values are accumulated
from live ranges and spill costs, then change only the source construct shown
by that trace. Do not promote `/Os` or the normal-COFF control.

### 2026-12-04: C2 `Spillcosts` priority writer identified

A hardware watchpoint reached the priority update loop in VC9 C2 `Spillcosts`.
At static addresses `0x51063470` and `0x510634b4`, the code multiplies the
symbol's `+0x18` accumulator by the current block weight in EDX and adds
the product to `tagSYM+0x0c`; alternate paths subtract a weighted amount.
This confirms the allocator priority is accumulated from weighted live
state/block costs. It is not merely a variable-name or declaration-order
effect.

Important identity caveat: the `tagSYM` observed at `SpillOrDefer` with
index 479 and initial priority 144, and a separate `GoptGenSym` object
with index 479, are not yet proven to be the exact named object later used
by `ChoosePhysReg`. C2 reuses/clones symbols, so matching the numeric
index alone is insufficient. The next step is pointer-identity tracing
from the final named `_instruction` / `_vmInput` candidates back through
the symbol rewrite and spill-cost list. Do not claim the 144 observation
is the final candidate's initial priority.

### 2026-12-04: exact `Color` / `Spillcosts` accumulation

The focused GDB trace now follows the entire target `Color` pass. The
watchpoint symbol addresses are confirmed as the exact `ChoosePhysReg`
candidate objects: `_vmInput` id 472 at `0x02e805e0`, `_instruction` id 479
at `0x02e807d8`. The pass returns with priorities 5,473 and 3,534, matching
the final allocator decisions.

Pass inventory: `/O2 /GL` calls `Spillcosts` 20 times (3 class 1, 17 class 0);
`/Os /GL` calls it 23 times (3 class 1, 20 class 0). The repeated class-0
site is the looped call site in `Color`.

Exact `/O2` priority deltas: `_vmInput` gets 349 weighted adds totalling
+6,842, 417 subtractions totalling -1,397, five additional adds totalling
+96, and reset/copy deltas of -68, for 5,473. `_instruction` gets 539
weighted adds totalling +4,218, 148 subtractions totalling -608, five
additional adds totalling +68, and reset/copy deltas of -144, for 3,534.
The weighted-add instruction is `mov ecx,[eax+0x18]; imul ecx,edx; add
[eax+0x0c],ecx`; the subtract branch uses `[ebp-0x18]` when `PogoFlag == 2`
and `edx` otherwise. There were 1,485 watchpoint stops and 1,467 actual
priority changes.

This is the decisive compiler evidence: raw add count is not the ranking
metric. `_instruction` has more add operations, but `_vmInput` accumulates
2,624 more weighted-add points, and the net final gap is 1,939 in favor of
`_vmInput`. `/Os` reverses the final assignment (`_vmInput` 2,031 -> EDI,
`_instruction` 3,381 -> EBX) but still has a 9,856-byte body and `0xFC`
frame; keep it as a control only.

Next: fix the earlier self-referential field-reference probes and test
correct C++ references to `self->instruction`, `self->time`, and
`self->flags`. Measure the same target function's linked code and final
allocator priorities; do not change another function.

### 2026-12-04: maintained `ExecuteAnimationVm` trace must supersede probe trace

The maintained unit was rebuilt. It remains a near-match in aggregate shape
(0xE4 frame; 11,568 code bytes + 416-byte dispatch table; 3,198 code
instructions / 262 calls / 142 unconditional jumps / 258 conditional
branches) against native (0xCC; 11,640 + 416; 3,203 / 262 / 147 / 259).

Critical provenance correction: prior 20-call `Spillcosts`, 5,473/3,534
priority, and 784/672 hot-block observations came from the
`AnimationExecutionCurrentInstructionAlias` probe object, not the maintained
`AnimationExecutionTweenContext/source.ltcg.obj`. They are not authoritative
for the maintained function until reproduced. Use
`.analysis/compiler-vc9/trace-animation-current-source-watch.py` as the
current-source trace entry point. First compare exact target-function bytes
and then record its own `Spillcosts` entries/returns, symbol lifetimes, and
block liveness. Do not change source based on probe-only allocator costs.

Current checked-out source has `register` on both `self` and `instruction`;
the worktree was clean after the focused build. A supposed dirty removal of
`register` was not confirmed in this checkout. Pointer-address equality is
also insufficient to prove a single `tagSYM` lifetime; correlate allocation,
free, and symbol-table membership before asserting identity.

### 2026-12-04: maintained `ExecuteAnimationVm` spillcosts and loop-scoped cursor

The maintained object's `Color` pass calls `Spillcosts` 20 times
(three class 1, 17 class 0), correcting the earlier truncated two-call
watch trace. Only `_vmInput` reaches `ChoosePhysReg`, with priority
3,534, while `_instruction` ends at zero. A 1,408-write
hardware-watchpoint reduction shows 707 weighted subtracts (-2,621)
against two weighted adds (+8) for `_instruction`; `_vmInput` receives
539 weighted adds (+4,218) and 148 subtracts (-608), ending at 3,534.
Call 6 is the dominant class-0 pass; the later instruction deltas (-15,
-61, +76) cancel. See `ANIMATION_EXECUTION.md` for the full call-scoped
reconciliation.

A loop-scoped `AnimationInstruction *instruction` plus an event label
outside the loop makes both `_vmInput` and `_instruction` visible to
`ChoosePhysReg` (priorities 20 and 16). Adding only a
`StageTimerView &vmTime` alias reverses their priority order (13 and 20).
Both variants still emit EBX for the VM pointer and EDI for the cursor;
the time alias also grows the frame to 0xEC. A `vmFlags` alias removes
the instruction candidate and is rejected.

`ChoosePhysReg`'s selected value indexes a 96-byte `tagPHYSREG`
descriptor: `TupMakePhysReg` computes `0x5124E568 + index * 96` and
stores the pointer into the tuple at `+0x18` / `+0x1C`. The indices
`0x20` and `0x07` in the time-only probe are therefore compiler table
indices, not x86 register numbers. Next, follow those descriptors through
tuple lowering to the final EBX / EDI assignments. Keep the time-only
alias and loop-scoped cursor as isolated probes until the descriptor
mapping and owner bytes improve. The maintained source remains unchanged;
the selected unit was rebuilt and receipt-verified, with no full cold
replay.

### 2026-12-04: semantics-preserving animation cursor `for` form

The live `ExecuteAnimationVm` edit now uses a `for` initializer/increment
to reload `instruction` from `self->instruction`, with the event handler
outside the loop and an explicit `goto animation_loop`. This preserves the
original loop-condition recheck after event handling. The earlier
11,600/11,672-byte loop-scoped probes jumped to `animation_update` instead
and are semantically different; their allocator results are not candidates
for promotion.

Targeted build and receipt verification pass. Current contribution: 11,520
bytes (11,104 code + 416 dispatch), frame `0xE4`, 3,174 instructions, 261
calls, 143 jumps, 259 conditional branches. Native: 12,056 bytes, frame
`0xCC`, 3,203 instructions, 262 calls, 147 jumps, 259 conditional branches.
Not exact yet; 536 bytes smaller and 0x18 more frame.

C2 `Color`/`ChoosePhysReg` on the maintained object: two `Spillcosts` calls
(both class 1); symbol 472 (`_vmInput`) priority 10 selects `GF1` index
`0x20`; symbol 479 (`_instruction`) priority 112 selects `EAX` index `0x01`.
Their candidate sets are GF1-GF7 and EAX/ECX/EDX/ESI respectively, with
zero costs. These are `tagPHYSREG` descriptors, not yet proven final
machine-register assignments. The existing menu-page0F local `RegAssign`
and `TupMakePhysReg` probes did not hit on this function.

Next: find the function-specific lowering path from these two descriptors
to the final EBX/EDI code, then run `vmTime`/`vmFlags` source-alias
experiments against this semantics-preserving `for` form only.

### 2026-12-04: maintained `ExecuteAnimationVm` final-lowering and register ownership

A target-filtered GDB run reached the actual `LoFinalLower` opcode `0x318`
handler at C2 `0x511FE872` six times. The handler calls `TupMakePhysReg`.
Its source operands include the `tagPHYSREG` descriptor at runtime
`0x77ABE5C8`, whose register ID is 1 (`EAX`). A separate chooser trace against
the same maintained source object correlated the `ChoosePhysReg` candidate
pointers by identity with the symbol-table objects: `_instruction` ID 479 at `0x029BF5F8` and `_vmInput` ID 472 at
`0x029BF400`. At the internal chooser point both select EAX, with priorities
224 and 56 respectively, class 0, from candidate list `[1, 2, 3, 7, 8, 4, 6]`.

Do not interpret that intermediate EAX descriptor as the final C++ local
register assignment. Direct disassembly of the maintained linked executable
shows its prologue loads the VM parameter into EBX and the instruction cursor
into EDI; native TH11 loads the parameter into EDI and the cursor into EBX.
The maintained frame is `0xE4`, native is `0xCC`. The descriptor has now been
followed into final-lowering IR, but the post-`LoFinalLower` assignment and
prologue-generation path still needs tracing. Next inspect
`RegSimpleAssignBody`, `RegBuildGlobalConflict`, `RegBuildConflict`, and the
machine-dependent EBX availability path, then test source-level lifetime
changes only against this semantics-preserving `for` form.

Current source declaration state: `self` is not declared `register`, while
`instruction` is. The older note saying both were `register` describes the
prior checkpoint. No source changes or full cold replay were made in this
trace stage.

### 2026-12-04: global-register path is separate from local RegAssign

Fresh maintained-source GDB evidence: `MdmWillUseEbxConservative` returned 0 on all four observed target calls, so the current EBX/EDI mismatch is not the conservative-EBX reservation path. `RegSimpleAssignBody` enters `RegBuildGlobalConflict` for this function, then walks the lowered tuple chain. Its ordinary `RegAssignSrcs` / `RegAssignDsts` path is for local symbols (the symbol-index map is bounded by `0x5c`); `_vmInput` / `_instruction` are IDs 472 / 479 with kind/flags `0x0102`. Target-filtered `RegAssign` / `RegAssigned` breakpoints did not fire for either. The four `RegAssigned` hits in the broader trace were unrelated symbols 4394, 2006, 5046, and 5145. Do not mistake the 953 ordinary assignment attempts for assignments of the two target globals.

The target globals still select EAX `tagPHYSREG` descriptors and the `0x318` `LoFinalLower` handler materializes that descriptor in final-lowering IR, while the linked prologue still loads the parameter into EBX and the cursor into EDI. Next trace `Globregs` / `Color` / `InsertNewGlobregs` and the post-final-lowering tuple chain through `MdmGenProlog` / `MdmGenEpilog`, including the function's callee-save and register masks. Keep the descriptor-to-final-variable mapping unproven until then.

Source controls: `register self`, removing `register instruction`, and loop-scoping `instruction` did not change the generated prologue or 11,520-byte contribution relative to the `register self` / function-scope cursor control. A `StageTimerView &vmTime` alias adds 36 bytes and an ESI timer pointer but still leaves the VM base in EBX and cursor in EDI. All source experiments were isolated and have been reverted; the maintained event/loop source is unchanged.

### 2026-12-04: fresh maintained-owner `Color` trace (supersedes stale EAX notes)

The maintained owner's old linked receipt did not match the checked-out source;
only the owner TU was recompiled and relinked, reusing all 22 verified support
objects. The fresh receipt verifies. Source SHA-256:
`38680a6646aa89aba226d948b5179cd66d552a720de4abe221ef292501635859`;
owner object SHA-256:
`aaa92adac19b962c93eaae551ea781d7f01760f297873443894685306174c5e9`.

Fresh `ChoosePhysReg` decisions (235 captured) assign `_vmInput` (ID 461,
priority 9,163) to EBX and `_instruction` (ID 445, priority 7,076) to EDI.
Their available bitsets are already singleton EBX and singleton EDI. The normal
linked PE's `ExecuteAnimationVm` prologue confirms this; native uses the reverse
ownership. Earlier EAX selections for IDs 472/479 were from the stale owner
object and are withdrawn.

Fresh `Color` has 21 `Spillcosts` calls (3 class 1, 18 class 0) and 1,432
hardware-watchpoint writes. Final priority arithmetic: `_vmInput` =
11,850 - 2,715 + 94 - 66 = 9,163; `_instruction` = 8,112 - 1,164 +
192 - 64 = 7,076. The 2,087-point gap favours the VM pointer. `Spillcosts`
uses the current block pointer at `[ebp-0x10]`, block weight at `[ebp-0x18]`,
and weighted reference counts to update `tagSYM +0x0c`.

Next: group these current-source writes by `tagBLOCK` pointer and weight,
decode each block's tuple range, and identify which source operations create
the 2,087-point difference. Only then change `ExecuteAnimationVm`; retain
`/O2 /GL` and the current semantics-preserving loop. No full cold replay.

### 2026-12-04: parameter-register path ruled out for `ExecuteAnimationVm`

Fresh C2 trace: `MscProcessParams` sees the target, but `MdmAlloRegParams`
never runs for it. `LoParameters` is called with `EAX=0x10`; `MdmGenProlog`
and `MdmGenFrameInit` run normally, and `MdmGenProlog` returns `0xE4` frame
size. `MdmWillUseEbxConservative` returns zero on all three target calls.
Therefore the VM pointer's EBX assignment is not an ABI flex-parameter choice
or conservative EBX reservation; it comes from `Color` / `ChoosePhysReg`.
Focus next on the singleton candidate masks and block-weighted priority gap.

### 2026-12-04: chooser masks are singleton on the maintained owner

A fresh trace reads `tagSYM+0x20` as a sparse bitvector at the actual
`ChoosePhysReg` epilogue. Current owner IDs are 461 (`_vmInput`) and 445
(`_instruction`), not stale 472/479. The masks are singleton `[4]` and `[8]`,
which select EBX and EDI at priorities 9,163 and 7,076. `tagSYM+0x10` is zero
at that point and is not the selected descriptor. `State(vmInput)` is an
identity inline helper and `AnimationExecutionView` is a typedef alias, so
C2 coalesces `self` back into the parameter symbol.

The hot-block probe observed membership in `tagBLOCK+0x48/+0x50` sparse sets:
blocks `0x03229608` and `0x0322A308` contain 461 but not 445 in either set;
block `0x02D54808` contains 461 in both and 445 only in `+0x50`. The field
roles are not yet proven; do not call them live-in/live-out until their C2
consumers are traced. Next: trace the `OrderGlobregs` / `UpdateAffectedGlobregs`
filtering that produces the singleton masks, then test the direct parameter
spelling as one isolated C++ experiment. Keep `ExecuteAnimationVm` as the
only source target; no full cold replay.

### 2026-12-04: direct parameter spelling was a no-op and reverted

Tested `ExecuteAnimationVm(AnimationExecutionView *self)` with the identity
`State(vmInput)` alias removed. Focused owner rebuild and fresh C2 trace showed
no change in the prologue (`EBX = [ebp+8]`), no change in frame size (`0xE4`),
and no `MdmAlloRegParams` / `LoParameters` calls; `MdmGenProlog` still
returned `0xE4`. The source experiment was reverted and the maintained owner
was rebuilt to baseline. Note that symbol ID 445 changed roles in that
experiment (chooser mask `[31..38]`, GF0..GF7); re-identify symbols on every
fresh owner rather than reusing IDs blindly.

## 2026-12-05 — th11 ExecuteAnimationVm

Active owner: `ExecuteAnimationVm` at `0x0044B4B0`. Do not move to another
owner until its full contribution is exact.

- Source checkpoints: `c0629cf` (packed opcode flags), `ba81e38`
  (child ID lifetimes and publication paths), `05963f6` (event cursor
  publication order).
- Verified focused cold build: 11,920 bytes, 0xDC frame, 261 calls.
  Native: 12,056 bytes, 0xCC frame, 262 calls. VM/cursor registers still
  EBX/EDI instead of EDI/EBX. The strict comparator rejects the extent.
  Both exact primary owners in AnimationExecution.cpp passed cold replay;
  other downstream contexts have not been replayed at this checkpoint.
- The comparison-jump timer call is inlined. An isolated context with
  the tween-internal timer renamed to a TU-local helper and the existing
  ordinary StageTimerSet.cpp definition restores four SetStageTimer calls
  and 262 total calls (11,872 bytes, frame 0xDC). Including both existing
  definitions without that separation fails LNK2005. Do not promote the
  experimental graph without a coherent source/TU model.
- StackPacking evidence: 25 colors, frame allocation to -220, shared
  48-byte quad color at -48. The debugger link had an invalid MZ header;
  no debug/normal text-equality assertion. See the focused evidence in
  `docs/ANIMATION_EXECUTION.md`.
- Continue investigating the four 12-byte aligned vector-result colors
  and remaining caller/context constraints. Preserve the actual float
  rounding, event recheck, and native child call multiplicities. Keep
  builds and exact replays scoped to the affected contexts.

## 2026-12-07 live checkpoint (supersedes earlier active-target summary)

`DrawAsciiManager` at `0x00401670` remains the only active target; do not move to another function until it is exact. Retail extent is 1636 bytes: a 1612-byte instruction body plus a 24-byte jump-table extent. Current HEAD is `fc1da8ab1708fa708e4b997fb4d4f2867a98d98e`; maintained `src/AsciiDrawing.cpp` SHA-256 is `20153cbc26f3f14f995777c7308dac8af3b3896fe7a6a9a534ebe15d3c0ac706`. The pinned VC9 C2 SHA-256 is `215c21b66b7769e65fff3ca6a9af498c5a896695abdf69e2412f3c2cacd73c5b`.

Fresh maintained-source final-link contribution: 1508 bytes, frame `0x20`; manager `EBX`, record `ESI`, position view `EDX`, filter argument `ECX`. This is not exact. A 1528-byte/`0x1c` byte-cursor experiment gets the frame but allocates the record cursor to `EDX`. Row-derived position-view experiments can force record to `ESI` by occupying `EDX`, but the position pointer remains live into the glyph path and adds a stack home. A call-dead position view loses the `EDX` allocation and lets record take `EDX` again. Reversing filter operands and marking the pointer `register` did not change C2's choice.

Next, identify the exact C2 temporary occupying `EDX` in the row-derived trace and test one natural source-level equivalent with a call-dead lifetime. Preserve independent record/text cursor homes and avoid `imul row, 0x130`. Experiments remain under `.analysis/th11-c2-trace`; no candidate has been promoted and no canonical replay acceptance has been claimed. Use focused function replay only when a candidate is ready; do not run full cold replay. Substantive commits use `gpt-web: ...`.

### 2026-12-07 continued: short-lived position controls

The follow-up C2 controls confirm the remaining trade-off. A volatile row
counter returns the stack frame to `0x1c`, but emits `imul row, 0x130`, assigns
the position view to ECX, moves the mode argument to EAX, and leaves the record
cursor in EDX (1,512-byte contribution). Moving the indexed position setup
before the filter and adding a register mode copy do not change those roles.
A separate row-derived record view behaves the same; scalar and by-value
`CameraVector` copies spill or retain the wrong position base. A volatile
position pointer grows the function to 1,556 bytes. A saved scale-Y local
matches the early load order but not the retail stack home (`[esp+0x1c]`
versus `[esp+0x18]`).

Active target remains `DrawAsciiManager` at `0x00401670`; maintained source
`src/AsciiDrawing.cpp` is unchanged. No candidate is exact and none is promoted.
Next: produce the short-lived EDX interference that moves the record to ESI
without a loop-carried position home or indexed multiply, then compare the
full final-link bytes. Keep using the pinned VC9 C2 `Spillcosts` /
`ChoosePhysReg` trace and focused function validation only; no full cold replay.

## 2026-12-07 source checkpoint: separate volatile cursors

The current working-source candidate uses `const unsigned char * volatile cursor` for the record traversal and a separate `const char * volatile character` for text. The redundant `savedCursor` copy is gone. Fresh C2 final-link evidence: 1504-byte contribution, frame `0x1c`, manager `EBX`, record `ESI`, VM `EBP`, camera mode `EDI`. The mode parameter is still loaded into `EAX` instead of retail `ECX`, and position-word order is not yet exact. Operand reversal, register-local mode copy, volatile mode parameter, and unsigned mode type did not change the `EAX` allocation.

This candidate has been promoted to `src/AsciiDrawing.cpp`; a focused `draw-ascii-overlay` comparison was invoked, but its receipt/verdict has not yet been inspected. Do not call the function exact or move to another function until the focused replay is accepted. Continue C2 register-allocation experiments on this function only. Commit message format remains `gpt-web: ...`.

### 2026-12-07 continued: active DrawAsciiManager baseline corrected

The separate-volatile-cursor checkpoint (1,540 bytes, `0x1c` frame) was not a
register match: record was stack-homed and mode was EAX. The active source has
been restored to the row-derived position-cursor candidate, whose focused
final-link trace gives manager EBX, record ESI, position EDX, and mode ECX
(1,508-byte contribution). Its only confirmed prologue-level size mismatch is
the `0x20` frame instead of `0x1c`.

Important: making the position cursor call-dead, even with an inner scope,
`const`, `register`, or a for-loop, causes C2 to choose position ECX, record
EDX, mode EAX. The EDX position-pointer live range currently appears necessary
to obtain the ESI record allocation. Next: replace that pointer with a
call-dead scalar temp that reserves EDX before `_record$` is allocated, then
verify stack-slot reuse and the complete function body. The maintained source
is an intermediate baseline, not exact; no cold replay was run.

### 2026-12-07 continued: corrected active register baseline

The call-dead position-cursor variant was a false lead: its final C2 link moves
position to ECX, record to EDX, and mode to EAX. Block scope, const/register
pointer, for-loop form, register row, and register mode controls do not restore
the target roles. Register scalar and `CameraVector` value copies also fail.

The maintained source is restored to the `row-position-byte-after-filter`
shape. Focused final-link trace: 1,508-byte contribution, `0x20` frame,
manager EBX, record ESI, position EDX, mode ECX. It is still not exact because
the position pointer remains live across camera calls and costs the extra four
bytes. The volatile-cursor checkpoint (1,540 bytes, `0x1c` frame, record in a
stack home, mode EAX) remains in history as a negative control. Next: create a
call-dead scalar live range that occupies EDX before `_record$` allocation,
then recover the retail `0x1c` frame without changing the ESI/ECX roles.

### Ghidra cursor-order correction (2026-12-07)

Correct a prior analysis note: the retail text cursor is initialized **after**
the camera-mode branch. Ghidra's decompilation at `0x00401670` shows the
record's position/scale reads, then the camera switch, then `text = (byte *)
record` immediately before the glyph loop. The record is the pointer saved and
restored across the calls; the text cursor is not a pre-camera live value.
The active `row-position-byte-after-filter` source follows this order. The
`pre-camera-only` variant is rejected because its final C2 link loses the
ESI/EDX/ECX roles. Use the Ghidra control-flow order for all future variants.

### 2026-12-07 continued: DrawAsciiManager C2 lifetime correction

Current maintained source is still unchanged at HEAD
`d3b984583b8aaec6ae5355e6833e1e242bdc662f` (source SHA-256
`343f51f774a7b86315c7f9167ce6a3ab1dfdfe14a8cf0365dc6eb3bcb43ecb13`).
The target is still only `DrawAsciiManager` at `0x00401670`.

Ghidra confirms the native roles: manager `EBX`, record `ESI`, mode `ECX`, VM
`EBP`; `EDX` is a short-lived transfer register, not a persistent position
cursor. The maintained row-derived position view takes `EDX` early enough to
force record into `ESI`, but remains live through the camera/glyph path and
costs one extra stack home (`0x20` versus retail `0x1c`). Call-dead row-derived
views move to `ECX`, mode to `EAX`, and record back to `EDX`. Direct scalar
component copies change the native integer `MOV` transfer sequence to x87
loads/stores and are rejected. A reference-to-record loop has the right frame
but the wrong manager/record/base registers.

Next: extend the focused GDB trace to record DrawAsciiManager's own
`Spillcosts`/conflict inputs and identify a natural, call-dead integer temporary
that occupies `EDX` before `_record$` allocation. Do not use ASM, padding,
register-forcing tricks, or promote the experimental sources. Keep the scope on
this one function and use only focused final-link/replay validation; no full
cold replay. No candidate is exact and no canonical replay acceptance is
claimed.


### 2026-12-07 continued: split-view DrawAsciiManager checkpoint

The maintained source now uses `AsciiStringScaleView` and an end-pointer loop.
Its focused C2 link is 1,512 bytes with a `0x1c` frame and manager `EBX`,
record `ESI`, mode `ECX`, VM `EBP`. The scale-view cursor occupies `EDX` and
remains stack-homed across the outer loop, unlike retail's short-lived EDX
position transfers. This is a checkpoint, not exactness: retail extent is
1,636 bytes and the function remains 124 bytes short.

The DrawAsciiManager-specific `Spillcosts` trace found 11 calls in the
pre-change maintained source (2 class 1, 9 class 0). The long-lived `tv1234`
position view reached priority 138 versus `_record$` 55; the call-dead
`tv1244` view reached 102 versus record 123. C2 therefore selected the
long-lived view for `EDX` before record, while the short-lived view lost the
register to record. The next task is to generate a high-priority, call-dead
integer transfer without retaining a loop-carried scale pointer.

Current source SHA-256: `7484a84130b82487d87d1216145cdea74a83b6273685ab0577716fe89a86676b`. Do not move to another function until
`DrawAsciiManager` is exact. Continue with focused final-link/compiler traces
and affected-unit validation only; no full cold replay has been run.


### 2026-12-07 continued: inline predicate / row-loop checkpoint

The maintained `DrawAsciiManager` now uses a plain `inline` mode predicate
with `(mode, record)` parameter order. VC9 LTCG inlines it, restoring the
`0x1c` frame and manager `EBX`, record `ESI`, mode `ECX`, VM `EBP` register
roles while retaining the natural row-count `do/while` loop. The linked
contribution is 1532 bytes versus the retail 1,636-byte extent; exactness is
not claimed. The separate helper contribution count in the PDB is 1.

Focused C2 `Spillcosts` captured 11 calls
(3 class 1, 8 class 0).
The detailed compiler trace and normalized instruction alignment report are
under `.analysis/th11-c2-trace/`. Current source SHA-256: `62e12ba056c5530ee0feb13a80cddb66c8f2e0aee7ac4586acaec5c78f4245a9`.
Next: close the remaining glyph-switch/camera/tail byte differences and run
only the affected `draw-ascii-overlay` validation; no full cold replay.


### 2026-12-07 continued: glyph cursor lifetime

The maintained source now initializes the glyph cursor after the camera
transition, matching the retail control-flow order and shortening the cursor
lifetime across the camera calls. The inline mode predicate and row-count loop
remain in place. Focused C2 link: 1528 bytes, `0x1c` frame, manager `EBX`,
record `ESI`, mode `ECX`, VM `EBP`; helper PDB contributions: 1.
No exactness is claimed. Source SHA-256: `b5eb353cd788ecdc5f6a0a6e6c43e1c9a64a02807ae696bf17a4d486c7bed88c`. Keep `DrawAsciiManager` as
the sole active target and continue focused final-link/allocator comparison.


### 2026-12-07 continued: loop-scoped glyph cursor

The maintained source now declares the character pointer in the glyph-loop
`for` initializer after camera selection. Focused C2 link: 1528 bytes,
`0x1c` frame, manager `EBX`, record `ESI`, mode `ECX`, VM `EBP`; helper PDB
contributions: 1. This narrows the cursor lifetime but does not
claim exactness. Source SHA-256: `5e149e40331a29da5660b5dd0a129dc927fb9e510b6e0be1839734f750ea40f9`. Continue the single-function byte
comparison; no full cold replay.


### 2026-12-07 continued: glyph-loop variant matrix

A focused normalized instruction comparison selected `active-loop-scoped-for`
from function-scope `for`, loop-scoped `for`, and prechecked `do/while` cursor
forms. Current PDB contribution: 1528 bytes; inline helper contributions:
1; focused Spillcosts calls: 11. This remains a
non-exact `DrawAsciiManager` checkpoint. Source SHA-256: `5e149e40331a29da5660b5dd0a129dc927fb9e510b6e0be1839734f750ea40f9`.

### 2026-12-07 continued: typed scale view and ESI allocator recovery

The helper-based row-loop checkpoint did not actually allocate `_record$` to
ESI; its fresh trace chose EDX. The maintained source has been moved to the
natural typed scale-view candidate with the glyph cursor initialized after the
camera transition. Focused C2 final-link: 1,516-byte function, `0x1c` frame,
manager EBX, scale/style view EDX, record ESI, mode ECX, VM EBP. `Spillcosts`
shows scale view priority 152/candidates EDX-ESI-EDI chosen EDX, then record
priority 69/candidates ESI-EDI chosen ESI. The candidate remains non-exact
against the 1,636-byte retail owner; no full cold replay.

### 2026-12-07 continued: position-origin record view

`src/AsciiDrawing.cpp` now has a `0x2c`-byte `AsciiStringPositionView` rooted
at `record->position`, including the `unknown10c` word before scale X. Fresh
pinned-C2 final-link: 1,512-byte `DrawAsciiManager`, `0x1c` frame; manager
EBX, record ESI, position view EDX, mode ECX, VM EBP. `ChoosePhysReg` evidence:
position view priority 200 / candidates EDX-ESI-EDI -> EDX; record priority 21 /
candidates ESI-EDI -> ESI. This is not exact: the EDX view pointer remains a
separate live value, while retail uses EDX for short-lived coordinate transfer.
Source SHA-256: `4797981adff09c61022c0737cd8449f9c279908fe884b99227869b5d01754705`.
No full cold replay.

### 2026-12-07 continued: scale ordering and pre-camera glyph cursor

The active source is now the position-origin-view candidate with scale setup
reordered and the glyph cursor established before font-style/camera selection.
Fresh pinned-C2 trace: source SHA-256
`2bcbc8da7a0b3f811c6f61761e5c50ad690cd6ec82bedf7dc3606c1393a56ac2`, 1,524-byte
`DrawAsciiManager`, 385 decoded instructions, `0x1c` stack frame; manager EBX,
record ESI, position-view cursor EDX, mode ECX, VM EBP. Normalized instruction
alignment is 235/380 retail instructions (61.8%; SequenceMatcher ratio
61.44%), up from 227/380 (59.7%) on the previous position-origin candidate.

The row setup now follows retail's ordering more closely: copy position,
materialize scaleY, assign scaleX, set VM flags, assign scaleY, save the glyph
cursor, then dispatch font style and camera. The remaining coordinate-transfer
register mismatch is explicit: current EAX/ECX/EAX versus retail EDX/EAX/ECX.
A volatile-row variant gets the exact three-register transfer but costs a
`0x20` frame, so it is not promoted. Next: resolve the EDX live-range/stack
slot tradeoff without padding or assembly, then continue camera/glyph and
outline/draw-tail comparison. The isolated `draw-ascii-overlay` unit passed
1/1; this only validates the wrapper/build context, not `DrawAsciiManager`
exactness. No full cold replay. Keep `DrawAsciiManager` as the sole target.

### 2026-12-07 continued: direct record font-style dispatch

The maintained font-style switch now reads `record->unknown120` rather than
`positionView->fontStyle`. This changes the generated dispatch load to
`[esi+0x120]`, matching the retail record-relative access, while preserving
manager EBX, record ESI, position-view cursor EDX, mode ECX, VM EBP and the
`0x1c` stack frame. Fresh pinned-C2 trace: source SHA-256
`a3c7a7b31358602013e70089f6a87f90e26e4e66cd512d060a7dd7d7f5805cab`, 1,528
bytes, 385 instructions. Normalized alignment: 238/380 retail instructions
(62.63%; SequenceMatcher 62.22%), up from 235/380 (61.84%; 61.44%).

Camera-mode direct access and direct glyph-advance/newline scale reads were
traced but not promoted because C2 changed the record/view register assignment
or reduced alignment. The main coordinate-transfer mismatch remains
EAX/ECX/EAX versus retail EDX/EAX/ECX. Continue with the same `DrawAsciiManager`
function; investigate the view-pointer live range and camera/newline/glyph tail.
The isolated `draw-ascii-overlay` unit passed 1/1 in a 26-second single-unit
cold replay (execution not requested). This is build/link validation, not an
exactness verdict for the manager body. No full cold replay.

### 2026-12-07 continued: typed ASCII record position

`AsciiStringRecord::position` is now `CameraVector` instead of `float[3]`;
record offset `0x100`, member size `0x0c`, and record size `0x130` are
unchanged. `DrawAsciiManager` copies `record->position` directly and uses
`.x` for the newline reset. `AsciiManagerAppendString` copies to
`&record->position`. The focused C2 trace still reports the same 1,528-byte /
385-instruction manager body and same register assignment as the direct
font-style checkpoint; this type correction did not alter codegen. The two
affected focused units (`ascii-manager-append-string`, `draw-ascii-overlay`)
passed 2/2 in 23 seconds, execution not requested. This is type/layout
recovery only, not a byte-exactness claim. No full cold replay.

### 2026-12-07 continued: retire the position cursor before camera calls

Promoted the channel/record-reference `DrawAsciiManager` candidate with a
short-lived position cursor. It is used for the position copy and scale setup
before the camera transition; the glyph loop reads newline scale, newline X,
and special-font advances from `record` after the transition. This keeps the
cursor out of the call-spanning live range and recovers the retail-sized frame.

Fresh pinned-C2 final-link: 1,420-byte `DrawAsciiManager`, 347 decoded
instructions, `0x1c` frame; manager EBX, position cursor ECX, channel ESI,
record style-field cursor EDX, VM EBP. Normalized alignment: 244/380 retail
instructions (64.21%; SequenceMatcher ratio 67.125%), compared with 238/380
(62.63%; 62.22% ratio) on the prior 1,528-byte maintained source. Source SHA:
`0ad2a6846d5d2e6755427cbfad50eba0aa9ab992196d3affd43fec5439149753`.

The record's `CameraVector` position type remains in place. Layout assertions
now pin position/color/scale/camera-mode offsets at `0x100/0x10c/0x110/0x11c`.
Focused exact-unit replay passed `ascii-manager-append-string` and
`draw-ascii-overlay`, 2/2 in 22 seconds; execution was not requested. This is
not function-level exactness: the function remains 216 bytes shorter than
retail. No full cold replay. Continue with the remaining row setup, camera,
glyph, outline, and draw-tail mismatches in this same function.

### 2026-12-07 continued: restore retail row-scale order

Promoted the natural local-`scaleY` row setup: materialize scaleY, write scaleX,
set the VM flag, restore scaleY, then establish the character cursor before
font-style dispatch. The position cursor still ends before the camera calls,
and post-camera newline/advance reads still use typed record fields.

Fresh pinned-C2 final-link: 1,444-byte `DrawAsciiManager`, 351 decoded
instructions, `0x1c` frame. Normalized alignment increased to 246/380 retail
instructions (64.74%; SequenceMatcher ratio 67.305%), up from 244/380
(64.21%; 67.125%). Manager EBX, position cursor ECX, channel ESI, record
style-field cursor EDX, VM EBP. Source SHA:
`bf2edf13562263c2b3dc6ad75f6a0db6576f98f6ad9270f5692a4d4739e06e54`.

`ascii-manager-append-string` and `draw-ascii-overlay` passed again in
isolation, 2/2 in 24 seconds; execution was not requested. This is a measured
alignment gain, not exactness: 192 bytes remain between the 1,444-byte
candidate and 1,636-byte retail owner. No full cold replay. Continue on the same
function, especially the position-cursor/mode register conflict and camera,
glyph, outline, and draw tail.

### 2026-12-07 continued: manager-relative VM position and flags

Promoted direct `AnimationVmView` lvalue accesses for VM position and flags
inside `DrawAsciiManager`, retaining the text view for scale, UV, sprite,
width/height, and color. The compiler now emits manager-relative position
stores at `+0x3f0/+0x3f4` and flag updates at `+0x418`, matching retail's base
register and offsets.

Fresh pinned-C2 final-link: 1,456-byte function, 359 decoded instructions,
`0x1c` frame; 263/380 retail instructions matched (69.21%; SequenceMatcher
ratio 71.177%), up from 246/380 (64.74%; 67.305%). Manager EBX, position cursor
ECX, channel ESI, record style-field cursor EDX, VM EBP. Source SHA:
`684e1af81b0ae447470d12b27f07eb2d0ce003dc85a3ae325a4bacb5d76b3e01`.

The color-base experiment was not promoted: moving color to the manager-relative
`AnimationVmView` access changed C2 register allocation and fell to 163/380
matches. `ascii-manager-append-string` and `draw-ascii-overlay` passed in
isolation, 2/2 in 26 seconds; execution was not requested. This is not
function-level exactness; the candidate remains 180 bytes shorter than retail.
No full cold replay. Continue with the same function, especially camera/glyph
and outline/draw tail.

### 2026-12-07 continued: branch-local glyph UV dispatch

Promoted branch-local sprite UV selection in the glyph-format switch. Cases 0
and 1 set the ASCII sprite directly; cases 2 and 3 set their special-font
sprites in their own branches. The case-2 dot width adjustment remains in the
dot branch. This removes the shared `spriteIndex`/common-call path and gives
C2 a branch layout closer to retail without assembly or padding.

Fresh pinned-C2 final-link: 1,592-byte `DrawAsciiManager`, 378 decoded
instructions, `0x1c` frame. Normalized alignment is 270/380 retail instructions
(71.05%; SequenceMatcher ratio 71.24%), up from 263/380 (69.21%; 71.177%).
Source SHA: `1508e4690798eeef9f0882109387c1c3366c5ced69506c7537535d90edd71446`.
The function is 44 bytes shorter than the 1,636-byte retail owner. The two
focused units (`ascii-manager-append-string`, `draw-ascii-overlay`) passed
again, 2/2 in 24 seconds; execution was not requested. Not exact; no full cold
replay. Continue with the camera transition and outline/draw tail in this same
function.

### 2026-12-07 continued: no channel/position cursor

Promoted the `DrawAsciiManager` variant that removes the independent channel
and position-cursor locals. It compares `record.unknown128` directly against
`mode`, copies `record.position`, and reads `record.scale` directly. It retains
the manager-relative `AnimationVmView` accesses and direct sprite-UV dispatch
per glyph branch.

Fresh pinned-C2: source SHA
`35124f54f20ede3e93fd71a8deb66fe35c6d6b32a03515113cfbd4d6a4886f79`, function
1,592 bytes / 379 instructions versus retail 1,636 bytes / 380 instructions;
274/380 retail instructions aligned (72.11%; SequenceMatcher 72.20%). C2 maps
manager EBX, mode ECX, VM EBP, and a row field cursor EDX with the record base
at EDX-0x11c. The function is close in size but still not exact; next focus is
collapsing that row-field/base split and matching the camera save/restore,
glyph dispatch, and outline/draw tail. Focused exact-unit replay passed
`ascii-manager-append-string` and `draw-ascii-overlay`, 2/2 in 21 seconds;
execution not requested. No full cold replay.

### 2026-12-07 continued: preserve camera helper locals

Preserved explicit `currentCamera` and `device` locals in both inline camera
helpers. This changed the enclosing `DrawAsciiManager` C2 output despite the
small helper source edit. Current full-source SHA:
`5a7ffc51abcba3a713aa638e5a8610c0bfbbdd558103d3635f8ea239ce9d5186`.
Fresh pinned-C2: `DrawAsciiManager` 1,588 bytes / 377 instructions; 278/380
retail instructions aligned (73.16%; SequenceMatcher ratio 73.448%). This is
48 bytes and 3 instructions shorter than retail, but still not exact.
Focused exact-unit replay passed `ascii-manager-append-string` and
`draw-ascii-overlay`, 2/2 in 22 seconds; execution not requested. No full cold
replay. Continue on the same function, especially the row-field/base split and
outline/draw tail.

### 2026-12-08: record/scale-view register lifetime recovery

Promoted a `DrawAsciiManager` source variant using a record pointer plus a
0x1c-byte `AsciiStringScaleView` over the record's scale/camera/font fields.
`cameraMode` is an ordinary `int`; the volatile saved record pointer spans the
camera transition calls. This source-level shape is natural C++ and yields the
best observed C2 match so far.

Pinned-C2 source SHA:
`bb3047718106dd65d892eecd54e8ef5db7afdc1da22e663fab305addf46f1eff`.
The PDB-owned function is 1,712 bytes / 418 instructions versus retail
1,636 bytes / 380 instructions. Alignment is 295/380 retail instructions
(77.63%; SequenceMatcher ratio 73.935%), up from 278/380. C2 assignments are
manager EBX, record ESI, mode ECX, scale view EDX, VM EBP, camera mode EDI,
and character EAX. The `volatile` camera-mode variant regressed to 286/380;
removing the saved record pointer lost the ESI record base. Keep the ordinary
`int` and saved-pointer lifetime together.

Outstanding exactness work: reduce the 38 excess instructions (notably twelve
`SetAnimationSpriteUv` calls versus retail inline UV setup), and match row and
camera-transition setup plus outline/draw tail. Focused replay passed
`ascii-manager-append-string` and `draw-ascii-overlay`, 2/2 in 25 seconds;
execution not requested. No full cold replay.


### 2026-12-08 continued: shared special-font UV binding

Promoted a natural C++ form that selects a special-font sprite in the
font-style switch and shares a single `SetAnimationSpriteUv(vm, sprite)` call
for the non-dot style-2/style-3 path. The style-2 dot keeps its separate sprite
242 call and 4-pixel advance. Styles 0 and 1 keep their inline ASCII UV writes.

Direct retail disassembly resolved the helper question: retail address
`0x00401e40` has the same instruction body as the C2-linked
`SetAnimationSpriteUv` at `0x00401bc0` (selected-sprite store plus four UV-corner
copies). The old hypothesis that retail inlined this operation was wrong; the
mismatch came from duplicated branch-local call sites.

Promoted source SHA:
`663163e5798986b0360559e6b3e9e7ccaa442e909cc0a2d189b3f6f3bfa7a3cf`.
Fresh C2: 1,620 bytes / 393 instructions versus retail 1,636 / 380; 257/380
retail instructions aligned (67.63%; SequenceMatcher 66.4942%). The function
has 14 call instructions, same as retail, with frame `0x1c`. Register map is
manager EBX, record ESI, mode ECX, scale view EDX, VM EBP, camera mode EDI, and
glyph cursor EAX. This is closer in function size and call count than the
previous 1,712-byte / 418-instruction / 24-call candidate, though its raw
instruction-alignment count is lower (257 versus 295). It is not exact; 13
extra instructions and row/camera/glyph control-flow differences remain.

Focused replay passed `ascii-manager-append-string` and `draw-ascii-overlay`,
2/2 in 22 seconds; execution not requested. No full cold replay. Continue
focusing on `DrawAsciiManager`.


### 2026-12-08 continued: row-counter iteration

Promoted an array traversal with an explicit `row` counter and a record pointer
that advances once per row. This matches retail's counter-controlled loop more
closely than comparing against a computed end pointer. The current source SHA
is `de479aca84f5391385a152d7b95e3d6767cd3823f801e025f611802778164635`. Fresh C2: 1,616 bytes / 373 instructions versus retail
1,636 / 380; 274/380 instructions aligned
(72.11%; SequenceMatcher 72.7756%); 14 total calls,
matching retail. The frame is `0x1c`; manager EBX, record base EDX, VM EBP,
camera mode EDI, row counter on stack. The remaining key allocator mismatch
is record base EDX versus retail ESI.

Focused replay passed `ascii-manager-append-string` and `draw-ascii-overlay`,
2/2 in 22 seconds; execution not requested. No full cold replay. Continue on
`DrawAsciiManager` only.

### 2026-12-08 continued: allocator evidence for the Record ESI mismatch

A fresh C2 trace of the adapted `7155fcd` candidate establishes the exact
allocator reason for the retail Record register: `_scaleView$` has priority
152 and is assigned EDX before `_record$` (priority 69), forcing Record to ESI.
`_character$` then receives ECX. The trace records 10 `Spillcosts` calls and
200 priority updates. This is a measured allocator result, not an inference
from assembly appearance.

The current row-counter source has no competing independent scale-view live
range; `_record$` priority is 296 and C2 chooses EDX from zero-cost candidates.
A row-indexed scale-view pointer did not help: C2 materialized it through a
stack slot, kept Record in EDX, and expanded the frame to `0x20`. Cached scale
scalars made the frame `0x30` and the function 1,652 bytes, still with Record
in EDX. These candidates remain ignored experiments, not promoted source.

Keep focus on `DrawAsciiManager`. The next attempt must model a natural
loop-carried value that wins EDX early but does not remain a scale-view pointer
through glyph drawing. Do not mark the function exact until the focused replay
receipt accepts its codegen.

## Active function lock — 2026-12-09

Continue only on `SecondaryActorStateView::ExecuteInstruction` (native `0x00412E30`). The latest source checkpoint restores the native `0x1A6`/`0x1A7` integer-reader ownership and the `0x1B4` unsigned 16-bit count writes; focused VC9/LTCG validation keeps the `0x310` stack frame and matches all 83 direct `ReadSecondaryIntArgument` callsites. The function is not exact yet: the current focused callsite comparison still has one missing `ReadSecondaryFloatArgument` and one missing `ReadSecondaryHostIntegerValue` call. Keep working on this function only; no full cold replay is needed for these local source experiments.

### 2026-12-09 focused continuation

The normal spawn tail still has one missing `ReadSecondaryHostIntegerValue`
call: the native `0x100` and `0x101` index-4 reads are separate, while the
selected-wide candidate shares the block. `this`/`self` aliases, `fallbackWords`,
raw instruction-word addressing, volatile payload loads, and field-pointer
stores did not fix it; retain the natural direct assignment. The missing
`SelectSecondaryHostCamera` anchor is another direct dependency: LTCG removes
it, whereas normal COFF preserves a call but still uses the wrong unresolved
anchor. Continue only on `SecondaryActorStateView::ExecuteInstruction` and
its directly required callees; do not switch the active function.

### 2026-12-09 secondary-camera dependency

The projected-spawn path's native `FUN_00401EA0` dependency is now implemented
as natural C++ `SelectSecondaryHostCamera` with renderer layout assertions for
device `+0x08`, camera base `+0x204`, active camera `+0x54C`, and active index
`+0x550`. This restores the selector and `D3DXVec3Project` call shapes in the
selected-wide dispatcher. Current owner is 16,232 bytes (15,456 code + 776
table), 3,962 instructions, 464 calls, frame `0x310`; it remains 324 bytes
short and is not exact. The helper itself is 52 bytes versus native 62 because
LTCG specializes the only observed constant index 0; `noinline` did not stop
that, and volatile/exported ABI experiments were rejected. Remaining
argument-reader gaps are `ReadSecondaryHostIntegerValue` 10/11 and
`ReadSecondaryFloatArgument` 106/107; `ReadSecondaryIntArgument` is 83/83.
Continue only on `SecondaryActorStateView::ExecuteInstruction`.

### 2026-12-09 speed-tail continuation

The `0x195`/`0x1A6`/`0x1A7` shared speed-tail labels now sit immediately after
`0x195`, matching the native backward-join layout. This moves the candidate's
two `0x195` reader calls into the corresponding owner region, but the second
`0x1B3` `ReadSecondaryFloatArgument` call is still merged with the shared tail.
Volatile C++ variants restore the 107th reader call but expand the frame to
`0x940`-`0x948`; they are not acceptable. Narrow `secondIndex` and alternate
ordinary local/evaluation-order forms did not restore the call. Latest
selected-wide owner: 16,232 bytes (15,456 code + 776 dispatch table), 3,958
instructions, 464 calls, frame `0x310`; readers float 106/107, host integer
10/11, direct integer 83/83. Continue on the same dispatcher only.

### 2026-12-09 difficulty-speed read boundary

Scoped `record`, `secondIndex`, and `firstCount` to cases `0x195`-`0x1AA` and
changed `0x1B3` to evaluate both difficulty-selected speeds into locals before
storing either field. This keeps the two `0x1B3` reads distinct from the shared
speed tail without volatile qualifiers. Selected-wide metrics: 107/107 float
reader calls, frame `0x310`, PDB contribution 16,248 bytes (15,472 code + 776
table), 3,965 instructions, 465 calls. Host integer reader remains 10/11 and
direct integer reader 83/83. Native places two first-speed reads in `0x1A6`
and two in `0x1A7`; candidate currently lays all four in the `0x1A7` region.
Target contribution remains 16,556 bytes, so this is a saved intermediate,
not exact. Keep `ExecuteInstruction` as the only active function.

### 2026-12-09 native 1A6/1A7 branch layout

Rewrote the \`0x1A6\` and \`0x1A7\` 5/3 speed branches as duplicate natural C++
assignments feeding a common speed2 tail. LTCG now places the shared 5/3 blocks
in the \`0x1A6\` region and makes \`0x1A7\` jump backward to them, matching the
native ownership and branch direction. This corrects the previous checkpoint's
four-call-in-1A7 layout. Latest selected-wide owner: 16,232 bytes (15,456 code
+ 776 table), 3,964 instructions, 465 direct calls, frame \`0x310\`; float reads
107/107, host integer reads 10/11, direct integer reads 83/83. Native is 16,556
bytes (15,780 code + 776 table), 4,003 instructions, 467 direct calls. Remaining
gap: 324 code bytes, 39 instructions, two direct calls. The selected-wide
replay still rejects the incomplete PDB contribution. Continue only on
\`SecondaryActorStateView::ExecuteInstruction\`.

### 2026-12-09 normal spawn tail

Changed 0x100/0x101 to duplicate the normal spawn tail in natural C++.
LTCG now folds the duplicate into the earlier 0x100 region, matching native
tail ownership. Reader totals are float 107/107, host integer 11/11, direct
integer 83/83; frame remains 0x310. Latest owner: 16,248 bytes (15,472 code
+ 776 table), 3,967 instructions, 464 direct calls. Native: 16,556 bytes,
4,003 instructions, 465 direct calls. Still mismatched: mirrored 0x104/
0x105 tail placement, 0x1A9/0x1AA integer-read placement, and one call
in 0x1AD/0x1B2. A mirrored-tail duplication trial raised host-integer
reads to 14; it was reverted. Continue only on ExecuteInstruction.

### 2026-12-09 advanced-packet call ownership

The 0x19D/0x1B0 and 0x1AD/0x1B2 advanced packet tails were being
merged by LTCG into the earlier 19D/1B0 region, losing the native 1AD/1B2
creation call site. Moved only the 1AD/1B2 SecondaryHostIntegerDestination
lookup to immediately after CreateSecondaryHostObject. The lookup reads
only the current VM instruction's reference metadata and stack destination;
the object-creation path does not modify that instruction or stack. This
keeps both creation calls distinct and restores the call to the 1AD/1B2 region.
Latest owner: 16,268 bytes (15,492 code + 776 table), 3,972 instructions,
467 calls (465 direct, 2 indirect), frame 0x310. All three reader totals remain
exact: float 107/107, host integer 11/11, direct integer 83/83. Native owner is
16,556 bytes (15,780 code + 776 table), 4,003 instructions, 467 calls. Gap:
288 code bytes and 31 instructions. Exact replay still rejects the contribution.
Keep the active focus on ExecuteInstruction only.

### 2026-12-09 mirrored spawn tail ownership

Reordered the mirrored spawn case groups to put 0x105 before 0x104, retaining
the corresponding 0x10C/0x105 and 0x10B/0x104 fallthrough pairs. Both now use
the same payload-pointer expression and join the mirrored tail in 0x104.
LTCG places the three integer reads, SpawnParameters and CreateSecondaryHostActor
in 0x104; 0x105 has only memset and two real reads before its forward join.
This restores native per-case call ownership without duplicated calls.
Latest owner: 16,280 bytes (15,504 code + 776 table), 3,976 instructions,
467 calls (465 direct, 2 indirect), frame 0x310. Reader totals remain
107/107 float, 11/11 host integer and 83/83 direct integer. Native: 16,556
bytes, 4,003 instructions, 467 calls. Remaining gap: 276 code bytes and 27
instructions. Continue only on ExecuteInstruction.

### 2026-12-09 animation position and angle tail

Replaced the 0x111 call to the unresolved OffsetSecondaryHostPosition anchor
with the actual RuntimeGameScreenPosition implementation (x+32+192, y+16,
preserved z), and removed the stale declaration. Duplicated the natural angle
publication assignments in 0x111 and 0x115; LTCG now places the shared float
reader in the 0x115 region and 0x111 joins it, matching native call ownership.
The 0x111/0x115 per-case call distributions now match. Latest owner: 16,296
bytes (15,520 code + 776 table), 3,979 instructions, 467 calls (465 direct,
2 indirect), frame 0x310. Reader totals remain 107/107, 11/11 and 83/83.
Only remaining per-case call-distribution mismatch is 0x1A9/0x1AA. Native:
16,556 bytes, 4,003 instructions; gap 260 code bytes and 24 instructions.
Continue only on ExecuteInstruction.

### 2026-12-09 1A9/1AA shared threshold placement

Kept both count cases in the same enclosing C++ switch scope, with source
order 1AA then 1A9. The 1AA final difficulty bands jump to the 1A9 -512
threshold test; the 1A9 low (arguments 1/2) and lower (3/4) tails are shared
with the three upper 1AA bands (9/10, 7/8, 5/6). Per-case call distribution
now matches native exactly: seven ReadSecondaryHostInteger calls in 1A9 and
four in 1AA. No duplicate reads or artificial call sites.

Selected-wide owner: 16,280 bytes (15,504 code + 776 dispatch table), 3,975
instructions, 467 calls (465 direct, 2 indirect), frame 0x310. Native:
16,556 bytes (15,780 code + 776 table), 4,003 instructions. Remaining gap:
276 code bytes and 28 instructions. Local blocks are 1AA 123 bytes/30
instructions versus native 118/27 (+5 bytes, +3 instructions), and 1A9
171/37 versus 165/35 (+6 bytes, +2 instructions). Candidate entry order is
1AA then 1A9; native entry order is 1A9 then 1AA. The selected exact-unit
replay still rejects the incomplete PDB contribution. Continue only on
SecondaryActorStateView::ExecuteInstruction.

### Count join correctness

Do not merge the threshold comparisons themselves. Native 1AA compares
against -600 and jumps to the conditional branch at 0x415764, skipping
1A9's -512 comparison. The same lexical switch scope is retained, but each
case now selects the shared low or middle argument block using its own
threshold. This corrects the regression introduced by the previous shared
threshold experiment. Call placement alone is not a sufficient criterion.

### Native vector tween timer dependency

Both vector tween groups 119/11B and 131/132 call native 0x405C60
(at 0x413C7A and 0x413E07). Use the existing
ResetAnimationVectorTweenTime declaration and implementation instead of the
unresolved ResetSecondaryHostVectorTimer anchor. The selected cold link
now resolves the real support function. The corrected count thresholds
remain distinct. The current complete dispatcher is 16,284 bytes
(15,508 code + 776 table), 3,976 instructions, 465 direct plus two indirect
calls and frame 0x310. Strict replay still fails the extent check, with
272 bytes remaining. The 1A9/1AA physical call distribution remains
five/six versus native seven/four; keep the correct semantics.

### Native clear-object lookup dependency

All eight dispatcher calls previously named FindSecondaryHostObject
actually target the already verified FindSecondaryClearObjectByIdentity
at 0x4108D0. The shared identity field is at 0x6C in both physical views.
Use the real fastcall function with a view cast, and include its existing
normal-COFF source only in the selected dispatcher link context. No
change to the lookup implementation or its exact unit. Both native and
candidate have eight lookup calls, now with ECX identity setup rather than
a stack argument to a diagnostic anchor. Selected cold replay gives
16,292 bytes (15,516 code + 776 table), 3,976 instructions, 465 direct
plus two indirect calls, frame 0x310. Strict extent check still fails
by 264 bytes. The count branch thresholds remain correct. Continue on
the same dispatcher only; remaining issues include count tail placement,
motion/tween staging, ABI and unresolved real dependencies.

### Dialogue wait uses the real delay reader

Opcode 153 calls native 0x410720 at 0x415B09, after the dialogue null
check. The existing ReadSecondaryHostDialogueDelay implementation is
already strict-exact in its normal-COFF unit and is now present in the
dispatcher context. Replace the unresolved SecondaryHostDialogueStatus
anchor with that function. Keep the blocking return when the delay is
zero. Selected cold build is still 16,292 bytes with 467 calls and
frame 0x310; the strict dispatcher extent check remains open.

### Motion recomposition dependency

The dispatcher calls 0x459670 five times. Unlike ComposeSecondaryMotion at
0x459590, this routine does not advance Cartesian position by velocity:
it recalculates the position only in polar/elliptical mode, then quantizes
the position unconditionally. Added the natural C++ implementation in
SecondaryHostMotion.cpp and linked the existing motion math support for
the selected dispatcher context. VC9 emits a 181-byte helper and all five
caller sites pass its motion receiver in EBX, as in native. The helper
itself is not verified exact (the polar-vector leaf remains unresolved
and the stack temporary order differs). The real private ABI changes
the dispatcher frame to 0x318; selected owner is 16,280 bytes, 3,969
instructions and 467 calls. Restore the native 0x310 frame through real
local lifetimes, not by removing the newly resolved dependency.

### Resolve motion and angle helper anchors

Restore the native 0x4198C0 vector preset copy as an ordinary assignment
from the mutable global, without replacing the global with a constant.
The linked helper is 27 bytes with an EAX receiver; its load/store order
is still different from native. Include the existing random-angle,
atan2 and magnitude implementations in this selected link context.
The corresponding callable anchors disappear, although the shared
mutable preset and polar-vector member still need real definitions.
The cold owner becomes 16,372 bytes (15,596 code + 776 table), 3,998
instructions, frame 0x310. With the real dependencies present the compiler
duplicates a host-integer read and actor creation at 101 and a float read
at 111, yielding 470 calls rather than native 467. Retain the actual
dependencies and recover the original shared tails in the caller.

### Vector target staging

Native 119/11B and 131/132 resolve the missing-value Y fallback before
X, then stage the three-component target for assignment. Preserve both
ordered comparisons and use separately evaluated targetX/targetY locals.
Native 19E reads argument 2, then argument 1, builds a vector with z=0,
and assigns that complete vector to the selected object. The new source
matches that staging instead of storing x immediately. The 131/132
case interval now matches the native 397 bytes and 107 instructions;
19E matches 112 bytes and 29 instructions. The final tween assignment
instruction shapes match but stack slots/registers still differ.
Current selected owner is 16,428 bytes (15,652 code + 776 table),
4,011 instructions, frame 0x310 and 470 calls. The 128-byte extent gap
does not imply 128 differing bytes. The 101 and 111 duplicate tails
and the 1A9/1AA count layout still need correction.

The shared-tail retry with one normalPayload local and explicit normal-spawn
and angle publication joins is rejected. It restored the 107 float-reader
calls but reduced the host-integer reader total to nine instead of eleven.
The selected owner fell to 16,300 bytes with 465 calls. Its source and
measurements are preserved in the ignored dispatcher-resume experiment
directory. Keep the staged vector target source and real dependencies.

### World-vector and pattern-field staging

At 118/11A, native forms the summed position in three float temporaries
before assigning the world vector. Replaced the direct component helper
with a local CameraVector and assignment. The case interval now has the
native 181 bytes and 52 instructions, rather than 157/46. At 199, native
recomputes the record/slot address for value4 after reading argument 3,
then returns to the existing pattern pointer for the remaining fields.
Expressed that same field assignment with the original index and slot.
The interval becomes 169 bytes and 44 instructions (native 181/44).
Both retain the original reads and stores. The selected owner now has
16,492 bytes, 4,027 instructions, 470 calls and frame 0x310; the extent
check still fails by 64 bytes. Register allocation, store scheduling and
other case layout differences remain, so extent proximity is not exactness.

### Animation angle tail with real screen-position dependency

The 111 branch already names RuntimeGameScreenPosition, but the previous
selected link still resolved that name to a diagnostic anchor. Include the
existing RuntimeGameHelpers.cpp implementation in this dispatcher context.
The two 111 position paths explicitly join the common 115 angle publication
tail. Float-reader count is again 107/107; the compiler still places the
shared reader in the 111 region rather than 115. The current owner has
16,460 bytes, 4,021 instructions, 469 calls and frame 0x310. The ordinary
spawn raw-fifth-value join trial was discarded: it merged the third and
fourth reads too, reducing host integer reader sites to nine. Keep that
failed trial in .analysis/gpt-web-20261209-dispatcher-case-staging.
Continue only with the dispatcher; no strict exact result yet.

### Pair-tween staging and timer binding

For 121/123, native resolves the angular target before its initial vector,
then resolves radial velocity before radius, followed by the radial target
and initial vector. The source now follows that order. Include the existing
SecondaryPairAccess.cpp in the selected dispatcher link, so the seven
ResetSecondaryPairTimer calls target a real 52-byte LTCG owner rather than
the diagnostic anchor. The original exact timer unit is unchanged.

The current cold candidate has the native total extent, 16,556 bytes,
and both native dispatch-data offsets (table +0x3DA4, selector +0x3FC0).
The executable portion is 15,780 bytes in each, but candidate instruction
count is 4,036 versus 4,003 and calls 469 versus 467. The 121/123 interval
is 515 bytes versus 509; 12D/12F is 783 versus 790. Full code/table identity
is not established. Strict comparison now passes the extent requirement
but rejects incomplete linked decoding of the mixed code/table contribution.
Do not weaken the comparator or claim exactness from equal size; finish
the actual code and exhaustive field matching. Remaining source priorities
are normal-spawn tail sharing, physical placement of the shared angle/count
tails, private reader ABI, and the unresolved callable dependencies.

### Positioned animation factory dependencies

Use the existing SecondaryEmitterPositioned.cpp and AnimationVmPositioned.cpp
in the selected dispatcher link context. The 107/110/111 call sites now
resolve the actual three positioned/offset factory implementations rather
than diagnostic anchors. Native and candidate call counts for these three
functions remain equal (two, two, one). No callee implementation was changed.
The resulting dispatcher contribution is 16,544 bytes with 4,030 instructions,
469 calls and frame 0x308. The previous equal-size checkpoint was not exact;
the real dependencies take precedence over preserving that coincidental
length. The strict extent check remains open.

### Animation tree visibility uses existing owners

The 103/106/10D/112 animation replacement tails and 142 visibility
loop use 0x456650, the existing HideMenuAnimationTree; 143 uses 0x456610,
ShowPauseMenuAnimationTree. Both are previously exact owners. Replace the
unresolved host flag helpers in this dispatcher with the real const
AnimationVmId reference functions, retaining the existing four-byte
ID storage and all null/flag/slot checks. Link their existing source
only in the selected dispatcher context. The original exact callee
contexts remain unchanged. Current owner: 16,544 bytes, 4,029 instructions,
469 calls, frame 0x308; strict extent comparison remains open.

### Shared switch-entry lifetimes

The mirrored 105 branch previously jumped into the 104 block past its
separate payload initialization. Both predecessors now initialize one
common payload pointer before the shared tail. Also end the 115 slot
local's lifetime before the angle publication label, so 111 can enter
that label without crossing its initialization. These are source lifetime
corrections, not claims of byte equality. Selected cold replay gives
16,544 bytes, 4,028 instructions, 469 calls and frame 0x308; strict extent
check remains open. The 1A9-before-1AA order trial was rejected (three/eight
calls instead of native seven/four); both distinct thresholds remain.

### Mutable vector preset copies

Use the same natural memcpy-style copy already used in animation tween
initialization for the host vector preset. VC9 now emits independent
three-word loads for both destination vectors rather than reusing the
first loaded preset. Native 119/11B and candidate both have 315 bytes,
87 instructions and five calls. The reset case 133 grows from 177 to
194 bytes (native 201) with the two independent copies; separate flag
masks and receiver allocation remain different. The cold owner is
16,576 bytes, 4,033 instructions, 469 calls, frame 0x308. Do not select
the scalar-assignment trial merely because it has equal total extent.
The separate reader index-first ABI experiment left the EAX/ECX assignment
unchanged and was discarded. Local experiments are in
.analysis/gpt-web-20261209-tail-layout; only the selected cold replay
is canonical.

### Ellipse target and initial snapshots

In 12D/12F the native evaluates each Y fallback, then X fallback,
stages its target vector and only then samples its initial vector.
Use separate target locals and construct the target before the initial
snapshot for all three pairs, as in 121/123. The x87 instruction sequence
between the sixth float reader and the duration reader now matches native
in opcode, memory operand width and x87 register operands. Stack slots
and general-register scheduling remain different. The case interval is
799 bytes/219 instructions versus native 790/216; the full selected
candidate is 16,592 bytes, 4,041 instructions, 469 calls, frame 0x308.
Do not retain the previous equivalent-width source merely because its
total size was closer. Keep this native evaluation sequence; next address
private argument ABI, shared tails and stack allocation. Strict exact
replay still fails the complete contribution size check.

### Normal spawn tail recovery

Use a per-case argument slice in 101, preserve its first four reads and
store the fifth raw value before jumping to the shared 100 decode/create
tail. Put 101's lexical group first. The selected cold result now has
the native per-case call ownership: 100 has eleven calls and 101 five,
with respective intervals 389/99 and 129/38 (native 392/99 and 133/38).
This is a semantic shared tail, with both inputs initialized before
entering it. Physical entry order is still reversed from native.
The complete owner is 16,540 bytes (15,764 code plus 776 tables),
4,032 instructions, 465 direct plus two indirect calls. All three
reader totals are restored (11/11 host integer-value, 107/107 float,
83/83 direct integer). Frame remains 0x308 rather than 0x310.
The extent check fails by 16 bytes; that does not measure full byte
differences. Keep the real animation dependencies and distinct count
thresholds. The extra real bullet-spawn caller did not recover the actor
factory EBX/RET4 ABI and was removed from this context.
