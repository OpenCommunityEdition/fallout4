#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x142890bd0
// BSShader::SetupMaterial   bsshader.cpp:386
namespace f4m_142890be0 {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void SetupMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::SetupMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142890be0

// @f4 0x142890be0
// BSShader::RestoreMaterial   bsshader.cpp:396
namespace f4m_142890bf0 {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142890bf0

// @f4 0x142890bf0
// BSShader::SetupMaterialSecondary   bsshader.cpp:406
namespace f4m_142890c00 {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void SetupMaterialSecondary(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::SetupMaterialSecondary(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142890c00

// @f4 0x1428911c0
// BSShader::InvalidateSkinInstance   bsshader.cpp:303
namespace f4m_1428911d0 {
extern void* DAT_146732e08;

void BSShader_InvalidateSkinInstance()
{
    DAT_146732e08 = 0;
}
}   // namespace f4m_1428911d0
