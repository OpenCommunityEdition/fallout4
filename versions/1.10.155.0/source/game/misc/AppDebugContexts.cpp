#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x140d0b0f0
// DebugContextTracker::GetUserContextInfo   appdebugcontexts.cpp:20
namespace f4m_140d0b100 {
struct ProfilerCategory_140d0b100
{
    const char* name;   
    uint32_t id;        
    uint32_t unk0c;     
};

ProfilerCategory_140d0b100* DebugContextTracker_GetUserContextInfo(ProfilerCategory_140d0b100* category, uint32_t id)
{
    category->id = id;

    switch (id)
    {
    case 12:
        category->name = "Artificial Intelligence";
        category->unk0c = 0;
        break;
    case 13:
        category->name = "Pathfinding";
        category->unk0c = 12;
        break;
    case 14:
        category->name = "Combat AI";
        category->unk0c = 12;
        break;
    default:
        category->name = 0;
        category->unk0c = 0;
        break;
    }

    return category;
}
}   // namespace f4m_140d0b100
