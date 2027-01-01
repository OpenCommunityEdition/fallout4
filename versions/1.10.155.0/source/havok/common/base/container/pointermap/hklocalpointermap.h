#pragma once
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

struct hkContainerHeapAllocator;

template <class T, class U, class V>
class hkLocalPointerMap : public hkPointerMap<T, U, hkContainerHeapAllocator> {
public:
    hkLocalPointerMap(int);
    ~hkLocalPointerMap();
    unsigned int insert(T, U);
private:
    hkPadSpu<char *> m_data;
    int m_numData;
};
