#pragma once

struct MotionTypeCounts {
    MotionTypeCounts();
    unsigned int uiDynamic;  // 0x0
    unsigned int uiKeyframed;  // 0x4
    unsigned int uiFixed;  // 0x8
};
