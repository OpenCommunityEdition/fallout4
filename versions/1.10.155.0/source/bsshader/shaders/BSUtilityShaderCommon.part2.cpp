#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x14291b380
// BSUtilityShaderVertexConstants::GetSize   bsutilityshadercommon.cpp:63
namespace f4m_14291b390 {
// Maps a small code (0 to 13) to a count: 4 for code 0, 2 for code 13, 1 for codes 2 and 5 to 9, 11 and 12, 0 for the rest.
uint32_t BSUtilityShaderVertexConstants_GetSize(uint32_t a_code)
{
	switch (a_code)
	{
	case 0: return 4;
	case 1: return 0;
	case 2: return 1;
	case 3: return 0;
	case 4: return 0;
	case 5: return 1;
	case 6: return 1;
	case 7: return 1;
	case 8: return 1;
	case 9: return 1;
	case 10: return 0;
	case 11: return 1;
	case 12: return 1;
	case 13: return 2;
	}
	return 0;
}
}   // namespace f4m_14291b390

// @f4 0x14291b3f0
// BSUtilityShaderPixelConstants::GetString   bsutilityshadercommon.cpp:93
namespace f4m_14291b400 {
extern const char DAT_1430a1300[];

const char* BSUtilityShaderPixelConstants_GetString(uint32_t index)
{
    switch (index)
    {
    case 0: return "AlphaTestRef";
    case 1: return "RefractionPower";
    case 2: return "DebugColor";
    case 8: return "SplitDistances";
    case 3: return "ShadowMapProj";
    case 4: return "ShadowSampleParam";
    case 5: return "ShadowLightParam";
    case 6: return "ShadowFadeParam";
    case 7: return "VPOSOffset";
    }
    return DAT_1430a1300;
}
}   // namespace f4m_14291b400

// @f4 0x14291b490
// BSUtilityShaderPixelConstants::GetSize   bsutilityshadercommon.cpp:112
namespace f4m_14291b4a0 {
// Maps a node kind to its code.
// src: reasoned name
int MapKind(unsigned int kind)
{
    switch (kind) {
    case 0:
        return 1;
    case 2:
        return 1;
    case 3:
        return 4;
    case 4:
        return 1;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 1;
    case 8:
        return 0;
    default:
        return 0;
    }
}
}   // namespace f4m_14291b4a0

// @f4 0x14291b4f0
// BSUtilityShaderSamplers::GetString   bsutilityshadercommon.cpp:132
namespace f4m_14291b500 {
extern "C" const char DAT_1430a1340[];

extern "C" const char* BSUtilityShaderSamplers_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "BaseSampler";
    case 1:
        return "NormalSampler";
    case 2:
        return "DepthSampler";
    case 3:
        return "ShadowMapSampler";
    case 4:
        return "AdditionalAlphaMaskSampler";
    default:
        return DAT_1430a1340;
    }
}
}   // namespace f4m_14291b500

// @f4 0x14291b540
// BSUtilityShaderMacros::Get   bsutilityshadercommon.cpp:153
namespace f4m_14291b550 {
struct ShaderDefine
{
    const char* name;
    const char* definition;
};

extern const char* maxInstances;
extern unsigned DAT_146733798;
extern char buffer_f[20];
extern "C" int snprintf_s(char* buffer, unsigned __int64 count, const char* format, ...);

ShaderDefine* BSUtilityShaderMacros_Get(unsigned flags, ShaderDefine* defines)
{
    unsigned count = 0;
    if (flags & (1u << 0)) {
        ShaderDefine& define = defines[count++];
        define.name = "VC";
        define.definition = "";
    }
    if (flags & (1u << 1)) {
        ShaderDefine& define = defines[count++];
        define.name = "TEXTURE";
        define.definition = "";
    }
    if (flags & (1u << 2)) {
        ShaderDefine& define = defines[count++];
        define.name = "SKINNED";
        define.definition = "";
    }
    if (flags & (1u << 3)) {
        ShaderDefine& define = defines[count++];
        define.name = "NORMALS";
        define.definition = "";
    }
    if (flags & (1u << 4)) {
        ShaderDefine& define = defines[count++];
        define.name = "BINORMAL_TANGENT";
        define.definition = "";
    }
    if (flags & (1u << 6)) {
        ShaderDefine& define = defines[count++];
        define.name = "EYE";
        define.definition = "";
    }
    if (flags & (1u << 7)) {
        ShaderDefine& define = defines[count++];
        define.name = "ALPHA_TEST";
        define.definition = "";
    }
    if ((flags & (1u << 9)) && !(flags & (1u << 12))) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_NORMAL";
        define.definition = "";
    }
    if (flags & (1u << 10)) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_NORMAL_FALLOFF";
        define.definition = "";
    }
    if (flags & (1u << 11)) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_NORMAL_CLAMP";
        define.definition = "";
    }
    if ((flags & (1u << 12)) && !(flags & (1u << 9))) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_NORMAL_CLEAR";
        define.definition = "";
    }
    if (flags & (1u << 13)) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_DEPTH";
        define.definition = "";
    }
    if (flags & 0x1C000u) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_SHADOWMAP";
        define.definition = "";
    }
    if (flags & (1u << 15)) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_SHADOWMAP_CLAMPED";
        define.definition = "";
    }
    if (flags & (1u << 16)) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_SHADOWMAP_PB";
        define.definition = "";
    }
    if ((flags & (1u << 17)) || (flags & (1u << 19)) || (flags & (1u << 22))) {
        ShaderDefine& define = defines[count++];
        define.name = "DEBUG_COLOR";
        define.definition = "";
    }
    if (flags & (1u << 18)) {
        ShaderDefine& define = defines[count++];
        define.name = "DEBUG_SHADOWSPLIT";
        define.definition = "";
    }
    if (flags & (1u << 20)) {
        ShaderDefine& define = defines[count++];
        define.name = "GRAYSCALE_MASK";
        define.definition = "";
    }
    if (flags & (1u << 25)) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_BASE_TEXTURE";
        define.definition = "";
    }
    if (flags & (1u << 26)) {
        ShaderDefine& define = defines[count++];
        define.name = "TREE_ANIM";
        define.definition = "";
    }
    if (flags & (1u << 27)) {
        ShaderDefine& define = defines[count++];
        define.name = "LOD_OBJECT";
        define.definition = "";
    }
    if (flags & (1u << 24)) {
        ShaderDefine& define = defines[count++];
        define.name = "VATS_MASK";
        define.definition = "";
    }
    if ((flags & (1u << 9)) && (flags & (1u << 12))) {
        ShaderDefine& define = defines[count++];
        define.name = "STENCIL_ABOVE_WATER";
        define.definition = "";
    }
    if (flags & (1u << 30)) {
        ShaderDefine& define = defines[count++];
        define.name = "SPLINE";
        define.definition = "";
    }
    if (flags & (1u << 23)) {
        ShaderDefine& instance = defines[count++];
        instance.definition = "";
        if (flags & (1u << 21)) {
            instance.name = "MERGE_INSTANCED";
        } else {
            instance.name = "INSTANCED";
            const char* batchLimit;
            if ((DAT_146733798 & 1) == 0) {
                DAT_146733798 |= 1;
                snprintf_s(buffer_f, sizeof(buffer_f), "%u", 455u);
                batchLimit = buffer_f;
                maxInstances = batchLimit;
            } else {
                batchLimit = maxInstances;
            }
            ShaderDefine& batch = defines[count++];
            batch.name = "WIN32_MAX_BATCH_INSTANCES";
            batch.definition = batchLimit;
        }
    } else if (flags & (1u << 21)) {
        ShaderDefine& define = defines[count++];
        define.name = "COMBINED";
        define.definition = "";
    }
    if (flags & (1u << 28)) {
        ShaderDefine& define = defines[count++];
        define.name = "ADDITIONAL_ALPHA_MASK";
        define.definition = "";
    }
    if (flags & (1u << 29)) {
        ShaderDefine& define = defines[count++];
        define.name = "VATS_DEBUG_COLOR";
        define.definition = "";
    }
    if (flags & (1u << 8)) {
        ShaderDefine& define = defines[count++];
        define.name = "CLIP_VOLUME";
        define.definition = "";
    }
    ShaderDefine& end = defines[count++];
    end.name = 0;
    end.definition = 0;
    return defines;
}
}   // namespace f4m_14291b550

// @f4 0x14291b980
// BSUtilityShaderMacros::GetVertexShaderID   bsutilityshadercommon.cpp:261
namespace f4m_14291b990 {
uint32_t BSUtilityShaderMacros_GetVertexShaderID(uint32_t value)
{
    return value & 0xf7a5ffdf;
}
}   // namespace f4m_14291b990

// @f4 0x14291b990
// BSUtilityShaderMacros::GetPixelShaderID   bsutilityshadercommon.cpp:315
namespace f4m_14291b9a0 {
uint32_t BSUtilityShaderMacros_GetPixelShaderID(uint32_t flags)
{
    flags &= 0xfffffffb;
    if ((flags & 0x20000000) != 0)
        flags &= 0xfffffff7;
    flags &= 0xfffffb8f;
    if ((flags & 0x800000) != 0 && (flags & 0x200000) != 0)
    {
        flags &= 0xff5fffff;
        return flags;
    }
    flags &= 0xff7fffff;
    return flags;
}
}   // namespace f4m_14291b9a0

// @f4 0x14291b9d0
// BSUtilityShaderMacros::GetShaderVersion   bsutilityshadercommon.cpp:348
namespace f4m_14291b9e0 {
// src: reasoned - constant getter
int BSUtilityShaderMacros_GetShaderVersion()
{
    return 0x25;
}
}   // namespace f4m_14291b9e0

// @f4 0x14291b9e0
// <lambda_e5e578d48b21fe6cc66d561f43c9daed>::operator()   bsutilityshadercommon.cpp:230
namespace f4m_14291b9f0 {
extern unsigned char buffer_f[];
void snprintf_s(void*, int, const char*, int);

void* lambda_e5e578d4_op_call()
{
    snprintf_s(buffer_f, 0x14, "%u", 0x1c7);
    return buffer_f;
}
}   // namespace f4m_14291b9f0

// @f4 0x14291ba20
// <lambda_e5e578d48b21fe6cc66d561f43c9daed>::<helper_func_cdecl>   bsutilityshadercommon.cpp:234
namespace f4m_14291ba30 {
extern unsigned char buffer_f[];
void snprintf_s(void*, int, const char*, int);

void* lambda_e5e578d4()
{
    snprintf_s(buffer_f, 0x14, "%u", 0x1c7);
    return buffer_f;
}
}   // namespace f4m_14291ba30
