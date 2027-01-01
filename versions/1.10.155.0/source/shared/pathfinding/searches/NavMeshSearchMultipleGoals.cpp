#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>

// @f4 0x14078cd70
// NavMeshSearchMultipleGoals::NavMeshSearchMultipleGoals   navmeshsearchmultiplegoals.cpp:21
namespace f4m_14078cd80 {
// Stand-in for the search base class; its constructor is BSNavmeshSearch_ctor.
class NavMeshSearchBase_FUN_14251a590
{
public:
    NavMeshSearchBase_FUN_14251a590() throw();
    virtual ~NavMeshSearchBase_FUN_14251a590();

    char pad08[0x1b8 - 8];
};

// Stand-in for an embedded member; its constructor is BSTArrayBase_ctor.
class GoalSet_FUN_141b10d00
{
public:
    GoalSet_FUN_141b10d00() throw();

    void* data;
};

// src: RTTI (class name)
class NavMeshSearchMultipleGoals : public NavMeshSearchBase_FUN_14251a590
{
public:
    NavMeshSearchMultipleGoals() throw();

    void* field1b8;                 // 0x1b8
    void* field1c0;                 // 0x1c0
    uint32_t field1c8;              // 0x1c8
    GoalSet_FUN_141b10d00 goals;    // 0x1d0
    int32_t field1d8;               // 0x1d8
};

NavMeshSearchMultipleGoals::NavMeshSearchMultipleGoals() throw()
    : field1b8(0), field1c0(0), field1c8(0)
{
    field1d8 = -1;
}
}   // namespace f4m_14078cd80

// @f4 0x14078d2c0
// NavMeshSearchMultipleGoals::IsGoalNode   navmeshsearchmultiplegoals.cpp:97
namespace f4m_14078d2d0 {
// The lookup key.  src: reasoned name
struct Key {
    uint8_t m_pad000[0x40];
    uint64_t m_uField40;   // +0x40
};

// The search state.  src: RTTI (NavMeshSearchMultipleGoals)
struct Self {
    uint8_t m_pad000[0x1c0];
    uint32_t* m_pField1c0;   // +0x1c0
    uint8_t m_pad1c8[8];
    uint32_t m_uField1d0;    // +0x1d0
    uint8_t m_pad1d4[4];
    uint32_t m_uField1d8;    // +0x1d8
};

// Finds the key in the id array and records its index.  src: reasoned name
bool NavMeshSearchMultipleGoals_IsGoalNode(Self* self, Key* key)
{
    bool found = false;

    for (uint32_t i = 0; i < self->m_uField1d0; i++)
    {
        if (found)
            break;

        if (key->m_uField40 == self->m_pField1c0[i])
        {
            self->m_uField1d8 = i;
            found = true;
        }
    }

    return found;
}
}   // namespace f4m_14078d2d0

// @f4 0x14078d310
// NavMeshSearchMultipleGoals::`scalar deleting destructor'
namespace f4m_14078d320 {
extern "C" {
extern const void* const DAT_142d003d8[];
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void __fastcall BSScrapArrayAllocator_Deallocate(void* alloc);
void __fastcall BSTArrayBase_dtor(void* base);
void __fastcall BSNavmeshSearch_dtor(void* self);
void __fastcall MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
}

struct ScrapArr_14078d320 {
    void* allocator;
    void* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    __forceinline ~ScrapArr_14078d320() {
        if (data) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

struct NavMeshSearchMultipleGoals_14078d320 {
    const void* vftable;
    uint8_t pad08[0x1b0];
    ScrapArr_14078d320 arr;

    void* ScalarDtor(uint32_t flags);
};

// Destroys NavMeshSearchMultipleGoals array and optionally deallocates the instance.
// src: PC_PDB_2019 0x14078d320
void* NavMeshSearchMultipleGoals_14078d320::ScalarDtor(uint32_t flags) {
    vftable = DAT_142d003d8;
    arr.~ScrapArr_14078d320();
    BSNavmeshSearch_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14078d320
