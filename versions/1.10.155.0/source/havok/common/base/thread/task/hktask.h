#pragma once
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkTask : public hkReferencedObject {
public:
    virtual void process() = 0;
    virtual void *getSpuElf() { return 0; }

    virtual void getName(hkStringBuf &name, hkStringBuf *detail) const {
        name = "Unnamed";
        if (detail) {
            *detail = "";
        }
    }

    HK_DECLARE_CLASS_ALLOCATOR(hkTask);
    hkTask() {}
};

struct hkTaskType {
};
