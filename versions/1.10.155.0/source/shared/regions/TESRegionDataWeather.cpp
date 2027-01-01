#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1402908f0
// TESRegionDataWeather::TESRegionDataWeather   tesregiondataweather.cpp:24
namespace f4m_140290900 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
void TESRegionData_ctor(Object* apThis);
extern void* DAT_142c6a358[];
void TESWeatherList_ctor(void* apThis);

Object* TESRegionDataWeather_ctor(Object* apThis)
{
	TESRegionData_ctor(apThis);
	apThis->pVtable = DAT_142c6a358;
	TESWeatherList_ctor(&apThis->k10);
	return apThis;
}
}   // namespace f4m_140290900

// @f4 0x140290920
// TESRegionDataWeather::TESRegionDataWeather   tesregiondataweather.cpp:33
namespace f4m_140290930 {
struct WeatherList
{
    void* entries;
    uint32_t count;
    uint32_t capacity;
};

class RegionData;
void TESRegionData_ctor_2(RegionData* data, const RegionData& source) throw();
void TESWeatherList_ctor(WeatherList* list) throw();
void TESWeatherList_CopyComponent(WeatherList* list, const WeatherList& source, uint32_t startIndex) throw();

class __declspec(novtable) RegionData
{
public:
    virtual ~RegionData();
    RegionData(const RegionData& source) throw() { TESRegionData_ctor_2(this, source); }

    uint8_t flags;
    uint8_t priority;
    bool overrideData;
    uint32_t regionMask;
};

class TESRegionDataWeather : public RegionData
{
public:
    virtual ~TESRegionDataWeather();
    TESRegionDataWeather(const TESRegionDataWeather& source) throw() : RegionData(source)
    {
        TESWeatherList_ctor(&weather);
        TESWeatherList_CopyComponent(&weather, source.weather, 0);
    }

    TESRegionDataWeather* TESRegionDataWeather_ctor_2(const TESRegionDataWeather& source);
    WeatherList weather;
};

TESRegionDataWeather* TESRegionDataWeather::TESRegionDataWeather_ctor_2(const TESRegionDataWeather& source)
{
    this->TESRegionDataWeather::TESRegionDataWeather(source);
    return this;
}
}   // namespace f4m_140290930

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

// @f4 0x140290a00
// TESRegionDataWeather::LoadRegionDataWeather   tesregiondataweather.cpp:57
namespace f4m_140290a10 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void TESWeatherList_LoadWeatherListChunk(void*);

void TESRegionDataWeather_LoadRegionDataWeather(Object* apArg1)
{
    TESWeatherList_LoadWeatherListChunk(&apArg1->m10);
}
}   // namespace f4m_140290a10

// @f4 0x140290a10
// TESRegionDataWeather::GetID   tesregiondataweather.cpp:76
namespace f4m_140290a20 {
class TESRegionDataWeather;

unsigned int TESRegionDataWeather_GetID(const TESRegionDataWeather*)
{
    return 0x3u;
}
}   // namespace f4m_140290a20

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

// @f4 0x140290ac0
// TESRegionDataWeather::Blend   tesregiondataweather.cpp:94
namespace f4m_140290ad0 {
struct FUN_14028c980_Object;

typedef FUN_14028c980_Object* (*FUN_14028c980_Vfunc20)(FUN_14028c980_Object*);
typedef void (*FUN_14028c980_Vfunc30)(FUN_14028c980_Object*, void*, uint32_t);

struct FUN_14028c980_Vtable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    FUN_14028c980_Vfunc20 func20;
    uint64_t unk28;
    FUN_14028c980_Vfunc30 func30;
};

struct FUN_14028c980_Object {
    FUN_14028c980_Vtable* vtable;
};

extern "C" FUN_14028c980_Object* TESRegionDataWeather_Blend(FUN_14028c980_Object* self, void* param)
{
    FUN_14028c980_Object* result = self->vtable->func20(self);
    FUN_14028c980_Vtable* vt = result->vtable;
    vt->func30(result, param, 2);
    return result;
}
}   // namespace f4m_140290ad0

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

// @f4 0x140290c80
// TESRegionDataWeather::~TESRegionDataWeather   tesregiondataweather.h:46
namespace f4m_140290c90 {
extern "C" {
    void TESWeatherList_dtor(void* param);
    void TESRegionData_dtor(void* param);
}

extern "C" {
    const void* DAT_142c6a358[];
}

void TESRegionDataWeather_dtor(void* param) {
    *(const void**)param = DAT_142c6a358;
    TESWeatherList_dtor((uint8_t*)param + 0x10);
    TESRegionData_dtor(param);
}
}   // namespace f4m_140290c90

// @f4 0x140290cb0
// TESRegionDataWeather::`scalar deleting destructor'
namespace f4m_140290cc0 {
class TESRegionDataWeather;
struct RegionWeatherList;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void TESWeatherList_dtor(RegionWeatherList* weather);
void TESRegionData_dtor(TESRegionDataWeather* regionData);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct RegionWeatherList
{
    void* first;
};

class TESRegionDataWeather
{
    void* regionDataState;
    RegionWeatherList weather;

public:
    virtual ~TESRegionDataWeather()
    {
        TESWeatherList_dtor(&weather);
        TESRegionData_dtor(this);
    }
};

TESRegionDataWeather* TESRegionDataWeather_scalar_deleting_destructor(TESRegionDataWeather* regionData, unsigned int flags)
{
    regionData->TESRegionDataWeather::~TESRegionDataWeather();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, regionData, false);
    }
    return regionData;
}
}   // namespace f4m_140290cc0
