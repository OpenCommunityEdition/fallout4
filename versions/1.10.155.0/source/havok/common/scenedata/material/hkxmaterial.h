#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/scenedata/attributes/hkxattributeholder.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkxMaterial;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T> class hkRefPtr;

class hkxMaterial : public hkxAttributeHolder {
public:
    enum UVMappingAlgorithm {
        UVMA_SRT,
        UVMA_TRS,
        UVMA_3DSMAX_STYLE,
        UVMA_MAYA_STYLE,
    };
    enum Transparency {
        transp_none,
        transp_alpha = 2,
        transp_additive,
        transp_colorkey,
        transp_subtractive = 9,
    };
    enum TextureType {
        TEX_UNKNOWN,
        TEX_DIFFUSE,
        TEX_REFLECTION,
        TEX_BUMP,
        TEX_NORMAL,
        TEX_DISPLACEMENT,
        TEX_SPECULAR,
        TEX_SPECULARANDGLOSS,
        TEX_OPACITY,
        TEX_EMISSIVE,
        TEX_REFRACTION,
        TEX_GLOSS,
        TEX_DOMINANTS,
        TEX_NOTEXPORTED,
    };
    enum PropertyKey {
        PROPERTY_MTL_TYPE_BLEND = 1,
        PROPERTY_MTL_UV_ID_STAGE0 = 256,
        PROPERTY_MTL_UV_ID_STAGE1,
        PROPERTY_MTL_UV_ID_STAGE2,
        PROPERTY_MTL_UV_ID_STAGE3,
        PROPERTY_MTL_UV_ID_STAGE4,
        PROPERTY_MTL_UV_ID_STAGE5,
        PROPERTY_MTL_UV_ID_STAGE6,
        PROPERTY_MTL_UV_ID_STAGE7,
        PROPERTY_MTL_UV_ID_STAGE8,
        PROPERTY_MTL_UV_ID_STAGE9,
        PROPERTY_MTL_UV_ID_STAGE10,
        PROPERTY_MTL_UV_ID_STAGE11,
        PROPERTY_MTL_UV_ID_STAGE12,
        PROPERTY_MTL_UV_ID_STAGE13,
        PROPERTY_MTL_UV_ID_STAGE14,
        PROPERTY_MTL_UV_ID_STAGE15,
        PROPERTY_MTL_UV_ID_STAGE_MAX,
    };
    struct TextureStage {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TextureStage);
        static const hkClass &staticClass();
        TextureStage(hkFinishLoadedObjectFlag f) : m_texture(f) {}
        TextureStage();
        static const hkInternalClassMember Members[];
        hkRefVariant m_texture;
        hkEnum<TextureType, int> m_usageHint;
        int m_tcoordChannel;
    };
    struct Property {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Property);
        static const hkClass &staticClass();
        Property(hkFinishLoadedObjectFlag f) {}
        Property() {}
        static const hkInternalClassMember Members[];
        unsigned int m_key;
        unsigned int m_value;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkxMaterial);
    static const hkClass &staticClass();
    hkxMaterial(hkFinishLoadedObjectFlag f)
        : hkxAttributeHolder(f), m_name(f), m_stages(f), m_subMaterials(f), m_extraData(f), m_properties(f) {}
    hkxMaterial();
    virtual ~hkxMaterial();
    void sortTextureStageOrder();
    void addProperty(int, int);
    unsigned int getProperty(int) const;
    hkBool hasProperty(int) const;
    bool equals(const hkxMaterial *) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkArray<TextureStage, hkContainerHeapAllocator> m_stages;
    hkVector4f m_diffuseColor;
    hkVector4f m_ambientColor;
    hkVector4f m_specularColor;
    hkVector4f m_emissiveColor;
    hkArray<hkRefPtr<hkxMaterial>, hkContainerHeapAllocator> m_subMaterials;
    hkRefVariant m_extraData;
    float m_uvMapScale[2];
    float m_uvMapOffset[2];
    float m_uvMapRotation;
    hkEnum<UVMappingAlgorithm, unsigned int> m_uvMapAlgorithm;
    float m_specularMultiplier;
    float m_specularExponent;
    hkEnum<Transparency, unsigned char> m_transparency;
    unsigned __int64 m_userData;
protected:
    hkArray<Property, hkContainerHeapAllocator> m_properties;
};
