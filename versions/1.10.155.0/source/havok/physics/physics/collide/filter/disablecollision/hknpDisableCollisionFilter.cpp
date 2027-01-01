#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141f92880
// hknpDisableCollisionFilter::hknpDisableCollisionFilter   hknpdisablecollisionfilter.cpp:18
namespace f4m_141f92890 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e902c8[];

Object* hknpDisableCollisionFilter_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142e902c8;
    return apArg1;
}
}   // namespace f4m_141f92890

// @f4 0x141f928a0
// hknpDisableCollisionFilter::filterBodyPairs   hknpdisablecollisionfilter.cpp:30
namespace f4m_141f928b0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hknpDisableCollisionFilter_filterBodyPairs();
};

int BGSActionData::hknpDisableCollisionFilter_filterBodyPairs() {
    return 0;
}
}   // namespace f4m_141f928b0

// @f4 0x141f928b0
// hknpDisableCollisionFilter::isCollisionEnabled   hknpdisablecollisionfilter.cpp:39
namespace f4m_141f928c0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled()
{
    return false;
}
}   // namespace f4m_141f928c0

// @f4 0x141f928c0
// hknpDisableCollisionFilter::isCollisionEnabled   hknpdisablecollisionfilter.cpp:49
namespace f4m_141f928d0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_2()
{
    return false;
}
}   // namespace f4m_141f928d0

// @f4 0x141f928d0
// hknpDisableCollisionFilter::isCollisionEnabled   hknpdisablecollisionfilter.cpp:59
namespace f4m_141f928e0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_3()
{
    return false;
}
}   // namespace f4m_141f928e0

// @f4 0x141f928e0
// hknpDisableCollisionFilter::isCollisionEnabled   hknpdisablecollisionfilter.cpp:70
namespace f4m_141f928f0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_4()
{
    return false;
}
}   // namespace f4m_141f928f0

// @f4 0x141f928f0
// hknpDisableCollisionFilter::getInstancePtr   hknpdisablecollisionfilter.cpp:23
namespace f4m_141f92900 {
extern unsigned char hknpDisableCollisionFilter_g_instance[];

void* hknpDisableCollisionFilter_getInstancePtr()
{
    return hknpDisableCollisionFilter_g_instance;
}
}   // namespace f4m_141f92900

// @f4 0x142b14e40
// `dynamic initializer for 'hknpDisableCollisionFilter::g_instance''   hknpdisablecollisionfilter.cpp:13
namespace f4m_142b14e50 {
struct GlobalObject;
extern GlobalObject hknpDisableCollisionFilter_g_instance;
void hknpDisableCollisionFilter_ctor(GlobalObject* object);
void destroy_g_instance();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_g_instance()
{
    hknpDisableCollisionFilter_ctor(&hknpDisableCollisionFilter_g_instance);
    return atexit_f(destroy_g_instance);
}
}   // namespace f4m_142b14e50

// @f4 0x142c00aa0
// `dynamic atexit destructor for 'hknpDisableCollisionFilter::g_instance''
namespace f4m_142c00ab0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4a7c0;
extern void* hknpDisableCollisionFilter_g_instance;

void destroy_g_instance()
{
    hknpDisableCollisionFilter_g_instance = &DAT_142c4a7c0;
}
}   // namespace f4m_142c00ab0
