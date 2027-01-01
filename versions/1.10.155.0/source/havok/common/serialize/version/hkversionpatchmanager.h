#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/typemanager/hktypemanager.h"

class hkClassNameRegistry;
class hkDataClassImpl;
class hkDataObject;
class hkDataWorld;
class hkVersionPatchManager;
struct hkContainerHeapAllocator;
struct hkResult;

class hkVersionPatchManager : public hkReferencedObject, public hkSingleton<hkVersionPatchManager> {
public:
    enum PatchType {
        PATCH_INVALID,
        PATCH_MEMBER_ADDED,
        PATCH_MEMBER_REMOVED,
        PATCH_MEMBER_RENAMED,
        PATCH_MEMBER_DEFAULT_SET,
        PATCH_FUNCTION,
        PATCH_CAST,
        PATCH_DEPENDS,
        PATCH_PARENT_SET,
        PATCH_END,
    };
    struct PatchInfo {
        struct Component {
            static void * operator new(unsigned __int64, void *);
            static void * operator new(unsigned __int64);
            static void operator delete(void *, void *);
            static void operator delete(void *, unsigned __int64);
            static void * operator new[](unsigned __int64, void *);
            static void operator delete[](void *, void *);
            hkVersionPatchManager::PatchType type;  // 0x0
            const void * patch;  // 0x8
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * oldName;  // 0x0
        const char * newName;  // 0x8
        int oldVersion;  // 0x10
        int newVersion;  // 0x14
        const hkVersionPatchManager::PatchInfo::Component * component;  // 0x18
        int numComponent;  // 0x20
    };
    struct DependsPatch {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * name;  // 0x0
        int version;  // 0x8
    };
    struct MemberRenamedPatch {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * oldName;  // 0x0
        const char * newName;  // 0x8
    };
    struct MemberAddedPatch {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * name;  // 0x0
        hkLegacyType::Type type;  // 0x8
        const char * typeName;  // 0x10
        int tuples;  // 0x18
        const void * defaultPtr;  // 0x20
    };
    struct MemberRemovedPatch {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * name;  // 0x0
        hkLegacyType::Type type;  // 0x8
        const char * typeName;  // 0x10
        int tuples;  // 0x18
    };
    struct SetParentPatch {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * oldParent;  // 0x0
        const char * newParent;  // 0x8
    };
    struct FunctionPatch {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * name;  // 0x0
        void (*function)(hkDataObject &);  // 0x8
    };
    struct CastPatch {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * name;  // 0x0
    };
    struct DefaultChangedPatch {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * name;  // 0x0
        const void * defaultPtr;  // 0x8
    };
    class ClassWrapper : public hkReferencedObject {
    public:
        virtual hkDataClassImpl * wrapClass(hkDataWorld *, const char *) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    class UidFromClassVersion {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ~UidFromClassVersion();
        unsigned __int64 get(const char *, int) const;
        const char * getName(unsigned __int64) const;
        int getVersion(unsigned __int64) const;
    private:
        const char * cache(const char *) const;
        hkStringMap<int, hkContainerHeapAllocator> m_indexFromName;  // 0x0
        hkArray<const char *, hkContainerHeapAllocator> m_names;  // 0x18
        hkStringMap<char *, hkContainerHeapAllocator> m_cachedNames;  // 0x28
    };
    typedef void (*Function)(hkDataObject &);
    typedef hkStringMap<hkDataClassImpl *, hkContainerHeapAllocator> ClassImplFromName;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVersionPatchManager();
    virtual ~hkVersionPatchManager();
    hkResult applyPatches(hkDataWorld &, hkVersionPatchManager::ClassWrapper *) const;
    void addPatch(const hkVersionPatchManager::PatchInfo *);
    hkResult recomputePatchDependencies() const;
    hkResult applyPatchesDebug(hkDataWorld &) const;
    const hkArray<const hkVersionPatchManager::PatchInfo *, hkContainerHeapAllocator> & getPatches() const;
    unsigned __int64 getUid(const char *, int) const;
    const char * getClassName(unsigned __int64) const;
    int getClassVersion(unsigned __int64) const;
    int getPatchIndex(unsigned __int64) const;
    const hkVersionPatchManager::PatchInfo * getPatch(int) const;
    int getNumPatches() const;
    int findLastPatchIndexForUid(unsigned __int64, unsigned int) const;
    void clearPatches();
    void clearProductPatches(const char *);
private:
    hkResult preparePatches(hkDataWorld &, hkVersionPatchManager::ClassWrapper *, hkArray<const hkVersionPatchManager::PatchInfo *, hkContainerHeapAllocator> &) const;
    hkVersionPatchManager::UidFromClassVersion * m_uidFromClassVersion;  // 0x10
    hkArray<const hkVersionPatchManager::PatchInfo *, hkContainerHeapAllocator> m_patchInfos;  // 0x18
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_patchIndexFromUid;  // 0x28
    hkCriticalSection m_section;  // 0x38
};

class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual hkDataClassImpl * wrapClass(hkDataWorld *, const char *);
    hkDefaultClassWrapper(const hkClassNameRegistry *);
protected:
    hkRefPtr<const hkClassNameRegistry> m_nameReg;  // 0x10
};
