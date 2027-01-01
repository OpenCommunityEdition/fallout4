#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x1425da110
// BSPlatform::BSCoreServicesManager::Shutdown   bscoreservicesmanager.cpp:82
namespace f4m_1425da120 {
// src: REASONED sets the field to the observed constant.
void BSPlatform_BSCoreServicesManager_Shutdown(uint32_t* fields) {
    fields[2] = 0x0;
}
}   // namespace f4m_1425da120

// @f4 0x1425da120
// BSPlatform::BSCoreServicesManager::Update   bscoreservicesmanager.cpp:90
namespace f4m_1425da130 {
// Does nothing (an empty override or callback).
void BSPlatform_BSCoreServicesManager_Update()
{
}
}   // namespace f4m_1425da130

// @f4 0x1425da130
// BSPlatform::BSCoreServicesManager::IsPlatformInitialized   bscoreservicesmanager.cpp:99
namespace f4m_1425da140 {
struct TargetObject
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

extern "C" bool BSPlatform_BSCoreServicesManager_IsPlatformInitialized(TargetObject* self)
{
    TargetObject* target = (TargetObject*)self->unk00;
    if (target != nullptr && target->unk0a != 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1425da140
