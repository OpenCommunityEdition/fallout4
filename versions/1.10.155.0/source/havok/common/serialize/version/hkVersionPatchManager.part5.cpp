#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "havok_base.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417f4f60
// hkVersionPatchManager::~hkVersionPatchManager   hkversionpatchmanager.cpp:209
namespace f4m_1417f4f70 {
struct Object2;
struct Object3;
struct Object4;

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58;
};

struct Object3
{
    virtual void vf0() throw();
    virtual void vf1() throw();
    virtual void vf2(void*, int) throw();
};

struct Object4
{
    virtual void vf0() throw();
    virtual void vf1() throw();
    virtual void vf2() throw();
    virtual void vf3() throw();
    virtual void vf4(void*, int) throw();
};

extern int hkMemoryRouter_s_memoryRouter;
extern uint8_t DAT_142c4a7c0[];
extern uint8_t DAT_142dca0b8[];
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*) throw();
void hkMapBase_dtor(void*) throw();
void hkMapBase_clearAndDeallocate(void*, void*) throw();
void hkVersionPatchManager_UidFromClassVersion_dtor(void*) throw();
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int) throw();

struct hkBaseObject
{
    void* vtbl;
    uint64_t baseFields;

    ~hkBaseObject() throw()
    {
        vtbl = DAT_142c4a7c0;
    }
};

struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() throw()
    {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0)
        {
            ((Object4*)hkContainerHeapAllocator_s_alloc)->vf4(m_data, (cap & 0x3fffffff) * 8);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkMap
{
    uint8_t data[0x10];

    ~hkMap() throw()
    {
        hkMapBase_clearAndDeallocate(this, &hkContainerHeapAllocator_s_alloc);
        hkMapBase_dtor(this);
    }
};

struct hkCriticalSection
{
    uint8_t data[0x28];

    ~hkCriticalSection() throw()
    {
        DeleteCriticalSection(this);
    }
};

struct hkVersionPatchManager : public hkBaseObject
{
    void* m_uidFromClassVersion;
    hkArray m_patches;
    hkMap m_map;
    hkCriticalSection m_criticalSection;

    ~hkVersionPatchManager() throw();
};

hkVersionPatchManager::~hkVersionPatchManager() throw()
{
    vtbl = DAT_142dca0b8;
    void* value = m_uidFromClassVersion;
    if (value != 0)
    {
        hkVersionPatchManager_UidFromClassVersion_dtor(value);
        Object2* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(value, 0x40);
    }
}
}   // namespace f4m_1417f4f70

// @f4 0x1417f5160
// hkVersionPatchManager::addPatch   hkversionpatchmanager.cpp:1236
namespace f4m_1417f5170 {
class hkMemoryAllocator;

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkArrayUtil::_reserveMore)
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil_reserveMore(alloc, this, sizeof(T));
        m_data[m_size] = t;
        m_size++;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t) { this->_pushBack(hkContainerHeapAllocator_s_alloc, t); }
};

// src: Havok (hkMapOperations<K>)
template <class K>
struct hkMapOperations
{
};

// src: Havok (hkMapBase<K, V, Ops>; only clear() is used here)
template <class K, class V, class Ops>
class hkMapBase
{
public:
    void clear();

    void* m_elem;              // 00
    int m_numElems;            // 08
    int m_hashMod;             // 0c
};

// src: PC_PDB_2019 (hkVersionPatchManager, reduced to the members used here)
class hkVersionPatchManager
{
public:
    struct PatchInfo;

    void addPatch(const PatchInfo* p);

    void* vtable;                                           // 00
    unsigned int m_memSizeAndRefCount;                      // 08
    void* m_uidFromClassVersion;                            // 10
    hkArray<const PatchInfo*> m_patchInfos;                 // 18
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_patchIndexFromUid;   // 28
};

// src: PC_PDB_2019 (isValidPatch)
unsigned int isValidPatch(const hkVersionPatchManager::PatchInfo* p);

// src: PC_PDB_2019 0x1417f5170
// Registers a patch and invalidates the uid lookup, which is rebuilt on demand.
void hkVersionPatchManager::addPatch(const PatchInfo* p)
{
    if (isValidPatch(p)) {
        m_patchInfos.pushBack(p);
        m_patchIndexFromUid.clear();
    }
}
}   // namespace f4m_1417f5170

// @f4 0x1417f5f40
// hkVersionPatchManager::applyPatchesDebug   hkversionpatchmanager.cpp:1047
namespace f4m_1417f5f50 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void applyPatchesFinally(void*, void*, void*);

void* hkVersionPatchManager_applyPatchesDebug(Object* apArg1, void* apArg2, void* apArg3)
{
    applyPatchesFinally(apArg2, apArg3, &apArg1->m18);
    return apArg2;
}
}   // namespace f4m_1417f5f50

// @f4 0x1417f5f80
// hkVersionPatchManager::getUid   hkversionpatchmanager.cpp:219
namespace f4m_1417f5f90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkVersionPatchManager_UidFromClassVersion_get(void*);

void hkVersionPatchManager_getUid(Object* apArg1)
{
    hkVersionPatchManager_UidFromClassVersion_get(apArg1->m10);
}
}   // namespace f4m_1417f5f90

// @f4 0x1417f5f90
// hkVersionPatchManager::getClassName   hkversionpatchmanager.cpp:224
namespace f4m_1417f5fa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkVersionPatchManager_UidFromClassVersion_getName(void*);

void hkVersionPatchManager_getClassName(Object* apArg1)
{
    hkVersionPatchManager_UidFromClassVersion_getName(apArg1->m10);
}
}   // namespace f4m_1417f5fa0

// @f4 0x1417f5fa0
// hkVersionPatchManager::getClassVersion   hkversionpatchmanager.cpp:229
namespace f4m_1417f5fb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkVersionPatchManager_UidFromClassVersion_getVersion(void*);

void hkVersionPatchManager_getClassVersion(Object* apArg1)
{
    hkVersionPatchManager_UidFromClassVersion_getVersion(apArg1->m10);
}
}   // namespace f4m_1417f5fb0

// @f4 0x1417f6140
// hkVersionPatchManager::clearProductPatches   hkversionpatchmanager.cpp:191
namespace f4m_1417f6150 {
// src: PC_PDB_2019 0x1417f6150

// Only the declarations needed in this unit; the game's implementations are linked elsewhere.
struct hkStringMapOperations {};

template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_cachedIterator;

    hkCachedHashMap(Operations operations) throw();
    ~hkCachedHashMap();
};

class hkVersionPatchManager : public hkReferencedObject
{
public:
    struct PatchInfo
    {
        unsigned int m_version;   // +0x00
        char const* m_name;       // +0x08
    };

    class UidFromClassVersion
    {
    public:
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_byName;  // +0x00
        hkArray<PatchInfo const*, hkContainerHeapAllocator> m_infos;                // +0x18
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_byUid;   // +0x28

        __forceinline void* operator new(hk_size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }
        __forceinline void operator delete(void* p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(sizeof(UidFromClassVersion)));
        }
        __forceinline void* operator new(hk_size_t, void* p) { return p; }
        __forceinline void operator delete(void*, void*) {}

        UidFromClassVersion()
            : m_byName(hkStringMapOperations()), m_infos(), m_byUid(hkStringMapOperations()) {}
        ~UidFromClassVersion();
    };

    UidFromClassVersion* m_uidFromClassVersion;                                       // +0x10
    hkArray<PatchInfo const*, hkContainerHeapAllocator> m_patchInfos;                  // +0x18
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_patchIndexFromUid; // +0x28
    char m_section[0x28];                                                             // +0x38

    void clearProductPatches(char const* productPrefix);
};

void hkVersionPatchManager::clearProductPatches(char const* productPrefix)
{
    int prefixLength = hkString::strLen(productPrefix);
    for (int i = m_patchInfos.getSize() - 1; i >= 0; --i)
    {
        PatchInfo const* info = m_patchInfos[i];
        if (info->m_name && hkString::strNcmp(productPrefix, info->m_name, prefixLength) == 0)
        {
            m_patchInfos.removeAt(i);
        }
    }

    m_patchIndexFromUid.clear();

    delete m_uidFromClassVersion;

    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(UidFromClassVersion));
    if (memory != 0)
        m_uidFromClassVersion = new (memory) UidFromClassVersion();
    else
        m_uidFromClassVersion = 0;
}
}   // namespace f4m_1417f6150

// @f4 0x1417f6380
// hkVersionPatchManager::UidFromClassVersion::get   hkversionpatchmanager.cpp:136
namespace f4m_1417f6390 {
typedef unsigned __int64 hkUlong;
typedef unsigned __int64 hkUint64;

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// src: Havok (hkArray layout and flags)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkStringMapOperations;

// src: Havok (hkCachedHashMap<Operations, Allocator>)
template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    hkUlong getOrInsert(hkUlong key, hkUlong def);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    char unk10[0x18 - 0x10];
};

// src: Havok (hkStringMap<V, Allocator>: string keys over hkCachedHashMap)
template <class V, class Allocator>
class hkStringMap
{
public:
    V getOrInsert(const char* key, V def) { return (V)m_map.getOrInsert(hkUlong(key), hkUlong(def)); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 (class hkVersionPatchManager)
class hkVersionPatchManager
{
public:
    // src: PC_PDB_2019 (class hkVersionPatchManager::UidFromClassVersion, 64 bytes)
    class UidFromClassVersion
    {
    public:
        hkUint64 get(const char* name, int ver) const;

    private:
        const char* cache(const char* name) const;

        mutable hkStringMap<int, hkContainerHeapAllocator> m_indexFromName;    // 00
        mutable hkArray<const char*, hkContainerHeapAllocator> m_names;        // 18
        mutable hkStringMap<char*, hkContainerHeapAllocator> m_cachedNames;    // 28
    };
};

// src: PC_PDB_2019 0x1417f6390
hkUint64 hkVersionPatchManager::UidFromClassVersion::get(const char* name, int ver) const
{
    const char* cachedName = cache(name);
    int idx = m_indexFromName.getOrInsert(cachedName, m_names.getSize());
    if (idx == m_names.getSize()) {
        m_names.pushBack(cachedName);
    }
    return (hkUint64(ver) << 32) | unsigned(idx);
}
}   // namespace f4m_1417f6390

// @f4 0x1417f6420
// hkVersionPatchManager::UidFromClassVersion::getName   hkversionpatchmanager.cpp:148
namespace f4m_1417f6430 {
struct TableHolder_1417f6430
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    void** items;        
};

void* hkVersionPatchManager_UidFromClassVersion_getName(TableHolder_1417f6430* holder, int index)
{
    return holder->items[index];
}
}   // namespace f4m_1417f6430

// @f4 0x1417f6440
// hkVersionPatchManager::UidFromClassVersion::getVersion   hkversionpatchmanager.cpp:154
namespace f4m_1417f6450 {
class hkVersionPatchManager { public: class UidFromClassVersion { public: int getVersion(unsigned __int64 uid) const; }; };
// src: PC_PDB_2019 0x1417f6450
int hkVersionPatchManager::UidFromClassVersion::getVersion(unsigned __int64 uid) const { return static_cast<int>(uid >> 32); }
}   // namespace f4m_1417f6450

// @f4 0x1417f6450
// hkVersionPatchManager::UidFromClassVersion::cache   hkversionpatchmanager.cpp:159
namespace f4m_1417f6460 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void* hkString_strDup(void*);
void* hkCachedHashMap_getWithDefault(void*, void*, int);
void hkCachedHashMap_insert(void*, void*, void*);

void* hkVersionPatchManager_UidFromClassVersion_cache(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* result = hkCachedHashMap_getWithDefault(&apArg1->m28, apArg2, 0);
        void* value4 = result;
        if (result == 0)
        {
            void* result2 = hkString_strDup(apArg2);
            hkCachedHashMap_insert(&apArg1->m28, result2, result2);
            value4 = result2;
        }
        return value4;
    }
    return 0;
}
}   // namespace f4m_1417f6460

// @f4 0x1417f6fe0
// hkDefaultClassWrapper::wrapClass   hkversionpatchmanager.cpp:53
namespace f4m_1417f6ff0 {
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkTypeManager;
struct hkDataClass_MemberInfo;
struct hkDataObject_Handle;

// Havok 2014.1 hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;

// Havok 2014.1 hkDataObject.h
class hkDataClass
{
	public:
		typedef hkDataClass_MemberInfo MemberInfo;
		struct Cinfo;
};

// Havok 2014.1 hkDataObject.h
class hkDataObject
{
	public:
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Handle Handle;
};

// Havok 2014.1 hkDataObject.h
class hkDataWorld : public hkReferencedObject
{
	public:
		virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo) = 0;
		virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching = false) const = 0;
		virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass::MemberInfo& minfo) const = 0;

		enum DataWorldType
		{
			TYPE_NATIVE,
			TYPE_DICTIONARY
		};

		virtual hkEnum<DataWorldType, hkInt32> getType() const = 0;
		virtual hkDataObject getContents() const = 0;
		virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp& classesOut) const = 0;
		virtual hkDataClassImpl* findClass(const char* name) const = 0;
		virtual hkDataObject findObject(const hkDataObject::Handle& handle) const = 0;
		virtual hkTypeManager& getTypeManager() = 0;
};

// Havok 2014.1 hkDataObjectDict.h
class hkDataWorldDict : public hkDataWorld
{
	public:
		hkDataClassImpl* wrapClass(const hkClass& klass);
};

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
	public:
		virtual const char* getName() const = 0;
		virtual const hkClass* getClassByName(const char* className) const = 0;
};

// Havok 2014.1 hkVersionPatchManager.h
class hkVersionPatchManager
{
	public:
		class ClassWrapper : public hkReferencedObject
		{
			public:
				virtual hkDataClassImpl* wrapClass(hkDataWorld* world, const char* typeName) = 0;
		};
};

// Havok 2014.1 hkVersionPatchManager.h
class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper
{
	public:
		virtual hkDataClassImpl* wrapClass(hkDataWorld* world, const char* typeName);

	protected:
		hkRefPtr<const hkClassNameRegistry> m_nameReg;
};

// src: PC_PDB_2019 0x1417f6ff0
hkDataClassImpl* hkDefaultClassWrapper::wrapClass(hkDataWorld* world, const char* typeName)
{
	hkDataClassImpl* clsImpl = world->findClass(typeName);
	if (clsImpl)
	{
		return clsImpl;
	}
	const hkClass* klass = m_nameReg->getClassByName(typeName);
	if (!klass)
	{
		return 0;
	}
	if (world->getType() == hkDataWorld::TYPE_DICTIONARY)
	{
		return static_cast<hkDataWorldDict*>(world)->wrapClass(*klass);
	}
	return 0;
}
}   // namespace f4m_1417f6ff0

// @f4 0x1417f7130
// hkVersionPatchManagercreate   hkversionpatchmanager.cpp:29
namespace f4m_1417f7140 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkVersionPatchManager_ctor(void* object);

struct ThreadState_1417f7140
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* currentObject;
};

struct Provider_1417f7140
{
    virtual void unk00();
    virtual void* unk08(uint32_t index);
};

void hkVersionPatchManagercreate_f()
{
    ThreadState_1417f7140* state = (ThreadState_1417f7140*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Provider_1417f7140* provider = *(Provider_1417f7140**)((uint8_t*)state + 0x58);
    void* object = provider->unk08(0x60);
    if (object != 0)
        hkVersionPatchManager_ctor(object);
}
}   // namespace f4m_1417f7140

// @f4 0x1417f7170
// walkDependencies   hkversionpatchmanager.cpp:92
namespace f4m_1417f7180 {
template <typename K, typename V, typename A> class hkPointerMap;

template <typename K, typename V, typename Map>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V m_value;
        int m_next;
    };

    int getFirstIndex(K key) const;
    hkArray<Value> m_values; // Member names inferred from traversal.
};

class hkVersionPatchManager
{
public:
    struct PatchInfo;
};

typedef hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> > DependencyMap;

// src: PC_PDB_2019 0x1417f7180
int walkDependencies(int curIndex, hkArray<int>& order, const DependencyMap& incoming,
                     int counter, hkArray<int>& pending,
                     const hkArray<const hkVersionPatchManager::PatchInfo*>& patchInfos)
{
    if (order[curIndex] == -1)
    {
        order[curIndex] = -2;
        pending.pushBack(curIndex);
        for (int i = incoming.getFirstIndex(curIndex); i != -1; i = incoming.m_values[i].m_next)
        {
            int dependency = incoming.m_values[i].m_value;
            switch (order[dependency])
            {
            case -1:
                counter = walkDependencies(dependency, order, incoming, counter, pending, patchInfos);
                break;
            case -2: // a cycle: the dependency is still on the pending stack
                pending.pushBack(dependency);
                pending.popBack();
                break;
            }
        }

        pending.popBack();
        order[curIndex] = counter;
        ++counter;
    }
    return counter;
}
}   // namespace f4m_1417f7180

// @f4 0x1417f72e0
// isValidPatch   hkversionpatchmanager.cpp:234
namespace f4m_1417f72f0 {
struct TwoArrays {
    void* firstData;
    void* secondData;
    int32_t firstCount;
    int32_t secondCount;
};

int isValidPatch_f(TwoArrays* arrays)
{
    if (arrays->firstCount == -1) {
        if (arrays->firstData != nullptr) return 0;
        if (arrays->secondCount == -1) return 0;
        if (arrays->secondData != nullptr) goto succ;
        return 0;
    }
    if (arrays->secondCount == -1) {
        if (arrays->firstData == nullptr) return 0;
        if (arrays->secondData == nullptr) goto succ;
        return 0;
    }
    if (arrays->firstData == nullptr) return 0;
    goto succ;
succ:
    return 1;
}
}   // namespace f4m_1417f72f0

// @f4 0x1417f7330
// findPatchIndexInDependencies   hkversionpatchmanager.cpp:296
namespace f4m_1417f7340 {
class hkMemoryAllocator { public: virtual void v0(); };
struct hkContainerHeapAllocator : hkMemoryAllocator {};
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class Dummy;

template <class T> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    Dummy* findKey(K key) const;
    unsigned int insert(hkMemoryAllocator& alloc, K key, V value);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class A>
class hkPointerMap
{
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class M>
class hkSerializeMultiMap
{
public:
    struct Item { int m_value; int m_next; };
    Item* m_items;
    int m_numItems;
    int m_capacity;
    M m_indexMap;

    int getFirstIndex(int key) const;
    int getNextIndex(int index) const { return m_items[index].m_next; }
};

typedef hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> > hkIntMultiMap;
typedef hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > hkUint64Map;

// src: PC_PDB_2019 0x1417f7340
int findPatchIndexInDependencies(int indexToFind, int startIndex, const hkIntMultiMap& incoming, hkUint64Map& done)
{
    if ((int)(__int64)done.findKey(startIndex) > done.m_hashMod)
    {
        done.insert(hkContainerHeapAllocator_s_alloc, startIndex, 0);
        for (int i = incoming.getFirstIndex(startIndex); i != -1; i = incoming.getNextIndex(i))
        {
            int dep = incoming.m_items[i].m_value;
            if (indexToFind == dep || findPatchIndexInDependencies(indexToFind, dep, incoming, done))
                return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1417f7340

// @f4 0x1417f73f0
// setAllDependeciesToDo   hkversionpatchmanager.cpp:606
namespace f4m_1417f7400 {
extern "C" unsigned __int64 hkVersionPatchManager_getUid(const void* manager, const char* classname, int version);

class hkDataWorld;
class hkDataClass { public: struct Cinfo; };
class hkDataObject;
class hkDataObjectImpl;
class hkDataArrayImpl;
struct _hkDataObject_MemberHandle;
struct hkDataClass_MemberInfo;

class hkDataClassImpl
{
public:
    virtual ~hkDataClassImpl();
    virtual const hkDataWorld* getWorld() const = 0; // inferred
    virtual const char* getName() const = 0;
    virtual int getVersion() const = 0;
};

class hkDataWorld : public hkReferencedObject
{
public:
    enum DataWorldType;
    virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo&) = 0;
    virtual hkDataObjectImpl* newObject(const hkDataClass&, bool) const = 0;
    virtual hkDataArrayImpl* newArray(hkDataObject&, const _hkDataObject_MemberHandle*,
                                     const hkDataClass_MemberInfo&) const = 0;
    virtual hkEnum<DataWorldType, int> getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp&) const = 0;
    virtual hkDataClassImpl* findClass(const char*) const = 0;
};

struct UidItem
{
    hkUint64 uid;
    int index;
    bool operator==(UidItem rhs) const { return uid == rhs.uid; }
};

template<class T>
class HeapArray
{
public:
    hkArray<T> m_items; // inferred
    void insert(const T&);
};

typedef hkPointerMap<hkUint64, int> UidMap;

class hkVersionPatchManager : public hkReferencedObject
{
public:
    class UidFromClassVersion;
    enum PatchType { PATCH_DEPENDS = 7 };
    struct DependsPatch { const char* name; int version; };
    struct ComponentPatch { PatchType type; const void* data; };
    struct PatchInfo
    {
        const char* oldName;
        const char* newName;
        int oldVersion;
        int newVersion;
        const ComponentPatch* component;
        int numComponent;
    };

    hkUint64 getClassVersion(const char*, int) const;
    UidFromClassVersion* m_uidFromClassVersion;
    hkArray<const PatchInfo*> m_patches;
    UidMap m_patchIndexFromUid; // inferred
};

// src: PC_PDB_2019 0x1417f7400
void setAllDependeciesToDo(HeapArray<UidItem>& todo, const char* classname, int version,
                           const hkDataWorld& worldToUpdate, const hkVersionPatchManager& man,
                           const UidMap& idxNewSrcFromUid, const UidMap& patchesDone)
{
    const hkUint64 uid = hkVersionPatchManager_getUid(&man, classname, version);
    const hkDataClassImpl* cls = worldToUpdate.findClass(classname);
    int index = -1;
    if (!cls || cls->getVersion() != version)
        index = idxNewSrcFromUid.getWithDefault(uid, -1);
    int state = patchesDone.getWithDefault(uid, 0);
    if (index == -1 || state == 1)
        index = man.m_patchIndexFromUid.getWithDefault(uid, -1);

    {
        UidItem item = { uid, index };
        if (state != 2)
        {
            bool found = false;
            for (int i = 0; i < todo.m_items.getSize(); ++i)
            {
                if (item == todo.m_items[i])
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                todo.insert(item);
        }
    }
    if (index >= 0)
    {
        const hkVersionPatchManager::PatchInfo* p = man.m_patches[index];
        for (int i = p->numComponent - 1; i >= 0; --i)
        {
            const hkVersionPatchManager::ComponentPatch& component = p->component[i];
            if (component.type == hkVersionPatchManager::PATCH_DEPENDS)
            {
                const hkVersionPatchManager::DependsPatch* dep =
                    static_cast<const hkVersionPatchManager::DependsPatch*>(component.data);
                setAllDependeciesToDo(todo, dep->name, dep->version, worldToUpdate, man,
                                     idxNewSrcFromUid, patchesDone);
            }
        }
    }
}
}   // namespace f4m_1417f7400

// @f4 0x1417f80d0
// hkVersionPatchManager::UidFromClassVersion::UidFromClassVersion
namespace f4m_1417f80e0 {
struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
    char m_storage[0x18];
};

template <typename V, typename Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap() : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations()) {}
};

template <typename T, typename Alloc>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkVersionPatchManager
{
    class UidFromClassVersion
    {
    public:
        UidFromClassVersion();

        hkStringMap<int, hkContainerHeapAllocator> m_indexFromName;     // 0x00
        hkArray<const char*, hkContainerHeapAllocator> m_names;         // 0x18
        hkStringMap<char*, hkContainerHeapAllocator> m_cachedNames;     // 0x28
    };
}

// src: PC_PDB_2019 0x1417f80e0
hkVersionPatchManager::UidFromClassVersion::UidFromClassVersion()
{
}
}   // namespace f4m_1417f80e0

// @f4 0x1417f8110
// HeapArray<UidItem>::~HeapArray<UidItem>
namespace f4m_1417f8120 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f8120)

struct hkMemoryAllocator_1417f8120 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417f8120 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417f8120 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f8120*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f8120<Elem_1417f8120>;
}   // namespace f4m_1417f8120

// @f4 0x1417f81d0
// hkArray<`anonymous namespace'::ClassVersion,hkContainerHeapAllocator>::~hkArray<`anonymous namespace'::ClassVersion,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1417f81e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f81e0)

struct hkMemoryAllocator_1417f81e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417f81e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417f81e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f81e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f81e0<Elem_1417f81e0>;
}   // namespace f4m_1417f81e0

// @f4 0x1417f8440
// hkSerializeMultiMap<int,int,hkPointerMap<int,int,hkContainerHeapAllocator> >::~hkSerializeMultiMap<int,int,hkPointerMap<int,int,hkContainerHeapAllocator> >
namespace f4m_1417f8450 {
class Allocator_1417f8450 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate(void* obj, void* allocator);
void hkMapBase_dtor(void* obj);

struct BufferOwner_1417f8450 {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void hkSerializeMultiMap_dtor(BufferOwner_1417f8450* buffer)
{
    hkMapBase_clearAndDeallocate(&buffer->unk10, reinterpret_cast<Allocator_1417f8450*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc)));
    hkMapBase_dtor(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_1417f8450* allocator = reinterpret_cast<Allocator_1417f8450*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417f8450

// @f4 0x1417f84b0
// hkSerializeMultiMap<char const *,int,hkPointerMap<char const *,int,hkContainerHeapAllocator> >::~hkSerializeMultiMap<char const *,int,hkPointerMap<char const *,int,hkContainerHeapAllocator> >
namespace f4m_1417f84c0 {
class Allocator_1417f84c0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate(void* obj, void* allocator);
void hkMapBase_dtor(void* obj);

struct BufferOwner_1417f84c0 {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void hkSerializeMultiMap_dtor_2(BufferOwner_1417f84c0* buffer)
{
    hkMapBase_clearAndDeallocate(&buffer->unk10, reinterpret_cast<Allocator_1417f84c0*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc)));
    hkMapBase_dtor(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_1417f84c0* allocator = reinterpret_cast<Allocator_1417f84c0*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417f84c0

// @f4 0x1417f8520
// hkSerializeMultiMap<unsigned __int64,int,hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> >::~hkSerializeMultiMap<unsigned __int64,int,hkPointerMap<unsigned __int64,int,hkContainerHeapAlloc
namespace f4m_1417f8530 {
class Allocator_1417f8530 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate(void* obj, void* allocator);
void hkMapBase_dtor(void* obj);

struct BufferOwner_1417f8530 {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void hkSerializeMultiMap_dtor_3(BufferOwner_1417f8530* buffer)
{
    hkMapBase_clearAndDeallocate(&buffer->unk10, reinterpret_cast<Allocator_1417f8530*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc)));
    hkMapBase_dtor(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_1417f8530* allocator = reinterpret_cast<Allocator_1417f8530*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417f8530

// @f4 0x1417f85a0
// hkVersionPatchManager::UidFromClassVersion::operator new   hkversionpatchmanager.h:230
namespace f4m_1417f85b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkVersionPatchManager_UidFromClassVersion_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x40));
  return;
}
}   // namespace f4m_1417f85b0

// @f4 0x1417f85d0
// hkVersionPatchManager::operator new   hkversionpatchmanager.h:24
namespace f4m_1417f85e0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkVersionPatchManager_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417f85e0

// @f4 0x1417f8600
// hkVersionPatchManager::ClassWrapper::operator delete   hkversionpatchmanager.h:154
namespace f4m_1417f8610 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkVersionPatchManager_ClassWrapper_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417f8610

// @f4 0x1417f8650
// hkVersionPatchManager::UidFromClassVersion::operator delete   hkversionpatchmanager.h:230
namespace f4m_1417f8660 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkVersionPatchManager_UidFromClassVersion_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x40));
  }
  return;
}
}   // namespace f4m_1417f8660

// @f4 0x1417f8690
// hkDefaultClassWrapper::operator delete   hkversionpatchmanager.h:258
namespace f4m_1417f86a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkDefaultClassWrapper_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417f86a0

// @f4 0x1417f86e0
// hkVersionPatchManager::operator delete   hkversionpatchmanager.h:24
namespace f4m_1417f86f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkVersionPatchManager_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417f86f0

// @f4 0x1417f8800
// hkVersionPatchManager::ClassWrapper::`scalar deleting destructor'
namespace f4m_1417f8810 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1417f8810(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417f8810

// @f4 0x1417f8860
// hkVersionPatchManager::UidFromClassVersion::`scalar deleting destructor'
namespace f4m_1417f8870 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkVersionPatchManager_UidFromClassVersion_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1417f8870(void* self, uint32_t flags) {
    hkVersionPatchManager_UidFromClassVersion_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x40);
    }
    return self;
}
}   // namespace f4m_1417f8870

// @f4 0x1417f88b0
// hkDefaultClassWrapper::`scalar deleting destructor'
namespace f4m_1417f88c0 {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x1417f88c0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Heap_1417f88c0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router_1417f88c0 {
    uint64_t f0[11];
    Heap_1417f88c0* m_heap;
};

struct hkRefObj_1417f88c0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1417f88c0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper_1417f88c0 {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    const hkRefObj_1417f88c0* m_nameReg;

    void* hkDefaultClassWrapper_scalar_deleting_destructor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &DAT_142c4a7c0;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 24 : m_memSizeAndFlags;
            Router_1417f88c0* r = reinterpret_cast<Router_1417f88c0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call_1417f88c0(Wrapper_1417f88c0* w, uint32_t flags) {
    return w->hkDefaultClassWrapper_scalar_deleting_destructor(flags);
}
}   // namespace f4m_1417f88c0

// @f4 0x1417f8960
// hkVersionPatchManager::`scalar deleting destructor'
namespace f4m_1417f8970 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkVersionPatchManager_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1417f8970(hkObj* self, uint32_t flags) {
    hkVersionPatchManager_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417f8970

// @f4 0x1417f8a20
// hkArrayBase<`anonymous namespace'::ClassVersion>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417f8a30 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417f8a30)

struct hkMemoryAllocator_1417f8a30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417f8a30 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1417f8a30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417f8a30& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417f8a30<Elem_1417f8a30>;
}   // namespace f4m_1417f8a30

// @f4 0x1417f8cf0
// hkArrayBase<UidItem>::_insertAt   hkarray.inl:436
namespace f4m_1417f8d00 {
// src: PC_PDB_2019 0x1417f8d00
// hkArrayBase<UidItem>::_insertAt
// Inserts one element at the given index by forwarding to the counted overload.

class hkMemoryAllocator
{
};

struct UidItem
{
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const& t);
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const& t)
{
	_insertAt(alloc, i, &t, 1);
}

template void hkArrayBase<UidItem>::_insertAt(hkMemoryAllocator& alloc, int i, UidItem const& t);
}   // namespace f4m_1417f8d00

// @f4 0x1417f8e80
// hkArrayBase<`anonymous namespace'::ClassVersion>::_reserveExactly   hkarray.inl:65
namespace f4m_1417f8e90 {
struct HashSlot_1417f2490;
struct HashTable_1417f2490;

struct HashSlot_1417f8e90
{
    uint32_t value;
};

struct HashTable_1417f8e90
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1417f2490*,void*,HashTable_1417f2490*,int,int);

HashSlot_1417f8e90* hkArrayBase_reserveExactly(HashTable_1417f8e90* table, HashSlot_1417f8e90* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
        hkArrayUtil_reserve((HashSlot_1417f2490*)slot, key, (HashTable_1417f2490*)table, capacity, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace f4m_1417f8e90

// @f4 0x1417f90e0
// hkArray<`anonymous namespace'::ClassVersion,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417f90f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f90f0)

struct hkMemoryAllocator_1417f90f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417f90f0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417f90f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f90f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f90f0<Elem_1417f90f0>;
}   // namespace f4m_1417f90f0

// @f4 0x1417f9410
// hkSerializeMultiMap<int,int,hkPointerMap<int,int,hkContainerHeapAllocator> >::getFirstIndex   hkserializemultimap.inl:27
namespace f4m_1417f9420 {
void hkMapBase_getWithDefault(void* self, int64_t index, int64_t count);

void hkSerializeMultiMap_getFirstIndex(void* self, int32_t index)
{
    hkMapBase_getWithDefault(static_cast<char*>(self) + 0x10, index, -1);
}
}   // namespace f4m_1417f9420

// @f4 0x1417f9420
// hkSerializeMultiMap<char const *,int,hkPointerMap<char const *,int,hkContainerHeapAllocator> >::getFirstIndex   hkserializemultimap.inl:27
namespace f4m_1417f9430 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkMapBase_getWithDefault(void*, void*, __int64);

void hkSerializeMultiMap_getFirstIndex_2(Object* apArg1, void* apArg2)
{
    hkMapBase_getWithDefault(&apArg1->m10, apArg2, -1);
}
}   // namespace f4m_1417f9430

// @f4 0x1417f9430
// hkSerializeMultiMap<unsigned __int64,int,hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> >::getFirstIndex   hkserializemultimap.inl:27
namespace f4m_1417f9440 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkMapBase_getWithDefault(void*, void*, __int64);

void hkSerializeMultiMap_getFirstIndex_3(Object* apArg1, void* apArg2)
{
    hkMapBase_getWithDefault(&apArg1->m10, apArg2, -1);
}
}   // namespace f4m_1417f9440

// @f4 0x1417f9440
// hkSerializeMultiMap<int,int,hkPointerMap<int,int,hkContainerHeapAllocator> >::getFreeIndex   hkserializemultimap.inl:10
namespace f4m_1417f9450 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    T& expandOne() {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        return this->m_data[this->m_size++];
    }
    T& operator[](int i) { return this->m_data[i]; }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
template <class K, class V, class A> class hkPointerMap { public: uint64_t m_a, m_b; };
template <class K, class V, class M>
class hkSerializeMultiMap {
protected:
    struct Value { V value; int next; };
    int getFreeIndex();
public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;   // 00
    M m_indexMap;                                            // 10
    int m_freeChainStart;                                    // 20
};
typedef hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> > IntMultiMap;

// src: PC_PDB_2019 0x1417f9450
template <>
int IntMultiMap::getFreeIndex() {
    int index = m_freeChainStart;
    if (index != -1) {
        m_freeChainStart = m_valueChain[index].next;
        return index;
    }
    index = m_valueChain.m_size;
    m_valueChain.expandOne();
    return index;
}
}   // namespace f4m_1417f9450

// @f4 0x1417f94a0
// hkSerializeMultiMap<char const *,int,hkPointerMap<char const *,int,hkContainerHeapAllocator> >::getFreeIndex   hkserializemultimap.inl:10
namespace f4m_1417f94b0 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elemSize);
};

template <typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    struct Item
    {
        V value;
        int next;
    };

    int getFreeIndex();

    Item* m_data;               // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    char m_indexMap[0x10];      // 0x10
    int m_freeList;             // 0x20
};

template <typename K, typename V, typename A> class hkPointerMap { };
struct hkContainerHeapAllocator { };

// src: PC_PDB_2019 0x1417f94b0
template <>
int hkSerializeMultiMap<const char*, int, hkPointerMap<const char*, int, hkContainerHeapAllocator> >::getFreeIndex()
{
    int index = m_freeList;
    if (index != -1)
    {
        m_freeList = m_data[index].next;
        return index;
    }
    index = m_size;
    if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, 8);
    ++m_size;
    return index;
}
}   // namespace f4m_1417f94b0

// @f4 0x1417f9500
// hkSerializeMultiMap<unsigned __int64,int,hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> >::getFreeIndex   hkserializemultimap.inl:10
namespace f4m_1417f9510 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getSize() const { return m_size; }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T& expandOne() { return _expandOne(Allocator::get(this)); }

    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

protected:
    // A recycled slot from the free list, or a new one at the end of the value chain.
    // src: PC_PDB_2019 0x1417f9510
    int getFreeIndex()
    {
        int i;
        if (m_freeChainStart != -1)
        {
            i = m_freeChainStart;
            m_freeChainStart = m_valueChain[i].next;
        }
        else
        {
            i = m_valueChain.getSize();
            m_valueChain.expandOne();
        }
        return i;
    }

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    void* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template int hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> >::getFreeIndex();
}   // namespace f4m_1417f9510

// @f4 0x1417f9780
// HeapArray<UidItem>::insert   hkversionpatchmanager.cpp:554
namespace f4m_1417f9790 {
// src: PC_PDB_2019 0x1417f9790
// HeapArray<UidItem>::insert
// Keeps the uid list ordered by patch index: inserts before the first entry whose patch index is greater,
// otherwise appends at the end.

class hkMemoryAllocator;

// The heap allocator instance this unit's containers use.
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

struct UidItem
{
	unsigned __int64 uid;	// 0x00
	int patchIndex;			// 0x08
};

struct hkContainerHeapAllocator
{
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int index, T const& t);

	int getSize() const
	{
		return m_size;
	}

	T& operator[](int index)
	{
		return m_data[index];
	}

protected:
	T* m_data;				// 0x00
	int m_size;				// 0x08
	int m_capacityAndFlags;	// 0x0C

	int getCapacity() const
	{
		return m_capacityAndFlags & 0x3FFFFFFF;
	}
};

template <class T, class A>
class hkArray : public hkArrayBase<T>
{
public:
	void pushBack(const T& e)
	{
		if (m_size == getCapacity())
			hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));

		T* slot = &m_data[m_size];
		if (slot)
			new (slot) T(e);
		++m_size;
	}
};

template <class T>
struct HeapArray
{
	void insert(const T& e);

	hkArray<T, hkContainerHeapAllocator> m_elems;
};

inline bool patchIndexLess(int key, UidItem item)
{
	return key < item.patchIndex;
}

template <>
void HeapArray<UidItem>::insert(const UidItem& e)
{
	for (int i = 0; i < m_elems.getSize(); ++i)
	{
		if (patchIndexLess(e.patchIndex, m_elems[i]))
		{
			m_elems._insertAt(hkContainerHeapAllocator_s_alloc, i, e);
			return;
		}
	}
	m_elems.pushBack(e);
}
}   // namespace f4m_1417f9790

// @f4 0x1417f9860
// hkSerializeMultiMap<int,int,hkPointerMap<int,int,hkContainerHeapAllocator> >::insert   hkserializemultimap.inl:33
namespace f4m_1417f9870 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

    hkBool32 insert(K key, V val) { return m_map.insert(hkUlong(key), hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417f9870
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

template hkBool32 hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> >::insert(int k, const int& v);
}   // namespace f4m_1417f9870

// @f4 0x1417f98e0
// hkSerializeMultiMap<char const *,int,hkPointerMap<char const *,int,hkContainerHeapAllocator> >::insert   hkserializemultimap.inl:33
namespace f4m_1417f98f0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

    hkBool32 insert(K key, V val) { return m_map.insert(hkUlong(key), hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417f98f0
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

typedef const char* ConstCharPtr;

template hkBool32 hkSerializeMultiMap<ConstCharPtr, int, hkPointerMap<ConstCharPtr, int, hkContainerHeapAllocator> >::insert(ConstCharPtr k, const int& v);
}   // namespace f4m_1417f98f0

// @f4 0x1417f9960
// hkSerializeMultiMap<unsigned __int64,int,hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> >::insert   hkserializemultimap.inl:33
namespace f4m_1417f9970 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

    hkBool32 insert(K key, V val) { return m_map.insert(hkUlong(key), hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417f9970
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

template hkBool32 hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> >::insert(unsigned __int64 k, const int& v);
}   // namespace f4m_1417f9970

// @f4 0x1417f9c00
// hkArray<`anonymous namespace'::ClassVersion,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_1417f9c10 {
struct Source_1417f9c10
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t count;   
};

extern const char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserve(void* dest, const char* format, Source_1417f9c10* source, int index, int size);

uint32_t* hkArray_reserveExactly(Source_1417f9c10* source, uint32_t* dest, int index)
{
    if ((int)(source->count & 0x3fffffff) < index)
    {
        hkArrayUtil_reserve(dest, hkContainerHeapAllocator_s_alloc, source, index, 0x10);
        return dest;
    }

    *dest = 0;
    return dest;
}
}   // namespace f4m_1417f9c10

// @f4 0x1417f9d50
// hkArray<hkDataClass_MemberInfo,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1417f9d60 {
struct hkDataClass_MemberInfo {
 void* field00; void* field08; void* field10; void* field18;
 hkDataClass_MemberInfo():field00(0),field08(0),field10(0),field18(0){}
};
// src: PC_PDB_2019 0x1417f9d60
void hkArray_setSize(hkArray<hkDataClass_MemberInfo,hkContainerHeapAllocator>* self,int size){self->setSize(size);}
}   // namespace f4m_1417f9d60

// @f4 0x1417f9de0
// hkArray<hkVersionPatchManager::PatchInfo const *,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_1417f9df0 {
void hkArray_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_1417f9df0

// @f4 0x1417f9e10
// HeapArray<UidItem>::top   hkversionpatchmanager.cpp:566
namespace f4m_1417f9e20 {
// src: PC_PDB_2019 0x1417f9e20  HeapArray<UidItem>::top
struct HeapArray
{
    void* topPtr;             // 0x00
    void* top() const;
};

void* HeapArray::top() const
{
    return topPtr;
}
}   // namespace f4m_1417f9e20

// @f4 0x142ae1e40
// `dynamic initializer for 'hkSingletonRegisterhkVersionPatchManager''   hkversionpatchmanager.cpp:29
namespace f4m_142ae1e50 {
extern "C" {
    extern void* hkSingletonInitList_f;
    extern void* DAT_143830b10;
    extern float hkSingletonRegisterhkVersionPatchManager_f;
}

void init_hkSingletonRegisterhkVersionPatchManager() {
    void* temp = hkSingletonInitList_f;
    DAT_143830b10 = temp;
    hkSingletonInitList_f = (void*)&hkSingletonRegisterhkVersionPatchManager_f;
}
}   // namespace f4m_142ae1e50
