#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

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
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Component);
            PatchType type;
            const void *patch;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PatchInfo);
        const char *oldName;
        const char *newName;
        int oldVersion;
        int newVersion;
        const PatchInfo::Component *component;
        int numComponent;
    };
    struct DependsPatch {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DependsPatch);
        const char *name;
        int version;
    };
    struct MemberRenamedPatch {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemberRenamedPatch);
        const char *oldName;
        const char *newName;
    };
    struct MemberAddedPatch {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemberAddedPatch);
        const char *name;
        hkLegacyType::Type type;
        const char *typeName;
        int tuples;
        const void *defaultPtr;
    };
    struct MemberRemovedPatch {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemberRemovedPatch);
        const char *name;
        hkLegacyType::Type type;
        const char *typeName;
        int tuples;
    };
    struct SetParentPatch {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SetParentPatch);
        const char *oldParent;
        const char *newParent;
    };
    struct FunctionPatch {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(FunctionPatch);
        const char *name;
        void (*function)(hkDataObject &);
    };
    struct CastPatch {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CastPatch);
        const char *name;
    };
    struct DefaultChangedPatch {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DefaultChangedPatch);
        const char *name;
        const void *defaultPtr;
    };
    class ClassWrapper : public hkReferencedObject {
    public:
        virtual hkDataClassImpl *wrapClass(hkDataWorld *, const char *) = 0;
        HK_DECLARE_CLASS_ALLOCATOR(ClassWrapper);
    };
    class UidFromClassVersion {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(UidFromClassVersion);
        ~UidFromClassVersion();
        unsigned __int64 get(const char *, int) const;
        const char *getName(unsigned __int64) const;
        int getVersion(unsigned __int64) const;
    private:
        const char *cache(const char *) const;
        hkStringMap<int, hkContainerHeapAllocator> m_indexFromName;
        hkArray<const char *, hkContainerHeapAllocator> m_names;
        hkStringMap<char *, hkContainerHeapAllocator> m_cachedNames;
    };
    typedef void (*Function)(hkDataObject &);
    typedef hkStringMap<hkDataClassImpl *, hkContainerHeapAllocator> ClassImplFromName;
    HK_DECLARE_CLASS_ALLOCATOR(hkVersionPatchManager);
    hkVersionPatchManager();
    virtual ~hkVersionPatchManager();
    hkResult applyPatches(hkDataWorld &, ClassWrapper *) const;
    void addPatch(const PatchInfo *);
    hkResult recomputePatchDependencies() const;
    hkResult applyPatchesDebug(hkDataWorld &) const;
    const hkArray<const PatchInfo *, hkContainerHeapAllocator> &getPatches() const;
    unsigned __int64 getUid(const char *, int) const;
    const char *getClassName(unsigned __int64) const;
    int getClassVersion(unsigned __int64) const;
    int getPatchIndex(unsigned __int64 uid) const { return m_patchIndexFromUid.getWithDefault(uid, -1); }
    const PatchInfo *getPatch(int patchIndex) const { return m_patchInfos[patchIndex]; }
    int getNumPatches() const { return m_patchInfos.getSize(); }
    int findLastPatchIndexForUid(unsigned __int64, unsigned int) const;
    void clearPatches();
    void clearProductPatches(const char *);
private:
    hkResult preparePatches(hkDataWorld &, ClassWrapper *, hkArray<const PatchInfo *, hkContainerHeapAllocator> &) const;
    UidFromClassVersion *m_uidFromClassVersion;
    hkArray<const PatchInfo *, hkContainerHeapAllocator> m_patchInfos;
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_patchIndexFromUid;
    hkCriticalSection m_section;
};

class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDefaultClassWrapper);
    virtual hkDataClassImpl *wrapClass(hkDataWorld *, const char *);
    hkDefaultClassWrapper(const hkClassNameRegistry *);
protected:
    hkRefPtr<const hkClassNameRegistry> m_nameReg;
};
