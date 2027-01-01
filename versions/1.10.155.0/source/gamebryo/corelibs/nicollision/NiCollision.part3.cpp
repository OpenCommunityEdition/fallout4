#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <algorithm>
#include <array>
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141bf32a0
// NiCollisionConvert::ConvertToSphereBV_Fast   nicollision.cpp:46
namespace f4m_141bf32b0 {
struct Vec3_141bf32b0
{
    float x;
    float y;
    float z;
};

extern float DAT_145c0a754;
extern float DAT_145c0a748;
extern float DAT_145c0a74c;
extern float DAT_145c0a750;
extern uint8_t NiCollisionConvert_ms_kSphereABV;

void* NiCollisionConvert_ConvertToSphereBV_Fast(float scale, const Vec3_141bf32b0* vec)
{
    DAT_145c0a754 = scale;
    DAT_145c0a748 = vec->x;
    DAT_145c0a74c = vec->y;
    DAT_145c0a750 = vec->z;
    return &NiCollisionConvert_ms_kSphereABV;
}
}   // namespace f4m_141bf32b0

// @f4 0x141bf32e0
// NiCollisionConvert::ConvertToSphereBV_Safe   nicollision.cpp:55
namespace f4m_141bf32f0 {
struct Point{float x,y,z;};
struct Record {void* table;int x,y,z;float value;Record* NiSphereBV_ctor(float scale,const Point* point);};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*,int*);
extern const Point NiPoint3_ZERO;
Record* NiCollisionConvert_ConvertToSphereBV_Safe(float value,const int* coordinates)
{
    if(DAT_1438cce00!=2)
        MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);
    void* memory=DAT_1438cc980.Allocate(24,0,false);
    Record* record;
    if(memory)
        record=static_cast<Record*>(memory)->NiSphereBV_ctor(1.0f,&NiPoint3_ZERO);
    else record=0;
    record->value=value;
    record->x=coordinates[0];record->y=coordinates[1];record->z=coordinates[2];
    return record;
}
}   // namespace f4m_141bf32f0

// @f4 0x142af0730
// `dynamic initializer for 'NiCollisionConvert::ms_kSphereABV''   nicollision.cpp:41
namespace f4m_142af0740 {
extern unsigned char NiPoint3_ZERO[];
extern unsigned char NiCollisionConvert_ms_kSphereABV[];
void NiSphereBV_ctor(void*, float, void*);
void atexit_f(void (*)());
void destroy_ms_kSphereABV();

void init_ms_kSphereABV()
{
    NiSphereBV_ctor(NiCollisionConvert_ms_kSphereABV, 1.0f, NiPoint3_ZERO);
    atexit_f(destroy_ms_kSphereABV);
}
}   // namespace f4m_142af0740

// @f4 0x142bfe1a0
// `dynamic atexit destructor for 'NiCollisionConvert::ms_kSphereABV''
namespace f4m_142bfe1b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142e1bf18;
extern void* NiCollisionConvert_ms_kSphereABV;

void destroy_ms_kSphereABV()
{
    NiCollisionConvert_ms_kSphereABV = &DAT_142e1bf18;
}
}   // namespace f4m_142bfe1b0
