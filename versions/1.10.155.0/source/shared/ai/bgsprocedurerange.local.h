#pragma once

namespace `anonymous-namespace' {

struct RangingSettings {
    float MaxOnScreenRangingSpeed;  // 0x0
    float MinRangingSpeedNear;  // 0x4
    float MinRangingSpeedFar;  // 0x8
    float MaxRangingSpeed;  // 0xc
    float MinOffScreenRangingSpeed;  // 0x10
    float MinSpeedRangingDistance;  // 0x14
    float MedSpeedRangingDistance;  // 0x18
    float MaxSpeedRangingDistance;  // 0x1c
    float RangingSpeedSpringStrength;  // 0x20
    float RangingSpeedSpringDamping;  // 0x24
};

}  // namespace `anonymous-namespace'
