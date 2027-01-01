#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142151ce0
// Scaleform::Render::D3D1x::HAL::SetRenderTarget   d3d1x_hal.cpp:789
namespace f4m_142151cf0 {
struct MatrixState_142151cf0;
struct RefCountVImpl_142151cf0;
struct RenderTargetEntry_142151cf0;
struct RenderTargetArray_142151cf0;
struct RenderContext_142151cf0;
struct HAL_142151cf0;

void Render_MatrixState_ctor(MatrixState_142151cf0* state);
void Scaleform_RefCountImplCore_dtor(MatrixState_142151cf0* state);
void Scaleform_RefCountImpl_Release(RefCountVImpl_142151cf0* object);
void HAL_RenderTargetEntry_op_assign(RenderTargetEntry_142151cf0* destination, const RenderTargetEntry_142151cf0* source);
void Scaleform_ArrayDataBase_ResizeNoConstruct(RenderTargetArray_142151cf0* array, const void* source, uint64_t count);
void HAL_RenderTargetEntry_ctor(RenderTargetEntry_142151cf0* destination, const RenderTargetEntry_142151cf0* source);

struct RefCounted_142151cf0 {
    virtual void unk00() = 0;
    virtual void addRef() = 0;
    virtual void release() = 0;
};

struct RenderTargetState_142151cf0 {
    uint8_t unk00[0x20];
    void* object;
    void* unk28;
};

struct RenderTarget_142151cf0 {
    virtual void unk00() = 0;
    virtual void addRef() = 0;
    virtual void release() = 0;

    uint8_t unk08[0x18];
    RenderTargetState_142151cf0* state;
};

struct RenderContext_142151cf0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108(uint32_t flags, void* data, void* extra) = 0;
};

struct RefCountVImpl_142151cf0 {
    virtual void unk00() = 0;
};

struct MatrixState_142151cf0 {
    uint8_t unk00[0x288];
    RefCountVImpl_142151cf0* refCount;
};

struct RenderTargetEntry_142151cf0 {
    RenderTargetEntry_142151cf0()
    {
        target = 0;
        Render_MatrixState_ctor(&matrixState);
    }

    RenderTarget_142151cf0* target;
    uint64_t unk08;
    MatrixState_142151cf0 matrixState;
    uint8_t unk2a0[0x30];
    __m128i unk2d0;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint32_t unk2f0;
    uint32_t unk2f4;
    uint64_t unk2f8;
    uint64_t unk300;
    uint32_t unk308;
    uint8_t unk30c[4];
};

struct RenderTargetArray_142151cf0 {
    RenderTargetEntry_142151cf0* data;
    uint64_t size;
};

struct HAL_142151cf0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void prepare() = 0;

    uint8_t unk08Data[8];
    uint8_t flags;
    uint8_t unk11[0x267];
    RenderTargetArray_142151cf0 renderTargets;
    uint8_t unk288[0x38408];
    RenderContext_142151cf0* context;
};

// src: PC_PDB_2019 0x142151cf0
bool D3D1x_HAL_SetRenderTarget(HAL_142151cf0* hal, RenderTarget_142151cf0* target, bool flag)
{
    if (hal->flags & 4)
        hal->prepare();

    if (hal->flags & 8)
        return false;

    RenderTargetEntry_142151cf0 entry;

    RenderTargetState_142151cf0* state = target->state;

    entry.unk2d0 = _mm_setzero_si128();
    entry.unk2e0 = 0;
    entry.unk2e8 = 0;
    entry.unk300 = 0;
    entry.unk2f8 = 0;
    entry.unk308 = 0;
    entry.unk2f4 = 1;
    entry.unk2f0 = 1;

    void* arg = state->object;

    if (flag) {
        void* extra = state->unk28;
        hal->context->unk108(1, &arg, extra);
    }

    target->addRef();

    if (entry.target)
        entry.target->release();

    entry.target = target;

    if (hal->renderTargets.size > 0) {
        HAL_RenderTargetEntry_op_assign(&hal->renderTargets.data[0], &entry);
    } else {
        RenderTargetArray_142151cf0& array = hal->renderTargets;
        Scaleform_ArrayDataBase_ResizeNoConstruct(&array, &array, array.size + 1);
        RenderTargetEntry_142151cf0* dst = &array.data[array.size - 1];
        if (dst)
            HAL_RenderTargetEntry_ctor(dst, &entry);
    }

    if (entry.matrixState.refCount)
        Scaleform_RefCountImpl_Release(entry.matrixState.refCount);

    Scaleform_RefCountImplCore_dtor(&entry.matrixState);

    if (entry.target)
        entry.target->release();

    return true;
}
}   // namespace f4m_142151cf0
