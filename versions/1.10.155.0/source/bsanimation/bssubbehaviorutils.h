#pragma once

namespace BSSubBehaviorUtils {

struct BehaviorID {
    unsigned int uiBehaviorCRC;  // 0x0
    unsigned int uiAnimationPathCRC;  // 0x4
};

union BehaviorIDUnion {
    union {
        unsigned __int64 ulLookupVal;  // 0x0
        BSSubBehaviorUtils::BehaviorID BehaviorCRCs;  // 0x0
    };
};

}  // namespace BSSubBehaviorUtils
