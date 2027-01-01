#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1427cc140
// BSEffectShaderProperty::SetMaterialAlpha   bseffectshaderproperty.h:227
namespace f4m_1427cc150 {
struct FUN_1427cc150_Data
{
    uint8_t unk00[0x54];
    float   value; // 0x54
};

// Reasoned: sets the data's value (at 0x58 -> 0x54), never below 0.
struct FUN_1427cc150_Owner
{
    void BSEffectShaderProperty_SetMaterialAlpha(float value);

    uint8_t             unk00[0x58];
    FUN_1427cc150_Data* data; // 0x58
};

void FUN_1427cc150_Owner::BSEffectShaderProperty_SetMaterialAlpha(float value)
{
    data->value = value < 0.0f ? 0.0f : value;
}
}   // namespace f4m_1427cc150
