/* ----------------------------------------------------------------------------
Function: fza_anim_fnc_getEffInput

Description:
    Where the control is, from HeliSim Core's bmkhs_fnc_inputGetInterp, so the
    animations match the flight model: the input is the share of the travel
    left from the force-trim position to the stop on its side.

Parameters:
    _input  - Raw axis input, normalised -1…+1 [Number]
    _ftTrim - Current force-trim position, normalised -1…+1 [Number]

Returns:
    Effective position, normalised -1…+1 [Number]

Author:
    FZA AH-64D Project
---------------------------------------------------------------------------- */
params ["_input", "_ftTrim"];

[_input, _ftTrim] call bmkhs_fnc_inputGetInterp
