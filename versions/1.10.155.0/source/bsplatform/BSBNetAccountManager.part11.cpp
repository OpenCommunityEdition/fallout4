#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include <functional>
#include <utility>
#include <chrono>
#include <type_traits>

// @f4 0x1425b2890
// BSPlatform::BSBNetAccountManager::Update   bsbnetaccountmanager.cpp:80
namespace f4m_1425b28a0 {
// Does nothing (an empty override or callback).
void BSPlatform_BSBNetAccountManager_Update()
{
}
}   // namespace f4m_1425b28a0

// @f4 0x1425b28a0
// BSPlatform::BSBNetAccountManager::IsPlatformInitialized   bsbnetaccountmanager.cpp:89
namespace f4m_1425b28b0 {
struct TargetObject
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

extern "C" bool BSPlatform_BSBNetAccountManager_IsPlatformInitialized(TargetObject* self)
{
    TargetObject* target = (TargetObject*)self->unk00;
    if (target != nullptr && target->unk0a != 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1425b28b0
