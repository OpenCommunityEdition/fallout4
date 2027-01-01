#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <type_traits>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "NiExtraData.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include <cstring>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x1402ba1d0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<Ni   bstbtree.h:507
namespace f4m_1402ba1e0 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_3(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_3(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1402ba1e0

// @f4 0x1402bd200
// NiPointer<bhkNPCollisionObject>::operator=   nismartpointer.h:143
namespace f4m_1402bd210 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_4(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_1402bd210

// @f4 0x1402bd280
// BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry::operator=   bstscrapset.h:33
namespace f4m_1402bd290 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** BSTScrapSet_Entry_op_assign(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_1402bd290

// @f4 0x1402bd2c0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::operator=   bstbtree.h:144
namespace f4m_1402bd2d0 {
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
// A reference-counted pointer and a pointer-sized value; BSTBTreePolicy_EntryAccum_op_assign is its copy assignment: the pointer as a counted
// assignment written out (new reference taken before the old one is dropped), then the value.
struct PointerWithValuebd2d0
{
	NiPointer<NiRefObject> m_object;  // 00
	void*                  m_value;   // 08

	PointerWithValuebd2d0& BSTBTreePolicy_EntryAccum_op_assign(const PointerWithValuebd2d0& a_source);
};

PointerWithValuebd2d0& PointerWithValuebd2d0::BSTBTreePolicy_EntryAccum_op_assign(const PointerWithValuebd2d0& a_source)
{
	NiRefObject* object = a_source.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
	return *this;
}
}   // namespace f4m_1402bd2d0

// @f4 0x1402bdf70
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_1402bdf80 {
struct BoundObject
{
    virtual ~BoundObject();
    virtual void DeleteThis();

    long references;
};

struct BindingSlots
{
    BoundObject* objects[6];
    void* contexts[7];
};

struct ObjectBinding
{
    BoundObject* object;
    void* context;

    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(const BindingSlots& source, uint32_t index);
};

void ObjectBinding::BSTBTreePolicy_EntryAccum_AdoptNodeEntry(const BindingSlots& source, uint32_t index)
{
    BoundObject* previous = object;
    if (previous && !_InterlockedDecrement(&previous->references))
        previous->DeleteThis();

    memcpy_s(&object, sizeof(object), &source.objects[index], sizeof(object));
    context = source.contexts[index + 1];
}
}   // namespace f4m_1402bdf80

// @f4 0x1402bf4d0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_1402bf4e0 {
// BSTBTreePolicy_MoveToNode: copies count items from one block to another, from and to the given indices, in both of the block's
// parallel arrays of seven 8-byte items. The block is a private stand-in; the item type is known only by its width.

struct ItemBlock
{
    uint64_t first[7];
    uint64_t second[7];
};

void BSTBTreePolicy_MoveToNode(ItemBlock* target, uint32_t targetIndex, const ItemBlock* source, uint32_t sourceIndex,
                   uint32_t count)
{
    if (count)
    {
        size_t size = count * sizeof(uint64_t);
        memcpy_s(&target->first[targetIndex], size, &source->first[sourceIndex], size);
        memcpy_s(&target->second[targetIndex], size, &source->second[sourceIndex], size);
    }
}
}   // namespace f4m_1402bf4e0

// @f4 0x1402bf5d0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_1402bf5e0 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1402bf5e0

// @f4 0x1402c0720
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_1402c0730 {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* destination, uint64_t destinationSize, const void* source, uint64_t count);

void BSTBTreePolicy_ShiftRight(uint64_t* elements, uint32_t index, uint32_t count)
{
    uint32_t remaining = count - index;
    if (remaining == 0)
        return;
    uint64_t size = (uint64_t)remaining * 8;
    memmove_s(elements + index + 1, size, elements + index, size);
    memmove_s(elements + index + 8, size, elements + index + 7, size);
}
}   // namespace f4m_1402c0730
