#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1409fb680
// <lambda_81e2778acc5753dd2f02d72bb3893c63>::operator()   bgsbasealias.h:166
namespace f4m_1409fb690 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t lambda_81e2778a_op_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::lambda_81e2778a_op_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_1409fb690

// @f4 0x1409fb6b0
// <lambda_81e2778acc5753dd2f02d72bb3893c63>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1409fb6c0 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t lambda_81e2778a(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_1409fb6c0

// @f4 0x1409fb6e0
// ToggleQuestActiveStatusCommand::ToggleQuestActiveStatusCommand   togglequestactivestatuscommand.cpp:33
namespace f4m_1409fb6f0 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};
extern void* DAT_142d12b80[];
void PipboyCommand_ctor(Object* apThis);

Object* ToggleQuestActiveStatusCommand_ctor(Object* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = DAT_142d12b80;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_1409fb6f0

// @f4 0x1409fb710
// ToggleQuestActiveStatusCommand::Init   togglequestactivestatuscommand.cpp:39
namespace f4m_1409fb720 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
};

unsigned __int64 Json_Value_op_at(unsigned __int64, unsigned int);
unsigned int Json_Value_asUInt(unsigned __int64);

void ToggleQuestActiveStatusCommand_Init(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = Json_Value_op_at(auiArg1, 0);
	unsigned __int64 v0 = r0;
	unsigned int r1 = Json_Value_asUInt(v0);
	apThis->u28 = (unsigned int)r1;
	unsigned __int64 v1 = r1;
	unsigned __int64 r2 = Json_Value_op_at(auiArg1, 1);
	unsigned __int64 v2 = r2;
	unsigned int r3 = Json_Value_asUInt(v2);
	apThis->u2c = (unsigned int)r3;
	unsigned __int64 v3 = r3;
	unsigned __int64 r4 = Json_Value_op_at(auiArg1, 2);
	unsigned __int64 v4 = r4;
	unsigned int r5 = Json_Value_asUInt(v4);
	unsigned __int64 v5 = r5;
	apThis->u30 = (unsigned int)v5;
}
}   // namespace f4m_1409fb720

// @f4 0x1409fb780
// ToggleQuestActiveStatusCommand::DoValidate   togglequestactivestatuscommand.cpp:49
namespace f4m_1409fb790 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

class TESQuest
{
public:
	uint8_t unk00[0xf4];
	uint16_t flags;  // 0xF4

	bool IsEnabled() const { return (flags & 1) != 0; }
	bool IsCompleted() const { return (flags >> 1) & 1; }
	bool IsFailed() const { return (flags >> 6) & 1; }
};

TESQuest* PipboyQuestData_GetQuestFromInfo(uint32_t formID);

class PipboyCommandResult
{
public:
	PipboyCommandResult* PipboyCommandResult_ctor(uint32_t id, bool success, bool unk0D);
};

class ToggleQuestActiveStatusCommand
{
public:
	virtual ~ToggleQuestActiveStatusCommand();

	uint32_t id;       // 0x08
	uint8_t unk0C[0x1c];
	uint32_t questID;  // 0x28
	uint32_t unk2C;
	int32_t valueType;  // 0x30

	PipboyCommandResult* ToggleQuestActiveStatusCommand_DoValidate();
};

// Builds the result of toggling a quest's active status: the command succeeds when no quest is
// given with value type 6, or when the quest is enabled and neither completed nor failed.
PipboyCommandResult* ToggleQuestActiveStatusCommand::ToggleQuestActiveStatusCommand_DoValidate()
{
	bool success;
	uint32_t formID = questID;
	if (formID == 0 && valueType == 6) {
		success = true;
	} else {
		success = false;
		TESQuest* quest = PipboyQuestData_GetQuestFromInfo(formID);
		if (quest) {
			if (quest->IsEnabled() && !quest->IsCompleted() && !quest->IsFailed())
				success = true;
			else
				success = false;
		}
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(0x10, 0, false);
	if (memory)
		return static_cast<PipboyCommandResult*>(memory)->PipboyCommandResult_ctor(id, success, false);
	return 0;
}
}   // namespace f4m_1409fb790

// @f4 0x1409fb840
// ToggleQuestActiveStatusCommand::DoExecute   togglequestactivestatuscommand.cpp:68
namespace f4m_1409fb850 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x1c];
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void QuestMenuUtils_ToggleQuestActiveStatus(unsigned int, unsigned int, unsigned int);
void MemoryManager_UpdateInitState(void*, void*);
void PipboyCommandResult_ctor(unsigned __int64, unsigned int, unsigned char, unsigned int);

void ToggleQuestActiveStatusCommand_DoExecute(Object* apThis)
{
	QuestMenuUtils_ToggleQuestActiveStatus(apThis->u28, apThis->u2c, apThis->u30);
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
}   // namespace f4m_1409fb850

// @f4 0x1409fb8c0
// ToggleQuestActiveStatusCommand::`scalar deleting destructor'
namespace f4m_1409fb8d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ToggleQuestActiveStatusCommand_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PipboyCommand_dtor(apArg1, apArg2);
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
}   // namespace f4m_1409fb8d0
