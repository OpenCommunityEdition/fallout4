#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/mesh/hkmeshtexture.h"

extern const hkClass hkMeshTextureClass;
extern const hkClass hkMeshTextureRawBufferDescriptorClass;
extern const hkTypeInfo hkMeshTextureRawBufferDescriptorTypeInfo;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassMember hkMeshTexture_RawBufferDescriptorClass_Members[] = {
    {"offset", 0, 0, hkClassMember::TYPE_INT64, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMeshTexture::RawBufferDescriptor, m_offset), 0},
    {"stride", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMeshTexture::RawBufferDescriptor, m_stride), 0},
    {"numElements", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMeshTexture::RawBufferDescriptor, m_numElements), 0},
};

const hkClass hkMeshTextureRawBufferDescriptorClass(
    "hkMeshTextureRawBufferDescriptor",
    0,
    sizeof(hkMeshTexture::RawBufferDescriptor),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMeshTexture_RawBufferDescriptorClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkMeshTexture::RawBufferDescriptor::staticClass() {
    return hkMeshTextureRawBufferDescriptorClass;
}

static void finishLoadedObjecthkMeshTextureRawBufferDescriptor(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMeshTexture::RawBufferDescriptor(f);
}

static void cleanupLoadedObjecthkMeshTextureRawBufferDescriptor(void *p) {
    static_cast<hkMeshTexture::RawBufferDescriptor *>(p)->~RawBufferDescriptor();
}

const hkTypeInfo hkMeshTextureRawBufferDescriptorTypeInfo(
    "hkMeshTextureRawBufferDescriptor",
    "!hkMeshTexture::RawBufferDescriptor",
    finishLoadedObjecthkMeshTextureRawBufferDescriptor,
    cleanupLoadedObjecthkMeshTextureRawBufferDescriptor,
    0,
    sizeof(hkMeshTexture::RawBufferDescriptor));

static const hkInternalClassEnumItem hkMeshTextureFormatEnumItems[] = {
    {0, "Unknown"},
    {1, "PNG"},
    {2, "TGA"},
    {3, "BMP"},
    {4, "DDS"},
    {5, "RAW"},
};

static const hkInternalClassEnumItem hkMeshTextureFilterModeEnumItems[] = {
    {0, "POINT"},
    {1, "LINEAR"},
    {2, "ANISOTROPIC"},
};

static const hkInternalClassEnumItem hkMeshTextureTextureUsageTypeEnumItems[] = {
    {0, "UNKNOWN"},
    {1, "DIFFUSE"},
    {2, "REFLECTION"},
    {3, "BUMP"},
    {4, "NORMAL"},
    {5, "DISPLACEMENT"},
    {6, "SPECULAR"},
    {7, "SPECULARANDGLOSS"},
    {8, "OPACITY"},
    {9, "EMISSIVE"},
    {10, "REFRACTION"},
    {11, "GLOSS"},
    {12, "DOMINANTS"},
    {13, "NOTEXPORTED"},
};

static const hkInternalClassEnum hkMeshTextureEnums[] = {
    {"Format", hkMeshTextureFormatEnumItems, 6, 0, 0},
    {"FilterMode", hkMeshTextureFilterModeEnumItems, 3, 0, 0},
    {"TextureUsageType", hkMeshTextureTextureUsageTypeEnumItems, 14, 0, 0},
};

const hkClassEnum *hkMeshTextureFormatEnum = reinterpret_cast<const hkClassEnum *>(&hkMeshTextureEnums[0]);
const hkClassEnum *hkMeshTextureFilterModeEnum = reinterpret_cast<const hkClassEnum *>(&hkMeshTextureEnums[1]);
const hkClassEnum *hkMeshTextureTextureUsageTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkMeshTextureEnums[2]);

const hkClass hkMeshTextureClass(
    "hkMeshTexture",
    &hkReferencedObjectClass,
    sizeof(hkMeshTexture),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkMeshTextureEnums),
    3,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkMeshTexture::staticClass() {
    return hkMeshTextureClass;
}
