#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417dbb20
// hkDataObjectUtil::toObjectWithRegistry   hkdataobjectutil.cpp:474
namespace f4m_1417dbb30 {
class hkObjectResource;
class hkDataObject;
class hkTypeInfoRegistry;

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
};

// Copier (hkDataObjectUtil.cpp): turns an hkDataObject tree into native objects.
struct Copier
{
	__forceinline Copier(const hkClassNameRegistry* classReg, hkBool32 destroyOnCopy)
		: m_doneObjectIndex(-1), m_classReg(classReg), m_vtableReg(0), m_pass(1), m_destroyOnCopy(destroyOnCopy)
	{
	}
	~Copier();

	hkObjectResource* toObject(const hkDataObject& src, const hkTypeInfoRegistry* typeReg);

	hkArray<void*> m_allocations;
	hkArray<void*> m_pendingObjects;
	hkPointerMap<const void*, void*> m_copyFromOriginal;
	int m_doneObjectIndex;
	hkPointerMap<const void*, int> m_classIndexFromName;
	hkArray<void*> m_exports;
	hkArray<void*> m_imports;
	hkRefPtr<const hkClassNameRegistry> m_classReg;
	void* m_vtableReg;
	int m_pass;
	hkBool32 m_destroyOnCopy;
};

// Havok 2014.1 hkDataObjectUtil.h
namespace hkDataObjectUtil
{
	hkObjectResource* __cdecl toObjectWithRegistry(const hkDataObject& src, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, hkBool32 destroyOnCopy);
}

// src: PC_PDB_2019 0x1417dbb30
hkObjectResource* __cdecl hkDataObjectUtil::toObjectWithRegistry(const hkDataObject& src, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, hkBool32 destroyOnCopy)
{
	Copier copier(classReg, destroyOnCopy);
	return copier.toObject(src, typeReg);
}
}   // namespace f4m_1417dbb30

// @f4 0x1417dc3d0
// Copier::Copier   hkdataobjectutil.cpp:104
namespace f4m_1417dc3e0 {
class hkClassNameRegistry : public hkReferencedObject
{
};

class hkPackfileData : public hkReferencedObject
{
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template <class K, class V>
class hkSerializeMultiMap
{
public:
    hkSerializeMultiMap() : m_freeChainStart(-1) {}

    hkArray<V> m_valueChain;
    hkMap<K, int> m_indexMap;
    int m_freeChainStart;
};

struct Copier
{
    struct PointerPatch
    {
        void* a;
        void* b;
    };
    struct LiveObjectInfo
    {
        void* a;
    };

    Copier(const hkClassNameRegistry* creg, unsigned int allocatedOnHeap, unsigned int destroyOnCopy);

    hkArray<hkDataObject_Handle> m_todos;
    hkSerializeMultiMap<hkDataObject_Handle, PointerPatch> m_pointerPatchesFromHandle;
    hkMap<hkDataObject_Handle, LiveObjectInfo> m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;
    hkRefPtr<const hkClassNameRegistry> m_classReg;
    hkRefPtr<hkPackfileData> m_trackedData;
    unsigned int m_allocatedOnHeap;
    unsigned int m_destroyOnCopy;
};

// src: PC_PDB_2019 0x1417dc3e0
Copier::Copier(const hkClassNameRegistry* creg, unsigned int allocatedOnHeap, unsigned int destroyOnCopy)
    : m_classReg(creg), m_allocatedOnHeap(allocatedOnHeap), m_destroyOnCopy(destroyOnCopy)
{
}
}   // namespace f4m_1417dc3e0

// @f4 0x1417dd540
// Copier::deepCopyToNative   hkdataobjectutil.cpp:338
namespace f4m_1417dd550 {
struct hkDataObject_Handle {
    void *p0, *p1;
    hkDataObject_Handle() : p0(0), p1(0) {}
};
class hkDataWorld;
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();
    unsigned short m_externalCount, m_memSize;
    int m_count;
    void removeExternalReference() {
        --m_externalCount;
        if (!--m_count) delete this;
    }
};
class hkDataClassImpl : public hkDataRefCounted {
public:
    virtual const hkDataWorld *getWorld() const = 0;
};
class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual const hkDataClassImpl *getClass() const = 0;
    virtual void member3() = 0;
    virtual void member4() = 0;
    virtual void member5() = 0;
    virtual void member6() = 0;
    virtual void member7() = 0;
    virtual void member8() = 0;
    virtual void member9() = 0;
    virtual void member10() = 0;
    virtual void member11() = 0;
    virtual void member12() = 0;
    virtual void member13() = 0;
    virtual void member14() = 0;
    virtual void member15() = 0;
    virtual void member16() = 0;
    virtual void member17() = 0;
    virtual void member18() = 0;
    virtual void member19() = 0;
    virtual void member20() = 0;
    virtual void member21() = 0;
    virtual void member22() = 0;
    virtual void member23() = 0;
    virtual void member24() = 0;
    virtual void member25() = 0;
    virtual void member26() = 0;
    virtual void member27() = 0;
    virtual void destroyMembers() = 0;
};
class hkDataObject {
public:
    hkDataObjectImpl *m_impl;
    ~hkDataObject() { if (m_impl) m_impl->removeExternalReference(); }
    hkDataObject_Handle getHandle() const {
        hkDataObject_Handle none;
        return m_impl ? m_impl->getHandle() : none;
    }
};
class hkDataWorld : public hkReferencedObject {
public:
    virtual void newClass() = 0;
    virtual void newObject() = 0;
    virtual void newArray() = 0;
    virtual void getType() = 0;
    virtual void getContents() = 0;
    virtual void findAllClasses() = 0;
    virtual void findClass() = 0;
    virtual hkDataObject findObject(const hkDataObject_Handle &) const = 0;
};

class hkDataObjectToNative {
public:
    struct CopyInfoOut {
        struct Patch { hkDataObject_Handle handle; void* addr; hkBool isVariant, isOwning; };
        struct Allocation { void* m_object; int m_size; };
        hkArray<Patch, hkContainerTempAllocator> m_patches;
        hkArray<Allocation, hkContainerTempAllocator> m_allocations;
    };
    hkDataObjectToNative(void* classReg, int flags) : m_classReg(classReg), m_flags(flags) {}
    hkVariant allocateObject(const hkDataObject& obj, CopyInfoOut& info);
    hkResult fillNativeMembers(void* dst, const hkDataObject& src, CopyInfoOut& info);
private:
    void* m_classReg;
    int m_flags;
};

extern void hkSerializeMultiMap_clear(void *self);
extern void hkMapBase_clear(void *self);

struct Copier {
    struct PointerPatch { void* m_addr; hkBool m_isVariant, m_isOwning; };
    struct LiveObjectInfo { hkVariant m_variant; int m_refCount, m_size; };
    struct Pending { PointerPatch value; int next; };
    struct LivePair { hkDataObject_Handle key; LiveObjectInfo value; };
    hkArray<hkDataObject_Handle> m_todos;
    struct { Pending* nodes; char index[32]; } m_pointerPatchesFromHandle;
    struct { LivePair* entries; int size, mask; } m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;
    void* m_classReg;
    void* m_trackedData;
    unsigned m_allocatedOnHeap, m_destroyOnCopy;
    hkResult resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle);
    void markAsDone(const hkDataObject_Handle& handle, hkVariant& v, int objectSize);
    hkResult processPointersAndAllocations(const hkDataObjectToNative::CopyInfoOut& info);
    hkVariant deepCopyToNative(const hkDataObject& obj);
};

// src: PC_PDB_2019 0x1417dd550
hkVariant Copier::deepCopyToNative(const hkDataObject& obj) {
    const hkDataWorld* world = obj.m_impl->getClass()->getWorld();
    hkDataObjectToNative::CopyInfoOut info;
    hkDataObjectToNative toNative(m_classReg, m_allocatedOnHeap);
    info.m_patches.reserve(32);
    hkVariant result = {0, 0};
    {
        PointerPatch patch = {&result, true, true};
        resolvePointer(patch, obj.getHandle());
    }
    while (m_todos.getSize()) {
        hkDataObject_Handle handle = m_todos.back();
        if (!handle.p0) {
            m_todos.popBack();
            m_copyStack.popBack();
            continue;
        }
        m_copyStack.pushBack(handle);
        m_todos.back() = hkDataObject_Handle();
        hkDataObject object = world->findObject(handle);
        hkVariant v = toNative.allocateObject(object, info);
        if (!v.m_object) {
            hkSerializeMultiMap_clear(&m_pointerPatchesFromHandle);
            m_todos.clear();
            hkMapBase_clear(&m_liveInfoFromHandle);
            hkVariant none = {0, 0};
            return none;
        }
        int size = -1;
        hkDataObjectToNative::CopyInfoOut::Allocation& last = info.m_allocations[info.m_allocations.getSize() - 1];
        if (last.m_object == v.m_object) size = last.m_size;
        markAsDone(handle, v, size);
        toNative.fillNativeMembers(v.m_object, object, info);
        if (processPointersAndAllocations(info) != HK_SUCCESS) {
            hkSerializeMultiMap_clear(&m_pointerPatchesFromHandle);
            m_todos.clear();
            hkMapBase_clear(&m_liveInfoFromHandle);
            hkVariant none = {0, 0};
            return none;
        }
        info.m_allocations.clear();
        info.m_patches.clear();
        if (m_destroyOnCopy) object.m_impl->destroyMembers();
    }
    return result;
}
}   // namespace f4m_1417dd550
