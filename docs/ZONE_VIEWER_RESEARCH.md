# Zone Viewer, Zone Editor, and Camera Research Notes

Last updated: 2026-12-04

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


---

## Camera Entity format and editor research — 2026-12-04

> Research baseline: CrashEdit-VC [`538693e`](https://github.com/leorelic/CrashEdit-VC/commit/538693e903b03c8a2670f3fdf9dda135889a6060) on `cpp-port-foundation`. Reference implementation: [CrashEdit-RE, `airumu/CrashEdit`, branch `t/net9`](https://github.com/airumu/CrashEdit/tree/t/net9). Source mapping and editor requirements are documented; Camera editor implementation is **not** complete.

This section consolidates the detailed Camera Entity format research with the Zone Viewer and Zone Editor notes above. Camera Entity authoring is related Zone work, but its data structures and editing constraints remain distinct from the rendering paths documented earlier.

## Scope and preservation rules

- Crash 2 is the first compatibility target. Keep Crash 3-specific behavior separate until independently confirmed.
- Camera Entities are Zone Entities with Camera identity properties. They are not the legacy standalone `OldCamera` records.
- Keep Camera path positions, Zone-neighbor links, SLST association, Drawlists, Loadlists, FOV data, and Camera Extras as distinct data relationships.
- Preserve unknown properties, property metadata, row boundaries, ordering, and untouched bytes. Never rebuild a property from only its visible values if that would discard flags, metadata values, or opaque payload.
- Do not change the Zone Viewer rendering path, scenery/geometry rendering, the Animation Viewer, or Zone object-animation playback as part of Camera editor work.
- The user's existing Drawlist/Loadlist workflow must remain editable plain text, one identifier per line. Do not replace it with an opaque binary grid. Keep the internal encoding and validation source-faithful.

## Reference source and Camera identity

CrashEdit-RE source inspected:

- [`Entity.cs`](https://github.com/airumu/CrashEdit/blob/t/net9/Crash/Formats/Crash%20Formats/Zone/Entity.cs)
- [`EntityPosition.cs`](https://github.com/airumu/CrashEdit/blob/t/net9/Crash/Formats/Crash%20Formats/Zone/EntityPosition.cs)
- [`EntityPositionProperty.cs`](https://github.com/airumu/CrashEdit/blob/t/net9/Crash/Formats/Crash%20Formats/Zone/EntityPositionProperty.cs)
- [`EntityUInt32Property.cs`](https://github.com/airumu/CrashEdit/blob/t/net9/Crash/Formats/Crash%20Formats/Zone/EntityUInt32Property.cs)
- [`EntityVictimProperty.cs`](https://github.com/airumu/CrashEdit/blob/t/net9/Crash/Formats/Crash%20Formats/Zone/EntityVictimProperty.cs)
- [`EntityT4Property.cs`](https://github.com/airumu/CrashEdit/blob/t/net9/Crash/Formats/Crash%20Formats/Zone/EntityT4Property.cs)
- [`EntityBox.cs`](https://github.com/airumu/CrashEdit/blob/t/net9/CrashEdit/Controls/EntityBox.cs)
- [`EntityPropertyBox.cs`](https://github.com/airumu/CrashEdit/blob/t/net9/CrashEdit/Controls/EntityPropertyBox.cs)

The original Entity model maps Camera identity as:

| Property | Meaning in source | Notes |
|---|---|---|
| `0x173` | Camera index | Numeric Camera identity field |
| `0x174` | Camera sub-index | Numeric sub-index field |
| `0x04B` | Entity positions | Shared Entity position property; Camera Entities use the same representation |
| `0x103` | SLST EID | Sort List association, not a Zone link |
| `0x109` | Neighbors | Position-keyed Zone/Camera connection records; details below |
| `0x130` | Field of View | Victim-property rows with metadata values |
| `0x0C9` | Average distance | Entity Setting; the original control reads its ValueB component |
| `0x13B`, `0x13C` | Drawlist A / B | Structured lists, not ordinary scalar EIDs |
| `0x0208`, `0x0209` | Loadlist A / B | T4/EID lists |
| `0x0176` | Camera Path Links | Separate Victim-property field; do not confuse it with the `0x109` neighbor table |

CrashEdit-RE's `EntityBox.MainInit()` identifies Camera Entities using the Zone's Camera count and the entity's Camera index/sub-index. The current VC UI similarly requires both `hasCameraIndex` and `hasCameraSubIndex` before showing the Camera inspector.

### Important legacy-format distinction

`OldCameraBox.cs` edits the older standalone `OldCamera` format. It has its own six-component position records (XYZ plus rotations), four fixed neighbor slots, and fields such as entry/exit points. Those controls are not a valid schema for current Crash 2 Camera Entities. Do not import the legacy rotation fields or fixed four-neighbor layout into the Entity-based Camera editor without separate format evidence.

## Shared Entity position property — `0x04B`

**Source-confirmed:** `Entity.cs` maps property `0x04B` to `List<EntityPosition>`. `EntityPositionProperty` serializes each position as type 6, element size 6:

- X: signed 16-bit integer
- Y: signed 16-bit integer
- Z: signed 16-bit integer

Each position is therefore a six-byte XYZ record. This is the same property for ordinary Entities and Camera Entities; it should have one shared editor, not separate Camera-only and ordinary-Entity implementations.

CrashEdit-RE's ordinary `EntityBox` position controls provide previous/next navigation and Append/Insert/Remove operations. Append duplicates the last position, or creates (0,0,0) when the list is empty. Insert duplicates the selected position at its index. Remove deletes the selected position. XYZ are independently editable.

**VC baseline at `538693e`:** `drawCameraInspector()` can display and edit existing type-6 position coordinates through `NsfArchive::setEntityPropertyPosition()`, but it does not provide the complete shared structural position workflow (navigation plus append/insert/remove) at the top of the Properties tab. The setter edits one signed 16-bit axis in an existing six-byte record. The general Entity Properties view and Camera inspector must converge on one shared position editor.

**Required direction:**

1. Put Positions at the top of the Properties tab for every Entity type, including Camera Entities.
2. Provide previous/next position navigation and editable X/Y/Z fields.
3. Match the source behavior for Append, Insert, and Remove.
4. Keep the remaining Entity properties below the position editor (or in a clearly separated section).
5. Serialize list-size changes safely, retaining the Entity's other property data, metadata, unknown fields, and unrelated Zone entries.

## SLST association — `0x103`

**Source-confirmed:** `Entity.cs` maps `0x103` to `EntityT4Property`; the property uses type 4 and four-byte values. CrashEdit-RE's `UpdateSLST()` resolves the value through `Entry.EIDToEName()`, and its text control writes the EID returned by `Entry.ENameToEID()`.

This is the Sort List EID used by the Camera. It is not a neighboring Zone, not a link destination, and not the data that determines where a Camera connection occurs. Keep the SLST selector/reference visually distinct from the Camera Links editor.

## Camera Zone connections — `0x109` Neighbors

This is the critical structure for Camera linking.

**Source-confirmed from `Entity.cs` and `EntityBox.UpdateNeighbors()`:**

- Property `0x109` is an `EntityUInt32Property` (type 3, four-byte elements).
- It is not simply a flat list of 32-bit values. It contains property rows.
- Each row's `MetaValue` is the selected position index along the current Camera path.
- Each row's `Values` collection contains one or more packed 32-bit neighbor/link records for that path position.
- The original UI supports navigating between position rows and between multiple connection values within a row. It supports inserting/removing a row and inserting/removing an individual connection value.

Each packed 32-bit value is exposed by the original UI as four byte fields, in least-significant-byte-first order:

| Bits | UI field | Source behavior |
|---|---|---|
| 0–7 | Flag | Edited independently in `numNeighborFlag_ValueChanged` |
| 8–15 | Camera | Edited independently in `numNeighborCamera_ValueChanged` |
| 16–23 | Zone | Edited independently in `numNeighborZone_ValueChanged` |
| 24–31 | Link | Edited independently in `numNeighborLink_ValueChanged` |

The user has confirmed the intended relationship: a connection occurs at a selected position on the current Camera path and links to another Zone/Camera destination as determined by this link data. The SLST EID is unrelated to that destination. Multiple connections must be supported, including multiple packed values associated with a position row.

**Do not over-interpret the byte names.** The source UI establishes the byte layout and labels (Flag, Camera, Zone, Link), and the row metadata establishes the current path position. The runtime meaning and valid value sets for every Flag/Link combination still need tracing against Zone neighbor tables, more real Crash 2 samples, and runtime behavior. Keep raw byte editing available while decoding those semantics.

**VC baseline at `538693e`:** `drawCameraInspector()` currently recognizes property `0x0109` but iterates the flattened `property->intValues` and displays each packed value in a generic five-column table. This loses the position-row grouping in the UI and does not expose the `MetaValue`-to-path-position relationship. `setEntityPropertyInt()` can patch an existing packed value, but `setEntityPropertyRows()` is deliberately restricted to Drawlist/Loadlist properties and cannot yet perform safe structural edits to `0x109` rows.

**Required editor direction:**

1. Display one connection per row in a readable Camera Links section.
2. Each connection must show/edit the path position at which it occurs.
3. Expose the decoded Flag, Camera, Zone, and Link bytes, retaining the full raw 32-bit value.
4. Resolve the Zone byte through the current Zone's linked-Zone table and resolve the target Camera/path using the Camera byte where the reference data allows it. Show unresolved destinations explicitly; never guess.
5. Support multiple links at the same path position and multiple path-position rows.
6. Add/remove connection values and add/remove position rows without flattening or losing the property metadata.
7. Preserve unknown byte values and original ordering. Do not hard-code a maximum of one connection per path position.

### Separate property `0x176` — Camera Path Links

The original `Entity.cs` maps `0x176` to `EntityVictimProperty` (type 18, two-byte elements), under the field name `pathlinks`. It is distinct from the `0x109` Neighbors property. Do not reinterpret `0x176` as the row count for `0x109`, or use it as a replacement for the position-keyed neighbor records. Its exact runtime role should remain a separately tracked research question until verified.

## Field of View timeline — `0x130`

**Source-confirmed:** `0x130` is an `EntityVictimProperty`. CrashEdit-RE's `UpdateFOV()` treats it as rows keyed by `MetaValue` (position/frame index), with one or more two-byte values in each row. The UI navigates FOV rows and individual values, and supports adding/removing both.

Preserve both levels of structure: path-position metadata and the values belonging to that row. Do not flatten it into a single list or assume one FOV value per path position without sample evidence.

## Drawlists and Loadlists

CrashEdit-RE maps:

- `0x13B`: Drawlist A (`EntityInt32Property`)
- `0x13C`: Drawlist B (`EntityInt32Property`)
- `0x208`: Loadlist A (`EntityT4Property`)
- `0x209`: Loadlist B (`EntityT4Property`)

The VC Camera inspector already provides editable multiline text buffers, row navigation, position metadata, and explicit Apply/Add/Remove position-row actions for these lists. Loadlist text is parsed as one EName/EID per line. Drawlist text is currently a readable entity-ID-per-line interface which is resolved into the original packed entity-reference representation (Zone index, entity ID, and relative entity index); it must not be serialized as bare EIDs. Preserve this established text-list workflow and its source-specific packing/validation. If the user-facing token terminology changes, do so only with an explicit compatibility decision rather than silently changing existing behavior.

The existing Check buttons and their reporting behavior are part of this workflow. Keep them intact while Camera Links and position editing are developed.

## Camera Extras and currently unnamed fields

The original `Entity.cs` identifies additional Camera-related property IDs and their storage types. Examples include:

| Property | Source field / type | Current research status |
|---|---|---|
| `0x119` | Panning / Victim property | Typed storage known; runtime meaning needs validation |
| `0x131` | Camera 2 field / Victim property | Name/format known; semantics pending |
| `0x142` | Camera distance / Victim property | Typed storage known |
| `0x162` | Camera 1 field / UInt32 property | Raw value retained; semantics pending |
| `0x16D` | Camera 1 setting / Setting property | Components retained; semantics pending |
| `0x185` | Camera flags / UInt32 property | Bit meanings pending |
| `0x186` | Camera water settings / UInt32 property | Bit meanings pending |
| `0x198` | Camera event sender / Setting property | Semantics pending |
| `0x1A8` | Camera transitions / UInt32 property | Semantics pending |
| `0x1B5`–`0x1B8` | Camera particles / FX-control fields | Typed storage known; effects pending |
| `0x1DE` | Camera fog distance / UInt32 property | Semantics pending |
| `0x1F9`, `0x1FA` | Camera 2 field / backgrounds | Semantics pending |
| `0x252`, `0x254` | Camera 2 fields | Semantics pending |
| `0x27F` | Camera scenery updates / UInt8 property | Semantics pending |
| `0x297` | Camera mirrors / UInt32 property | Semantics pending |
| `0x2AA` | Camera stars / UInt32 property | Semantics pending |

The property IDs and broad storage types are source-confirmed, but most runtime effects are not decoded yet. Keep unknown values inspectable and losslessly editable only where a safe typed/raw setter is available. Do not invent labels, enums, or behavior. The longer-term goal is to understand these properties well enough to preview relevant Camera-controlled effects in the 3D Zone Editor (for example weather, fog/darkening, particles, or other environmental changes); that is a later research/implementation phase, not part of the immediate position/link editor.

The original `EntityBox` also contains a Camera Mode control whose model/UI handlers are commented out in the inspected source. Therefore a presumed `0x029` Mode property is **not currently source-confirmed as an active Entity property**. Do not expose it as a verified typed field until another source path or real-sample evidence establishes it.

## Current CrashEdit-VC implementation snapshot at `538693e`

Files inspected:

- `src/ui/editor_ui.cpp` — `drawBottom()`, `drawCameraInspector()`, `findCameraProperty()`
- `src/crash/formats/nsf/nsf_archive.cpp` — `setEntityPropertyPosition()`, `setEntityPropertyInt()`, `setEntityPropertyRows()`
- `src/crash/formats/nsf/nsf_archive.hpp`

Observed state:

- A Camera tab is shown for a selected Camera Entity.
- The inspector displays Camera identity, position records, Drawlists, Loadlists, and a collection of typed/raw Camera properties.
- Existing position XYZ components can be patched in place; structural position-list operations are not yet exposed as a shared Entity editor.
- The `0x109` inspector path currently splits each flattened packed value into four byte controls, but does not represent the property as position-keyed rows with multiple connections per row.
- The generic row serializer is restricted to the four Drawlist/Loadlist property IDs. A dedicated safe row-aware path is needed for `0x109` and, separately, any structural edits to the FOV timeline.
- Drawlist/Loadlist editing is already a text-based workflow with per-position rows and Check actions. Preserve it; do not replace it with a raw property grid.

This is a source snapshot, not a claim that every control is currently user-validated or that the format is fully understood.

## Agreed implementation order

1. **Shared Entity Positions editor.** Move the shared position editor to the top of Properties for all Entities. Add navigation, XYZ editing, Append, Insert, and Remove with safe six-byte-record serialization.
2. **Camera tab structure and known fields.** Keep Camera-only data in its own tab beside Properties. Make verified fields readable and editable with bounded controls; preserve unknown values.
3. **Camera Links.** Replace the flattened `0x109` presentation with position-keyed rows and one connection per row. Support multiple connections per path position, add/remove, destination resolution, and raw-byte preservation. Keep `0x176` separate.
4. **Drawlists / Loadlists and validation.** Preserve the editable one-entry-per-line text workflow and current Check behavior; ensure row metadata and serialization remain correct while the other Camera editors are added.
5. **Camera Extras research.** Decode effect/particle/fog/background/transition fields from source, samples, and runtime behavior. Only then plan real-time Zone effect previews.
6. **Acceptance.** Add synthetic and real-Zone regression coverage; verify edit/save/reopen and compare relevant behavior with CrashEdit-RE and the original game. Keep unknown fields and unrelated Zone resources byte-preserved.

The Camera work should be implemented in focused, testable changes. This document records the research and order; it does not authorize changing unrelated systems.

## Camera / Entity inspector UI polish — approved prerequisite (2026-12-04)

**User-approved next task:** polish the existing Entity and Camera inspector layout and interactions before expanding the feature into a full Camera Editor. Treat this as the immediate next implementation milestone. Do not begin the broader Camera Extras/effects work until this UI pass is accepted.

### Properties window tab structure

- [ ] Replace the current mixed Properties presentation with three clearly separated tabs:
  - **Entity Settings** — the shared editable Entity position/path controls.
  - **Details** — the existing Properties-tab detail/metadata presentation, moved here without losing any current information or editing capability.
  - **Camera** — Camera-specific controls, remaining a separate peer tab rather than being nested inside Properties.
- [ ] Show the **Camera** tab only when the selected Entity is actually a Camera Entity (both Camera identity fields are present/valid). Hide it entirely for ordinary Entities; do not leave an empty or disabled Camera tab.
- [ ] Keep the Camera tab's existing feature scope intact during this layout change. This task is a UI reorganization and polish pass, not permission to remove existing Camera fields or change unrelated editor behavior.

### Entity Settings presentation

- [ ] Move the shared 0x04B position editor into **Entity Settings** for every Entity, including Camera Entities. It must no longer appear at the bottom of the old Properties view or be duplicated in Camera.
- [ ] Put each position component on its own clearly aligned row: the **X / Y / Z label comes first**, followed by its input box. Never render the input before/behind its label.
- [ ] Add proper horizontal and vertical text wrapping to Entity Settings labels and explanatory/details text. Long content must remain readable within the available panel width and height without overlapping controls or being clipped.
- [ ] Keep the navigation and Append / Insert / Remove position operations already implemented, with the existing six-byte XYZ format and safe serialization/preservation rules unchanged.

### Camera tab interaction and presentation corrections

- [ ] **SLST (0x103) must be selected by EName/name**, using the same human-readable EID-to-EName and EName-to-EID resolution as CrashEdit-RE. Do not ask users to type or inspect a hexadecimal EID as the normal editing workflow. Preserve unresolved/raw values visibly and losslessly when no name can be resolved.
- [ ] Redesign **Neighbors / Camera Links (0x109)** to follow the CrashEdit-RE interaction model instead of the current generic byte-grid/table presentation:
  - Make the selected path-position row explicit and navigable.
  - Make the selected connection within that position explicit and navigable when multiple connections exist.
  - Present the Flag, Camera, Zone, and Link fields as clearly labeled, individually editable controls in a compact, readable layout.
  - Provide direct Add / Insert / Remove operations for position rows and individual connections, matching the source's two-level row/value structure.
  - Show the associated Camera path position and its XYZ coordinates where available.
  - Resolve and display destination Zone/Camera names when the linked-Zone data supports it; clearly mark unresolved values rather than guessing.
  - Preserve raw packed values, metadata, row ordering, and multiple connections per position.
- [ ] Keep 0x176 Camera Path Links separate from 0x109 Neighbors; do not merge their controls or imply they are the same relationship.

### Drawlist and Loadlist position selection

- [ ] Stop presenting every Camera path position as an available list entry. The position selector must show **only positions that actually have a populated Drawlist/Loadlist row**.
- [ ] Replace the long position list as the primary way to choose a target with a clearly labeled numeric **Position** input. The user can enter any path-position index they want to inspect or edit.
- [ ] At the entered position, allow the user to add a missing list row or remove the existing row. Adding/removing a list must work for any valid path position, not only positions already present in the populated-row list.
- [ ] Keep the existing editable multiline text workflow: one identifier per line, existing Drawlist packing and Loadlist EID/name conversion, and current Check buttons/reporting. Do not replace the text editors with binary-value grids or silently change their token/serialization semantics.
- [ ] Distinguish clearly between the set of populated rows (for browsing) and the full valid Camera path-position range (for numeric targeting and adding a row).

### Scope and acceptance

- [ ] This milestone is UI polish and organization first. Do not expand into speculative Camera Extras decoding, Zone rendering changes, scenery/geometry changes, or Animation Viewer changes.
- [ ] Preserve all current Entity/Camera data, unknown fields, Drawlist/Loadlist text, Check behavior, and save/reload behavior while moving controls.
- [ ] Verify the tab visibility when switching between ordinary Entities and Camera Entities; confirm no stale Camera tab remains selected or visible after selection changes.
- [ ] Test long labels/content at narrow and short panel sizes, label-before-input alignment, empty and multi-position Entities, and Camera Entities with sparse Drawlist/Loadlist rows.
- [ ] Compare SLST selection and Neighbors row/value navigation against CrashEdit-RE EntityBox; verify multiple connections at one path position and add/remove operations.
- [ ] Save/reopen representative Zones and confirm all edited values and row metadata survive unchanged.



## Camera editor implementation milestone — 2026-12-07

**User-confirmed major milestone: the core/basic Camera Entity editor is complete for this phase.** The user tested the integrated inspector, Drawlists/Loadlists workflows, integrity checks, and payload check and reported that they work well. This does not claim that all Camera Extras semantics or real-time environmental effects are decoded.

### Accepted editor workflow

- The Properties window is organized into Entity Settings, Entity Extras, Details, and Camera tabs. Camera-specific UI remains separate from shared Entity data.
- Entity names are editable in Entity Settings for ordinary Entities; Camera identity is handled through its dedicated Camera controls.
- Shared Entity path positions are editable through the common position workflow, with labeled XYZ fields and position navigation/operations.
- The Camera tab exposes Camera identity, SLST association, Camera path positions, Neighbors, FOV data, Drawlists, Loadlists, and Extras as separate sub-sections.
- Neighbors are edited as position-associated connection records with Flag, Camera, Zone, and Link fields. Preserve the distinction between 0x0109 Neighbors and 0x0176 Camera Path Links; source-confirmed field labels do not mean every runtime Flag/Link combination is fully understood.
- Drawlists and Loadlists remain plain editable text lists, one EID/EName per line. The two lists are presented side by side; position/row navigation and the text-based workflow are retained.
- The Loadlists tab has an explicit Payload camera position selector with the numeric input's own increment/decrement controls and live XYZ context. Duplicate step buttons were removed.
- Drawlist and Loadlist integrity checks, plus Loadlist payload checks, report in the application's existing bottom status bar. Detailed diagnostics remain in Console / Diagnostics. Status feedback is green for clean success, yellow for warnings/attention, and red for errors.
- Payload checking filters a would-be unresolved *T EID warning only when a matching texture chunk is actually present in the NSF. A missing texture still warns; non-texture unresolved EIDs remain warnings.

### Layout and interaction acceptance

- The Camera list editors use a compact side-by-side layout with wrapped metadata and labels so narrow columns remain usable.
- Position context is explicitly labeled and includes the associated XYZ coordinates.
- The Loadlist payload position control sits above the integrity/payload actions and uses the same numeric-input convention as the other Camera position controls.
- Check results use the existing bottom-left application status bar; no additional floating status window is created. The status text has a small left inset from the application border.
- The user accepted the overall Camera tab/list layout and payload-check behavior.

### Remaining Camera scope — Extras

Camera Extras is deliberately **not** marked complete. The property IDs and broad storage types documented earlier are not sufficient to claim runtime semantics. Next work is to investigate the remaining Camera fields (including currently unnamed or partially understood weather/fog/darkening/particles/background/transition-related properties), compare representative real samples, and only then add meaningful labels, controls, or Zone Viewer previews. Preserve unknown values losslessly and do not infer behavior from names alone.

This milestone closes the core Camera/Entity inspector work. It does not close the broader 3D Zone Editor roadmap: complete entity visual coverage/material parity, placement gizmos, Zone structure research, Scenery/Geometry authoring, Type 4 SLST, and other Zone-level systems remain open. See MODEL_EDITOR_ROADMAP.md, section 5 and the post-Camera remaining-work list.
