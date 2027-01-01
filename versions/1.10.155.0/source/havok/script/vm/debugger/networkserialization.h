#pragma once

namespace hkbInternal {

namespace hks {

union ui64layout {
    union {
        unsigned __int64 ui64;  // 0x0
        unsigned int ui32[2];  // 0x0
    };
};

}  // namespace hks

}  // namespace hkbInternal
