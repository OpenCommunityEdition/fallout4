#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <new>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x140894410
// CombatBehaviorStack::Allocate<CombatBehaviorGunReload>   combatbehaviorstack.inl:74
namespace f4m_140894420 {
struct QueuedCallback
{
    uint8_t unk00;

    QueuedCallback() { CombatBehaviorEventSink_ctor(); }

    QueuedCallback* CombatBehaviorEventSink_ctor();
};

// One 4-byte record in the command buffer.
struct QueuedEntry
{
    uint8_t kind;
    QueuedCallback callback;
    uint16_t unk02;

    QueuedEntry() {}
};

struct CommandBuffer;

struct BufferPosition
{
    CommandBuffer* buffer;
    uint32_t offset;

    BufferPosition(CommandBuffer* owner, uint32_t start) : buffer(owner), offset(start) {}
};

struct CommandBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    void CombatBehaviorStack_CheckBuffer(uint32_t required);

    BufferPosition CombatBehaviorStack_Allocate();
};

// Appends one entry at the end of the buffer and returns where it was placed.
BufferPosition CommandBuffer::CombatBehaviorStack_Allocate()
{
    uint32_t newSize = size + 4;
    CombatBehaviorStack_CheckBuffer(newSize);
    BufferPosition position(this, size);
    size = newSize;
    new (data + position.offset) QueuedEntry();
    return position;
}
}   // namespace f4m_140894420
