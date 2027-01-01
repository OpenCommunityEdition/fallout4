#pragma once

namespace hkSerializerHostDetection {

struct EndPadding {
    struct Quad {
        Quad();
        int x[4];  // 0x0
    };
    hkSerializerHostDetection::EndPadding::Quad q;  // 0x0
    int y;  // 0x10
};

}  // namespace hkSerializerHostDetection
