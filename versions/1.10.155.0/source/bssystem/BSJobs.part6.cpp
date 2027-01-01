#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>
#include <new>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141b50360
// BSJobs::JobList::~JobList   bsjobs.cpp:1964
namespace f4m_141b50370 {
extern "C" void BSJobs_JobListLocal_Free(void* self);
extern "C" void BSJobs_JobListLocal_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141b50370 {
    void* head;
};

extern "C" void BSJobs_JobList_dtor(Cls_141b50370* self)
{
    BSJobs_JobListLocal_Free(self);
    void* node = self->head;
    if (node != nullptr) {
        BSJobs_JobListLocal_dtor(node);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_141b50370

// @f4 0x141b52840
// BSJobs::JobListLocal::`scalar deleting destructor'
namespace f4m_141b52850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSJobs_JobListLocal_dtor(void*, int);

void* BSJobs_JobListLocal_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSJobs_JobListLocal_dtor(apArg1, apArg2);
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
}   // namespace f4m_141b52850
