#pragma once

namespace hkSerializerHostDetection {

struct EndPadding {
    struct Quad {
        Quad();
        int x[4];
    };
    Quad q;
    int y;
};

}  // namespace hkSerializerHostDetection
