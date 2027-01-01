#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x142ae9e10
// `dynamic initializer for 'hkxMaterialTextureStageClass''   hkxmaterialreflection.cpp:165
namespace f4m_142ae9e20 {
struct hkClass
{
    uint8_t classData[0x50];
};
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass hkxMaterialTextureStageClass_f;
extern hkClassMember hkxMaterial_TextureStageClass_Members_f;
extern const uint8_t hkxMaterialTextureStage_Default[];

void hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int objectSize, const hkClass** interfaces,
                   int interfaceCount, const hkClassEnum* enums, int enumCount, const hkClassMember* members,
                   int memberCount, const void* defaults, const hkCustomAttributes* attributes, uint32_t flags,
                   uint32_t version);

// Static initializer: builds the reflection class of hkxMaterialTextureStage.
void init_hkxMaterialTextureStageClass()
{
    hkClass_ctor(&hkxMaterialTextureStageClass_f, "hkxMaterialTextureStage", 0, 0x10, 0, 0, 0, 0, &hkxMaterial_TextureStageClass_Members_f, 3, hkxMaterialTextureStage_Default, 0, 0,
                  1);
}
}   // namespace f4m_142ae9e20
