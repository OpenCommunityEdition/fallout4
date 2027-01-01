#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142825250
// BSGrassShaderMacros::Get   bsgrassshadercommon.cpp:165
namespace f4m_142825260 {
struct ShaderDefine {
    const char* name;
    const char* definition;
};
ShaderDefine* BSGrassShaderMacros_Get(unsigned technique, ShaderDefine* defines)
{
    unsigned count = 0;
    switch (technique) {
    case 0:
        defines[count].name = "VERTLIT";
        defines[count++].definition = "";
        break;
    case 2:
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        break;
    case 3:
        defines[count].name = "VERTLIT";
        defines[count++].definition = "";
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        break;
    case 4:
        defines[count].name = "VERTLIT";
        defines[count++].definition = "";
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        defines[count].name = "BILLBOARD";
        defines[count++].definition = "";
        break;
    case 5:
        defines[count].name = "BILLBOARD";
        defines[count++].definition = "";
        break;
    case 6:
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        defines[count].name = "BILLBOARD";
        defines[count++].definition = "";
        break;
    case 7:
        defines[count].name = "VERTLIT";
        defines[count++].definition = "";
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        defines[count].name = "BILLBOARD";
        defines[count++].definition = "";
    case 8:
        defines[count].name = "RENDER_DEPTH";
        defines[count++].definition = "";
        break;
    }
    defines[count].name = 0;
    defines[count].definition = 0;
    return defines;
}
}   // namespace f4m_142825260
