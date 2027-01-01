#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x1409dd2d0
// FaceEmotionalIdles::InitVATSFaceIdles   vatsemotions.cpp:89
namespace f4m_1409dd2e0 {
void VATSEvents_RegisterForCommandEvent(void* object);
void VATSEvents_RegisterForModeChange(void (*callback)());
void DAT_143758c28();
extern uint64_t DAT_143758c30;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FaceEmotionalIdles_InitVATSFaceIdles() {
    VATSEvents_RegisterForCommandEvent(&DAT_143758c30);
    VATSEvents_RegisterForModeChange(DAT_143758c28);
}
}   // namespace f4m_1409dd2e0

// @f4 0x1409dd300
// FaceEmotionalIdles::KillVATSFaceIdles   vatsemotions.cpp:95
namespace f4m_1409dd310 {
struct RegistryEntry;
extern RegistryEntry DAT_143758c30;
extern RegistryEntry DAT_143758c28;

void VATSEvents_UnregisterForCommandEvent(RegistryEntry* entry);
void VATSEvents_UnregisterForModeChange(RegistryEntry* entry);

void FaceEmotionalIdles_KillVATSFaceIdles()
{
    VATSEvents_UnregisterForCommandEvent(&DAT_143758c30);
    return VATSEvents_UnregisterForModeChange(&DAT_143758c28);
}
}   // namespace f4m_1409dd310

// @f4 0x1409dd6f0
// BSTEventSink<VATSEvents::ModeChange>::`scalar deleting destructor'
namespace f4m_1409dd700 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d11408[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d11408;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409dd700

// @f4 0x1409dd740
// BSTEventSink<VATSCommand>::`scalar deleting destructor'
namespace f4m_1409dd750 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class VATSCommand;

// src: RTTI (BSTEventSink<VATSCommand>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<VATSCommand>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409dd750
