#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/serialize/tagfile/hktagfilewriter.h"

class hkDataObject;
class hkStreamWriter;
struct hkResult;

class hkBinaryTagfileWriter : public hkTagfileWriter {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkBinaryTagfileWriter);
    virtual hkResult save(const hkDataObject &, hkStreamWriter *, hkTagfileWriter::AddDataObjectListener *, const hkTagfileWriter::Options &);
};
