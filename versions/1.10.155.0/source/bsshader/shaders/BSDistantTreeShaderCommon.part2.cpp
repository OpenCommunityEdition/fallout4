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
