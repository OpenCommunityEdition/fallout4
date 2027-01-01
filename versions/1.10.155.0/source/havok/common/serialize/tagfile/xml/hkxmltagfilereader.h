#pragma once
#include "havok/common/serialize/tagfile/hktagfilereader.h"

class hkDataObject;
class hkDataWorld;
class hkStreamReader;
struct hkResult;
namespace hkXmlTagfile { struct Header; }

class hkXmlTagfileReader : public hkTagfileReader {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual hkDataObject load(hkStreamReader *, hkDataWorld &);
    hkResult readHeader(hkStreamReader *, hkXmlTagfile::Header &);
};
