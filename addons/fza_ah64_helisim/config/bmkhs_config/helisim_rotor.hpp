/////////////////////////////////////////////////////////////////////////////////////////////
// Rotors - Blade Element Theory ////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Core reads numRotors and loops. What each row is: AIRCRAFT_GUIDE, "The blade element rotor".

    //rotor speed, of 100%: normal low, normal high, high rotor, maximum
    nrLimits[] = {0.95, 1.05, 1.06, 1.10};
    //scale at the floor, collective at the floor, collective at full
    cyclicFade[] = {0.5, 0.20, 0.30};

    numRotors = 2;
    class Rotors {
        class Rotor01 {
            type             = "main";
            direction        = "ccw";
            damageRole       = "mainRotor";
            animSource       = "rotorH";
            numBlades        = 4;
            pivot[]          = {0.00, 2.025, 0.000};  //m
            rotation[]       = {0.0, 0.0, 0.0};       //deg
            mastLength       = 0.763;     //m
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
            collMin          =   3.2;
            collMid          =   0.0;
            collMax          =  19.0;

            pitchRate        = 80;        //deg/s
            rollRate         = 100;

            groundEffect     = 4.5920;
            //kt, factor
            torqueCorrection[] =
            {
             {  0, 1.0000}
            ,{ 10, 0.9709}
            ,{ 20, 0.9492}
            ,{ 30, 0.9256}
            ,{ 40, 0.8611}
            ,{ 50, 0.8079}
            ,{ 60, 0.7859}
            ,{ 70, 0.7641}
            ,{ 80, 0.7734}
            ,{ 90, 0.7970}
            ,{100, 0.8168}
            ,{110, 0.8633}
            ,{120, 0.9044}
            ,{130, 0.9632}
            };
            //kt, share
            sideForceCorrection[] =
            {
             {  0, -0.01245}
            ,{ 20,  0.46815}
            ,{ 40,  0.20046}
            ,{ 70,  0.40321}
            ,{ 90,  0.36693}
            ,{100,  0.36435}
            ,{120,  0.39234}
            ,{130,  0.41614}
            ,{140,  0.44443}
            };
        };

        class Rotor02 {
            type             = "tail";
            direction        = "ccw";
            damageRole       = "tailRotor";
            animSource       = "rotorVUser";
            numBlades        = 4;
            pivot[]          = {0.00, -7.192, -0.033}; //m
            rotation[]       = {0.0, 90.0, 0.0};      //deg
            mastLength       = -0.85;     //m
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
