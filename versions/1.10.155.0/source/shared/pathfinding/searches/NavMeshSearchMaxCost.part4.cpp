#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x14078c1a0
// NavMeshSearchMaxCost::NavMeshSearchMaxCost   navmeshsearchmaxcost.cpp:104
namespace f4m_14078c1b0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x1b0];
	unsigned __int64 u1b8;
	unsigned __int64 u1c0;
	unsigned __int64 u1c8;
	unsigned int u1d0;
	unsigned char u1d4;
};

extern void* DAT_142d00380[];
void BSNavmeshSearch_ctor();

Object* NavMeshSearchMaxCost_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSNavmeshSearch_ctor();
	apThis->u1b8 = auiArg1;
	apThis->u1c0 = auiArg3;
	apThis->pVtable = DAT_142d00380;
	apThis->u1c8 = auiArg2;
	apThis->u1d0 = 0;
	apThis->u1d4 = 0;
	return apThis;
}
}   // namespace f4m_14078c1b0

// @f4 0x14078c220
// NavMeshSearchMaxCost::~NavMeshSearchMaxCost   navmeshsearchmaxcost.cpp:110
namespace f4m_14078c230 {
struct DispatchObject14078c230 { const void* dispatch; };
extern const char DAT_142d00380[];
void BSNavmeshSearch_dtor(DispatchObject14078c230* self);

void NavMeshSearchMaxCost_dtor(DispatchObject14078c230* self)
{
    self->dispatch = DAT_142d00380;
    BSNavmeshSearch_dtor(self);
}
}   // namespace f4m_14078c230

// @f4 0x14078ca00
// NavMeshSearchMaxCost::IsGoalNode   navmeshsearchmaxcost.cpp:214
namespace f4m_14078ca10 {
// Reasoned: the check runs only when enabled (0x1d4).
struct FUN_14078ca10_Object
{
    bool BSNavmeshSearch_IsGoalNode();
    bool NavMeshSearchMaxCost_IsGoalNode();

    uint8_t unk000[0x1d4];
    bool    enabled; // 0x1d4
};

bool FUN_14078ca10_Object::NavMeshSearchMaxCost_IsGoalNode()
{
    if (!enabled)
        return false;
    return BSNavmeshSearch_IsGoalNode();
}
}   // namespace f4m_14078ca10

// @f4 0x14078ca40
// BSNavmeshSearchMaxCostFilters::BSNavmeshSearchMaxCostFilters   navmeshsearchmaxcost.cpp:69
namespace f4m_14078ca50 {
extern const void *DAT_142d003a0[];
struct BSNavmeshSearchMaxCostFilters {
  const void *vtable;
  uint8_t baseState[0x1B8];
  float maximumCost;
};
extern void *BSNavmeshSearchFilters_ctor(void *storage, const void *settings,
                          void *context, void *policy);
// src: RTTI BSNavmeshSearchMaxCostFilters; reasoned maximum-cost initialization.
BSNavmeshSearchMaxCostFilters *InitializeNavmeshMaximumCost(
    BSNavmeshSearchMaxCostFilters *filters, const void *settings,
    void *context, void *policy, float maximumCost) {
  float* tail = &filters->maximumCost;
  BSNavmeshSearchFilters_ctor(filters, settings, context, policy);
  filters->vtable = DAT_142d003a0;
  *tail = maximumCost;
  return filters;
}
}   // namespace f4m_14078ca50

// @f4 0x14078cad0
// BSNavmeshSearchMaxCostFilters::`scalar deleting destructor'
namespace f4m_14078cae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSNavmeshSearchFilters_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSNavmeshSearchMaxCostFilters_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSNavmeshSearchFilters_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14078cae0

// @f4 0x14078cb30
// NavMeshSearchMaxCost::`scalar deleting destructor'
namespace f4m_14078cb40 {
struct NavMeshSearchMaxCost
{
    const void* vtable;
};
struct MemoryManager;

extern const void* const DAT_142d00380[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSNavmeshSearch_dtor(NavMeshSearchMaxCost* search);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

NavMeshSearchMaxCost* NavMeshSearchMaxCost_scalar_deleting_destructor(NavMeshSearchMaxCost* search, uint32_t deleteFlags)
{
    search->vtable = DAT_142d00380;
    BSNavmeshSearch_dtor(search);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, search, false);
    }
    return search;
}
}   // namespace f4m_14078cb40
