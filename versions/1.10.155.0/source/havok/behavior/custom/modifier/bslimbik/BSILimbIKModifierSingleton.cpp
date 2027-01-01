#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14171ea10
// BSLimbIKModifierCastInfo::BSLimbIKModifierCastInfo   bsilimbikmodifiersingleton.cpp:22
namespace f4m_14171ea20 {
struct DispatchObject14171ea20 { const void* dispatch; };
extern const char DAT_142dc2668[];

DispatchObject14171ea20* BSLimbIKModifierCastInfo_ctor(DispatchObject14171ea20* self)
{
    self->dispatch = DAT_142dc2668;
    return self;
}
}   // namespace f4m_14171ea20

// @f4 0x14171ea30
// BSLimbIKModifierCastInfo::~BSLimbIKModifierCastInfo   bsilimbikmodifiersingleton.cpp:27
namespace f4m_14171ea40 {
struct C14171ea40 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc2668;

void BSLimbIKModifierCastInfo_dtor(C14171ea40* self)
{
    self->vptr = &DAT_142dc2668;
}
}   // namespace f4m_14171ea40

// @f4 0x14171ea50
// BSILimbIKModifierSingleton::BSILimbIKModifierSingleton   bsilimbikmodifiersingleton.cpp:32
namespace f4m_14171ea60 {
struct DispatchObject14171ea60 { const void* dispatch; };
extern const char DAT_142dc2678[];

DispatchObject14171ea60* BSILimbIKModifierSingleton_ctor(DispatchObject14171ea60* self)
{
    self->dispatch = DAT_142dc2678;
    return self;
}
}   // namespace f4m_14171ea60

// @f4 0x14171ea70
// BSILimbIKModifierSingleton::~BSILimbIKModifierSingleton   bsilimbikmodifiersingleton.cpp:37
namespace f4m_14171ea80 {
struct C14171ea80 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc2678;

void BSILimbIKModifierSingleton_dtor(C14171ea80* self)
{
    self->vptr = &DAT_142dc2678;
}
}   // namespace f4m_14171ea80

// @f4 0x14171ea80
// BSILimbIKModifierSingleton::`scalar deleting destructor'
namespace f4m_14171ea90 {
void BSILimbIKModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSILimbIKModifierSingleton_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSILimbIKModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14171ea90

// @f4 0x14171eab0
// BSLimbIKModifierCastInfo::`scalar deleting destructor'
namespace f4m_14171eac0 {
void BSLimbIKModifierCastInfo_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSLimbIKModifierCastInfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSLimbIKModifierCastInfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14171eac0
