#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkDataObject;
class hkDataWorld;
class hkStreamReader;
template <class T, class U> class hkEnum;

class hkTagfileReader : public hkReferencedObject {
public:
    enum FormatType {
        FORMAT_ERROR,
        FORMAT_UNKNOWN,
        FORMAT_BINARY,
    };
    virtual hkDataObject load(hkStreamReader *, hkDataWorld &) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static hkEnum<hkTagfileReader::FormatType, int> detectFormat(hkStreamReader *);
};
