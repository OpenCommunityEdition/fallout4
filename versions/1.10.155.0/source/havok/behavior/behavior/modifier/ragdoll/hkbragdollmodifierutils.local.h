#pragma once
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

struct hkContainerHeapAllocator;

class hkbRealToIntMap {
public:
    union KeyUnion {
        union {
            float rKey;  // 0x0
            int iKey;  // 0x0
        };
    };
    hkbRealToIntMap(void *, int);
    void insert(float, int);
    bool hasKey(float);
    int getWithDefault(float, int);
private:
    hkPointerMap<int, int, hkContainerHeapAllocator> m_map;  // 0x0
};
