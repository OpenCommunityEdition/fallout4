#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkDataObject;
class hkDataWorld;
class hkStreamReader;
template <class ENUM, class STORAGE> class hkEnum;

class hkTagfileReader : public hkReferencedObject {
public:
    enum FormatType {
        FORMAT_ERROR,
        FORMAT_UNKNOWN,
        FORMAT_BINARY,
    };
    virtual hkDataObject load(hkStreamReader *, hkDataWorld &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkTagfileReader);
    static hkEnum<FormatType, int> detectFormat(hkStreamReader *);
};
