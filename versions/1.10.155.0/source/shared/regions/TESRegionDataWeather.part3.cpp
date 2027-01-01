#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x140290980
// TESRegionDataWeather::TESRegionDataWeather   tesregiondataweather.cpp:40
namespace f4m_140290990 {
uint64_t TESRegionData_ctor_2();
uint64_t TESWeatherList_ctor(uint64_t);
class DispatchInterface140290990_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t TESWeatherList_CopyComponent(uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_142c6a358[];

uint64_t TESRegionDataWeather_ctor_3(uint64_t arg1, uint64_t arg2)
{
    TESRegionData_ctor_2();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6a358);
    TESWeatherList_ctor(arg1 + 0x10);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg2 + 0xa);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface140290990_41*>(arg2)->Invoke();
    if (static_cast<uint32_t>(callResult3) != 3) {
        return arg1;
    }
    TESWeatherList_CopyComponent(arg1 + 0x10, arg2 + 0x10, 0);
    return arg1;
}
}   // namespace f4m_140290990

// @f4 0x140290a20
// TESRegionDataWeather::Copy   tesregiondataweather.cpp:84
namespace f4m_140290a30 {
struct Result1;
struct Object;

struct Member10_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x8];
	Member10_Result1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c6a358[];
void MemoryManager_UpdateInitState(void*, void*);
void TESRegionData_ctor_2(Result1*, Object*);
void TESWeatherList_ctor(void*);
void TESWeatherList_CopyComponent(void*, void*, unsigned int);

Result1* TESRegionDataWeather_Copy(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	if (r1)
	{
	TESRegionData_ctor_2(r1, apThis);
	r1->pVtable = DAT_142c6a358;
	TESWeatherList_ctor(&r1->k10);
	TESWeatherList_CopyComponent(&r1->k10, &apThis->k10, 0);
	return r1;
	}
	return r1;
}
}   // namespace f4m_140290a30

// @f4 0x140290c60
// TESRegionDataWeather::Validate   tesregiondataweather.cpp:155
namespace f4m_140290c70 {
struct S {
    char pad00[0x10];
    uint64_t a10;
    uint64_t a18;
};

bool TESRegionDataWeather_Validate(S* self)
{
    int empty = (self->a18 == 0) && (self->a10 == 0);
    return !((unsigned char)empty);
}
}   // namespace f4m_140290c70
