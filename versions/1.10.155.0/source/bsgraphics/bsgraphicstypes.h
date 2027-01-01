#pragma once
#include <directxmath.h>
#include <xmmintrin.h>
#include "bsmain/bstexturestreamertypes.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nirect.h"

class BSDynamicTriShape;
namespace BSGraphics { class IndexBuffer; struct CubeMapRenderTargetProperties; struct DepthStencilTargetProperties; struct RenderTargetProperties; }
namespace BSTextureStreamer { struct ChunkDesc; }

namespace BSGraphics {

enum CommandBufferCommand {
    COMMAND_END,
    COMMAND_VERTEX_CONSTANT,
    COMMAND_PIXEL_CONSTANT,
    COMMAND_PIXEL_TEXTURE,
    COMMAND_DRAW,
};

enum Format {
    FORMAT_NONE,
    FORMAT_R32G32B32A32_TYPELESS,
    FORMAT_R32G32B32A32_FLOAT,
    FORMAT_R32G32B32A32_UINT,
    FORMAT_R32G32B32A32_SINT,
    FORMAT_R32G32B32_TYPELESS,
    FORMAT_R32G32B32_FLOAT,
    FORMAT_R32G32B32_UINT,
    FORMAT_R32G32B32_SINT,
    FORMAT_R16G16B16A16_TYPELESS,
    FORMAT_R16G16B16A16_FLOAT,
    FORMAT_R16G16B16A16_UNORM,
    FORMAT_R16G16B16A16_UINT,
    FORMAT_R16G16B16A16_SNORM,
    FORMAT_R16G16B16A16_SINT,
    FORMAT_R32G32_TYPELESS,
    FORMAT_R32G32_FLOAT,
    FORMAT_R32G32_UINT,
    FORMAT_R32G32_SINT,
    FORMAT_R32G8X24_TYPELESS,
    FORMAT_D32_FLOAT_S8X24_UINT,
    FORMAT_R32_FLOAT_X8X24_TYPELESS,
    FORMAT_X32_TYPELESS_G8X24_UINT,
    FORMAT_R10G10B10A2_TYPELESS,
    FORMAT_R10G10B10A2_UNORM,
    FORMAT_R10G10B10A2_UINT,
    FORMAT_R11G11B10_FLOAT,
    FORMAT_R8G8B8A8_TYPELESS,
    FORMAT_R8G8B8A8_UNORM,
    FORMAT_R8G8B8A8_UNORM_SRGB,
    FORMAT_R8G8B8A8_UINT,
    FORMAT_R8G8B8A8_SNORM,
    FORMAT_R8G8B8A8_SINT,
    FORMAT_R16G16_TYPELESS,
    FORMAT_R16G16_FLOAT,
    FORMAT_R16G16_UNORM,
    FORMAT_R16G16_UINT,
    FORMAT_R16G16_SNORM,
    FORMAT_R16G16_SINT,
    FORMAT_R32_TYPELESS,
    FORMAT_D32_FLOAT,
    FORMAT_R32_FLOAT,
    FORMAT_R32_UINT,
    FORMAT_R32_SINT,
    FORMAT_R24G8_TYPELESS,
    FORMAT_D24_UNORM_S8_UINT,
    FORMAT_R24_UNORM_X8_TYPELESS,
    FORMAT_X24_TYPELESS_G8_UINT,
    FORMAT_R8G8_TYPELESS,
    FORMAT_R8G8_UNORM,
    FORMAT_R8G8_UINT,
    FORMAT_R8G8_SNORM,
    FORMAT_R8G8_SINT,
    FORMAT_R16_TYPELESS,
    FORMAT_R16_FLOAT,
    FORMAT_D16_UNORM,
    FORMAT_R16_UNORM,
    FORMAT_R16_UINT,
    FORMAT_R16_SNORM,
    FORMAT_R16_SINT,
    FORMAT_R8_TYPELESS,
    FORMAT_R8_UNORM,
    FORMAT_R8_UINT,
    FORMAT_R8_SNORM,
    FORMAT_R8_SINT,
    FORMAT_A8_UNORM,
    FORMAT_R1_UNORM,
    FORMAT_R9G9B9E5_SHAREDEXP,
    FORMAT_R8G8_B8G8_UNORM,
    FORMAT_G8R8_G8B8_UNORM,
    FORMAT_BC1_TYPELESS,
    FORMAT_BC1_UNORM,
    FORMAT_BC1_UNORM_SRGB,
    FORMAT_BC2_TYPELESS,
    FORMAT_BC2_UNORM,
    FORMAT_BC2_UNORM_SRGB,
    FORMAT_BC3_TYPELESS,
    FORMAT_BC3_UNORM,
    FORMAT_BC3_UNORM_SRGB,
    FORMAT_BC4_TYPELESS,
    FORMAT_BC4_UNORM,
    FORMAT_BC4_SNORM,
    FORMAT_BC5_TYPELESS,
    FORMAT_BC5_UNORM,
    FORMAT_BC5_SNORM,
    FORMAT_B5G6R5_UNORM,
    FORMAT_B5G5R5A1_UNORM,
    FORMAT_B8G8R8A8_UNORM,
    FORMAT_B8G8R8X8_UNORM,
    FORMAT_R10G10B10_XR_BIAS_A2_UNORM,
    FORMAT_B8G8R8A8_TYPELESS,
    FORMAT_B8G8R8A8_UNORM_SRGB,
    FORMAT_B8G8R8X8_TYPELESS,
    FORMAT_B8G8R8X8_UNORM_SRGB,
    FORMAT_BC6H_TYPELESS,
    FORMAT_BC6H_UF16,
    FORMAT_BC6H_SF16,
    FORMAT_BC7_TYPELESS,
    FORMAT_BC7_UNORM,
    FORMAT_BC7_UNORM_SRGB,
    FORMAT_COUNT,
};

enum SetRenderTargetMode {
    SRTM_CLEAR,
    SRTM_CLEAR_DEPTH,
    SRTM_CLEAR_STENCIL,
    SRTM_NO_CLEAR,
    SRTM_RESTORE = 3,
    SRTM_FORCE_COPY_RESTORE,
    SRTM_INIT,
};

enum VertexDescEntry {
    VERTEX_DESC_ENTRY_POSITION,
    VERTEX_DESC_ENTRY_TEXCOORD0,
    VERTEX_DESC_ENTRY_TEXCOORD1,
    VERTEX_DESC_ENTRY_NORMAL,
    VERTEX_DESC_ENTRY_BINORMAL,
    VERTEX_DESC_ENTRY_COLOR,
    VERTEX_DESC_ENTRY_SKINNING_DATA,
    VERTEX_DESC_ENTRY_LANDSCAPE_DATA,
    VERTEX_DESC_ENTRY_EYE_DATA,
    VERTEX_DESC_ENTRY_INSTANCE,
    VERTEX_DESC_ENTRY_COUNT,
};

enum InstanceDescEntry {
    INSTANCE_DESC_ENTRY_1,
    INSTANCE_DESC_ENTRY_2,
    INSTANCE_DESC_ENTRY_3,
    INSTANCE_DESC_ENTRY_4,
    INSTANCE_DESC_ENTRY_COUNT,
};

enum ClearDepthStencilTarget {
    CLEAR_DEPTH_STENCIL_TARGET_DEPTH = 1,
    CLEAR_DEPTH_STENCIL_TARGET_STENCIL,
    CLEAR_DEPTH_STENCIL_TARGET_ALL,
};

enum TextureAddressMode {
    TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
    TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
    TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
    TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T,
    TEXTURE_ADDRESS_MODE_COUNT,
    TEXTURE_ADDRESS_MODE_DEFAULT = 0,
};

enum TextureFilterMode {
    TEXTURE_FILTER_MODE_NEAREST,
    TEXTURE_FILTER_MODE_BILERP,
    TEXTURE_FILTER_MODE_TRILERP,
    TEXTURE_FILTER_MODE_ANISO,
    TEXTURE_FILTER_MODE_COMP_BILERP,
    TEXTURE_FILTER_MODE_COUNT,
    TEXTURE_FILTER_MODE_DEFAULT = 3,
};

enum TextureFileFormat {
    TEXTURE_FILE_FORMAT_BMP,
    TEXTURE_FILE_FORMAT_JPG,
    TEXTURE_FILE_FORMAT_TGA,
    TEXTURE_FILE_FORMAT_PNG,
    TEXTURE_FILE_FORMAT_DDS,
    TEXTURE_FILE_FORMAT_PPM,
    TEXTURE_FILE_FORMAT_DIB,
    TEXTURE_FILE_FORMAT_HDR,
    TEXTURE_FILE_FORMAT_PFM,
};

enum AlphaBlendMode {
    ALPHA_BLEND_MODE_DISABLED,
    ALPHA_BLEND_MODE_SRCALPHA_INVSRCALPHA,
    ALPHA_BLEND_MODE_SRCALPHA_ONE,
    ALPHA_BLEND_MODE_DEST_ZERO,
    ALPHA_BLEND_MODE_ONE_INVSRCALPHA,
    ALPHA_BLEND_MODE_ONE_ONE,
    ALPHA_BLEND_MODE_WEAPON_BLOOD,
    ALPHA_BLEND_MODE_COUNT,
    ALPHA_BLEND_MODE_DEFAULT = 0,
};

enum AlphaBlendAlphaToCoverage {
    ALPHA_BLEND_ALPHA_TO_COVERAGE_DISABLED,
    ALPHA_BLEND_ALPHA_TO_COVERAGE_ENABLED,
    ALPHA_BLEND_ALPHA_TO_COVERAGE_COUNT,
    ALPHA_BLEND_ALPHA_TO_COVERAGE_DEFAULT = 0,
};

enum AlphaBlendWriteMode {
    ALPHA_BLEND_WRITE_MODE_DISABLED,
    ALPHA_BLEND_WRITE_MODE_RGB,
    ALPHA_BLEND_WRITE_MODE_RGBA,
    ALPHA_BLEND_WRITE_MODE_RG,
    ALPHA_BLEND_WRITE_MODE_BA,
    ALPHA_BLEND_WRITE_MODE_R,
    ALPHA_BLEND_WRITE_MODE_G,
    ALPHA_BLEND_WRITE_MODE_B,
    ALPHA_BLEND_WRITE_MODE_A,
    ALPHA_BLEND_WRITE_MODE_A_TARGET0,
    ALPHA_BLEND_WRITE_MODE_A_TARGET1,
    ALPHA_BLEND_WRITE_MODE_A_TARGET2,
    ALPHA_BLEND_WRITE_MODE_A_TARGET3,
    ALPHA_BLEND_WRITE_MODE_COUNT,
    ALPHA_BLEND_WRITE_MODE_DEFAULT = 1,
};

enum DepthStencilDepthMode {
    DEPTH_STENCIL_DEPTH_MODE_DISABLED,
    DEPTH_STENCIL_DEPTH_MODE_TEST,
    DEPTH_STENCIL_DEPTH_MODE_WRITE,
    DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE,
    DEPTH_STENCIL_DEPTH_MODE_TESTEQUAL,
    DEPTH_STENCIL_DEPTH_MODE_TESTGREATEREQUAL,
    DEPTH_STENCIL_DEPTH_MODE_TESTGREATER,
    DEPTH_STENCIL_DEPTH_MODE_COUNT,
    DEPTH_STENCIL_DEPTH_MODE_DEFAULT = 3,
};

enum DepthStencilStencilMode {
    DEPTH_STENCIL_STENCIL_MODE_DISABLED,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00000001,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00000010,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00000100,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00001000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00010000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00100000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM01000000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM10000000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_INCREMENT,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_GREATER_KEEP,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00000001,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00000010,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00000100,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00001000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00010000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00100000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM01000000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM10000000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00000010,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00000100,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00001000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00010000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00100000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM01000000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM10000000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_NOT_EQUAL_REPLACE_RM00000001,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00000010,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00000100,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00001000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00010000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00100000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM01000000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM10000000,
    DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_WM00000000,
    DEPTH_STENCIL_STENCIL_MODE_COUNT,
    DEPTH_STENCIL_STENCIL_MODE_DEFAULT = 0,
};

enum DepthStencilExtraMode {
    DEPTH_STENCIL_EX_DISABLED,
    DEPTH_STENCIL_EX_DFLIGHT_STEP0,
    DEPTH_STENCIL_EX_DFLIGHT_STEP1,
    DEPTH_STENCIL_EX_DFLIGHT_EXCLUSIVE0,
    DEPTH_STENCIL_EX_DFLIGHT_EXCLUSIVE1,
    DEPTH_STENCIL_EX_DFLIGHT_EXCLUSIVECLEAR,
    DEPTH_STENCIL_EX_DFDIRLIGHT_SINGLE,
    DEPTH_STENCIL_EX_DFDIRLIGHT_STEPS,
    DEPTH_STENCIL_EX_DFDIRLIGHT_STEPS_BLEND0,
    DEPTH_STENCIL_EX_DFDIRLIGHT_STEPS_BLEND1,
    DEPTH_STENCIL_EX_DFDIRLIGHT_FINAL,
    DEPTH_STENCIL_EX_CHARACTER_LIGHT_TEST,
    DEPTH_STENCIL_EX_CHARACTER_LIGHT_MASK,
    DEPTH_STENCIL_EX_CHARACTER_LIGHT_MASK_DEPTH_TEST_ONLY,
    DEPTH_STENCIL_EX_CLEAR_01111111,
    DEPTH_STENCIL_EX_COUNT,
};

enum RasterStateFillMode {
    RASTER_STATE_FILL_MODE_SOLID,
    RASTER_STATE_FILL_MODE_WIREFRAME,
    RASTER_STATE_FILL_MODE_COUNT,
    RASTER_STATE_FILL_MODE_DEFAULT = 0,
};

enum RasterStateCullMode {
    RASTER_STATE_CULL_MODE_NONE,
    RASTER_STATE_CULL_MODE_BACK,
    RASTER_STATE_CULL_MODE_FRONT,
    RASTER_STATE_CULL_MODE_COUNT,
    RASTER_STATE_CULL_MODE_DEFAULT = 1,
};

enum RasterStateDepthBiasMode {
    RASTER_STATE_DEPTHBIAS_MODE_NONE,
    RASTER_STATE_DEPTHBIAS_MODE_ONE,
    RASTER_STATE_DEPTHBIAS_MODE_TWO,
    RASTER_STATE_DEPTHBIAS_MODE_THREE,
    RASTER_STATE_DEPTHBIAS_MODE_AURORA,
    RASTER_STATE_DEPTHBIAS_MODE_MOON_AND_STARS,
    RASTER_STATE_DEPTHBIAS_MODE_WIREFRAME_BASE,
    RASTER_STATE_DEPTHBIAS_MODE_WIREFRAME_DECAL,
    RASTER_STATE_DEPTHBIAS_MODE_SHADOWMAP,
    RASTER_STATE_DEPTHBIAS_MODE_COUNT,
    RASTER_STATE_DEPTHBIAS_MODE_DEFAULT = 0,
};

enum RasterStateScissorMode {
    RASTER_STATE_SCISSOR_MODE_DISABLED,
    RASTER_STATE_SCISSOR_MODE_ENABLED,
    RASTER_STATE_SCISSOR_MODE_COUNT,
    RASTER_STATE_SCISSOR_MODE_DEFAULT = 0,
};

enum RasterStatePolygonStippleMode {
    RASTER_STATE_POLYGON_STIPPLE_MODE_DISABLED,
    RASTER_STATE_POLYGON_STIPPLE_MODE_ENABLED,
    RASTER_STATE_POLYGON_STIPPLE_MODE_COUNT,
    RASTER_STATE_POLYGON_STIPPLE_MODE_DEFAULT = 0,
};

enum ConstantGroupLevel {
    CONSTANT_GROUP_LEVEL_TECHNIQUE,
    CONSTANT_GROUP_LEVEL_MATERIAL,
    CONSTANT_GROUP_LEVEL_GEOMETRY,
    CONSTANT_GROUP_LEVEL_COUNT,
    CONSTANT_GROUP_LEVEL_CUBEMAP_INDEX = 8,
    CONSTANT_GROUP_LEVEL_PREVIOUS_BONES,
    CONSTANT_GROUP_LEVEL_BONES,
    CONSTANT_GROUP_LEVEL_SUB_INDEX,
    CONSTANT_GROUP_LEVEL_FACE_CUSTOMIZATION,
    CONSTANT_GROUP_LEVEL_INSTANCE,
};

enum Usage {
    USAGE_DEFAULT,
    USAGE_IMMUTABLE,
    USAGE_DYNAMIC,
    USAGE_STAGING,
};

enum Map {
    MAP_READ = 1,
    MAP_WRITE,
    MAP_READ_WRITE,
    MAP_WRITE_DISCARD,
    MAP_WRITE_NO_OVERWRITE,
};

enum ParticleIndexType {
    PARTICLE_INDEX_TYPE_PARTICLE,
    PARTICLE_INDEX_TYPE_STRIP,
};

enum ComputeMode : unsigned int {
    COMPUTE_MODE_RENDER,
    COMPUTE_MODE_TOTAL,
    COMPUTE_MODE_OFF = 1,
};

enum ComputeContextId : unsigned int {
    COMPUTE_CONTEXT_LOWP,
    COMPUTE_CONTEXT_HIGHP,
    COMPUTE_CONTEXT_COUNT,
};

struct VertexDesc {
    unsigned char EntriesA[10];  // 0x0
};

struct InstanceDesc {
    unsigned char EntriesA[4];  // 0x0
};

struct ApplicationWindowProperties {
    unsigned int uiWidth;  // 0x0
    unsigned int uiHeight;  // 0x4
    int iX;  // 0x8
    int iY;  // 0xc
    unsigned int uiRefreshRate;  // 0x10
    bool bFullScreen;  // 0x14
    bool bBorderlessWindow;  // 0x15
    bool bVSync;  // 0x16
    unsigned int uiPresentInterval;  // 0x18
};

struct RenderTargetProperties {
    RenderTargetProperties(unsigned int auiWidth, unsigned int auiHeight, BSGraphics::Format aeFormat) :
        uiWidth(auiWidth),
        uiHeight(auiHeight),
        eFormat(aeFormat),
        uiMultiSample(0),
        bCopyable(false),
        bSupportUnorderedAccess(false),
        bAllowMipGeneration(false),
        bForceLinear(false),
        iMipLevel(-1),
        uiTextureTarget(0),
        bEnableFastClear(false) {
    }
    RenderTargetProperties() {}
    bool operator==(const BSGraphics::RenderTargetProperties & arOther) const {
        return uiWidth == arOther.uiWidth && uiHeight == arOther.uiHeight && eFormat == arOther.eFormat && uiMultiSample == arOther.uiMultiSample && bCopyable == arOther.bCopyable && bSupportUnorderedAccess == arOther.bSupportUnorderedAccess && bAllowMipGeneration == arOther.bAllowMipGeneration && bForceLinear == arOther.bForceLinear && iMipLevel == arOther.iMipLevel && uiTextureTarget == arOther.uiTextureTarget && bEnableFastClear == arOther.bEnableFastClear;
    }
    unsigned int uiWidth;  // 0x0
    unsigned int uiHeight;  // 0x4
    BSGraphics::Format eFormat;  // 0x8
    unsigned int uiMultiSample;  // 0xc
    bool bCopyable;  // 0x10
    bool bSupportUnorderedAccess;  // 0x11
    bool bAllowMipGeneration;  // 0x12
    bool bForceLinear;  // 0x13
    int iMipLevel;  // 0x14
    unsigned int uiTextureTarget;  // 0x18
    bool bEnableFastClear;  // 0x1c
};

struct DepthStencilTargetProperties {
    DepthStencilTargetProperties(unsigned int auiWidth, unsigned int auiHeight) :
        uiWidth(auiWidth),
        uiHeight(auiHeight),
        uiArraySize(1),
        uiMultiSample(0),
        iAlias(0),
        bSampleable(true),
        bHTILE(false),
        Stencil(true),
        Use16BitsDepth(false) {
    }
    DepthStencilTargetProperties() {}
    bool operator==(const BSGraphics::DepthStencilTargetProperties & arOther) const {
        return uiWidth == arOther.uiWidth && uiHeight == arOther.uiHeight && uiArraySize == arOther.uiArraySize && uiMultiSample == arOther.uiMultiSample && iAlias == arOther.iAlias && bSampleable == arOther.bSampleable && bHTILE == arOther.bHTILE && Stencil == arOther.Stencil && Use16BitsDepth == arOther.Use16BitsDepth;
    }
    unsigned int uiWidth;  // 0x0
    unsigned int uiHeight;  // 0x4
    unsigned int uiArraySize;  // 0x8
    unsigned int uiMultiSample;  // 0xc
    int iAlias;  // 0x10
    bool bSampleable;  // 0x14
    bool bHTILE;  // 0x15
    bool Stencil;  // 0x16
    bool Use16BitsDepth;  // 0x17
};

struct CubeMapRenderTargetProperties {
    CubeMapRenderTargetProperties(unsigned int auiWidth, unsigned int auiHeight, BSGraphics::Format aeFormat, unsigned int auiMultiSample, bool abSampleable, int aiAlias, int ai360Alias) :
        uiWidth(auiWidth),
        uiHeight(auiHeight),
        eFormat(aeFormat),
        uiMultiSample(auiMultiSample),
        bSampleable(abSampleable),
        iAlias(aiAlias),
        i360Alias(ai360Alias),
        i360Group(-1),
        i360TileHeight(0) {
    }
    CubeMapRenderTargetProperties() {}
    bool operator==(const BSGraphics::CubeMapRenderTargetProperties & arOther) const {
        return uiWidth == arOther.uiWidth && uiHeight == arOther.uiHeight && eFormat == arOther.eFormat && uiMultiSample == arOther.uiMultiSample && bSampleable == arOther.bSampleable && iAlias == arOther.iAlias && i360Alias == arOther.i360Alias && i360Group == arOther.i360Group && i360TileHeight == arOther.i360TileHeight;
    }
    unsigned int uiWidth;  // 0x0
    unsigned int uiHeight;  // 0x4
    BSGraphics::Format eFormat;  // 0x8
    unsigned int uiMultiSample;  // 0xc
    bool bSampleable;  // 0x10
    int iAlias;  // 0x14
    int i360Alias;  // 0x18
    int i360Group;  // 0x1c
    int i360TileHeight;  // 0x20
};

struct ShaderMacro {
    void Set(const char * apName, const char * apDef) {
        Name = apName;
        Definition = apDef;
    }
    const char * Name;  // 0x0
    const char * Definition;  // 0x8
};

struct TextureInfo {
    unsigned int uiWidth;  // 0x0
    unsigned int uiHeight;  // 0x4
    unsigned int uiMipmapLevels;  // 0x8
};

struct CommandBufferHeader {
    static const unsigned int MAX_DRAWS;
    unsigned int uiVertexCBSize;  // 0x0
    unsigned char uiNumDraws;  // 0x4
    unsigned char uiTextureCount;  // 0x5
    unsigned char ShaderResourceCount;  // 0x6
    unsigned char uiStencilRef;  // 0x7
    unsigned int uiBoneSize;  // 0x8
    BSGraphics::RasterStateCullMode uiCullMode;  // 0xc
    BSGraphics::DepthStencilStencilMode uiStencilMode;  // 0x10
    unsigned int uiStartIndex[10];  // 0x14
    unsigned int uiIndexCount[10];  // 0x3c
    BSDynamicTriShape * pDynamicTriShape;  // 0x68
    BSGraphics::IndexBuffer * pIB;  // 0x70
    unsigned int LandConstantOffset;  // 0x78
    unsigned int TreeAnimConstantOffset;  // 0x7c
    unsigned int WindConstantOffset;  // 0x80
};

struct TextureStreamData {
    BSTextureStreamer::ChunkDesc * QChunkA() { return reinterpret_cast<BSTextureStreamer::ChunkDesc *>(this + 1); }
    const BSTextureStreamer::ChunkDesc * QChunkA() const { return reinterpret_cast<const BSTextureStreamer::ChunkDesc *>(this + 1); }
    unsigned int * QUncompressedSizesA() { return reinterpret_cast<unsigned int *>(QChunkA() + ucChunkCount); }
    const unsigned int * QUncompressedSizesA() const { return reinterpret_cast<const unsigned int *>(QChunkA() + ucChunkCount); }
    unsigned int uiRefCount;  // 0x0
    unsigned char ucDataFileIndex;  // 0x4
    unsigned char ucChunkCount;  // 0x5
    unsigned short usMinLOD;  // 0x6
};

struct ViewData {
    ViewData() : kViewPort(0.0f, 1.0f, 1.0f, 0.0f), kViewDepthRange(NiPoint2::ZERO) {}
    NiRect<float> kViewPort;  // 0x0
    NiPoint2 kViewDepthRange;  // 0x10
    __m128 kViewUp;  // 0x20
    __m128 kViewRight;  // 0x30
    __m128 kViewDir;  // 0x40
    DirectX::XMMATRIX kViewMat;  // 0x50
    DirectX::XMMATRIX kProjMat;  // 0x90
    DirectX::XMMATRIX kViewProjMat;  // 0xd0
    DirectX::XMMATRIX kViewProjUnjittered;  // 0x110
    DirectX::XMMATRIX kCurrentViewProjUnjittered;  // 0x150
    DirectX::XMMATRIX kPreviousViewProjUnjittered;  // 0x190
    DirectX::XMMATRIX kInv1stPersonProjMat;  // 0x1d0
};

}  // namespace BSGraphics

#ifdef BETAVERSION
namespace BSGraphics {

enum RenderStatsGroup {
    RENDER_STATS_GROUP_WATER_UPDATE,
    RENDER_STATS_GROUP_UPDATE_OFFSCREEN_BUFFERS,
    RENDER_STATS_GROUP_DEFERRED_PREPASS,
    RENDER_STATS_GROUP_DEFERRED_DECALS,
    RENDER_STATS_GROUP_DEFERRED_LIGHTS,
    RENDER_STATS_GROUP_DEFERRED_COMPOSITE,
    RENDER_STATS_GROUP_FORWARD,
    RENDER_STATS_GROUP_REFRACTION,
    RENDER_STATS_GROUP_IGNORE,
    RENDER_STATS_GROUP_TOTAL,
    RENDER_STATS_GROUP_COUNT,
};

}  // namespace BSGraphics
#endif
