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
            //The cyclic's lift by stick (forward and left +) and airspeed, kt - ratefit.py: each side its own number, one second after full stick it turns at 80 deg/s in pitch and 100 in roll,
            //SAS off, the same at every speed. 2026-12-28, flown that day.
            pitchLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.1396, 0.1454, 0.1373, 0.1691, 0.1623, 0.1622, 0.1447, 0.1204, 0.1204}
            ,{ 0.00, 0.1129, 0.1207, 0.1373, 0.1688, 0.1623, 0.1622, 0.1447, 0.1204, 0.1204}
            ,{ 1.00, 0.1129, 0.1207, 0.1421, 0.1688, 0.1729, 0.1744, 0.1667, 0.1726, 0.1726}
            };
            rollLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.1040, 0.1031, 0.1053, 0.1008, 0.0987, 0.0953, 0.0917, 0.0885, 0.0885}
            ,{ 0.00, 0.1040, 0.1031, 0.1053, 0.1008, 0.0987, 0.0953, 0.0917, 0.0885, 0.0885}
            ,{ 1.00, 0.1142, 0.1116, 0.1128, 0.1056, 0.1081, 0.1085, 0.1153, 0.1210, 0.1210}
            };
            //With the hub at the ground, gone one rotor diameter up: 1.225 with it 3.75 m up, on the wheels
            gndEffValue      = 1.303;
            reacTqScalar     = 1.00;
            autoTorque       = 0.4064;    //per fpm of descent
            //sidefit.py: hover 3 deg left side low; ball centered from 40 kt, the sideslips in Core's fits/ah64d_targets.txt. 2026-12-28, flown that day.
            sideForceCorrection[] =
            {
             {  0, 0.02322}
            ,{ 20, 0.07159}
            ,{ 40, 0.05500}
            ,{ 70, 0.05190}
            ,{ 90, 0.05909}
            ,{120, 0.08337}
            ,{140, 0.10241}
            };

            //Fitted by rotortables.py (AIRCRAFT_GUIDE, "The main rotor's tools") at the center of mass
            //at 18,000 lb: sea level, 15 C, OGE - 18,000 lb 94% at 0.64, 19,200 lb 100%, 20,260 lb 112%,
            //21,000 lb 125% (the peak, 0.766); the AH-64D power curve at 18,000 lb to 130 kt, extrapolated
            //past it. Trims 7.9 deg nose low at 130 kt, 5.4 at 90. 2026-12-28, flown that day. Full-down
            //collective falls from the 18% idle torque to 0.5% by 60 kt, so power-on autos overrun the engines.
            //------------Coll----0-------10------20------30------40------50------60------70------80------90------100-----110-----120-----130-----140-----150-----160-----180 kt
            liftCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0373, 0.0387, 0.0410, 0.0448, 0.0513, 0.0596, 0.0661, 0.0738, 0.0789, 0.0828, 0.0862, 0.0815, 0.0750, 0.0777, 0.0803, 0.0829, 0.0855, 0.0908}
            ,{0.766, 0.3523, 0.3649, 0.3865, 0.4227, 0.4839, 0.5620, 0.6236, 0.6962, 0.7441, 0.7809, 0.8132, 0.7690, 0.7080, 0.7327, 0.7574, 0.7820, 0.8067, 0.8561}
            ,{0.844, 0.3372, 0.3492, 0.3699, 0.4046, 0.4631, 0.5379, 0.5968, 0.6662, 0.7121, 0.7473, 0.7782, 0.7360, 0.6775, 0.7012, 0.7248, 0.7484, 0.7721, 0.8193}
            ,{0.922, 0.3111, 0.3222, 0.3413, 0.3733, 0.4272, 0.4963, 0.5506, 0.6147, 0.6571, 0.6895, 0.7181, 0.6791, 0.6251, 0.6469, 0.6687, 0.6905, 0.7124, 0.7560}
            ,{1.000, 0.2699, 0.2795, 0.2960, 0.3238, 0.3706, 0.4305, 0.4777, 0.5333, 0.5700, 0.5982, 0.6229, 0.5891, 0.5423, 0.5612, 0.5801, 0.5990, 0.6180, 0.6558}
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

            //tailfit.py, 18,000 lb, sea level, 15 C: the pedal at its stop has an OGE hover turning 60 deg/s against the torque one second later, SAS off, the author; at 21,000 lb it sits on 0.45 left. Level flight: 0.32 left in the OGE hover,
            //0 at 90 kt, 0.25 left at 140. Zero pedal cancels the fly torque on the ground, the collective full down. Full
            //right is on the line through full left and zero. 2026-12-28, flown that day.
            liftCoefTable[] =
            {
             {"A/S",       0,      10,      20,      30,      40,      50,      60,      70,      80,      90,     100,     110,     120,     130,     140}
            ,{-1.00,  0.8722,  0.9108,  0.9204,  0.9112,  1.3333,  0.8925,  0.8944,  0.9613,  0.9602,  1.0415,  0.9986,  1.0577,  1.1837,  1.3899,  1.2357}
            ,{ 0.00,  0.0609,  0.0918,  0.1123,  0.1200,  0.2108,  0.1312,  0.1249,  0.1344,  0.1223,  0.1250,  0.0787,  0.0499,  0.0182, -0.0475, -0.1356}
            ,{ 1.00, -0.7505, -0.7272, -0.6958, -0.6713, -0.9116, -0.6302, -0.6447, -0.6925, -0.7155, -0.7914, -0.8413, -0.9579, -1.1474, -1.4849, -1.5069}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140}
            ,{-1.00, 0.0968, 0.0927, 0.0867, 0.0723, 0.0777, 0.0775, 0.0771, 0.0812, 0.0797, 0.0847, 0.0790, 0.0822, 0.0895, 0.1015, 0.0868}
            ,{ 0.00, 0.0235, 0.0306, 0.0365, 0.0373, 0.0395, 0.0349, 0.0317, 0.0288, 0.0285, 0.0281, 0.0276, 0.0283, 0.0295, 0.0404, 0.0475}
            ,{ 1.00, 0.0201, 0.0246, 0.0281, 0.0302, 0.0321, 0.0252, 0.0231, 0.0210, 0.0222, 0.0231, 0.0221, 0.0229, 0.0238, 0.0329, 0.0397}
            };
        };
    };
