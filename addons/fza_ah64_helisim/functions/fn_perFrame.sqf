/* ----------------------------------------------------------------------------
Function: fza_ah64_helisim_fnc_perFrame

Description:
    Per-frame tick. The schedule lives in Core; pack-specific work goes here.

Parameters:
    _heli - The helicopter [Object]

Returns:
    Nothing
---------------------------------------------------------------------------- */
params ["_heli"];

[_heli] call bmkhs_fnc_coreUpdate;
private _start = diag_tickTime;
[_heli] call fza_ah64_helisim_fnc_perfData;
[_heli] call fza_anim_fnc_rotorSpin;
[_heli] call fza_ah64_helisim_fnc_rotorMatch;
//For the flight log's packMs column
[_heli, "perFrame", diag_tickTime - _start] call bmkhs_fnc_debugPackCostAdd;
