#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x14291ba70
// BSParticleShaderTechniques::GetString   bsparticleshadercommon.cpp:29
namespace f4m_14291ba80 {
extern const char DAT_14309ea38[];

const char* BSParticleShaderTechniques_GetString(uint32_t index)
{
    switch (index)
    {
    case 0: return "Particles";
    case 1: return "ParticlesGryColor";
    case 2: return "ParticlesGryAlpha";
    case 3: return "ParticlesGryColorAlpha";
    case 4: return "EnvCubeSnow";
    case 5: return "EnvCubeRain";
    default: return DAT_14309ea38;
    }
}
}   // namespace f4m_14291ba80

// @f4 0x14291baf0
// BSParticleShaderVertexConstants::GetString   bsparticleshadercommon.cpp:47
namespace f4m_14291bb00 {
extern const char DAT_142e7e0b0[];  // "Velocity"
extern const char DAT_1430959f0[];  // "WorldViewProj"
extern const char DAT_14309be70[];  // "Add-your-constant-to-BSLightingShaderVertexConstants::GetString()"
extern const char DAT_14309fc70[];  // "ScaleAdjust"
extern const char DAT_1430a1514[];  // "fVars0"
extern const char DAT_1430a151c[];  // "fVars1"
extern const char DAT_1430a1524[];  // "fVars2"
extern const char DAT_1430a152c[];  // "fVars3"
extern const char DAT_1430a1534[];  // "fVars4"
extern const char DAT_1430a153c[];  // "Color1"
extern const char DAT_1430a1544[];  // "Color2"
extern const char DAT_1430a154c[];  // "Color3"
extern const char DAT_1430a1558[];  // "Acceleration"
extern const char DAT_1430a1568[];  // "Wind"

// BSLightingShaderVertexConstants::GetString  // src: STRING "Add-your-constant-to-BSLightingShaderVertexConstants::GetString()"
const char* BSLightingShaderVertexConstants_GetString(uint32_t index)
{
    switch (index) {
    case 0: return DAT_1430959f0;
    case 1: return DAT_1430a1514;
    case 2: return DAT_1430a151c;
    case 3: return DAT_1430a1524;
    case 4: return DAT_1430a152c;
    case 5: return DAT_1430a1534;
    case 6: return DAT_1430a153c;
    case 7: return DAT_1430a1544;
    case 8: return DAT_1430a154c;
    case 9: return DAT_142e7e0b0;
    case 10: return DAT_1430a1558;
    case 11: return DAT_14309fc70;
    case 12: return DAT_1430a1568;
    default: return DAT_14309be70;
    }
}
}   // namespace f4m_14291bb00

// @f4 0x14291bbc0
// BSParticleShaderVertexConstants::GetSize   bsparticleshadercommon.cpp:72
namespace f4m_14291bbd0 {
// src: reasoned name unknown; kept as the placeholder.
// Maps a 13-value kind to a category: kind 0 -> 4, kinds 1-12 -> 1, anything else -> 0.

uint32_t BSParticleShaderVertexConstants_GetSize(uint32_t kind)
{
    switch (kind)
    {
    case 0:
        return 4;
    case 1:
        return 1;
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 1;
    case 8:
        return 1;
    case 9:
        return 1;
    case 10:
        return 1;
    case 11:
        return 1;
    case 12:
        return 1;
    default:
        return 0;
    }
}
}   // namespace f4m_14291bbd0

// @f4 0x14291bc30
// BSParticleShaderPixelConstants::GetString   bsparticleshadercommon.cpp:97
namespace f4m_14291bc40 {
// BSParticleShaderPixelConstants_GetString: returns the name of a shader constant by its index; an index without a name gets the text asking
// for the constant to be added.

const char* BSParticleShaderPixelConstants_GetString(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "ColorScale";
    default:
        return "Add-your-constant-to-BSLightingShaderPixelConstants::GetString()";
    }
}
}   // namespace f4m_14291bc40

// @f4 0x14291bc50
// BSParticleShaderPixelConstants::GetSize   bsparticleshadercommon.cpp:109
namespace f4m_14291bc60 {
// Returns 1 when the given value is zero, 0 otherwise.
int BSParticleShaderPixelConstants_GetSize(int value)
{
    return value == 0;
}
}   // namespace f4m_14291bc60

// @f4 0x14291bc60
// BSParticleShaderSamplers::GetString   bsparticleshadercommon.cpp:121
namespace f4m_14291bc70 {
extern const char DAT_14309ead0[];

// The name of texture slot index (0 "SourceTexture", 1 "GrayscaleTexture").
const char* BSParticleShaderSamplers_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "SourceTexture";
    case 1:
        return "GrayscaleTexture";
    }
    return DAT_14309ead0;
}
}   // namespace f4m_14291bc70

// @f4 0x14291bc90
// BSParticleShaderMacros::Get   bsparticleshadercommon.cpp:140
namespace f4m_14291bca0 {
// A preprocessor define handed to the shader compiler (the layout of D3D_SHADER_MACRO): name and value.
struct ShaderMacro
{
	const char* m_name;        // 00
	const char* m_definition;  // 08

	ShaderMacro() {}
	ShaderMacro(const char* a_name, const char* a_definition) : m_name(a_name), m_definition(a_definition) {}
};

// Fills the defines of one shader variant (1 to 5) and ends the list with an empty entry; returns the list.
// Fills the defines of one shader variant (1 to 5) and ends the list with an empty entry; returns the list.
ShaderMacro* BSParticleShaderMacros_Get(unsigned int a_variant, ShaderMacro* a_defines)
{
	unsigned int count = 0;
	switch (a_variant)
	{
	case 1:
		count = 1;
		a_defines[0].m_name = "GRAYSCALE_TO_COLOR";
		a_defines[0].m_definition = "";
		break;
	case 2:
		count = 1;
		a_defines[0].m_name = "GRAYSCALE_TO_ALPHA";
		a_defines[0].m_definition = "";
		break;
	case 3:
		a_defines[count].m_name = "GRAYSCALE_TO_COLOR";
		a_defines[count++].m_definition = "";
		a_defines[count].m_name = "GRAYSCALE_TO_ALPHA";
		a_defines[count++].m_definition = "";
		break;
	case 4:
		a_defines[count++] = ShaderMacro("ENVCUBE", "");
		a_defines[count++] = ShaderMacro("SNOW", "");
		break;
	case 5:
		a_defines[count++] = ShaderMacro("ENVCUBE", "");
		a_defines[count++] = ShaderMacro("RAIN", "");
		break;
	}
	a_defines[count].m_name = 0;
	a_defines[count].m_definition = 0;
	return a_defines;
}
}   // namespace f4m_14291bca0

// @f4 0x14291bda0
// BSParticleShaderMacros::GetVertexShaderID   bsparticleshadercommon.cpp:180
namespace f4m_14291bdb0 {
uint32_t BSParticleShaderMacros_GetVertexShaderID(uint32_t value)
{
    uint32_t result = value;
    if (value - 1 <= 2)
    {
        result = 0;
    }
    return result;
}
}   // namespace f4m_14291bdb0

// @f4 0x14291bdc0
// BSParticleShaderMacros::GetPixelShaderID   bsparticleshadercommon.cpp:194
namespace f4m_14291bdd0 {
// Returns argument 1 unchanged.
int BSParticleShaderMacros_GetPixelShaderID(int value) { return value; }
}   // namespace f4m_14291bdd0

// @f4 0x14291bdd0
// BSParticleShaderMacros::GetShaderVersion   bsparticleshadercommon.cpp:200
namespace f4m_14291bde0 {
// mov eax, 7. // src: reasoned name

int BSParticleShaderMacros_GetShaderVersion(void)
{
    return 7;
}
}   // namespace f4m_14291bde0
