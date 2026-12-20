# CrashEdit-VC milestones

> Animation status: the tested Complex-to-Normal conversion and edited Crash ear geometry have survived VC save, CE-RE round-trip, and original-game playback. Direct editing in the original Complex representation and broader resource compatibility remain open. Read [ANIMATION_FORMAT_RESEARCH.md](ANIMATION_FORMAT_RESEARCH.md) and [MODEL_EDITOR_ROADMAP.md](MODEL_EDITOR_ROADMAP.md) before changing frame decoding, conversion, or chunk handling.

This file is the concise project-history index of verified milestones. It records implemented checkpoints and user-confirmed outcomes separately from pending work. A milestone is not a claim that every file variant or workflow is complete.

## Independent development and licensing boundary

**Hard project constraint — preserve CrashEdit-VC's MIT license.** CrashEdit-VC must remain an independently implemented MIT-licensed project. The following repositories are deliberately excluded as sources of code, implementation, dependencies, design templates, feature checklists, or implementation inspiration:

- **Airumu / Blender_CrashXform** — GPL-3.0. This exclusion applies to Model/Animation Editor work. Do not inspect or restudy this project, use its video or repository as a design reference, port or adapt its code, reproduce its implementation, or incorporate its dependencies, assets, or generated output.
- **ManDude / GOOC** — its licensing has not been established as compatible with CrashEdit-VC's MIT distribution. This exclusion applies to GOOL research. Do not inspect it for GOOL decompilation guidance, copy or adapt its source, compiler/decompiler logic, tools, dependencies, assets, generated output, or implementation patterns.

These are deliberate exclusions, not tasks to revisit. Do not add features to CrashEdit-VC merely to match either project, and do not use either repository as a roadmap or comparison checklist. Build features from CrashEdit-VC's own code and accomplishments, independent analysis of Crash 2 data and runtime behavior, primary technical evidence that can be used consistently with the MIT goal, and our own regression fixtures and tests.

When planning or implementing a feature, check this boundary first. If a proposed approach depends on either excluded project, stop and design an independent approach instead. Do not assume that public availability grants permission to reuse code or other copyrighted implementation material.


## Native C++ application foundation

- Established the native C++20/CMake application with Dear ImGui docking, GLFW and OpenGL, plus Windows/Linux/macOS CI.
- Built the workspace around resource hierarchy navigation, a persistent 3D zone viewport, bottom-docked tools, search, console/diagnostics, NSF open/drag-and-drop, and GOOL inspection.
- Added application preferences in `cevc.ini` rather than beside opened NSF files in `imgui.ini`.
- Added paired NSF/NSD save staging and recovery, with optional independent backups.
- Added native NSF parsing, entry navigation, and preservation-oriented raw resource handling.

These are foundational implementation milestones; broad retail archive and game validation remains a separate acceptance requirement.

## NSD editing and zone workflow

- Implemented native inspection and editing for ProtoNSD, OldNSD, standard Crash 2 NSD, and Crash 3 NSD layouts, retaining opaque/prelude/compression data where supported.
- Added spawn-point editing: add/delete/reorder/copy/paste, EID and coordinate changes, camera values, GOOL map inspection/editing, and Get Spawn from selected object/checkpoint data.
- Added staged paired NSF/NSD save behavior and recovery if replacing one output fails.
- Recorded the examined Crash 2 `00_eZ` spawn/checkpoint comparison as a sample-specific regression, not a universal coordinate rule.

**Still pending:** broad real-level round trips and original-game validation across NSD variants.

## Scenery renderer and viewport

- Added GPU scenery rendering with textured Crash 2 scenery, transparency, and a software fallback.
- Traced scenery texture entities to connect decoded texture pages to actual polygon rendering; texture-page matching alone was insufficient.
- Added depth-buffer controls and corrected overlay/object occlusion behavior when depth testing is enabled.
- Corrected skybox scale against the original viewer for the examined zone and added neighboring-zone rendering.
- Added viewport camera/renderer/diagnostic controls.

Renderer parity in a viewer is not proof of game-runtime behavior; retain representative scenery regression files.

## GOOL and native instruction research

- Implemented native GOOL entry/header, instruction, data-pool, state-map/state-descriptor, and Crash 2 frame-group parsing with bounded diagnostics and raw-data retention.
- Audited Crash 2 opcode operand formats against the original CrashEdit source, including writable destination references, special source-reference encodings, unresolved references, and version-scoped opcode assignments.
- Added native MIPS decoding for common R3000A instructions and documented the parser's exact GOOL/MIPS mode-return raw-word convention.
- Implemented project-authored COP2/GTE disassembly: structural command/transfer/branch/load-store decoding plus verified effects for a supported command subset; unknown and reserved forms remain explicitly unanalyzed.
- Inspected real GOOL samples `DispC` and `WillC`, confirming their item layouts and frame-group records consume the sample data exactly.

The longer opcode audit and corrections live in [gool-crash2-instruction-audit.md](gool-crash2-instruction-audit.md) and [RESEARCH_NOTES.md](RESEARCH_NOTES.md). Read the source-correction note before changing the MIPS mode-return sentinel.

## Animation vertex inspection milestone — 2026-11-09

**User-confirmed:** interactive vertex inspection works in the 3D Animation Editor.

- Toggle vertex markers from viewport settings or V.
- Hover/select individual vertices; selected vertex coordinates appear in the Animation Frame Editor.
- Marker rendering respects depth/object position and works in wireframe independently of Collision Viewer.
- Corrected marker rendering state so animation blend state does not make markers black.

This milestone is inspection/selection only; it did not yet establish safe temporal vertex serialization.

## Model format research and structural Model Editor

- Re-audited the authoritative reference against CrashEdit-RE, `airumu/CrashEdit` branch `t/net9` (not the deprecated cbhacks source).
- Confirmed Model topology/material data is separate from pose-specific Animation frame data; the Model contains polygon commands, colors, texture descriptors, TPAG references, extended textures, and optional compressed-position records.
- Implemented the structural Model Editor pages: General, Polygons, Colors, Textures, Extended Textures, and conditional Positions.
- Added raw polygon command inspection alongside reconstructed triangles; retained the stateful command-stream interpretation rather than treating each word as a conventional index.
- Added native Model decoding and regression comparisons for real `El1eG` and `Cr10G` samples.

Do not add a Model Vertices page: visible pose vertices are reconstructed from Animation frames. See [MODEL_EDITOR_ROADMAP.md](MODEL_EDITOR_ROADMAP.md) for the integrated Model/Animation design and remaining serializer work.

## Face selection, material editing, and Face Texture Selector

- Added stable reconstructed-triangle/rendered-face mapping, depth-aware hover and click selection, and selected-face identity/reference display.
- Added face-level color editing, per-corner color references, texture assignment, and texture-descriptor editing with bounded validation.
- Added in-viewport Face Texture Selector for moving a face's existing UV mapping across the atlas while preserving its relative UV shape.
- Fixed selector image/hit-test fitting and the UV4 constraint that incorrectly restricted placement of the visible UV1–UV3 triangle.
- Commits: [2d4b731](https://github.com/leorelic/CrashEdit-VC/commit/2d4b731), [7043352](https://github.com/leorelic/CrashEdit-VC/commit/7043352), [1e6a172](https://github.com/leorelic/CrashEdit-VC/commit/1e6a172).
- **User-confirmed 2026-11-12:** TNT Box atlas selection/placement works. This validation is specific to that tested model/descriptor path.

## First in-game NSF texture mod — 2026-11-12

**User-confirmed end-to-end:** edited TNT Box face texture in CrashEdit-VC, saved the NSF, reopened it successfully in CrashEdit-RE, then tested it in Crash 2; the supplied screenshot showed the edited textures rendering in-game.

Verified chain: VC edit → NSF save → RE reopen → original game.

This proves the tested fixed-size texture-descriptor edit/save path, not universal model/color-mode compatibility or variable-size Model serialization.

## NSF chunk expansion for Animation Append/Insert — 2026-11-12

- Confirmed type-0 NSF chunks have a 64 KiB buffer and entry-offset table with a terminal used-data offset.
- Added capacity preflight, user confirmation, complete raw-entry relocation to a new type-0 chunk, source chunk table rebuild, validation before commit, selection/resource refresh, and retry of the requested append/insert.
- Added synthetic overflow, preservation, append, and save/reload regression coverage.
- Implementation checkpoint: [c200773](https://github.com/leorelic/CrashEdit-VC/commit/c200773d4354096dcd84805b8868d1b0f8f8bb15).
- **User-confirmed:** frame-growth relocation workflow worked as intended; CI passed Windows, Ubuntu, and macOS in [workflow 43152396834](https://github.com/leorelic/CrashEdit-VC/actions/runs/43152396834).

This is a genuine archive-capacity feature for Append/Insert. It is not a remedy for animation coordinate/encoding limits; do not conflate the two issues.

## TNT Box animation / GOOL relationship research — paused

- Preserved original, unmodified `BT10V` as the correct one-frame Animation relationship sample for `BT10G` and BoxSC.
- Examined BoxSC state descriptors and instruction references, but the `ANIM`/`ANIF` runtime semantics are not yet sufficient to infer a complete state machine.
- Decision: pause the temporary state-machine viewer; resume when GOOL decompilation/readable script work can explain the execution semantics. Keep existing GOOL inspector and State Descriptions unchanged.

## Animation/Model editor sprint — 2026-11-19

### Vertex selection and camera input
- Added click replace, Shift-add, Ctrl-remove, and drag-box selection; improved hover picking/depth tie-break and selected/hovered markers.
- Separated camera input from selection: middle-drag orbit, right-drag pan, wheel zoom; gated camera controls while selection/transform/collision interactions own the pointer.
- Dense-model usability and X-ray selection remain pending user validation.

### Bone Rig sidecar and per-frame rest poses
- Added editor-only Bone Rig sidecar data with vertex membership, pivots, per-frame rotation, rest positions, and frame offsets.
- Sidecar v2 persists per-frame rest data while v1 remains readable; load validation rejects invalid frame keys, non-finite values, duplicate assignments, invalid parents, and hierarchy cycles.
- Rotation recalculates from cached rest poses rather than repeatedly rotating quantized positions. Move/Scale and membership/pivot edits invalidate affected rest caches.
- Parent links remain metadata only; child transforms do not yet propagate through a hierarchy.

### Transform and archive regression
- Added numerical pivot editing/recentering and optional bone-pivot Move/Scale.
- Transform operations reject out-of-range or unrepresentable results rather than silently clamping; retain the last valid pose.
- Added synthetic tests for atomic rejection, rebasing, compressed multi-vertex edits, collision-byte preservation, and save/reload.

### Real Crash 2 Model/Animation parity
- Compared all 64 `El1eG` and 574 `Cr10G` reconstructed triangles against CrashEdit-RE, including vertex indices, corner colors, texture refs/flags, and triangle type/subtype.
- Confirmed sample frame counts and Model links: `El1eV` 7 frames × 38 vertices; `Cr10V` 11 frames × 309 vertices.
- Native sample harness checks golden hashes and entry save/reload preservation for these private samples. This is entry-level compatibility evidence, not full archive/game validation.
- Reference/sample workflow: [private sample workflow 44416679912](https://github.com/leorelic/CrashEdit-VC-Game-Samples/actions/runs/44416679912).

## Animation vertex save reliability — 2026-11-23

**Checkpoint:** [4b6592852d761d742358313b0250add7112e411e](https://github.com/leorelic/CrashEdit-VC/commit/4b6592852d761d742358313b0250add7112e411e).

- Fixed uncompressed Animation frame saving by preserving the complete desired pose between component writes and verifying final decoded coordinates.
- Added a synthetic multi-vertex/multi-axis save and reload regression.
- **User-confirmed in-game:** Crash's `Cr10V` ear-vertex edits and `BT10V` edits persist when representable by the frame encoding.
- Known limitation: `Cr10V` edits can still be rejected outside the frame encoder's representable range even if they appear within the viewer boundary.
- Earlier reference [bf646ab](https://github.com/leorelic/CrashEdit-VC/commit/bf646ab4c18cc7a4a9111cd556774816b62c4bbd) is superseded for ongoing work by the November 23 checkpoint.

## Animation preview/save recovery checkpoint — 2026-11-26

**Checkpoint:** [ff5359af45779fcd29b3827a563215b433cef1ac](https://github.com/leorelic/CrashEdit-VC/commit/ff5359af45779fcd29b3827a563215b433cef1ac).

- User reports the animation preview looks correct again and saving works.
- This is a stable recovery/reference checkpoint, **not a fix for the original vertex-transform limitation**.
- Native regression and private real-sample checks passed for representative `Cr10G/Cr10V` and `El1eG/El1eV`; automated checks are not user in-game validation.

## Complex-frame editing limitation and validated conversion route

Direct editing of the original Complex (compressed ModelPosition) representation remains a separate unresolved capability. Do not confuse this with NSF chunk capacity or the known-good preview mapping.

**Validated workaround — user-confirmed 2026-11-27:** convert the Complex Model and linked Animations to Normal, edit the larger Crash ear position, save through CrashEdit-VC, save/reopen through CrashEdit-RE (CE-RE), and test the edited result in Crash 2. The user confirmed the edited geometry works in-game. See [90f4a99](https://github.com/leorelic/CrashEdit-VC/commit/90f4a995e4f399cdd71a7d951ed27171ef6b9357).

This validates the tested resource set and edit only. It does not establish unrestricted coordinate ranges, universal Model/Animation compatibility, direct Complex-frame editing, or a complete multi-frame custom-animation workflow. Preserve the [ff5359a preview mapping](https://github.com/leorelic/CrashEdit-VC/commit/ff5359af45779fcd29b3827a563215b433cef1ac). Detailed source findings, conversion constraints, and regression requirements remain in [ANIMATION_FORMAT_RESEARCH.md](ANIMATION_FORMAT_RESEARCH.md) and [RESEARCH_NOTES.md](RESEARCH_NOTES.md).

## Animation preview recovery — user-confirmed 2026-11-27

- **Known-good preview contract:** `decodeAnimationVertices()` matches `ff5359a`; compressed ModelPosition `i` is assigned to `frame.vertices[i]`. Renderer Model triangle indices continue to use `triangleIndex + specialVertexCount` in all relevant render/picking/overlay paths.
- User tested the recovery build and confirmed Cr10V renders correctly again.
- The shifted decoder mapping and removed renderer offset caused the repeated corrupted-preview builds. Do not reintroduce either change.
- This is a renderer/preview recovery only. Direct editing of the original Complex representation remains unresolved; the tested Complex-to-Normal conversion and edited-geometry workflow are separately validated in the later milestone below. Preserve this preview mapping.
- Reference baseline: [`ff5359a`](https://github.com/leorelic/CrashEdit-VC/commit/ff5359af45779fcd29b3827a563215b433cef1ac). Current research is in [RESEARCH_NOTES.md](RESEARCH_NOTES.md) and [ANIMATION_FORMAT_RESEARCH.md](ANIMATION_FORMAT_RESEARCH.md).


## Animation format identification — Normal / Complex — 2026-11-27

**Checkpoint:** [e4aa8e5](https://github.com/leorelic/CrashEdit-VC/commit/e4aa8e57107e88467b3b05b9a36aa7dce975dfbc) — *Document animation format labels*.

**User-confirmed:** the 3D Animation Editor now displays the format classification beside the selected Model information, and the user verified the label in the running build.

- **Normal** identifies an Animation frame whose linked Model is uncompressed (`NsfModel::compressed == false`). User-tested reference: `BT10V` linked to `BT10G`.
- **Complex** identifies an Animation frame whose linked Model uses compressed ModelPosition records (`NsfModel::compressed == true`). User-tested reference: `Cr10V` linked to `Cr10G`.
- **Unknown** is displayed when the linked Model cannot be resolved; the UI does not guess.
- Classification follows the currently displayed frame's Model reference, using the existing Crash 2 `modelEid` / Crash 3 `linkedModelEid` resolution path.
- `specialVertexCount` and special vertices are independent frame-layout concepts; they do not determine Normal versus Complex.
- The label is informational only. It does not alter decoding, rendering, editing, or serialization.

The user supplied screenshots confirming `BT10V` displays **Normal** and `Cr10V` displays **Complex**. Preserve these as representative UI/regression references when changing animation identification. This milestone establishes clear editor terminology and identification; it does **not** claim that Complex animation vertex editing or unrestricted coordinate serialization is solved. The Cr10V preview recovery contract and the outstanding Complex edit/save investigation remain as documented above.


## Complex-to-Normal Model/Animation conversion with packed NSF relocation — 2026-11-27

**User-confirmed:** a Complex Model and its linked Animations convert successfully to Normal resources in the editor. The initial working checkpoint was [b846498](https://github.com/leorelic/CrashEdit-VC/commit/b846498a65bdf47ba4c95675a163f43655c3f5ac); follow-up work corrected destination chunk packing before accepting this as the capacity-aware milestone.

- Batch conversion now packs overflowed Animations into conversion-created type-0 chunks, calculating capacity from the complete converted entry size, growing offset table, prefix padding, and existing destination entries. It starts another chunk only when the next converted entry cannot fit.
- Relocation returns the actual destination entry index; conversion no longer assumes each destination chunk contains only one Animation.
- The selected type-0 chunk Properties panel displays **Remaining space** from the terminal used-data offset.
- Regression uses a one-frame Animation and a 20-frame Animation: both overflow their source chunk, both are packed into one new chunk, retain distinct EIDs, and survive archive Save/reopen. The original chunk retains its unrelated filler entry.
- Implementation checkpoint: [9673820](https://github.com/leorelic/CrashEdit-VC/commit/9673820bfa2104dd44596a1511eea187d459efa9).
- **CI verified:** the two-animation capacity/packing/save-reopen regression passed on Ubuntu and macOS in [workflow 46052914125](https://github.com/leorelic/CrashEdit-VC/actions/runs/46052914125). Windows was still building when this milestone note was written; do not claim Windows validation until its job completes.

**Major milestone — user-confirmed 2026-11-27:** the user saved the converted archive through CrashEdit-RE (CE-RE), then tested that saved file in Crash 2 and reported that it worked correctly in-game. This confirms the tested converted Model and linked Animations survive conversion, packed chunk relocation, archive save/round-trip, and actual game loading/playback. The milestone is [90f4a99](https://github.com/leorelic/CrashEdit-VC/commit/90f4a995e4f399cdd71a7d951ed27171ef6b9357).

Scope is the tested resource set; continue validating other models/animation layouts and Zone load-list edge cases separately. Detailed evidence and limits are recorded in [RESEARCH_NOTES.md](RESEARCH_NOTES.md).


## Edited larger Crash ear position confirmed in-game — 2026-11-27

**Major milestone — user-confirmed end-to-end success:** the larger Crash ear position made possible by Complex-to-Normal conversion has now been tested in the original game and works.

The validated pipeline is:
1. Convert the Complex Model and linked Animations to Normal.
2. Move Crash's ear to a substantially larger position previously unavailable in the Complex representation.
3. Save the edited model in CrashEdit-VC.
4. Save/reopen through CrashEdit-RE (CE-RE).
5. Load the edited result in Crash 2 and confirm the larger ear position works in-game.

This upgrades the preceding conversion milestone from “converted resources play in-game” to “actual edited geometry survives the full save/round-trip/game pipeline.” It is a major step toward fully custom animations because it validates a practical route for editing geometry beyond the former Complex coordinate/edit limitation.

**Not yet claimed:** a complete custom-animation workflow. Multi-frame pose authoring, reliable serialization of all frame edits, reference/chunk/Zone constraints, and full custom-animation playback still need their own validation. Exact coordinate limits and broad resource coverage also remain unmeasured. See [RESEARCH_NOTES.md](RESEARCH_NOTES.md) for the detailed evidence and scope.


## Bone viewport controls and selection cleanup — 2026-11-28

**Implementation checkpoint — CI and in-app validation pending:** the Bone mode controls now use the viewport bone toggle / `B` shortcut to enable or disable the bone layer; disabling Bone mode hides fitted bodies and joint overlays. Bone mode exposes Free Move, Axis Move, Scale, and Rotate controls. Selected bones can be multi-selected (Shift-add, Ctrl-remove), highlighted, and transformed as a combined assigned-vertex group; Free Move can drag a selected bone body. The Animation boundary-check status is displayed in the 3D Animation Editor header rather than over the rendered scene.

- Source checkpoints: [4301e77](https://github.com/leorelic/CrashEdit-VC/commit/4301e77c5f24df23a2d5ce9e091d6fa0e325846f), [d89f242](https://github.com/leorelic/CrashEdit-VC/commit/d89f242d6fafb45d1164607741b09e5b5e15f927), [949a7cb](https://github.com/leorelic/CrashEdit-VC/commit/949a7cb15719f80053b75e1e1fa360916d25c761), and [402caa4](https://github.com/leorelic/CrashEdit-VC/commit/402caa44554e834656fe0a25c09eefbdb25e600f), with modifier-click selection corrected in [89cd362](https://github.com/leorelic/CrashEdit-VC/commit/89cd362903cb3e7baecf305e2b76437c5b5a073b).
- This remains an editor-side vertex-group rig, not a game skeleton. Parent/child transform propagation and persistent independently authored head/tail joints remain deferred.
- Do not promote this to a user-confirmed major milestone until the new build passes CI and the user verifies Bone mode, multi-selection transforms, and the relocated boundary status in the running application.


## Bone selection and endpoint editing correction — 2026-11-28

User clarified the intended interaction: Bone mode locks ordinary left-drag camera orbit just like vertex editing. Clicking bones adds them to the current selection; Ctrl-click removes; Shift+left-drag is reserved for camera orbit and must not change selection. The viewport now follows additive click / Ctrl-remove and ignores Shift-click for selection.

Clicking either fitted bone endpoint selects the vertices in that end region (rather than the entire assigned region), so the endpoint can be moved with the existing transform gizmos as a joint-like edit. This is an initial vertex-group endpoint manipulation, not a persistent independent joint coordinate system: endpoint position is still derived from the fitted assigned vertices and may refit as the mesh changes. Validate endpoint behavior and multi-selection in-app before calling it final.


### Bone viewport gizmo visibility and toolbar placement (2026-11-28)
- Bone-mode translation/scale gizmo geometry was gated by `animationShowVertices_`, although bone selection already populates `animationSelectedVertices_` and gizmo interaction is permitted in Bone mode. The draw gate now also allows `boneRigWindowOpen_`.
- Moved the Bone mode toggle into the vertical left viewport toolbar; shifted the remaining mode/tool column down to avoid overlap.
- CI and in-app verification pending for commit `a9f6be7cca2f60ea72a9e94b00d6118a64d7a18c`.
- Independent persistent joint endpoints are not yet implemented: fitted endpoints remain derived from assigned vertex regions. True endpoint/joint editing would require persistent endpoint coordinates and updating fitting, connected-bone snapping, serialization, and transform semantics. Keep this as a bounded follow-up; do not block Zone Editor on a full skeletal-rig rewrite.

## Zones / Level Editing — active major focus (2026-11-30)

With the Bone Rig phase user-confirmed complete, Zones / Level Editing is now the active major development category. Start with format/runtime research and representative Crash 2 Zone fixtures before broad editing. The initial research sequence is Zone structure and resource relationships, load/order/shared dependencies, boundaries and transitions, then the connected Scenery/Geometry and Type 4 SLST (Sort List) work. Expand the scope as additional Zone authoring systems are identified.

The detailed breakdown and acceptance rules are in [MODEL_EDITOR_ROADMAP.md](MODEL_EDITOR_ROADMAP.md), section 5. Keep Model/Animation serializer limitations as separate followups; they are not a reason to defer Zone research.

## Major milestone — Bone Rig authoring and connected joints completed for now (2026-11-30)

**User-confirmed complete and functioning perfectly:** Bone work is done for now. The user tested the final joint behavior, including the elbow crossing the previously failing X=82 threshold, and confirmed the bone indicators and connected-joint behavior now function perfectly.

- Final milestone commit: [9c5d6c9](https://github.com/leorelic/CrashEdit-VC/commit/9c5d6c9c5ad435a53641d3382ff8b5f3c8413e93).
- The X>82 endpoint-pairing corruption is resolved; the final connected-component endpoint assignment preserves the established bone indicator shape.
- Bone endpoint/joint selection, connected segments, sidecar persistence, and playback-following fitted indicators are accepted in the current workflow.
- This closes the current Bone Rig work phase. It does **not** claim a full game-native skeleton or require further bone feature work before moving on; any future bone enhancements can be revisited as separate work.

This user-confirmed result supersedes earlier roadmap notes that marked the elbow X=82 behavior and current bone interaction pass as pending.
## Zone Editor checklist recorded — 2026-11-30

Zones / Level Editing is the active focus. The detailed ordered checklist is in [MODEL_EDITOR_ROADMAP.md](MODEL_EDITOR_ROADMAP.md), section 5, “Zone Editor feature checklist (planned, ordered)”.

- **Implemented, requires user validation:** Zone Viewer resolves Type 0 / Subtype 0 to `Cr10V`, uses its current decoded Animation frame vertex stream with the linked Model's polygon topology (including special-vertex index offset), and renders matching entities in the selected Zone and linked neighboring Zones. This corrects the previous broken model-only vertex indexing.
- **Remaining:** full Type/Subtype visual table, fixed-frame/settings variants, and CrashEdit-RE-equivalent texture/material/blend behavior. This is still a limited entity visual pass; verify the Snow Go `obj_willy` (Entity ID 11) appearance in the native app.
- **Planned next phases:** docked Entity Properties; Camera tab and camera neighbor/FOV data; Load List and Draw List tabs with CrashEdit-RE parity; Camera Extras; XYZ placement gizmo with Shift incremental movement and Ctrl snapping.
- **Later:** real-time in-game Zone effects in the viewer.
- Edit Path/interpolation is a future property feature. Draw List Overrides are explicitly out of scope.
- The first entity-anchor visibility pass is implemented in code; the animation-linked model mesh resolver and all later checklist items remain planned.


## Zone Viewer animation playback/interpolation — major milestone (2026-11-30)

**User-confirmed:** Zone Viewer object animations now play and interpolate correctly; the user tested commit [2d801c7](https://github.com/leorelic/CrashEdit-VC/commit/2d801c7fa51f79edb626f9cd65f4f7672aa17372) and confirmed it works perfectly.

- The Zone Viewer now follows CrashEdit-VC's own Animation Viewer playback/interpolation timing and compatible-frame interpolation behavior.
- This completes the current milestone for properly displaying animated Zone objects; the Animation Viewer source itself was left unchanged.
- This is a viewer playback/visualization milestone, not a claim that every Crash 2 entity Type/Subtype has a correct visual mapping or that all entity variants/materials are complete.
- Next Zone work is a bounded polish pass: entity-specific autoplay policy, clearer collision-aware entity detail labels, and broader visual/entity behavior validation. See [MODEL_EDITOR_ROADMAP.md](MODEL_EDITOR_ROADMAP.md), section 5.

## Zone Viewer research update — 2026-12-01

- Added [ZONE_VIEWER_RESEARCH.md](ZONE_VIEWER_RESEARCH.md) as the current reference for the Zone Viewer rendering split, animated entity face handling, CrashEdit-RE Type/Subtype variant lookup, and pickup anchors.
- User-confirmed: Zone scenery geometry is restored after reverting the broad face-culling regression; El2eV animated-face rendering is fixed in the Zone Viewer (commit [593673a](https://github.com/leorelic/CrashEdit-VC/commit/593673afd4a5eaef3b54c29c37dfdc2558192ca5)).
- The targeted Type 9 / Subtype 32 full-setting lookup fix and pickup-anchor centering were included in the tested build. The user confirmed obj_elevator_catch#423_129 now displays El2eV correctly; this is distinct from obj_bonus_guard (Type 9 / Subtype 39).

## Major milestone — 3D Zone Viewer rendering and entity details (2026-12-01)

**User-confirmed major milestone:** [2fd9534](https://github.com/leorelic/CrashEdit-VC/commit/2fd953472bba52c2d34ebb77694d6f28d60a4786) — *Wrap Zone Viewer entity detail labels*. The user tested the build and confirmed the width-aware, multi-line entity details look incredible. Label width adapts to nearby entity labels and the viewport edge, preventing long details from spilling across entities in a line; the label background fits the wrapped text.

This milestone consolidates the current Zone Viewer rendering and polish accomplishments:

- Zone animation playback/interpolation follows CrashEdit-VC's own Animation Viewer behavior and is user-confirmed at [2d801c7](https://github.com/leorelic/CrashEdit-VC/commit/2d801c7fa51f79edb626f9cd65f4f7672aa17372). Actual Animation Viewer source was not changed.
- Animated entity face visibility was corrected in the Zone Viewer only at [593673a](https://github.com/leorelic/CrashEdit-VC/commit/593673afd4a5eaef3b54c29c37dfdc2558192ca5); the broad scenery face-culling regression was reverted at [4436224](https://github.com/leorelic/CrashEdit-VC/commit/443622401296d22709186347b55b01113a2f12bc), and the user confirmed scenery geometry looks correct again.
- Type 9 / Subtype 32 now uses the complete setting value for variant lookup. The user confirmed obj_elevator_catch#423_129 in 1l_eZ / S000000E.NSF correctly displays El2eV. This is not obj_bonus_guard, which is Type 9 / Subtype 39 in another Zone.
- Pickup sprites are centered on the entity's stored position; the extra +0.5 world-Y offset was removed.
- Zone Viewer keyboard shortcuts **T** (toggle Zone textures) and **M** (toggle object animations) are available and now appear in the top-right viewport helper text.
- Research and rendering boundaries are documented in [ZONE_VIEWER_RESEARCH.md](ZONE_VIEWER_RESEARCH.md).

The user considers this the major milestone for the current 3D Zone Editor phase and is pausing further Zone Viewer polish for now. This does not complete the broader Zone Editor roadmap: complete Type/Subtype coverage, material/blend parity, entity properties/camera workflows, and scenery/geometry authoring remain separate future work.

## Major milestone — Zone animation near-plane projection correction (2026-12-01)

- [91e3a42](https://github.com/leorelic/CrashEdit-VC/commit/91e3a42c3c2952eec98ff56de63afc4c15b4b781) moves the Zone Viewer animated-face near clipping depth from **0.05** to **0.06**. The projection function rejects depth **<= 0.05** and maps rejected vertices to a top-left sentinel, so the old clip plane could create intersection vertices that were immediately treated as invalid.
- The user reports the runaway animated-face visual issue no longer seems to occur after this change. Extensive testing is still pending; record this as a major technical milestone with initial positive feedback, not a fully validated final fix.
- Scope is Zone Viewer animated-face rendering only. Do not alter the dedicated Animation Viewer source or static scenery/geometry while validating this fix.
- The earlier viewport polygon clipping attempt [73ac5c3](https://github.com/leorelic/CrashEdit-VC/commit/73ac5c33f9638c8f562d07e0cc20ae283de2dd39) was reported not to solve the reproduction. The depth mismatch is the targeted correction.



## Zone Camera Entity research checkpoint — 2026-12-04

**Research-only checkpoint; no Camera editor implementation is claimed.** Source comparison against CrashEdit-RE `t/net9` and inspection of CrashEdit-VC at [baseline `538693e`](https://github.com/leorelic/CrashEdit-VC/commit/538693e903b03c8a2670f3fdf9dda135889a6060) established the key data relationships for the next Zone editing phase.

- `0x04B` is the shared signed XYZ position list for ordinary and Camera Entities; a shared position editor is required.
- `0x103` is the SLST EID association and is not a Zone link.
- `0x0109` stores Camera Neighbors as position-keyed rows containing one or more packed connection values. The 32-bit value is exposed as Flag, Camera, Zone, and Link bytes.
- `0x0176` is a separate Camera Path Links Victim-property field, not the `0x0109` row count.
- The current VC Camera inspector flattens the `0x0109` values and does not yet preserve their position grouping in the UI. The next editor work must address the row structure, multiple connections per position, and safe add/remove serialization.
- Drawlists/Loadlists remain editable text lists, one entry per line, with their existing row/position association, validation, and source-specific encoding. Camera Extras remain a separate future decoding/effects workstream.

Detailed findings, current VC source status, and acceptance order are in [ZONE_VIEWER_RESEARCH.md](ZONE_VIEWER_RESEARCH.md#camera-entity-format-and-editor-research). The roadmap is updated in [MODEL_EDITOR_ROADMAP.md](MODEL_EDITOR_ROADMAP.md), section 5. This checkpoint does not change or supersede the user-confirmed Zone Viewer, scenery, Animation Viewer, Bone Rig, or other existing milestones.


## Major milestone — core Camera Entity editor completed (2026-12-07)

**User-confirmed:** the core/basic Camera Entity inspector and its Drawlist/Loadlist workflows are working well. This closes the Camera foundation phase and makes Camera Extras the next focused task; it does not claim that the remaining Camera effects fields are decoded.

- Shared Entity position editing is integrated with the Entity Settings workflow; Camera identity and Camera-specific data remain in their own tab.
- Camera Neighbors/connection editing, FOV data, Drawlists, Loadlists, and the Camera sub-sections are organized into a more readable inspector. Drawlists and Loadlists remain editable one-entry-per-line text editors, with their position-row association and source-specific encoding preserved.
- The Loadlists tab has a dedicated payload camera-position selector with live XYZ context. The duplicate increment/decrement controls were removed, leaving the numeric input's built-in controls.
- Drawlist/Loadlist integrity checks and Loadlist payload checks report through the existing application status bar and Console / Diagnostics. Status feedback is severity-colored: green for clean results, yellow for warnings/attention, red for errors.
- Payload checking suppresses unresolved warnings for texture-suffixed *T EIDs only when the corresponding texture chunk is present in the NSF. Missing texture chunks and other unresolved EIDs continue to warn.
- The list UI was simplified: redundant entry-management buttons were removed in favor of the text editor and Apply Changes; position controls and row navigation remain distinct.
- The Camera tab's two-column list layout, wrapping, position labels/coordinates, and payload-check controls were polished for the original window size.
- The application status message uses the pre-existing bottom-left status bar (not a floating overlay); a small text inset was added to avoid touching the border.

The detailed format/source mapping and implementation snapshot are in ZONE_VIEWER_RESEARCH.md. The broader remaining 3D Zone Editor tasks and the next Camera Extras step are in MODEL_EDITOR_ROADMAP.md, section 5. Camera Extras decoding, full Zone entity visual/material parity, placement gizmos, Zone structure research, Scenery/Geometry authoring, and Type 4 SLST remain open.


## Playtest foundation — docked PCSX-Redux display and Play launch (2026-12-18)

**User-confirmed.**

**Checkpoint:** [`807d8e9`](https://github.com/leorelic/CrashEdit-VC/commit/807d8e9748077f1932ba9912cdea0ee13dfaec4f) on `cpp-port-foundation`.

The user tested the build and confirmed that the Play button now works as intended:

- PCSX-Redux launches from CrashEdit-VC and its display appears inside the application's docked Play window beside the 3D Zone Editor.
- The emulator display initializes and remains available with the Extra Tools Installer window closed; opening the installer is no longer a prerequisite.
- The Play window is docked rather than floating, and display polling is not tied to the Play tab being the active/visible ImGui window.
- Startup executable resolution is performed independently of the installer UI. On Windows, the actual `pcsx-redux.main` executable is preferred, with the wrapper used as a fallback.
- The foundation includes temporary Crash 2 staging/BIN-CUE generation, PCSX-Redux launch, in-app shared-display presentation, and Play/Stop lifecycle handling.

This is the **Playtest foundation checkpoint**, not completion of Playtest as a whole. It does not yet claim that the selected Crash 2 level boots correctly, that the original NSD patching and boot-level injection are reproduced, or that controller input, debugger communication, live editing, and all-platform runtime validation are complete. See [PCSX-Redux / Play Tab Research](PCSX_RESEARCH.md), especially sections 8 and 14, for the current roadmap and remaining acceptance criteria.


## Crash 2 PAL Playtest with Dynarec and OpenGL — 2026-12-19

**User-confirmed.**

**Checkpoint:** [`1db5d1a`](https://github.com/leorelic/CrashEdit-VC/commit/1db5d1aacba32096afc5d3b23389e277035d835e) on `cpp-port-foundation`.

The user confirmed that the selected Crash 2 PAL level still boots successfully after switching PCSX-Redux from Interpreter to Dynarec and enabling the OpenGL GPU renderer. Level selection is now patched into the staged PS-X executable before boot, so the interpreter-only execution breakpoint is no longer required.

This milestone builds on the original docked Play launch/display foundation at [`807d8e9`](https://github.com/leorelic/CrashEdit-VC/commit/807d8e9748077f1932ba9912cdea0ee13dfaec4f).

**Confirmed:** Crash 2 PAL level `0x0E` boots in the tested setup; Dynarec and OpenGL GPU are enabled; the game remains displayed in the docked Play window.

**Next:** correct the embedded PS1 aspect ratio, add configurable keyboard/gamepad mappings, and validate controller transfer/focus behavior. NTSC and other-platform runtime coverage remain open.


## Major milestone — complete Playtest controls and input workflow (2026-12-20)

**User-confirmed working as intended.** [Major milestone commit `1177c99`](https://github.com/leorelic/CrashEdit-VC/commit/1177c990f9542b2f2baad1e00896a0a5cd9b819c), building on the docked Play foundation (`807d8e9`) and Crash 2 PAL Dynarec/OpenGL boot (`1db5d1a`).

The tested Playtest workflow now includes:

- Correct 4:3 presentation inside the docked Play window.
- Per-control PS1 pad bindings with one selected device (keyboard or gamepad) per control, allowing mixed-device layouts.
- Auto-mapping after selecting the keyboard or a detected standardized gamepad.
- Gameplay keyboard focus that prevents gameplay keys from navigating ImGui UI elements.
- Working Pause/Resume, including the button changing to Resume while paused and back to Pause when resumed.
- Working Reset and audio volume controls.

The user explicitly confirmed the workflow now works as intended and designated `1177c99` the major Playtesting milestone. Remaining Playtest work: debugger communication, read-only runtime inspection, safe live-edit experiments, NTSC validation and broader cross-platform runtime testing.
