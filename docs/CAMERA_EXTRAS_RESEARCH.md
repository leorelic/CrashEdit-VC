# Camera Extras Research (Crash 2/3)

**Status:** research notes; not a format specification.  
**Scope:** camera-entity Extras/property data only. Ordinary camera-path editing and viewport camera controls are outside this document.

## Current working model

A camera rail is represented using the Crash 2/3 Entity item format. The Extras UI should therefore be treated as a collection of typed fields, not as one opaque blob and not as ordinary camera-path coordinates.

The community Entity format page describes the item as:

- Item header: length at `0x00`, two unknown 32-bit words at `0x04` and `0x08`, field count at `0x0C`.
- Field-info array begins at `0x10`; each field header is 8 bytes.
- Each field header contains: 16-bit type/property ID, 16-bit data offset (relative to 12 bytes from the start of the item), 8-bit flags, 8-bit element size, and 16-bit row count.
- Field data contains a 16-bit element count per row, then 16-bit metavalues per row, then the row data. The row data size depends on element size, element count, and row count.

This gives the editor a useful conceptual structure:

1. **Property / field** — identified by its numeric type ID.
2. **Rows** — described by the field's row count.
3. **Values** — each row has an element count and associated data.
4. **Metavalues** — present in the field-data layout; whether and how they should be edited depends on the property.

Do not collapse property ID, row count, element count, metavalues, and raw values into one generic “value” concept. They are distinct pieces of the serialized structure.

## Camera properties documented by the hacking wiki

The Camera Properties page separates properties into a **first camera item** and a **second camera item**. Preserve that distinction in the research and UI until the underlying item relationship is verified from source/sample data.

### First camera item

| Property ID | Wiki label / current interpretation | Documented value shape | Confidence / notes |
|---|---|---|---|
| `0x29` | Camera mode | One 32-bit value; low byte is mode | Documented modes: `01` 3D views, `02` limited-input? platform routes/cutscenes, `03` side view, `04` all-round view/warp rooms, `08` limited-input? transitional space. The question marks reflect the wiki's uncertainty. |
| `0x4B` | Vectors / path | Point count followed by X, Z, Y coordinate triples | This is path data, not an Extras-specific effect parameter. Included here because the camera property page lists it in the same item. |
| `0xC9` | Unknown | Not established | Wiki speculates it may relate to bonus or transportation platforms. Treat as unknown. |
| `0x103` | SLST | EID of accompanying SLST entry | Strong documented association. |
| `0x109` | Path links / neighboring paths and zones | Variable-length 32-bit words | Wiki gives multiple layouts for beginnings, endings, splits, and convergences. The Entity page separately calls this neighbor-camera-rails data and marks it untested. |
| `0x130` | Camera field of view | One 32-bit value | Wiki states default is `0x120`. Keep raw integer visible until unit/scale behavior is verified. |
| `0x162` | Unknown | Not established | Wiki suggests it may be an ID that increases through the level; unconfirmed. |
| `0x16D` | Camera-path related | Not established | Unknown. |
| `0x173` | Camera path number in zone | One 32-bit value | First path is numbered 0. |
| `0x174` | Camera path item number | One 32-bit value | Wiki reports values 0, 1, or 2. |
| `0x176` | Camera path number of links | Multiple 32-bit words / counts | Wiki documents a point-count-minus-one and beginning/end link counts, but the displayed layout is not fully self-consistent. Verify against samples before decoding or writing. |
| `0x1AA` | Camera-path related | Not established | Unknown. |

### Second camera item

| Property ID | Wiki label / current interpretation | Documented value shape | Confidence / notes |
|---|---|---|---|
| `0x1FA` | Camera-path backgrounds | Versioned/count-prefixed ABGR color sets | The wiki describes one, two, or three color-set layouts, with path-point indices selecting where later sets begin. Preserve raw words and original ordering until each variant is sample-verified. |

For `0x1FA`, colors are stored as `AABBGGRR` words (alpha, blue, green, red byte order). The described variants use a division/count value and, for multi-set variants, path-point indices marking transitions. The wiki's prose contains a small ambiguity around the “division” values; do not normalize or rewrite these fields based only on the prose.

## Other entity fields relevant to camera rails

The general Entity page also documents these field IDs:

- `0x118`: Misc Settings 1 — unknown purpose.
- `0x13B` / `0x13C`: Draw List A / B — lists affecting entity despawn/spawn while the camera is in the zone. Their roles reverse when the camera travels backwards.
- `0x208` / `0x209`: Load List A / B — EIDs to load / deload while the camera is in the zone.
- `0x277`: Misc Settings 2 — described as affecting object DDA behavior or other settings; not a camera-only meaning.
- `0x287`: Victim — entity IDs destroyed on certain occasions.
- `0x288`: Section ID — checkpoint / level-section tracking.
  
These are useful context for camera-zone behavior, but they should not all be assumed to be camera-only fields. Some are general entity fields also used by regular objects.

## Implications for the Camera Extras editor

The safe editor model is **property → rows → values**, with the raw property ID retained as the stable identity.

- Allow adding/removing a property field without changing unrelated fields.
- Allow adding/removing values/rows within a selected property, but make the exact operation depend on the field's row/element structure; do not treat every property as a flat list of interchangeable integers.
- Show the numeric property ID even when a friendly label is known.
- Unknown IDs must remain visible and editable as raw data, not discarded or silently reinterpreted.
- Unknown fields should round-trip byte-for-byte where possible.
- Known fields should initially retain raw integer/hex editing as a fallback. Add specialized editors only where the data shape and semantics are sufficiently supported.
- Preserve metavalues and header metadata when editing values unless a property-specific rule proves they must change.
- Do not silently synthesize required properties, reorder fields, normalize unknown values, or change the camera path/SLST data as a side effect of Extras editing.
- Keep the first-item and second-item property groups distinct in the UI until the actual serialization relationship is confirmed.

This aligns with the user's requested workflow: manage the properties present on a camera entity, add/remove properties, and add/remove the values belonging to each property, while keeping unrelated camera/path behavior untouched.

## Evidence gaps / next validation

The wiki is community research, not authoritative source documentation. The following require direct comparison with CrashEdit-RE source and real NSF/NSD samples before implementing semantic editors or write-time normalization:

1. Confirm how the two camera-item groups map to the actual entity/item structures and how CrashEdit-RE exposes them.
2. Confirm the exact meaning of the field-info offset base and the interaction of row counts, element counts, metavalues, and element size against serialized camera entities.
3. Compare known property IDs and unknown IDs across multiple camera entities, including the available `S000000E.NSF` / `.NSD` sample.
4. Verify `0x109` and `0x176` link layouts for straight connections, branches, merges, and cross-zone links.
5. Investigate `0xC9`, `0x162`, `0x16D`, and `0x1AA` by controlled value comparisons across cameras/levels.
6. Verify `0x1FA` background variants and path-point transition behavior in-game.
7. Verify the `0x130` FOV default and scale in actual camera behavior.

Until these checks are complete, classify wiki descriptions as **community-documented**, not source-confirmed or sample-confirmed. Keep unknown fields loss-preserving.

## Sources

- Crash Bandicoot Hacking Wikia, [Camera Properties Crash 2/3](https://crash-hacking.fandom.com/wiki/Camera_Properties_Crash_2/3) — camera-specific property IDs and the current interpretations above. Community-maintained and partly marked TBD.
- Crash Bandicoot Hacking Wikia, [Entity](https://crash-hacking.fandom.com/wiki/Entity) — generic Crash 2/3 entity field structure and general field IDs.
- Crash Bandicoot Hacking Wiki, [Zone](https://wiki.cbhacks.com/w/Zone) — zone header context, including camera-path count and entity count.
- Crash Bandicoot Hacking Wiki, [Entry](https://wiki.cbhacks.com/w/Entry) — ZDAT/Zone entry context.

---
*Last updated: 2026-12-08. This document records research only; it does not authorize or describe code changes.*
