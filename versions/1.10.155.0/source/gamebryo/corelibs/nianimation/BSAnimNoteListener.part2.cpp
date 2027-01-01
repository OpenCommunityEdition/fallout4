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
