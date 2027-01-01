#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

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
