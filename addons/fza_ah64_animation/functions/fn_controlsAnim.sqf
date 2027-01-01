/* ----------------------------------------------------------------------------
Function: fza_anim_fnc_controlsAnim

Description:
    Drives the pilot stick (cyclic) and collective lever 3D animations.

    Uses the same mapping as the flight model (bmkhs_fnc_inputFromTrim):
      cyclic = 0   → model at FT trim position (released spring)
      cyclic = x   → model x of the way from trim to the stop on that side

Parameters:
    _heli - The helicopter object [Object]

Returns:
    Nothing

Author:
    FZA AH-64D Project
---------------------------------------------------------------------------- */
params ["_heli"];

if (player != currentPilot _heli) exitWith {};

private _cyclicFwd  = _heli getVariable ["bmkhs_cyclicFwdAft",    0.0];
private _cyclicBank = _heli getVariable ["bmkhs_cyclicLeftRight",  0.0];
private _ftPitch    = _heli getVariable ["bmkhs_forceTrimPosPitch",   0.0];
private _ftRoll     = _heli getVariable ["bmkhs_forceTrimPosRoll",    0.0];
private _collective = _heli getVariable ["bmkhs_collectiveOutput", 0.0];

//From where the cyclic is rigged neutral, the blades level
(_heli getVariable ["bmkhs_cyclicNeutral", [0.0, 0.0]]) params ["_levelPitch", "_levelRoll"];
private _effPitch = [[_cyclicFwd,  _ftPitch] call bmkhs_fnc_inputCyclic, _levelPitch] call bmkhs_fnc_inputFromNeutral;
private _effRoll  = [[_cyclicBank, _ftRoll]  call bmkhs_fnc_inputCyclic, _levelRoll]  call bmkhs_fnc_inputFromNeutral;

[_heli, "plt_cyclic_pitch", _effPitch,   8] call fza_anim_fnc_updateAnimations;
[_heli, "plt_cyclic_bank",  _effRoll,    8] call fza_anim_fnc_updateAnimations;
[_heli, "plt_collective",   _collective, 8] call fza_anim_fnc_updateAnimations;
