#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/util/hkserializemultimap.h"
#include "havok/common/serialize/util/hkstructurelayout.h"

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
        typedef const void *ObjectPointer;
        typedef const hkClass *ClassPointer;
        virtual void addObjectCallback(const void *&, const hkClass *&) = 0;
        HK_DECLARE_CLASS_ALLOCATOR(AddObjectListener);
    };
    struct Options {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Options);
        Options(const Options &);
        Options() : m_userTag(0), m_writeMetaInfo(false), m_writeSerializedFalse(false), m_contentsVersion(0) {}
        unsigned int m_userTag;
        hkStructureLayout m_layout;
        hkBool m_writeMetaInfo;
        hkBool m_writeSerializedFalse;
        const char *m_contentsVersion;
        hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
    };
    struct PendingWrite {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PendingWrite);
        const void *m_pointer;
        const hkClass *m_klass;
        const void *m_origPointer;
        const hkClass *m_origClass;
        int m_sectionIndex;
        int m_dataSize;
    };
    typedef const char *SectionTag;
    virtual void setContentsWithRegistry(const void *, const hkClass &, const hkVtableClassRegistry *, AddObjectListener *);
    virtual void setContents(const void *, const hkClass &, AddObjectListener *);
    virtual void addImport(const void *, const char *);
    virtual void addExport(const void *, const char *);
    virtual hkResult save(hkStreamWriter *, const Options &) = 0;
    virtual void addSection(const char *);
    virtual void setSectionForPointer(const void *, const char *);
    virtual void setSectionForClass(const hkClass &, const char *);
    HK_DECLARE_CLASS_ALLOCATOR(hkPackfileWriter);
    hkPackfileWriter(const Options &);
    virtual ~hkPackfileWriter();
    static void getCurrentVersion(char *, int);
protected:
    unsigned int findSectionFor(const void *, const hkClass &, const char *);
    void addObject(const void *, const hkClass &, const hkVtableClassRegistry *, AddObjectListener *, const char *);
    void addPendingWrite(const void *, const hkClass &, const void *, const hkClass &, const char *);
    int notDuplicateMetaData(const void *, const hkClass *);
    unsigned int sectionTagToIndex(const char *);
public:
    static const char *SECTION_TAG_DATA;
    static const char *SECTION_TAG_TYPES;
protected:
    hkArray<PendingWrite, hkContainerHeapAllocator> m_pendingWrites;
    hkPointerMap<const void *, int, hkContainerHeapAllocator> m_knownObjects;
    hkPointerMap<const void *, const char *, hkContainerHeapAllocator> m_imports;
    hkPointerMap<const void *, const char *, hkContainerHeapAllocator> m_exports;
    hkStringMap<const hkClass *, hkContainerHeapAllocator> m_knownClasses;
    hkPointerMap<const void *, const void *, hkContainerHeapAllocator> m_replacements;
    hkArray<char *, hkContainerHeapAllocator> m_knownSections;
    hkStringMap<int, hkContainerHeapAllocator> m_sectionTagToIndex;
    hkArray<hkVariant, hkContainerHeapAllocator> m_objectsWithUnregisteredClass;
    int m_contentsPtrPWIndex;
    int m_contentsClassPWIndex;
    int m_numDataInstances;
    int m_numClassInstances;
    hkPointerMap<const void *, unsigned int, hkContainerHeapAllocator> m_sectionOverrideByPointer;
    hkStringMap<unsigned int, hkContainerHeapAllocator> m_sectionOverrideByType;
    hkSerializeMultiMap<const void *, int, hkPointerMap<const void *, int, hkContainerHeapAllocator> > m_pwIndexesFromReferencedPointer;
    Options m_startOptions;
};
