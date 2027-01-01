#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/scenedata/attributes/hkxattributeholder.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        TextureStage(hkFinishLoadedObjectFlag);
        TextureStage();
        static const hkInternalClassMember Members[0];
        hkRefVariant m_texture;  // 0x0
        hkEnum<hkxMaterial::TextureType, int> m_usageHint;  // 0x8
        int m_tcoordChannel;  // 0xc
    };
    struct Property {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Property(hkFinishLoadedObjectFlag);
        Property();
        static const hkInternalClassMember Members[0];
        unsigned int m_key;  // 0x0
        unsigned int m_value;  // 0x4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxMaterial(hkFinishLoadedObjectFlag);
    hkxMaterial();
    virtual ~hkxMaterial();
    void sortTextureStageOrder();
    void addProperty(int, int);
    unsigned int getProperty(int) const;
    hkBool hasProperty(int) const;
    bool equals(const hkxMaterial *) const;
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x20
    hkArray<hkxMaterial::TextureStage, hkContainerHeapAllocator> m_stages;  // 0x28
    hkVector4f m_diffuseColor;  // 0x40
    hkVector4f m_ambientColor;  // 0x50
    hkVector4f m_specularColor;  // 0x60
    hkVector4f m_emissiveColor;  // 0x70
    hkArray<hkRefPtr<hkxMaterial>, hkContainerHeapAllocator> m_subMaterials;  // 0x80
    hkRefVariant m_extraData;  // 0x90
    float m_uvMapScale[2];  // 0x98
    float m_uvMapOffset[2];  // 0xa0
    float m_uvMapRotation;  // 0xa8
    hkEnum<hkxMaterial::UVMappingAlgorithm, unsigned int> m_uvMapAlgorithm;  // 0xac
    float m_specularMultiplier;  // 0xb0
    float m_specularExponent;  // 0xb4
    hkEnum<hkxMaterial::Transparency, unsigned char> m_transparency;  // 0xb8
    unsigned __int64 m_userData;  // 0xc0
protected:
    hkArray<hkxMaterial::Property, hkContainerHeapAllocator> m_properties;  // 0xc8
};
