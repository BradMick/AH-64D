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
            //The cyclic's lift by stick (forward and left +) and airspeed, kt - ratefit.py, 70 deg/s in pitch and roll. By hand, for an
            //even first response to a small stick at every airspeed: pitch from 100 kt, roll from 130. Flown 2026-12-26.
            pitchLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.0981, 0.1321, 0.0894, 0.1348, 0.1551, 0.1666, 0.1802, 0.1870, 0.1870}
            ,{ 0.00, 0.0981, 0.1321, 0.0894, 0.1348, 0.1551, 0.1666, 0.1802, 0.1870, 0.1870}
            ,{ 1.00, 0.0981, 0.1321, 0.0894, 0.1348, 0.1551, 0.1666, 0.1802, 0.1870, 0.1870}
            };
            rollLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.0811, 0.1071, 0.0745, 0.0913, 0.1155, 0.1339, 0.1541, 0.1767, 0.1767}
            ,{ 0.00, 0.0811, 0.1071, 0.0745, 0.0913, 0.1155, 0.1339, 0.1541, 0.1767, 0.1767}
            ,{ 1.00, 0.0811, 0.1071, 0.0745, 0.0913, 0.1155, 0.1339, 0.1541, 0.1767, 0.1767}
            };
            //With the hub at the ground, gone one rotor diameter up: 1.225 with it 3.75 m up, on the wheels
            gndEffValue      = 1.303;
            reacTqScalar     = 1.00;
            autoTorque       = 0.4064;    //per fpm of descent
            //sidefit.py: hover 3 deg left side low; ball centered, the sideslips in Core's fits/ah64d_targets.txt. Flown 2026-12-26.
            sideForceCorrection[] =
            {
             {  0, 0.02169}
            ,{ 20, 0.07663}
            ,{ 40, 0.05404}
            ,{ 70, 0.05086}
            ,{ 90, 0.05841}
            ,{120, 0.08366}
            ,{140, 0.10342}
            };

            //Fitted by rotortables.py (AIRCRAFT_GUIDE, "Fitting the main rotor tables") at the game's CoM
            //at 18,000 lb: sea level, 15 C, OGE - 18,000 lb 94% at 0.64, 19,200 lb 100%, 20,260 lb 112%,
            //21,000 lb 125% (the peak, 0.766); the AH-64D power curve at 18,000 lb to 130 kt, extrapolated
            //past it. Trims 9.3 deg nose low at 130 kt, 6.0 at 90. Flown 2026-12-26. Full-down
            //collective falls from the 18% idle torque to 0.5% by 60 kt, so power-on autos overrun the engines.
            //------------Coll----0-------10------20------30------40------50------60------70------80------90------100-----110-----120-----130-----140-----150-----160-----180 kt
            liftCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0373, 0.0386, 0.0386, 0.0386, 0.0536, 0.0618, 0.0686, 0.0769, 0.0828, 0.0887, 0.0948, 0.0931, 0.0873, 0.0919, 0.0965, 0.1011, 0.1058, 0.1150}
            ,{0.766, 0.3523, 0.3643, 0.3643, 0.3643, 0.5059, 0.5833, 0.6469, 0.7252, 0.7809, 0.8370, 0.8946, 0.8787, 0.8238, 0.8673, 0.9107, 0.9542, 0.9977, 1.0847}
            ,{0.844, 0.3372, 0.3487, 0.3487, 0.3487, 0.4841, 0.5582, 0.6191, 0.6941, 0.7473, 0.8010, 0.8561, 0.8409, 0.7883, 0.8300, 0.8716, 0.9132, 0.9548, 1.0380}
            ,{0.922, 0.3111, 0.3217, 0.3217, 0.3217, 0.4467, 0.5151, 0.5712, 0.6404, 0.6895, 0.7391, 0.7899, 0.7759, 0.7274, 0.7658, 0.8042, 0.8426, 0.8810, 0.9578}
            ,{1.000, 0.2699, 0.2791, 0.2791, 0.2791, 0.3875, 0.4468, 0.4955, 0.5555, 0.5982, 0.6412, 0.6852, 0.6731, 0.6310, 0.6643, 0.6976, 0.7309, 0.7642, 0.8309}
            };

            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0078, 0.0039, 0.0020, 0.0013, 0.0007, 0.0004, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002}
            ,{0.638, 0.0410, 0.0406, 0.0401, 0.0422, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0440, 0.0440, 0.0440, 0.0440, 0.0440}
            ,{0.688, 0.0437, 0.0433, 0.0427, 0.0450, 0.0445, 0.0445, 0.0445, 0.0445, 0.0445, 0.0445, 0.0445, 0.0445, 0.0445, 0.0469, 0.0469, 0.0469, 0.0469, 0.0469}
            ,{0.732, 0.0491, 0.0487, 0.0480, 0.0505, 0.0500, 0.0500, 0.0500, 0.0500, 0.0500, 0.0500, 0.0500, 0.0500, 0.0500, 0.0527, 0.0527, 0.0527, 0.0527, 0.0527}
            ,{0.766, 0.0556, 0.0551, 0.0544, 0.0572, 0.0566, 0.0566, 0.0566, 0.0566, 0.0566, 0.0566, 0.0566, 0.0566, 0.0566, 0.0596, 0.0596, 0.0596, 0.0596, 0.0596}
            ,{0.844, 0.0723, 0.0717, 0.0707, 0.0744, 0.0736, 0.0736, 0.0736, 0.0736, 0.0736, 0.0736, 0.0736, 0.0736, 0.0736, 0.0775, 0.0775, 0.0775, 0.0775, 0.0775}
            ,{0.922, 0.1001, 0.0992, 0.0979, 0.1030, 0.1020, 0.1020, 0.1020, 0.1020, 0.1020, 0.1020, 0.1020, 0.1020, 0.1020, 0.1073, 0.1073, 0.1073, 0.1073, 0.1073}
            ,{1.000, 0.1446, 0.1433, 0.1414, 0.1488, 0.1473, 0.1473, 0.1473, 0.1473, 0.1473, 0.1473, 0.1473, 0.1473, 0.1473, 0.1550, 0.1550, 0.1550, 0.1550, 0.1550}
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

            //tailfit.py: full left 45 deg/s in the hover. Level flight at 18,000 lb, sea level, 15 C: 0.48 left in the OGE hover,
            //0 at 90 kt, 0.25 left at 140. Zero pedal cancels the fly torque on the ground, the collective full down. Full
            //right is on the line through full left and zero. Flown 2026-12-26.
            //-----------Pedal----0-------20------40------70------90------100-----120-----130-----140 kt
            liftCoefTable[] =
            {
             {"A/S",       0,      20,      40,      70,      90,     100,     120,     130,     140}
            ,{-1.00,  0.5998,  0.5685,  0.6531,  0.5710,  0.7209,  0.7085,  0.7008,  0.7287,  0.8672}
            ,{ 0.00,  0.0609,  0.1821,  0.2311,  0.1234,  0.1247,  0.0937,  0.0923,  0.1124, -0.0095}
            ,{ 1.00, -0.4781, -0.2042, -0.1909, -0.3241, -0.4716, -0.5210, -0.5161, -0.5038, -0.8861}
            };
            //-----------Pedal----0-------20------40------70------90------100-----120-----130-----140 kt
            dragCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.0721, 0.0652, 0.0675, 0.0563, 0.0647, 0.0625, 0.0628, 0.0704, 0.0754}
            ,{ 0.00, 0.0235, 0.0369, 0.0372, 0.0272, 0.0281, 0.0272, 0.0293, 0.0414, 0.0478}
            ,{ 1.00, 0.0174, 0.0262, 0.0261, 0.0201, 0.0216, 0.0203, 0.0230, 0.0320, 0.0360}
            };
        };
    };
