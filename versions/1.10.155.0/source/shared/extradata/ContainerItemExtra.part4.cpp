#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x14007ef00
// BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_14007ef00 {
extern "C" void ExtraDataList_dtor(void*);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
struct RC { volatile long refs; };
struct S { void* field0; };
void BSTSmartPointer_dtor(S* self)
{
    void* p = self->field0;
    if (p && _InterlockedDecrement(&((RC*)p)->refs) == 0) {
        ExtraDataList_dtor(p);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Deallocate(&DAT_1438cc980, p, nullptr);
    }
}
}   // namespace f4m_14007ef00

// @f4 0x14007ef90
// ExtraDataList::`scalar deleting destructor'
namespace f4m_14007ef90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraDataList_dtor(void* object);

void* ExtraDataList_scalar_deleting_destructor(void* object, unsigned int flags)
{
    ExtraDataList_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007ef90

// @f4 0x14007f020
// BSTSmartPointerIntrusiveRefCount<ExtraDataList>::Release   bstsmartpointer.h:428
namespace f4m_14007f020 {
class MemoryManager;

struct ReferencedResourceStorage14007f020 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void ExtraDataList_dtor(ReferencedResourceStorage14007f020* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_14007f020(ReferencedResourceStorage14007f020* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        ExtraDataList_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_14007f020
