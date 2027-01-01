#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <stdint.h>
#include <emmintrin.h>
#include <new>
#include "Setting.h"
#include "NiRefObject.h"
#include <windows.h>
#include "MemoryManager.h"
#include <atomic>
#include <stddef.h>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSSimpleList.h"
#include <stdlib.h>
#include <math.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ae4250
// BSGameSound::GetBeamEnd   bsgamesound.h:306
namespace f4m_141ae4260 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* BSGameSound_GetBeamEnd(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_141ae4260

// @f4 0x141ae4b50
// BSGameSound::GetSoundType   bsgamesound.h:253
namespace f4m_141ae4b60 {
struct Obj {
    char m_pad[0x94];
    int m_value;
};

int BSGameSound_GetSoundType(Obj* self) { return self->m_value; }
}   // namespace f4m_141ae4b60

// @f4 0x141ae4b60
// BSGameSound::GetStaticAttenuation   bsgamesound.h:277
namespace f4m_141ae4b70 {
// BSGameSound_GetStaticAttenuation: returns the 16-bit value at +0xB4.
// src: reasoned (name unknown)
struct Object_141ae4b70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint32_t unkB0;  // B0
    uint16_t value;  // B4

    uint16_t BSGameSound_GetStaticAttenuation();
};

uint16_t Object_141ae4b70::BSGameSound_GetStaticAttenuation()
{
    return value;
}
}   // namespace f4m_141ae4b70

// @f4 0x141ae4b70
// BSGameSound::GetSystemAttenuation   bsgamesound.h:287
namespace f4m_141ae4b80 {
struct Object_141ae4b80
{
    uint16_t BSGameSound_GetSystemAttenuation() const;

    uint8_t unk00[0xB6];
    uint16_t value; // 0xB6
};

// Returns the field at 0xB6.
uint16_t Object_141ae4b80::BSGameSound_GetSystemAttenuation() const
{
    return value;
}
}   // namespace f4m_141ae4b80

// @f4 0x141ae4b80
// BSAudioListener::GetTopOrientation   bsaudiolistener.h:60
namespace f4m_141ae4b90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSAudioListener_GetTopOrientation(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_141ae4b90

// @f4 0x141ae4ba0
// BSISoundOutputModel::GetUseSoSDelay   bsisoundoutputmodel.h:65
namespace f4m_141ae4bb0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void BSISoundOutputModel_GetUseSoSDelay(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s6();
    return;
}
}   // namespace f4m_141ae4bb0

// @f4 0x141ae4bf0
// BSGameSound::HasBeenOpened   bsgamesound.h:153
namespace f4m_141ae4c00 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_HasBeenOpened() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::BSGameSound_HasBeenOpened() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_141ae4c00

// @f4 0x141ae4c00
// BSGameSound::HasPlayed   bsgamesound.h:209
namespace f4m_141ae4c10 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_HasPlayed() const;
};

// The 1-bit field at bit 8.
uint32_t Flags::BSGameSound_HasPlayed() const
{
    return (bits >> 8) & 1;
}
}   // namespace f4m_141ae4c10

// @f4 0x141ae53f0
// BSTArray<unsigned int,BSScrapArrayAllocator>::Insert   bstarray.inl:763
namespace f4m_141ae5400 {
// Hands out array blocks from the thread's scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase with the insert entry point (not in the shared header yet).
struct BSTArrayBaseInsert : BSTArrayBase {
    // Opens a gap of one item at index, growing the block through the functor when needed.  src: modding community
    bool BSTArrayBase_InsertUninitialized(const IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBaseInsert {
public:
    bool Insert(uint32_t aiIndex, T&& amValue);
};

// Inserts amValue at aiIndex.  src: PC_PDB_2019 0x141ae5400
template <class T, class Allocator>
bool BSTArray<T, Allocator>::Insert(uint32_t aiIndex, T&& amValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    bool inserted = this->BSTArrayBase_InsertUninitialized(functor, this->data, this->capacity, aiIndex, sizeof(T));
    if (inserted)
        new (static_cast<T*>(this->data) + aiIndex) T(static_cast<T&&>(amValue));
    return inserted;
}

template bool BSTArray<uint32_t, BSScrapArrayAllocator>::Insert(uint32_t aiIndex, uint32_t&& amValue);
}   // namespace f4m_141ae5400

// @f4 0x141ae54d0
// BSGameSound::IsInaudible   bsgamesound.h:192
namespace f4m_141ae54e0 {
struct Obj {
    char m_pad_0x0[0x98];
    unsigned m_value;
};

unsigned BSGameSound_IsInaudible(Obj* self) { return (self->m_value >> 13) & 1; }
}   // namespace f4m_141ae54e0

// @f4 0x141ae54f0
// BSGameSound::IsOneShot   bsgamesound.h:234
namespace f4m_141ae5500 {
// An object with packed flags at +0x94.  src: reasoned name
struct Flags {
    char unknown000[0x94];
    uint32_t bits;

    uint32_t BSGameSound_IsOneShot() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::BSGameSound_IsOneShot() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_141ae5500

// @f4 0x141ae5500
// BSGameSound::IsOpening   bsgamesound.h:156
namespace f4m_141ae5510 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt98By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[38]) & 0x1;
}
}   // namespace f4m_141ae5510

// @f4 0x141ae5510
// BSGameSound::IsPaused   bsgamesound.h:186
namespace f4m_141ae5520 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_IsPaused() const;
};

// The 1-bit field at bit 9.
uint32_t Flags::BSGameSound_IsPaused() const
{
    return (bits >> 9) & 1;
}
}   // namespace f4m_141ae5520

// @f4 0x141ae5530
// BSGameSound::IsPlayable   bsgamesound.h:164
namespace f4m_141ae5540 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_IsPlayable() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::BSGameSound_IsPlayable() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_141ae5540

// @f4 0x141ae5540
// BSGameSound::IsPlaying   bsgamesound.h:172
namespace f4m_141ae5550 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_IsPlaying() const;
};

// The 1-bit field at bit 7.
uint32_t Flags::BSGameSound_IsPlaying() const
{
    return (bits >> 7) & 1;
}
}   // namespace f4m_141ae5550

// @f4 0x141ae5560
// BSGameSound::IsSoundFinished   bsgamesound.h:205
namespace f4m_141ae5570 {
struct Obj {
    char m_pad_0x0[0x98];
    unsigned m_value;
};

unsigned BSGameSound_IsSoundFinished(Obj* self) { return (self->m_value >> 10) & 1; }
}   // namespace f4m_141ae5570

// @f4 0x141ae5580
// BSGameSound::IsValid   bsgamesound.h:168
namespace f4m_141ae5590 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_IsValid() const;
};

// The 1-bit field at bit 3.
uint32_t Flags::BSGameSound_IsValid() const
{
    return (bits >> 3) & 1;
}
}   // namespace f4m_141ae5590

// @f4 0x141ae5590
// BSGameSound::IsValidBeam   bsgamesound.h:309
namespace f4m_141ae55a0 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_IsValidBeam() const;
};

// The 1-bit field at bit 6.
uint32_t Flags::BSGameSound_IsValidBeam() const
{
    return (bits >> 6) & 1;
}
}   // namespace f4m_141ae55a0

// @f4 0x141ae55a0
// BSGameSound::MakeOneShot   bsgamesound.h:235
namespace f4m_141ae55b0 {
void BSGameSound_MakeOneShot(void *object) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<uint32_t *>(bytes + 0x94) |= 0x10;
}
}   // namespace f4m_141ae55b0

// @f4 0x141ae55d0
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::MoveItems   bstarray.inl:1478
namespace f4m_141ae55e0 {
struct SmallArray_141ae55e0
{
    uint32_t flags;             // 0x00
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[8];
    };
    BSTArrayBase base;          // 0x10

    void BSTArray_MoveItems(uint32_t a, uint32_t b, uint32_t c);
};

void SmallArray_141ae55e0::BSTArray_MoveItems(uint32_t a, uint32_t b, uint32_t c)
{
    void* data = (flags & 0x80000000) ? (void*)inlineData : heapData;
    base.MoveItems(data, a, b, c, 4);
}
}   // namespace f4m_141ae55e0

// @f4 0x141ae5640
// BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141ae5650 {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmallArrayUint2PtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTSmallArrayUint2*));
}
}   // namespace f4m_141ae5650

// @f4 0x141ae7b30
// BSTList<BSGameSound *,BSTListHeapAllocator>::RemoveAt   bstlist.inl:892
namespace f4m_141ae7b40 {
struct ListNode_141ae7b40 {
    ListNode_141ae7b40* next;
    ListNode_141ae7b40* prev;
};

struct ListIter_141ae7b40 {
    ListNode_141ae7b40* node;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* a, void* b) throw();
void MemoryManager_Deallocate(void* a, void* node, int z) throw();

ListIter_141ae7b40* BSTList_RemoveAt(void* self, ListIter_141ae7b40* out, ListIter_141ae7b40* it)
{
    ListNode_141ae7b40* node = it->node;
    ListNode_141ae7b40* next = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = 0;
    node->next = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, node, 0);
    out->node = next;
    return out;
}
}   // namespace f4m_141ae7b40

// @f4 0x141ae83e0
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::RemoveFast   bstarray.inl:1146
namespace f4m_141ae83f0 {
struct BSTSmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    union {
        void* pExternal;
        unsigned int Buffer[1];
    } Buffer;
};

struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayCore Core;
    BSTArrayBase Base;
};

// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::RemoveFast  // src: PDB 1.10.155
void BSTArray_RemoveFast(BSTSmallArrayExtendedBuffer* pThis, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t uOriginalCount = aiHowMany;
    uint32_t uRemaining = pThis->Base.size - aiIndex;
    uint32_t uAvailable = uRemaining - aiHowMany;
    if (uAvailable < aiHowMany)
        aiHowMany = uAvailable;
    uint32_t uSrcIndex = pThis->Base.size - aiHowMany;

    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
        pBuffer = (void*)&pThis->Core.Buffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;

    pThis->Base.MoveItems(pBuffer, aiIndex, uSrcIndex, aiHowMany, 4u);
    pThis->Base.size -= uOriginalCount;
}
}   // namespace f4m_141ae83f0

// @f4 0x141ae84a0
// BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141ae84b0 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141ae84b0

// @f4 0x141ae8800
// BSTList<BSGameSound *,BSTListHeapAllocator>::RemoveLast   bstlist.inl:946
namespace f4m_141ae8810 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_141ae8810 {
    Node_141ae8810* prev;
    Node_141ae8810* next;
};

extern "C" void BSTList_RemoveLast(void* self)
{
    Node_141ae8810* node = *reinterpret_cast<Node_141ae8810**>(static_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 8);
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = nullptr;
    node->prev = nullptr;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, node, false);
}
}   // namespace f4m_141ae8810

// @f4 0x141aeb6e0
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141aeb6f0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_141aeb6f0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_141aeb6f0

// @f4 0x141aeb750
// BSTObjectArena<BSGameSound *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141aeb760 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141aeb760
