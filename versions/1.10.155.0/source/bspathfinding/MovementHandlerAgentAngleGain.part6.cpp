#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <atomic>
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x142547990
// BSTDerivedCreator<MovementHandlerAgentAngleGain,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_1425479a0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentAngleGain@@6B@
extern const void* const DAT_143034598[];
// src: RTTI vtable ??_7MovementHandlerAgentAngleGain@@6BIMovementHandlerAgent@@@
extern const void* const DAT_143034610[];

// MovementHandlerAgentAngleGain (src: RTTI), 0x20 bytes
struct MovementHandlerAgentAngleGain {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentAngleGain* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentAngleGain)
MovementHandlerAgentAngleGain* CreateMovementHandlerAgentAngleGain()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentAngleGain* object = static_cast<MovementHandlerAgentAngleGain*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(MovementHandlerAgentAngleGain), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = DAT_143034598;
        object->vtableIMovementHandlerAgent = DAT_143034610;
        return object;
    }
    return 0;
}
}   // namespace f4m_1425479a0

// @f4 0x142b3df50
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementHandlerAgentAngleGain''   movementhandleragentanglegain.cpp:21
namespace f4m_142b3df60 {
extern "C" char typeString_f;
extern "C" unsigned int DAT_146594d90;
extern "C" void* DAT_146594d78;
extern "C" char DAT_1430346b0;
extern "C" char DAT_1430346f0;
extern "C" char DAT_143034708;
extern "C" char QClassAgentType_2_destroy_typeString;
extern "C" char destroy_autoRegisterMovementHandlerAgentAngleGain;
extern "C" void BSFixedString_ctor(void* str, const char* text);
extern "C" void atexit_f(void (*fn)());
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void BSCRC32_GenerateCRC(unsigned int* crc, unsigned __int64 value, int mode);
extern "C" bool BSTScatterTableKernel_SetAt(void* table, void* entries, unsigned int crc, const void* key, void** value, void* functor);
extern "C" void BSTScatterTableBase_Rehash(void* table);
extern "C" void MovementAgent_RegisterSaveType(unsigned char flags, const void* name);

void init_autoRegisterMovementHandlerAgentAngleGain()
{
	unsigned int guard = DAT_146594d90;
	if ((guard & 1) == 0)
	{
		DAT_146594d90 = guard | 1;
		BSFixedString_ctor(&typeString_f, &DAT_143034708);
		atexit_f((void (*)())&QClassAgentType_2_destroy_typeString);
	}

	void* factory = &DAT_1430346b0;
	DAT_146594d78 = factory;
	{
		void* factoryObj = &DAT_146594d78;
		void* table;
		{
			void* mgr = BSTSingletonImplicit_QInstance();
			table = (char*)mgr + 8;
		}
		unsigned int crc;
		BSCRC32_GenerateCRC(&crc, *(unsigned __int64*)&typeString_f, 0);
		unsigned int crcVal = crc;
		char functor;
		void** valueSlot = &factoryObj;
		while (!BSTScatterTableKernel_SetAt(table, *(void**)((char*)table + 0x618), crcVal, &typeString_f, valueSlot, &functor))
			BSTScatterTableBase_Rehash(table);
	}

	void* vt2 = &DAT_1430346f0;
	DAT_146594d78 = vt2;
	MovementAgent_RegisterSaveType(3, &typeString_f);
	atexit_f((void (*)())&destroy_autoRegisterMovementHandlerAgentAngleGain);
}
}   // namespace f4m_142b3df60

// @f4 0x142c03930
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentAngleGain''
namespace f4m_142c03940 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594d78;

void destroy_autoRegisterMovementHandlerAgentAngleGain_2()
{
    DAT_146594d78 = &DAT_142c69048;
}
}   // namespace f4m_142c03940
