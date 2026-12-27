/////////////////////////////////////////////////////////////////////////////////////////////
// Flight Controls //////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
    inputLagValue     = 0.95;
    //Auto taxi pitch floor
    autoTaxiPitchFloor = -5.0;    //deg

/////////////////////////////////////////////////////////////////////////////////////////////
// FMC              /////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Field reference: \bmkhs_helisim\fmc.hpp. PID gains {kp, ki, kd, limit}. These are the
//tuning that defines how the aircraft handles - one set does not carry across airframes.
//Every feature works while the flight controls have pressure - primary, or utility down to
//the accumulator - and the computer has DC.
    class FMC {
        class Sas {
            gate[]      = {"bmkhs_fltCtrlsSupplied", "bmkhs_dcBusOn"};
            pitch[]     = {0.007838, 0.0000, 0.00002743, 0.00};
            roll[]      = {0.0132, 0.0000, 0.00004619, 0.00};
            yaw[]       = {0.02561, 0.004283, 0.002166, 0.002523};
        };
        class AttitudeHold {
            gate[]      = {"bmkhs_fltCtrlsSupplied", "bmkhs_dcBusOn"};
            subModes[]  = {"pos", "vel", "att"};
            posPitch[]  = {0.06035, 0.002822, 0.04859, 0.1};     //position / velocity hold
            posRoll[]   = {0.03695, 0.004751, 0.0607, 0.1};
            attPitch[]  = {0.0725, 0.001958, 0.03527, 0.1};
            attRoll[]   = {0.0528, 0.00198, 0.02376, 0.1};
        };
        class AltitudeHold {
            gate[]      = {"bmkhs_fltCtrlsSupplied", "bmkhs_dcBusOn"};
            rad[]       = {0.015, 0.00003, 0.0015, 0.05};
            //Vertical speed damped and an integral that works: holds through a turn, where the attitude hold
            //sits at its authority and the collective is free to pitch the nose
            bar[]       = {0.015, 0.006, 0.015, 0.15};
        };
        class HeadingHold {
            gate[]      = {"bmkhs_fltCtrlsSupplied", "bmkhs_dcBusOn"};
            subModes[]  = {"hdg", "yaw", "trn"};
            hdg[]       = {0.3692, 0.09845, 0.02462, 0.1};
            //Turn coordination. Error is lateral g and the output is clamped to the hold's
            //authority (0.1), so size these against that rather than the +-1 gauge.
            trn[]       = {1.231, 0.2953, 1.478, 0.1};
        };
    };

    //What the keys and the mouse ask, {tap, held} deg/s: held is three quarters of what full control gives,
    //40 / 70 / 45, so a held key stays off the stops
    rateCommandPitch[]    = {15, 30};
    rateCommandRoll[]     = {15, 53};
    rateCommandYaw[]      = {15, 34};
    autoPedalTaxiRate     = 20;       //deg/s a held pedal asks on the wheels
    //Keyboard rate command, sized to this aircraft's control authority: control per deg/s of rate error
    pidRateCommandPitch[] = {0.02351, 0.1176, 0.0002351, 1.0};
    pidRateCommandRoll[]  = {0.0198, 0.09904, 0.0001979, 1.0};
    //Yaw: right pedal has the more travel from the hover's 0.57 left, so the row asks no more of it than left can give.
    //No ki: it only builds on the right, left is on its stop. Flown 2026-12-26.
    pidRateCommandYaw[]   = {0.03692, 0.0000, 0.04308, 1.0};
    //Auto-pedal - the pilot's feet: the limit is the whole pedal (the hover alone takes 0.57 left). Ntt: low enough that
    //the foot keeps up slowing through 40 kt. Aero: the pilot's own pace, the limit over the 0.25 left 140 kt takes.
    //Flown 2026-12-26.
    pidAutoPedalHdg[]   = {0.04922, 0.009845, 0.04922, 1.00};
    pidAutoPedalNtt[]   = {0.03692, 0.009845, 0.07385, 1.00};
    pidAutoPedalAero[]  = {2.953, 9.845, 0.03692, 0.75};
    //Keyboard auto taxi: cyclic per kt of taxi speed error
    pidAutoTaxi[]       = {0.04032, 0.008067, 0.0000, 0.15};
    //Its roll, rolling on the wheels: cyclic per deg/s of roll rate, the limit the most cyclic
    pidAutoTaxiRoll[]   = {0.0000, 0.132, 0.0000, 0.30};
