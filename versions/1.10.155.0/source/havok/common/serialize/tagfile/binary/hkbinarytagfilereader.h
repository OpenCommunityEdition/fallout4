#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/serialize/tagfile/hktagfilereader.h"

class hkDataObject;
class hkDataWorld;
class hkStreamReader;
struct hkResult;
namespace hkBinaryTagfile { struct Header; }

class hkBinaryTagfileReader : public hkTagfileReader {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkBinaryTagfileReader);
    hkBinaryTagfileReader();
    virtual hkDataObject load(hkStreamReader *, hkDataWorld &);
    hkResult readHeader(hkStreamReader *, hkBinaryTagfile::Header &);
};
