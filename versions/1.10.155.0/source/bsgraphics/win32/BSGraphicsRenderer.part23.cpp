#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141d12970
// BSGraphics::Renderer::DoZPrePass   bsgraphicsrenderer.cpp:10332
namespace f4m_141d12980 {
// Direct3D 11 layouts (public API facts: vtable slot order and struct fields).
struct BufferDesc
{
    uint32_t byteWidth;
    uint32_t usage;
    uint32_t bindFlags;
    uint32_t cpuAccessFlags;
    uint32_t miscFlags;
    uint32_t structureByteStride;
};

struct MappedSubresource
{
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

class GraphicsBuffer
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void GetType();
    virtual void SetEvictionPriority();
    virtual void GetEvictionPriority();
    virtual void GetDesc(BufferDesc* desc);
};

class DeviceContext
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers(uint32_t slot, uint32_t count, GraphicsBuffer* const* buffers);
    virtual void PSSetShaderResources(uint32_t slot, uint32_t count, void* const* views);
    virtual void PSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void PSSetSamplers(uint32_t slot, uint32_t count, void* const* samplers);
    virtual void VSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void DrawIndexed();
    virtual void Draw(uint32_t vertexCount, uint32_t startVertex);
    virtual void Map(GraphicsBuffer* resource, uint32_t subresource, uint32_t mapType, uint32_t mapFlags, MappedSubresource* mapped);
    virtual void Unmap(GraphicsBuffer* resource, uint32_t subresource);
    virtual void PSSetConstantBuffers(uint32_t slot, uint32_t count, GraphicsBuffer* const* buffers);
    virtual void IASetInputLayout(void* layout);
    virtual void IASetVertexBuffers(uint32_t slot, uint32_t count, void* const* buffers, const uint32_t* strides, const uint32_t* offsets);
    virtual void IASetIndexBuffer(void* buffer, uint32_t format, uint32_t offset);
    virtual void DrawIndexedInstanced();
    virtual void DrawInstanced();
    virtual void GSSetConstantBuffers();
    virtual void GSSetShader();
    virtual void IASetPrimitiveTopology(uint32_t topology);
    virtual void VSSetShaderResources(uint32_t slot, uint32_t count, void* const* views);
    virtual void VSSetSamplers();
    virtual void Begin();
    virtual void End();
    virtual void GetData();
    virtual void SetPredication();
    virtual void GSSetShaderResources();
    virtual void GSSetSamplers();
    virtual void OMSetRenderTargets();
    virtual void OMSetRenderTargetsAndUnorderedAccessViews();
    virtual void OMSetBlendState();
    virtual void OMSetDepthStencilState();
    virtual void SOSetTargets();
    virtual void DrawAuto();
    virtual void DrawIndexedInstancedIndirect();
    virtual void DrawInstancedIndirect();
    virtual void Dispatch();
    virtual void DispatchIndirect();
    virtual void RSSetState(void* state);
};

struct ShaderObject
{
    void* unk00;
    void* shader;
};

struct ShadowState
{
    uint32_t flags;          // 000
    uint32_t unk004;         // 004
    uint32_t unk008[3];      // 008
    uint32_t unk014;         // 014
    uint32_t unk018;         // 018
    uint32_t unk01C[39];     // 01C
    int32_t unk0B8;          // 0B8
    uint32_t unk0BC[2];      // 0BC
    int32_t unk0C4;          // 0C4
    uint32_t unk0C8[346];    // 0C8
    GraphicsBuffer* vertexConstants2;   // 630
    void* unk638[2];         // 638
    GraphicsBuffer* pixelConstants2;    // 648
    void* unk650[6];         // 650
    int64_t unk680;          // 680
    ShaderObject* vertexShader;   // 688
    void* unk690[2];         // 690
    ShaderObject* pixelShader;    // 6A0
    uint32_t topology;       // 6A8
};

struct RenderContext
{
    uint8_t unk0000[0x1B70];
    ShadowState state;       // 1B70
};

struct StreamedTexture
{
    void* unk00[3];          // 00
    void* view;              // 18
    void* unk20;             // 20
    void** event;            // 28
    uint32_t unk30[5];       // 30
    uint32_t pending;        // 44
    uint8_t unk48[6];        // 48
    volatile uint8_t busy;   // 4E
};

struct StreamedBuffer
{
    void* unk00;             // 00
    void* view;              // 08
    void* unk10[3];          // 10
    void** event;            // 28
    uint32_t pending;        // 30
};

struct TexturePair
{
    void* unk00;             // 00
    StreamedTexture* first;  // 08
    StreamedTexture* second; // 10
};

struct DrawObject
{
    uint8_t unk000[0x70];
    __m128 rotate[3];        // 070
    __m128 translate;        // 0A0
    uint8_t unk0B0[0x98];
    TexturePair* textures;   // 148
    uint8_t unk150[0x20];
    StreamedBuffer* buffer;  // 170
    StreamedTexture* texture;// 178
    uint32_t unk180[8];      // 180
};

struct BatchA { uint64_t unk00[4]; };
struct BatchB { uint64_t unk00[9]; };

struct BatchC
{
    DrawObject* object;      // 00
    uint32_t vertexCount;    // 08
    uint16_t fill;           // 0C
    uint16_t cull;           // 0E
};

struct SurfaceInfo
{
    void* view;              // 00
    uint8_t unk08[0x34];
    uint8_t samplerMode;     // 3C
};

struct LayerInfo
{
    uint8_t unk00[0x2A];
    uint8_t level;           // 2A
};

struct BatchD
{
    DrawObject* object;      // 00
    uint32_t vertexCount;    // 08
    uint16_t fill;           // 0C
    uint16_t cull;           // 0E
    SurfaceInfo* surface;    // 10
    LayerInfo* layer;        // 18
    uint32_t color[4];       // 20
    uint32_t sampler;        // 30
};

struct ConstantsC
{
    __m128 world[4];         // 00
    uint32_t extra[8];       // 40
};

struct ConstantsD
{
    __m128 world[4];         // 00
    uint32_t color[4];       // 40
    uint32_t extra[8];       // 50
};

struct PixelConstantsD
{
    float level;
    float range;
};

struct LoaderOwner
{
    void* unk00;
    void* loader;
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long ms, int alertable);

extern __declspec(thread) DeviceContext* BSGraphics_pContext;
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

extern uint32_t BSGraphics_ZPrePassDrawDataCount;
extern uint32_t BSGraphics_FPZPrePassDrawDataCount;
extern uint32_t BSGraphics_AlphaTestZPrePassDrawDataCount;
extern uint32_t BSGraphics_FPAlphaTestZPrePassDrawDataCount;
extern uint32_t BSGraphics_MergeInstancedZPrePassDrawDataCount;
extern uint32_t BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount;

extern ShaderObject* BSGraphics_pZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestZPrePassShaderPS;
extern ShaderObject* BSGraphics_pZMergeInstancedZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestMergeInstancedZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS;
extern GraphicsBuffer* BSGraphics_pZPrePassConstantBuffer;
extern GraphicsBuffer* BSGraphics_pAlphaTestZPrePassConstantBufferPS;
extern GraphicsBuffer* BSGraphics_pMergeInstancedZPrePassConstantBuffer;

extern BatchA BSGraphics_pZPrePassDrawDataA[];
extern BatchA BSGraphics_pFPZPrePassDrawDataA[];
extern BatchC BSGraphics_pMergeInstancedZPrePassDrawDataA[];
extern BatchB BSGraphics_pAlphaTestZPrePassDrawDataA[];
extern BatchB BSGraphics_pFPAlphaTestZPrePassDrawDataA[];
extern BatchD BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[];

extern void* BSGraphics_RasterStateObject[][3][9][2];
extern void* DAT_14609d350[][80];
extern LoaderOwner* BSGraphics_pData;
extern uint8_t BSGraphics_gState;
extern const __m128 DirectX_g_XMMask3;
extern const __m128i DirectX_g_XMIdentityR3;

void BSGraphics_SetDirtyStates(int a, int b);
void BSGraphics_State_SetCameraData(void* target, void* source, bool flag, float a, float b);
__declspec(noalias) void BSGraphics_RenderZPrePass(ShadowState* state, BatchA* batch, uint64_t* last, uint16_t* fill, uint16_t* cull);
__declspec(noalias) void BSGraphics_RenderAlphaTestZPrePass(ShadowState* state, BatchB* batch, uint64_t* last, uint16_t* fill, uint16_t* cull, uint64_t* lastTexture);
void BSD3DResourceCreator_EscalatePriorityForResource(void* loader, void* resource, int flag);
void BSD3DResourceCreator_Flush(void* loader, DeviceContext* context);

static inline void WaitForTexture(StreamedTexture* texture, DeviceContext* context)
{
    if (texture)
    {
        if (texture->pending > 0)
            BSD3DResourceCreator_EscalatePriorityForResource(BSGraphics_pData->loader, texture, 0);
        while (texture->busy)
            BSD3DResourceCreator_Flush(BSGraphics_pData->loader, context);
        if (texture->pending > 0)
            WaitForSingleObjectEx(*texture->event, 0xFFFFFFFF, 0);
    }
}

static inline void WaitForBuffer(StreamedBuffer* buffer)
{
    if (buffer->pending > 0)
    {
        BSD3DResourceCreator_EscalatePriorityForResource(BSGraphics_pData->loader, buffer, 1);
        if (buffer->pending > 0)
            WaitForSingleObjectEx(*buffer->event, 0xFFFFFFFF, 0);
    }
}

struct Matrix
{
    __m128 r[4];
};

static inline Matrix Transpose(const Matrix& m)
{
    __m128 t1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    __m128 t3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xEE);
    __m128 t2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    __m128 t4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xEE);
    Matrix result;
    result.r[0] = _mm_shuffle_ps(t1, t2, 0x88);
    result.r[1] = _mm_shuffle_ps(t1, t2, 0xDD);
    result.r[2] = _mm_shuffle_ps(t3, t4, 0x88);
    result.r[3] = _mm_shuffle_ps(t3, t4, 0xDD);
    return result;
}

static inline void StoreWorld(__m128* out, const DrawObject* object)
{
    __m128 t = object->translate;
    Matrix m;
    m.r[3] = DirectX_g_XMMask3;
    __m128 scale = _mm_shuffle_ps(t, t, 0xFF);
    m.r[3] = _mm_and_ps(m.r[3], t);
    m.r[3] = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(m.r[3]), DirectX_g_XMIdentityR3));
    m.r[0] = _mm_mul_ps(object->rotate[0], scale);
    m.r[2] = _mm_mul_ps(object->rotate[2], scale);
    m.r[1] = _mm_mul_ps(object->rotate[1], scale);
    *(Matrix*)out = Transpose(m);
}

static inline ShadowState* GetState()
{
    RenderContext* rc = BSGraphics_pCurContext;
    return rc ? &rc->state : &BSGraphics_pDefaultContext->state;
}

void BSGraphics_Renderer_DoZPrePass(void* unused, void* firstTarget, void* secondTarget, float a4, float a5, float a6, float a7)
{
    uint64_t last1, last2, lastTexture2, last3, last4, lastTexture4;
    BufferDesc desc5, desc6;
    MappedSubresource mapped5, mapped6;
    void* views5[4];
    void* views6[4];
    if (BSGraphics_ZPrePassDrawDataCount + BSGraphics_FPZPrePassDrawDataCount + BSGraphics_AlphaTestZPrePassDrawDataCount + BSGraphics_FPAlphaTestZPrePassDrawDataCount + BSGraphics_MergeInstancedZPrePassDrawDataCount + BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount == 0)
        return;

    ShadowState* state = GetState();
    state->flags &= ~0x20;
    BSGraphics_SetDirtyStates(0, 0);
    if (state->topology != 4)
    {
        state->topology = 4;
        BSGraphics_pContext->IASetPrimitiveTopology(4);
    }

    uint16_t fill = 0xFFFF;
    uint16_t cull = 0xFFFF;

    if (BSGraphics_FPAlphaTestZPrePassDrawDataCount + BSGraphics_FPZPrePassDrawDataCount != 0)
    {
        if (firstTarget)
        {
            BSGraphics_State_SetCameraData(&BSGraphics_gState, firstTarget, true, a4, a5);
            BSGraphics_SetDirtyStates(0, 0);
        }
        if (BSGraphics_pAlphaTestZPrePassShader)
        {
            if (BSGraphics_FPZPrePassDrawDataCount)
            {
                BSGraphics_pContext->VSSetShader(BSGraphics_pZPrePassShader->shader, 0, 0);
                state->vertexShader = BSGraphics_pZPrePassShader;
                BSGraphics_pContext->PSSetShader(0, 0, 0);
                state->pixelShader = 0;
                BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
                state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
                last1 = 0;
                uint32_t count = BSGraphics_FPZPrePassDrawDataCount < 0x4000 ? BSGraphics_FPZPrePassDrawDataCount : 0x4000;
                for (uint32_t i = 0; i < count; ++i)
                    BSGraphics_RenderZPrePass(state, &BSGraphics_pFPZPrePassDrawDataA[i], &last1, &fill, &cull);
            }
            if (BSGraphics_pAlphaTestZPrePassShader && BSGraphics_pAlphaTestZPrePassShaderPS && BSGraphics_FPAlphaTestZPrePassDrawDataCount > 0)
            {
                BSGraphics_pContext->VSSetShader(BSGraphics_pAlphaTestZPrePassShader->shader, 0, 0);
                state->vertexShader = BSGraphics_pAlphaTestZPrePassShader;
                BSGraphics_pContext->PSSetShader(BSGraphics_pAlphaTestZPrePassShaderPS->shader, 0, 0);
                state->pixelShader = BSGraphics_pAlphaTestZPrePassShaderPS;
                BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
                state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
                BSGraphics_pContext->PSSetConstantBuffers(2, 1, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);
                state->pixelConstants2 = BSGraphics_pAlphaTestZPrePassConstantBufferPS;
                last2 = 0;
                lastTexture2 = 0;
                uint32_t count = BSGraphics_FPAlphaTestZPrePassDrawDataCount < 0x4000 ? BSGraphics_FPAlphaTestZPrePassDrawDataCount : 0x4000;
                for (uint32_t i = 0; i < count; ++i)
                    BSGraphics_RenderAlphaTestZPrePass(state, &BSGraphics_pFPAlphaTestZPrePassDrawDataA[i], &last2, &fill, &cull, &lastTexture2);
                state->unk018 |= 1;
                state->unk014 |= 1;
            }
        }
    }

    if (secondTarget)
    {
        BSGraphics_State_SetCameraData(&BSGraphics_gState, secondTarget, true, a6, a7);
        BSGraphics_SetDirtyStates(0, 0);
    }

    if (BSGraphics_pZPrePassShader && BSGraphics_ZPrePassDrawDataCount > 0)
    {
        BSGraphics_pContext->VSSetShader(BSGraphics_pZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pZPrePassShader;
        BSGraphics_pContext->PSSetShader(0, 0, 0);
        state->pixelShader = 0;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
        last3 = 0;
        uint32_t count = BSGraphics_ZPrePassDrawDataCount < 0x4000 ? BSGraphics_ZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
            BSGraphics_RenderZPrePass(state, &BSGraphics_pZPrePassDrawDataA[i], &last3, &fill, &cull);
    }

    if (BSGraphics_pAlphaTestZPrePassShader && BSGraphics_pAlphaTestZPrePassShaderPS && BSGraphics_AlphaTestZPrePassDrawDataCount > 0)
    {
        BSGraphics_pContext->VSSetShader(BSGraphics_pAlphaTestZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pAlphaTestZPrePassShader;
        BSGraphics_pContext->PSSetShader(BSGraphics_pAlphaTestZPrePassShaderPS->shader, 0, 0);
        state->pixelShader = BSGraphics_pAlphaTestZPrePassShaderPS;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
        BSGraphics_pContext->PSSetConstantBuffers(2, 1, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);
        state->pixelConstants2 = BSGraphics_pAlphaTestZPrePassConstantBufferPS;
        last4 = 0;
        lastTexture4 = 0;
        uint32_t count = BSGraphics_AlphaTestZPrePassDrawDataCount < 0x4000 ? BSGraphics_AlphaTestZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
            BSGraphics_RenderAlphaTestZPrePass(state, &BSGraphics_pAlphaTestZPrePassDrawDataA[i], &last4, &fill, &cull, &lastTexture4);
        state->unk018 |= 1;
        state->unk014 |= 1;
    }

    if (BSGraphics_pZMergeInstancedZPrePassShader && BSGraphics_MergeInstancedZPrePassDrawDataCount > 0)
    {
        BSGraphics_pMergeInstancedZPrePassConstantBuffer->GetDesc(&desc5);
        BSGraphics_pContext->VSSetShader(BSGraphics_pZMergeInstancedZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pZMergeInstancedZPrePassShader;
        BSGraphics_pContext->PSSetShader(0, 0, 0);
        state->pixelShader = 0;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pMergeInstancedZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pMergeInstancedZPrePassConstantBuffer;
        BSGraphics_pContext->IASetInputLayout(0);
        BSGraphics_pContext->IASetIndexBuffer(0, 0, 0);
        BSGraphics_pContext->IASetVertexBuffers(0, 0, 0, 0, 0);
        uint32_t count = BSGraphics_MergeInstancedZPrePassDrawDataCount < 0x4000 ? BSGraphics_MergeInstancedZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
        {
            DrawObject* object = BSGraphics_pMergeInstancedZPrePassDrawDataA[i].object;
            BSGraphics_pContext->Map(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0, 4, 0, &mapped5);
            ConstantsC* constants = static_cast<ConstantsC*>(mapped5.data);
            StoreWorld(constants->world, object);
            memcpy_s(static_cast<ConstantsC*>(mapped5.data)->extra, desc5.byteWidth, object->unk180, 0x20);
            BSGraphics_pContext->Unmap(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0);
            TexturePair* pair = object->textures;
            WaitForTexture(pair->first, BSGraphics_pContext);
            views5[0] = pair->first->view;
            WaitForTexture(pair->second, BSGraphics_pContext);
            views5[1] = pair->second->view;
            WaitForTexture(object->texture, BSGraphics_pContext);
            views5[2] = object->texture->view;
            WaitForBuffer(object->buffer);
            views5[3] = object->buffer->view;
            BSGraphics_pContext->VSSetShaderResources(4, 4, views5);
            if (fill != BSGraphics_pMergeInstancedZPrePassDrawDataA[i].fill || cull != BSGraphics_pMergeInstancedZPrePassDrawDataA[i].cull)
            {
                fill = BSGraphics_pMergeInstancedZPrePassDrawDataA[i].fill;
                cull = BSGraphics_pMergeInstancedZPrePassDrawDataA[i].cull;
                BSGraphics_pContext->RSSetState(BSGraphics_RasterStateObject[state->unk0B8][fill][cull][state->unk0C4]);
            }
            BSGraphics_pContext->Draw(BSGraphics_pMergeInstancedZPrePassDrawDataA[i].vertexCount, 0);
        }
        state->unk004 &= 0xFFFFFF0F;
    }

    if (BSGraphics_pAlphaTestMergeInstancedZPrePassShader && BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS && BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount > 0)
    {
        BSGraphics_pContext->VSSetShader(BSGraphics_pAlphaTestMergeInstancedZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pAlphaTestMergeInstancedZPrePassShader;
        BSGraphics_pContext->PSSetShader(BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS->shader, 0, 0);
        state->pixelShader = BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pMergeInstancedZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pMergeInstancedZPrePassConstantBuffer;
        BSGraphics_pContext->PSSetConstantBuffers(2, 1, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);
        state->pixelConstants2 = BSGraphics_pAlphaTestZPrePassConstantBufferPS;
        BSGraphics_pMergeInstancedZPrePassConstantBuffer->GetDesc(&desc6);
        void* lastSampler = 0;
        uint32_t count = BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount < 0x4000 ? BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
        {
            DrawObject* object = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].object;
            LayerInfo* layer = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].layer;
            SurfaceInfo* surface = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].surface;
            BSGraphics_pContext->Map(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0, 4, 0, &mapped6);
            StoreWorld(static_cast<ConstantsD*>(mapped6.data)->world, object);
            ConstantsD* constants = static_cast<ConstantsD*>(mapped6.data);
            constants->color[0] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[0];
            constants->color[1] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[1];
            constants->color[2] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[2];
            constants->color[3] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[3];
            memcpy_s(static_cast<ConstantsD*>(mapped6.data)->extra, desc6.byteWidth, object->unk180, 0x20);
            BSGraphics_pContext->Unmap(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0);
            TexturePair* pair = object->textures;
            WaitForTexture(pair->first, BSGraphics_pContext);
            views6[0] = pair->first->view;
            WaitForTexture(pair->second, BSGraphics_pContext);
            views6[1] = pair->second->view;
            WaitForTexture(object->texture, BSGraphics_pContext);
            views6[2] = object->texture->view;
            WaitForBuffer(object->buffer);
            views6[3] = object->buffer->view;
            BSGraphics_pContext->VSSetShaderResources(4, 4, views6);
            bool fixed = object->unk180[3] != 0;
            BSGraphics_pContext->Map(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0, 4, 0, &mapped6);
            static_cast<PixelConstantsD*>(mapped6.data)->level = (float)layer->level * 0.00392156886f + 0.00392152928f;
            static_cast<PixelConstantsD*>(mapped6.data)->range = fixed ? 0.0f : 10000.0f;
            BSGraphics_pContext->Unmap(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0);
            BSGraphics_pContext->PSSetShaderResources(0, 1, &surface->view);
            void* sampler = DAT_14609d350[BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].sampler][surface->samplerMode];
            if (lastSampler != sampler)
            {
                lastSampler = sampler;
                BSGraphics_pContext->PSSetSamplers(0, 1, &sampler);
            }
            if (fill != BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].fill || cull != BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].cull)
            {
                fill = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].fill;
                cull = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].cull;
                BSGraphics_pContext->RSSetState(BSGraphics_RasterStateObject[state->unk0B8][fill][cull][state->unk0C4]);
            }
            BSGraphics_pContext->Draw(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].vertexCount, 0);
        }
        state->unk018 |= 1;
        state->unk014 |= 1;
    }

    state->flags |= 8;
    state->unk680 = -1;
}
}   // namespace f4m_141d12980
