#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/util/hkserializemultimap.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/serialize/util/hkstructurelayout.h"

class hkClass;
class hkStreamWriter;
class hkVtableClassRegistry;
struct hkContainerHeapAllocator;
struct hkResult;
struct hkVariant;

class hkPackfileWriter : public hkReferencedObject {
public:
    class AddObjectListener : public hkReferencedObject {
    public:
        typedef const void * ObjectPointer;
        typedef const hkClass * ClassPointer;
        virtual void addObjectCallback(const void *&, const hkClass *&) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct Options {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Options(const hkPackfileWriter::Options &);
        Options();
        unsigned int m_userTag;  // 0x0
        hkStructureLayout m_layout;  // 0x4
        hkBool m_writeMetaInfo;  // 0x8
        hkBool m_writeSerializedFalse;  // 0x9
        const char * m_contentsVersion;  // 0x10
        hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;  // 0x18
    };
    struct PendingWrite {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const void * m_pointer;  // 0x0
        const hkClass * m_klass;  // 0x8
        const void * m_origPointer;  // 0x10
        const hkClass * m_origClass;  // 0x18
        int m_sectionIndex;  // 0x20
        int m_dataSize;  // 0x24
    };
    typedef const char * SectionTag;
    virtual void setContentsWithRegistry(const void *, const hkClass &, const hkVtableClassRegistry *, hkPackfileWriter::AddObjectListener *);
    virtual void setContents(const void *, const hkClass &, hkPackfileWriter::AddObjectListener *);
    virtual void addImport(const void *, const char *);
    virtual void addExport(const void *, const char *);
    virtual hkResult save(hkStreamWriter *, const hkPackfileWriter::Options &) = 0;
    virtual void addSection(const char *);
    virtual void setSectionForPointer(const void *, const char *);
    virtual void setSectionForClass(const hkClass &, const char *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPackfileWriter(const hkPackfileWriter::Options &);
    virtual ~hkPackfileWriter();
    static void getCurrentVersion(char *, int);
protected:
    unsigned int findSectionFor(const void *, const hkClass &, const char *);
    void addObject(const void *, const hkClass &, const hkVtableClassRegistry *, hkPackfileWriter::AddObjectListener *, const char *);
    void addPendingWrite(const void *, const hkClass &, const void *, const hkClass &, const char *);
    int notDuplicateMetaData(const void *, const hkClass *);
    unsigned int sectionTagToIndex(const char *);
public:
    static const char * SECTION_TAG_DATA;
    static const char * SECTION_TAG_TYPES;
protected:
    hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator> m_pendingWrites;  // 0x10
    hkPointerMap<const void *, int, hkContainerHeapAllocator> m_knownObjects;  // 0x20
    hkPointerMap<const void *, const char *, hkContainerHeapAllocator> m_imports;  // 0x30
    hkPointerMap<const void *, const char *, hkContainerHeapAllocator> m_exports;  // 0x40
    hkStringMap<const hkClass *, hkContainerHeapAllocator> m_knownClasses;  // 0x50
    hkPointerMap<const void *, const void *, hkContainerHeapAllocator> m_replacements;  // 0x68
    hkArray<char *, hkContainerHeapAllocator> m_knownSections;  // 0x78
    hkStringMap<int, hkContainerHeapAllocator> m_sectionTagToIndex;  // 0x88
    hkArray<hkVariant, hkContainerHeapAllocator> m_objectsWithUnregisteredClass;  // 0xa0
    int m_contentsPtrPWIndex;  // 0xb0
    int m_contentsClassPWIndex;  // 0xb4
    int m_numDataInstances;  // 0xb8
    int m_numClassInstances;  // 0xbc
    hkPointerMap<const void *, unsigned int, hkContainerHeapAllocator> m_sectionOverrideByPointer;  // 0xc0
    hkStringMap<unsigned int, hkContainerHeapAllocator> m_sectionOverrideByType;  // 0xd0
    hkSerializeMultiMap<const void *, int, hkPointerMap<const void *, int, hkContainerHeapAllocator> > m_pwIndexesFromReferencedPointer;  // 0xe8
    hkPackfileWriter::Options m_startOptions;  // 0x110
};
