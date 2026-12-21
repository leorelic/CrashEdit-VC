# Playtest Game Inspector — Debug Research

**Project:** CrashEdit-VC  
**Branch:** `cpp-port-foundation`  
**Scope:** Crash 2 PAL/NTSC live RAM inspection inside the docked Play window.  
**Primary reference:** User-provided PCSX-HDBG `script.lua` (Crash 2 PAL definitions and formatting).  
**Safety rule:** Inspector telemetry is read-only. Do not port HDBG's coroutine loop that continuously writes game memory.

## Current tested baseline

The user tested the latest Playtest build on 2026-12-20 and confirmed:

- Game tick advances during gameplay and pauses with the game.
- BOXCOUNT now increments correctly by one per broken box after decoding its observed 8.8 representation (/256).
- Player object pointer, EID, state and position are correct.
- Game Objects list matches the HDBG display and must remain unchanged.
- The Play window remains docked beside the 3D Zone Editor. Inspector work must not change Play docking.
- Remaining issues reported by the user: Lives, Aku Aku masks, Wumpa fruit and collected gems do not update correctly; level-box total displays 18944 instead of the expected 74 for Snow Go; current level ID shows 0x00000063 instead of the actual level ID; loaded chunk EIDs are not readable and the chunk view is too verbose.

The most recent source commits for this Inspector pass are:
- `63af444` — corrected Crash 2 globals / chunk fields and removed BOXCOUNTER.
- `96b5d7e` — restored live Game Objects EID/state traversal.
- `c3088a0` — time display, level ID source, Player Spawn removal, inspector subtabs and wrapping.
- `c097e6e` — separate chunk type and decoded EID columns.

These are source changes; do not describe them as runtime-verified until the user tests the new build and CI completes.

## Architecture

- PCSX-Redux remains a separate process.
- The Lua startup script obtains direct RAM access through `PCSX.getMemPtr()`.
- Lua samples read-only telemetry every 100 ms.
- Telemetry is published through the Inspector shared-memory channel using a sequence counter.
- CrashEdit-VC reads that channel live while the emulator runs. No disk snapshots are required.
- The Game Inspector is a pane inside the Play window. Do not change the Play window's dock target or its existing display/input/control behavior.

## Crash 2 global table

The HDBG script selects `c2_sces` for PAL and `c2_scus` for NTSC. Global access is:

```lua
getglobal(i)   = readu32(game.gglobals + 4 * i)
getglobal_s(i) = reads32(game.gglobals + 4 * i)
```

Known bases:
- PAL: `0x8006CE08`
- NTSC: `0x8006CB70`

Crash 2 PAL has 152 globals. Relevant indices and HDBG display types:

| Index | Name | HDBG type | Inspector interpretation |
|---:|---|---|---|
| 0 | LEVEL | level | Level selector/code is in the high byte; use `(raw >> 8) & 0xFF` for the level ID, not CURRENTLEVEL at index 20. |
| 20 | CURRENTLEVEL | hex | Runtime selector; this produced 0x63 in the user's Snow Go test and is not the level ID to display. |
| 24 | LIFECOUNT | number | Signed 8.8; divide by 256. |
| 25 | HEALTH | number | Signed 8.8; divide by 256. User uses this as Aku Aku mask count. |
| 26 | FRUITCOUNT | number | Signed 8.8; divide by 256. |
| 29 | BOXCOUNTER | int | Explicitly hide/remove; not useful for this Inspector. |
| 62 | BOXCOUNT | hex | User runtime test showed +256 per broken box; display signed raw / 256. This is user-confirmed working. |
| 79 | GAMETICK | time | HDBG reports raw ticks and seconds as `raw / 30.0`. Render as elapsed `HH:MM:SS`; the game pauses this counter. |
| 97 | GEMCOUNT | int | Signed integer, no 8.8 conversion according to HDBG metadata. |
| 148 | LEVELBOXCOUNT | int | User's Snow Go test produced 18944, exactly 74 × 256. Display raw / 256 to show the expected 74; keep this marked as an observed runtime interpretation pending broader level checks. |

HDBG's generic global formatter uses:
- `number`: signed value / 256
- `gool int`: signed value >> 8
- `gool hex`: raw value >> 8
- `hex`: raw 32-bit hex
- `int`: signed value
- `time`: raw value and raw / 30.0 seconds
- `level`: character/index from raw >> 8

### Camera-related globals: `CAMERAPROPS` observations (2026-12-21)

The user is investigating the seven camera-related globals in the Play Game Inspector's **Camera Monitor**. The following are direct in-game observations reported by the user; they are not yet source-decoded or independently reproduced. Preserve the raw values and observed context without treating individual bits as confirmed semantic flags.

| Raw `CAMERAPROPS` value | User-observed context |
|---:|---|
| `0x00000000` | At the start of a level. |
| `0x00000800` | Entering the snowy field in Snow Go where footprints are expected. |
| `0x00001800` | Both footprints and reflection effects are active. |
| `0x00002800` | During the bonus round; returns to `0x00001800` after leaving it. |
| `0x00000810` | During rain/snow weather. |
| `0x00001810` | Footprints/reflection context with rain/snow weather active. |
| `0x00200090` | A different level with fog/darkness and rain. The user's screenshot of the live Camera Monitor shows this exact raw value. |

#### Bit-pattern arithmetic (not semantic decoding)

The values can be decomposed arithmetically:

- `0x1800 = 0x0800 + 0x1000`
- `0x2800 = 0x2000 + 0x0800`
- `0x0810 = 0x0800 + 0x0010`
- `0x1810 = 0x0800 + 0x1000 + 0x0010`
- `0x00200090 = 0x00200000 + 0x00000080 + 0x00000010`

Earlier tentative interpretations were:
- `0x0800`: possibly related to footprints.
- `0x1000`: possibly related to reflections.
- `0x2000`: possibly related to bonus-round state.
- `0x0010`: possibly related to rain/snow weather.

These are hypotheses based on correlations in the observed scenes, **not confirmed bit meanings**. The newly observed `0x00200090` shows that additional higher/lower bits occur in another environment. In particular, do not assume `0x00200000` means fog/darkness or `0x80` means rain: the screenshot only establishes that `0x00200090` was present in a level the user described as having fog/darkness and rain.

#### Suggested controlled tests

Use the Camera Monitor's live global editing to change one bit at a time while keeping the other bits unchanged, then record:
- the original value and edited value;
- the level/area and active environmental effects;
- the immediate visual/gameplay result;
- whether the game overwrites the edited value on the next update, transition, or state change.

Start with reversible tests of `0x00200000`, `0x80`, and `0x10` in the level where `0x00200090` was observed. Do not assign semantic names to these bits until controlled tests or source evidence support them.

**Evidence label:** user-reported, game-observed correlation. No individual `CAMERAPROPS` bit has been source-confirmed or conclusively game-verified yet.

### Unresolved globals

The current Inspector samples indices 24, 25, 26 and 97 from the correct PAL/NTSC global bases using signed 32-bit reads, and formats the first three as 8.8 values. Despite matching HDBG's metadata, the user reports that Lives, Health, Fruit and Gems still do not update. Do not claim these are fixed. Next diagnostic step is to expose/compare the raw values read by CrashEdit-VC against the same indices in HDBG during the same gameplay session, then verify region selection and live address mapping. Do not change indices or offsets speculatively.

## Player object

Known pointer addresses:
- PAL player pointer: `0x8006CDA8`
- NTSC player pointer: `0x8006CB10`
- PAL object lists: `0x8006CDB0`
- NTSC object lists: `0x8006CB18`

Crash 2 object offsets:
- GOOL pointer: object + `0x10`
- state: object + `0x1C`
- procedure data base: object + `0x40`
- position X/Y/Z: procedure fields 8/9/10 (offsets +`0x60`, +`0x64`, +`0x68`), signed 32-bit 8.8 values.
- GOOL EID: `readU32(readU32(object + 0x10) + 4)`, decoded with the EID charset routine below.
- Spawn field 29 is intentionally not shown in the UI; user confirmed it adds no useful information.

The player pointer, EID, state and position have been confirmed correct by the user. Preserve these fields.

## Game Objects traversal

Keep this implementation unchanged unless a regression is reported. It mirrors HDBG's recursive object-list traversal:
- Eight object-list heads at `objectLists + listIndex * 8 + 4`.
- Child pointer: procedure field 3.
- Sibling pointer: procedure field 2.
- GOOL pointer at +`0x10`; state at +`0x1C`; spawn at procedure field 29.
- Current traversal is bounded by depth 32, 97 objects, visited-pointer detection and PS1 RAM range/alignment checks.
- The user explicitly confirmed the displayed Game Objects rows, EIDs and states match HDBG.

## EID decoding

The HDBG EID alphabet is:

```lua
local eid_charset = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_!"
```

Five 6-bit character indices are extracted from bit positions 25, 19, 13, 7 and 1, then offset by one for Lua's 1-based string indexing:

```lua
for shift = 25, 1, -6 do
  local index = ((value >> shift) & 0x3F) + 1
  name[#name+1] = charset:sub(index, index)
end
```

This routine is already used for Player and Game Objects EIDs and has been confirmed correct there. Reuse the same decoder for loaded chunk EIDs rather than inventing a second format.

## Loaded chunk/page slots

Crash 2 page-system bases:
- PAL: `0x80067820`
- NTSC: `0x80067588`

HDBG reads the page-slot count at `pageSystem + 40`. Each slot is 44 bytes, beginning at `pageSystem + 44 + index * 44`.

Relevant offsets:
- +0: chunk pointer
- +4: signed 16-bit page state (HDBG formats as four-digit hex)
- +6: unsigned 16-bit RW
- +8: signed 16-bit page index
- +10: unsigned 16-bit request count
- +20: CID
- +24: page EID field
- +28 / +32: additional fields

The page EID field at +24 is not the same thing as the EID used in the HDBG chunk-load hook. The authoritative loaded chunk identity is read through the chunk pointer stored at slot +0:
- chunk type: unsigned 16-bit at `chunkPointer + 2`
- chunk ID: 32-bit at `chunkPointer + 4`
- if type == 1, decode the chunk ID as an EID using `eidToName`; other chunk types should remain numeric/hex IDs.

HDBG's chunk-load hook follows exactly this pointer/type/ID path. Do not decode the page-slot +24 field as though it were necessarily the loaded chunk EID.

The Inspector now presents a condensed table with slot, page, state, RW, request count, CID, type and loaded EID. User runtime verification of decoded chunk EIDs is still pending.

## Inspector UI

- Inspector stays within the Play window, beside the game viewport.
- Sections are separate subtabs: Overview, Global Monitor, Camera Monitor, Globals, Player, Game Objects, Loaded Chunks.
- Dynamic values and object rows use wrapped text; chunk slots use a compact table.
- Game time is converted from 30 ticks per second to `HH:MM:SS`.
- Player Spawn is omitted.
- Keep Game Objects content unchanged.
- Do not alter Play docking, game viewport sizing/aspect ratio, input bindings, pause/resume, reset or audio controls as part of Inspector work.

## Next verification checklist

1. Build/CI passes on Windows, Linux and macOS.
2. In Crash 2 PAL Snow Go, confirm level ID is the expected level identifier (not CURRENTLEVEL 0x63).
3. Confirm game time advances at the expected rate and remains paused when the game is paused; check minute/hour rollover.
4. Compare raw Lives/Health/Fruit/Gem globals with HDBG while collecting fruit, losing lives, gaining/losing Aku Aku masks and collecting a gem.
5. Confirm Level box total displays 74 for Snow Go and check at least one other level before treating /256 as universal.
6. Confirm loaded chunk EIDs match HDBG chunk-load output and that the condensed table remains readable.
7. Reconfirm Game Objects still match HDBG and the Play window remains docked as before.
