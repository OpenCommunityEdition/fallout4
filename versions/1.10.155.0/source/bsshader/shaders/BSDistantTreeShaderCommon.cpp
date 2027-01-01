#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428df9c0
// BSDistantTreeShaderTechniques::GetString   bsdistanttreeshadercommon.cpp:23
namespace f4m_1428df9d0 {
extern const char DAT_1430a0180[];

// The name of slot index (0 "DistantTreeBlock", 1 "Depth").
const char* BSDistantTreeShaderTechniques_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "DistantTreeBlock";
    case 1:
        return "Depth";
    }
    return DAT_1430a0180;
}
}   // namespace f4m_1428df9d0

// @f4 0x1428df9f0
// BSDistantTreeShaderVertexConstants::GetString   bsdistanttreeshadercommon.cpp:36
namespace f4m_1428dfa00 {
extern const char DAT_1430a01d0[];

const char* BSDistantTreeShaderVertexConstants_GetString(uint32_t index)
{
    switch (index)
    {
    case 0: return "InstanceData";
    case 1: return "WorldViewProj";
    case 2: return "FogParam";
    case 3: return "FogNearColor";
    case 4: return "FogFarColor";
    case 5: return "DiffuseDir";
    case 6: return "IndexScale";
    }
    return DAT_1430a01d0;
}
}   // namespace f4m_1428dfa00

// @f4 0x1428dfa70
// BSDistantTreeShaderVertexConstants::GetSize   bsdistanttreeshadercommon.cpp:54
namespace f4m_1428dfa80 {
// src: reasoned name (maps a small type code to its value; unknown codes give 0)
int BSDistantTreeShaderVertexConstants_GetSize(uint32_t type)
{
    switch (type) {
    case 1:
        return 4;
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 0:
        return 0x96;
    }
    return 0;
}
}   // namespace f4m_1428dfa80

// @f4 0x1428dfac0
// BSDistantTreeShaderPixelConstants::GetString   bsdistanttreeshadercommon.cpp:71
namespace f4m_1428dfad0 {
extern const char DAT_1430a0230[];

// The name of constant index (0 "DiffuseColor", 1 "AmbientColor").
const char* BSDistantTreeShaderPixelConstants_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "DiffuseColor";
    case 1:
        return "AmbientColor";
    }
    return DAT_1430a0230;
}
}   // namespace f4m_1428dfad0

// @f4 0x1428dfaf0
// BSDistantTreeShaderPixelConstants::GetSize   bsdistanttreeshadercommon.cpp:84
namespace f4m_1428dfb00 {
// 1 for the values 0 and 1, 0 otherwise.
uint32_t BSDistantTreeShaderPixelConstants_GetSize(uint32_t value)
{
    switch (value) {
    case 0:
        return 1;
    case 1:
        return 1;
    }
    return 0;
}
}   // namespace f4m_1428dfb00

// @f4 0x1428dfb10
// BSDistantTreeShaderSamplers::GetString   bsdistanttreeshadercommon.cpp:97
namespace f4m_1428dfb20 {
// src: an error string in the executable names BSDistantTreeShaderSamplers::GetString().
class BSDistantTreeShaderSamplers
{
public:
    static const char* GetString(uint32_t index);
};

const char* BSDistantTreeShaderSamplers::GetString(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "Diffuse";
    default:
        return "Add-your-constant-to-BSDistantTreeShaderSamplers::GetString()";
    }
}
}   // namespace f4m_1428dfb20

// @f4 0x1428dfb30
// BSDistantTreeShaderMacros::Get   bsdistanttreeshadercommon.cpp:115
namespace f4m_1428dfb40 {
struct ShaderMacro
{
    const char* name;
    const char* value;
};

ShaderMacro* BSDistantTreeShaderMacros_Get(uint32_t mode, ShaderMacro* macros)
{
    uint32_t count = 0;
    if (mode == 1)
    {
        count = mode;
        macros[0].name = "RENDER_DEPTH";
        macros[0].value = "";
    }
    macros[count].name = 0;
    macros[count].value = 0;
    return macros;
}
}   // namespace f4m_1428dfb40

// @f4 0x1428dfb70
// BSDistantTreeShaderMacros::GetVertexShaderID   bsdistanttreeshadercommon.cpp:129
namespace f4m_1428dfb80 {
// Returns the value it was given unchanged.
int BSDistantTreeShaderMacros_GetVertexShaderID(int value)
{
    return value;
}
}   // namespace f4m_1428dfb80

// @f4 0x1428dfb80
// BSDistantTreeShaderMacros::GetPixelShaderID   bsdistanttreeshadercommon.cpp:135
namespace f4m_1428dfb90 {
// Returns the value it was given unchanged.
int BSDistantTreeShaderMacros_GetPixelShaderID(int value)
{
    return value;
}
}   // namespace f4m_1428dfb90

// @f4 0x1428dfb90
// BSDistantTreeShaderMacros::GetShaderVersion   bsdistanttreeshadercommon.cpp:141
namespace f4m_1428dfba0 {
int BSDistantTreeShaderMacros_GetShaderVersion(void* self) { return 7; }
}   // namespace f4m_1428dfba0
