#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <float.h>

// @f4 0x1406e08d0
// CombatGroup::GetMember   combatgroup.h:425
namespace f4m_1406e08e0 {
// A 32-bit id (copied by its own constructor, so it is returned through memory).
struct FUN_1406e08e0_Id
{
    FUN_1406e08e0_Id(const FUN_1406e08e0_Id& o) : value(o.value) {}
    uint32_t value;
};

struct FUN_1406e08e0_Entry
{
    FUN_1406e08e0_Id id;
    uint8_t          unk04[0x14];
};

// Reasoned: the id of entry i (24-byte entries at 0x20).
struct FUN_1406e08e0_Table
{
    FUN_1406e08e0_Id CombatGroup_GetMember(uint32_t index) const;

    uint8_t              unk00[0x20];
    FUN_1406e08e0_Entry* entries; // 0x20
};

FUN_1406e08e0_Id FUN_1406e08e0_Table::CombatGroup_GetMember(uint32_t index) const
{
    return entries[index].id;
}
}   // namespace f4m_1406e08e0
