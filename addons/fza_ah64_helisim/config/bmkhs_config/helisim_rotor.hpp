/////////////////////////////////////////////////////////////////////////////////////////////
// Rotors - Blade Element Theory ////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Core reads numRotors and loops. What each row is: AIRCRAFT_GUIDE, "The blade element rotor".

    numRotors = 2;
    class Rotors {
        class Rotor01 {
            type             = "main";
            direction        = "ccw";
            hitPoint         = "hithrotor";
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

            groundEffect     = 3.4958;
            //kt, factor
            torqueCorrection[] =
            {
             {  0, 1.3472}
            ,{ 20, 1.3344}
            ,{ 40, 1.3143}
            ,{ 60, 1.1802}
            ,{130, 1.1802}
            };
            //kt, share
            sideForceCorrection[] =
            {
             {  0, 0.07113}
            ,{ 20, 0.49989}
            ,{ 40, 0.28160}
            ,{ 70, 0.43183}
            ,{ 90, 0.41641}
            ,{100, 0.42201}
            ,{120, 0.45079}
            ,{130, 0.47309}
            ,{140, 0.49609}
            };
        };

        class Rotor02 {
            type             = "tail";
            direction        = "ccw";
            hitPoint         = "hitvrotor";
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
        };
    };
