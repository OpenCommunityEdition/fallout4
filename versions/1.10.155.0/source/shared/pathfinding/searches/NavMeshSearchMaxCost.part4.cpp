#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>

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
