#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141d21060
// BSTLocklessQueue::PtrMultiProdCons<ID3D11Query,256,0>::TryAdd   bstlocklessqueue.h:254
namespace f4m_141d21070 {
// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing141d21070 {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (tries to reserve a slot; when the ring is full returns false, else stores the item and advances the publish cursor over filled slots)
bool TryPushPointer_141d21070(LockFreePointerRing141d21070* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0)
            return false;
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published)
            break;
        published = ring->publishIndex;
    }
    return true;
}
}   // namespace f4m_141d21070

// @f4 0x141d21110
// BSCriticalSection::TryLock   bscriticalsection_win32.inl:62
namespace f4m_141d21120 {
bool BSCriticalSection_TryLock(CRITICAL_SECTION* section)
{
    return TryEnterCriticalSection(section) != 0;
}
}   // namespace f4m_141d21120

// @f4 0x141d21150
// BSTObjectArena<BSGraphics::StructuredBuffer *,BSTObjectArenaHeapAlloc,128>::begin   bstobjectarena.h:555
namespace f4m_141d21160 {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141d21160
