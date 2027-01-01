#pragma once
#ifndef D3D11_IGNORE_SDK_LAYERS
#define D3D11_IGNORE_SDK_LAYERS // only the debug layer; the compiler stops in it under wibo
#endif
#include <d3d11.h>
#include <string.h>

struct D3D12_BLEND_DESC;
struct GFSDK_SSAO_InputData_D3D11;
struct GFSDK_SSAO_InputData_D3D12;
struct GFSDK_SSAO_InputData_GL;
struct GFSDK_SSAO_Parameters_D3D11;
struct GFSDK_SSAO_Parameters_D3D12;
struct GFSDK_SSAO_Parameters_GL;
struct GFSDK_SSAO_RenderTargetView_D3D12;
struct ID3D12CommandQueue;
struct ID3D12DescriptorHeap;
struct ID3D12GraphicsCommandList;
struct ID3D12Resource;

struct GFSDK_SSAO_Version {
    GFSDK_SSAO_Version() : Major(3), Minor(0), Branch(1), Revision(20004593) {}
    unsigned int Major;  // 0x0
    unsigned int Minor;  // 0x4
    unsigned int Branch;  // 0x8
    unsigned int Revision;  // 0xc
};

enum GFSDK_SSAO_Status {
    GFSDK_SSAO_OK,
    GFSDK_SSAO_VERSION_MISMATCH,
    GFSDK_SSAO_NULL_ARGUMENT,
    GFSDK_SSAO_INVALID_PROJECTION_MATRIX,
    GFSDK_SSAO_INVALID_WORLD_TO_VIEW_MATRIX,
    GFSDK_SSAO_INVALID_NORMAL_TEXTURE_RESOLUTION,
    GFSDK_SSAO_INVALID_NORMAL_TEXTURE_SAMPLE_COUNT,
    GFSDK_SSAO_INVALID_VIEWPORT_DIMENSIONS,
    GFSDK_SSAO_INVALID_VIEWPORT_DEPTH_RANGE,
    GFSDK_SSAO_INVALID_OUTPUT_MSAA_SAMPLE_COUNT,
    GFSDK_SSAO_MEMORY_ALLOCATION_FAILED,
    GFSDK_SSAO_D3D_FEATURE_LEVEL_NOT_SUPPORTED,
    GFSDK_SSAO_D3D_RESOURCE_CREATION_FAILED,
    GFSDK_SSAO_GL_INVALID_TEXTURE_TARGET,
    GFSDK_SSAO_GL_INVALID_TEXTURE_OBJECT,
    GFSDK_SSAO_GL_RESOURCE_CREATION_FAILED,
    GFSDK_SSAO_GL_NULL_FUNCTION_POINTER,
    GFSDK_SSAO_GL_UNSUPPORTED_VIEWPORT,
};

enum GFSDK_SSAO_DepthTextureType {
    GFSDK_SSAO_HARDWARE_DEPTHS,
    GFSDK_SSAO_HARDWARE_DEPTHS_SUB_RANGE,
    GFSDK_SSAO_VIEW_DEPTHS,
};

enum GFSDK_SSAO_BlendMode {
    GFSDK_SSAO_OVERWRITE_RGB,
    GFSDK_SSAO_MULTIPLY_RGB,
    GFSDK_SSAO_CUSTOM_BLEND,
};

enum GFSDK_SSAO_BlurRadius {
    GFSDK_SSAO_BLUR_RADIUS_2,
    GFSDK_SSAO_BLUR_RADIUS_4,
};

enum GFSDK_SSAO_MSAAMode {
    GFSDK_SSAO_PER_PIXEL_AO,
    GFSDK_SSAO_PER_SAMPLE_AO,
};

enum GFSDK_SSAO_DepthStorage {
    GFSDK_SSAO_FP16_VIEW_DEPTHS,
    GFSDK_SSAO_FP32_VIEW_DEPTHS,
};

enum GFSDK_SSAO_DepthClampMode {
    GFSDK_SSAO_CLAMP_TO_EDGE,
    GFSDK_SSAO_CLAMP_TO_BORDER,
};

enum GFSDK_SSAO_MatrixLayout {
    GFSDK_SSAO_ROW_MAJOR_ORDER,
    GFSDK_SSAO_COLUMN_MAJOR_ORDER,
};

enum GFSDK_SSAO_RenderMask {
    GFSDK_SSAO_DRAW_Z = 1,
    GFSDK_SSAO_DRAW_AO,
    GFSDK_SSAO_DRAW_DEBUG_N = 4,
    GFSDK_SSAO_DRAW_DEBUG_X = 8,
    GFSDK_SSAO_DRAW_DEBUG_Y = 16,
    GFSDK_SSAO_DRAW_DEBUG_Z = 32,
    GFSDK_SSAO_RENDER_AO = 3,
    GFSDK_SSAO_RENDER_DEBUG_NORMAL = 5,
    GFSDK_SSAO_RENDER_DEBUG_NORMAL_X = 13,
    GFSDK_SSAO_RENDER_DEBUG_NORMAL_Y = 21,
    GFSDK_SSAO_RENDER_DEBUG_NORMAL_Z = 37,
};

enum GFSDK_SSAO_GLVersion {
    GFSDK_SSAO_GL_3_2,
    GFSDK_SSAO_GLES_3_0,
};

struct GFSDK_SSAO_ShaderResourceView_D3D12 {
    GFSDK_SSAO_ShaderResourceView_D3D12();
    ID3D12Resource * pResource;  // 0x0
    unsigned __int64 GpuHandle;  // 0x8
};

struct GFSDK_SSAO_RenderTargetView_D3D12 {
    GFSDK_SSAO_RenderTargetView_D3D12();
    ID3D12Resource * pResource;  // 0x0
    unsigned __int64 CpuHandle;  // 0x8
};

struct GFSDK_SSAO_Texture_GL {
    GFSDK_SSAO_Texture_GL(unsigned int, unsigned int);
    GFSDK_SSAO_Texture_GL();
    unsigned int Target;  // 0x0
    unsigned int TextureId;  // 0x4
};

struct GFSDK_SSAO_Float4x4 {
    GFSDK_SSAO_Float4x4(const float *);
    GFSDK_SSAO_Float4x4() {
        memset(Array, 0, sizeof(Array));
    }
    float Array[16];  // 0x0
};

struct GFSDK_SSAO_Matrix {
    GFSDK_SSAO_Matrix() : Layout(GFSDK_SSAO_ROW_MAJOR_ORDER) {}
    GFSDK_SSAO_Float4x4 Data;  // 0x0
    GFSDK_SSAO_MatrixLayout Layout;  // 0x40
};

struct GFSDK_SSAO_InputViewport {
    GFSDK_SSAO_InputViewport() : Enable(false), TopLeftX(0), TopLeftY(0), Width(0), Height(0), MinDepth(0.f), MaxDepth(1.f) {}
    unsigned int Enable;  // 0x0
    unsigned int TopLeftX;  // 0x4
    unsigned int TopLeftY;  // 0x8
    unsigned int Width;  // 0xc
    unsigned int Height;  // 0x10
    float MinDepth;  // 0x14
    float MaxDepth;  // 0x18
};

struct GFSDK_SSAO_InputDepthData {
    GFSDK_SSAO_InputDepthData() : DepthTextureType(GFSDK_SSAO_HARDWARE_DEPTHS), MetersToViewSpaceUnits(1.f) {}
    GFSDK_SSAO_DepthTextureType DepthTextureType;  // 0x0
    GFSDK_SSAO_Matrix ProjectionMatrix;  // 0x4
    float MetersToViewSpaceUnits;  // 0x48
    GFSDK_SSAO_InputViewport Viewport;  // 0x4c
};

struct GFSDK_SSAO_InputDepthData_D3D12 : public GFSDK_SSAO_InputDepthData {
    GFSDK_SSAO_ShaderResourceView_D3D12 FullResDepthTextureSRV;  // 0x68
};

struct GFSDK_SSAO_InputDepthData_D3D11 : public GFSDK_SSAO_InputDepthData {
    GFSDK_SSAO_InputDepthData_D3D11() : pFullResDepthTextureSRV(NULL) {}
    ID3D11ShaderResourceView * pFullResDepthTextureSRV;  // 0x68
};

struct GFSDK_SSAO_InputDepthData_GL : public GFSDK_SSAO_InputDepthData {
    GFSDK_SSAO_Texture_GL FullResDepthTexture;  // 0x68
};

struct GFSDK_SSAO_InputNormalData {
    GFSDK_SSAO_InputNormalData() : Enable(false), DecodeScale(1.f), DecodeBias(0.f) {}
    unsigned int Enable;  // 0x0
    GFSDK_SSAO_Matrix WorldToViewMatrix;  // 0x4
    float DecodeScale;  // 0x48
    float DecodeBias;  // 0x4c
};

struct GFSDK_SSAO_InputNormalData_D3D12 : public GFSDK_SSAO_InputNormalData {
    GFSDK_SSAO_ShaderResourceView_D3D12 FullResNormalTextureSRV;  // 0x50
};

struct GFSDK_SSAO_InputNormalData_D3D11 : public GFSDK_SSAO_InputNormalData {
    GFSDK_SSAO_InputNormalData_D3D11() : pFullResNormalTextureSRV(NULL) {}
    ID3D11ShaderResourceView * pFullResNormalTextureSRV;  // 0x50
};

struct GFSDK_SSAO_InputNormalData_GL : public GFSDK_SSAO_InputNormalData {
    GFSDK_SSAO_Texture_GL FullResNormalTexture;  // 0x50
};

struct GFSDK_SSAO_InputData_D3D12 {
    GFSDK_SSAO_InputDepthData_D3D12 DepthData;  // 0x0
    GFSDK_SSAO_InputNormalData_D3D12 NormalData;  // 0x78
};

struct GFSDK_SSAO_InputData_D3D11 {
    GFSDK_SSAO_InputDepthData_D3D11 DepthData;  // 0x0
    GFSDK_SSAO_InputNormalData_D3D11 NormalData;  // 0x70
};

struct GFSDK_SSAO_InputData_GL {
    GFSDK_SSAO_InputDepthData_GL DepthData;  // 0x0
    GFSDK_SSAO_InputNormalData_GL NormalData;  // 0x70
};

struct GFSDK_SSAO_BackgroundAO {
    GFSDK_SSAO_BackgroundAO() : Enable(false), BackgroundViewDepth(0.f) {}
    unsigned int Enable;  // 0x0
    float BackgroundViewDepth;  // 0x4
};

struct GFSDK_SSAO_DepthThreshold {
    GFSDK_SSAO_DepthThreshold() : Enable(false), MaxViewDepth(0.f), Sharpness(100.f) {}
    unsigned int Enable;  // 0x0
    float MaxViewDepth;  // 0x4
    float Sharpness;  // 0x8
};

struct GFSDK_SSAO_BlurSharpnessProfile {
    GFSDK_SSAO_BlurSharpnessProfile() : Enable(false), ForegroundSharpnessScale(4.f), ForegroundViewDepth(0.f), BackgroundViewDepth(1.f) {}
    unsigned int Enable;  // 0x0
    float ForegroundSharpnessScale;  // 0x4
    float ForegroundViewDepth;  // 0x8
    float BackgroundViewDepth;  // 0xc
};

struct GFSDK_SSAO_BlurParameters {
    GFSDK_SSAO_BlurParameters() : Enable(true), Radius(GFSDK_SSAO_BLUR_RADIUS_4), Sharpness(4.f) {}
    unsigned int Enable;  // 0x0
    GFSDK_SSAO_BlurRadius Radius;  // 0x4
    float Sharpness;  // 0x8
    GFSDK_SSAO_BlurSharpnessProfile SharpnessProfile;  // 0xc
};

struct GFSDK_SSAO_OutputParameters {
    GFSDK_SSAO_OutputParameters() : BlendMode(GFSDK_SSAO_OVERWRITE_RGB) {}
    GFSDK_SSAO_BlendMode BlendMode;  // 0x0
};

struct GFSDK_SSAO_CustomBlendState_D3D12 {
    GFSDK_SSAO_CustomBlendState_D3D12();
    D3D12_BLEND_DESC * pBlendState;  // 0x0
    const float * pBlendFactor;  // 0x8
};

struct GFSDK_SSAO_CustomBlendState_D3D11 {
    GFSDK_SSAO_CustomBlendState_D3D11() : pBlendState(NULL), pBlendFactor(NULL) {}
    ID3D11BlendState * pBlendState;  // 0x0
    const float * pBlendFactor;  // 0x8
};

struct GFSDK_SSAO_CustomBlendState_GL {
    struct {
        unsigned int ModeRGB;
        unsigned int ModeAlpha;
    } BlendEquationSeparate;
    struct {
        unsigned int SrcRGB;
        unsigned int DstRGB;
        unsigned int SrcAlpha;
        unsigned int DstAlpha;
    } BlendFuncSeparate;
    struct {
        float R;
        float G;
        float B;
        float A;
    } BlendColor;
    struct {
        unsigned char R;
        unsigned char G;
        unsigned char B;
        unsigned char A;
    } ColorMask;
};

struct GFSDK_SSAO_OutputParameters_D3D12 : public GFSDK_SSAO_OutputParameters {
    GFSDK_SSAO_OutputParameters_D3D12();
    GFSDK_SSAO_CustomBlendState_D3D12 CustomBlendState;  // 0x8
    GFSDK_SSAO_MSAAMode MSAAMode;  // 0x18
};

struct GFSDK_SSAO_OutputParameters_D3D11 : public GFSDK_SSAO_OutputParameters {
    GFSDK_SSAO_OutputParameters_D3D11() : MSAAMode(GFSDK_SSAO_PER_PIXEL_AO) {}
    GFSDK_SSAO_CustomBlendState_D3D11 CustomBlendState;  // 0x8
    GFSDK_SSAO_MSAAMode MSAAMode;  // 0x18
};

struct GFSDK_SSAO_OutputParameters_GL : public GFSDK_SSAO_OutputParameters {
    GFSDK_SSAO_CustomBlendState_GL CustomBlendState;  // 0x4
};

struct GFSDK_SSAO_Parameters {
    GFSDK_SSAO_Parameters()
        : Radius(1.f), Bias(0.1f), DetailAO(0.f), CoarseAO(1.f), PowerExponent(2.f), DepthStorage(GFSDK_SSAO_FP16_VIEW_DEPTHS),
          DepthClampMode(GFSDK_SSAO_CLAMP_TO_EDGE) {}
    float Radius;  // 0x0
    float Bias;  // 0x4
    float DetailAO;  // 0x8
    float CoarseAO;  // 0xc
    float PowerExponent;  // 0x10
    GFSDK_SSAO_BackgroundAO BackgroundAO;  // 0x14
    GFSDK_SSAO_DepthStorage DepthStorage;  // 0x1c
    GFSDK_SSAO_DepthClampMode DepthClampMode;  // 0x20
    GFSDK_SSAO_DepthThreshold DepthThreshold;  // 0x24
    GFSDK_SSAO_BlurParameters Blur;  // 0x30
};

struct GFSDK_SSAO_Parameters_D3D12 : public GFSDK_SSAO_Parameters {
    GFSDK_SSAO_OutputParameters_D3D12 Output;  // 0x50
};

struct GFSDK_SSAO_Parameters_D3D11 : public GFSDK_SSAO_Parameters {
    GFSDK_SSAO_OutputParameters_D3D11 Output;  // 0x50
};

struct GFSDK_SSAO_Parameters_GL : public GFSDK_SSAO_Parameters {
    GFSDK_SSAO_OutputParameters_GL Output;  // 0x4c
};

struct GFSDK_SSAO_CustomHeap {
    void * (*new_)(unsigned __int64);  // 0x0
    void (*delete_)(void *);  // 0x8
};

class GFSDK_SSAO_Context {
public:
    virtual unsigned int GetAllocatedVideoMemoryBytes() = 0;
};

class GFSDK_SSAO_Context_D3D11 : public GFSDK_SSAO_Context {
public:
    virtual GFSDK_SSAO_Status RenderAO(ID3D11DeviceContext *, const GFSDK_SSAO_InputData_D3D11 *, const GFSDK_SSAO_Parameters_D3D11 *, ID3D11RenderTargetView *, GFSDK_SSAO_RenderMask) = 0;
    virtual GFSDK_SSAO_Status PreCreateRTs(const GFSDK_SSAO_Parameters_D3D11 *, unsigned int, unsigned int) = 0;
    virtual void Release() = 0;
};

class GFSDK_SSAO_Context_GL : public GFSDK_SSAO_Context {
public:
    virtual GFSDK_SSAO_Status RenderAO(const GFSDK_SSAO_InputData_GL *, const GFSDK_SSAO_Parameters_GL *, unsigned int, GFSDK_SSAO_RenderMask) = 0;
    virtual GFSDK_SSAO_Status PreCreateFBOs(const GFSDK_SSAO_Parameters_GL *, unsigned int, unsigned int) = 0;
    virtual void Release() = 0;
};

struct GFSDK_SSAO_GLFunctions {
    typedef void (*glShaderSourceGLESType)(unsigned int, int, const char * const *, const int *);
    GFSDK_SSAO_GLFunctions();
    GFSDK_SSAO_GLVersion GLVersion;  // 0x0
    void (*glActiveTexture)(unsigned int);  // 0x8
    void (*glAttachShader)(unsigned int, unsigned int);  // 0x10
    void (*glBindBuffer)(unsigned int, unsigned int);  // 0x18
    void (*glBindBufferBase)(unsigned int, unsigned int, unsigned int);  // 0x20
    void (*glBindFramebuffer)(unsigned int, unsigned int);  // 0x28
    void (*glBindFragDataLocation)(unsigned int, unsigned int, const char *);  // 0x30
    void (*glBindTexture)(unsigned int, unsigned int);  // 0x38
    void (*glBindVertexArray)(unsigned int);  // 0x40
    void (*glBlendColor)(float, float, float, float);  // 0x48
    void (*glBlendEquationSeparate)(unsigned int, unsigned int);  // 0x50
    void (*glBlendFuncSeparate)(unsigned int, unsigned int, unsigned int, unsigned int);  // 0x58
    void (*glBufferData)(unsigned int, __int64, const void *, unsigned int);  // 0x60
    void (*glBufferSubData)(unsigned int, __int64, __int64, const void *);  // 0x68
    void (*glColorMaski)(unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);  // 0x70
    void (*glCompileShader)(unsigned int);  // 0x78
    unsigned int (*glCreateShader)(unsigned int);  // 0x80
    unsigned int (*glCreateProgram)();  // 0x88
    void (*glDeleteBuffers)(int, const unsigned int *);  // 0x90
    void (*glDeleteFramebuffers)(int, const unsigned int *);  // 0x98
    void (*glDeleteProgram)(unsigned int);  // 0xa0
    void (*glDeleteShader)(unsigned int);  // 0xa8
    void (*glDeleteTextures)(int, const unsigned int *);  // 0xb0
    void (*glDeleteVertexArrays)(int, const unsigned int *);  // 0xb8
    void (*glDisable)(unsigned int);  // 0xc0
    void (*glDrawBuffers)(int, const unsigned int *);  // 0xc8
    void (*glEnable)(unsigned int);  // 0xd0
    void (*glDrawArrays)(unsigned int, int, int);  // 0xd8
    void (*glFramebufferTexture)(unsigned int, unsigned int, unsigned int, int);  // 0xe0
    void (*glFramebufferTexture2D)(unsigned int, unsigned int, unsigned int, unsigned int, int);  // 0xe8
    void (*glFramebufferTextureLayer)(unsigned int, unsigned int, unsigned int, int, int);  // 0xf0
    void (*glGenBuffers)(int, unsigned int *);  // 0xf8
    void (*glGenFramebuffers)(int, unsigned int *);  // 0x100
    void (*glGenTextures)(int, unsigned int *);  // 0x108
    void (*glGenVertexArrays)(int, unsigned int *);  // 0x110
    unsigned int (*glGetError)();  // 0x118
    void (*glGetBooleani_v)(unsigned int, unsigned int, unsigned char *);  // 0x120
    void (*glGetFloatv)(unsigned int, float *);  // 0x128
    void (*glGetIntegerv)(unsigned int, int *);  // 0x130
    void (*glGetIntegeri_v)(unsigned int, unsigned int, int *);  // 0x138
    void (*glGetProgramiv)(unsigned int, unsigned int, int *);  // 0x140
    void (*glGetProgramInfoLog)(unsigned int, int, int *, char *);  // 0x148
    void (*glGetShaderiv)(unsigned int, unsigned int, int *);  // 0x150
    void (*glGetShaderInfoLog)(unsigned int, int, int *, char *);  // 0x158
    const unsigned char * (*glGetString)(unsigned int);  // 0x160
    unsigned int (*glGetUniformBlockIndex)(unsigned int, const char *);  // 0x168
    int (*glGetUniformLocation)(unsigned int, const char *);  // 0x170
    void (*glGetTexLevelParameteriv)(unsigned int, int, unsigned int, int *);  // 0x178
    unsigned char (*glIsEnabled)(unsigned int);  // 0x180
    unsigned char (*glIsEnabledi)(unsigned int, unsigned int);  // 0x188
    void (*glLinkProgram)(unsigned int);  // 0x190
    void (*glPolygonOffset)(float, float);  // 0x198
    void (*glShaderSource)(unsigned int, int, const char * const *, const int *);  // 0x1a0
    void (*glTexImage2D)(unsigned int, int, int, int, int, int, unsigned int, unsigned int, const void *);  // 0x1a8
    void (*glTexImage3D)(unsigned int, int, int, int, int, int, int, unsigned int, unsigned int, const void *);  // 0x1b0
    void (*glTexParameteri)(unsigned int, unsigned int, int);  // 0x1b8
    void (*glTexParameterfv)(unsigned int, unsigned int, const float *);  // 0x1c0
    void (*glUniform1i)(int, int);  // 0x1c8
    void (*glUniformBlockBinding)(unsigned int, unsigned int, unsigned int);  // 0x1d0
    void (*glUseProgram)(unsigned int);  // 0x1d8
    void (*glViewport)(int, int, int, int);  // 0x1e0
};

class GFSDK_SSAO_Context_D3D12 : public GFSDK_SSAO_Context {
public:
    virtual GFSDK_SSAO_Status RenderAO(ID3D12CommandQueue *, ID3D12GraphicsCommandList *, const GFSDK_SSAO_InputData_D3D12 *, const GFSDK_SSAO_Parameters_D3D12 *, GFSDK_SSAO_RenderTargetView_D3D12 *, GFSDK_SSAO_RenderMask) = 0;
    virtual GFSDK_SSAO_Status PreCreateRTs(ID3D12CommandQueue *, ID3D12GraphicsCommandList *, const GFSDK_SSAO_Parameters_D3D12 *, unsigned int, unsigned int) = 0;
    virtual void Release() = 0;
};

struct GFSDK_SSAO_HeapBaseInfo_D3D12 {
    ID3D12DescriptorHeap * pDescHeap;  // 0x0
    unsigned int BaseIndex;  // 0x8
    unsigned int NumDescriptors;  // 0xc
};
