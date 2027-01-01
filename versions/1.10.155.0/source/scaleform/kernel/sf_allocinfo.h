#pragma once

namespace Scaleform { struct AllocInfo; }

namespace Scaleform {

struct AllocInfo {
    AllocInfo(const Scaleform::AllocInfo &);
    AllocInfo(unsigned int, const char *, unsigned int);
    AllocInfo();
    unsigned int StatId;  // 0x0
};

}  // namespace Scaleform
