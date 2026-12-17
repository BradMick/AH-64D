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
//  rollLiftCoefTable / pitchLiftCoefTable - main rotor only. The cyclic's lift coefficient by
//                 stick (rows, forward and left +) and airspeed (columns, kt), independent of
//                 the collective's. This is what makes the fore/aft and left/right blades carry
//                 different lift, so the pitch and roll moments come out of real forces at
//                 real positions rather than being applied as a torque. Core scales both
//                 with collective: see cyclicFade below.
//  gndEffValue  - thrust multiplier on the deck, fading to 1.0 by one rotor diameter up.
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
    //Rotor limits, Nr - {normal low, normal high, high rotor, maximum}; below and above normal is transient.
    nrLimits[] = {0.95, 1.05, 1.06, 1.10};
    class SimpleRotors {
        class SimpleRotor01 {
            type             = "main";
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
            gndEffValue      = 1.225;
            reacTqScalar     = 1.00;
            autoTorque       = 0.4064;    //per fpm of descent
            //Cyclic lift by stick (rows) and airspeed, kt. ratefit.py, 70 pitch, 80 roll, 2026-12-16. Aft at 20, 130 and 140 kt is at
            //the least a cell may be: 81, 78 and 80 deg/s (fits/ah64d.txt 23). Flown 2026-12-16
            pitchLiftCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, 0.2139, 0.0020, 0.1566, 0.1375, 0.1934, 0.0751, 0.1484, 0.0020, 0.0020}
                        ,{ 0.00, 0.0848, 0.0020, 0.1326, 0.1375, 0.1934, 0.0751, 0.1484, 0.0020, 0.0020}
                        ,{ 1.00, 0.0848, 0.1428, 0.1326, 0.1647, 0.2568, 0.3443, 0.4643, 0.6571, 0.6144}
                        };
            rollLiftCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, 0.0799, 0.0739, 0.0738, 0.0852, 0.1202, 0.1254, 0.1988, 0.2362, 0.2764}
                        ,{ 0.00, 0.0799, 0.0739, 0.0738, 0.0852, 0.1202, 0.1254, 0.1988, 0.2362, 0.2600}
                        ,{ 1.00, 0.1089, 0.1032, 0.0978, 0.1046, 0.1373, 0.1449, 0.2069, 0.2387, 0.2600}
                        };
            //sidefit.py: hover 3 deg left side low; ball centered, sideslip 6 / 2 / 2.5 / 4 / 5 at 40 / 70 / 90 / 120 / 140 kt.
            //Solved 2026-12-16 on the 70 / 80 cyclic. Flown the same day
            sideForceCorrection[] = {
                {  0,  0.0232},
                { 40,  0.0559},
                { 70,  0.0476},
                { 90,  0.0521},
                {120,  0.0740},
                {140,  0.1021}
            };

            //Fitted by rotortables.py (AIRCRAFT_GUIDE, "Fitting the main rotor tables") at the game's CoM
            //at 18,000 lb: sea level, 15 C, OGE - 18,000 lb 94% at 0.64, 19,200 lb 100%, 20,260 lb 112%,
            //21,000 lb 125% (the peak, 0.766); the AH-64D power curve at 18,000 lb, max range 120 kt, extended past 140 kt along its
            //slope. Solved 2026-12-16 with the 1.300 front drag on the cyclic above. Trims 9.5 deg nose low at 130 kt, 5.0 at 90. Flown the same day
            liftCoefTable[] = {
                        {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
                        ,{0.000, 0.0373, 0.0385, 0.0402, 0.0448, 0.0520, 0.0602, 0.0669, 0.0742, 0.0837, 0.0943, 0.0919, 0.1002, 0.1062, 0.1083, 0.1060, 0.1116, 0.1382, 0.1915}
                        ,{0.766, 0.3523, 0.3631, 0.3793, 0.4229, 0.4902, 0.5677, 0.6308, 0.7003, 0.7897, 0.8897, 0.8672, 0.9457, 1.0019, 1.0212, 1.0003, 1.0530, 1.3039, 1.8062}
                        ,{0.844, 0.3372, 0.3475, 0.3630, 0.4047, 0.4691, 0.5432, 0.6037, 0.6701, 0.7557, 0.8514, 0.8299, 0.9051, 0.9588, 0.9773, 0.9573, 1.0077, 1.2478, 1.7285}
                        ,{0.922, 0.3111, 0.3207, 0.3349, 0.3734, 0.4329, 0.5012, 0.5570, 0.6183, 0.6973, 0.7856, 0.7657, 0.8351, 0.8847, 0.9017, 0.8833, 0.9298, 1.1513, 1.5948}
                        ,{1.000, 0.2699, 0.2782, 0.2906, 0.3239, 0.3755, 0.4348, 0.4832, 0.5364, 0.6049, 0.6815, 0.6642, 0.7244, 0.7675, 0.7823, 0.7662, 0.8066, 0.9988, 1.3835}
                        };

            dragCoefTable[] = {
                        {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
                        ,{0.000, 0.0078, 0.0039, 0.0019, 0.0013, 0.0006, 0.0004, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002}
                        ,{0.640, 0.0419, 0.0416, 0.0410, 0.0402, 0.0399, 0.0399, 0.0399, 0.0399, 0.0399, 0.0399, 0.0399, 0.0399, 0.0399, 0.0414, 0.0429, 0.0444, 0.0460, 0.0460}
                        ,{0.690, 0.0448, 0.0444, 0.0438, 0.0429, 0.0426, 0.0426, 0.0426, 0.0426, 0.0426, 0.0426, 0.0426, 0.0426, 0.0426, 0.0442, 0.0458, 0.0475, 0.0491, 0.0491}
                        ,{0.734, 0.0504, 0.0500, 0.0493, 0.0483, 0.0479, 0.0479, 0.0479, 0.0479, 0.0479, 0.0479, 0.0479, 0.0479, 0.0479, 0.0497, 0.0516, 0.0534, 0.0553, 0.0553}
                        ,{0.766, 0.0568, 0.0563, 0.0555, 0.0544, 0.0539, 0.0539, 0.0539, 0.0539, 0.0539, 0.0539, 0.0539, 0.0539, 0.0539, 0.0560, 0.0581, 0.0601, 0.0622, 0.0622}
                        ,{0.844, 0.0738, 0.0732, 0.0721, 0.0707, 0.0701, 0.0701, 0.0701, 0.0701, 0.0701, 0.0701, 0.0701, 0.0701, 0.0701, 0.0728, 0.0755, 0.0782, 0.0809, 0.0809}
                        ,{0.922, 0.1022, 0.1013, 0.0999, 0.0979, 0.0971, 0.0971, 0.0971, 0.0971, 0.0971, 0.0971, 0.0971, 0.0971, 0.0971, 0.1008, 0.1045, 0.1083, 0.1120, 0.1120}
                        ,{1.000, 0.1476, 0.1463, 0.1442, 0.1414, 0.1402, 0.1402, 0.1402, 0.1402, 0.1402, 0.1402, 0.1402, 0.1402, 0.1402, 0.1456, 0.1510, 0.1564, 0.1618, 0.1618}
                        };
        };

        class SimpleRotor02 {
            type             = "tail";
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

            //HeliSim Core's tailfit.py, 2026-12-17. Full pedal: 40 deg/s in the rig, hot and heavy against the torque in the hover, and
            //each way from 20 to 140 kt. 0 puts level flight at the expected pedal, 0.33 left in the hover (the author's) to 0.27 right
            //at 90 kt. Flown 2026-12-17
            liftCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, 0.8713, 0.6201, 0.8275, 0.9096, 1.2080, 1.2949, 2.1496, 2.6223, 3.5611}
                        ,{ 0.00, 0.0573, 0.2023, 0.2437, 0.2045, 0.3058, 0.3327, 0.3642, 0.3880, 0.4640}
                        ,{ 1.00, 0.0372, 0.1098, 0.0173,-0.1373,-0.3561,-0.4483,-0.4323,-0.4064,-0.3275}
                        };
            dragCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, 0.0998, 0.0695, 0.0825, 0.0826, 0.1005, 0.1049, 0.1585, 0.1860, 0.2415}
                        ,{ 0.00, 0.0237, 0.0381, 0.0389, 0.0334, 0.0428, 0.0438, 0.0461, 0.0534, 0.0590}
                        ,{ 1.00, 0.0226, 0.0311, 0.0236, 0.0197, 0.0219, 0.0202, 0.0212, 0.0274, 0.0298}
                        };
        };
    };
