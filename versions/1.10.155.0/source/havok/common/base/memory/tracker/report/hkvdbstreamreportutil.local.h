#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkOstream;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

struct _addressParams {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(_addressParams);
    hkOstream *m_output;
    hkArray<unsigned __int64, hkContainerHeapAllocator> *m_addresses;
    int m_index;
};
