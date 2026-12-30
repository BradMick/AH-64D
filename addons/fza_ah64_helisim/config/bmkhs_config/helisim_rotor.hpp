/////////////////////////////////////////////////////////////////////////////////////////////
// Rotors - Blade Element Theory ////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Per-rotor arrays, index 0 = main, 1 = tail. Core reads numRotors and loops.
//Model shaping - inflow, flap dynamics, damping - stays in Core.

    numRotors            = 2;
    rotorType[]          = {0,      1};          //0 = main, 1 = tail
    rotorDirection[]     = {0,      0};          //0 = ccw, 1 = cw
    rotorNumBlades[]     = {4,      4};
    rotorMastLength[]    = {0.70,   -0.87};   //m
    rotorGearRatio[]     = {72.291, 14.90};

    //Hub position and disc orientation in model space. Where the mast sits and which way
    //the disc faces is pure airframe geometry.
    rotorPivot[]         = {
                            { 0.00,  2.06,  0.000}    //main hub, m
                          , { 0.00, -6.98, -0.075}    //tail hub, m
                          };
    rotorRotation[]      = {
                            {0.0,  0.0, 0.0}          //main disc, deg
                          , {0.0, 90.0, 0.0}          //tail disc, deg
                          };

    rotorAirfoil[]       = {"NACA 23012 Mach", "NACA 0012"};   //section name, see helisim_airfoils.hpp
    rotorBladeLength[]   = {7.315,  1.402};  //m
    rotorBladeChord[]    = {0.533,  0.253};  //m
    rotorBladeRootAngle[] = {2.6,   0.0};      //deg
    rotorBladeTwist[]    = {-9,     -8};        //deg
    rotorBladeMass[]     = {72.108, 5.131}; //kg
    rotorHingeOffset[]   = {0.038,  0.0};      //flap hinge from the mast over the radius, 11 in of 288 in
    rotorDroopAngle[]    = {3.0,    0.0};      //deg below flat, stopped. TODO: estimate
    rotorDelta3[]        = {0.0,    0.5};      //pitch-flap coupling

    //Blade pitch ranges - min / mid / max, deg
    rotorPitchMin[]      = {-10.0,  0};
    rotorPitchMid[]      = {0,      0};
    rotorPitchMax[]      = {20.0,   0};
    rotorRollMin[]       = {-10.5,  0};
    rotorRollMid[]       = {0,      0};
    rotorRollMax[]       = {7.0,   0};
    rotorCollMin[]       = {1,      -15};
    rotorCollMid[]       = {0,      6};
    rotorCollMax[]       = {19,     27};

    rotorGroundEffect = 3.4958;
   rotorTorqueCorrection[] =
   {
    {  0, 1.3472}
   ,{ 20, 1.3344}
   ,{ 40, 1.3143}
   ,{ 60, 1.1802}
   ,{130, 1.1802}
   };
    rotorSideForceCorrection[] =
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

    //Model bindings - the aircraft must provide these selections
    rotorAnimSource[]    = {"rotorH",       "rotorVUser"};
    rotorHitPoint[]      = {"hithrotor",    "hitvrotor"};
