#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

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
