#pragma once

#include "include/common.h"
#include "include/config/designView.h"

inline constexpr Rect nullBackground({0,0}, kDesignW, kDesignH);
inline constexpr Rect lobbyBackground({0,0}, kDesignW, kDesignH);

inline constexpr Rect lobbystartButton({860,700}, 200, 80);

inline constexpr Rect selectLeftButton({640,700}, 200, 80);
inline constexpr Rect selectMiddleButton({860,700}, 200, 80);
inline constexpr Rect selectRightButton({1080,700}, 200, 80);

inline constexpr Rect pauseLeftButton({640,700}, 200, 80);
inline constexpr Rect pauseMiddleButton({860,700}, 200, 80);
inline constexpr Rect pauseRightButton({1080,700}, 200, 80);

inline constexpr Rect puGameTestButton({ 860, 500 }, 200, 80);
inline constexpr Rect puGameConfirmButton({ 1460, 600 }, 200, 80);