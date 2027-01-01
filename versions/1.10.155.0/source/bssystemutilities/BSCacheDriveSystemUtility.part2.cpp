#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d330
// BSCacheDriveSystemUtility::Initialize   bscachedrivesystemutility.cpp:35
namespace f4m_14292d340 {
class TaskState {
public:
    virtual void onFirst() = 0;
    virtual void onActivate() = 0;
    virtual void onDeactivate() = 0;

    int unk08;
    int unk0c;
    int unk10;
    volatile int unk14;
    bool unk18;
    bool unk19;
};

void BSCacheDriveSystemUtility_Initialize(TaskState* self, bool enable) {
    if (self->unk18)
        return;
    if (self->unk14 != 0 && (self->unk14 != 2 || enable != 1 || self->unk19))
        return;
    self->onDeactivate();
    self->unk19 = enable;
    self->unk14 = 1;
    self->unk18 = true;
    self->onActivate();
}
}   // namespace f4m_14292d340

// @f4 0x14292d3e0
// BSCacheDriveSystemUtility::`scalar deleting destructor'
namespace f4m_14292d3f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSCacheDriveSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSCacheDriveSystemUtility
{
public:
	virtual ~BSCacheDriveSystemUtility() {}

	void* BSCacheDriveSystemUtility_scalar_deleting_destructor(unsigned int flags);
};

void* BSCacheDriveSystemUtility::BSCacheDriveSystemUtility_scalar_deleting_destructor(unsigned int flags)
{
	this->BSCacheDriveSystemUtility::~BSCacheDriveSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d3f0
