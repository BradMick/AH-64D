/////////////////////////////////////////////////////////////////////////////////////////////
// Rotors - Simple //////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//A rotor is a hub at a position turning blades of a given size, so its geometry, its blade
//and what it does with the controls are defined together here. Core reads numSimpleRotors
//and loops; nothing downstream indexes by rotor NUMBER.
//
//The simple model works four fixed blade positions and scales by blade count, so the lift
//and drag tables carry what the rotor does rather than deriving it per blade element.
//
//  type         - "main" or "tail". What the rotor IS, so Core never assumes rotor 0 is
//                 the main one.
//  direction    - "ccw" or "cw", seen from above.
//  numBlades    - the four modelled positions are scaled to this.
//  pivot[]      - hub position, {lateral, longitudinal, vertical} in m,
//                 right-positive / nose-positive / up-positive
//  rotation[]   - disc orientation, {pitch, roll, yaw} in deg
//  mastLength   - m along the disc's own up axis, from pivot to hub
//  gearRatio    - rotor to engine shaft; shared with the transmission model
//  torqueTau    - s, torque filter time constant
//  damageRole   - the hitpoint role that destroys this rotor (helisim_hitpoints.hpp). A rotor
//                 that declares none cannot be destroyed.
//
//  BLADE
//  bladeRadius  - m
//  bladeChord   - m
//  bladeMass    - kg, one blade
//
//  DISC TILT - min / mid / max in deg, interpolated from the centred stick. A rotor whose
//  disc does not tilt declares zeroes.
//
//  coneAngle    - deg at full collective. Coning lifts the tips, so the thrust position
//                 moves inboard and the disc carries a vertical arm.
//  pitchLiftCoefTable / rollLiftCoefTable - the cyclic lift coefficient, independent of the
//                 collective's, by stick and airspeed. Main rotor only. This is what makes the fore/aft and left/right blades carry
//                 different lift, so the pitch and roll moments come out of real forces at
//                 real positions rather than being applied as a torque. Core scales both
//                 with collective: see cyclicFade below.
//  gndEffValue  - thrust multiplier with the hub at the ground, fading to 1.0 with it one rotor diameter up.
//                 A rotor that does not sit in ground effect declares 1.0.
//  reacTqScalar - scales the tangential blade drag that produces the yaw reaction. The same
//                 drag drives the transmission, which this does not touch.
//  autoTorque   - autorotation driving torque per fpm of descent. Main rotor only.
//  sideForceCorrection[] - optional, {in-plane airspeed kt, fraction of thrust}: a side force to the
//                 retreating side (left for ccw), no torque - the side force four positions cannot make.
//
//  liftCoefTable / dragCoefTable - rows are the control axis that loads this rotor
//  (collective for a main, pedal for a tail), columns are the airspeeds in the header row,
//  kt. The drag table carries induced and profile together, and its airspeed columns carry
//  how they vary with speed - that is what the transmission feels.

    numSimpleRotors = 2;
    //Cyclic lift coefficients against collective - {scale at the floor, collective at or below
    //which the floor applies, collective at or above which they are full}. The floor is the
    //authority left in an autorotation. 0.20 is taxi power (30% torque), 0.30 is 48% torque.
    //Required with wheels.
    cyclicFade[] = {0.5, 0.20, 0.30};
    //Gross mass the main rotor tables were fitted at - 18,000 lb. Core adjusts lift for weight from it.
    fitGrossMass = 8165; //kg
    //The turn rates, deg/s at full control, the SAS off, at fitGrossMass: pitchRate and rollRate in the main rotor, yawRate, the hover
    //against the torque, in the tail. The tools tune to them, and a held key asks them, a tap a quarter. A new number needs a refit.
    //Core writes them to the RPT beside what is typical of the class, pitch / roll / yaw: cargo 10-20 / 20-40 / 20-40,
    //utility 20-35 / 40-65 / 40-60, light 30-45 / 50-80 / 50-80, attack 35-55+ / 70-110+ / 60-95+.
    rateClass = "attack";
    //Rotor limits, Nr - {normal low, normal high, high rotor, maximum}; below and above normal is transient.
    nrLimits[] = {0.95, 1.05, 1.06, 1.10};
    class SimpleRotors {
        class SimpleRotor01 {
            type             = "main";
            pitchRate        = 80;        //deg/s
            rollRate         = 100;
            direction        = "ccw";
            damageRole       = "mainRotor";
            numBlades        = 4;
            pivot[]          = {0.00, 2.06, 0.000};
            rotation[]       = {0.00, 0.00, 0.000};
            mastLength       = 0.70;      //m
            gearRatio        = 72.291;
            torqueTau        = 0.10;      //s

            bladeRadius      = 7.315;     //m
            bladeChord       = 0.533;     //m
            bladeMass        = 72.108;    //kg

            pitchFlapMin     = -10.0;     //deg
            pitchFlapMid     =   0.0;
            pitchFlapMax     =  20.0;
            rollFlapMin      = -10.5;
            rollFlapMid      =   0.0;
            rollFlapMax      =   7.0;

            coneAngle        = 12.0;  //deg at full collective
            //The cyclic's lift by stick (forward and left +) and airspeed, kt - ratefit.py: one second after full stick it turns at 80 deg/s in pitch and 100 in roll,
            //SAS off, the same at every speed. Flown 2026-12-27.
            pitchLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.1372, 0.1422, 0.1514, 0.1790, 0.1798, 0.1796, 0.1688, 0.1665, 0.1665}
            ,{ 0.00, 0.1372, 0.1422, 0.1514, 0.1790, 0.1798, 0.1796, 0.1688, 0.1665, 0.1665}
            ,{ 1.00, 0.1372, 0.1422, 0.1514, 0.1790, 0.1798, 0.1796, 0.1688, 0.1665, 0.1665}
            };
            rollLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.1093, 0.1097, 0.1111, 0.1067, 0.1048, 0.1028, 0.1039, 0.1052, 0.1052}
            ,{ 0.00, 0.1093, 0.1097, 0.1111, 0.1067, 0.1048, 0.1028, 0.1039, 0.1052, 0.1052}
            ,{ 1.00, 0.1093, 0.1097, 0.1111, 0.1067, 0.1048, 0.1028, 0.1039, 0.1052, 0.1052}
            };
            //With the hub at the ground, gone one rotor diameter up: 1.225 with it 3.75 m up, on the wheels
            gndEffValue      = 1.303;
            reacTqScalar     = 1.00;
            autoTorque       = 0.4064;    //per fpm of descent
            //sidefit.py: hover 3 deg left side low; ball centered from 40 kt, the sideslips in Core's fits/ah64d_targets.txt. Flown 2026-12-27.
            sideForceCorrection[] =
            {
             {  0, 0.02349}
            ,{ 20, 0.07174}
            ,{ 40, 0.05510}
            ,{ 70, 0.05209}
            ,{ 90, 0.05920}
            ,{120, 0.08363}
            ,{140, 0.10206}
            };

            //Fitted by rotortables.py (AIRCRAFT_GUIDE, "Fitting the main rotor tables") at the game's CoM
            //at 18,000 lb: sea level, 15 C, OGE - 18,000 lb 94% at 0.64, 19,200 lb 100%, 20,260 lb 112%,
            //21,000 lb 125% (the peak, 0.766); the AH-64D power curve at 18,000 lb to 130 kt, extrapolated
            //past it. Trims 8.1 deg nose low at 130 kt, 5.6 at 90. Flown 2026-12-27. Full-down
            //collective falls from the 18% idle torque to 0.5% by 60 kt, so power-on autos overrun the engines.
            //------------Coll----0-------10------20------30------40------50------60------70------80------90------100-----110-----120-----130-----140-----150-----160-----180 kt
            liftCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0373, 0.0387, 0.0410, 0.0449, 0.0514, 0.0598, 0.0664, 0.0742, 0.0798, 0.0844, 0.0882, 0.0839, 0.0772, 0.0798, 0.0824, 0.0850, 0.0877, 0.0929}
            ,{0.766, 0.3523, 0.3652, 0.3872, 0.4237, 0.4853, 0.5637, 0.6262, 0.7003, 0.7526, 0.7962, 0.8324, 0.7914, 0.7280, 0.7527, 0.7775, 0.8022, 0.8269, 0.8764}
            ,{0.844, 0.3372, 0.3495, 0.3706, 0.4055, 0.4644, 0.5395, 0.5993, 0.6702, 0.7203, 0.7620, 0.7966, 0.7574, 0.6967, 0.7204, 0.7440, 0.7677, 0.7914, 0.8387}
            ,{0.922, 0.3111, 0.3225, 0.3419, 0.3741, 0.4285, 0.4978, 0.5530, 0.6184, 0.6646, 0.7031, 0.7350, 0.6988, 0.6428, 0.6647, 0.6865, 0.7083, 0.7302, 0.7739}
            ,{1.000, 0.2699, 0.2797, 0.2966, 0.3246, 0.3717, 0.4318, 0.4797, 0.5365, 0.5765, 0.6099, 0.6377, 0.6062, 0.5576, 0.5766, 0.5955, 0.6145, 0.6334, 0.6713}
            };

            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0078, 0.0039, 0.0020, 0.0013, 0.0007, 0.0004, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002}
            ,{0.639, 0.0410, 0.0407, 0.0401, 0.0394, 0.0390, 0.0390, 0.0390, 0.0390, 0.0390, 0.0390, 0.0390, 0.0390, 0.0390, 0.0410, 0.0410, 0.0410, 0.0410, 0.0410}
            ,{0.689, 0.0437, 0.0433, 0.0428, 0.0420, 0.0415, 0.0415, 0.0415, 0.0415, 0.0415, 0.0415, 0.0415, 0.0415, 0.0415, 0.0437, 0.0437, 0.0437, 0.0437, 0.0437}
            ,{0.733, 0.0491, 0.0487, 0.0480, 0.0472, 0.0467, 0.0467, 0.0467, 0.0467, 0.0467, 0.0467, 0.0467, 0.0467, 0.0467, 0.0491, 0.0491, 0.0491, 0.0491, 0.0491}
            ,{0.766, 0.0554, 0.0550, 0.0542, 0.0532, 0.0527, 0.0527, 0.0527, 0.0527, 0.0527, 0.0527, 0.0527, 0.0527, 0.0527, 0.0554, 0.0554, 0.0554, 0.0554, 0.0554}
            ,{0.844, 0.0721, 0.0715, 0.0705, 0.0692, 0.0685, 0.0685, 0.0685, 0.0685, 0.0685, 0.0685, 0.0685, 0.0685, 0.0685, 0.0721, 0.0721, 0.0721, 0.0721, 0.0721}
            ,{0.922, 0.0998, 0.0989, 0.0976, 0.0958, 0.0948, 0.0948, 0.0948, 0.0948, 0.0948, 0.0948, 0.0948, 0.0948, 0.0948, 0.0998, 0.0998, 0.0998, 0.0998, 0.0998}
            ,{1.000, 0.1441, 0.1429, 0.1410, 0.1383, 0.1369, 0.1369, 0.1369, 0.1369, 0.1369, 0.1369, 0.1369, 0.1369, 0.1369, 0.1441, 0.1441, 0.1441, 0.1441, 0.1441}
            };
        };

        class SimpleRotor02 {
            type             = "tail";
            yawRate          = 60;        //deg/s, one second after full pedal
            direction        = "ccw";
            damageRole       = "tailRotor";
            numBlades        = 4;
            pivot[]          = {0.00, -6.98, -0.075};
            rotation[]       = {0.00, 90.00,  0.000};
            mastLength       = -0.87;     //m
            gearRatio        = 14.90;
            torqueTau        = 0.10;      //s

            bladeRadius      = 1.402;     //m
            bladeChord       = 0.253;     //m
            bladeMass        = 5.131;     //kg

            //The tail disc does not tilt - pedal changes its pitch, not its plane.
            pitchFlapMin     = 0.0;
            pitchFlapMid     = 0.0;
            pitchFlapMax     = 0.0;
            rollFlapMin      = 0.0;
            rollFlapMid      = 0.0;
            rollFlapMax      = 0.0;

            coneAngle        = 0.0;
            gndEffValue      = 1.0;
            reacTqScalar     = 1.00;
            autoTorque       = 0.0;

            //tailfit.py, 18,000 lb, sea level, 15 C: the pedal at its stop has an OGE hover turning 60 deg/s against the torque one second later, SAS off, the author, 2026-12-27; at 21,000 lb it sits on 0.42 left. Level flight: 0.30 left in the OGE hover,
            //0 at 90 kt, 0.25 left at 140. Zero pedal cancels the fly torque on the ground, the collective full down. Full
            //right is on the line through full left and zero. Flown 2026-12-27.
            liftCoefTable[] =
            {
             {"A/S",       0,      10,      20,      30,      40,      50,      60,      70,      80,      90,     100,     110,     120,     130,     140}
            ,{-1.00,  0.9348,  0.9762,  0.9865,  0.9766,  1.4291,  0.9566,  0.9586,  1.0303,  1.0292,  1.1163,  1.0703,  1.1337,  1.2687,  1.4897,  1.3244}
            ,{ 0.00,  0.0609,  0.0924,  0.1139,  0.1223,  0.2149,  0.1356,  0.1289,  0.1373,  0.1242,  0.1251,  0.0762,  0.0431,  0.0047, -0.0642, -0.1713}
            ,{ 1.00, -0.8130, -0.7913, -0.7586, -0.7319, -0.9992, -0.6853, -0.7009, -0.7557, -0.7808, -0.8661, -0.9180, -1.0476, -1.2594, -1.6181, -1.6670}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140}
            ,{-1.00, 0.1025, 0.0977, 0.0908, 0.0752, 0.0810, 0.0811, 0.0809, 0.0856, 0.0839, 0.0893, 0.0830, 0.0863, 0.0939, 0.1058, 0.0893}
            ,{ 0.00, 0.0235, 0.0306, 0.0365, 0.0373, 0.0395, 0.0349, 0.0317, 0.0288, 0.0285, 0.0281, 0.0274, 0.0279, 0.0288, 0.0396, 0.0465}
            ,{ 1.00, 0.0198, 0.0241, 0.0275, 0.0297, 0.0315, 0.0245, 0.0225, 0.0204, 0.0217, 0.0227, 0.0217, 0.0225, 0.0233, 0.0323, 0.0389}
            };
        };
    };
