#pragma once

#include "include/box.h"
#include "include/config/designView.h"

inline constexpr Box nullBackground({kDesignW/2, kDesignH/2}, kDesignW, kDesignH);
inline constexpr Box lobbyBackground({kDesignW/2, kDesignH/2}, kDesignW, kDesignH);

inline constexpr Box lobbystartButton   ({ 960, 740}, 200, 80);

inline constexpr Box selectLeftButton   ({ 740, 740}, 200, 80);
inline constexpr Box selectMiddleButton ({ 960, 740}, 200, 80);
inline constexpr Box selectRightButton  ({1180, 740}, 200, 80);

inline constexpr Box pauseLeftButton    ({ 740, 740}, 200, 80);
inline constexpr Box pauseMiddleButton  ({ 960, 740}, 200, 80);
inline constexpr Box pauseRightButton   ({1180, 740}, 200, 80);

inline constexpr Box puGameTestButton   ({ 960, 540}, 200, 80);
inline constexpr Box puGameConfirmButton({1560, 900}, 200, 80);

inline constexpr Box puGameMyHp         ({ 275,  50}, 500, 40);
inline constexpr Box puGameMyShield     ({ 225,  90}, 400, 20);
inline constexpr Box puGameEnemyHp      ({1645,  50}, 500, 40);
inline constexpr Box puGameEnemyShield  ({1695,  90}, 400, 20);
