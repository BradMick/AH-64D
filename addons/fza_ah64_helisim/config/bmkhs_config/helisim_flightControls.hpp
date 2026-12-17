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
//Scaled 2026-12-16 for the new control power, old over new: pitch x0.55, roll x0.50, yaw x0.326 on the heading rows and
//x0.182 on the rest (HeliSim Core, fits/ah64d.txt 20), flown 16:56. Pitch and roll then x1.15 for the 90 / 100 cyclic (22), flown 18:17.
//Then pitch x1.14, roll x1.16, yaw x2.14 for 70 / 80 / 40 (23), flown 19:34.
    class FMC {
        class Sas {
            gate[]      = {"bmkhs_fltCtrlsSupplied", "bmkhs_dcBusOn"};
            pitch[]     = {0.007211, 0.0000, 0.00002524, 0.00};
            roll[]      = {0.006670, 0.0000, 0.00002335, 0.00};
            yaw[]       = {0.008102, 0.001355, 0.0006854, 0.002523};
        };
        class AttitudeHold {
            gate[]      = {"bmkhs_fltCtrlsSupplied", "bmkhs_dcBusOn"};
            subModes[]  = {"pos", "vel", "att"};
            posPitch[]  = {0.05552, 0.002596, 0.04471, 0.1};     //position / velocity hold
            posRoll[]   = {0.01868, 0.002401, 0.03068, 0.1};
            attPitch[]  = {0.06670, 0.001802, 0.03244, 0.1};
            attRoll[]   = {0.02668, 0.001001, 0.01201, 0.1};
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
            hdg[]       = {0.2093, 0.05581, 0.01395, 0.1};
            //Turn coordination. Error is lateral g and the output is clamped to the hold's
            //authority (0.1), so size these against that rather than the +-1 gauge.
            trn[]       = {0.3895, 0.09348, 0.4674, 0.1};
        };
    };

    //Keyboard rate command, sized to this aircraft's control authority: control per deg/s of rate error
    pidRateCommandPitch[] = {0.02164, 0.1082, 0.0002164, 1.0};
    pidRateCommandRoll[]  = {0.01001, 0.05003, 0.0001001, 1.0};
    pidRateCommandYaw[]   = {0.03116, 0.07790, 0.0003116, 1.0};
    //What the keys and the mouse ask for, {tap, held} deg/s: held is three quarters of full control's 70 / 80 / 40.
    //Flown 2026-12-16
    rateCommandPitch[]    = {15, 53};
    rateCommandRoll[]     = {15, 60};
    rateCommandYaw[]      = {15, 30};
    //A held pedal key on the wheels, deg/s
    autoPedalTaxiRate     = 20;
    //Auto-pedal - the pilot's feet: the limit is the whole pedal (the hover alone takes 0.33 left). Aero: the
    //pilot's own pace, and a limit that keeps a full-power acceleration off the pedal stop
    pidAutoPedalHdg[]   = {0.02791, 0.005581, 0.02791, 1.00};
    pidAutoPedalNtt[]   = {0.04674, 0.01246, 0.01558, 1.00};
    pidAutoPedalAero[]  = {0.9348, 3.116, 0.01168, 0.50};
    //Keyboard auto taxi: cyclic per kt of taxi speed error
    pidAutoTaxi[]       = {0.03708, 0.007420, 0.0000, 0.15};
    //Its roll, rolling on the wheels: cyclic per deg/s of roll rate, the limit the most cyclic
    pidAutoTaxiRoll[]   = {0.0000, 0.06670, 0.0000, 0.30};
