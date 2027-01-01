#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1400de7f0
// MapMarkerData::MapMarkerData   mapmarkerdata.cpp:122
namespace f4m_1400de7f0 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
	unsigned int u10;
};
extern void* DAT_142c4c1b8[];
void BGSLocalizedString_ctor(void* apThis);

Object* MapMarkerData_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142c4c1b8;
	BGSLocalizedString_ctor(&apThis->k8);
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_1400de7f0

// @f4 0x1400de830
// MapMarkerData::~MapMarkerData   mapmarkerdata.cpp:130
namespace f4m_1400de830 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
void BSFixedStringCS_dtor(void* apThis);
extern void* DAT_142c4bf38[];

void MapMarkerData_dtor(Object* apThis)
{
	BSFixedStringCS_dtor(&apThis->k8);
	apThis->pVtable = DAT_142c4bf38;
}
}   // namespace f4m_1400de830

// @f4 0x1400de950
// MapMarkerData::Copy   mapmarkerdata.cpp:199
namespace f4m_1400de950 {
class Object;
struct Arg1;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	char pad08[0x8];
	unsigned char u10;
	char pad11[0x1];
	unsigned short u12;
};

struct Arg1
{
	char pad00[0x10];
	unsigned char u10;
	char pad11[0x1];
	unsigned short u12;
};



void MapMarkerData_Copy(Object* apThis, Arg1* apArg1)
{
	apThis->V6();
	apThis->u10 = (unsigned char)apArg1->u10;
	unsigned short v0 = apArg1->u12;
	apThis->u12 = (unsigned short)v0;
}
}   // namespace f4m_1400de950

// @f4 0x1400de9e0
// MapMarkerData::GetLocationName   mapmarkerdata.cpp:226
namespace f4m_1400de9e0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void MapMarkerData_GetLocationName(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_1400de9e0

// @f4 0x1400dea70
// MapMarkerData::GetTravelLoc   mapmarkerdata.cpp:260
namespace f4m_1400dea70 {
struct Flags
{
	char pad00[0x10];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool MapMarkerData_GetTravelLoc(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1400dea70

// @f4 0x1400deaa0
// MapMarkerData::GetHidden   mapmarkerdata.cpp:280
namespace f4m_1400deaa0 {
struct Flags
{
	char pad00[0x10];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool MapMarkerData_GetHidden(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1400deaa0
