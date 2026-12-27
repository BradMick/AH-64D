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
            //The cyclic's lift by stick (forward and left +) and airspeed, kt - ratefit.py: full stick turns it 44 deg/s in pitch and 78 in roll,
            //SAS off, the same at every speed. NOT FLOWN.
            pitchLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.1041, 0.0993, 0.0940, 0.1360, 0.1542, 0.1643, 0.1759, 0.1822, 0.1822}
            ,{ 0.00, 0.1041, 0.0993, 0.0940, 0.1360, 0.1542, 0.1643, 0.1759, 0.1822, 0.1822}
            ,{ 1.00, 0.1041, 0.0993, 0.0940, 0.1360, 0.1542, 0.1643, 0.1759, 0.1822, 0.1822}
            };
            rollLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.0824, 0.0823, 0.0758, 0.0911, 0.1130, 0.1296, 0.1477, 0.1682, 0.1682}
            ,{ 0.00, 0.0824, 0.0823, 0.0758, 0.0911, 0.1130, 0.1296, 0.1477, 0.1682, 0.1682}
            ,{ 1.00, 0.0824, 0.0823, 0.0758, 0.0911, 0.1130, 0.1296, 0.1477, 0.1682, 0.1682}
            };
            //With the hub at the ground, gone one rotor diameter up: 1.225 with it 3.75 m up, on the wheels
            gndEffValue      = 1.303;
            reacTqScalar     = 1.00;
            autoTorque       = 0.4064;    //per fpm of descent
            //sidefit.py: hover 3 deg left side low; ball centered from 40 kt, the sideslips in Core's fits/ah64d_targets.txt. NOT FLOWN.
            sideForceCorrection[] =
            {
             {  0, 0.02172}
            ,{ 20, 0.07110}
            ,{ 40, 0.05463}
            ,{ 70, 0.05171}
            ,{ 90, 0.05967}
            ,{120, 0.08585}
            ,{140, 0.10406}
            };

            //Fitted by rotortables.py (AIRCRAFT_GUIDE, "Fitting the main rotor tables") at the game's CoM
            //at 18,000 lb: sea level, 15 C, OGE - 18,000 lb 94% at 0.64, 19,200 lb 100%, 20,260 lb 112%,
            //21,000 lb 125% (the peak, 0.766); the AH-64D power curve at 18,000 lb to 130 kt, extrapolated
            //past it. Trims 9.3 deg nose low at 130 kt, 6.0 at 90. NOT FLOWN. Full-down
            //collective falls from the 18% idle torque to 0.5% by 60 kt, so power-on autos overrun the engines.
            //------------Coll----0-------10------20------30------40------50------60------70------80------90------100-----110-----120-----130-----140-----150-----160-----180 kt
            liftCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0373, 0.0386, 0.0409, 0.0445, 0.0506, 0.0585, 0.0648, 0.0720, 0.0770, 0.0815, 0.0855, 0.0824, 0.0778, 0.0823, 0.0869, 0.0914, 0.0960, 0.1051}
            ,{0.766, 0.3523, 0.3646, 0.3854, 0.4200, 0.4777, 0.5523, 0.6111, 0.6794, 0.7267, 0.7688, 0.8071, 0.7777, 0.7337, 0.7766, 0.8196, 0.8626, 0.9055, 0.9914}
            ,{0.844, 0.3372, 0.3489, 0.3688, 0.4019, 0.4571, 0.5285, 0.5848, 0.6502, 0.6955, 0.7357, 0.7724, 0.7442, 0.7021, 0.7432, 0.7843, 0.8255, 0.8666, 0.9488}
            ,{0.922, 0.3111, 0.3219, 0.3403, 0.3709, 0.4218, 0.4876, 0.5396, 0.5999, 0.6417, 0.6788, 0.7126, 0.6867, 0.6478, 0.6858, 0.7237, 0.7616, 0.7996, 0.8754}
            ,{1.000, 0.2699, 0.2793, 0.2952, 0.3217, 0.3659, 0.4230, 0.4681, 0.5205, 0.5567, 0.5889, 0.6182, 0.5957, 0.5620, 0.5949, 0.6278, 0.6607, 0.6936, 0.7594}
            };

            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0078, 0.0039, 0.0020, 0.0013, 0.0007, 0.0004, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002}
            ,{0.639, 0.0410, 0.0407, 0.0401, 0.0394, 0.0390, 0.0390, 0.0390, 0.0390, 0.0390, 0.0390, 0.0390, 0.0390, 0.0390, 0.0410, 0.0410, 0.0410, 0.0410, 0.0410}
            ,{0.689, 0.0437, 0.0433, 0.0428, 0.0420, 0.0415, 0.0415, 0.0415, 0.0415, 0.0415, 0.0415, 0.0415, 0.0415, 0.0415, 0.0437, 0.0437, 0.0437, 0.0437, 0.0437}
            ,{0.733, 0.0491, 0.0487, 0.0480, 0.0471, 0.0467, 0.0467, 0.0467, 0.0467, 0.0467, 0.0467, 0.0467, 0.0467, 0.0467, 0.0491, 0.0491, 0.0491, 0.0491, 0.0491}
            ,{0.766, 0.0554, 0.0550, 0.0542, 0.0532, 0.0526, 0.0526, 0.0526, 0.0526, 0.0526, 0.0526, 0.0526, 0.0526, 0.0526, 0.0554, 0.0554, 0.0554, 0.0554, 0.0554}
            ,{0.844, 0.0720, 0.0714, 0.0705, 0.0692, 0.0684, 0.0684, 0.0684, 0.0684, 0.0684, 0.0684, 0.0684, 0.0684, 0.0684, 0.0720, 0.0720, 0.0720, 0.0720, 0.0720}
            ,{0.922, 0.0998, 0.0989, 0.0976, 0.0958, 0.0948, 0.0948, 0.0948, 0.0948, 0.0948, 0.0948, 0.0948, 0.0948, 0.0948, 0.0998, 0.0998, 0.0998, 0.0998, 0.0998}
            ,{1.000, 0.1441, 0.1429, 0.1409, 0.1383, 0.1369, 0.1369, 0.1369, 0.1369, 0.1369, 0.1369, 0.1369, 0.1369, 0.1369, 0.1441, 0.1441, 0.1441, 0.1441, 0.1441}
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

            //tailfit.py, 18,000 lb, sea level, 15 C: an OGE hover at 21,000 lb sits on 0.80 left, 20% remaining, the author's. At 18,000 lb the pedal held at its stop turns it 48 deg/s against the torque, SAS off. Level flight: 0.57 left in the OGE hover,
            //0 at 90 kt, 0.25 left at 140. Zero pedal cancels the fly torque on the ground, the collective full down. Full
            //right is on the line through full left and zero. NOT FLOWN.
            liftCoefTable[] =
            {
             {"A/S",       0,      10,      20,      30,      40,      50,      60,      70,      80,      90,     100,     110,     120,     130,     140}
            ,{-1.00,  0.5187,  0.5417,  0.5474,  0.5419,  0.7930,  0.5308,  0.5319,  0.5717,  0.5711,  0.6194,  0.5939,  0.6291,  0.7040,  0.8266,  0.7349}
            ,{ 0.00,  0.0609,  0.0918,  0.1074,  0.1089,  0.1931,  0.1046,  0.1034,  0.1190,  0.1140,  0.1251,  0.0969,  0.0908,  0.0946,  0.1032,  0.0253}
            ,{ 1.00, -0.3970, -0.3580, -0.3325, -0.3241, -0.4068, -0.3217, -0.3251, -0.3337, -0.3431, -0.3691, -0.4001, -0.4474, -0.5149, -0.6202, -0.6844}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140}
            ,{-1.00, 0.0649, 0.0647, 0.0635, 0.0559, 0.0593, 0.0570, 0.0556, 0.0564, 0.0558, 0.0586, 0.0559, 0.0583, 0.0630, 0.0751, 0.0711}
            ,{ 0.00, 0.0235, 0.0305, 0.0361, 0.0367, 0.0388, 0.0329, 0.0302, 0.0276, 0.0278, 0.0281, 0.0276, 0.0284, 0.0297, 0.0416, 0.0492}
            ,{ 1.00, 0.0198, 0.0241, 0.0275, 0.0297, 0.0315, 0.0245, 0.0225, 0.0204, 0.0217, 0.0227, 0.0217, 0.0225, 0.0233, 0.0323, 0.0389}
            };
        };
    };
