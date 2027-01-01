#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/serialize/packfile/hkpackfilewriter.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        bool supportsPredicates() const;
        int m_classVersion;  // 0x0
        hkStringPtr m_contentsVersion;  // 0x8
        hkStringPtr m_topLevelObject;  // 0x10
        unsigned short m_maxpredicate;  // 0x18
        hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;  // 0x20
    };
    virtual bool isEnabled() const;
    virtual hkResult saveXmlPackfile(const void *, const hkClass &, hkStreamWriter *, const hkPackfileWriter::Options &, hkPackfileWriter::AddObjectListener *, hkSerializeUtil::ErrorDetails *);
    virtual unsigned int isLoadable(const hkSerializeUtil::FormatDetails &);
    virtual hkResource * loadOldPackfile(hkStreamReader &, const hkSerializeUtil::FormatDetails &, hkSerializeUtil::ErrorDetails *);
    virtual hkObjectResource * loadOldPackfileOnHeap(hkStreamReader &, const hkSerializeUtil::FormatDetails &, hkSerializeUtil::ErrorDetails *);
    virtual hkResult readXmlPackfileHeader(hkStreamReader *, hkSerializeDeprecated::XmlPackfileHeader &, hkSerializeUtil::ErrorDetails *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSerializeDeprecated();
    static void initDeprecated();
};
