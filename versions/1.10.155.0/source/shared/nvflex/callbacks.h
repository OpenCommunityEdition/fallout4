#pragma once

namespace NVFlex {

struct PredictBoundsCallbackParameters {
    float dt;  // 0x0
    float pad;  // 0x4
    int numBodies;  // 0x8
};

}  // namespace NVFlex
