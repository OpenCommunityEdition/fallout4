#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkOstream;
struct hkTaskGraph;

class hkTaskGraphUtil {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTaskGraphUtil);
    static void printGraph(const hkTaskGraph &, hkOstream &);
};
