#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d7d0
// BSMsgDialogSystemUtility::~BSMsgDialogSystemUtility   bsmsgdialogsystemutility.cpp:25
namespace f4m_14292d7e0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430a2200[];
}

void BSMsgDialogSystemUtility_dtor(void* self)
{
    *(void**)self = DAT_1430a2200;
}
}   // namespace f4m_14292d7e0

// @f4 0x14292d7f0
// BSMsgDialogSystemUtility::BSMsgDialogSystemUtility   bsmsgdialogsystemutility.cpp:18
namespace f4m_14292d800 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	unsigned char uc;
	char pad0d[0x3];
	unsigned __int64 u10;
};
extern void* DAT_1430a2200[];

Object* BSMsgDialogSystemUtility_ctor(Object* apThis)
{
	apThis->pVtable = DAT_1430a2200;
	apThis->u8 = 0;
	apThis->uc = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_14292d800

// @f4 0x14292d810
// BSMsgDialogSystemUtility::`scalar deleting destructor'
namespace f4m_14292d820 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSMsgDialogSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSMsgDialogSystemUtility
{
public:
	virtual ~BSMsgDialogSystemUtility() {}

	void* BSMsgDialogSystemUtility_scalar_deleting_destructor(unsigned int flags);
};

void* BSMsgDialogSystemUtility::BSMsgDialogSystemUtility_scalar_deleting_destructor(unsigned int flags)
{
	this->BSMsgDialogSystemUtility::~BSMsgDialogSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d820
