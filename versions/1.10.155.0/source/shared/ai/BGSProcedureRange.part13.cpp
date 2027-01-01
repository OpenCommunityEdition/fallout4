#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdlib.h>
#include <type_traits>
#include <stdint.h>
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <smmintrin.h>
#include <tmmintrin.h>
#include <stddef.h>
#include <math.h>
#include <stdio.h>
#include <limits.h>

// @f4 0x14001d340
// BGSProcedureBase::GetParam<BGSPackageDataInt,int>   bgsprocedure.h:192
namespace f4m_14001d340 {
struct Result {
    char pad[0x10];
    uint32_t val;
};
extern Result* BGSProcedureBase_ParameterArray_GetParam(void*, uint32_t, void*, uint32_t);

struct Self { char pad[8]; char a; };
struct Obj { char pad[0x10]; char b; };

uint32_t BGSProcedureBase_GetParam(Self* self, void** pp, uint32_t arg3, uint32_t def)
{
    Obj* obj = (Obj*)*pp;
    void* x = *(void**)((char*)obj + 0x10);
    Result* r = BGSProcedureBase_ParameterArray_GetParam((char*)self + 8, arg3, x, def);
    if (r)
        return r->val;
    return def;
}
}   // namespace f4m_14001d340

// @f4 0x14001d870
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entr   bstbtree.h:507
namespace f4m_14001d870 {
struct Chunk {
    char pad[0x40];
    Chunk* next;
    char pad2[0x20];
    uint32_t zero;
};
struct S {
    uint32_t a;
    uint32_t count;
    Chunk* cur;
    Chunk* free;
};
extern Chunk* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t);
extern void BSTBTreePolicy_InsertEntry(S*, Chunk**, void*, void*, void*, bool);

void BSTBTreePolicy_InsertEntryAtRoot(S* self, void* a, void* b, void* c, bool d)
{
    if (self->cur == nullptr) {
        Chunk* chunk;
        if (self->free) {
            chunk = self->free;
            self->free = chunk->next;
        } else {
            chunk = BSTObjectArenaHeapAlloc_Allocate(self, 0x80);
            self->count += 4;
        }
        chunk->zero = 0;
        self->cur = chunk;
        chunk->next = nullptr;
    }
    BSTBTreePolicy_InsertEntry(self, &self->cur, a, b, c, d);
}
}   // namespace f4m_14001d870

// @f4 0x14001d910
// IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTEventSink<MovementMessageUpdateRequestImmediate> *>,BSTArrayH   bstarrayalg.h:305
namespace f4m_14001d910 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14001d910

// @f4 0x14001d970
// IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate> *>   bstarrayalg.h:310
namespace f4m_14001d970 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14001d970

// @f4 0x14001d9d0
// IsInArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHea   bstarrayalg.h:305
namespace f4m_14001d9d0 {
struct SearchArray
{
    uint32_t* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool IsInArray_3(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_14001d9d0

// @f4 0x14001da30
// IsInArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:310
namespace f4m_14001da30 {
struct Arr {
    int* data;
    char pad[8];
    uint32_t size;
};

bool IsInArray_4(Arr* self, int* value)
{
    int n = (int)self->size;
    int found = -1;
    uint32_t i = 0;
    uint64_t idx = 0;
    if (n == 0)
        goto done;
    do {
        if (found != -1)
            break;
        if (self->data[idx] == *value)
            found = (int)i;
        ++i;
        ++idx;
    } while (i < (uint32_t)n);
done:
    return found != -1;
}
}   // namespace f4m_14001da30

// @f4 0x14001de00
// BGSLoadGameBuffer::LoadFormID<Actor>   bgsloadgamebuffer.h:123
namespace f4m_14001de00 {
extern bool BGSLoadGameBuffer_LoadFormID_2(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char DAT_1436cc750;
extern char DAT_1436cb140;

bool BGSLoadGameBuffer_LoadFormID_3(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID_2(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* casted = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436cc750, 0);
    *out = casted;
    return ok;
}
}   // namespace f4m_14001de00

// @f4 0x14001dfa0
// BSPathingStreamRead::Read<BSPathingLocation>   bspathingstream.h:122
namespace f4m_14001dfa0 {
void BSPathingLocation_Read(void* object, void* source);

bool BSPathingStreamRead_Read(void* first, void* second)
{
    BSPathingLocation_Read(second, first);
    return true;
}
}   // namespace f4m_14001dfa0

// @f4 0x14001e1d0
// BGSSaveGameBuffer::SaveFormID<Actor,BSUntypedPointerHandle<21,5> >   bgssavegamebuffer.h:139
namespace f4m_14001e1d0 {
// addr: 0x140c5e2b0
// src: reasoned (BGSSaveGameBuffer::SaveFormID for a Hazard handle; BSHandleRefObject refcount)

struct BSHandleRefObject_140c5e2b0 {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;                          // 0x08
};

struct Hazard_140c5e2b0 {
    char pad00[0x20];
    BSHandleRefObject_140c5e2b0 handleRefObject; // 0x20
};

struct BGSSaveGameBuffer_140c5e2b0;

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* handle, Hazard_140c5e2b0** smartPointer) throw();
void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer_140c5e2b0* buffer, const Hazard_140c5e2b0* form, uint32_t flags) throw();

void BGSSaveGameBuffer_SaveFormID_2(BGSSaveGameBuffer_140c5e2b0* buffer, uint32_t* handle, uint32_t flags)
{
    Hazard_140c5e2b0* hazard = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &hazard);
    BGSSaveGameBuffer_SaveFormID(buffer, hazard, flags);
    if (hazard)
    {
        BSHandleRefObject_140c5e2b0* ref = &hazard->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14001e1d0

// @f4 0x14001e240
// BGSSaveGameBuffer::SaveSimpleData<int>   bgssavegamebuffer.h:147
namespace f4m_14001e240 {
// A growable byte buffer: makes room for one more 32-bit word and stores it.
// src: reasoned name (byte buffer writer)

struct ByteBuffer {
    void* vtable;        // 0x00
    char* data;          // 0x08
    uint32_t size;       // 0x10
    uint32_t position;   // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t newSize);

void BGSSaveGameBuffer_SaveSimpleData(ByteBuffer* buffer, uint32_t value)
{
    uint32_t newPosition = buffer->position + 4;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->position) = value;
    buffer->position = newPosition;
}
}   // namespace f4m_14001e240

// @f4 0x14001e290
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::Search<BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObject   bstbtree.h:966
namespace f4m_14001e290 {
// A key that compares by the value BSFixedString_QString reads from it.
struct MapKey
{
	unsigned long long m_handle;

	unsigned long long BSFixedString_QString() const;
};

struct MapEntry
{
	MapKey m_key;
	void* m_value;
};

// B-tree node: up to four sorted entries, five children, the entry count.
struct MapNode
{
	MapEntry m_entries[4];
	MapNode* m_children[5];
	unsigned int m_count;

	bool BSTBTreePolicy_Search(const MapKey& a_key, void**& a_result);
};

bool MapNode::BSTBTreePolicy_Search(const MapKey& a_key, void**& a_result)
{
	MapNode* node = this;
	do
	{
		unsigned int count = node->m_count;
		unsigned int low = 0;
		unsigned int high = count;
		while (low < high)
		{
			unsigned int mid = (high + low) >> 1;
			unsigned long long key = a_key.BSFixedString_QString();
			if (key <= node->m_entries[mid].m_key.BSFixedString_QString())
				high = mid;
			else
				low = mid + 1;
		}
		if (high < count && node->m_entries[high].m_key.m_handle == a_key.m_handle)
		{
			*a_result = node->m_entries[high].m_value;
			return true;
		}
		node = node->m_children[high];
	} while (node);
	return false;
}
}   // namespace f4m_14001e290

// @f4 0x14001e650
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObj   bstbtree.h:251
namespace f4m_14001e650 {
extern "C" void BSTBTreePolicy_InsertEntryAtRoot(void*, void*, void*, void*, bool);

void BSTBTreePolicy_SetAtImpl(void* a, void* b, void* c, void* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_14001e650

// @f4 0x14001e7b0
// BSPathingStreamWrite::Write<BSPathingLocation>   bspathingstream.h:215
namespace f4m_14001e7b0 {
extern "C" void BSPathingLocation_Write(void*, void*);

bool BSPathingStreamWrite_Write(void* a, void* b)
{
    BSPathingLocation_Write(b, a);
    return true;
}
}   // namespace f4m_14001e7b0

// @f4 0x14001f3e0
// SettingCollectionMap<Setting>::Entry::Entry   setting.h:603
namespace f4m_14001f3e0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

struct Source
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void BSFixedString_ctor_2(Object* object, Source* source);

Object* SettingCollectionMap_Entry_ctor(Object* object, Source* source)
{
    BSFixedString_ctor_2(object, source);
    object->unknown008 = source->unknown008;
    return object;
}
}   // namespace f4m_14001f3e0

// @f4 0x14001f410
// SettingCollectionMap<Setting>::Entry::Entry   setting.h:595
namespace f4m_14001f410 {
extern "C" void BSFixedString_ctor_3(void*);
struct S { char pad[8]; void* f8; };
S* SettingCollectionMap_Entry_ctor_2(S* self)
{
    BSFixedString_ctor_3(self);
    self->f8 = nullptr;
    return self;
}
}   // namespace f4m_14001f410

// @f4 0x14001f430
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::EntryAccum::EntryAccum   bstbtree.h:135
namespace f4m_14001f430 {
extern "C" void BSFixedString_ctor_3(void*);
struct S { char pad[8]; void* f8; void* f10; };
S* BSTBTreePolicy_EntryAccum_ctor(S* self)
{
    BSFixedString_ctor_3(self);
    self->f8 = nullptr;
    self->f10 = nullptr;
    return self;
}
}   // namespace f4m_14001f430

// @f4 0x140020310
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::EntryAccum::~EntryAccum   bstbtree.h:142
namespace f4m_140020310 {
extern "C" void BSFixedString_dtor(void* self);
// src: PC_PDB_2019 0x140020310
void BSTBTreePolicy_EntryAccum_dtor(void* self) { BSFixedString_dtor(self); }
}   // namespace f4m_140020310

// @f4 0x140020650
// NiPointer<Actor>::operator=   nismartpointer.h:155
namespace f4m_140020650 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* NiPointer_op_assign(RefObject* rhs);
};

PtrHolder* PtrHolder::NiPointer_op_assign(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_140020650

// @f4 0x1400207e0
// SettingCollectionMap<Setting>::Entry::operator=   setting.h:605
namespace f4m_1400207e0 {
void BSFixedString_op_assign_2(void*, void*);

struct Obj { char pad[8]; void* field8; };

Obj* SettingCollectionMap_Entry_op_assign(Obj* self, Obj* src)
{
    BSFixedString_op_assign_2(self, src);
    self->field8 = src->field8;
    return self;
}
}   // namespace f4m_1400207e0

// @f4 0x140020810
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::EntryAccum::operator=   bstbtree.h:144
namespace f4m_140020810 {
void BSFixedString_op_assign_2(void*, void*);

struct Obj { char pad[8]; void* field8; void* field10; };

Obj* BSTBTreePolicy_EntryAccum_op_assign(Obj* self, Obj* src)
{
    BSFixedString_op_assign_2(self, src);
    self->field8 = src->field8;
    self->field10 = src->field10;
    return self;
}
}   // namespace f4m_140020810

// @f4 0x140022270
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_140022270 {
extern "C" {
    void BSFixedString_dtor();
    __declspec(dllimport) int memcpy_s(void* dest, uint64_t destSize, const void* src, uint64_t count);
}

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(char* dst, char* src, uint32_t count)
{
    BSFixedString_dtor();
    memcpy_s(dst, 0x10, src + (uint64_t)count * 16, 0x10);
    uint32_t idx = count + 1;
    *(uint64_t*)(dst + 0x10) = *(uint64_t*)(src + (uint64_t)idx * 8 + 0x40);
}
}   // namespace f4m_140022270

// @f4 0x140023740
// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer   bspointerhandlemanager.h:460
namespace f4m_140023740 {
// src: PC_PDB_2019 0x140023740

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_HandleEntries_2[];

// Owns the slot table BSPointerHandleManager_HandleEntries_2; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(Handle& aHandle, NiPointer<Actor>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_HandleEntries_2[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<Actor*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace f4m_140023740

// @f4 0x1400247e0
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_1400247e0 {
struct PoolEntry
{
    PoolEntry*& NextFree()
    {
        return *reinterpret_cast<PoolEntry**>(reinterpret_cast<uint8_t*>(this) + 0x40);
    }

    uint32_t& UsedCount()
    {
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x68);
    }
};

struct EntryPool
{
    uint32_t allocationFlags;
    uint32_t allocatedUnits;
    void* blocks;
    PoolEntry* freeList;
};

PoolEntry* BSTObjectArenaHeapAlloc_Allocate(EntryPool* pool, size_t size);

PoolEntry* BSTBTreePolicy_NewNode(EntryPool* pool)
{
    PoolEntry* entry = pool->freeList;
    if (entry)
    {
        pool->freeList = entry->NextFree();
    }
    else
    {
        entry = BSTObjectArenaHeapAlloc_Allocate(pool, 0x80);
        pool->allocatedUnits += 4;
    }

    entry->NextFree() = 0;
    entry->UsedCount() = 0;
    return entry;
}
}   // namespace f4m_1400247e0

// @f4 0x140024da0
// BSPathingStream::Trait<float>::Read   bspathingstream.h:314
namespace f4m_140024da0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void BSPathingStream_Trait_Read(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_140024da0

// @f4 0x140024db0
// BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> >::Read   bspathingstream.h:326
namespace f4m_140024db0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};


void BSPathingStream_Trait_Read_2(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s13();
    return;
}
}   // namespace f4m_140024db0

// @f4 0x140024dc0
// BSPathingStream::Trait<BSPathingLocation>::Read   bspathingstream.h:69
namespace f4m_140024dc0 {
void BSPathingLocation_Read(void*, void*);

bool BSPathingStream_Trait_Read_3(void* a, void* b)
{
    BSPathingLocation_Read(b, a);
    return true;
}
}   // namespace f4m_140024dc0

// @f4 0x140025e20
// SettingCollectionMap<Setting>::Entry::Set   setting.h:611
namespace f4m_140025e20 {
extern "C" void BSFixedString_op_assign_2(void* a, void* b);

void SettingCollectionMap_Entry_Set(void* self, void* a, void* b)
{
    BSFixedString_op_assign_2(self, a);
    *(void**)((char*)self + 8) = b;
}
}   // namespace f4m_140025e20

// @f4 0x1400268e0
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_1400268e0 {
// src: Fallout 4 executable; shifts two overlapping ranges one element forward.
void ShiftInsertRanges(uint8_t* base, uint32_t index, uint32_t endIndex)
{
    const uint32_t count = endIndex - index;
    if (count != 0) {
        const size_t firstBytes = static_cast<size_t>(count) * 16;
        const size_t start = index;
        uint8_t* const first = base + start * 16;
        memmove_s(first + 16, firstBytes, first, firstBytes);

        const size_t secondBytes = static_cast<size_t>(count) * 8;
        const uint8_t* const second = (base + 0x48) + start * 8;
        memmove_s(base + (start + 10) * 8, secondBytes, second, secondBytes);
    }
}
}   // namespace f4m_1400268e0

// @f4 0x140026c80
// BSPathingStream::Trait<BSPathingLocation>::Write   bspathingstream.h:64
namespace f4m_140026c80 {
bool BSPathingLocation_Write(void*, void*);

bool BSPathingStream_Trait_Write(void* a, void* b)
{
    BSPathingLocation_Write(b, a);
    return true;
}
}   // namespace f4m_140026c80
