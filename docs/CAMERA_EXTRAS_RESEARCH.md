# Camera Extras Research

**Scope:** Camera entity **Extras tab only**  
**Research baseline:** `cpp-port-foundation` at `81b1567e908db769e8ba7e933aa7bde336b25320`  
**Status:** Ongoing research and editor specification. The Camera Extras popup has received a limited research-label/annotation update on `cpp-port-foundation`; semantic decoding and broader editing changes remain pending review.

> This document deliberately excludes regular Camera path editing: positions, neighbors, camera paths, FOV/timelines, and their existing controls are already covered by the editor. It also excludes unrelated entity, Geometry, Scenery, Zone Viewer, and Animation Viewer work except where a verified Camera Extra is shown to affect Zone rendering.

## 1. Goals

Camera Extras has two complementary goals:

1. **Generic fallback editor:** allow users to inspect and safely edit the property records attached to a Camera entity even when their meaning is unknown.
2. **Semantic research:** determine what each property and each individual value means, including valid ranges, bitfields, units, references, interactions, and effects on the game/Zone rendering.

The generic editor must not depend on decoding being complete. Unknown properties must remain editable as raw structured data.

## 2. Explicit change boundary

When implementation is separately approved, changes are limited to:

- The Camera entity's **Extras tab** and code directly required to support its property-management UI.
- The smallest necessary entity-property serialization/read-write support, only where required for correct Extras editing.
- Zone Viewer rendering only for environmental effects whose Camera Extra semantics have been researched and agreed upon, as a separately scoped implementation step.

Do not modify:

- Regular Camera path, position, neighbor, FOV, timeline, Drawlist, or Loadlist UI/logic.
- The dedicated Animation Viewer or its source.
- Geometry/Scenery rendering or editing.
- Unrelated entity properties, tabs, inspectors, application status/diagnostics, or general UI styling.
- Other systems merely because they share property infrastructure.

No code changes are part of the current research/documentation task.

## 3. Current Extras inventory

The current C++ implementation in `src/ui/editor_ui.cpp` contains a fixed list of 23 property IDs in the Extras tab. The labels below are the labels currently presented by the UI; a label is not proof that the property's complete semantics are known.

| Current group | Property ID | Current UI label |
|---|---:|---|
| Camera 1 | `0x162` | Field `0x162` (unknown) |
| Camera 1 | `0x16D` | Setting (meaning/values unknown) |
| Camera 1 | `0x198` | Warp_Secret / receiving-camera warp configuration (user-observed lead) |
| Camera 1 | `0x1A8` | Warp flag (user-observed lead) |
| Camera 1 | `0x1AA` | Field `0x1AA` (unknown) |
| Camera 1 | `0x27F` | Scenery updates |
| Camera 2 | `0x119` | Panning (lead; Extras semantics unconfirmed) |
| Camera 2 | `0x131` | Field `0x131` (unknown) |
| Camera 2 | `0x16E` | Field `0x16E` (unknown) |
| Camera 2 | `0x183` | Field `0x183` (unknown) |
| Camera 2 | `0x185` | RainDark (user-observed label; partial script evidence) |
| Camera 2 | `0x186` | Water settings (unverified lead) |
| Camera 2 | `0x1B5` | Rain/precipitation parameters (user-observed lead; exact meaning unknown) |
| Camera 2 | `0x1B6` | Rain/precipitation parameters (user-observed lead; exact meaning unknown) |
| Camera 2 | `0x1B7` | Field `0x1B7` (unknown) |
| Camera 2 | `0x1B8` | FX control (unverified lead) |
| Camera 2 | `0x1DE` | Fog distance (unverified lead) |
| Camera 2 | `0x1F9` | Field `0x1F9` (unknown) |
| Camera 2 | `0x1FA` | Distant base/background color (user-observed lead; encoding unknown) |
| Camera 2 | `0x252` | Field `0x252` (unknown) |
| Camera 2 | `0x254` | Field `0x254` (unknown) |
| Camera 2 | `0x297` | Mirrors |
| Camera 2 | `0x2AA` | Stars |

**Important:** “Camera 1” and “Camera 2” are the existing UI's grouping labels. Do not infer that they are two different camera path formats or that the group labels establish property semantics.

## 3.1 Original CrashEdit-RE saved-data observations (user-reported, 2026-12-17)

The user inspected Camera Extras saved in the original CrashEdit-RE and reported the following observations. These are valuable **original-editor/sample observations**, but the underlying raw records and in-game behavior have not yet been independently inspected in this repository. Preserve the reported terminology and uncertainty; do not silently promote these leads to source-confirmed or game-verified facts.

| Property | User-reported observation | Current confidence / open questions |
|---|---|---|
| `0x1A8` | Contains a **Warp** flag. Assigning it to a Camera allows the player in that Zone to be warped into another Zone. | Strong lead from saved original-editor data. Determine exact flag value/bit, trigger conditions, destination reference, and whether the property contains anything beyond the Warp flag. |
| `0x198` | Contains **Warp_Secret** Entity or Warp flag in a collision's coordinates. It must apply to the **receiving Zone's Camera**, not the Camera in the source Zone containing the entity/collision. | Important source/destination relationship lead. Establish the exact record and how the source entity/collision identifies or activates the receiving Camera. Do not conflate this with `0x1A8`. |
| `0x185` | Original CrashEdit-RE displays the name **RainDark**. User suspects it combines the flags for a very dark Zone and rain. | The name is a direct editor observation; the combined semantics remain a hypothesis. Earlier script leads for bits `0x20`, `0x04`, and mask/value `0x0B` must be checked against exact script operations and actual values before assigning darkness/rain meanings. |
| `0x1B5` / `0x1B6` | May control how much rain falls and/or its speed. User is unsure whether the same properties also apply to snow. | Precipitation-control lead only. Determine each property's structure and whether the pair represents amount, speed, separate emitters/parameters, or another arrangement. Compare rain and snow levels before generalizing. |
| `0x1FA` | Supposedly controls the Zone's base color in the distance, in places/times where the skybox is not rendered. | Distant-background-color lead. Determine color encoding, channel order, number of colors/rows, and conditions under which the fallback color is used. |

### 3.3 Crash Bandicoot Hacking Wiki cross-check (2026-12-18)

Checked the Crash Bandicoot Hacking Wiki, especially [Zone](https://wiki.cbhacks.com/w/Zone), plus targeted searches for `0x1A8`, `0x198`, `Warp_Secret`, and camera properties.

Findings:
- The Zone article documents the Zone header's neighboring-zone EID list and explains that camera paths can connect to paths in neighboring Zones. This establishes that cross-Zone relationships are a normal part of the level's topology.
- The article does **not** document Camera Extra property IDs `0x1A8` or `0x198`, nor the semantics of the values observed in the user's `0x1A8` screenshot.
- No wiki result located defines `0x08010100` or `0x10`.
- Do not conflate documented neighboring camera-path links with the user's observed Warp transition: they are related concepts at the Zone level, but no evidence found establishes that `0x1A8` uses the camera-path neighbor structure.

Conclusion: the wiki provides useful Zone-topology context, but no direct decoding evidence for `0x1A8`. Its semantic status remains unresolved beyond the user's sample-based identification as source-side Warp configuration and CrashEdit-RE's broad `transitions` label.

### 3.2 First structural decode of the known `0x1A8` example (2026-12-18)

The user supplied an original CrashEdit-RE screenshot of the level file `brightmoonlight.NSF`. In that example, Zone `03_qZ` contains property `0x1A8`, while the receiving Zone `00_yZ` contains `0x198`. The user identifies this as a known warp link from `03_qZ` to `00_yZ`, and reports that the receiving-side `0x198` displays the arrival coordinates.

The screenshot's selected `0x1A8` record reports:

- Type: `3`
- Element size: `4`
- Row count: `1`
- Sparse: `false`
- MetaValues: `true`

The original CrashEdit-RE source in this fork confirms that property type `3` is `EntityUInt32Property` (unsigned 32-bit values), with a four-byte element size. Its generic row representation stores an optional signed 16-bit `MetaValue` per row, followed by that row's values.

The current C++ decoder independently implements the same structural interpretation for this property shape: a 16-bit value count, one 16-bit metadata value, alignment to a four-byte boundary, then the declared number of four-byte values.

Reading the raw bytes visible in the screenshot:

| Component | Bytes | Decoded structure |
|---|---|---|
| Value count | `04 00` | 4 values in the single row |
| Metadata | `00 00` | MetaValue = 0 |
| Value 1 | `00 01 01 08` | unsigned 32-bit `0x08010100` |
| Value 2 | `10 00 00 00` | unsigned 32-bit `0x00000010` |
| Value 3 | `00 00 00 00` | unsigned 32-bit `0` |
| Value 4 | `00 00 00 00` | unsigned 32-bit `0` |

This establishes the **storage shape and numeric values** of this particular `0x1A8` example. It does not establish the semantic meaning of either nonzero integer, whether the first integer packs multiple subfields, whether `0x10` is a flag/mask/index, or whether the zero values are unused/reserved. Do not expose these values as editable named flags until further evidence exists.

The original editor's saved-property panel labels `0x1A8` as `(transitions)` and displays the value type as `uint32`. This is useful corroboration of its broad transition-related role, but is not a definition of the individual integers.

**Research limitation:** the private Game Samples repository currently contains only the three NSF/NSD pairs `S000000D`, `S000000E`, and `S000001E`, plus extracted binary entries. It does not contain the screenshot's `brightmoonlight.NSF` or the named `03_qZ` / `00_yZ` pair, so this exact pair cannot yet be independently parsed from the repository. The next decisive comparison requires that sample file (or extracted Zone/entity payloads) and the receiving `0x198` record.

### Warp relationship to investigate

Treat `0x1A8` and `0x198` as potentially complementary but distinct parts of a cross-Zone warp flow:

1. A source-Zone Camera's `0x1A8` may enable/describe the warp behavior that sends the player out of that Zone.
2. A source entity or collision may carry the `0x198` Warp_Secret/Warp reference or marker.
3. The receiving Zone's Camera may carry the corresponding `0x198` configuration that accepts or identifies the incoming warp.

This is a working model derived from the user's observation, not yet a proven data-flow description. Verify it by comparing both ends of a known warp pair, including Camera IDs, property payloads, entity/collision coordinates, and the destination Zone. Record cases where only one side has the property.

## 3.1 Popup update reflecting current research

The Camera Extras popup was updated on `cpp-port-foundation` to make its visible labels and selected-property notes match the conservative evidence status in this document. This is a UI annotation update, not a semantic decoder or a claim that the listed properties are fully understood.

Commits:
- `1c97c56c2bdf53435f8bdbcfcbafe54392284c01` — adds a selected-property **Research status** note and labels the known `0x185` script-linked controls as raw bits.
- `19a63530fe8645005051cc68391d0d0ce54c4e9e` — updates the visible property names to distinguish unknown fields from unverified research leads.

The selected-property note currently records these leads:
- `0x185`: the earlier script inspection reported that DistanceFog/DistanceUnfog set/clear bit `0x20`, NoDarkness clears bit `0x04`, and WaterFXScript modifies mask/value `0x0B`. The latter operation and the individual bit meanings are not decoded here. The popup exposes only raw-bit controls for `0x20` and `0x04`; it does not present them as a complete flag definition.
- `0x186`: “Water settings” remains an unverified label. The popup explicitly warns that its payload and values are not established and must not be inferred from the `0x185` WaterFXScript operation.
- `0x1B5` / `0x1B6`: particle-related labels remain unverified; stored rows and parameter meanings are not decoded.
- `0x1B8`: FX control remains an unverified lead.
- `0x1DE`: fog-distance remains an unverified lead; encoding, units and relationship to `0x185` are unknown.
- `0x1FA`: backgrounds remains an unverified lead; color format, channel order, record layout and Zone relationship are unknown.

Other named entries retain their existing descriptive labels only as leads; the popup's research note clarifies that their record/value semantics still require confirmation. Entries without an evidence-backed name are displayed as unknown fields. The property list still enumerates the entity's actual properties and retains the generic row/raw-data editing path.

**Verification status:** these commits were confirmed on the target branch and only modify `src/ui/editor_ui.cpp`. No build, save/reopen round-trip, or in-game behavior test was performed as part of this UI annotation change. The script operations above are carried forward from earlier source inspection and remain subject to the source re-check described in §7.1.

## 4. Existing C++ property-data foundation

The current source already models decoded entity properties in `src/crash/formats/nsf/nsf_archive.hpp` using `NsfEntityProperty`. Its exposed fields include:

- `id`, `rawType`, `type`, and `elementSize`
- `rowCount`
- `last`, `sparse`, `hasMetaValues`, and `valid`
- `dataOffset` and `dataSize`
- `intValues` and `valueOffsets`
- `rowValueCounts` and `metaValues`
- A separate `positions` collection for position-shaped property data
- An `error` string

The enclosing `NsfEntity` stores its properties in `std::vector<NsfEntityProperty> properties`.

The archive API currently declares:
- `setEntityPropertyInt(... propertyId, valueIndex, value)`
- `setEntityPropertyPositions(... propertyId, positions)`
- `setEntityPropertyPosition(... propertyId, valueIndex, axis, value)`
- `setEntityPropertyRows(... propertyId, propertyType, rows, metaValues)`

This establishes that the C++ layer already has row-aware property representations and a row-setting API. It does **not**, by itself, prove that every property type, sparse layout, metadata arrangement, or unknown byte sequence can be safely round-tripped. Those behaviors must be inspected and tested before the UI relies on them.

### Required source audit before implementation

- Trace property parsing from raw NSF bytes through `decodeZones` and the entity-property decoder.
- Trace how raw property type codes map to `type` and `elementSize`.
- Determine how row counts, per-row value counts, sparse data, metadata, terminators/last markers, and position-shaped data are encoded.
- Trace each setter into serialization and establish which edits can resize records or move subsequent data.
- Determine whether unknown/unrecognized property types preserve original bytes exactly.
- Establish behavior for duplicate property IDs, absent properties, empty rows, zero-value rows, and malformed records.
- Verify save/reopen round trips against representative NSF samples.

Do not assume `intValues` alone represents every property payload.

## 5. Generic fallback editor specification

The intended Extras UI has two levels: a property list and a selected-property editor.

### 5.1 Property list

For the selected Camera entity:

- Enumerate every property actually present on that entity, rather than showing only a hard-coded allowlist.
- Show property ID in hexadecimal and a known descriptive name only where supported by evidence.
- Show the decoded/raw type, row count, and a concise validity/unknown indicator.
- Select a property to inspect and edit it.
- Add a property by explicit hexadecimal ID.
- Remove the selected property, with a clear confirmation where removal is destructive.
- Permit IDs not in the current 23-item list.
- Do not silently add all known IDs to an entity; adding is an explicit user action.
- Handle duplicate IDs according to the verified file format rules. Do not invent uniqueness constraints.

### 5.2 Selected property

Display and allow editing of:

- Property ID.
- Raw type code and decoded type, where known.
- Element size, where meaningful.
- Rows in their original order.
- Per-row values in their original order.
- Per-row metadata when present.
- Sparse/variable row structure when supported by the format.
- Raw/hex representation for unknown or unsupported payload structures.

Actions:
- Add/remove a row.
- Add/remove a value within a selected row.
- Edit a value.
- Edit row metadata where present.
- Preserve row order and value order.
- Preserve unknown fields and bytes unless the user explicitly changes the corresponding data.

### 5.3 Editing and safety requirements

- Keep raw numeric editing available even after semantic controls are added.
- Clearly distinguish decimal, signed, unsigned, hexadecimal, and bitfield interpretations; do not reinterpret raw bits silently.
- Do not coerce an unknown property into a guessed type.
- Do not silently normalize, reorder, truncate, or discard values.
- Validate representable ranges before writing.
- Warn when a requested structural edit cannot be represented without changing the record layout.
- Preserve untouched property payload bytes wherever the format and implementation permit; if exact preservation is not possible, identify that limitation before implementation.
- Save/reopen tests must compare untouched properties and neighboring entity data to ensure no collateral corruption.

### 5.4 Suggested layout

- **Left pane:** compact list of properties present on this Camera entity, with Add and Remove controls.
- **Right pane:** selected property's ID/type summary, row editor, and raw-data view.
- Keep controls visually simple and consistent with the existing Camera editor.
- Avoid displaying a large collection of guessed semantic controls.
- Unknown properties should remain first-class entries, not hidden under an “Other” bucket.

This is a specification for discussion, not a UI implementation or final visual mockup.

## 6. Research ledger: property-by-property

The inventory below separates existing labels/leads from verified field-level meaning. “Unknown” means this research document has not yet established the semantics; it is not a claim that no external research exists.

| ID | Existing UI label / lead | What must be established |
|---|---|---|
| `0x162` | Unnamed field | Type, rows, each value's meaning, references and effects |
| `0x16D` | Setting | Setting modes, valid values, per-value behavior |
| `0x198` | Warp_Secret / receiving-camera warp configuration (user-reported) | Exact record/flag encoding, source-to-destination reference, and why the receiving Camera owns this data |
| `0x1A8` | Warp flag (user-reported) | Exact flag bit/value, trigger behavior, destination reference and relationship to `0x198` |
| `0x1AA` | Unnamed field | Type, rows, values and effect |
| `0x27F` | Scenery updates | Update record structure, referenced resources and behavior |
| `0x119` | Panning | Extras-specific payload semantics; do not reopen existing path/panning controls without evidence this is a distinct property |
| `0x131` | Unnamed field | Type, rows, values and effect |
| `0x16E` | Unnamed field | Type, rows, values and effect |
| `0x183` | Unnamed field | Type, rows, values and effect |
| `0x185` | RainDark (original CrashEdit-RE label; combined rain/darkness meaning hypothesized) | Confirm which bits control rain and darkness, full bitfield, combinations, version/game differences |
| `0x186` | Water settings | Structure, individual values, modes, numeric ranges and rendering/game behavior |
| `0x1B5` | Rain/precipitation parameter (user-reported lead) | Actual type/rows; determine amount, speed, emitter role and whether it applies to rain, snow, or both |
| `0x1B6` | Rain/precipitation parameter (user-reported lead) | Actual type/rows; determine amount, speed, emitter role and whether it applies to rain, snow, or both |
| `0x1B7` | Unnamed field | Type, rows, values and effect |
| `0x1B8` | FX control | Control modes, values, bitfields/references and interaction with other effect properties |
| `0x1DE` | Fog distance | Units, encoding, start/end distances, curves, intensity and interaction with flags/Zone settings |
| `0x1F9` | Unnamed field | Type, rows, values and effect |
| `0x1FA` | Distant base/background color (user-reported lead) | Color encoding, row/set structure, channels, ordering, and conditions for skybox fallback rendering |
| `0x252` | Unnamed field | Type, rows, values and effect |
| `0x254` | Unnamed field | Type, rows, values and effect |
| `0x297` | Mirrors | Modes/flags, parameters, reflected scene scope and rendering behavior |
| `0x2AA` | Stars | Actual property type/row structure, star identifiers/parameters and rendering behavior |

This ledger is intentionally conservative. A UI label or inferred name is not a decoded specification.

## 7. Existing leads requiring verification

These are research leads from inherited source/scripts and earlier investigation. They must be re-opened at the target revision and checked against the actual script contents before being treated as definitive documentation.

### 7.1 Camera flags `0x185`

Original-editor observation: the user reports that original CrashEdit-RE labels `0x185` **RainDark**, and suspects it combines rain and darkness flags. This combined interpretation is not yet confirmed.

Earlier source inspection identified these script operations:

- `DistanceFogScript.cs`: sets bit `0x20` in property `0x185`.
- `DistanceUnfogScript.cs`: clears bit `0x20`.
- `NoDarknessScript.cs`: clears bit `0x4`.
- `WaterFXScript.cs`: applies mask/value `0xB` to `0x185`.

These operations establish useful bit-level leads, but not the complete flag table. In particular, the exact operation used by WaterFXScript must be transcribed from source (set, OR, assignment, or another operation) before inferring independent bit meanings.

Research required:
- Enumerate all scripts and source references that read/write `0x185`.
- Find all observed values across multiple real Camera entities.
- Identify each bit independently, then test combinations.
- Determine whether flags differ by game/version.
- Correlate flags with `0x186`, `0x1B8`, `0x1DE`, Zone header fields, and actual rendered/game behavior.

### 7.2 Warp properties `0x1A8` and `0x198`

The user reports that `0x1A8` contains a Warp flag enabling a player in that Zone to be warped elsewhere. The user reports that `0x198` is associated with a Warp_Secret entity or a Warp marker in collision coordinates, and that its relevant Camera data belongs to the **receiving Zone**, not the source Zone containing the entity/collision. See §3.1 for the tentative cross-Zone flow.

Research required: inspect original saved source/destination Zone pairs, compare both Cameras, identify the exact `0x1A8` flag encoding and `0x198` record layout, and trace the entity/collision reference to the receiving Camera. Do not assume the two properties are interchangeable.

### 7.2 Water property `0x186`

The current UI calls this “Water settings”; a script named `WaterFXScript.cs` also modifies `0x185`. This is not enough to define `0x186`'s internal structure or individual values. Investigate both properties together and avoid conflating the script's flag operation with the water-settings property's payload.

### 7.3 Particle properties `0x1B5` and `0x1B6`

Original-editor observation: the user suspects these properties control rain amount and/or speed, and is unsure whether they also affect snow. This is a new precipitation lead, not a decoded parameter mapping. Compare rain and snow Zones and determine whether values represent density, velocity, separate effect channels, or something else.

Earlier inspection of inherited CrashEdit-RE source suggested different property representations for these IDs. Reconfirm their exact loader classes, row structures and serialization. Do not infer particle semantics from the labels “Particles 1/2”.

For each observed particle configuration, aim to identify:
- Effect/particle identifier.
- Spawn enable/disable state.
- Density or count.
- Intensity.
- Velocity/speed and direction.
- Lifetime/duration.
- Spawn region/position.
- Randomization or variation.
- Any timing, animation, or resource reference.

These are questions to investigate, not claims that all such fields exist.

### 7.4 Fog property `0x1DE`

The label “Fog distance” is a lead only. Establish exact numeric encoding and units, whether it represents one distance or multiple thresholds, whether it controls start/end or a density curve, and how it combines with `0x185` and Zone-level draw-distance/environment data.

### 7.5 Backgrounds property `0x1FA`

Original-editor observation: the user reports that `0x1FA` may set the Zone base color visible at a distance where/when the skybox is not rendered. Verify the rendering condition and color encoding before assigning a semantic editor.

A CBHacks wiki article titled “Camera Properties Crash 2/3” has been identified as a potentially relevant source for this property and background color structures. Reopen and cite the exact article revision/content during the next research pass. Independently validate channel order (including any ABGR/RGBA interpretation), number of records/sets, and relationship to Zone header colors before implementing semantic controls.

## 8. Research sources and verification plan

Use and cross-check the following sources. Keep source-derived facts separate from inference.

1. **CrashEdit-VC source at the research baseline**
   - `src/ui/editor_ui.cpp`: current Extras tab inventory and property drawing.
   - `src/crash/formats/nsf/nsf_archive.hpp`: `NsfEntityProperty`, `NsfEntity`, and property setter declarations.
   - `src/crash/formats/nsf/nsf_archive.cpp`: raw entity/property decoding, property type mapping, row parsing, setters and serialization.
2. **Inherited CrashEdit-RE source**
   - Entity property base classes, row classes, property loaders, and Camera/Entity property UI.
   - For every property ID, identify its exact loader/type and whether its rows are fixed-width, variable-width, sparse, metadata-bearing, or a special structure.
3. **Crash Bandicoot Hacking Wiki / CBHacks**
   - Wiki home: https://wiki.cbhacks.com/
   - Search for Camera Properties (Crash 2/3), Zone format, environmental effects, particles, fog, water, backgrounds and relevant property IDs.
   - Record exact article title, URL, revision/date where available, and the specific statement supported.
4. **Inherited CrashHacks scripts**
   - Search all Zone scripts for reads/writes of each Camera property ID.
   - Record exact operation, masks, constants, and any conditions.
5. **Real NSF/Zone samples**
   - Build a corpus of Camera entities from levels with clearly different weather, fog, water, darkness, background, particle, mirror and star behavior.
   - Record property presence, raw type, rows, metadata and values without modifying samples.
6. **Original-game behavior**
   - Compare controlled changes or known sample configurations in-game where possible.
   - Keep observations reproducible and distinguish visual observation from a proven field mapping.

### Evidence labels

Use these labels for every decoded claim:

- **Source-confirmed:** exact source code demonstrates the field's interpretation or operation.
- **Wiki-documented:** explicitly stated by a cited CBHacks article; not automatically runtime-verified.
- **Sample-observed:** a repeatable correlation across identified real files, but causation may remain unproven.
- **Original-editor-observed (user-reported):** a label, configuration, or behavior the user inspected in original CrashEdit-RE or its saved data; useful primary research input, but not independently reproduced until the raw sample/behavior is examined.
- **Game-verified:** controlled or repeatable original-game behavior confirms the interpretation.
- **Inferred:** plausible interpretation supported by partial evidence; do not expose as a definitive semantic control.
- **Unknown:** not yet established.

A claim may carry more than one label. Record disagreements instead of silently reconciling sources.

## 9. Specific research questions: values, not just property names

The objective is to decode individual contents and relationships, not stop at broad labels.

Examples of the required depth:

### Rain / particle intensity
- Which property enables the effect?
- Which value selects the particle/effect type?
- Is density/count encoded separately from intensity?
- Is speed/velocity independent?
- Are values identifiers, integer quantities, fixed-point values, bitfields, or references?
- Do multiple rows describe separate emitters or parameters of one emitter?
- Does the same configuration behave differently depending on Zone settings or game version?

### Fog
- Which bit enables/disables fog?
- What does `0x1DE` encode exactly?
- Are there start/end distances, density, color, or mode values?
- How does fog interact with Zone draw distance and background colors?

### Water
- Which Camera flags are involved?
- What does `0x186` contribute?
- Are there separate water modes, colors, animation/effect identifiers, or intensity values?
- Does behavior depend on the Zone or level's other resources?

### Backgrounds, darkness, mirrors and stars
- Identify each row/value and its units/encoding.
- Establish ordering and references.
- Determine which settings affect the Camera view versus other game rendering.
- Validate whether a field changes the Zone Viewer appearance and under what conditions.

Do not invent a “rain intensity” field or any other semantic parameter until evidence identifies its actual storage and behavior.

## 10. Proposed research deliverables

Before implementation begins, this document should be expanded with:

- A complete per-property type/loader/row-format table.
- Raw examples from multiple identified Camera entities.
- Confirmed bitfield tables and numeric value/range tables.
- Script references for every known property read/write.
- CBHacks article citations for documented claims.
- A relationship map between Camera Extras and relevant Zone/environment data.
- A list of unresolved questions and the evidence needed to answer each.
- A reviewed generic editor specification and round-trip safety test plan.

## 11. Implementation readiness checklist

- [ ] Confirm the raw property format and every supported type.
- [ ] Confirm preservation/round-trip behavior for unknown property payloads.
- [ ] Confirm duplicate-ID and property ordering rules.
- [ ] Confirm safe add/remove property serialization.
- [ ] Confirm safe add/remove row/value serialization, including sparse rows and metadata.
- [ ] Design the property list and selected-property editor for the Extras tab only.
- [ ] Define raw/hex editing and validation behavior.
- [ ] Define save/reopen and byte-preservation regression tests.
- [ ] Decode individual values for each known effect property.
- [ ] Review the implementation plan with the user before source changes.

**Current decision:** research and specification first. The generic Extras property editor is the fallback editing strategy; semantic decoding proceeds independently and incrementally. No unrelated source changes are authorized.
