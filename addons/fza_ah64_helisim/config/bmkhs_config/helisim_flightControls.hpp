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
//kp, ki and kd are for 80 / 100 / 60 deg/s, one second after full control, each way. Yaw x1.0771 on 2026-12-28, the tail's lift in the hover, old over new; pitch and roll as they were, within 0.4%. Flown 2026-12-28
    class FMC {
        class Sas {
            gate[]      = {"bmkhs_fltCtrlsSupplied", "bmkhs_dcBusOn"};
            pitch[]     = {0.00755, 0, 0.00002643, 0.00};
            roll[]      = {0.01351, 0, 0.00004729, 0.00};
            yaw[]       = {0.01445, 0.002417, 0.001223, 0.002523};
        };
        class AttitudeHold {
            gate[]      = {"bmkhs_fltCtrlsSupplied", "bmkhs_dcBusOn"};
            subModes[]  = {"pos", "vel", "att"};
            posPitch[]  = {0.05814, 0.00272, 0.04683, 0.1};     //position / velocity hold
            posRoll[]   = {0.03782, 0.004863, 0.06215, 0.1};
            attPitch[]  = {0.06985, 0.001887, 0.03397, 0.1};
            attRoll[]   = {0.05406, 0.002028, 0.02433, 0.1};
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
            hdg[]       = {0.2083, 0.05556, 0.01389, 0.1};
            //Turn coordination. Error is lateral g and the output is clamped to the hold's
            //authority (0.1), so size these against that rather than the +-1 gauge.
            trn[]       = {0.6946, 0.1666, 0.834, 0.1};
        };
    };

    //A held key and full mouse travel ask the rotors' pitchRate, rollRate and yawRate, a tap a quarter of it: helisim_simpleRotor.hpp
    autoPedalTaxiRate     = 20;       //deg/s a held pedal asks on the wheels
    //Keyboard rate command, sized to this aircraft's control authority: control per deg/s of rate error
    pidRateCommandPitch[] = {0.01133, 0.02266, 0.0001133, 1.0};
    pidRateCommandRoll[]  = {0.01014, 0.02028, 0.0001013, 1.0};
    //Yaw: tuned on loopbench.py for 60 deg/s in the hover, tested again 2026-12-28: 48 left and 37 right after 3.2 s, the SAS in.
    pidRateCommandYaw[]   = {0.03, 0.01, 0.01, 1.0};
    //Auto-pedal - the pilot's feet: the limit is the whole pedal (the hover alone takes 0.30 left). Ntt: low enough that
    //the foot keeps up slowing through 40 kt. Aero: the pilot's own pace, the limit over the 0.25 left 140 kt takes.
    //Hdg: on loopbench.py turns stop and ten taps land; tested again 2026-12-28: every turn stops in 2.1 s, a tap is 1.1 deg.
    pidAutoPedalHdg[]   = {0.03, 0.0075, 0.02, 1.00};
    pidAutoPedalNtt[]   = {0.02083, 0.005556, 0.04167, 1.00};
    pidAutoPedalAero[]  = {1.666, 5.556, 0.02083, 0.75};
    //Keyboard auto taxi: cyclic per kt of taxi speed error
    pidAutoTaxi[]       = {0.03884, 0.007772, 0, 0.15};
    //Its roll, rolling on the wheels: cyclic per deg/s of roll rate, the limit the most cyclic
    pidAutoTaxiRoll[]   = {0, 0.1351, 0, 0.30};
