#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1422e1ef0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scaleform::GFx::   sf_hash.h:664
namespace f4m_1422e1f00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt(void*, void*, void*);

void* Scaleform_HashSetBase_FindAlt(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1422e1f00

// @f4 0x1422e23b0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scaleform::GFx::   sf_hash.h:690
namespace f4m_1422e23c0 {
struct Entry { __int64 next; unsigned __int64 hash; void* key; void* value; };
struct Table { __int64 count; unsigned __int64 mask; Entry e[1]; };
inline unsigned __int64 HashBytes(const void* data, unsigned __int64 size) {
    const unsigned char* b = (const unsigned char*)data;
    unsigned __int64 h = 5381;
    while (size > 0) { --size; h = h * 65599 + b[size]; }
    return h;
}
struct HashSet {
    Table* table;
    __int64 FindCore(void* const& key, unsigned __int64 hashValue) {
        __int64 index = (__int64)hashValue;
        Entry* e = &table->e[index];
        if (e->next == -2 || e->hash != hashValue) return -1;
        for (;;) {
            if (e->hash == hashValue && e->key == key) break;
            index = e->next;
            if (index == -1) return -1;
            e = &table->e[index];
        }
        return index;
    }
    __int64 Scaleform_HashSetBase_findIndexAlt(void* const& key);
};
__int64 HashSet::Scaleform_HashSetBase_findIndexAlt(void* const& key) {
    if (!table) return -1;
    return FindCore(key, HashBytes(&key, sizeof(key)) & table->mask);
}
}   // namespace f4m_1422e23c0

// @f4 0x1422e2440
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scaleform::GFx::   sf_hash.h:700
namespace f4m_1422e2450 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ShapeMeshProvider;

struct HashNode
{
    intptr_t next;
    uintptr_t hash;
    ShapeMeshProvider* value;
    uint8_t unknown018[0x8];
};

struct HashTable
{
    uint8_t unknown000[0x10];
    HashNode entries[1];
};

class HashSetBase
{
public:
    int64_t Scaleform_HashSetBase_findIndexCore(ShapeMeshProvider* const& key, uintptr_t hash) const;
    HashTable* table;
};

int64_t HashSetBase::Scaleform_HashSetBase_findIndexCore(ShapeMeshProvider* const& key, uintptr_t hash) const
{
    HashTable* table = this->table;
    HashNode* entry = &table->entries[hash];
    uintptr_t index = hash;
    if (entry->next == -2 || entry->hash != hash)
        return -1;
    while (true)
    {
        if (entry->hash == hash && entry->value == key)
            return index;
        index = entry->next;
        if (index == -1)
            return -1;
        entry = &table->entries[index];
    }
}
}   // namespace f4m_1422e2450

// @f4 0x1422e24a0
// Scaleform::Hash<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *>,Scaleform::AllocatorGH<Scaleform::GFx::Movie *,2>,Scaleform::Hash   sf_hash.h:1279
namespace f4m_1422e24b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_Hash_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422e24b0

// @f4 0x1422e24b0
// Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform:   sf_hash.h:1147
namespace f4m_1422e24c0 {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); };
void Scaleform_RefCountImpl_AddRef(RefCountVImpl*);
namespace GFx { class Movie; class ASIMEManager : public RefCountVImpl { }; }
template <class C> class Ptr
{
public:
    C* pObject;
    Ptr(const Ptr& o) : pObject(o.pObject) {  }
};
struct HashNodeX
{
    GFx::Movie* First;
    Ptr<GFx::ASIMEManager> Second;
    HashNodeX* Scaleform_HashNode_ctor(const HashNodeX& src)
    {
        First = src.First;
        if (src.Second.pObject) Scaleform_RefCountImpl_AddRef(src.Second.pObject);
        Second.pObject = src.Second.pObject;
        return this;
    }
};
HashNodeX* f(HashNodeX* a, const HashNodeX& b) { return a->Scaleform_HashNode_ctor(b); }
}
}   // namespace f4m_1422e24c0

// @f4 0x1422e24f0
// Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform:   sf_hash.h:1148
namespace f4m_1422e2500 {
// src: PC_PDB_2019 0x1422e2500
namespace Scaleform
{
class RefCountVImpl
{
};

// AddRef of the reference-counted object: this pointer in the first argument.
void Scaleform_RefCountImpl_AddRef(RefCountVImpl* pObject);

namespace GFx
{
class Movie;

class ASIMEManager : public RefCountVImpl
{
};

template<class T>
class Ptr
{
public:
    T* pObject;   // 0x00

    Ptr() : pObject(0) {}

    Ptr(const Ptr& src)
    {
        if (src.pObject)
            Scaleform_RefCountImpl_AddRef(src.pObject);
        pObject = src.pObject;
    }
};
}

template<class T>
class FixedSizeHash
{
public:
    uint32_t Value;
};

template<class Key, class Value, class HashFnc>
class HashNode
{
public:
    typedef Key KeyType;
    typedef Value ValueType;

    struct NodeRef
    {
        const KeyType* pKey;      // 0x00
        const ValueType* pValue;  // 0x08
    };

    KeyType Key;      // 0x00
    ValueType Value;  // 0x08

    HashNode(const NodeRef& src);
};

template<class Key, class Value, class HashFnc>
HashNode<Key, Value, HashFnc>::HashNode(const NodeRef& src)
    : Key(*src.pKey), Value(*src.pValue)
{
}

template class HashNode<GFx::Movie*, GFx::Ptr<GFx::ASIMEManager>, FixedSizeHash<GFx::Movie*> >;
}
}   // namespace f4m_1422e2500

// @f4 0x1422e2550
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scale   sf_hash.h:1234
namespace f4m_1422e2560 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_RefCountImpl_AddRef(void*, Object2*, void*);

Object* Scaleform_HashsetCachedNodeEntry_ctor(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    apArg1->m10 = apArg2->m0;
    if (apArg2->m8 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m8, apArg2, apArg3);
    }
    apArg1->m18 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1422e2560

// @f4 0x1422e2590
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scale   sf_hash.h:1236
namespace f4m_1422e25a0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct Source_1422e25a0
{
    void** unk00;
    void** unk08;
};

struct Result_1422e25a0
{
    void* unk00;      
    uint64_t unk08;   
    void* unk10;      
    void* unk18;      
};

Result_1422e25a0* Scaleform_HashsetCachedNodeEntry_ctor_2(Result_1422e25a0* result, Source_1422e25a0* source, void* value)
{
    result->unk00 = value;
    result->unk10 = *source->unk00;

    void** slot = source->unk08;
    if (*slot != nullptr)
        Scaleform_RefCountImpl_AddRef(*slot);

    result->unk18 = *slot;
    return result;
}
}   // namespace f4m_1422e25a0

// @f4 0x1422e25d0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scale   sf_hash.h:1232
namespace f4m_1422e25e0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct CopyTarget_1422e25e0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    void* unk18;      
};

CopyTarget_1422e25e0* Scaleform_HashsetCachedNodeEntry_ctor_3(CopyTarget_1422e25e0* destination, CopyTarget_1422e25e0* source)
{
    destination->unk00 = source->unk00;
    destination->unk08 = source->unk08;
    destination->unk10 = source->unk10;

    if (source->unk18 != nullptr)
        Scaleform_RefCountImpl_AddRef(source->unk18);

    destination->unk18 = source->unk18;
    return destination;
}
}   // namespace f4m_1422e25e0

// @f4 0x1422e2620
// Scaleform::Ptr<Scaleform::GFx::ASIMEManager>::Ptr<Scaleform::GFx::ASIMEManager>   sf_refcount.h:402
namespace f4m_1422e2630 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422e2630

// @f4 0x1422e27b0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scaleform::GFx::   sf_hash.h:202
namespace f4m_1422e27c0 {
class MemoryManager_1422e27c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern void* Scaleform_Memory_pGlobalHeap;

struct Slot_1422e27c0 {
    int64_t key;            
    uint64_t unk08;         
    uint64_t unk10;         
    void* obj;              
};

struct Table_1422e27c0 {
    uint64_t unk00;
    uint64_t lastIndex;     
    Slot_1422e27c0 slots[1];    
};
void* Scaleform_RefCountImpl_Release(void*);

void Scaleform_HashSetBase_dtor(Table_1422e27c0** self)
{
    Table_1422e27c0* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_1422e27c0& slot = (*self)->slots[index];
            if (slot.key != -2) {
                void* obj = slot.obj;
                if (obj)
                    Scaleform_RefCountImpl_Release(obj);
                slot.key = -2;
            }
        }
        Table_1422e27c0* block = *self;
        if (block)
            ((MemoryManager_1422e27c0*)Scaleform_Memory_pGlobalHeap)->unk60(block);
        *self = 0;
    }
}
}   // namespace f4m_1422e27c0

// @f4 0x1422e28f0
// Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::operator=
namespace f4m_1422e2900 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_HashNode_op_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    if (apArg2->m8 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m8, apArg2);
    }
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8);
    }
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1422e2900

// @f4 0x1422e2940
// Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::operator=   sf_hash.h:1149
namespace f4m_1422e2950 {
void Scaleform_RefCountImpl_AddRef(void* object);
void* Scaleform_RefCountImpl_Release(void*);

struct RefSlot_1422e2950 {
    void* object;                     
};

struct Source_1422e2950 {
    RefSlot_1422e2950* first;         
    RefSlot_1422e2950* second;        
};

struct Dest_1422e2950 {
    void* field0;                     
    void* field1;                     
};

void* Scaleform_HashNode_op_assign_2(Dest_1422e2950* self, const Source_1422e2950* source)
{
    self->field0 = source->first->object;
    RefSlot_1422e2950* second = source->second;
    if (second->object)
        Scaleform_RefCountImpl_AddRef(second->object);
    if (self->field1)
        Scaleform_RefCountImpl_Release(self->field1);
    return self->field1 = second->object;
}
}   // namespace f4m_1422e2950

// @f4 0x1422e2990
// Scaleform::Ptr<Scaleform::GFx::ASIMEManager>::operator=   sf_refcount.h:447
namespace f4m_1422e29a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422e29a0

// @f4 0x1422e29d0
// Scaleform::Ptr<Scaleform::GFx::ASIMEManager>::operator=   sf_refcount.h:455
namespace f4m_1422e29e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_2(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1422e29e0

// @f4 0x1422e2a10
// Scaleform::Ptr<Scaleform::GFx::ASIMEManager::IMEFuncHandler>::operator=   sf_refcount.h:462
namespace f4m_1422e2a20 {
// src: PC_PDB_2019 0x1422e2a20
namespace Scaleform
{
	namespace GFx
	{
		namespace ASIMEManager
		{
			class IMEFuncHandler;
		}
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::ASIMEManager::IMEFuncHandler>;
}
}   // namespace f4m_1422e2a20

// @f4 0x1422e2a50
// Scaleform::Ptr<Scaleform::GFx::TextField>::operator=   sf_refcount.h:447
namespace f4m_1422e2a60 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_op_assign_3(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422e2a60

// @f4 0x1422e2a90
// Scaleform::Ptr<Scaleform::GFx::TextField>::operator=   sf_refcount.h:455
namespace f4m_1422e2aa0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_op_assign_4(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_1422e2aa0

// @f4 0x1422e2c20
// Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::`scalar deleting destructor'
namespace f4m_1422e2c30 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void op_delete(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_HashNode_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422e2c30

// @f4 0x1422e2cb0
// Scaleform::GFx::IMEManagerBase::`scalar deleting destructor'
namespace f4m_1422e2cc0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_IMEManagerBase_dtor(void*, int);

void* GFx_IMEManagerBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_IMEManagerBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422e2cc0

// @f4 0x1422e2cf0
// Scaleform::Hash<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *>,Scaleform::AllocatorGH<Scaleform::GFx::Movie *,2>,Scaleform::Hash   sf_hash.h:1300
namespace f4m_1422e2d00 {
// Scaleform::Hash<...>::Add(const C& key, const U& value), key size 8
// src: PC_PDB_2019 0x1422e2d00
struct Key_1422e2d00 { char bytes[8]; };
struct Value_1422e2d00 { void* p; };

// HashNode<C, U, HashF>::NodeRef
struct NodeRef_1422e2d00
{
    const Key_1422e2d00* pFirst;
    const Value_1422e2d00* pSecond;
    NodeRef_1422e2d00(const Key_1422e2d00& f, const Value_1422e2d00& s) : pFirst(&f), pSecond(&s) {}
};

// Scaleform::FixedSizeHash<C>: SDBM hash of the key's bytes
inline unsigned __int64 SDBM_Hash_1422e2d00(const void* dataIn, unsigned __int64 size)
{
    const unsigned char* data = (const unsigned char*)dataIn;
    unsigned __int64 h = 5381;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (unsigned __int64)data[size];
    }
    return h;
}

struct HashSet_1422e2d00
{
    void* pTable;
    void Scaleform_HashSetBase_add(void* pheapAddr, const NodeRef_1422e2d00& key, unsigned __int64 hashValue); // HashSetBase::add<NodeRef>
};

struct Hash_1422e2d00
{
    HashSet_1422e2d00 mHash;
    void Scaleform_Hash_Add(const Key_1422e2d00& key, const Value_1422e2d00& value);
};

void Hash_1422e2d00::Scaleform_Hash_Add(const Key_1422e2d00& key, const Value_1422e2d00& value)
{
    NodeRef_1422e2d00 e(key, value);
    mHash.Scaleform_HashSetBase_add(this, e, SDBM_Hash_1422e2d00(&key, sizeof(Key_1422e2d00)));
}
}   // namespace f4m_1422e2d00

// @f4 0x1422e2e70
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scaleform::GFx::   sf_hash.h:414
namespace f4m_1422e2e80 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1422e2e80

// @f4 0x1422e2ec0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scaleform::GFx::   sf_hash.h:236
namespace f4m_1422e2ed0 {
class MemoryManager_1422e2ed0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern void* Scaleform_Memory_pGlobalHeap;

struct Slot_1422e2ed0 {
    int64_t key;            
    uint64_t unk08;         
    uint64_t unk10;         
    void* obj;              
};

struct Table_1422e2ed0 {
    uint64_t unk00;
    uint64_t lastIndex;     
    Slot_1422e2ed0 slots[1];    
};
void* Scaleform_RefCountImpl_Release(void*);

void Scaleform_HashSetBase_Clear(Table_1422e2ed0** self)
{
    Table_1422e2ed0* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_1422e2ed0& slot = (*self)->slots[index];
            if (slot.key != -2) {
                void* obj = slot.obj;
                if (obj)
                    Scaleform_RefCountImpl_Release(obj);
                slot.key = -2;
            }
        }
        Table_1422e2ed0* block = *self;
        if (block)
            ((MemoryManager_1422e2ed0*)Scaleform_Memory_pGlobalHeap)->unk60(block);
        *self = 0;
    }
}
}   // namespace f4m_1422e2ed0

// @f4 0x1422e2f50
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scale   sf_hash.h:1244
namespace f4m_1422e2f60 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_HashsetCachedNodeEntry_Clear(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    apArg1->m0 = -2;
}
}   // namespace f4m_1422e2f60

// @f4 0x1422e2fe0
// Scaleform::GFx::IMEManagerBase::ClearCandidateListPath   gfx_imemanager.h:211
namespace f4m_1422e2ff0 {
// Empty stub: returns immediately without touching any state.
void GFx_IMEManagerBase_ClearCandidateListPath() {
}
}   // namespace f4m_1422e2ff0

// @f4 0x1422e3070
// Scaleform::Hash<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *>,Scaleform::AllocatorGH<Scaleform::GFx::Movie *,2>,Scaleform::Hash   sf_hash.h:1382
namespace f4m_1422e3080 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_Hash_End(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1422e3080

// @f4 0x1422e3080
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scaleform::GFx::   sf_hash.h:649
namespace f4m_1422e3090 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_HashSetBase_End(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1422e3090

// @f4 0x1422e3190
// Scaleform::Hash<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *>,Scaleform::AllocatorGH<Scaleform::GFx::Movie *,2>,Scaleform::Hash   sf_hash.h:1386
namespace f4m_1422e31a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt(void*, void*, void*);

void* Scaleform_Hash_Find(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1422e31a0

// @f4 0x1422e31e0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scale   sf_hash.h:1250
namespace f4m_1422e31f0 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_HashsetCachedNodeEntry_Free(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    apArg1->m0 = -2;
}
}   // namespace f4m_1422e31f0

// @f4 0x1422e3220
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scale   sf_hash.h:1240
namespace f4m_1422e3230 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash()
{
    return form;
}
}   // namespace f4m_1422e3230

// @f4 0x1422e3370
// Scaleform::GFx::IMEManagerBase::GetConversionMode   gfx_imemanager.h:274
namespace f4m_1422e3380 {
const char* GFx_IMEManagerBase_GetConversionMode()
{
    return "UNKNOWN";
}
}   // namespace f4m_1422e3380

// @f4 0x1422e3380
// Scaleform::GFx::IMEManagerBase::GetEnabled   gfx_imemanager.h:280
namespace f4m_1422e3390 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool GFx_IMEManagerBase_GetEnabled()
{
    return false;
}
}   // namespace f4m_1422e3390

// @f4 0x1422e3390
// Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::GetHash   sf_hash.h:1160
namespace f4m_1422e33a0 {
int64_t Scaleform_HashNode_GetHash(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 8;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument1);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1422e33a0

// @f4 0x1422e33c0
// Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >::NodeRef::GetHash   sf_hash.h:1141
namespace f4m_1422e33d0 {
namespace Scaleform
{
    template <class T> class FixedSizeHash;
    template <class T> class Ptr;

    namespace GFx
    {
        class Movie;
        class ASIMEManager;
    }

    // Hash table node holding a key, its value and the hash policy. The reference
    // wrapper exposes the hash of the referenced key.
    template <class Key, class Value, class Hash>
    class HashNode
    {
    public:
        class NodeRef
        {
        public:
            Key pKey;

            unsigned __int64 GetHash() const;
        };
    };

    template <class Key, class Value, class Hash>
    unsigned __int64 HashNode<Key, Value, Hash>::NodeRef::GetHash() const
    {
        size_t n = 8;
        unsigned __int64 h = 0x1505;
        do
        {
            --n;
            h = h * 0x1003f + reinterpret_cast<const unsigned char*>(pKey)[n];
        } while (n != 0);
        return h;
    }

    // src: PC_PDB_2019 0x1422e33d0
    template unsigned __int64 HashNode<GFx::Movie*, Ptr<GFx::ASIMEManager>, FixedSizeHash<GFx::Movie*> >::NodeRef::GetHash() const;
}
}   // namespace f4m_1422e33d0

// @f4 0x1422e3650
// Scaleform::GFx::IMEManagerBase::IMECommand   gfx_imemanager.h:190
namespace f4m_1422e3660 {
// Empty stub: returns immediately without touching any state.
void GFx_IMEManagerBase_IMECommand() {
}
}   // namespace f4m_1422e3660

// @f4 0x1422e3690
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scale   sf_hash.h:1238
namespace f4m_1422e36a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEmpty(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1422e36a0

// @f4 0x1422e36a0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scaleform::GFx::   sf_hash.h:505
namespace f4m_1422e36b0 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool HashSetBase_ConstIterator_IsEnd(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1422e36b0

// @f4 0x1422e36c0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scale   sf_hash.h:1239
namespace f4m_1422e36d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEndOfChain(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -1);
}
}   // namespace f4m_1422e36d0

// @f4 0x1422e36d0
// Scaleform::GFx::TextField::IsIMEDisabledFlag   gfx_textfield.h:252
namespace f4m_1422e36e0 {
struct UnkObject_1422e36e0 {
    uint8_t unk00[0xfc];
    uint32_t flags;      
};

uint32_t GFx_TextField_IsIMEDisabledFlag(UnkObject_1422e36e0* obj)
{
    return (obj->flags >> 11) & 1;
}
}   // namespace f4m_1422e36e0

// @f4 0x1422e3730
// Scaleform::GFx::IMEManagerBase::OnCandidateListLoaded   gfx_imemanager.h:422
namespace f4m_1422e3740 {
// Empty stub: returns immediately without touching any state.
void GFx_IMEManagerBase_OnCandidateListLoaded() {
}
}   // namespace f4m_1422e3740

// @f4 0x1422e3740
// Scaleform::GFx::IMEManagerBase::OnCandidateListStyleChanged   gfx_imemanager.h:419
namespace f4m_1422e3750 {
// Empty stub: returns immediately without touching any state.
void GFx_IMEManagerBase_OnCandidateListStyleChanged() {
}
}   // namespace f4m_1422e3750

// @f4 0x1422e3760
// Scaleform::GFx::IMEManagerBase::OnEnableIME   gfx_imemanager.h:441
namespace f4m_1422e3770 {
// Empty stub: returns immediately without touching any state.
void GFx_IMEManagerBase_OnEnableIME() {
}
}   // namespace f4m_1422e3770

// @f4 0x1422e3770
// Scaleform::GFx::IMEManagerBase::OnFinalize   gfx_imemanager.h:408
namespace f4m_1422e3780 {
// Empty stub: returns immediately without touching any state.
void GFx_IMEManagerBase_OnFinalize() {
}
}   // namespace f4m_1422e3780

// @f4 0x1422e37f0
// Scaleform::GFx::IMEManagerBase::OnShutdown   gfx_imemanager.h:389
namespace f4m_1422e3800 {
// Empty stub: returns immediately without touching any state.
void GFx_IMEManagerBase_OnShutdown() {
}
}   // namespace f4m_1422e3800

// @f4 0x1422e3800
// Scaleform::GFx::IMEManagerBase::ProcessIMEMessage   gfx_imemanager.h:193
namespace f4m_1422e3810 {
// Empty stub: returns immediately without touching any state.
void GFx_IMEManagerBase_ProcessIMEMessage() {
}
}   // namespace f4m_1422e3810

// @f4 0x1422e3820
// Scaleform::Hash<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *>,Scaleform::AllocatorGH<Scaleform::GFx::Movie *,2>,Scaleform::Hash   sf_hash.h:1307
namespace f4m_1422e3830 {
void Scaleform_HashSetBase_RemoveAlt();

void Scaleform_Hash_Remove(void)
{
    Scaleform_HashSetBase_RemoveAlt();
    return;
}
}   // namespace f4m_1422e3830

// @f4 0x1422e3890
// Scaleform::GFx::IMEManagerBase::SendLangBarMessage   gfx_imemanager.h:377
namespace f4m_1422e38a0 {
// Empty stub: returns immediately without touching any state.
void GFx_IMEManagerBase_SendLangBarMessage() {
}
}   // namespace f4m_1422e38a0

// @f4 0x1422e3be0
// Scaleform::GFx::IMEManagerBase::SetCompositionString   gfx_imemanager.h:382
namespace f4m_1422e3bf0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool GFx_IMEManagerBase_SetCompositionString()
{
    return false;
}
}   // namespace f4m_1422e3bf0

// @f4 0x1422e3c20
// Scaleform::GFx::IMEManagerBase::SetEnabled   gfx_imemanager.h:277
namespace f4m_1422e3c30 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool GFx_IMEManagerBase_SetEnabled()
{
    return false;
}
}   // namespace f4m_1422e3c30

// @f4 0x1422e3c30
// Scaleform::GFx::ASIMEManager::SetTextFieldPtr   gfx_asimemanager.h:145
namespace f4m_1422e3c40 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};


void GFx_ASIMEManager_SetTextFieldPtr(Object* apArg1, void* apArg2)
{
    apArg1->m80 = apArg2;
}
}   // namespace f4m_1422e3c40

// @f4 0x1422e3da0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Movie *,Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,Scaleform::FixedSizeHash<Scaleform::GFx::Movie *> >,Scaleform::HashNode<Scaleform::GFx::   sf_hash.h:829
namespace f4m_1422e3db0 {
// src: PC_PDB_2019 0x1422e3db0

extern "C" void Scaleform_RefCountImpl_Release(void* p);

namespace Scaleform {
namespace Alg {
uint8_t UpperBit(size_t val);
}

struct AllocInfo {
    uint32_t StatId;
    __forceinline AllocInfo(uint32_t id) : StatId(id) {}
};

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeapAlign(const void* pthis, size_t size, size_t align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info = 0);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int SID>
struct AllocatorLH {
    __forceinline static void* Alloc(const void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    __forceinline static void Free(void* ptr) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
};

template <class T, int SID>
struct AllocatorGH {
    __forceinline static void* Alloc(void*, size_t size) {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        if (ptr) {
            Scaleform_Memory_pGlobalHeap->Free(ptr);
        }
    }
};

template <class T, int SID>
struct AllocatorDH {
    __forceinline static void* Alloc(void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return static_cast<MemoryHeap*>(pheapAddr)->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
};

template <class C>
class Ptr {
public:
    C* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            Scaleform_RefCountImpl_Release(pObject);
        }
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline size_t operator()(const T& data) const {
        size_t size = sizeof(T);
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        size_t hash = 5381;
        while (size > 0) {
            --size;
            hash = hash * 65599 + p[size];
        }
        return hash;
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline size_t operator()(const T& data) const {
        return (size_t)data;
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        __forceinline size_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    enum { HashMinSize = 8 };
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    __forceinline HashSetBase() : pTable(0) {}

    __forceinline Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();

private:
    template <class CRef>
    void add(void* pheapAddr, const CRef& key, size_t hashValue);
    void setRawCapacity(void* pheapAddr, size_t newSize);
};
}

namespace Scaleform { namespace GFx {
class Movie;
class ASIMEManager;
}}

typedef Scaleform::HashNode<
    Scaleform::GFx::Movie*,
    Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,
    Scaleform::FixedSizeHash<Scaleform::GFx::Movie*> > NodeT;
typedef NodeT::NodeHashF HashFT;
typedef Scaleform::AllocatorGH<Scaleform::GFx::Movie*, 2> AllocT;
typedef Scaleform::HashsetCachedNodeEntry<NodeT, HashFT> EntryT;
typedef Scaleform::HashSetBase<NodeT, HashFT, NodeT::NodeAltHashF, AllocT, EntryT> SelfSet;

template <>
void SelfSet::setRawCapacity(void* pheapAddr, size_t newSize) {

    if (newSize == 0) {
        Clear();
        return;
    }
    if (newSize < HashMinSize) {
        newSize = HashMinSize;
    } else {
        newSize = size_t(1) << (Scaleform::Alg::UpperBit(newSize - 1) + 1);
    }
    SelfSet newHash;
    newHash.pTable = static_cast<TableType*>(
        AllocT::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT* e = &E(i);
            if (!e->IsEmpty()) {
                size_t hv = HashFT()(e->Value);
                newHash.add<NodeT>(pheapAddr, e->Value, hv);
                e->Free();
            }
        }
        AllocT::Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_1422e3db0
