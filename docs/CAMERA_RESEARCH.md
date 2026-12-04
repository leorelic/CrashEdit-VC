# Zone Camera Entity Research

> Research checkpoint: 2026-12-04  
> CrashEdit-VC source baseline: [`538693e`](https://github.com/leorelic/CrashEdit-VC/commit/538693e903b03c8a2670f3fdf9dda135889a6060) on `cpp-port-foundation`.  
> Reference implementation: [CrashEdit-RE, `airumu/CrashEdit`, branch `t/net9`](https://github.com/airumu/CrashEdit/tree/t/net9).  
> Status: source mapping and editor requirements documented; Camera editor implementation is **not** complete.

This document isolates current Crash 2 Camera-Entity format research from the Zone Viewer renderer work. The Camera editor is a difficult, multi-property authoring task; do not treat a decoded field name as proof that its runtime semantics are fully understood.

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
