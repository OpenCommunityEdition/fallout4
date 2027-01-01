#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x142151ea0
// Scaleform::Render::HAL::SetStereoDisplay   render_hal.h:672
namespace f4m_142151eb0 {
void Render_HAL_SetStereoDisplay(int64_t argument1,uint32_t argument2)
{
  *(uint32_t *)(*(int64_t *)(argument1 + 0x28) + 0x284) = argument2;
  *(uint8_t *)(*(int64_t *)(argument1 + 0x28) + 0x280) = 1;
  return;
}
}   // namespace f4m_142151eb0

// @f4 0x142151ec0
// Scaleform::Render::HAL::SetStereoImpl   render_hal.h:653
namespace f4m_142151ed0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x288];
    void* m288; // +0x288
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void Render_HAL_SetStereoImpl(Object* apArg1, void* apArg2)
{
    Object2* value2 = apArg1->m28;
    if (apArg2 != 0)
    {
        void* value = apArg1->m28;
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
        value2 = (Object2*)value;
    }
    if (value2->m288 != 0)
    {
        Scaleform_RefCountImpl_Release(value2->m288);
    }
    value2->m288 = apArg2;
}
}   // namespace f4m_142151ed0

// @f4 0x142151f10
// Scaleform::Render::HAL::SetStereoParams   render_hal.h:659
namespace f4m_142151f20 {
extern float DAT_142c48d60;
extern float DAT_142ebc5ec;

struct Param_142151f20 {
    float value;        
    float unk04;
    float unk08;
    float unk0c;
};

struct Handler_142151f20 {
    virtual void unk00();
    virtual void unk08(Param_142151f20* param);
};

struct Owner_142151f20 {
    char unk00[0x28];
    void* unk28;
};

struct Inner_142151f20 {
    char unk00[0x288];
    Handler_142151f20* handler;
};

void Render_HAL_SetStereoParams(Owner_142151f20* owner, Param_142151f20* param)
{
    if (param->value == 0.0f)
    {
        float one = DAT_142c48d60;
        float d = param->unk0c;
        float root = sqrtf(one / d / d + one);
        param->value = param->unk08 / root * DAT_142ebc5ec;
    }

    Inner_142151f20* inner = (Inner_142151f20*)owner->unk28;
    Handler_142151f20* handler = inner->handler;
    if (handler != 0)
        handler->unk08(param);
}
}   // namespace f4m_142151f20
