#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bd30a0
// NiParticlesData::~NiParticlesData   niparticlesdata.cpp:91
namespace f4m_141bd30b0 {
extern "C" void NiFree_f(void* ptr);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* DAT_142e1a2f8;
extern "C" void* DAT_142c4cc38;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct Cls_141bd30b0 {
    void* vtable;
    uint8_t unk08[0x28];
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
};

extern "C" void NiParticlesData_dtor(Cls_141bd30b0* self)
{
    self->vtable = &DAT_142e1a2f8;
    NiFree_f(self->unk38);
    NiFree_f(self->unk40);
    NiFree_f(self->unk48);
    NiFree_f(self->unk50);
    NiFree_f(self->unk58);

    void* p30 = self->unk30;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p30, false);

    void* p60 = self->unk60;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p60, false);

    if (self->unk70 != nullptr) {
        NiFree_f(self->unk70);
    }
    if (self->unk68 != nullptr) {
        NiFree_f(self->unk68);
    }

    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_141bd30b0

// @f4 0x141bd3670
// NiParticlesData::ReplaceRotationAxes   niparticlesdata.cpp:162
namespace f4m_141bd3680 {
struct Object;

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void NiParticlesData_ReplaceRotationAxes(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u60;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u60 = auiArg1;
}
}   // namespace f4m_141bd3680

// @f4 0x141bd3970
// NiParticlesData::`scalar deleting destructor'
namespace f4m_141bd3980 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiParticlesData;

void NiParticlesData_dtor(NiParticlesData* object);  // NiParticlesData's destructor

// src: RTTI (slot 0 of NiParticlesData's vtable, .?AVNiParticlesData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiParticlesData* object, unsigned int flags)
{
    NiParticlesData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bd3980
