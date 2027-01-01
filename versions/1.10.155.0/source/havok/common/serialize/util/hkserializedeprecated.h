#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/serialize/packfile/hkpackfilewriter.h"

class hkClass;
class hkObjectResource;
class hkResource;
class hkSerializeDeprecated;
class hkStreamReader;
class hkStreamWriter;
struct hkContainerHeapAllocator;
struct hkResult;
namespace hkSerializeUtil { struct ErrorDetails; struct FormatDetails; }

class hkSerializeDeprecated : public hkReferencedObject, public hkSingleton<hkSerializeDeprecated> {
public:
    struct XmlPackfileHeader {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(XmlPackfileHeader);
        bool supportsPredicates() const { return m_classVersion >= 10; }
        int m_classVersion;
        hkStringPtr m_contentsVersion;
        hkStringPtr m_topLevelObject;
        unsigned short m_maxpredicate;
        hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
    };
    virtual bool isEnabled() const;
    virtual hkResult saveXmlPackfile(const void *, const hkClass &, hkStreamWriter *, const hkPackfileWriter::Options &, hkPackfileWriter::AddObjectListener *, hkSerializeUtil::ErrorDetails *);
    virtual unsigned int isLoadable(const hkSerializeUtil::FormatDetails &);
    virtual hkResource *loadOldPackfile(hkStreamReader &, const hkSerializeUtil::FormatDetails &, hkSerializeUtil::ErrorDetails *);
    virtual hkObjectResource *loadOldPackfileOnHeap(hkStreamReader &, const hkSerializeUtil::FormatDetails &, hkSerializeUtil::ErrorDetails *);
    virtual hkResult readXmlPackfileHeader(hkStreamReader *, XmlPackfileHeader &, hkSerializeUtil::ErrorDetails *);
    HK_DECLARE_CLASS_ALLOCATOR(hkSerializeDeprecated);
    hkSerializeDeprecated() {}
    static void initDeprecated();
};
