#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <d3d11.h>
#include <type_traits>

// @f4 0x1428c8510
// BSImagespaceShader::SetupGeometry   bsimagespaceshader.cpp:276
namespace f4m_1428c8520 {
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    GpuBuffer*& GetVertexConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x620;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }

    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct ImageResource;
struct ShaderResource;

struct BSImagespaceShader {
    void BSImagespaceShader_SetupGeometry(uint32_t technique);
};

struct RenderTargetInfo {
    uint32_t width;
    uint32_t height;
    uint8_t rest[24];
};

struct RendererState {
    RenderTargetInfo targets[1];
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

struct ShaderConstantStore {
    Float4* GetVertexConstants()
    {
        return RenderField<Float4*>(this, 0x30);
    }

    Float4* GetPixelConstants()
    {
        return RenderField<Float4*>(this, 0x40);
    }
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }

    uint8_t GetVertexParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x68;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }

    void BindVertexConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[7](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern ShaderBufferLayout* BSShader_pCurrentVertexShader;
extern ShaderConstantStore* DAT_146733330;
extern RendererState BSGraphics_gRenderTargetManager;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
int32_t ImageSpaceTexture_GetRenderTarget(ImageResource* image);
void ImageSpaceTexture_SetToDevice(ImageResource* image, uint32_t slot);
void ImageSpaceTexture_SetVSTextureToDevice(ShaderResource* resource, uint32_t slot);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(RendererState* state);
void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(RendererState* state);
ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_2(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();

static inline void MapBuffer(ShaderBufferSlot* slot)
{
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }
}

static inline void StoreConstant(const Float4& value, float* target)
{
    target[0] = value.x;
    target[1] = value.y;
    target[2] = value.z;
    target[3] = value.w;
}

void BSImagespaceShader::BSImagespaceShader_SetupGeometry(uint32_t)
{
    ImageResource** images = RenderField<ImageResource**>(this, 0x160);
    RendererState* renderer = &BSGraphics_gRenderTargetManager;
    int32_t targetIndex = ImageSpaceTexture_GetRenderTarget(images[0]);
    float width = static_cast<float>(static_cast<uint32_t>(static_cast<float>(renderer->targets[targetIndex].width) * DAT_143850cb8));
    if (!(width > 1.0f))
        width = 1.0f;
    float halfTexelX = 0.5f / width;
    float height = static_cast<float>(static_cast<uint32_t>(static_cast<float>(renderer->targets[targetIndex].height) * DAT_143850cbc));
    if (!(height > 1.0f))
        height = 1.0f;
    float halfTexelY = 0.5f / height;

    ShaderBufferLayout* vertexLayout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* vertexSlot = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, vertexLayout, 2);
    MapBuffer(vertexSlot);
    ShaderBufferLayout* pixelLayout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* pixelSlot = BSGraphics_Context_GetConstantBuffer_2(BSGraphics_pCurContext, pixelLayout, 2);
    MapBuffer(pixelSlot);

    uint8_t index = BSShader_pCurrentVertexShader->GetVertexParameterIndex(0);
    if (index != UINT8_MAX) {
        float* offset = vertexSlot->constants + index;
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        offset[2] = halfTexelX;
        offset[3] = halfTexelY;
    }
    for (uint32_t i = 1; i < RenderField<uint32_t>(this, 0x1f0); ++i) {
        uint8_t vertexIndex = BSShader_pCurrentVertexShader->GetVertexParameterIndex(i);
        if (vertexIndex != UINT8_MAX)
            StoreConstant(DAT_146733330->GetVertexConstants()[static_cast<int32_t>(i) - 1], vertexSlot->constants + vertexIndex);
    }
    for (int32_t i = 0; static_cast<uint32_t>(i) < RenderField<uint32_t>(this, 0x208); ++i) {
        uint8_t pixelIndex = BSShader_pCurrentPixelShader->GetParameterIndex(i);
        if (pixelIndex != UINT8_MAX)
            StoreConstant(DAT_146733330->GetPixelConstants()[i], pixelSlot->constants + pixelIndex);
    }

    BSGraphics_CheckCurrentThread();
    if (vertexSlot->buffer)
        BSGraphics_pContext->Unmap(vertexSlot->buffer);
    if (pixelSlot->buffer)
        BSGraphics_pContext->Unmap(pixelSlot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    TextureStage& stage = GetTextureStage();
    GpuBuffer*& vertexBinding = stage.GetVertexConstantBuffer(constantBufferSlot);
    if (vertexSlot->buffer != vertexBinding) {
        BSGraphics_pContext->BindVertexConstantBuffer(constantBufferSlot, &vertexSlot->buffer);
        vertexBinding = vertexSlot->buffer;
    }
    GpuBuffer*& pixelBinding = stage.GetPixelConstantBuffer(constantBufferSlot);
    if (pixelSlot->buffer != pixelBinding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &pixelSlot->buffer);
        pixelBinding = pixelSlot->buffer;
    }

    for (uint32_t i = 0; i < RenderField<uint32_t>(this, 0x220); ++i) {
        ImageResource* image = RenderField<ImageResource**>(this, 0x160)[RenderField<uint32_t>(this, 0x1bc) + i];
        if (image)
            ImageSpaceTexture_SetToDevice(image, i);
    }
    if (RenderField<bool>(this, 0x1c0))
        BSGraphics_RenderTargetManager_SetCurrentViewportDefault(renderer);
    else
        BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(renderer);
    for (uint32_t i = 0; i < RenderField<uint32_t>(this, 0x238); ++i) {
        ShaderResource* resource = RenderField<ShaderResource**>(this, 0x178)[i];
        if (resource)
            ImageSpaceTexture_SetVSTextureToDevice(resource, i);
    }
}
}   // namespace f4m_1428c8520

// @f4 0x1428c8910
// BSImagespaceShader::RestoreGeometry   bsimagespaceshader.cpp:369
namespace f4m_1428c8920 {
struct Object_1428c8920 {
    char pad00[0x160];
    void** passes;       // 160
    char pad168[0xb8];
    uint32_t count;      // 220
};
void ImageSpaceTexture_ClearFromDevice(void* pass, uint32_t index);

// Runs ImageSpaceTexture_ClearFromDevice on each pass (they start at index 1) that exists.
void BSImagespaceShader_RestoreGeometry(Object_1428c8920* object)
{
    for (uint32_t i = 0; i < object->count; ++i) {
        void* pass = object->passes[i + 1];
        if (pass) {
            ImageSpaceTexture_ClearFromDevice(pass, i);
        }
    }
}
}   // namespace f4m_1428c8920

// @f4 0x1428c8970
// BSImagespaceShader::SetupComputeShaderResources   bsimagespaceshader.cpp:477
namespace f4m_1428c8980 {
class ImageSpaceTexture
{
public:
    void SetCSTextureToDevice(unsigned int slot);  // src: PC_PDB_2019 0x1428cdbd0
};

namespace BSGraphics
{
    // src: reasoned names for the compute shader's constant buffer and mapped data.
    class ConstantGroup
    {
    public:
        ID3D11Buffer* buffer;
        float* data;
    };

    class ComputeShader
    {
    public:
        std::aligned_storage<0x68, 8>::type shaderState;
        uint8_t constantOffsets[32];  // src: reasoned name for the constant register lookup.
    };

    enum ConstantGroupLevel
    {
        kGeometry = 2  // src: reasoned name for the per-dispatch constant group.
    };

    class Renderer
    {
    public:
        // src: PC_PDB_2019 0x1428c9120
        ConstantGroup* GetShaderConstantGroup(ComputeShader* shader, ConstantGroupLevel level);
    };

    void CheckCurrentThread();  // src: PC_PDB_2019 0x141d1ebb0
}

struct ImageSpaceConstant
{
    float values[4];  // src: reasoned name for the four components of a shader constant.
};

class ImageSpaceShaderParam
{
public:
    std::aligned_storage<0x40, 8>::type parameterState;
    ImageSpaceConstant* pixelConstants;  // src: reasoned name from the shader parameter setters.
};

extern BSGraphics::ComputeShader* BSShader_pCurrentComputeShader;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern ImageSpaceShaderParam* DAT_146733330;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 base and member layouts of BSImagespaceShader.
class BSShader
{
protected:
    bool BeginTechniqueCS(unsigned int technique);  // src: PC_PDB_2019 0x142891fb0

private:
    virtual void ReloadShaders(bool reloadAll);  // src: PC_PDB_2019 0x142891430
    std::aligned_storage<0x110, 8>::type shaderState;
};

class ImageSpaceEffect
{
protected:
    std::aligned_storage<0x48, 8>::type effectState;
    ImageSpaceTexture** textures;
    std::aligned_storage<0x54, 4>::type textureState;
    unsigned int firstTexture;
    std::aligned_storage<0x8, 8>::type effectFlags;
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    virtual void SetupComputeShaderResources(bool aUpdateConstantBuffers);

private:
    const char* pTechniqueName;
    const char* pFXFilename;
    unsigned int uiVersion;
    unsigned char ucMinTempRegisters;
    struct ConstantNames : BSTArrayHeapAllocator, BSTArrayBase {};
    ConstantNames VertexConstantNamesA;
    ConstantNames PixelConstantNamesA;
    ConstantNames TextureNamesA;
    ConstantNames VSTextureNamesA;
};

// src: PC_PDB_2019 0x1428c8980
void BSImagespaceShader::SetupComputeShaderResources(bool aUpdateConstantBuffers)
{
    BeginTechniqueCS(0);
    if (!BSShader_pCurrentComputeShader)
        return;

    unsigned int textureIndex = 0;
    if (aUpdateConstantBuffers)
    {
        BSGraphics::ConstantGroup* group =
            BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentComputeShader, BSGraphics::kGeometry);
        unsigned int index = 0;
        if (index < PixelConstantNamesA.size)
        {
            // Q14: Advance the source byte offset separately from the register index.
            size_t sourceOffset = 0;
            do
            {
                uint8_t offset = BSShader_pCurrentComputeShader->constantOffsets[index];
                if (offset != UINT8_MAX)
                {
                    const uint8_t* constants =
                        reinterpret_cast<const uint8_t*>(DAT_146733330->pixelConstants);
                    float* destination = group->data + offset;
                    const ImageSpaceConstant& source =
                        *reinterpret_cast<const ImageSpaceConstant*>(constants + sourceOffset);
                    destination[0] = source.values[0];
                    destination[1] = source.values[1];
                    destination[2] = source.values[2];
                    destination[3] = source.values[3];
                }

                ++index;
                sourceOffset += sizeof(ImageSpaceConstant);
            } while (index < PixelConstantNamesA.size);
        }

        BSGraphics::CheckCurrentThread();
        if (group->buffer)
            BSGraphics_pContext->Unmap(group->buffer, 0);

        BSGraphics::CheckCurrentThread();
        BSGraphics_pContext->CSSetConstantBuffers(BSGraphics::kGeometry, 1, &group->buffer);
    }

    for (; textureIndex < TextureNamesA.size; ++textureIndex)
    {
        ImageSpaceTexture* texture = textures[firstTexture + textureIndex];
        if (texture)
            texture->SetCSTextureToDevice(textureIndex);
    }
}
}   // namespace f4m_1428c8980
