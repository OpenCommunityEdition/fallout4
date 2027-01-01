#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/serialize/tagfile/hktagfilereader.h"

class hkDataObject;
class hkDataWorld;
class hkStreamReader;
struct hkResult;
namespace hkXmlTagfile { struct Header; }

class hkXmlTagfileReader : public hkTagfileReader {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkXmlTagfileReader);
    virtual hkDataObject load(hkStreamReader *, hkDataWorld &);
    hkResult readHeader(hkStreamReader *, hkXmlTagfile::Header &);
};
