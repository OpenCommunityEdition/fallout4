#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiObject.h"


// 1.10.163: 0x140f9d7b0
namespace f4m_140f9d7b0 {
// Walks the node's slot table: each slot's object is offered to the first callee, then the paired
// leading slot is offered to the second callee, and the walk stops at the first refusal. The slot
// after the table is offered to the first callee once more.

struct SlotNode {
    void* leadingSlot;                  // 0x00: first of the paired leading slots
    unsigned char field_0x08[0x28];
    void* firstSlot;                    // 0x30: first of the slot table
    unsigned char field_0x38[0x30];
    unsigned int count;                 // 0x68
};

struct SlotOwner {
    unsigned char field_0x00[0x10];
    SlotNode* node;                     // 0x10
};

int FUN_140f9de30(void* object, void** value);
int FUN_140f9ceb0(void* value, void* object);

void FUN_140f9d7b0(SlotOwner* owner, void* initialValue)
{
    void* value = initialValue;
    SlotNode* node = owner->node;
    if (node != nullptr) {
        unsigned int remaining = node->count;
        if (remaining != 0) {
            void** slot = &node->firstSlot;
            void** leading = &node->leadingSlot;
            do {
                if (*slot != nullptr) {
                    if (FUN_140f9de30(*slot, &value) != 1) {
                        return;
                    }
                }
                if (FUN_140f9ceb0(value, *leading) != 1) {
                    return;
                }
                ++slot;
                ++leading;
            } while (--remaining != 0);
            if (*slot != nullptr) {
                FUN_140f9de30(*slot, &value);
            }
        }
    }
}
}   // namespace f4m_140f9d7b0

// 1.10.163: 0x140f9d840
namespace f4m_140f9d840 {
void FUN_140f9d880(void* self, void** value);

void FUN_140f9d840(void* self, void* value)
{
    void* saved = value;
    FUN_140f9d880((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140f9d840

// 1.10.163: 0x140f9d880
namespace f4m_140f9d880 {
// src: reasoned names for the table iterator and the body lookup callback
struct hknpBodyId
{
    uint32_t value;
};

class bhkPhysicsSystem
{
public:
    bool ContainsBodyId(hknpBodyId bodyId) const;
};

struct PhysicsSystemEntry
{
    bhkPhysicsSystem* system;
    const PhysicsSystemEntry* next;
};

struct PhysicsSystemTableIterator
{
    const PhysicsSystemEntry* entry;
    const PhysicsSystemEntry* end;

    void Advance()
    {
        do {
            ++entry;
        } while (entry < end && !entry->next);
    }
};

struct PhysicsSystemTable
{
    uint32_t hashState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeEntryHint;
    const PhysicsSystemEntry* sentinel;
    uint8_t allocatorState;
    const PhysicsSystemEntry* pTable;

    PhysicsSystemTableIterator Begin() const
    {
        PhysicsSystemTableIterator iterator = {nullptr, nullptr};
        if (pTable) {
            iterator.entry = pTable;
            iterator.end = pTable + capacity;
            while (iterator.entry < iterator.end ? iterator.entry->next == nullptr : false) {
                ++iterator.entry;
            }
        }
        return iterator;
    }

    PhysicsSystemTableIterator End() const
    {
        const PhysicsSystemEntry* end = pTable ? pTable + capacity : nullptr;
        PhysicsSystemTableIterator iterator = {end, end};
        return iterator;
    }
};

enum ForEachResult
{
    kStop,
    kContinue
};

struct FindPhysicsBody
{
    bool* found;
    hknpBodyId bodyId;

    ForEachResult operator()(bhkPhysicsSystem* const& system) const
    {
        *found = system->ContainsBodyId(bodyId);
        return *found ? kStop : kContinue;
    }
};

struct FindPhysicsBodyShim
{
    const FindPhysicsBody& callback;

    ForEachResult operator()(const PhysicsSystemEntry& entry) const
    {
        return callback(entry.system);
    }
};

// src: PC_PDB_2019 0x140f9d880
void FUN_140f9d880(const PhysicsSystemTable* table, const FindPhysicsBodyShim& aFunctor)
{
    PhysicsSystemTableIterator iterator = table->Begin();
    const PhysicsSystemTableIterator end = table->End();
    ForEachResult result = kContinue;
    for (; iterator.entry != end.entry && result == kContinue; iterator.Advance()) {
        result = aFunctor(*iterator.entry);
    }
}
}   // namespace f4m_140f9d880
