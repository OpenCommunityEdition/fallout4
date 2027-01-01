#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142825220
// GrassParam::GrassParam   bsgrassshadercommon.cpp:143
namespace f4m_142825230 {
struct Object_142825230 {
    void* a;         // 00
    void* b;         // 08
    void* c;         // 10
    uint32_t d;      // 18
    float scale;     // 1C
    uint32_t e;      // 20
};

// Initializes to zero with a scale of 1.
Object_142825230* GrassParam_ctor(Object_142825230* object)
{
    *reinterpret_cast<uint64_t*>(&object->scale) = 0x3F800000;
    object->b = 0;
    object->c = 0;
    object->a = 0;
    object->d = 0;
    return object;
}
}   // namespace f4m_142825230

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

// @f4 0x142825460
// BSGrassShaderMacros::GetVertexShaderID   bsgrassshadercommon.cpp:229
namespace f4m_142825470 {
int BSGrassShaderMacros_GetVertexShaderID(int value)
{
    return value;
}
}   // namespace f4m_142825470

// @f4 0x142825470
// BSGrassShaderMacros::GetPixelShaderID   bsgrassshadercommon.cpp:235
namespace f4m_142825480 {
int BSGrassShaderMacros_GetPixelShaderID(int value)
{
    return value;
}
}   // namespace f4m_142825480

// @f4 0x142825480
// BSGrassShaderMacros::GetShaderVersion   bsgrassshadercommon.cpp:241
namespace f4m_142825490 {
int BSGrassShaderMacros_GetShaderVersion(void* self) { return 9; }
}   // namespace f4m_142825490
