#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>
#include <atomic>

// @f4 0x141c26df0
// BSAnimNoteListener::BSAnimNoteListener   bsanimnotelistener.cpp:31
namespace f4m_141c26e00 {
void* NiMalloc_f(size_t bytes);      // NiAlloc

namespace BSAnimNoteListener
{
    struct BSAnimReceiverType;
}

// src: RTTI (vtable ??_7?$NiTMallocInterface@...)
template <class T>
class NiTMallocInterface
{
};

// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray() throw()
    {
        maxSize = 0;
        base = 0;
        size = 0;
        growBy = 1;
        usedSize = 0;
    }
    virtual ~NiTArray() {}

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray() throw()
        : NiTArray<T, NiTMallocInterface<T> >()
    {
    }
    virtual ~NiTPrimitiveArray() {}
};

typedef NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType*> Array_141c26e00;

Array_141c26e00* BSAnimNoteListener_ctor(Array_141c26e00* self)
{
    self->Array_141c26e00::NiTPrimitiveArray();
    return self;
}
}   // namespace f4m_141c26e00

// @f4 0x141c26e20
// BSAnimNoteListener::~BSAnimNoteListener   bsanimnotelistener.cpp:35
namespace f4m_141c26e30 {
extern unsigned char DAT_142e1ee38[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void NiFree_f(__int64);

void BSAnimNoteListener_dtor(__int64 obj)
{
    unsigned int value;
    __int64 count;
    unsigned int value2;
    __int64 value3;
    __int64 value4;
    __int64 ptr;
    __int64 value5;
    value = *(unsigned short*)((char*)obj + 0x12);
    if (value != 0) {
        count = value;
        do {
            value2 = *(unsigned short*)((char*)obj + 0x12);
            if ((unsigned short)value2 == 0) {
                value3 = 0;
                goto done;
            }
            value4 = (unsigned int)(unsigned short)((unsigned short)value2 - 1);
            ptr = *(__int64*)((char*)obj + 8);
            *(unsigned short*)((char*)obj + 0x12) = (unsigned short)value4;
            value3 = *(__int64*)((char*)ptr + value4 * 8);
            *(__int64*)((char*)ptr + value4 * 8) = 0;
            if (value3 != 0) {
                *(unsigned short*)((char*)obj + 0x14) += (unsigned short)65535;
            }
            done:
            if (*(int*)DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
            }
            MemoryManager_Deallocate((__int64)DAT_1438cc980, value3, 0);
            --count;
        } while (count != 0);
    }
    value5 = *(__int64*)((char*)obj + 8);
    *(__int64*)obj = (__int64)DAT_142e1ee38;
    NiFree_f(value5);
}
}   // namespace f4m_141c26e30

// @f4 0x141c26ef0
// BSAnimNoteListener::Register   bsanimnotelistener.cpp:50
namespace f4m_141c26f00 {
class BSAnimNoteListener;

class IBSAnimNoteReceiver
{
public:
    virtual ~IBSAnimNoteReceiver();
};

namespace BSAnimNote
{
enum AnimNoteType
{
    kAnimNoteType_None = 0
};
}

class MemoryManager
{
    friend class BSAnimNoteListener;

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);

public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abClear);
};

extern "C"
{
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
}

template <class T>
class NiTMallocInterface
{
};

template <class T, class Alloc>
class NiTArray
{
public:
    void SetSize(unsigned int auiNewSize);

    void* m_pkAllocator;
    T* m_pBase;
    unsigned short usSize;
    unsigned short usUsed;
    unsigned short usActive;
    unsigned short usGrowBy;
};

class BSAnimNoteListener
{
public:
    struct BSAnimReceiverType
    {
        BSAnimNote::AnimNoteType eType;
        IBSAnimNoteReceiver* pkReceiver;
    };

    NiTArray<BSAnimReceiverType*, NiTMallocInterface<BSAnimReceiverType*> > ReceiverA;

    bool Register(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver* apReceiver);
};

bool BSAnimNoteListener::Register(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver* apReceiver) // src: PC_PDB_2019 0x141c26f00
{
    int iFound = -1;
    unsigned int uiIndex = 0;
    unsigned int uiUsed = ReceiverA.usUsed;

    if (uiUsed)
    {
        BSAnimReceiverType** ppkReceiver = ReceiverA.m_pBase;
        for (; uiIndex < uiUsed; ++uiIndex)
        {
            BSAnimReceiverType* pkReceiver = *ppkReceiver;
            if (pkReceiver->eType == aeType && pkReceiver->pkReceiver == apReceiver)
                iFound = (int)uiIndex;
            ++ppkReceiver;
        }
        if (iFound != -1)
            return false;
    }

    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);

    BSAnimReceiverType* pkNew = (BSAnimReceiverType*)DAT_1438cc980.Allocate(sizeof(BSAnimReceiverType), 0, false);
    if (pkNew)
    {
        pkNew->eType = aeType;
        pkNew->pkReceiver = apReceiver;
    }
    else
        pkNew = nullptr;

    unsigned int uiOld = ReceiverA.usUsed;
    if (uiOld >= (unsigned int)ReceiverA.usSize)
        ReceiverA.SetSize(uiOld + ReceiverA.usGrowBy);

    unsigned int uiNewUsed = ReceiverA.usUsed;
    if (uiOld >= uiNewUsed)
    {
        ReceiverA.usUsed = (unsigned short)(uiOld + 1);
        if (pkNew)
            ++ReceiverA.usActive;
    }
    else
    {
        if (pkNew)
        {
            if (ReceiverA.m_pBase[uiOld] == nullptr)
                ++ReceiverA.usActive;
        }
        else if (ReceiverA.m_pBase[uiOld] != nullptr)
            --ReceiverA.usActive;
    }

    ReceiverA.m_pBase[uiOld] = pkNew;
    return false;
}
}   // namespace f4m_141c26f00

// @f4 0x141c27010
// BSAnimNoteListener::Unregister   bsanimnotelistener.cpp:66
namespace f4m_141c27020 {
struct IBSAnimNoteReceiver {};

namespace BSAnimNote
{
enum AnimNoteType : int {};
}

struct BSAnimReceiverType
{
    BSAnimNote::AnimNoteType type;
    uint32_t pad04;
    IBSAnimNoteReceiver* receiver;
};

struct NiTPrimitiveArrayReceiver
{
    uint8_t pad00[8];
    BSAnimReceiverType** entries;
    uint16_t pad10;
    uint16_t count;
    uint16_t esize;
};

struct BSAnimNoteListener
{
    NiTPrimitiveArrayReceiver ReceiverA;

    bool Unregister(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver* apReceiver);
};

extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
}

void MemoryManager_UpdateInitState(void* pool, unsigned* initState);
void MemoryManager_Deallocate(void* pool, void* block, bool freeBlock);
void NiTArray_Compact(BSAnimNoteListener* array);

// src: PC_PDB_2019 0x141c27020
bool BSAnimNoteListener::Unregister(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver* apReceiver)
{
    uint32_t count = ReceiverA.count;
    uint32_t index = 0xffffffff;
    uint32_t i = 0;
    void* removed = 0;

    if (count != 0)
    {
        BSAnimReceiverType** entries = ReceiverA.entries;
        for (; i < count; ++i, ++entries)
        {
            BSAnimReceiverType* entry = *entries;
            if (entry->type == aeType && entry->receiver == apReceiver)
                index = i;
        }

        if (index == 0xffffffff)
            return false;

        std::atomic_signal_fence(std::memory_order_seq_cst);
        if (index < count)
        {
            BSAnimReceiverType* ptr = ReceiverA.entries[index];
            ReceiverA.entries[index] = 0;
            if (ptr != nullptr)
                --ReceiverA.esize;
            uint32_t last = static_cast<uint16_t>(ReceiverA.count - 1);
            if (index == last)
                ReceiverA.count = last;
            removed = ptr;
        }

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, removed, false);
        NiTArray_Compact(this);
        return true;
    }

    return false;
}
}   // namespace f4m_141c27020

// @f4 0x141c270f0
// BSAnimNoteListener::UnregisterAll   bsanimnotelistener.cpp:84
namespace f4m_141c27100 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Pool_141c27100 {
    char pad0[8];
    void** slots;       // 0x08
    uint16_t pad10;
    uint16_t count;     // 0x12
    uint16_t used;      // 0x14

    void* Pop() throw()
    {
        void* item;
        if (count == 0) {
            item = 0;
        } else {
            --count;
            item = slots[count];
            slots[count] = 0;
            if (item)
                --used;
        }
        return item;
    }

    bool BSAnimNoteListener_UnregisterAll();
};

bool Pool_141c27100::BSAnimNoteListener_UnregisterAll()
{
    uint32_t c = count;
    if (c) {
        size_t n = c;
        do {
            void* item = Pop();
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(item, false);
        } while (--n);
        return true;
    }
    return false;
}
}   // namespace f4m_141c27100

// @f4 0x141c271b0
// BSAnimNoteListener::Update   bsanimnotelistener.cpp:123
namespace f4m_141c271c0 {
class DispatchInterface141c271c0_39 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

void BSAnimNoteListener_Update(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value231 = *reinterpret_cast<const uint16_t*>(arg1 + 0x12);
    if (static_cast<uint16_t>(0) >= value231) {
        return;
    } else {
        uint32_t loopValue1 = 0;
        for (;;) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value321 + (static_cast<uint64_t>(loopValue1) * 8));
            const uint32_t value401 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
            const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value361);
            if (!(value431 != value401)) {
                const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value361 + 0x8);
                const uint64_t value541 = *reinterpret_cast<const uint64_t*>(value471);
                reinterpret_cast<DispatchInterface141c271c0_39*>(value471)->Invoke(arg2);
            }
            const uint16_t value601 = *reinterpret_cast<const uint16_t*>(arg1 + 0x12);
            loopValue1 = (loopValue1 + 1);
            if (loopValue1 < static_cast<uint32_t>(value601)) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_141c271c0

// @f4 0x141c27250
// NiTArray<BSAnimNoteListener::BSAnimReceiverType *,NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *> >::NiTArray<BSAnimNoteListener::BSAnimReceiverType *,NiTMallocInterface<BSAnimNoteListene   nitarray.inl:19
namespace f4m_141c27260 {
// NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>> (Gamebryo array of 8-byte BSAnimNoteListener::BSAnimReceiverType* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_BSAnimNoteListenerBSAnimReceiverType {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>> (src: RTTI)
extern const void* const DAT_142e1ee38[];
// NiTMallocInterface allocation
void* NiMalloc_f(size_t bytes);

// src: RTTI: constructor of NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>>(maxSize, growBy)
NiTArray_BSAnimNoteListenerBSAnimReceiverType* ConstructNiTArray_BSAnimNoteListenerBSAnimReceiverType(NiTArray_BSAnimNoteListenerBSAnimReceiverType* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e1ee38;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc_f(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141c27260

// @f4 0x141c272a0
// NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType *>::NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType *>   nitarray.inl:471
namespace f4m_141c272b0 {
// NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType*>, a NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_BSAnimNoteListenerBSAnimReceiverType {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<BSAnimNoteListener::BSAnimReceiverType*, NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType*>> base and of NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType*> (src: RTTI)
extern const void* const DAT_142e1ee38[];
extern const void* const DAT_142e1ee48[];
// NiTMallocInterface allocation
void* NiMalloc_f(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_BSAnimNoteListenerBSAnimReceiverType* ConstructNiTPrimitiveArray_BSAnimNoteListenerBSAnimReceiverType(NiTPrimitiveArray_BSAnimNoteListenerBSAnimReceiverType* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e1ee38;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc_f(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142e1ee48;
    return array;
}
}   // namespace f4m_141c272b0

// @f4 0x141c27350
// NiTArray<BSAnimNoteListener::BSAnimReceiverType *,NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *> >::`scalar deleting destructor'
namespace f4m_141c27360 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e1ee38;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_f(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_destructor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e1ee38;
    NiFree_f(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c27360

// @f4 0x141c273c0
// NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType *>::`scalar deleting destructor'
namespace f4m_141c273d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e1ee38;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_f(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTPrimitiveArray_scalar_deleting_destructor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e1ee38;
    NiFree_f(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c273d0

// @f4 0x141c27430
// NiTArray<BSAnimNoteListener::BSAnimReceiverType *,NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *> >::Add   nitarray.inl:203
namespace f4m_141c27440 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void NiTArray_SetSize(Object* object, uint32_t count, uint16_t capacity);
void NiTArray_SetAt(Object* object, uint32_t count, void* source);

uint32_t NiTArray_Add(Object* object, void* source)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        NiTArray_SetSize(object, count + object->unknown016, capacity);
    NiTArray_SetAt(object, count, source);
    return count;
}
}   // namespace f4m_141c27440

// @f4 0x141c27490
// NiTArray<BSAnimNoteListener::BSAnimReceiverType *,NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *> >::Compact   nitarray.inl:400
namespace f4m_141c274a0 {
void* NiMalloc(unsigned long long size);
void NiFree(void* p);
struct BSAnimReceiverType;
class NiTArrayRecv
{
public:
    char unk00[8];
    BSAnimReceiverType** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    void NiTArray_Compact();
};
// src: PC_PDB_2019 0x141c274a0
void NiTArrayRecv::NiTArray_Compact()
{
    unsigned short usE = m_usESize;
    unsigned short usS = m_usSize;
    if (usE == usS)
        return;
    if (usE != 0)
    for (unsigned short i = 0, usDest = 0; i < m_usSize; i++)
    {
        BSAnimReceiverType* e = m_pBase[i];
        if (e)
        {
            if (m_pBase[usDest] != e)
                m_pBase[usDest] = e;
            usDest++;
        }
    }
    unsigned short usNew = m_usESize;
    BSAnimReceiverType** pOld = m_pBase;
    m_usSize = usNew;
    m_usMaxSize = usNew;
    if (usNew > 0)
    {
        m_pBase = (BSAnimReceiverType**)NiMalloc(usNew * sizeof(void*));
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = pOld[i];
    }
    else
    {
        m_pBase = 0;
    }
    NiFree(pOld);
}
}   // namespace f4m_141c274a0

// @f4 0x141c27640
// NiTArray<BSAnimNoteListener::BSAnimReceiverType *,NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *> >::SetAt   nitarray.inl:151
namespace f4m_141c27650 {
// Stores a pointer into a slot of a sparse pointer array, growing the used size and keeping the occupied count.

struct SlotArray
{
    void*           owner;
    void**          slots;
    unsigned short  capacity;
    unsigned short  size;
    unsigned short  occupied;
};

void NiTArray_SetAt(SlotArray* array, unsigned int index, void** value)
{
    if (index >= array->size) {
        array->size = (unsigned short)(index + 1);
        if (*value) {
            ++array->occupied;
        }
    } else if (*value) {
        if (!array->slots[index]) {
            ++array->occupied;
        }
    } else if (array->slots[index]) {
        --array->occupied;
    }
    array->slots[index] = *value;
}
}   // namespace f4m_141c27650

// @f4 0x141c276b0
// NiTArray<BSAnimNoteListener::BSAnimReceiverType *,NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *> >::SetAtGrow   nitarray.inl:189
namespace f4m_141c276c0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_SetSize(Object* object, uint32_t index);
void NiTArray_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        NiTArray_SetSize(object, object->offset + index);
    }
    NiTArray_SetAt(object, index, context);
    return index;
}
}   // namespace f4m_141c276c0

// @f4 0x141c27700
// NiTArray<BSAnimNoteListener::BSAnimReceiverType *,NiTMallocInterface<BSAnimNoteListener::BSAnimReceiverType *> >::SetSize   nitarray.inl:77
namespace f4m_141c27710 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct NiTArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_f(size_t size);
void NiFree_f(void* memory);

void NiTArray_SetSize(NiTArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_f(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_f(oldData);
}
}   // namespace f4m_141c27710
