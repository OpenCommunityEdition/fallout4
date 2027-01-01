#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkRelocationInfo;
class hkStreamWriter;
struct hkResult;

class hkObjectWriter : public hkReferencedObject {
public:
    virtual hkResult writeObject(hkStreamWriter *, const void *, const hkClass &, hkRelocationInfo &) = 0;
    virtual hkResult writeRaw(hkStreamWriter *, const void *, int) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkObjectWriter);
};
