#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x141993270
// hkEnum<enum hkbProjectAssetManager::AssetManagementMode,signed char>::hkEnum<enum hkbProjectAssetManager::AssetManagementMode,signed char>   hkbasetypes.h:749
namespace f4m_141993280 {
// src: PC_PDB_2019 0x141993280  hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>::hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>()
struct hkEnum_ctor
{
    hkEnum_ctor();
};

hkEnum_ctor::hkEnum_ctor()
{
}
}   // namespace f4m_141993280

// @f4 0x1419932a0
// hkRefPtr<hkbAssetLoader>::hkRefPtr<hkbAssetLoader>   hkrefptr.inl:11
namespace f4m_1419932b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1419932b0

// @f4 0x1419932b0
// hkRefPtr<hkbCharacterSetup>::hkRefPtr<hkbCharacterSetup>   hkrefptr.inl:49
namespace f4m_1419932c0 {
// A reference-counted object: the reference count in the low 16 bits, the memory size and flags in the high 16 bits.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	uint16_t getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		long oldValue;
		long newValue;
		do {
			oldValue = m_memSizeAndRefCount;
			newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
		} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
	}

	union {
		mutable volatile long m_memSizeAndRefCount;  // 08
		struct {
			uint16_t m_referenceCount;   // 08
			uint16_t m_memSizeAndFlags;  // 0A
		};
	};
};

class hkbCharacterSetup : public hkReferencedObject
{
};

// A smart pointer holding one reference to a Havok object.
template <class T>
class hkRefPtr
{
public:
	hkRefPtr(T* e);

	T* m_pntr;  // 00
};

template <class T>
hkRefPtr<T>::hkRefPtr(T* e)
{
	if (e && e->getMemorySizeAndFlags() != 0) {
		e->addReference();
		m_pntr = e;
	} else {
		m_pntr = e;
	}
}

// src: PC_PDB_2019 0x1419932c0
template hkRefPtr<hkbCharacterSetup>::hkRefPtr(hkbCharacterSetup* e);
}   // namespace f4m_1419932c0

// @f4 0x1419933e0
// hkStringMap<hkbProjectAssetManager::CharacterInfo *,hkContainerHeapAllocator>::hkStringMap<hkbProjectAssetManager::CharacterInfo *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_1419933f0 {
// src: PC_PDB_2019 0x1419933f0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectAssetManager
{
public:
    struct ProjectDependencies
    {
    };
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>;
}   // namespace f4m_1419933f0

// @f4 0x141993400
// hkStringMap<hkbProjectAssetManager::ProjectDependencies *,hkContainerHeapAllocator>::hkStringMap<hkbProjectAssetManager::ProjectDependencies *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_141993410 {
// src: PC_PDB_2019 0x141993410

struct hkStringMapOperations {
};

struct hkContainerHeapAllocator {
};

extern "C" void hkCachedHashMap_ctor(void* p, hkStringMapOperations ops);

void* hkStringMap_ctor(void* p) {
    hkCachedHashMap_ctor(p, hkStringMapOperations());
    return p;
}
}   // namespace f4m_141993410

// @f4 0x141993420
// hkStringMap<hkbBehaviorGraph *,hkContainerHeapAllocator>::hkStringMap<hkbBehaviorGraph *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_141993430 {
// src: PC_PDB_2019 0x141993430

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectData
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkbProjectData *, hkContainerHeapAllocator>;
}   // namespace f4m_141993430

// @f4 0x141993440
// hkStringMap<hkbProjectData *,hkContainerHeapAllocator>::hkStringMap<hkbProjectData *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_141993450 {
class hkStringMapOperations
{
};

void hkCachedHashMap_ctor(void* pThis, hkStringMapOperations operations);

void* hkStringMap_ctor_2(void* pThis)
{
    hkCachedHashMap_ctor(pThis, hkStringMapOperations());
    return pThis;
}
}   // namespace f4m_141993450

// @f4 0x1419934d0
// hkRefPtr<hkbAssetLoader>::~hkRefPtr<hkbAssetLoader>   hkrefptr.inl:61
namespace f4m_1419934e0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1419934e0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1419934e0();
};

hkRefPtr_1419934e0::~hkRefPtr_1419934e0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1419934e0

// @f4 0x141993590
// hkStorageStringMap<hkbProjectAssetManager::CharacterInfo *,hkContainerHeapAllocator>::~hkStorageStringMap<hkbProjectAssetManager::CharacterInfo *,hkContainerHeapAllocator>   hkstoragestringmap.h:25
namespace f4m_1419935a0 {
void hkCachedHashMap_dtor(void*);
void hkStorageStringMap_clear(void*);

void hkStorageStringMap_dtor(void* apArg1)
{
    hkStorageStringMap_clear(apArg1);
    hkCachedHashMap_dtor(apArg1);
}
}   // namespace f4m_1419935a0

// @f4 0x1419935b0
// hkStorageStringMap<hkbProjectAssetManager::ProjectDependencies *,hkContainerHeapAllocator>::~hkStorageStringMap<hkbProjectAssetManager::ProjectDependencies *,hkContainerHeapAllocator>   hkstoragestringmap.h:25
namespace f4m_1419935c0 {
void hkCachedHashMap_dtor(void*);
void hkStorageStringMap_clear_2(void*);

void hkStorageStringMap_dtor_2(void* apArg1)
{
    hkStorageStringMap_clear_2(apArg1);
    hkCachedHashMap_dtor(apArg1);
}
}   // namespace f4m_1419935c0

// @f4 0x1419935d0
// hkStorageStringMap<hkbBehaviorGraph *,hkContainerHeapAllocator>::~hkStorageStringMap<hkbBehaviorGraph *,hkContainerHeapAllocator>   hkstoragestringmap.h:25
namespace f4m_1419935e0 {
void hkCachedHashMap_dtor(void*);
void hkStorageStringMap_clear_3(void*);

void hkStorageStringMap_dtor_3(void* apArg1)
{
    hkStorageStringMap_clear_3(apArg1);
    hkCachedHashMap_dtor(apArg1);
}
}   // namespace f4m_1419935e0

// @f4 0x1419935f0
// hkStorageStringMap<hkbProjectData *,hkContainerHeapAllocator>::~hkStorageStringMap<hkbProjectData *,hkContainerHeapAllocator>   hkstoragestringmap.h:25
namespace f4m_141993600 {
void hkCachedHashMap_dtor(void*);
void hkStorageStringMap_clear_4(void*);

void hkStorageStringMap_dtor_4(void* apArg1)
{
    hkStorageStringMap_clear_4(apArg1);
    hkCachedHashMap_dtor(apArg1);
}
}   // namespace f4m_141993600

// @f4 0x1419939f0
// hkRefPtr<hkbAssetLoader>::operator=   hkrefptr.inl:109
namespace f4m_141993a00 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141993a00 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141993a00
template <>
void hkRefPtr<Obj_141993a00>::operator=(Obj_141993a00* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141993a00

// @f4 0x141993d60
// hkStorageStringMap<hkbProjectAssetManager::CharacterInfo *,hkContainerHeapAllocator>::clear   hkstoragestringmap.h:85
namespace f4m_141993d70 {
// src: PC_PDB_2019 0x1417f0620
// hkStorageStringMap<int,hkContainerHeapAllocator>::clear
// Original source: Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp

class Dummy;
namespace hkbProjectAssetManager { class CharacterInfo; }

struct hkStringMapOperations
{
};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
	Dummy* getIterator() const;
	hkBool isValid(Dummy* apDummy) const;
	hk_size_t getKey(Dummy* apDummy) const;
	Dummy* getNext(Dummy* apDummy) const;
	void clear();
};

template <class KEY, class ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
};

template <class KEY, class ALLOC>
class hkStorageStringMap : public hkStringMap<KEY, ALLOC>
{
public:
	void clear();
};

namespace hkString
{
	void strFree(char* apString, hkMemoryAllocator& arAllocator);
}

template <>
void hkStorageStringMap<hkbProjectAssetManager::CharacterInfo*,hkContainerHeapAllocator>::clear()
{
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& rThis = *this;
	Dummy* pKey = rThis.getIterator();

	for (;;)
	{
		hkBool bValid = rThis.isValid(pKey);
		if (!static_cast<bool>(bValid))
			break;

		hkString::strFree(reinterpret_cast<char*>(rThis.getKey(pKey)), hkContainerHeapAllocator::s_alloc);
		pKey = rThis.getNext(pKey);
	}

	rThis.clear();
}
}   // namespace f4m_141993d70

// @f4 0x141993df0
// hkStorageStringMap<hkbProjectAssetManager::ProjectDependencies *,hkContainerHeapAllocator>::clear   hkstoragestringmap.h:85
namespace f4m_141993e00 {
// src: PC_PDB_2019 0x141993e00

class hkBool {
public:
    bool m_value;
    hkBool(bool value) : m_value(value) {}
};

class Dummy {};
class hkMemoryAllocator {};
struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <typename OPS, typename ALLOC>
struct hkCachedHashMap {
    Dummy* getIterator() const;
    hkBool isValid(Dummy* it) const;
    unsigned __int64 getKey(Dummy* it) const;
    Dummy* getNext(Dummy* it) const;
    void clear();
};

namespace hkString {
    void strFree(char* str, hkMemoryAllocator& alloc);
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

extern "C" void hkStorageStringMap_clear_2(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map)
{
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* const table = map;
    Dummy* it = table->getIterator();
    while (true) {
        hkBool valid = table->isValid(it);
        if (!valid.m_value)
            break;
        hkString::strFree((char*)table->getKey(it), hkContainerHeapAllocator_s_alloc);
        it = table->getNext(it);
    }
    table->clear();
}
}   // namespace f4m_141993e00

// @f4 0x141993e80
// hkStorageStringMap<hkbBehaviorGraph *,hkContainerHeapAllocator>::clear   hkstoragestringmap.h:85
namespace f4m_141993e90 {
// src: PC_PDB_2019 0x1417f0620
// hkStorageStringMap<int,hkContainerHeapAllocator>::clear
// Original source: Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp

class Dummy;
class hkbBehaviorGraph;

struct hkStringMapOperations
{
};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
	Dummy* getIterator() const;
	hkBool isValid(Dummy* apDummy) const;
	hk_size_t getKey(Dummy* apDummy) const;
	Dummy* getNext(Dummy* apDummy) const;
	void clear();
};

template <class KEY, class ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
};

template <class KEY, class ALLOC>
class hkStorageStringMap : public hkStringMap<KEY, ALLOC>
{
public:
	void clear();
};

namespace hkString
{
	void strFree(char* apString, hkMemoryAllocator& arAllocator);
}

template <>
void hkStorageStringMap<hkbBehaviorGraph*,hkContainerHeapAllocator>::clear()
{
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& rThis = *this;
	Dummy* pKey = rThis.getIterator();

	for (;;)
	{
		hkBool bValid = rThis.isValid(pKey);
		if (!static_cast<bool>(bValid))
			break;

		hkString::strFree(reinterpret_cast<char*>(rThis.getKey(pKey)), hkContainerHeapAllocator::s_alloc);
		pKey = rThis.getNext(pKey);
	}

	rThis.clear();
}
}   // namespace f4m_141993e90

// @f4 0x141993f10
// hkStorageStringMap<hkbProjectData *,hkContainerHeapAllocator>::clear   hkstoragestringmap.h:85
namespace f4m_141993f20 {
struct hkbProjectData;
struct hkContainerHeapAllocator;
struct hkMemoryAllocator;
struct Dummy;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkBool
{
    uint8_t value;
};

struct hkCachedHashMapBase
{
};

struct hkStorageStringMapBase
{
    uint8_t pad0[0x10];
};

void hkString_strFree(char* str, hkMemoryAllocator& allocator);
void hkCachedHashMap_clear(hkCachedHashMapBase* map);
Dummy* hkCachedHashMap_getIterator(const hkCachedHashMapBase* map);
char* hkCachedHashMap_getKey(const hkCachedHashMapBase* map, Dummy* iter);
Dummy* hkCachedHashMap_getNext(const hkCachedHashMapBase* map, Dummy* iter);
hkBool hkCachedHashMap_isValid(const hkCachedHashMapBase* map, hkBool* result, Dummy* iter);

template <typename T, typename Allocator>
struct hkStorageStringMap : hkStorageStringMapBase
{
    void clear();
};

// src: PC_PDB_2019 0x141993f20
void hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator>::clear()
{
    hkCachedHashMapBase* map = (hkCachedHashMapBase*)this;
    Dummy* iter = hkCachedHashMap_getIterator(map);
    {
        hkBool valid;
        hkCachedHashMap_isValid(map, &valid, iter);
        while (valid.value != 0)
        {
            char* key = hkCachedHashMap_getKey(map, iter);
            hkString_strFree(key, hkContainerHeapAllocator_s_alloc);
            iter = hkCachedHashMap_getNext(map, iter);
            hkCachedHashMap_isValid(map, &valid, iter);
        }
    }
    hkCachedHashMap_clear(map);
}
}   // namespace f4m_141993f20

// @f4 0x141994210
// hkStorageStringMap<hkbProjectAssetManager::CharacterInfo *,hkContainerHeapAllocator>::insert   hkstoragestringmap.h:33
namespace f4m_141994220 {
extern uint32_t hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x1417c8ad0
class Dummy;

// src: PC_PDB_2019 0x141654ea0
class hkMemoryAllocator;

// src: PC_PDB_2019 hkBool
class hkBool {
public:
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkStringMapOperations {
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkContainerHeapAllocator;

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    struct Elem;

    // src: PC_PDB_2019 0x1417c8ee0
    void insert(unsigned __int64 key, unsigned __int64 val);
    // src: PC_PDB_2019 0x1417c8ad0
    Dummy* findKey(unsigned __int64 key) const;
    // src: PC_PDB_2019 0x1417c8d60
    unsigned __int64 getKey(Dummy* it) const;
    // src: PC_PDB_2019 0x1417c90b0
    hkBool isValid(Dummy* it) const;

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> StringHashMap_141994220;

// src: PC_PDB_2019 0x141654ea0
namespace hkString {
char* strDup(const char* src, hkMemoryAllocator& alloc);
}

void hkCachedHashMap_setValue(StringHashMap_141994220* map, Dummy* it, unsigned __int64 val);

struct Type_141994220;

// A string-keyed map: thin typed wrappers over the shared hash map.
struct StringMap_141994220 {
    Dummy* findKey(const char* key) const { return map.findKey((unsigned __int64)key); }
    hkBool isValid(Dummy* it) const { return map.isValid(it); }
    const char* getKey(Dummy* it) const { return (const char*)map.getKey(it); }
    void setValue(Dummy* it, Type_141994220* val) { hkCachedHashMap_setValue(&map, it, (unsigned __int64)val); }
    void insert(const char* key, Type_141994220* val) { map.insert((unsigned __int64)key, (unsigned __int64)val); }

    StringHashMap_141994220 map;
};

// A string map that owns copies of its keys.
struct StorageStringMap_141994220 : StringMap_141994220 {
};

// Sets the value stored under key, copying the key when it is new, and returns the stored key.
const char* hkStorageStringMap_insert(StorageStringMap_141994220* self, const char* key, Type_141994220* val)
{
    Dummy* it = self->findKey(key);
    if (!self->isValid(it))
    {
        key = hkString::strDup(key, *(hkMemoryAllocator*)reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc));
        self->insert(key, val);
    }
    else
    {
        key = self->getKey(it);
        self->setValue(it, val);
    }
    return key;
}
}   // namespace f4m_141994220

// @f4 0x1419942b0
// hkStorageStringMap<hkbProjectAssetManager::ProjectDependencies *,hkContainerHeapAllocator>::insert   hkstoragestringmap.h:33
namespace f4m_1419942c0 {
struct hkContainerHeapAllocator;
struct hkStringMapOperations;
struct hkBool { uint8_t value; };
struct Dummy;

struct hkbProjectAssetManager_9942c0
{
    struct ProjectDependencies;
};

struct hkbProjectAssetManager_9942c0::ProjectDependencies
{
    uint8_t pad0[0x10];
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator
{
    Dummy* hkCachedHashMap_findKey(const char* key) const;
    hkBool hkCachedHashMap_isValid(Dummy* entry) const;
    const char* hkCachedHashMap_getKey(Dummy* entry) const;
    void hkCachedHashMap_insert(uint64_t hash, hkbProjectAssetManager_9942c0::ProjectDependencies* value);
};

char* hkString_strDup(const char* str, hkContainerHeapAllocator& allocator);

void hkCachedHashMap_setValue(hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map,
    Dummy* entry, hkbProjectAssetManager_9942c0::ProjectDependencies* value);

template <typename T, typename A>
struct hkStorageStringMap
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator m_map;

    const char* insert(const char* key, hkbProjectAssetManager_9942c0::ProjectDependencies* val);
};

// src: PC_PDB_2019 0x1419942c0
template <typename T, typename A>
const char* hkStorageStringMap<T, A>::insert(const char* key, hkbProjectAssetManager_9942c0::ProjectDependencies* val)
{
    Dummy* entry = m_map.hkCachedHashMap_findKey(key);
    hkBool valid = m_map.hkCachedHashMap_isValid(entry);
    const char* result;
    if (valid.value == 0)
    {
        result = hkString_strDup(key, hkContainerHeapAllocator_s_alloc);
        m_map.hkCachedHashMap_insert((uint64_t)result, val);
    }
    else
    {
        result = m_map.hkCachedHashMap_getKey(entry);
        hkCachedHashMap_setValue(&m_map, entry, val);
    }
    return result;
}

template const char* hkStorageStringMap<hkbProjectAssetManager_9942c0::ProjectDependencies*, hkContainerHeapAllocator>::insert(const char*, hkbProjectAssetManager_9942c0::ProjectDependencies*);
}   // namespace f4m_1419942c0

// @f4 0x141994350
// hkStorageStringMap<hkbBehaviorGraph *,hkContainerHeapAllocator>::insert   hkstoragestringmap.h:33
namespace f4m_141994360 {
typedef size_t hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

namespace hkString
{
    char* strDup(const char* src, hkMemoryAllocator& a);
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

struct hkStringMapOperations;

class Dummy;

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
    // hkCachedHashMap::setValue (not named in the symbol map)
    void hkCachedHashMap_setValue(Iterator it, hkUlong val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename V, typename Allocator>
class hkStorageStringMap
{
public:
    // Inserts or updates key; new keys are duplicated into the map. Returns the stored key.
    // src: PC_PDB_2019 0x141994360
    const char* insert(const char* key, V val)
    {
        typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator it = m_map.findKey(hkUlong(key));
        const hkBool valid = m_map.isValid(it);
        if (!valid)
        {
            char* k = hkString::strDup(key, hkContainerHeapAllocator::hkContainerHeapAllocator_s_alloc);
            m_map.insert(hkUlong(k), hkUlong(val));
            return k;
        }
        const char* k = reinterpret_cast<const char*>(m_map.getKey(it));
        m_map.hkCachedHashMap_setValue(it, hkUlong(val));
        return k;
    }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkbBehaviorGraph;
class hkbProjectData;

template const char* hkStorageStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator>::insert(const char* key, hkbBehaviorGraph* val);
}   // namespace f4m_141994360

// @f4 0x1419943f0
// hkStorageStringMap<hkbProjectData *,hkContainerHeapAllocator>::insert   hkstoragestringmap.h:33
namespace f4m_141994400 {
typedef size_t hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

namespace hkString
{
    char* strDup(const char* src, hkMemoryAllocator& a);
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

struct hkStringMapOperations;

class Dummy;

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
    // hkCachedHashMap::setValue (not named in the symbol map)
    void hkCachedHashMap_setValue(Iterator it, hkUlong val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename V, typename Allocator>
class hkStorageStringMap
{
public:
    // Inserts or updates key; new keys are duplicated into the map. Returns the stored key.
    // src: PC_PDB_2019 0x141994400
    const char* insert(const char* key, V val)
    {
        typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator it = m_map.findKey(hkUlong(key));
        const hkBool valid = m_map.isValid(it);
        if (!valid)
        {
            char* k = hkString::strDup(key, hkContainerHeapAllocator::hkContainerHeapAllocator_s_alloc);
            m_map.insert(hkUlong(k), hkUlong(val));
            return k;
        }
        const char* k = reinterpret_cast<const char*>(m_map.getKey(it));
        m_map.hkCachedHashMap_setValue(it, hkUlong(val));
        return k;
    }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkbBehaviorGraph;
class hkbProjectData;

template const char* hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator>::insert(const char* key, hkbProjectData* val);
}   // namespace f4m_141994400

// @f4 0x1419944e0
// hkStringMap<hkbProjectAssetManager::CharacterInfo *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_1419944f0 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1419944f0

// @f4 0x141994500
// hkStringMap<hkbProjectAssetManager::ProjectDependencies *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_141994510 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid_2(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141994510

// @f4 0x141994520
// hkStringMap<hkbBehaviorGraph *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_141994530 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid_3(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141994530

// @f4 0x141994540
// hkStringMap<hkbProjectData *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_141994550 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid_4(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141994550

// @f4 0x141994580
// hkRefPtr<hkbCharacterSetup>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141994590 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_141994590 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141994590
template <>
void hkRefPtr<Obj_141994590>::setAndDontIncrementRefCount(Obj_141994590* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141994590
