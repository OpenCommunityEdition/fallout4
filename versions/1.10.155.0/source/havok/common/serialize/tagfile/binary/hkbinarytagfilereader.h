#pragma once
#include "havok/common/serialize/tagfile/hktagfilereader.h"

class hkDataObject;
class hkDataWorld;
class hkStreamReader;
struct hkResult;
namespace hkBinaryTagfile { struct Header; }

class hkBinaryTagfileReader : public hkTagfileReader {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkBinaryTagfileReader();
    virtual hkDataObject load(hkStreamReader *, hkDataWorld &);
    hkResult readHeader(hkStreamReader *, hkBinaryTagfile::Header &);
};
