# Zone Viewer Research and Rendering Notes

Last updated: 2026-12-01

## Major Zone Viewer checkpoint — 2026-12-01

**User-confirmed major milestone:** [2fd9534](https://github.com/leorelic/CrashEdit-VC/commit/2fd953472bba52c2d34ebb77694d6f28d60a4786) — *Wrap Zone Viewer entity detail labels*. The Zone Viewer entity details now adapt their available width to nearby projected entity labels and the viewport edge, then wrap onto multiple lines. The label background follows the wrapped text. The user tested the build and reported that it looks incredible. This is the current major milestone for the 3D Zone Editor work; the user considers the current phase complete for now.

- The correct Type 9 / Subtype 32 full-setting lookup for `obj_elevator_catch#423_129` in `1l_eZ` / `S000000E.NSF` was user-tested and confirmed to display El2eV correctly. This is not `obj_bonus_guard` (Type 9 / Subtype 39 in another Zone).
- Zone scenery geometry was restored by reverting the broad face-culling regression; the user confirmed the geometry looks correct.
- Animated entity face handling was fixed in the Zone Viewer only; actual Animation Viewer source remains untouched.
- Zone animation playback/interpolation remains user-confirmed at [2d801c7](https://github.com/leorelic/CrashEdit-VC/commit/2d801c7fa51f79edb626f9cd65f4f7672aa17372).
- Pickup sprites are centered on their entity position after removing the extra +0.5 world-Y offset.
- Zone Viewer hotkeys: **T** toggles Zone textures; **M** toggles object animations. Both are listed in the viewport menu and top-right helper text.

This milestone closes the current rendering/label polish pass. It does not claim complete Type/Subtype coverage, full material/blend parity, or completion of the broader Zone Editor roadmap.

This document records the current CrashEdit-VC Zone Viewer findings and accepted rendering boundaries. The broader ordered Zone Editor plan remains in [MODEL_EDITOR_ROADMAP.md](MODEL_EDITOR_ROADMAP.md), section 5.

## Rendering boundaries (important)

The Zone Viewer displays two distinct categories:

1. **Zone scenery/geometry** — the static scenery renderer and its existing material/texture behavior.
2. **Animated entity visuals** — animation-linked Model faces selected from the Zone entity Type/Subtype and settings, then rendered in the Zone Viewer.

These are not interchangeable render paths. A fix for an animated entity face must stay in the entity-animation face path and must not modify the scenery renderer.

The actual Animation Viewer implementation is a reference for proven behavior only. Do not edit its source when fixing Zone Viewer rendering.

## Animated entity face visibility

- User-confirmed fixed in commit [593673a](https://github.com/leorelic/CrashEdit-VC/commit/593673afd4a5eaef3b54c29c37dfdc2558192ca5): El2eV now renders correctly in the Zone Viewer.
- The Zone Viewer marks only faces submitted from entity animation models and applies Animation Viewer-compatible front/back-face handling to those faces.
- Animation triangle flags that request no culling are respected.
- Scenery faces retain their pre-existing two-sided rendering behavior. The earlier broad Zone face-culling experiment caused a scenery regression and was reverted; do not reintroduce it.
- The Zone animated-face fix is isolated to the Zone Viewer. Animation Viewer source was not changed.

## Type/Subtype visual selection and setting variants

CrashEdit-RE's Crash 2 Zone viewer uses an authored Type/Subtype visual map, with entity-specific branches for variants. Its EntityVisual entries include fixed animation frames where appropriate.

Relevant RE behavior observed in ZoneEntryViewer.RenderEntityVisual(Entity, ...) and EntityVisual.MapCrash2:

- Type 9 / Subtype 32 is the elevator catch visual.
- RE checks the full Setting.Value:
  - If Setting[1].Value is zero, lookup Type 9 / (Subtype 32 + Setting[0].Value).
  - Otherwise lookup Type 9 / (Subtype 32 + Setting[1].Value).
- The authored map has Type 9 / Subtype 32 → El1eV and Type 9 / Subtype 32 + 0x0100 (decimal 288) → El2eV.
- Type 9 / Subtype 33 (hole gate) similarly adds the full Setting[1].Value; the 0x0100 variant selects HG2bV.
- Type 9 / Subtype 39 is explicitly the bonus guard in RE and uses El2eV; RE applies a scale from Setting[1].Value / 4096.

CrashEdit-VC's decoded NsfEntitySetting stores:
- raw: complete encoded setting value.
- valueA: low byte.
- valueB: upper byte (raw shifted right by 8).

Therefore using valueB as the visual-map offset for Type 9 / Subtype 32 is incorrect: a full 0x0100 bonus selector becomes 1, producing the wrong map key rather than 288. The Zone Viewer selector now uses raw (the full setting) for Type 9 / Subtype 32 and 33 map offsets, following RE's lookup semantics. This is the targeted fix for `obj_elevator_catch#423_129` in `1l_eZ` / `S000000E.NSF`, which was incorrectly showing El1eV instead of El2eV. This is distinct from `obj_bonus_guard` (Type 9 / Subtype 39), which is in a different Zone and already renders El2eV correctly.

## Pickup sprites and world anchors

- The Zone Viewer currently visualizes Wumpa fruit (Apple), Life, and Mask pickups using dedicated pickup textures.
- Pickup size is projected from a world-space size and camera depth, rather than using the earlier tiny fixed screen-space marker.
- Pickup sprite bounds are centered around the projected entity position.
- RE places pickup visuals at the entity's stored position. VC previously added an extra +0.5 world-unit Y offset before projection, which made the sprite float above its anchor. That offset has been removed; the entity position is now the visual center/anchor. Verify in the native viewer, including linked neighboring zones.

## Zone animation playback and exclusion

- Zone animation playback/interpolation is user-confirmed working at commit [2d801c7](https://github.com/leorelic/CrashEdit-VC/commit/2d801c7fa51f79edb626f9cd65f4f7672aa17372).
- Keep that playback behavior separate from geometry/scenery rendering.
- The Zone-only animation exclusion list is editable and saved/loaded separately. Its mode can either hide excluded animations or keep them visible frozen at their first frame.
- Do not change Animation Viewer source or playback behavior while addressing Zone entity visual selection/rendering.

## Validation status as of 2026-12-01

- Animated El2eV face visibility: user tested and confirmed fixed.
- Zone scenery geometry after reverting the broad culling experiment: user tested and confirmed restored.
- Full setting-value selection for Type 9 / Subtype 32 (`obj_elevator_catch#423_129`): user tested and confirmed correct El2eV visual.
- Pickup anchor centering: included in the tested Zone Viewer build; entity-position centering is the intended behavior.
- Entity detail label width-aware wrapping: user tested and confirmed successful at major milestone [2fd9534](https://github.com/leorelic/CrashEdit-VC/commit/2fd953472bba52c2d34ebb77694d6f28d60a4786).
- T and M Zone Viewer shortcuts are implemented and now shown in the viewport helper text.
- Current Zone Viewer rendering/label polish milestone is user-confirmed complete for now. Broader Zone Editor work remains active; full visual mapping and material/blend parity are still future coverage.

## Zone animation projection clipping milestone — 2026-12-01

**Major Zone Editor milestone (user-reported initial success; extensive testing still pending):** [91e3a42](https://github.com/leorelic/CrashEdit-VC/commit/91e3a42c3c2952eec98ff56de63afc4c15b4b781) — *Keep Zone animation clip intersections in valid projection range*.

- The Zone Viewer animation near-plane clip now uses depth **0.06** instead of **0.05**, while the projection function treats depth **0.05 or less** as invalid and returns a top-left sentinel coordinate.
- This avoids generating clipped intersection vertices exactly on the projection function's invalid boundary, which could turn them into runaway top-left coordinates and cause animated faces to visually stretch/spill during camera movement.
- This fix is scoped to the Zone Viewer animated-face path. Do not change the actual Animation Viewer source, shared projection behavior, or static scenery/geometry as part of this correction.
- The preceding screen-space viewport clipping attempt [73ac5c3](https://github.com/leorelic/CrashEdit-VC/commit/73ac5c33f9638c8f562d07e0cc20ae283de2dd39) did not resolve the user's reproduction; the depth-threshold mismatch was the more direct root-cause candidate.
- The user reports that the issue no longer seems to occur, but requests extensive testing. Track this as promising and pending broad confirmation, not fully verified.

### Regression checklist

- Repeat the original zoomed-in camera movement at the animation's top-left/near-plane region.
- Move and orbit past animated entities while zoomed in and out.
- Test animated faces at viewport edges and during rapid camera movement.
- Confirm no top-left coordinate spikes, stretched polygons, or scenery regressions.
- If reproduced again, capture the exact camera/animation setup and inspect the Zone animation projection/clipping path before changing unrelated rendering code.

### Next Zone Editor priorities

1. Finish regression testing of the Zone animation clipping fix; keep the implementation stable while the user tests.
2. Once stable, resume broader Zone Editor feature work from the existing Zone Editor checklist rather than adding more speculative renderer changes.
3. Prioritize high-value editing foundations: load/draw-list inspection and validation, entity-property coverage, and collision/octree research; keep scenery/geometry authoring as a distinct track.
4. Maintain the strict rendering boundary: Zone animated faces, static scenery/geometry, and the dedicated Animation Viewer are separate systems.


## Camera entity integration — source mapping checkpoint (2026-12-01)

**Next active Zone Editor implementation focus:** Camera entity integration. Drawlists and Loadlists are part of this feature, not separate roadmap stages. The ordered feature plan is in [MODEL_EDITOR_ROADMAP.md](MODEL_EDITOR_ROADMAP.md), section 5.

### First UI inspection pass

Commit [b9866a3](https://github.com/leorelic/CrashEdit-VC/commit/b9866a3d314c844eaa61e9fd918a9de965a8032a) adds Camera-only tabs to the existing Properties window: Camera, Drawlists, Loadlists, and Extras. The tabs display present/absent status, property type/row count, decoded integer values and position rows; undecoded property bytes remain retained and are reported as such. This is intentionally inspection-only: no camera/list values are modified by this pass. Build and user validation are pending. Next step is to validate the view against real Crash 2 camera entities, then implement typed editing without flattening metadata rows.

### Current CrashEdit-VC structure

- A decoded Zone stores \`cameraCount\` and a unified \`entities\` array. Camera entities occupy the leading \`cameraCount\` entries; ordinary entities follow.
- The current Zone Viewer draws camera rails in groups of three (\`i += 3\`) using the first entity's position path. This is existing viewer behavior, not yet a complete Camera editor data model.
- \`NsfEntity\` already retains decoded \`cameraIndex\`, \`cameraSubIndex\`, common entity fields, and the generic raw/decoded \`properties\` array. \`setEntityPropertyInt(...)\` is the current mutation entry point for individual integer property values; list/typed-row editing must respect original property rows and metadata rather than flattening them.
- The existing Properties window currently displays basic Camera index/subindex information, while ordinary entity properties have basic inline editing. A dedicated structured Camera tab/workflow is not implemented yet.

### CrashEdit-RE \`t/net9\` field mapping

Reference: [CrashEdit-RE Zone Entity.cs](https://github.com/airumu/CrashEdit/blob/t/net9/Crash/Formats/Crash%20Formats/Zone/Entity.cs) and [EntityBox.cs](https://github.com/airumu/CrashEdit/blob/t/net9/CrashEdit/Controls/EntityBox.cs). Use these as format/UI behavior references; retain VC's native implementation and raw-field preservation.

| Property ID | Reference field/type | Camera integration area |
|---|---|---|
| 0x103 | SLST / T4 property | Camera path's Sort List entry |
| 0x109 | Neighbors / UInt32 property | Neighbor links and neighbor metadata |
| 0x130 | FOV / Victim property | Field-of-view timeline |
| 0x13B, 0x13C | Draw List A/B / Int32 properties | Drawlists |
| 0x173, 0x174 | Camera index / sub-index | Camera identity |
| 0x208, 0x209 | Load List A/B / T4 properties | Loadlists |
| 0x162, 0x16D, 0x176, 0x198, 0x1A8, 0x1AA, 0x27F | Camera 1 fields (UInt32, Setting, Victim, Setting, UInt32, Victim, UInt8 respectively) | Camera extras |
| 0x119, 0x131, 0x142, 0x16E, 0x183, 0x185, 0x186, 0x1B5, 0x1B6, 0x1B7, 0x1B8, 0x1DE, 0x1F9, 0x1FA, 0x252, 0x254, 0x297, 0x2AA | Camera 2 fields (typed Victim/UInt32/Int32 properties in RE) | Camera extras |

CrashEdit-RE also contains a compatibility correction for property 0x103 when it arrives with raw type 0x13: it force-loads that field as type 4. Preserve this observed exception when validating VC's decoder/typed presentation.

### Implementation and validation constraints

- Treat Camera index/sub-index, the three camera-entity records, their position paths, neighbor rows, and Zone index/link-type references as related but distinct data. Do not assume the three entity records are interchangeable or that the first record alone contains all Camera Extras.
- Drawlist and Loadlist properties are paired A/B structures and can contain multiple rows with metadata values. Preserve row ordering, metadata, typed values, and unknown fields on edit/save.
- Reference UI exposes the Camera, Load List, and Draw List pages for the first camera record; later camera records do not expose those list pages in the same way. Verify this grouping against Crash 2 samples before matching it.
- Keep unknown camera property IDs visible and round-trippable. Do not assign guessed labels or write semantics into unknown fields.
- First implementation should establish the selected Camera's identity and structured field display, then add editing with round-trip tests. Validate on multiple real Crash 2 Zones, including cameras with absent properties, multiple metadata rows, neighbors across Zones, and both Camera 1/Camera 2 extra-property sets.
