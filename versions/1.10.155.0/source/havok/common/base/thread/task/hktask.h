#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkStringBuf;

class hkTask : public hkReferencedObject {
public:
    virtual void process() = 0;
    virtual void *getSpuElf();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
    HK_DECLARE_CLASS_ALLOCATOR(hkTask);
    hkTask();
};

struct hkTaskType {
};
