# Changelog

The AH-64D's flight model on HeliSim Core. The fit itself, with every command and source, is in HeliSim Core's
`python/dev/fits/ah64d.txt`.

## Unreleased - HeliSim Core 1.6.2.0

Needs HeliSim Core 1.6.2.0. On an earlier one the cyclic only tilts the disc. Flown 2026-12-16 at 120 deg/s
in pitch and roll, then at 90 and 100: both too hot. The rates below are the ones flown after that and accepted.

### Flight model
- **Full stick is 60 deg/s in pitch and 60 in roll**, the author's, 2026-12-18, after 70 and 80 flew about 20% too hot; the
  held keys ask 45 and 45, three quarters of it (were 53 and 60). The tables are being fitted again for it from the flown
  ones, in the guide's order, with HeliSim Core's `rotortables.py` now trimming at the pedal that holds the yaw (it held it at
  0 before). The sideslip it is fitted to is new, the author's, 2026-12-19: ball centered and wings level from 20 kt, +20 deg
  at 20 kt and +15.5 at 40, 2.5 at 70 kt rising to 3.3 at 140 (over the YAH-64 test report's figure 23, 2.3 to 3.5 at
  speed; 6 at 40 kt and 2 to 5 from 70 kt before, with no source). Until the fit is done the pack holds the flown tables and gains. NOT FLOWN.
- **The fuselage makes its own pitching and yawing moment**: a CM column on the top and side sets, from the CAMRAD II paper's
  wind tunnel slopes (Table 3, 17 and -20 ft3, read per deg), shaped as the OH-6A's. Flown 2026-12-18 19:16.
- **The cyclic tables and the main rotor's lift and drag tables are solved again** on the fuselage's moments and for the new
  tail rotor, 2026-12-18, the same rates, command and power curve (Core's `fits/ah64d.txt` 26). Flown 2026-12-18 19:16: pitch and
  roll, 70 and 80, about 20% too hot, the author.
- **The tail rotor is fitted again**: the hover trims at 0.60 left pedal (the author's, was 0.33), and full right in the hover is
  reverse thrust, 163 deg/s at 1 s against 55 left. Full pedal 40 deg/s each way from 20 to 140 kt and hot and heavy, as before.
  The side force correction solved again with it. Flown 2026-12-18 19:16.
- **The cyclic's lift is two tables of stick by airspeed**, `pitchLiftCoefTable[]` and `rollLiftCoefTable[]`, in place of
  `pitchLiftCoef` and `rollLiftCoef`, which HeliSim no longer reads. They are fitted so
  full stick gives 70 deg/s in pitch and 80 in roll at every speed: 68 to 72 and 78 to 81 in the fitting tool, but for aft stick at
  20, 130 and 140 kt, 78 to 81. Full aft stick with the collective down gives 94 in the hover, 53 to 68 from 20 to 120 kt, 38 at 130
  and 15 at 140. The old numbers gave 46 to 132: there is less to 70 kt and from 130 up, and about the same between.
- **The inertia is NASA's** (TM 108863): 51,468 pitch, 8,583 roll, 52,581 yaw kg m2, with a 2,150 roll-yaw product.
- **The surfaces are scaled to the real ones**: their areas (USAAEFA 84-10) and the lift of a short span. `dynPressureRatio` is 0.78
  on the wings, 0.586 on the stabilator, 0.69 on the fin.
- **The main rotor's lift and drag tables and the front drag are solved again**: the same power curve, 18,000 lb at sea level, and 9.1 deg
  nose low at 129 kt (NASA TM 108863). The front drag above sea level is solved again against the max range chart.
- **The pedals sit near the real ones in level flight**: 0.33 left in the hover (the author's), 0.18 left at 20 kt and 0.10 right at 40
  (estimates), 0.23 to 0.28 right from 70 to 100. NASA TM 108863, fig 3(f), has 0.30 at 80 kt and 0.28 at 100. Centered on the ground, the collective down, the tail all but cancels the main
  rotor: 0.68 kNm nose right is left. It used to push the nose left with 31.7. Flown 2026-12-17.
- **The tail rotor is fitted for 40 deg/s of yaw each way at full pedal.** In a normal day's hover full pedal gives 57. Three rows: full
  left, 0 and full right. Its `controlMap[]` is gone. Known: part right pedal is weak past the hover, 6 to 9 deg/s at a quarter from
  40 kt up and 13 to 24 at half. Flown 2026-12-17.
- **The side force** is solved again for the real sideslip and the hover's bank.
- **The stabilator follows its schedule above 57.5 kt.** `heliSimStabTable[]` has its speeds in its first row and HeliSim reads
  them there. HeliSim had its own list, one speed short, so each value was flown at the next speed up: at 80 kt, 7.5 deg trailing
  edge down for 5.1. The angles themselves are not changed.

### Flight controls
- **The keys and the mouse ask for the AH-64D's own rates**: `rateCommandPitch[]` {15, 53}, `rateCommandRoll[]` {15, 60},
  `rateCommandYaw[]` {15, 30}, deg/s for a tap and for a held key. On the wheels a held pedal key asks for 20
  (`autoPedalTaxiRate`).
- **The SAS, the holds, the keys and auto pedal are scaled for the stronger controls**: pitch x0.72, roll x0.67, the two heading rows
  x0.70 and the other yaw rows x0.39. Their limits are not changed.
- **The stick and pedals are drawn where the flight model has them.** Full input now reaches the stop from any trim, and
  `fza_anim_fnc_getEffInput` takes the position from HeliSim's `bmkhs_fnc_inputGetInterp`.

### Placed with the engines running
- **The aircraft starts running, in the air or on the ground.** Flown 2026-12-17, both. It started with both engines off, and in the air it fell.
  HeliSim Core 1.6.2 starts the engines, rotor, hydraulics and buses, and in the air trims the controls. The battery switch is on
  (`running = 1` in `helisim_controls.hpp`), and the parking brake is released in the air and set on the ground.
- **Hot Start: a checkbox in the Eden editor.** Ticked, an aircraft placed on the ground with a player aboard starts with its engines
  running. With nobody aboard, or only AI, it starts cold. Off by default. It is HeliSim Core's `edenAttributes.hpp`. Flown 2026-12-17.
- **Spawned in the air with nobody aboard, it goes on the ground, cold**, from HeliSim Core 1.6.2. It fell. Known bug, HeliSim Core's
  to fix: it is on the ground with its engine running, seen 2026-12-17.

### Flight log
- **The pack's own work each frame is timed** in HeliSim's `packMs` column, in three figures: `perFrame` (performance data and the
  rotor animation), `eachFrame` (`fza_ah64_eachFrameArray` and the late one) and `draw3D` (`fza_ah64_draw3Darray` and the slow one).
  Sounds, the TADS cameras and the MPDs' own display handlers are not in it. Flown 2026-12-16.

### Config
- HeliSim Core's headers are 1.6.2.0's.
- `casualModeCom[]` removed: nothing reads it.
- The intro screen asks for HeliSim Core 1.6.2 or later.
- Every table in `bmkhs_config` is in HeliSim's one layout (Core's `python/dev/hpp.py`, 2026-12-19). Only the layout
  changed: each file read back every value the same.
- `helisim_fuselage.hpp` and `helisim_wings.hpp` written again by Core's aerosurface generator from the same `fm.p3d`
  (2026-12-19, the test of its write to a pack): every panel corner the same, and the placement it now records added,
  all zero (`fmPlacement[]` and a `//Placement:` line).
