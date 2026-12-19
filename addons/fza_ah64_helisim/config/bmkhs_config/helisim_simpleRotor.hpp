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
            //Cyclic lift by stick (rows) and airspeed, kt. ratefit.py --targets, 70 pitch, 80 roll, 2026-12-18 on the fuselage CM columns.
            //Aft at 20, 130 and 140 kt is at the least a cell may be: 81, 80 and 83 deg/s (fits/ah64d.txt 26). NOT FLOWN
            pitchLiftCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, 0.2149, 0.0020, 0.1488, 0.1348, 0.1847, 0.0722, 0.1406, 0.0020, 0.0020}
                        ,{ 0.00, 0.0855, 0.0020, 0.1291, 0.1348, 0.1847, 0.0722, 0.1406, 0.0020, 0.0020}
                        ,{ 1.00, 0.0855, 0.1421, 0.1291, 0.1539, 0.2401, 0.3129, 0.4231, 0.5950, 0.5733}
                        };
            rollLiftCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, 0.0801, 0.0736, 0.0746, 0.0851, 0.1187, 0.1234, 0.1910, 0.2299, 0.2689}
                        ,{ 0.00, 0.0801, 0.0736, 0.0746, 0.0851, 0.1187, 0.1234, 0.1910, 0.2299, 0.2577}
                        ,{ 1.00, 0.1094, 0.1029, 0.0965, 0.1032, 0.1336, 0.1406, 0.1973, 0.2308, 0.2577}
                        };
            //sidefit.py: hover 3 deg left side low; ball centered, sideslip 6 / 2 / 2.5 / 4 / 5 at 40 / 70 / 90 / 120 / 140 kt.
            //Solved 2026-12-18 on the fuselage CM columns and the cyclic above (fits/ah64d.txt 26). NOT FLOWN
            sideForceCorrection[] = {
                {  0,  0.0247},
                { 40,  0.0556},
                { 70,  0.0488},
                { 90,  0.0537},
                {120,  0.0730},
                {140,  0.0964}
            };

            //Fitted by rotortables.py (AIRCRAFT_GUIDE, "Fitting the main rotor tables") at the game's CoM
            //at 18,000 lb: sea level, 15 C, OGE - 18,000 lb 94% at 0.64, 19,200 lb 100%, 20,260 lb 112%,
            //21,000 lb 125% (the peak, 0.766); the AH-64D power curve at 18,000 lb, max range 120 kt, extended past 140 kt along its
            //slope. Solved 2026-12-18 (fits/ah64d.txt 26), the same command, on the fuselage CM columns and the cyclic above. Trims 9.3 deg nose low
            //at 130 kt, 4.8 at 90. NOT FLOWN
            liftCoefTable[] = {
                        {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
                        ,{0.000, 0.0373, 0.0389, 0.0410, 0.0453, 0.0520, 0.0594, 0.0651, 0.0713, 0.0789, 0.0873, 0.0845, 0.0912, 0.0960, 0.1011, 0.1033, 0.1127, 0.1408, 0.1970}
                        ,{0.766, 0.3523, 0.3668, 0.3872, 0.4278, 0.4903, 0.5603, 0.6146, 0.6724, 0.7446, 0.8232, 0.7972, 0.8601, 0.9054, 0.9537, 0.9747, 1.0628, 1.3280, 1.8589}
                        ,{0.844, 0.3372, 0.3511, 0.3706, 0.4094, 0.4692, 0.5362, 0.5882, 0.6435, 0.7125, 0.7878, 0.7629, 0.8231, 0.8665, 0.9127, 0.9328, 1.0171, 1.2709, 1.7790}
                        ,{0.922, 0.3111, 0.3239, 0.3419, 0.3777, 0.4330, 0.4947, 0.5427, 0.5938, 0.6574, 0.7269, 0.7039, 0.7594, 0.7995, 0.8421, 0.8607, 0.9385, 1.1726, 1.6414}
                        ,{1.000, 0.2699, 0.2810, 0.2966, 0.3277, 0.3756, 0.4292, 0.4708, 0.5151, 0.5703, 0.6306, 0.6107, 0.6588, 0.6936, 0.7305, 0.7466, 0.8141, 1.0173, 1.4239}
                        };

            dragCoefTable[] = {
                        {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
                        ,{0.000, 0.0078, 0.0039, 0.0019, 0.0013, 0.0006, 0.0004, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002}
                        ,{0.640, 0.0427, 0.0423, 0.0417, 0.0409, 0.0406, 0.0406, 0.0406, 0.0406, 0.0406, 0.0406, 0.0406, 0.0406, 0.0406, 0.0421, 0.0437, 0.0452, 0.0468, 0.0468}
                        ,{0.690, 0.0455, 0.0451, 0.0445, 0.0436, 0.0433, 0.0433, 0.0433, 0.0433, 0.0433, 0.0433, 0.0433, 0.0433, 0.0433, 0.0449, 0.0466, 0.0483, 0.0499, 0.0499}
                        ,{0.734, 0.0512, 0.0507, 0.0500, 0.0490, 0.0486, 0.0486, 0.0486, 0.0486, 0.0486, 0.0486, 0.0486, 0.0486, 0.0486, 0.0505, 0.0524, 0.0542, 0.0561, 0.0561}
                        ,{0.766, 0.0575, 0.0570, 0.0562, 0.0551, 0.0546, 0.0546, 0.0546, 0.0546, 0.0546, 0.0546, 0.0546, 0.0546, 0.0546, 0.0567, 0.0588, 0.0609, 0.0630, 0.0630}
                        ,{0.844, 0.0748, 0.0741, 0.0731, 0.0717, 0.0710, 0.0710, 0.0710, 0.0710, 0.0710, 0.0710, 0.0710, 0.0710, 0.0710, 0.0738, 0.0765, 0.0792, 0.0820, 0.0820}
                        ,{0.922, 0.1035, 0.1026, 0.1012, 0.0992, 0.0984, 0.0984, 0.0984, 0.0984, 0.0984, 0.0984, 0.0984, 0.0984, 0.0984, 0.1021, 0.1059, 0.1097, 0.1135, 0.1135}
                        ,{1.000, 0.1496, 0.1483, 0.1461, 0.1433, 0.1421, 0.1421, 0.1421, 0.1421, 0.1421, 0.1421, 0.1421, 0.1421, 0.1421, 0.1475, 0.1530, 0.1585, 0.1639, 0.1639}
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

            //HeliSim Core's tailfit.py --targets, 2026-12-18 (fits/ah64d.txt 26). Full pedal: 40 deg/s in the rig, hot and heavy against
            //the torque in the hover, and each way from 20 to 140 kt. 0 puts level flight at the expected pedal, 0.60 left in the hover
            //(the author's) to 0.275 right at 90 kt. The hover's full right is reverse thrust. NOT FLOWN
            liftCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, 0.9193, 0.6146, 0.8153, 0.8538, 1.1322, 1.2537, 1.9956, 2.4911, 3.3007}
                        ,{ 0.00,-0.5485, 0.2013, 0.2422, 0.1894, 0.2497, 0.2694, 0.2945, 0.3233, 0.3798}
                        ,{ 1.00,-2.0163, 0.1379, 0.0192,-0.0710,-0.2010,-0.2563,-0.2209,-0.1647,-0.0662}
                        };
            dragCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, 0.1050, 0.0691, 0.0816, 0.0787, 0.0957, 0.1023, 0.1488, 0.1782, 0.2262}
                        ,{ 0.00, 0.0240, 0.0380, 0.0388, 0.0328, 0.0410, 0.0419, 0.0439, 0.0513, 0.0559}
                        ,{ 1.00, 0.0226, 0.0332, 0.0237, 0.0224, 0.0268, 0.0260, 0.0278, 0.0353, 0.0394}
                        };
        };
    };
