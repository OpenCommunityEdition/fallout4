#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x1425da100
// BSPlatform::BSCoreServicesManager::Initialize   bscoreservicesmanager.cpp:74
namespace f4m_1425da110 {
// The caller's object as this setter sees it.
struct ValueHolder {
    void *unk000;     // +0x00
    uint32_t unk008;  // +0x08
};

void BSPlatform_BSCoreServicesManager_Initialize(ValueHolder *self, uint32_t value)
{
    self->unk008 = value;
}
}   // namespace f4m_1425da110
