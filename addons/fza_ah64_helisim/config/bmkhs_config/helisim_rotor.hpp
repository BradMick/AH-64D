/////////////////////////////////////////////////////////////////////////////////////////////
// Rotors - Blade Element Theory ////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Core reads numRotors and loops. What each row is: AIRCRAFT_GUIDE, "The blade element rotor".

    //rotor speed, of 100%: normal low, normal high, high rotor, maximum
    nrLimits[] = {0.95, 1.05, 1.06, 1.10};
    //scale at the floor, collective at the floor, collective at full
    cyclicFade[] = {0.5, 0.20, 0.30};
    rateClass = "attack";

    numRotors = 2;
    class Rotors {
        class Rotor01 {
            type             = "main";
            direction        = "ccw";
            hitPoint         = "hithrotor";
            damageRole       = "mainRotor";
            animSource       = "rotorH";
            numBlades        = 4;
            pivot[]          = {0.00, 2.06, 0.000};   //m
            rotation[]       = {0.0, 0.0, 0.0};       //deg
            mastLength       = 0.70;      //m
            gearRatio        = 72.291;

            airfoil          = "Modern Blade Table";
            bladeRadius      = 7.315;     //m
            bladeChord       = 0.533;     //m
            bladeMass        = 72.108;    //kg
            bladeRootAngle   = 2.6;       //deg
            bladeTwist       = -9;        //deg
            hingeOffsetRatio = 0.038;     //of bladeRadius
            droopAngle       = 3.0;       //deg
            delta3           = 0.0;       //deg per deg

            pitchMin         = -10.0;     //deg
            pitchMid         =   0.0;
            pitchMax         =  20.0;
            rollMin          = -10.5;
            rollMid          =   0.0;
            rollMax          =   7.0;
            collMin          =   1.0;
            collMid          =   0.0;
            collMax          =  19.0;

            pitchRate        = 80;        //deg/s
            rollRate         = 100;

            groundEffect     = 4.2730;
            //kt, factor
            torqueCorrection[] =
            {
             {  0, 1.0616}
            ,{ 20, 1.0227}
            ,{ 40, 0.9405}
            ,{ 60, 0.8102}
            ,{130, 0.8102}
            };
            //kt, share
            sideForceCorrection[] =
            {
             {  0, 0.03220}
            ,{ 20, 0.50401}
            ,{ 40, 0.26349}
            ,{ 70, 0.43732}
            ,{ 90, 0.41875}
            ,{100, 0.42397}
            ,{120, 0.45214}
            ,{130, 0.47384}
            ,{140, 0.49320}
            };
        };

        class Rotor02 {
            type             = "tail";
            direction        = "ccw";
            hitPoint         = "hitvrotor";
            damageRole       = "tailRotor";
            animSource       = "rotorVUser";
            numBlades        = 4;
            pivot[]          = {0.00, -6.98, -0.075}; //m
            rotation[]       = {0.0, 90.0, 0.0};      //deg
            mastLength       = -0.87;     //m
            gearRatio        = 14.90;

            airfoil          = "NACA 0012";
            bladeRadius      = 1.402;     //m
            bladeChord       = 0.253;     //m
            bladeMass        = 5.131;     //kg
            bladeRootAngle   = 0.0;       //deg
            bladeTwist       = -8;        //deg
            hingeOffsetRatio = 0.0;       //of bladeRadius
            droopAngle       = 0.0;       //deg
            delta3           = 0.5;       //deg per deg

            pitchMin         =   0.0;     //deg
            pitchMid         =   0.0;
            pitchMax         =   0.0;
            rollMin          =   0.0;
            rollMid          =   0.0;
            rollMax          =   0.0;
            collMin          = -15.0;
            collMid          =   6.0;
            collMax          =  27.0;

            yawRate          = 60;        //deg/s
        };
    };
