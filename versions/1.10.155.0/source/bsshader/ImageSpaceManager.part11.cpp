#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <d3d11.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142801ec0
// BSShader::GetBonesVertexConstant   bsshader.h:257
namespace f4m_142801ed0 {
class BSImagespaceShaderVatsTargetDebug;

int BSShader_GetBonesVertexConstant(const BSImagespaceShaderVatsTargetDebug*)
{
    return 0;
}
}   // namespace f4m_142801ed0

// @f4 0x142801ed0
// BSGraphics::GetConstantGroup   bsgraphicsrenderer.inl:106
namespace f4m_142801ee0 {
// Per-thread graphics state block; .tls + 0xb20 (template VA 0x146a8cb20).
extern __declspec(thread) void* BSGraphics_pCurContext;

namespace BSGraphics {
class PixelShader;
struct ConstantGroup;
enum ConstantGroupLevel : int {
    kLow = 0,
    kMedium = 1,
    kHigh = 2
};
ConstantGroup& GetConstantGroup(PixelShader* apShader, ConstantGroupLevel aeLevel);
}

extern "C" BSGraphics::ConstantGroup& BSGraphics_Context_GetConstantBuffer(
    void* group, BSGraphics::PixelShader* shader, int level);

// src: PC_PDB_2019 0x142801ee0
BSGraphics::ConstantGroup& BSGraphics::GetConstantGroup(
    PixelShader* apShader, ConstantGroupLevel aeLevel)
{
    return BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, apShader, (int)aeLevel);
}
}   // namespace f4m_142801ee0

// @f4 0x142801f00
// BSLight::GetDynamicPosition   bslight.h:282
namespace f4m_142801f10 {
struct Object_142801f10 {
    char pad00[0x90];
    __m128 value;  // 90
};

// Copies the 16-byte vector at +0x90 out to result.
__m128* BSLight_GetDynamicPosition(Object_142801f10* object, __m128* result)
{
    *result = object->value;
    return result;
}
}   // namespace f4m_142801f10

// @f4 0x142801f10
// BSImagespaceShaderAlphaBlend::GetImagespaceFXMacros   bsimagespaceshaderalphablend.h:86
namespace f4m_142801f20 {
struct Pair142801f20 {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
Pair142801f20* BSImagespaceShaderAlphaBlend_GetImagespaceFXMacros(void* self, Pair142801f20* out)
{
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142801f20

// @f4 0x142801f20
// BSImagespaceShaderAmbientOcclusion::GetImagespaceFXMacros   bsimagespaceshaderambientocclusion.h:49
namespace f4m_142801f30 {
struct Pair142801f30 {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
Pair142801f30* BSImagespaceShaderAmbientOcclusion_GetImagespaceFXMacros(void* self, Pair142801f30* out)
{
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142801f30

// @f4 0x142801f30
// BSImagespaceShaderAmbientOcclusionBlur::GetImagespaceFXMacros   bsimagespaceshaderambientocclusionblur.h:56
namespace f4m_142801f40 {
struct Pair142801f40 {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
Pair142801f40* BSImagespaceShaderAmbientOcclusionBlur_GetImagespaceFXMacros(void* self, Pair142801f40* out)
{
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142801f40

// @f4 0x142801f40
// BSImagespaceShaderBlur11::GetImagespaceFXMacros   bsimagespaceshaderblur.h:218
namespace f4m_142801f50 {
struct Descriptor
{
    const char* unknown000;
    unsigned char* unknown008;
    void* unknown010;
    void* unknown018;
};

extern unsigned char DAT_143087a08[];

Descriptor* BSImagespaceShaderBlur11_GetImagespaceFXMacros(void* object, Descriptor* descriptor)
{
    descriptor->unknown000 = "TEXTAP";
    descriptor->unknown008 = DAT_143087a08;
    descriptor->unknown010 = nullptr;
    descriptor->unknown018 = nullptr;
    return descriptor;
}
}   // namespace f4m_142801f50

// @f4 0x142801f70
// BSImagespaceShaderBlur13::GetImagespaceFXMacros   bsimagespaceshaderblur.h:262
namespace f4m_142801f80 {
struct Table;
extern const Table DAT_143087b78;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderBlur13_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087b78;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142801f80

// @f4 0x142801fa0
// BSImagespaceShaderBlur15::GetImagespaceFXMacros   bsimagespaceshaderblur.h:309
namespace f4m_142801fb0 {
struct Table;
extern const Table DAT_143087ce8;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderBlur15_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087ce8;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142801fb0

// @f4 0x142801fd0
// BSImagespaceShaderBlur3::GetImagespaceFXMacros   bsimagespaceshaderblur.h:61
namespace f4m_142801fe0 {
struct BSGraphics_ShaderMacro // src: PDB 1.10.155
{
    const char *Name;
    const char *Definition;
};

extern const char DAT_143087464[];  // "TEXTAP"
extern const char DAT_143087460[];  // "3"

// BSImagespaceShaderBlur3::GetImagespaceFXMacros  // src: PDB 1.10.155
BSGraphics_ShaderMacro *BSImagespaceShaderBlur3_GetImagespaceFXMacros(
    void *thisPtr,
    BSGraphics_ShaderMacro *apMacros)
{
    apMacros->Name = DAT_143087464;
    apMacros->Definition = DAT_143087460;
    apMacros[1].Name = nullptr;
    apMacros[1].Definition = nullptr;
    return apMacros;
}
}   // namespace f4m_142801fe0
