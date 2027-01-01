#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141c3b3a0
// NiKeyframeManager::LinkObject   nikeyframemanager.cpp:115
namespace f4m_141c3b3b0 {
uint64_t NiTimeController_LinkObject();
uint64_t NiStream_GetNumberOfLinkIDs(uint64_t);
uint64_t NiStream_GetObjectFromLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t NiTStringTemplateMap_SetAt(uint64_t, uint64_t, uint64_t);

uint64_t NiKeyframeManager_LinkObject(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    NiTimeController_LinkObject();
    const uint64_t callResult241 = NiStream_GetNumberOfLinkIDs(arg2);
    if (static_cast<uint32_t>(callResult241) == 0) {
        return callResult241;
    } else {
        uint64_t loopValue1 = static_cast<uint64_t>(static_cast<uint32_t>(callResult241));
        for (;;) {
            const uint64_t callResult431 = NiStream_GetObjectFromLinkID(arg2);
            outputValue1 = callResult431;
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(callResult431 + 0x10);
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult431)->value);
            const uint64_t callResult701 = NiTStringTemplateMap_SetAt(arg1 + 0x48, value531, reinterpret_cast<uintptr_t>(&outputValue1));
            loopValue1 = (loopValue1 - 1);
            if (loopValue1 != 0) {
                continue;
            } else {
                return callResult701;
            }
        }
    }
}
}   // namespace f4m_141c3b3b0

// @f4 0x141c3b410
// NiKeyframeManager::RegisterStreamables   nikeyframemanager.cpp:140
namespace f4m_141c3b420 {
void NiTimeController_RegisterStreamables();

void NiKeyframeManager_RegisterStreamables(void)
{
    NiTimeController_RegisterStreamables();
    return;
}
}   // namespace f4m_141c3b420

// @f4 0x141c3b420
// NiKeyframeManager::SaveBinary   nikeyframemanager.cpp:146
namespace f4m_141c3b430 {
void NiTimeController_SaveBinary();

void NiKeyframeManager_SaveBinary(void)
{
    NiTimeController_SaveBinary();
    return;
}
}   // namespace f4m_141c3b430

// @f4 0x141c3b430
// NiKeyframeManager::IsEqual   nikeyframemanager.cpp:152
namespace f4m_141c3b440 {
void NiTimeController_IsEqual();

void NiKeyframeManager_IsEqual(void)
{
    NiTimeController_IsEqual();
    return;
}
}   // namespace f4m_141c3b440

// @f4 0x141c3b4d0
// NiKeyframeManager::NiKeyframeManager   nikeyframemanager.cpp:29
namespace f4m_141c3b4e0 {
uint64_t NiTimeController_ctor();
uint64_t NiMalloc_f(uint32_t);
uint64_t memset_f(uint64_t, uint32_t, uint64_t);

extern unsigned char DAT_142e22388[];
extern unsigned char DAT_142e22288[];
extern unsigned char DAT_142e22348[];

uint64_t NiKeyframeManager_ctor(uint64_t arg1)
{
    NiTimeController_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e22388);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = 0x25;
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = reinterpret_cast<uintptr_t>(DAT_142e22288);
    const uint64_t callResult2 = NiMalloc_f(0x128);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x50);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = callResult2;
    memset_f(callResult2, 0, (static_cast<uint64_t>(value7) << 3));
    *reinterpret_cast<uint8_t*>(arg1 + 0x68) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = reinterpret_cast<uintptr_t>(DAT_142e22348);
    return arg1;
}
}   // namespace f4m_141c3b4e0

// @f4 0x141c3b540
// NiKeyframeManager::TargetIsRequiredType   nikeyframemanager.cpp:33
namespace f4m_141c3b550 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool NiKeyframeManager_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141c3b550

// @f4 0x141c3b630
// NiKeyframeManager::Add   nikeyframemanager.cpp:57
namespace f4m_141c3b640 {
extern "C" void NiTStringTemplateMap_SetAt(void* container, void* value, void** ref);

// src: reasoned name
struct RefObject
{
    uint8_t  m_auGap00[8];
    long     m_nRefCount;   // 0x08
    uint8_t  m_auGap0c[4];
    void*    m_pField10;    // 0x10
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x48];
    uint8_t m_kField48[8];  // 0x48
};

// src: reasoned name — adds a referenced value to the container at +0x48.
bool NiKeyframeManager_Add(Self* self, RefObject* object)
{
    void* value = object->m_pField10;
    RefObject* ref = object;
    _InterlockedIncrement(&object->m_nRefCount);
    NiTStringTemplateMap_SetAt(&self->m_kField48, value, (void**)&ref);
    return true;
}
}   // namespace f4m_141c3b640

// @f4 0x141c3b660
// CreateNS_NiKeyframeManager::Create   nikeyframemanager.cpp:67
namespace f4m_141c3b670 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiKeyframeManager_CreateObject();

void CreateNS_NiKeyframeManager_Create(void)
{
    NiKeyframeManager_CreateObject();
    return;
}
}   // namespace f4m_141c3b670

// @f4 0x141c3b6b0
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,char const *,NiPointer<NiSequence> >::NiTMapBase<NiTPointerAllocator<unsigned __int64>,char const *,NiPointer<NiSequence> >   nitmapbase.inl:21
namespace f4m_141c3b6c0 {
extern "C" void *NiMalloc_f(unsigned int bytes);
extern "C" char DAT_142e22288;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142e22288;
    this->size = 0;

    void *table = NiMalloc_f(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_141c3b6c0

// @f4 0x141c3b700
// NiTPointerMap<char const *,NiPointer<NiSequence> >::NiTPointerMap<char const *,NiPointer<NiSequence> >   nitpointermap.h:29
namespace f4m_141c3b710 {
class NiSequence;
template <class T> class NiPointer;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_f(unsigned int size);
void* memset_f(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_f(hashSize * 8));
        memset_f(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@PEBDV?$NiPointer@VNiSequence@@@@@@6B@)
template <>
NiTPointerMap<const char*, NiPointer<NiSequence>>::NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, NiPointer<NiSequence>>(hashSize)
{
}
}   // namespace f4m_141c3b710

// @f4 0x141c3b760
// NiTStringPointerMap<NiPointer<NiSequence> >::NiTStringPointerMap<NiPointer<NiSequence> >   nitstringmap.inl:27
namespace f4m_141c3b770 {
void* NiMalloc_f(uint32_t size);

// src: RTTI
class NiSequence;

// src: RTTI
template <class T0>
class NiPointer;

// The map's item allocator.  src: RTTI
template <class T0>
class NiTPointerAllocator {
};

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)NiMalloc_f(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// src: RTTI
template <class V>
class NiTStringPointerMap;

// src: RTTI
template <>
class NiTStringPointerMap<NiPointer<NiSequence > > : public StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, NiPointer<NiSequence > >, NiPointer<NiSequence > > {
public:
    NiTStringPointerMap(uint32_t hashSize, bool copy);
    virtual ~NiTStringPointerMap();
};

NiTStringPointerMap<NiPointer<NiSequence > >::NiTStringPointerMap(uint32_t hashSize, bool copy)
    : StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, NiPointer<NiSequence > >, NiPointer<NiSequence > >(hashSize, copy)
{
}
}   // namespace f4m_141c3b770

// @f4 0x141c3b7d0
// NiTStringTemplateMap<NiTPointerMap<char const *,NiPointer<NiSequence> >,NiPointer<NiSequence> >::NiTStringTemplateMap<NiTPointerMap<char const *,NiPointer<NiSequence> >,NiPointer<NiSequence> >   nitstringmap.inl:34
namespace f4m_141c3b7e0 {
// src: RTTI (vtable symbols), Gamebryo SDK layout.
void* NiMalloc_f(uint32_t bytes) throw();

class NiSequence;

template <class T>
class NiPointer
{
public:
    T* object;
};

template <class T>
class NiTPointerAllocator
{
};

template <class Allocator, class Key, class Value>
class NiTMapBase
{
public:
    explicit NiTMapBase(uint32_t hashSize) throw() : hashSize(hashSize), count(0)
    {
        table = static_cast<void**>(NiMalloc_f(hashSize * 8));
        memset(table, 0, (size_t)this->hashSize * 8);
    }

    virtual ~NiTMapBase();
    virtual uint32_t KeyToHashIndex(Key key) const;
    virtual bool IsKeysEqual(Key key1, Key key2) const;

    uint32_t hashSize;      // 0x08
    void** table;           // 0x10
    uint32_t count;         // 0x18
};

template <class Key, class Value>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, Key, Value>
{
public:
    explicit NiTPointerMap(uint32_t hashSize) throw()
        : NiTMapBase<NiTPointerAllocator<unsigned __int64>, Key, Value>(hashSize) {}
};

template <class Base, class Value>
class NiTStringTemplateMap : public Base
{
public:
    NiTStringTemplateMap(uint32_t hashSize, bool copyKeys) throw();

    virtual ~NiTStringTemplateMap();

    bool copyKeys;          // 0x20
};

template <class Base, class Value>
NiTStringTemplateMap<Base, Value>::NiTStringTemplateMap(uint32_t hashSize, bool copyKeys) throw()
    : Base(hashSize), copyKeys(copyKeys)
{
}

template NiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<NiSequence> >, NiPointer<NiSequence> >::NiTStringTemplateMap(uint32_t, bool) throw();
}   // namespace f4m_141c3b7e0

// @f4 0x141c3b860
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,char const *,NiPointer<NiSequence> >::~NiTMapBase<NiTPointerAllocator<unsigned __int64>,char const *,NiPointer<NiSequence> >   nitmapbase.inl:34
namespace f4m_141c3b870 {
uint64_t NiTMapBase_RemoveAll();
uint64_t NiFree_f(uint64_t);

extern unsigned char DAT_142e22288[];

uint64_t NiTMapBase_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e22288);
    NiTMapBase_RemoveAll();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return NiFree_f(value3);
}
}   // namespace f4m_141c3b870

// @f4 0x141c3b890
// NiTPointerMap<char const *,NiPointer<NiSequence> >::~NiTPointerMap<char const *,NiPointer<NiSequence> >   nitpointermap.inl:18
namespace f4m_141c3b8a0 {
// NiTPointerMap<const char*, NiPointer<NiSequence>> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTPointerMap_char_NiPointer_NiSequence {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142e222c8[];
extern const void* const DAT_142e22288[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll(NiTPointerMap_char_NiPointer_NiSequence* map);
// NiFree
void NiFree_f(void* memory);

// src: RTTI: destructor of NiTPointerMap<const char*, NiPointer<NiSequence>> (NiTMapBase destructor inlined)
void DestroyNiTPointerMap_char_NiPointer_NiSequence(NiTPointerMap_char_NiPointer_NiSequence* map)
{
    map->vtable = DAT_142e222c8;
    NiTMapBase_RemoveAll(map);
    map->vtable = DAT_142e22288;
    NiTMapBase_RemoveAll(map);
    NiFree_f(map->m_ppkHashTable);
}
}   // namespace f4m_141c3b8a0

// @f4 0x141c3b8e0
// NiTStringTemplateMap<NiTPointerMap<char const *,NiPointer<NiSequence> >,NiPointer<NiSequence> >::~NiTStringTemplateMap<NiTPointerMap<char const *,NiPointer<NiSequence> >,NiPointer<NiSequence> >   nitstringmap.inl:40
namespace f4m_141c3b8f0 {
// Reference: saved FNV nitstringmap.inl copied-key destructor. Target template identities and all three vtable transitions independently resolved.
extern void NiFree(void*);
extern const unsigned char DAT_142e22308[],DAT_142e222c8[],DAT_142e22288[];
class NiSequence;template<class T>class NiPointer;template<class Key,class Value>class NiTPointerMap;
struct Node {Node* next;const char* key;void* value;};
// src: original RTTI NiTStringTemplateMap<NiTPointerMap<const char*,NiPointer<NiSequence>>,NiPointer<NiSequence>>.
// Explicit ABI storage view; node value and unknown map fields are not otherwise interpreted.
template<class Base,class Value>class NiTStringTemplateMap {public:const void* vtable;unsigned bucketCount,fieldc;Node** table;unsigned elementCount,field1c;bool copy;void NiTMapBase_RemoveAll();~NiTStringTemplateMap();};
template<> NiTStringTemplateMap<NiTPointerMap<const char*,NiPointer<NiSequence>>,NiPointer<NiSequence>>::~NiTStringTemplateMap(){vtable=DAT_142e22308;if(copy){for(unsigned i=0;i<bucketCount;++i){Node* item=table[i];while(item){Node* old=item;item=item->next;NiFree((void*)old->key);}}}vtable=DAT_142e222c8;NiTMapBase_RemoveAll();vtable=DAT_142e22288;NiTMapBase_RemoveAll();NiFree(table);}
}   // namespace f4m_141c3b8f0

// @f4 0x141c3b980
// NiKeyframeManager::~NiKeyframeManager
namespace f4m_141c3b990 {
// NiKeyframeManager_dtor: runs NiTStringTemplateMap_dtor on its part at +0x48, then NiTimeController_dtor on itself.
// src: reasoned (name unknown)
struct Inner_141c3b990 {
    uint64_t unk00;  // 00

    void NiTStringTemplateMap_dtor();
};

struct Object_141c3b990 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_141c3b990 part;  // 48

    void NiTimeController_dtor();
    void NiKeyframeManager_dtor();
};

void Object_141c3b990::NiKeyframeManager_dtor()
{
    part.NiTStringTemplateMap_dtor();
    NiTimeController_dtor();
}
}   // namespace f4m_141c3b990

// @f4 0x141c3b9a0
// NiPointer<NiSequence>::operator=   nismartpointer.h:143
namespace f4m_141c3b9b0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141c3b9b0

// @f4 0x141c3b9e0
// NiPointer<NiSequence>::operator=   nismartpointer.h:155
namespace f4m_141c3b9f0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c3b9f0

// @f4 0x141c3ba40
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,char const *,NiPointer<NiSequence> >::`scalar deleting destructor'
namespace f4m_141c3ba50 {
void NiTMapBase_RemoveAll(void* map);
void NiFree_f(void* storage);
extern const void* const DAT_142e22288[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseNiTPointerAllocatorUnsignedInt64CharConstNiPointerNiSequence; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseNiTPointerAllocatorUnsignedInt64CharConstNiPointerNiSequence(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e22288;
    NiTMapBase_RemoveAll(object);
    NiFree_f(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141c3ba50

// @f4 0x141c3bab0
// NiTPointerMap<char const *,NiPointer<NiSequence> >::`scalar deleting destructor'
namespace f4m_141c3bac0 {
void NiTMapBase_RemoveAll(void* map);
void NiFree_f(void* storage);
extern const void* const DAT_142e222c8[];
extern const void* const DAT_142e22288[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTPointerMapCharConstNiPointerNiSequence; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTPointerMapCharConstNiPointerNiSequence(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e222c8;
    NiTMapBase_RemoveAll(object);
    *static_cast<const void* const**>(object) = DAT_142e22288;
    NiTMapBase_RemoveAll(object);
    NiFree_f(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141c3bac0

// @f4 0x141c3bb30
// NiTStringPointerMap<NiPointer<NiSequence> >::`scalar deleting destructor'
namespace f4m_141c3bb40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTStringTemplateMap_dtor(void*, int);

void* NiTStringPointerMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiTStringTemplateMap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c3bb40

// @f4 0x141c3bb90
// NiTStringTemplateMap<NiTPointerMap<char const *,NiPointer<NiSequence> >,NiPointer<NiSequence> >::`scalar deleting destructor'
namespace f4m_141c3bba0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTStringTemplateMap_dtor(void*, int);

void* NiTStringTemplateMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiTStringTemplateMap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c3bba0

// @f4 0x141c3bbf0
// NiKeyframeManager::`scalar deleting destructor'
namespace f4m_141c3bc00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void NiTStringTemplateMap_dtor(void* ptr);
void NiTimeController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiKeyframeManager_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    NiTStringTemplateMap_dtor(self + 72);
    NiTimeController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141c3bc00

// @f4 0x141c3bc70
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,char const *,NiPointer<NiSequence> >::ClearValue   nitmapbase.inl:197
namespace f4m_141c3bc80 {
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue()
{
}
}   // namespace f4m_141c3bc80

// @f4 0x141c3bc80
// NiTStringTemplateMap<NiTPointerMap<char const *,NiPointer<NiSequence> >,NiPointer<NiSequence> >::ClearValue   nitstringmap.inl:106
namespace f4m_141c3bc90 {
struct FUN_1405adaf0_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint8_t flag_20;
    uint32_t unk_field_5;
    uint16_t unk_field_6;
    uint8_t unk_field_7;
};

extern "C" void NiFree_f(void* ptr);

extern "C" void NiTStringTemplateMap_ClearValue(FUN_1405adaf0_Target* rcx, void* rdx)
{
    if (rcx->flag_20 != 0)
    {
        struct FUN_1405adaf0_RDX
        {
            void* unk00;
            void* unk08;
        };

        FUN_1405adaf0_RDX* rdx_struct = (FUN_1405adaf0_RDX*)rdx;
        NiFree_f(rdx_struct->unk08);
    }
}
}   // namespace f4m_141c3bc90

// @f4 0x141c3bca0
// NiTPointerMap<char const *,NiPointer<NiSequence> >::DeleteItem   nitpointermap.inl:34
namespace f4m_141c3bcb0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// An entry handed to the owner: a reference-counted pointer at +0x10.
struct ListEntry
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_object10;  // 10
};

// The owner's member at +0x10 that takes the entry (BSPointerAllocator_Deallocate).
struct EntryList
{
	void* m_head;  // 00

	void BSPointerAllocator_Deallocate(ListEntry* a_entry);
};

struct EntryListOwner_141c3bcb0
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	EntryList m_list;  // 18

	void NiTPointerMap_DeleteItem(ListEntry* a_entry);
};

// Drops the entry's pointer at +0x10 (set to null, the old object released), then hands the entry to the list at
// +0x18.
void EntryListOwner_141c3bcb0::NiTPointerMap_DeleteItem(ListEntry* a_entry)
{
	NiRefObject* old = a_entry->m_object10.m_object;
	if (old) {
		a_entry->m_object10.m_object = 0;
		old->DecRefCount();
	}
	m_list.BSPointerAllocator_Deallocate(a_entry);
}
}   // namespace f4m_141c3bcb0

// @f4 0x141c3bcf0
// NiKeyframeManager::GetRTTI   nikeyframemanager.h:30
namespace f4m_141c3bd00 {
struct NiRTTI;
extern const NiRTTI NiKeyframeManager_ms_RTTI;

class NiKeyframeManager {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiKeyframeManager::GetRTTI() const
{
    return &NiKeyframeManager_ms_RTTI;
}
}   // namespace f4m_141c3bd00

// @f4 0x141c3bd00
// NiTStringTemplateMap<NiTPointerMap<char const *,NiPointer<NiSequence> >,NiPointer<NiSequence> >::HashChar   nitstringmap.inl:71
namespace f4m_141c3bd10 {
unsigned int NiTStringTemplateMap_HashChar(void*, unsigned char auiArg1, unsigned int auiArg2)
{

	return (signed char)((unsigned char)auiArg1) + ((unsigned int)auiArg2 * 0x21);
}
}   // namespace f4m_141c3bd10

// @f4 0x141c3bd10
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,char const *,NiPointer<NiSequence> >::IsKeysEqual   nitmapbase.inl:181
namespace f4m_141c3bd20 {
bool NiTMapBase_IsKeysEqual(void *, const void *left, const void *right) {
  return left == right;
}
}   // namespace f4m_141c3bd20

// @f4 0x141c3bd20
// NiTStringTemplateMap<NiTPointerMap<char const *,NiPointer<NiSequence> >,NiPointer<NiSequence> >::IsKeysEqual   nitstringmap.inl:79
namespace f4m_141c3bd30 {
bool NiTStringTemplateMap_IsKeysEqual(void*, const char* object, const char* object2)
{
    return _stricmp(object, object2) == 0;
}
}   // namespace f4m_141c3bd30

// @f4 0x141c3bd40
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,char const *,NiPointer<NiSequence> >::KeyToHashIndex   nitmapbase.inl:171
namespace f4m_141c3bd50 {
unsigned int NiTMapBase_KeyToHashIndex(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace f4m_141c3bd50

// @f4 0x141c3bd50
// NiTStringTemplateMap<NiTPointerMap<char const *,NiPointer<NiSequence> >,NiPointer<NiSequence> >::KeyToHashIndex   nitstringmap.inl:59
namespace f4m_141c3bd60 {
unsigned int NiTStringTemplateMap_KeyToHashIndex(unsigned int* divisor, const char* text)
{
    unsigned int hash = 0;
    while (*text != '\0')
    {
        hash = hash * 0x21 + (int)(signed char)*text;
        ++text;
    }

    return hash % divisor[2];
}
}   // namespace f4m_141c3bd60

// @f4 0x141c3bd80
// NiTPointerMap<char const *,NiPointer<NiSequence> >::NewItem   nitpointermap.inl:27
namespace f4m_141c3bd90 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerMap_NewItem(Object* apArg1)
{
    BSPointerAllocator_Allocate(&apArg1->m18);
}
}   // namespace f4m_141c3bd90

// @f4 0x141c3bd90
// NiPointer<NiSequence>::Release   nismartpointer.h:82
namespace f4m_141c3bda0 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c3bda0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c3bda0 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_141c3bda0* a_object);
};

void Object_141c3bda0::NiPointer_Release(Inner_141c3bda0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c3bda0

// @f4 0x141c3bdb0
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,char const *,NiPointer<NiSequence> >::RemoveAll   nitmapbase.inl:130
namespace f4m_141c3bdc0 {
// src: New Vegas Hash-map clear / remove all entries reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(MapEntry*);
    virtual void vf14();
    virtual void vf18(MapEntry*);

    unsigned int unk04;
    MapEntry** unk08;
    int unk0C;

    void __thiscall NiTMapBase_RemoveAll();
};
void __thiscall PointerMap::NiTMapBase_RemoveAll()
{
    unsigned int index;

    for (index = 0; index < this->unk04; ++index)
    {
        while (this->unk08[index] != 0)
        {
            MapEntry* item = this->unk08[index];
            this->unk08[index] = this->unk08[index]->next;
            this->vf10(item);
            this->vf18(item);
        }
    }

    this->unk0C = 0;
}
}   // namespace f4m_141c3bdc0

// @f4 0x141c3bf70
// NiSequence::SetName   nisequence.inl:42
namespace f4m_141c3bf80 {
// src: PC_PDB_2019 0x141c3bf80 (NiSequence::SetName, NiKeyframeManager.cpp)

void* NiMalloc(size_t stSizeInBytes);
void NiFree(void* pvMem);

class NiSequence : public NiObject
{
protected:
    void SetName(const char* apcName);

    char* m_pcName;
};

void NiSequence::SetName(const char* apcName)
{
    NiFree(m_pcName);
    m_pcName = 0;
    if (apcName)
    {
        size_t stLen = strlen(apcName) + 1;
        m_pcName = (char*)NiMalloc(stLen);
        strcpy_s(m_pcName, stLen, apcName);
    }
}
}   // namespace f4m_141c3bf80

// @f4 0x141c3bfe0
// NiTMapBase<NiTPointerAllocator<unsigned __int64>,char const *,NiPointer<NiSequence> >::SetValue   nitmapbase.inl:189
namespace f4m_141c3bff0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};

class NiSequence : public NiRefObject {};

template <class T>
class NiPointer
{
    T* m_pObject;

public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }

    NiPointer& operator=(const NiPointer& other) throw()
    {
        T* previous = m_pObject;
        T* next = other.m_pObject;
        if (previous != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

template <class T> class NiTPointerAllocator;
template <class K, class V>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    K m_key;
    V m_val;
};

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual void SetValue(NiTMapItem<K, V>* pkItem, K key, V val);
};

template <>
// src: PC_PDB_2019 0x141c3bff0
void NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, NiPointer<NiSequence> >::SetValue(
    NiTMapItem<const char*, NiPointer<NiSequence> >* pkItem, const char* key, NiPointer<NiSequence> val)
{
    pkItem->m_key = key;
    pkItem->m_val = val;
}
}   // namespace f4m_141c3bff0

// @f4 0x141c3c100
// NiKeyframeManager::Update   nikeyframemanager.h:42
namespace f4m_141c3c110 {
class NiKeyframeManager;

void NiKeyframeManager_Update(NiKeyframeManager*)
{
}
}   // namespace f4m_141c3c110

// @f4 0x142af1800
// `dynamic initializer for 'NiKeyframeManager::ms_RTTI''   nikeyframemanager.cpp:23
namespace f4m_142af1810 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiKeyframeManager_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiKeyframeManager type by name.  src: STRING "NiKeyframeManager"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiKeyframeManager_ms_RTTI, "NiKeyframeManager", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142af1810
