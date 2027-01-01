#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1409f7ca0
// ClearIdleCommand::ClearIdleCommand   clearidlecommand.cpp:29
namespace f4m_1409f7cb0 {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned char uiValue;
};
extern void* DAT_142d11f20[];
void PipboyCommand_ctor(Object* apThis);

Object* ClearIdleCommand_ctor(Object* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = DAT_142d11f20;
	apThis->uiValue = 1;
	return apThis;
}
}   // namespace f4m_1409f7cb0

// @f4 0x1409f7cd0
// ClearIdleCommand::DoExecute   clearidlecommand.cpp:35
namespace f4m_1409f7ce0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

extern unsigned __int64 DAT_145a59238;
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void BSIdleInputWatcher_ResetInputTime(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void PipboyCommandResult_ctor(unsigned __int64, unsigned int, unsigned char, unsigned int);

void ClearIdleCommand_DoExecute(Object* apThis)
{
	unsigned __int64 v0 = DAT_145a59238;
	if (v0)
	{
	BSIdleInputWatcher_ResetInputTime(v0);
	}
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x10, 0, false);
	if (r2)
	{
	PipboyCommandResult_ctor(r2, apThis->u8, 1, 0);
	return;
	}
}
}   // namespace f4m_1409f7ce0

// @f4 0x1409f7d50
// ClearIdleCommand::`scalar deleting destructor'
namespace f4m_1409f7d60 {
struct PipboyCommand;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void PipboyCommand_dtor(PipboyCommand* command);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

PipboyCommand* ClearIdleCommand_scalar_deleting_destructor(PipboyCommand* command, uint32_t deleteFlags)
{
    PipboyCommand_dtor(command);
    if (deleteFlags & 1)
        ReleaseMemory(command);
    return command;
}
}   // namespace f4m_1409f7d60
