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

// @f4 0x142546f60
// MovementHandlerAgentAngleGain::MovementHandlerAgentAngleGain   movementhandleragentanglegain.cpp:74
namespace f4m_142546f70 {
extern void* DAT_143034598[];
extern void* DAT_143034610[];
void MovementHandlerAgent_ctor(void* apThis);

void** MovementHandlerAgentAngleGain_ctor(void** apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis[0] = DAT_143034598;
	apThis[3] = DAT_143034610;
	return apThis;
}
}   // namespace f4m_142546f70

// @f4 0x142546fa0
// MovementHandlerAgentAngleGain::GetAgentType   movementhandleragentanglegain.cpp:81
namespace f4m_142546fb0 {
// MovementHandlerAgentAngleGain: returns the lazily created "Angle Gain" handler name.
// src: RTTI, virtual function slot 1.
inline void* operator new(size_t, void* aPlace) { return aPlace; }
inline void operator delete(void*, void*) {}

struct BSFixedString {
    __declspec(nothrow) BSFixedString(const char* aText);
};

extern "C" {
extern BSFixedString typeString_f;
extern int DAT_146594d90;
extern char QClassAgentType_2_destroy_typeString;
void atexit_f(char* aRegistry);
}

BSFixedString& MovementHandlerAgentAngleGain()
{
    const int guard = DAT_146594d90;
    if ((guard & 1) == 0) {
        DAT_146594d90 = guard | 1;
        new (&typeString_f) BSFixedString("Angle Gain");
        atexit_f(&QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142546fb0

// @f4 0x142547000
// MovementHandlerAgentAngleGain::QClassAgentType   movementhandleragentanglegain.cpp:89
namespace f4m_142547010 {
extern int DAT_146594d90;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString_2();

void* MovementHandlerAgentAngleGain_QClassAgentType()
{
    if ((DAT_146594d90 & 1) == 0)
    {
        DAT_146594d90 = DAT_146594d90 | 1;
        BSFixedString_ctor(typeString_f, "Angle Gain");
        atexit_f(QClassAgentType_2_destroy_typeString_2);
    }
    return typeString_f;
}
}   // namespace f4m_142547010

// @f4 0x142547060
// MovementHandlerAgentAngleGain::GetAgentSaveType   movementhandleragentanglegain.cpp:98
namespace f4m_142547070 {
unsigned char MovementHandlerAgentAngleGain_GetAgentSaveType()
{
    return 3;
}
}   // namespace f4m_142547070

// @f4 0x142547070
// MovementHandlerAgentAngleGain::QClassAgentSaveType   movementhandleragentanglegain.cpp:106
namespace f4m_142547080 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentAngleGain_QClassAgentSaveType() { return 3; }
}   // namespace f4m_142547080

// @f4 0x1425473a0
// MovementHandlerAgentAngleGain::UpdateLargeDelta   movementhandleragentanglegain.cpp:204
namespace f4m_1425473b0 {
class MovementHandlerAgentAngleGain;

void MovementHandlerAgentAngleGain_UpdateLargeDelta(MovementHandlerAgentAngleGain*)
{
}
}   // namespace f4m_1425473b0

// @f4 0x142547930
// MovementHandlerAgentAngleGain::`scalar deleting destructor'
namespace f4m_142547940 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementHandlerAgent_dtor(void*, int);

void* MovementHandlerAgentAngleGain_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementHandlerAgent_dtor(apArg1, apArg2);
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
}   // namespace f4m_142547940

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

// @f4 0x142b3e150
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3e160 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3e160

// @f4 0x142b3e170
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3e180 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3e180

// @f4 0x142b3e190
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3e1a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3e1a0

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

// @f4 0x142c039c0
// `MovementHandlerAgentAngleGain::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c039d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString_2() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c039d0
