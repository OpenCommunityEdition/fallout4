#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkFinishLoadedObjectFlag;

struct hkBinaryReal {
    enum RoundMode {
        ROUND,
        CEILING,
        FLOOR,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkBinaryReal);
    hkBinaryReal(hkFinishLoadedObjectFlag flag) {}
    hkBinaryReal(float storage) : m_storage(storage) {}
    hkBinaryReal(bool);
    hkBinaryReal();
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
private:
    float m_storage;  // 0x0
};
