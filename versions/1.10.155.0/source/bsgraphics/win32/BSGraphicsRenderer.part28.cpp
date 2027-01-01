#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <stdint.h>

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
