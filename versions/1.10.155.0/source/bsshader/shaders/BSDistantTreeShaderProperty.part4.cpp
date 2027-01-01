#include "f4_common.h"
#include <intrin.h>
#include <d3d11.h>
#include <DirectXMath.h>
#include "NiPoint3A.h"

// @f4 0x1428891b0
// BSDistantTreeShaderProperty::GetRenderDepthPass   bsdistanttreeshaderproperty.cpp:139
namespace f4m_1428891c0 {
extern void* BSDistantTreeShader_pInstance;

extern void* BSRenderPass_op_new(int size);
extern void* BSRenderPass_ctor(void* object, void* data, void* owner, void* param, int a5, bool a6, void* a7);

class BSDistantTreeShaderProperty {
public:
    void* BSDistantTreeShaderProperty_GetRenderDepthPass(void* param);

    void* unk00; void* unk08; void* unk10; void* unk18;
    void* unk20; void* unk28; void* unk30; void* unk38;
    void* unk40; void* unk48; void* unk50; void* unk58;
    void* unk60; void* unk68; void* unk70; void* unk78;
    void* property;
};

void* BSDistantTreeShaderProperty::BSDistantTreeShaderProperty_GetRenderDepthPass(void* param)
{
    if (property == nullptr)
    {
        void* object = BSRenderPass_op_new(0x58);
        property = object ? BSRenderPass_ctor(object, BSDistantTreeShader_pInstance, this, param, 1, false, nullptr) : object;
    }
    return property;
}
}   // namespace f4m_1428891c0

// @f4 0x142889240
// BSDistantTreeShaderProperty::ForEachTexture   bsdistanttreeshaderproperty.cpp:154
namespace f4m_142889250 {
struct TextureResource;

class TextureVisitor {
public:
    virtual void UnusedSlot0();
    virtual int Visit(TextureResource* texture);
};

struct BSDistantTreeShaderProperty {
    char reserved[0x78];
    TextureResource* textures[1];
};

void BSDistantTreeShaderProperty_ForEachTexture(BSDistantTreeShaderProperty* property, TextureVisitor* visitor) {
    for (int index = 0; index < 1; ++index) {
        if (visitor->Visit(property->textures[index]) <= 0) {
            break;
        }
    }
}
}   // namespace f4m_142889250

// @f4 0x142b4e320
// `dynamic initializer for 'BSDistantTreeShaderProperty::ms_RTTI''   bsdistanttreeshaderproperty.cpp:22
namespace f4m_142b4e330 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDistantTreeShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDistantTreeShaderProperty type by name.  src: STRING "BSDistantTreeShaderProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSDistantTreeShaderProperty_ms_RTTI, "BSDistantTreeShaderProperty", &BSShaderProperty_ms_RTTI);
}
}   // namespace f4m_142b4e330
