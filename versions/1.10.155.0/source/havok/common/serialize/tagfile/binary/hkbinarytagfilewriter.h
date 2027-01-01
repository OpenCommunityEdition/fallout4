#pragma once
#include "havok/source/common/serialize/tagfile/hktagfilewriter.h"

class hkDataObject;
class hkStreamWriter;
struct hkResult;

class hkBinaryTagfileWriter : public hkTagfileWriter {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual hkResult save(const hkDataObject &, hkStreamWriter *, hkTagfileWriter::AddDataObjectListener *, const hkTagfileWriter::Options &);
};
