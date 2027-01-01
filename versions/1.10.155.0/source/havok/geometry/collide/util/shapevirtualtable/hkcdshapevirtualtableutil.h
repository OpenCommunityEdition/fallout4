#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkcdShape;

struct hkcdShapeVirtualTableUtil {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdShapeVirtualTableUtil);
    static void patchVirtualTable(hkcdShape *);
    static unsigned __int64 s_virtualTablePatches[0];
};
