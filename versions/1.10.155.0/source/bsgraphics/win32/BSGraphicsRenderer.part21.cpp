#include "f4_common.h"
#include <windows.h>
#include <d3d11.h>
#include <intrin.h>
#include <string.h>

// @f4 0x141d163f0
// BSGraphics::AllocateAndMapDynamicVertexBuffer   bsgraphicsrenderer.cpp:393
namespace f4m_141d16400 {
namespace BSGraphics
{
	// Per-thread render context. Real class name from the symbol map (Context::Context at 0x141d09960, which
	// zeroes uiCurrentBuffer and uiCurrentOffset with one qword store). Only the fields this function uses.
	struct Context
	{
		char                 unknown[0x2D90];   // a qword at 0, two RendererShadowState at 0x1B70 and 0x2480 (see ctor); not used here
		ID3D11Buffer*        pBuffers[8];
		ID3D11Query*         pQueries[8];
		unsigned int         uiQueryDone[8];
		unsigned int         uiCurrentBuffer;
		unsigned int         uiCurrentOffset;
	};
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;

namespace BSGraphics
{
	// src: PC_PDB_2019 0x141d16400
	void* AllocateAndMapDynamicVertexBuffer(ID3D11DeviceContext* apContext, unsigned int aSize, unsigned int& aOutOffset, unsigned int& aOutBufferIndex)
	{
		unsigned int uiOffset = BSGraphics_pCurContext->uiCurrentOffset;
		unsigned int uiIndex = BSGraphics_pCurContext->uiCurrentBuffer;
		unsigned int uiEnd = uiOffset + aSize;

		if (uiEnd > 0x100000) {
			uiOffset = 0;
			uiEnd = aSize;
			BSGraphics_pCurContext->uiQueryDone[uiIndex] = 0;
			apContext->End(BSGraphics_pCurContext->pQueries[uiIndex]);
			uiIndex++;
			if (uiIndex >= 8)
				uiIndex = 0;
		}

		unsigned int* pQueryDone = &BSGraphics_pCurContext->uiQueryDone[uiIndex];
		if (!*pQueryDone) {
			ID3D11Query* pQuery = BSGraphics_pCurContext->pQueries[uiIndex];
			unsigned int uiFlags = D3D11_ASYNC_GETDATA_DONOTFLUSH;
			HRESULT hr = apContext->GetData(pQuery, pQueryDone, sizeof(unsigned int), uiFlags);
			while (FAILED(hr) || !*pQueryDone) {
				Sleep(1);
				uiFlags = 0;
				hr = apContext->GetData(pQuery, pQueryDone, sizeof(unsigned int), uiFlags);
			}
		}
		D3D11_MAPPED_SUBRESOURCE mappedData;
		apContext->Map(BSGraphics_pCurContext->pBuffers[uiIndex], 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &mappedData);
		BSGraphics_pCurContext->uiCurrentBuffer = uiIndex;
		aOutOffset = uiOffset;
		aOutBufferIndex = uiIndex;
		BSGraphics_pCurContext->uiCurrentOffset = uiEnd;
		return (char*)mappedData.pData + uiOffset;
	}
}
}   // namespace f4m_141d16400

// @f4 0x141d16bf0
// BSGraphics::SetDirtyStates   bsgraphicsrenderer.cpp:1099
namespace f4m_141d16c00 {
// Flushes the dirty parts of the cached render state to the device context.

struct Viewport
{
    float x, y, w, h, minZ, maxZ;
};

class DeviceContext
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void PSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0x40
    virtual void v09();
    virtual void PSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0x50
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void IASetInputLayout(void* layout); // 0x88
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void IASetPrimitiveTopology(uint32_t topology); // 0xc0
    virtual void VSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0xc8
    virtual void VSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0xd0
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void OMSetBlendState(void* state, const float* factor, uint32_t mask); // 0x118
    virtual void OMSetDepthStencilState(void* state, uint32_t ref); // 0x120
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void RSSetState(void* state); // 0x158
    virtual void RSSetViewports(uint32_t count, const Viewport* viewports); // 0x160
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void DSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0x1f8
    virtual void v64();
    virtual void DSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0x208
    virtual void v66();
    virtual void CSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0x218
    virtual void CSSetUnorderedAccessViews(uint32_t start, uint32_t count, void* const* views, const uint32_t* counts); // 0x220
    virtual void v69();
    virtual void CSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0x230
};

struct VertexShader
{
    uint8_t  pad00[0x60];
    uint64_t inputMask; // 0x60
};

struct RenderState
{
    uint32_t      dirty;            // 0x000
    uint32_t      vsViewDirty;      // 0x004
    uint32_t      vsSamplerDirty;   // 0x008
    uint32_t      dsViewDirty;      // 0x00c
    uint32_t      dsSamplerDirty;   // 0x010
    uint32_t      psViewDirty;      // 0x014
    uint32_t      psSamplerDirty;   // 0x018
    uint32_t      csViewDirty;      // 0x01c
    uint32_t      csSamplerDirty;   // 0x020
    uint32_t      csAccessDirty;    // 0x024
    uint8_t       pad028[2];
    uint8_t       useLayout;        // 0x02a
    uint8_t       pad02b[0x65];
    Viewport      viewport;         // 0x090
    int32_t       depthMode;        // 0x0a8
    int32_t       stencilMode;      // 0x0ac
    int32_t       depthOverride;    // 0x0b0
    uint32_t      stencilRef;       // 0x0b4
    int32_t       fillMode;         // 0x0b8
    int32_t       cullMode;         // 0x0bc
    int32_t       depthBias;        // 0x0c0
    int32_t       scissor;          // 0x0c4
    int32_t       blendMode;        // 0x0c8
    int32_t       blendAlpha;       // 0x0cc
    int32_t       blendWrite;       // 0x0d0
    uint8_t       blendFlag;        // 0x0d4
    uint32_t      blendExtra;       // 0x0d8
    int32_t       vsAddress[16];    // 0x0dc
    int32_t       vsFilter[16];     // 0x11c
    void*         vsViews[16];      // 0x160
    uint32_t      vsLevel[16];      // 0x1e0
    int32_t       dsAddress[16];    // 0x220
    int32_t       dsFilter[16];     // 0x260
    void*         dsViews[16];      // 0x2a0
    uint32_t      dsLevel[16];      // 0x320
    int32_t       psAddress[16];    // 0x360
    int32_t       psFilter[16];     // 0x3a0
    void*         psViews[16];      // 0x3e0
    uint32_t      psLevel[16];      // 0x460
    int32_t       csAddress[16];    // 0x4a0
    int32_t       csFilter[16];     // 0x4e0
    void*         csViews[16];      // 0x520
    uint32_t      csLevel[16];      // 0x5a0
    void*         csAccess[20];     // 0x5e0
    uint64_t      vertexDesc;       // 0x680
    VertexShader* vertexShader;     // 0x688
    uint8_t       pad690[0x18];
    uint32_t      topology;         // 0x6a8
    uint8_t       pad6ac[0x264];
};

bool BSTScatterTableKernel_SetAt(struct LayoutMap* map, struct LayoutEntry* entries, uint32_t hash, uint64_t* key, void** value, uint32_t* slot);
void BSTScatterTableBase_Rehash(struct LayoutMap* map);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct LayoutEntry
{
    uint64_t     key;
    void*        value;
    LayoutEntry* next;
};

struct LayoutMap
{
    uint32_t     pad00;
    uint32_t     capacity;  // 0x04
    uint32_t     freeCount;
    uint32_t     lastFree;
    LayoutEntry* sentinel;  // 0x10
    void*        pad18;
    LayoutEntry* entries;   // 0x20

    LayoutEntry* Find(LayoutEntry* table, uint32_t hash, uint64_t key) const
    {
        LayoutEntry* result = 0;
        if (table) {
            LayoutEntry* e = &table[size_t(hash) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    bool Lookup(uint64_t key, void*& value, uint32_t& hash) const
    {
        BSCRC32_GenerateCRC(&hash, key, 0);
        LayoutEntry* e = Find(entries, hash, key);
        bool ok = e != 0;
        if (ok)
            value = e->value;
        return ok;
    }

    void Insert(uint32_t hash, const uint64_t& key, void* const& value, uint32_t& slot)
    {
        while (!BSTScatterTableKernel_SetAt(this, entries, hash, const_cast<uint64_t*>(&key), const_cast<void**>(&value), &slot))
            BSTScatterTableBase_Rehash(this);
    }
};

struct RendererData
{
    uint8_t     pad0000[0x1b70];
    RenderState state;         // 0x1b70
    RenderState shadow;        // 0x2480
    uint8_t     pad2d90[0x228];
    LayoutMap   layouts;       // 0x2fb8
};

struct RendererOwner
{
    void* unk00;
    void* unk08;
};

extern __declspec(thread) RendererData* BSGraphics_pCurContext;
extern RendererData* BSGraphics_pDefaultContext;
extern RendererOwner* BSGraphics_pData;
extern uint8_t BSGraphics_Renderer_bContextRollOptimEnabledS;
extern void* BSGraphics_DepthStencilStateObject[][39];
extern void* BSGraphics_DepthStencilExStateObject[];
extern void* BSGraphics_RasterStateObject[][3][9][2];
extern void* BSGraphics_AlphaBlendStateObject[][2][13];
extern void* BSGraphics_SamplerStateObject[][5][16];
extern const float BlendFactor[4];

void BSD3DResourceCreator_Flush(void* a, DeviceContext* context);
bool BSGraphics_RendererShadowState_QSameStates(RenderState* state, RenderState* shadow);
void BSGraphics_SetDirtyRenderTargets();
void* BSGraphics_CreateInputLayout(uint64_t desc);

extern __declspec(thread) DeviceContext* BSGraphics_pContext;

static inline RenderState* GetState()
{
    RendererData* d = BSGraphics_pCurContext;
    if (d)
        return &d->state;
    return &BSGraphics_pDefaultContext->state;
}

static inline RenderState* GetShadow()
{
    RendererData* d = BSGraphics_pCurContext;
    if (d)
        return &d->shadow;
    return &BSGraphics_pDefaultContext->shadow;
}

static inline void* GetDepthState(int32_t depth, int32_t stencil)
{
    return BSGraphics_DepthStencilStateObject[depth][stencil];
}

void BSGraphics_SetDirtyStates(bool shadersOnly, bool keepLayout)
{
    RenderState* __restrict state = GetState();
    BSD3DResourceCreator_Flush(BSGraphics_pData->unk08, BSGraphics_pContext);
    if (state->dirty) {
        RenderState* shadow = GetShadow();
        bool targets = (state->dirty & 1) != 0;
        if (BSGraphics_Renderer_bContextRollOptimEnabledS && shadow->dirty != 0xffffffff && BSGraphics_RendererShadowState_QSameStates(state, shadow))
            state->dirty = 0;
        shadow->dirty = 0;
        if ((shadersOnly && targets) || (state->dirty & 1))
            BSGraphics_SetDirtyRenderTargets();
        if (state->dirty & 2) {
            Viewport* vp = &state->viewport;
            BSGraphics_pContext->RSSetViewports(1, vp);
            shadow->viewport.x = vp->x;
            shadow->viewport.y = vp->y;
            shadow->viewport.w = vp->w;
            shadow->viewport.h = vp->h;
            shadow->viewport.minZ = vp->minZ;
            shadow->viewport.maxZ = vp->maxZ;
        }
        uint32_t flags = state->dirty;
        if (flags & 4) {
            int32_t over = state->depthOverride;
            if (over == 0)
                BSGraphics_pContext->OMSetDepthStencilState(GetDepthState(state->depthMode, state->stencilMode), state->stencilRef);
            else
                BSGraphics_pContext->OMSetDepthStencilState(BSGraphics_DepthStencilExStateObject[over], 0xff);
            shadow->depthMode = state->depthMode;
            shadow->depthOverride = over;
            shadow->stencilMode = state->stencilMode;
            shadow->stencilRef = state->stencilRef;
        }
        if (flags & 8) {
            DeviceContext* context = BSGraphics_pContext;
            int32_t fill = state->fillMode;
            int32_t cull = state->cullMode;
            int32_t bias = state->depthBias;
            int32_t scissor = state->scissor;
            context->RSSetState(BSGraphics_RasterStateObject[fill][cull][bias][scissor]);
            shadow->fillMode = fill;
            shadow->cullMode = cull;
            shadow->depthBias = bias;
            shadow->scissor = scissor;
        }
        if (flags & 0x10) {
            DeviceContext* context = BSGraphics_pContext;
            int32_t mode = state->blendMode;
            int32_t alpha = state->blendAlpha;
            int32_t write = state->blendWrite;
            context->OMSetBlendState(BSGraphics_AlphaBlendStateObject[mode][alpha][write], BlendFactor, 0xffffffff);
            shadow->blendFlag = state->blendFlag;
            shadow->blendMode = mode;
            shadow->blendExtra = state->blendExtra;
            shadow->blendAlpha = alpha;
            shadow->blendWrite = write;
        }
        if (!shadersOnly) {
            if (!keepLayout && (flags & 0x20)) {
                VertexShader* shader = state->vertexShader;
                if (shader) {
                    if (state->useLayout) {
                        uint64_t desc = shader->inputMask & state->vertexDesc;
                        uint64_t key = desc;
                        RendererData* data = BSGraphics_pCurContext;
                        void* layout;
                        uint32_t slot;
                        if (!data->layouts.Lookup(desc, layout, slot)) {
                            layout = BSGraphics_CreateInputLayout(desc);
                            void* created = layout;
                            uint32_t hash;
                            BSCRC32_GenerateCRC(&hash, desc, 0);
                            data->layouts.Insert(hash, key, created, slot);
                        }
                        BSGraphics_pContext->IASetInputLayout(layout);
                        shadow->vertexDesc = state->vertexDesc;
                        shadow->vertexShader = shader;
                    } else {
                        BSGraphics_pContext->IASetInputLayout(0);
                    }
                }
            }
            if (flags & 0x40) {
                uint32_t topology = state->topology;
                BSGraphics_pContext->IASetPrimitiveTopology(topology);
                shadow->topology = topology;
            }
            if (keepLayout)
                flags &= 0x20;
            else
                flags = 0;
            state->dirty = flags;
        }
    }

    if (!shadersOnly) {
        unsigned long i;
        uint32_t mask;
        while (state->csAccessDirty) {
            _BitScanForward(&i, state->csAccessDirty);
            state->csAccessDirty &= ~(1 << i);
            BSGraphics_pContext->CSSetUnorderedAccessViews(i, 1, &state->csAccess[i], 0);
        }
        mask = state->vsSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->vsSamplerDirty = mask;
            BSGraphics_pContext->VSSetSamplers(i, 1, &BSGraphics_SamplerStateObject[state->vsAddress[i]][state->vsFilter[i]][state->vsLevel[i]]);
        }
        while (state->vsViewDirty) {
            _BitScanForward(&i, state->vsViewDirty);
            state->vsViewDirty &= ~(1 << i);
            BSGraphics_pContext->VSSetShaderResources(i, 1, &state->vsViews[i]);
        }
        mask = state->dsSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->dsSamplerDirty = mask;
            BSGraphics_pContext->DSSetSamplers(i, 1, &BSGraphics_SamplerStateObject[state->dsAddress[i]][state->dsFilter[i]][state->dsLevel[i]]);
        }
        while (state->dsViewDirty) {
            _BitScanForward(&i, state->dsViewDirty);
            state->dsViewDirty &= ~(1 << i);
            BSGraphics_pContext->DSSetShaderResources(i, 1, &state->dsViews[i]);
        }
        mask = state->psSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->psSamplerDirty = mask;
            BSGraphics_pContext->PSSetSamplers(i, 1, &BSGraphics_SamplerStateObject[state->psAddress[i]][state->psFilter[i]][state->psLevel[i]]);
        }
        mask = state->csSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->csSamplerDirty = mask;
            BSGraphics_pContext->CSSetSamplers(i, 1, &BSGraphics_SamplerStateObject[state->csAddress[i]][state->csFilter[i]][state->csLevel[i]]);
        }
        while (state->psViewDirty) {
            _BitScanForward(&i, state->psViewDirty);
            state->psViewDirty &= ~(1 << i);
            BSGraphics_pContext->PSSetShaderResources(i, 1, &state->psViews[i]);
        }
        while (state->csViewDirty) {
            _BitScanForward(&i, state->csViewDirty);
            state->csViewDirty &= ~(1 << i);
            BSGraphics_pContext->CSSetShaderResources(i, 1, &state->csViews[i]);
        }
    }
}
}   // namespace f4m_141d16c00
