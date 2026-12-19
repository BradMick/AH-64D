# AH-64D flight model - status

Where the refit for HeliSim Core 1.6.2 is, what is open and what is next. The order is HeliSim Core's
`docs/AIRCRAFT_GUIDE.md`, "Refitting an aircraft, start to finish". The record is `python/dev/fits/ah64d.txt` there.

Branch `helisim-core-1.6.2`. Needs HeliSim Core 1.6.2.0, not released yet: the two ship together.

## Where it is

| Stage | Work | State |
|---|---|---|
| A | The pack brought to Core 1.6.2 | Written 2026-12-16, `hemtt check` clean, flown the same day |
| B | The airframe: inertia, cone, surface scales, front drag | Written 2026-12-16, flown the same day: NASA's inertia, then the surface scales 0.78 wings, 0.586 stabilator, 0.69 fin. The 0 ft front drag, now 1.300, is solved with the main rotor for NASA's 9.1 deg nose low at 129 kt; the rows above it are solved on it against the max range chart. `coneAngle` is 12 and the mast is as drawn, the author's. The stabilator's schedule carries its own speeds; its angles are the real aircraft's and are not to be changed. No downwash table |
| C | The targets: 60 pitch / 60 roll / 40 yaw, deg/s, each within 5%; held keys 45 / 45. Level flight at the expected pedal, 0.60 left in the hover to 0.28 right at 90 kt. Sideslip, ball centered and wings level from 20 kt: +20 at 20 kt, +15.5 at 40, 2.5 at 70 kt rising to 3.3 at 140 (2026-12-19) | The author's, 2026-12-18, after 70 / 80 flew about 20% too hot (record 26, 27). Were 70 / 80 / 40 with 0.33 left in the hover |
| D (2026-12-18) | The fit again at 60 / 60 / 40, from the flown 19:16 tables (record 27) | Started over 2026-12-19 from D1 on the flown 3fabbac95 rotor file, for the new sideslip targets, every tool wings level from 20 kt. The earlier 60 / 60 cyclic, rotor and side force pastes are set aside (on them step 4 failed at 40 kt). NOT FLOWN |
| D | The fit, steps 1 to 12 | Run in full at 70 / 80 / 40, 2026-12-16, the tail too (record 23). Flown 19:34 and accepted. In the rig: 68 to 72 deg/s in pitch, but 78 to 81 aft at 20, 130 and 140 kt, 78 to 81 in roll, 38 to 40 on the pedals past the hover. Full aft with the collective down is 94 in the hover, 53 to 68 from 20 to 120 kt, 38 at 130 and 15 at 140: under the 90 / 100 build's at every speed. The gains on the flown ones: pitch x1.14, roll x1.16, yaw x2.14. Held keys 53 / 60 / 30. Built 19:07 with HeliSim Core |
| F | The flight | Flown 2026-12-16 16:56 at 120 / 120 / 60, then 18:17 at 90 / 100 / 60: **too hot both times**, the pedals at speed above all (record 21, 22). The 19:07 build at 70 / 80 / 40 flew 19:34: **good, accepted**. The author finds the rate at higher speed still a bit aggressive, but manageable (record 23) |

## Open

- **The pedals' zero is on the expected pedal: flown 2026-12-17 and accepted** (record 25, `Arma3_x64_2026-12-17_10-03-35.rpt`). It replaces the fly torque zero flown that morning (record 24,
  `Arma3_x64_2026-12-17_08-21-54.rpt`). All three tail rows are solved again by HeliSim Core's `tailfit.py`; no gain changed. In the rig full pedal is 39 to 40
  deg/s each way from 20 to 140 kt, right at 20 kt 66 before. A quarter of right pedal at 40 kt is 6, was 32; half is 13, was 37.
  Level at 98 kt the pedal is 0.24 right, 0.27 in the rig. Not flown: full pedal held, right pedal at 40 to 70 kt, a held pedal key in the hover.
- **The airstart: fixed and flown 2026-12-17, in the air and on the ground.** Placed in the air, the aircraft started with both
  engines off, no rotor speed and the collective down, and fell. Flown twice from about 131 ft, 2026-12-16 (`Arma3_x64_2026-12-16_21-40-38.rpt`): 4,822 ft/min down
  after 2.7 s. HeliSim Core started an aircraft running only without systems (`useSystems = 0`).
  **Changed 2026-12-17:** Core now does it with systems too, and here the battery switch declares `running = 1`, so it is on.
  In the air the parking brake is released; on the ground it stays set. Flown in the air (`Arma3_x64_2026-12-17_05-07-14.rpt`), placed at
  144 ft: both engines on, 97% torque and 101% rotor from the first row, steady for 12 s, the buses and hydraulics up. It came down at
  434 ft/min from the first row until the collective moved: the trim holds the sink it finds, it does not stop it. Core now starts it
  level, with forward speed when it is too heavy to hover: flown the same day at 9,039 kg (`Arma3_x64_2026-12-17_07-40-44.rpt`), level
  at 20 kt and 99.6% torque.
  On the ground, Hot Start ticked in the editor with a player aboard, it starts running: flown 2026-12-17
  (`Arma3_x64_2026-12-17_12-00-23.rpt`), 101% rotor and 19% torque at the first row.
  **Bug to fix, in HeliSim Core:** placed in the air with nobody aboard, the aircraft goes on the ground after a second, but running and
  not cold (2026-12-17). What is known is in HeliSim Core's `docs/AIRCRAFT_GUIDE.md`, "Spawned in the air with nobody aboard".
- **The frame rate has dropped: set aside, and not HeliSim's.** The author sees the frames rise whenever the MPDs are out of view. In the
  20:57 flight, 2026-12-16, a frame took 35.3 ms: 11.7 HeliSim Core, 6.2 the pack's timed work (`packMs`), 17.5 everything else, the
  MPDs' drawing in it (means). To look at first: `fza_mpd_fnc_htmlPreload` holds six browser pages open on each MPD, and each MPD's own
  display has one more for the FCR imagery, new on 2026-12-12. Neither has been measured.
- **The stabilator is one surface across both sides.** The guide asks for one a side. HeliSim drives the one surface named
  `stabilator`, so two need a Core change.
- **No AH-64 source** for the fuselage's side force at 90 deg, for its top, for the blade's flapping inertia or for the hubs' stations.
- **`cyclicFade[]` acts on low collective at any height**, and the fitting tools leave it out. Taken as a non-issue until it is
  proven otherwise.
