#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <d3d11.h>

// @f4 0x141d0d0e0
// BSGraphics::Renderer::IncRef   bsgraphicsrenderer.cpp:4009
namespace f4m_141d0d0f0 {
// Object whose word at offset 0x18 is bumped atomically by BSGraphics_Renderer_IncRef.
struct UnkObject18
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
};

// 32-bit atomic increment intrinsic.
extern "C" long _InterlockedIncrement(int volatile*);

void BSGraphics_Renderer_IncRef(void* context, UnkObject18* object)
{
    _InterlockedIncrement(&object->unk18);
}
}   // namespace f4m_141d0d0f0

// @f4 0x141d0d0f0
// BSGraphics::Renderer::DecRef   bsgraphicsrenderer.cpp:4085
namespace f4m_141d0d100 {
struct Arg1;
struct Object;
struct Type2_10;
struct Type3_8;

struct Arg1
{
	char pad00[0x8];
	Type3_8* p8;
	Type2_10* p10;
	volatile long u18;
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

struct Type2_10
{
	char pad00[0x38];
	volatile long u38;
};

struct Type3_8
{
	char pad00[0x38];
	volatile long u38;
};

extern unsigned __int64 DAT_1461e2fe0;
void BSD3DResourceCreator_AddBufferToRelease(unsigned __int64, void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(unsigned __int64, Arg1*);

void BSGraphics_Renderer_DecRef(Object* apThis, Arg1* apArg1)
{
	if (!_InterlockedDecrement(&apArg1->u18))
	{
	Type2_10* v0 = (Type2_10*)apArg1->p10;
	if (!_InterlockedDecrement(&apArg1->p10->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(apThis->u18, v0);
	}
	Type3_8* v1 = (Type3_8*)apArg1->p8;
	if (!_InterlockedDecrement(&apArg1->p8->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(apThis->u18, v1);
	}
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(DAT_1461e2fe0, apArg1);
	}
}
}   // namespace f4m_141d0d100

// @f4 0x141d0d160
// BSGraphics::Renderer::CreateDynamicLineShape   bsgraphicsrenderer.cpp:4176
namespace f4m_141d0d170 {
// Returns a null pointer.
void *BSGraphics_Renderer_CreateDynamicLineShape()
{
    return 0;
}
}   // namespace f4m_141d0d170

// @f4 0x141d0d170
// BSGraphics::Renderer::CreateDynamicLineShape   bsgraphicsrenderer.cpp:4195
namespace f4m_141d0d180 {
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;
    class Buffer;
    class IndexBuffer;
    class VertexBuffer;
}

class BSD3DResourceCreator
{
public:
    struct BufferCreationRequest
    {
        void* unk00;
        unsigned int bufferType;
        unsigned int byteSize;
        unsigned char creationFlags;
    };

    BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest&, const void*);
};

extern BSSmallBlockAllocatorUtil::TLockingUserPool<48, BSGraphics::ResourceCacheAllocator,
                                                   BSNonReentrantSpinLock>* DAT_1461e3030;
extern __declspec(thread) unsigned char BSD3DResourceCreator_bCreateBypassHeap;

namespace BSGraphics
{
    class LineShape
    {
    public:
        LineShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}

        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class DynamicLineShape : public LineShape
    {
    public:
        DynamicLineShape() : uiDynamicBufferOffset(0), uiDynamicBufferSize(0), DynamicBufferIndex(~0u) {}
        unsigned int uiDynamicBufferOffset;
        unsigned int uiDynamicBufferSize;
        unsigned int DynamicBufferIndex;
    };

    struct RendererData
    {
        void* unk00;
        BSD3DResourceCreator* resourceCreator;
    };

    class Renderer
    {
    public:
        VertexBuffer* CreateVertexBuffer(unsigned int&, void*, unsigned int, unsigned __int64);
        DynamicLineShape* CreateDynamicLineShape(void*, unsigned int, unsigned __int64, unsigned int, unsigned short*, unsigned int);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d0d180
BSGraphics::DynamicLineShape* BSGraphics::Renderer::CreateDynamicLineShape(void* apStaticData, unsigned int auiStaticDataSize,
                                                          unsigned __int64 auiVertexDesc,
                                                          unsigned int auiVertexCount, unsigned short* apIndices, unsigned int auiIndexCount)
{
    const unsigned int stride = static_cast<unsigned int>((auiVertexDesc << 2) & 0x3C);
    DynamicLineShape* shape = new (DAT_1461e3030->Allocate()) DynamicLineShape;
    shape->pVB = CreateVertexBuffer(auiStaticDataSize, apStaticData, stride, auiVertexDesc);

    BSD3DResourceCreator::BufferCreationRequest request;
    request.bufferType = 1;
    request.byteSize = auiIndexCount * sizeof(*apIndices);
    request.creationFlags = BSD3DResourceCreator_bCreateBypassHeap;
    shape->pIB = reinterpret_cast<IndexBuffer*>(Data.resourceCreator->AddBufferToCreate(request, apIndices));
    shape->uiVertexDesc = auiVertexDesc;
    shape->uiRefCount = 1;
    shape->uiDynamicBufferOffset = ~0u;
    shape->uiDynamicBufferSize = static_cast<unsigned int>((auiVertexDesc >> 2) & 0x3C) * auiVertexCount;
    return shape;
}
}   // namespace f4m_141d0d180

// @f4 0x141d0d280
// BSGraphics::Renderer::MapDynamicLineShapeDynamicData   bsgraphicsrenderer.cpp:4212
namespace f4m_141d0d290 {
struct Context_141d0d290;
struct Params_141d0d290
{
	char pad[0x20];
	uint32_t a;     // 0x20
	uint32_t count; // 0x24
	uint32_t b;     // 0x28
};

extern __declspec(thread) Context_141d0d290* BSGraphics_pContext;

void BSGraphics_AllocateAndMapDynamicVertexBuffer(Context_141d0d290* ctx, uint32_t count, uint32_t* a, uint32_t* b);

void BSGraphics_Renderer_MapDynamicLineShapeDynamicData(void* unused, Params_141d0d290* params, uint32_t count)
{
	if (!count)
		count = params->count;
	BSGraphics_AllocateAndMapDynamicVertexBuffer(BSGraphics_pContext, count, &params->a, &params->b);
}
}   // namespace f4m_141d0d290

// @f4 0x141d0d2c0
// BSGraphics::Renderer::UnmapDynamicLineShapeDynamicData   bsgraphicsrenderer.cpp:4225
namespace f4m_141d0d2d0 {
// Caller-supplied record whose dispatch index lives at +0x28.
struct DispatchArgs {
    uint8_t reserved00[0x28];
    uint32_t index;
};

struct Dispatcher;

// Vtable of the per-thread dispatcher; the handler slot is at +0x78.
struct DispatcherVtbl {
    uint8_t reserved00[0x78];
    void (*handler)(Dispatcher* self, void* element, int zero);
};

// The dispatcher object exposes its vtable as the first field.
struct Dispatcher {
    DispatcherVtbl* vtable;
};

// Table whose pointer array begins at +0x2d90.
struct HandlerTable {
    uint8_t reserved00[0x2d90];
    void* items[1];
};

// Per-thread slots at TLS offsets 0xb18 and 0xb20.
extern "C" __declspec(thread) Dispatcher* g_146a8cb18;
extern "C" __declspec(thread) HandlerTable* g_146a8cb20;

// Routes one element from the per-thread table through the per-thread dispatcher.
void BSGraphics_Renderer_UnmapDynamicLineShapeDynamicData(void* unused, DispatchArgs* args)
{
    uint32_t index = args->index;
    Dispatcher* dispatcher = g_146a8cb18;
    HandlerTable* table = g_146a8cb20;
    void* element = table->items[index];
    dispatcher->vtable->handler(dispatcher, element, 0);
}
}   // namespace f4m_141d0d2d0

// @f4 0x141d0d310
// BSGraphics::Renderer::DrawDynamicLineShape   bsgraphicsrenderer.cpp:4264
namespace f4m_141d0d320 {
class BSEventFlag;

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class LineShape : public TriShape {};

    class DynamicLineShape : public LineShape
    {
    public:
        unsigned int uiDynamicBufferOffset, uiDynamicBufferSize, DynamicBufferIndex;
    };

    struct __declspec(align(16)) RendererShadowState
    {
    public:
        union {
            unsigned int dirtyFlags;
            unsigned char storage[0x910];
        };

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState, lastDrawCallShadowState;
        ID3D11Buffer* dynamicVertexBuffer[8];
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawDynamicLineShape(DynamicLineShape*, unsigned int, unsigned int);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0d320
void BSGraphics::Renderer::DrawDynamicLineShape(DynamicLineShape* apLineShape, unsigned int auiStartIndex,
                                                unsigned int auiNumLines)
{
    RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    const unsigned __int64 vertexDesc = apLineShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_LINELIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apLineShape->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(apLineShape->pIB->pBuffer, DXGI_FORMAT_R16_UINT, apLineShape->pIB->DataOffset);

    unsigned int uistride[2] = {
        static_cast<unsigned int>((apLineShape->uiVertexDesc << 2) & 0x3C),
        static_cast<unsigned int>((apLineShape->uiVertexDesc >> 2) & 0x3C)
    };
    unsigned int uioffset[2] = {apLineShape->pVB->DataOffset, apLineShape->uiDynamicBufferOffset};
    WaitBufferUntilReady(apLineShape->pVB, BSGraphics_pContext);
    ID3D11Buffer* pbuffers[2] = {
        apLineShape->pVB->pBuffer,
        BSGraphics_pCurContext->dynamicVertexBuffer[apLineShape->DynamicBufferIndex]
    };
    BSGraphics_pContext->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffset);
    BSGraphics_pContext->DrawIndexed(auiNumLines * 2, auiStartIndex, 0);
    apLineShape->uiDynamicBufferOffset = ~0u;
}
}   // namespace f4m_141d0d320

// @f4 0x141d0d4a0
// BSGraphics::Renderer::IncRef   bsgraphicsrenderer.cpp:4017
namespace f4m_141d0d4b0 {
struct ReferencePolicy;

struct SharedState
{
    uintptr_t ownerState;
    uintptr_t resourceState;
    uintptr_t cleanupState;
    volatile long referenceCount;
};

void BSGraphics_Renderer_IncRef_2(ReferencePolicy*, SharedState* state)
{
    _InterlockedIncrement(&state->referenceCount);
}
}   // namespace f4m_141d0d4b0

// @f4 0x141d0d4b0
// BSGraphics::Renderer::DecRef   bsgraphicsrenderer.cpp:4098
namespace f4m_141d0d4c0 {
struct Arg1;
struct Object;
struct Type2_10;
struct Type3_8;

struct Arg1
{
	char pad00[0x8];
	Type3_8* p8;
	Type2_10* p10;
	volatile long u18;
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

struct Type2_10
{
	char pad00[0x38];
	volatile long u38;
};

struct Type3_8
{
	char pad00[0x38];
	volatile long u38;
};

extern unsigned __int64 DAT_1461e3030;
void BSD3DResourceCreator_AddBufferToRelease(unsigned __int64, void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_2(unsigned __int64, Arg1*);

void BSGraphics_Renderer_DecRef_2(Object* apThis, Arg1* apArg1)
{
	if (!_InterlockedDecrement(&apArg1->u18))
	{
	Type2_10* v0 = (Type2_10*)apArg1->p10;
	if (!_InterlockedDecrement(&apArg1->p10->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(apThis->u18, v0);
	}
	Type3_8* v1 = (Type3_8*)apArg1->p8;
	if (!_InterlockedDecrement(&apArg1->p8->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(apThis->u18, v1);
	}
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_2(DAT_1461e3030, apArg1);
	}
}
}   // namespace f4m_141d0d4c0

// @f4 0x141d0d880
// BSGraphics::Renderer::IncRef   bsgraphicsrenderer.cpp:4025
namespace f4m_141d0d890 {
// Object whose shared counter lives at offset 0x38.
struct RefCountedObject_141d0d890 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    long refCount;
};

// Atomically raises the object's reference count.
void BSGraphics_Renderer_IncRef_3(void* unused, RefCountedObject_141d0d890* obj)
{
    _InterlockedIncrement(&obj->refCount);
}
}   // namespace f4m_141d0d890

// @f4 0x141d0d890
// BSGraphics::Renderer::DecRef   bsgraphicsrenderer.cpp:4111
namespace f4m_141d0d8a0 {
void BSD3DResourceCreator_AddBufferToRelease(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void BSGraphics_Renderer_DecRef_3(Object* owner, Object* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        BSD3DResourceCreator_AddBufferToRelease(owner->target);
}
}   // namespace f4m_141d0d8a0

// @f4 0x141d0d900
// BSGraphics::Renderer::IncRef   bsgraphicsrenderer.cpp:4033
namespace f4m_141d0d910 {
// A reference-counted object: its reference count is the 32-bit field at offset
// 0x38. The fields before it are not identified yet.
struct RefCountedObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    volatile long refCount;
};
static_assert(offsetof(RefCountedObject, refCount) == 0x38, "");

// A handle that owns a reference to a RefCountedObject (its pointer sits at
// offset 0x18). Sibling functions in this block add and drop the reference
// count; when the count reaches zero the object is handed to its manager for
// deletion.
class RefCountedObjectHandle {
public:
    void BSGraphics_Renderer_IncRef_4(RefCountedObject* object);
};

// Takes an additional reference on the object.
void RefCountedObjectHandle::BSGraphics_Renderer_IncRef_4(RefCountedObject* object)
{
    _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_141d0d910

// @f4 0x141d0d910
// BSGraphics::Renderer::DecRef   bsgraphicsrenderer.cpp:4123
namespace f4m_141d0d920 {
void BSD3DResourceCreator_AddBufferToRelease(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void BSGraphics_Renderer_DecRef_4(Object* owner, Object* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        BSD3DResourceCreator_AddBufferToRelease(owner->target);
}
}   // namespace f4m_141d0d920

// @f4 0x141d0d930
// BSGraphics::Renderer::CSSetBufferUAV   bsgraphicsrenderer.cpp:4568
namespace f4m_141d0d940 {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady(void*, void*, void*);
void BSGraphics_CSSetBufferUAV(int, void*);

void BSGraphics_Renderer_CSSetBufferUAV(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_CSSetBufferUAV(apArg2, apArg3);
}
}   // namespace f4m_141d0d940

// @f4 0x141d0d970
// BSGraphics::Renderer::CSSetBufferSR   bsgraphicsrenderer.cpp:4580
namespace f4m_141d0d980 {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady(void*, void*, void*);
void BSGraphics_CSSetBufferSR(int, void*);

void BSGraphics_Renderer_CSSetBufferSR(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_CSSetBufferSR(apArg2, apArg3);
}
}   // namespace f4m_141d0d980

// @f4 0x141d0d9b0
// BSGraphics::Renderer::VSSetBufferSR   bsgraphicsrenderer.cpp:4644
namespace f4m_141d0d9c0 {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady(void*, void*, void*);
void BSGraphics_VSSetBufferSR(int, void*);

void BSGraphics_Renderer_VSSetBufferSR(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_VSSetBufferSR(apArg2, apArg3);
}
}   // namespace f4m_141d0d9c0

// @f4 0x141d0d9f0
// BSGraphics::Renderer::VSSetBufferSR   bsgraphicsrenderer.cpp:4656
namespace f4m_141d0da00 {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady(void*, void*, void*);
void BSGraphics_VSSetBufferSR(int, void*);

void BSGraphics_Renderer_VSSetBufferSR_2(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_VSSetBufferSR(apArg2, apArg3);
}
}   // namespace f4m_141d0da00

// @f4 0x141d0da30
// BSGraphics::Renderer::VSSetBufferSR   bsgraphicsrenderer.cpp:4668
namespace f4m_141d0da40 {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady(void*, void*, void*);
void BSGraphics_VSSetBufferSR(int, void*);

void BSGraphics_Renderer_VSSetBufferSR_3(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_VSSetBufferSR(apArg2, apArg3);
}
}   // namespace f4m_141d0da40

// @f4 0x141d0da70
// BSGraphics::Renderer::CreateByteBuffer   bsgraphicsrenderer.cpp:4698
namespace f4m_141d0da80 {
class BSD3DResourceCreator;
namespace BSGraphics {
class Buffer;
class ByteBuffer;
class Renderer;
}
namespace BSGraphics {
class Renderer {
public:
    BSGraphics::ByteBuffer * CreateByteBuffer(unsigned int aDataSize, void const * apData);
};
}
class BSD3DResourceCreator {
public:
    struct BufferCreationRequest;
public:
    BSGraphics::Buffer * AddBufferToCreate(BSD3DResourceCreator::BufferCreationRequest const &, void const *);
};

extern int64_t BSGraphics_pData;
extern __declspec(thread) uint8_t BSD3DResourceCreator_bCreateBypassHeap;

void BSD3DResourceCreator_AddSRVToCreate(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x141d0da80
BSGraphics::ByteBuffer * BSGraphics::Renderer::CreateByteBuffer(unsigned int aDataSize, void const * apData)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a2 = (uint8_t *)apData;
    uint8_t *v1;
    struct { uint8_t f0[8]; uint32_t f1; uint32_t f2; uint8_t f3; } m_s28;

    m_s28.f1 = 2;
    m_s28.f2 = aDataSize;
    m_s28.f3 = BSD3DResourceCreator_bCreateBypassHeap;
    v1 = ((uint8_t *)(((BSD3DResourceCreator *)(*(uint8_t **)(self + 0x18)))->AddBufferToCreate(*(BSD3DResourceCreator::BufferCreationRequest const *)(m_s28.f0), (void const *)(a2))));
    BSD3DResourceCreator_AddSRVToCreate(*(uint8_t **)(BSGraphics_pData + 8),v1);
    return (BSGraphics::ByteBuffer *)((uint8_t *)v1);
}
}   // namespace f4m_141d0da80

// @f4 0x141d0dae0
// BSGraphics::Renderer::IncRef   bsgraphicsrenderer.cpp:4041
namespace f4m_141d0daf0 {
// Object handed over in the second argument register; only its counter field is known here.
struct RefCountedTarget {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    long refCount;
};

static_assert(offsetof(RefCountedTarget, refCount) == 0x38, "counter sits at 0x38");

// Atomically bumps the target's reference counter.
void BSGraphics_Renderer_IncRef_5(void* self, RefCountedTarget* target) {
    _InterlockedIncrement(&target->refCount);
}
}   // namespace f4m_141d0daf0

// @f4 0x141d0daf0
// BSGraphics::Renderer::DecRef   bsgraphicsrenderer.cpp:4135
namespace f4m_141d0db00 {
void BSD3DResourceCreator_AddBufferToRelease(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void BSGraphics_Renderer_DecRef_5(Object* owner, Object* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        BSD3DResourceCreator_AddBufferToRelease(owner->target);
}
}   // namespace f4m_141d0db00

// @f4 0x141d0db10
// BSGraphics::Renderer::CreateBufferSR   bsgraphicsrenderer.cpp:4688
namespace f4m_141d0db20 {
extern "C" {
    extern void* BSGraphics_pData;
}

extern "C" void BSD3DResourceCreator_AddSRVToCreate(void* rcx);

void BSGraphics_Renderer_CreateBufferSR() {
    void* base = BSGraphics_pData;
    void* target = *(void**)((uint8_t*)base + 0x8);
    
    BSD3DResourceCreator_AddSRVToCreate(target);
}
}   // namespace f4m_141d0db20

// @f4 0x141d0db30
// BSGraphics::Renderer::ClearBufferUAVSRV   bsgraphicsrenderer.cpp:4732
namespace f4m_141d0db40 {
void BSD3DResourceCreator_AddSRVToRelease(void* manager);
void BSD3DResourceCreator_AddUAVToRelease(void* manager, void* object);

struct Context
{
    uint8_t unknown000[0x3c];
    uint32_t firstCount;
    uint32_t secondCount;
};

struct ManagerHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern "C" {
    extern ManagerHolder* BSGraphics_pData;
}

void BSGraphics_Renderer_ClearBufferUAVSRV(void* source, Context* context)
{
    if (context->firstCount > 0u)
        BSD3DResourceCreator_AddSRVToRelease(BSGraphics_pData->unknown008);
    if (context->secondCount > 0u)
        BSD3DResourceCreator_AddUAVToRelease(BSGraphics_pData->unknown008, context);
}
}   // namespace f4m_141d0db40

// @f4 0x141d0db80
// BSGraphics::Renderer::CreateBufferSR   bsgraphicsrenderer.cpp:4592
namespace f4m_141d0db90 {
extern "C" {
    extern void* BSGraphics_pData;
}

extern "C" void BSD3DResourceCreator_AddSRVToCreate(void* rcx);

void BSGraphics_Renderer_CreateBufferSR_2() {
    void* base = BSGraphics_pData;
    void* target = *(void**)((uint8_t*)base + 0x8);
    
    BSD3DResourceCreator_AddSRVToCreate(target);
}
}   // namespace f4m_141d0db90

// @f4 0x141d0dba0
// BSGraphics::Renderer::CreateBufferUAV   bsgraphicsrenderer.cpp:4601
namespace f4m_141d0dbb0 {
extern "C" {
    extern void* BSGraphics_pData;
}

extern "C" void BSD3DResourceCreator_AddUAVToCreate(void* rcx);

void BSGraphics_Renderer_CreateBufferUAV() {
    void* base = BSGraphics_pData;
    void* target = *(void**)((uint8_t*)base + 0x8);
    
    BSD3DResourceCreator_AddUAVToCreate(target);
}
}   // namespace f4m_141d0dbb0

// @f4 0x141d0dbc0
// BSGraphics::Renderer::ClearBufferUAVSRV   bsgraphicsrenderer.cpp:4610
namespace f4m_141d0dbd0 {
void BSD3DResourceCreator_AddSRVToRelease(void* manager);
void BSD3DResourceCreator_AddUAVToRelease(void* manager, void* object);

struct Context
{
    uint8_t unknown000[0x3c];
    uint32_t firstCount;
    uint32_t secondCount;
};

struct ManagerHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern "C" {
    extern ManagerHolder* BSGraphics_pData;
}

void BSGraphics_Renderer_ClearBufferUAVSRV_2(void* source, Context* context)
{
    if (context->firstCount > 0u)
        BSD3DResourceCreator_AddSRVToRelease(BSGraphics_pData->unknown008);
    if (context->secondCount > 0u)
        BSD3DResourceCreator_AddUAVToRelease(BSGraphics_pData->unknown008, context);
}
}   // namespace f4m_141d0dbd0

// @f4 0x141d0dc10
// BSGraphics::Renderer::CSSetBufferUAV   bsgraphicsrenderer.cpp:4620
namespace f4m_141d0dc20 {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady(void*, void*, void*);
void BSGraphics_CSSetBufferUAV(int, void*);

void BSGraphics_Renderer_CSSetBufferUAV_2(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_CSSetBufferUAV(apArg2, apArg3);
}
}   // namespace f4m_141d0dc20

// @f4 0x141d0dc50
// BSGraphics::Renderer::CSSetBufferSR   bsgraphicsrenderer.cpp:4632
namespace f4m_141d0dc60 {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady(void*, void*, void*);
void BSGraphics_CSSetBufferSR(int, void*);

void BSGraphics_Renderer_CSSetBufferSR_2(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_CSSetBufferSR(apArg2, apArg3);
}
}   // namespace f4m_141d0dc60

// @f4 0x141d0dc90
// BSGraphics::Renderer::CreateBufferSR   bsgraphicsrenderer.cpp:4679
namespace f4m_141d0dca0 {
// BSGraphics_Renderer_CreateBufferSR_3: 16 bytes.
// src: disasm analysis - global pointer chain tail call
extern "C" void* BSGraphics_pData;
extern "C" void BSD3DResourceCreator_AddSRVToCreate(void*);

void BSGraphics_Renderer_CreateBufferSR_3(void)
{
    void* rcx = *reinterpret_cast<void**>(&BSGraphics_pData);
    rcx = *reinterpret_cast<void**>(reinterpret_cast<char*>(rcx) + 8);
    BSD3DResourceCreator_AddSRVToCreate(rcx);
}
}   // namespace f4m_141d0dca0

// @f4 0x141d0dcb0
// BSGraphics::Renderer::CreateBufferUAV   bsgraphicsrenderer.cpp:4714
namespace f4m_141d0dcc0 {
extern "C" {
    extern void* BSGraphics_pData;
}

extern "C" void BSD3DResourceCreator_AddUAVToCreate(void* rcx);

void BSGraphics_Renderer_CreateBufferUAV_2() {
    void* base = BSGraphics_pData;
    void* target = *(void**)((uint8_t*)base + 0x8);
    
    BSD3DResourceCreator_AddUAVToCreate(target);
}
}   // namespace f4m_141d0dcc0

// @f4 0x141d0dcd0
// BSGraphics::Renderer::ClearBufferUAVSRV   bsgraphicsrenderer.cpp:4723
namespace f4m_141d0dce0 {
void BSD3DResourceCreator_AddSRVToRelease(void* manager);
void BSD3DResourceCreator_AddUAVToRelease(void* manager, void* object);

struct Context
{
    uint8_t unknown000[0x3c];
    uint32_t firstCount;
    uint32_t secondCount;
};

struct ManagerHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern "C" {
    extern ManagerHolder* BSGraphics_pData;
}

void BSGraphics_Renderer_ClearBufferUAVSRV_3(void* source, Context* context)
{
    if (context->firstCount > 0u)
        BSD3DResourceCreator_AddSRVToRelease(BSGraphics_pData->unknown008);
    if (context->secondCount > 0u)
        BSD3DResourceCreator_AddUAVToRelease(BSGraphics_pData->unknown008, context);
}
}   // namespace f4m_141d0dce0

// @f4 0x141d0dd20
// BSGraphics::Renderer::GetTriShapeDataAccess   bsgraphicsrenderer.cpp:8755
namespace f4m_141d0dd30 {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void BSGraphics_CreateTriShapeDataAccess(unsigned __int64, unsigned __int64);

void BSGraphics_Renderer_GetTriShapeDataAccess(void*, Arg1* apArg1)
{
	BSGraphics_CreateTriShapeDataAccess(apArg1->u8, apArg1->u10);
}
}   // namespace f4m_141d0dd30

// @f4 0x141d0dd40
// BSGraphics::Renderer::GetDynamicTriShapeStaticDataAccess   bsgraphicsrenderer.cpp:8760
namespace f4m_141d0dd50 {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void BSGraphics_CreateTriShapeDataAccess(unsigned __int64, unsigned __int64);

void BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(void*, Arg1* apArg1)
{
	BSGraphics_CreateTriShapeDataAccess(apArg1->u8, apArg1->u10);
}
}   // namespace f4m_141d0dd50

// @f4 0x141d0dd60
// BSGraphics::Renderer::GetTriShapeDataAccess   bsgraphicsrenderer.cpp:8765
namespace f4m_141d0dd70 {
void BSGraphics_CreateTriShapeDataAccess(int);

void BSGraphics_Renderer_GetTriShapeDataAccess_2()
{
    BSGraphics_CreateTriShapeDataAccess(0);
}
}   // namespace f4m_141d0dd70

// @f4 0x141d0dd70
// BSGraphics::Renderer::GetTriShapeDataIsReady   bsgraphicsrenderer.cpp:8665
namespace f4m_141d0dd80 {
class BSEventFlag;

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
        bool invalidCpuData, heapAllocated;
        volatile bool pendingCopy;
    };


    class TriShapeDataAccess
    {
    public:
        ID3D11Query* pQuery;
        ID3D11Buffer* pBuffer;
        Buffer* pVB;
        Buffer* pIB;
        unsigned int uiVBSize;
        void* pData;
        unsigned short* pIndices;
    };

    struct RendererData
    {
        char unk0000[0x2580];
        CRITICAL_SECTION rendererLock;
    };

    class Renderer
    {
    public:
        bool GetTriShapeDataIsReady(TriShapeDataAccess* apTSDA);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern ID3D11DeviceContext* BSGraphics_pImmediateContext;

// src: PC_PDB_2019 0x141d0dd80
bool BSGraphics::Renderer::GetTriShapeDataIsReady(TriShapeDataAccess* apTSDA)
{
    if (!apTSDA->pQuery || apTSDA->pData)
        return true;

    EnterCriticalSection(&Data.rendererLock);
    BOOL bdata;
    bool ready = BSGraphics_pImmediateContext->GetData(apTSDA->pQuery, &bdata, sizeof(bdata), 0) == S_OK && bdata == TRUE;
    if (ready) {
        D3D11_MAPPED_SUBRESOURCE msr;
        BSGraphics_pImmediateContext->Map(apTSDA->pBuffer, 0, D3D11_MAP_READ, 0, &msr);
        apTSDA->pData = msr.pData;
        if (apTSDA->pVB && apTSDA->pVB->invalidCpuData && apTSDA->pVB->pData) {
            memcpy_s(apTSDA->pVB->pData, apTSDA->pVB->uiDataSize, msr.pData, apTSDA->pVB->uiDataSize);
            apTSDA->pVB->invalidCpuData = false;
        }
        if (apTSDA->pIB && apTSDA->pIB->invalidCpuData && apTSDA->pIB->pData) {
            memcpy_s(apTSDA->pIB->pData, apTSDA->pIB->uiDataSize,
                     static_cast<unsigned char*>(msr.pData) + apTSDA->uiVBSize, apTSDA->pIB->uiDataSize);
            apTSDA->pIB->invalidCpuData = false;
        }
    }
    LeaveCriticalSection(&Data.rendererLock);
    return ready;
}
}   // namespace f4m_141d0dd80

// @f4 0x141d0deb0
// BSGraphics::Renderer::ReleaseTriShapeDataAccess   bsgraphicsrenderer.cpp:8769
namespace f4m_141d0dec0 {
struct Arg1;
struct Object;
class Type2_0;
class Type_1461ddc60;
class Type4_8;

struct Arg1
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Member2590_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x2590];
	Member2590_Object k2590;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

class Type_1461ddc60
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15(Type4_8*, unsigned int);
};

class Type4_8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

extern Type_1461ddc60* BSGraphics_pImmediateContext;
extern unsigned __int64 DAT_1461e3080;
extern char DAT_1461dff00[];
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
unsigned char BSTLocklessQueue_PtrMultiProdCons_TryAdd(void*, Type2_0*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_3(unsigned __int64, Arg1*);

void BSGraphics_Renderer_ReleaseTriShapeDataAccess(Object* apThis, Arg1* apArg1)
{
	if (apArg1->p0)
	{
	EnterCriticalSection(&apThis->k2590);
	Type2_0* v0 = apArg1->p0;
	unsigned char r1 = BSTLocklessQueue_PtrMultiProdCons_TryAdd(DAT_1461dff00, apArg1->p0);
	if (!(unsigned char)r1)
	{
	v0->V2();
	}
	BSGraphics_pImmediateContext->V15(apArg1->p8, 0);
	apArg1->p8->V2();
	LeaveCriticalSection(&apThis->k2590);
	}
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_3(DAT_1461e3080, apArg1);
}
}   // namespace f4m_141d0dec0

// @f4 0x141d0df50
// BSGraphics::Renderer::InvalidateBuffer   bsgraphicsrenderer.cpp:8788
namespace f4m_141d0df60 {
// Object whose flag byte at 0x4c is set; the rest of the layout is not known yet.
struct FlagWriteTarget {
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t unk28;
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    uint32_t unk48;
    uint8_t unk4C;
};

static_assert(offsetof(FlagWriteTarget, unk4C) == 0x4c, "flag byte offset");

void BSGraphics_Renderer_InvalidateBuffer(void* unused, FlagWriteTarget* target) {
    target->unk4C = 1;
}
}   // namespace f4m_141d0df60

// @f4 0x141d0df60
// BSGraphics::Renderer::ConvertTriShapeToDynamicTriShape   bsgraphicsrenderer.cpp:3789
namespace f4m_141d0df70 {
class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int N, class A, class L>
    class TLockingUserPool
    {
    public:
        void* Allocate() throw();
    };
}

extern BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* DAT_1461e2f90;

namespace BSGraphics
{
    struct ResourceCacheAllocator {};

    struct VertexBuffer { char pad[0x38]; long uiRefCount; };
    struct IndexBuffer { char pad[0x38]; long uiRefCount; };

    class TriShape
    {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}
        uint64_t uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        uint32_t uiRefCount;
    };

    class DynamicTriShape : public TriShape
    {
    public:
        DynamicTriShape() : uiDynamicBufferSize(0) {}
        static void* operator new(size_t) { return DAT_1461e2f90->Allocate(); }
        uint32_t uiDynamicBufferSize;
    };

    class Renderer
    {
    public:
        DynamicTriShape* ConvertTriShapeToDynamicTriShape(TriShape* apTriShape, unsigned int auiVertexCount);
    };

    // src: PC_PDB_2019 0x141d0df70
    DynamicTriShape* Renderer::ConvertTriShapeToDynamicTriShape(TriShape* apTriShape, unsigned int auiVertexCount)
    {
        DynamicTriShape* pDynamic = new DynamicTriShape();
        pDynamic->pIB = apTriShape->pIB;
        pDynamic->pVB = apTriShape->pVB;
        pDynamic->uiRefCount = 1;
        pDynamic->uiVertexDesc = apTriShape->uiVertexDesc;
        pDynamic->uiDynamicBufferSize = (uint32_t)((apTriShape->uiVertexDesc >> 2) & 0x3c) * auiVertexCount;
        _InterlockedIncrement(&apTriShape->pIB->uiRefCount);
        _InterlockedIncrement(&apTriShape->pVB->uiRefCount);
        return pDynamic;
    }
}
}   // namespace f4m_141d0df70

// @f4 0x141d100c0
// BSGraphics::Renderer::RemoveTextureArraySlice   bsgraphicsrenderer.cpp:5603
namespace f4m_141d100d0 {
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_RemoveTextureArraySlice()
{
}
}   // namespace f4m_141d100d0

// @f4 0x141d100d0
// BSGraphics::Renderer::RunComputeShader   bsgraphicsrenderer.cpp:7643
namespace f4m_141d100e0 {
struct Arg1;
class Type_146a8cb18;
struct Type_146a8cb20;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41(unsigned int, unsigned int, unsigned int);
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69(unsigned __int64, unsigned int, unsigned int);
	virtual void V70();
	virtual void V71(unsigned int, unsigned int, void*);
};

struct Member1b40_Type_146a8cb20
{
	char data[0x8];
};

struct Type_146a8cb20
{
	char pad00[0x1b40];
	Member1b40_Type_146a8cb20 k1b40;
};

extern __declspec(thread) Type_146a8cb18* BSGraphics_pContext;
extern __declspec(thread) Type_146a8cb20* BSGraphics_pCurContext;
void BSGraphics_SetDirtyStates(unsigned int, unsigned char);

void BSGraphics_Renderer_RunComputeShader(void*, Arg1* apArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	BSGraphics_SetDirtyStates(0, 1);
	BSGraphics_pContext->V69(apArg1->u8, 0, 0);
	BSGraphics_pContext->V71(0, 1, &BSGraphics_pCurContext->k1b40);
	BSGraphics_pContext->V41((unsigned int)auiArg2, (unsigned int)auiArg3, (unsigned int)auiArg4);
}
}   // namespace f4m_141d100e0

// @f4 0x141d10190
// BSGraphics::Renderer::CopyTexturesOffline   bsgraphicsrenderer.cpp:5880
namespace f4m_141d101a0 {
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R8G8B8A8_UNORM = 28 };
enum D3D11_SRV_DIMENSION {
  D3D11_SRV_DIMENSION_UNKNOWN = 0,
  D3D11_SRV_DIMENSION_TEXTURE2D = 4
};
struct D3D11_TEXTURE2D_DESC {
  unsigned Width, Height, MipLevels, ArraySize;
  DXGI_FORMAT Format;
  struct {
    unsigned Count, Quality;
  } SampleDesc;
  unsigned Usage, BindFlags, CPUAccessFlags, MiscFlags;
};
struct D3D11_TEX2D_SRV {
  unsigned MostDetailedMip, MipLevels;
};
struct D3D11_SHADER_RESOURCE_VIEW_DESC {
  DXGI_FORMAT Format;
  D3D11_SRV_DIMENSION ViewDimension;
  union {
    D3D11_TEX2D_SRV Texture2D;
    struct {
      unsigned MostDetailedMip, MipLevels, FirstArraySlice, ArraySize;
    } Texture2DArray;
  };
};
struct _GUID;
struct IUnknown {
  virtual long QueryInterface(const _GUID &, void **) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct ID3D11Device;
struct ID3D11Buffer;
struct ID3D11Texture1D;
struct ID3D11Texture2D;
struct ID3D11Texture3D;
struct D3D11_BUFFER_DESC;
struct D3D11_TEXTURE1D_DESC;
struct D3D11_TEXTURE3D_DESC;
struct D3D11_SUBRESOURCE_DATA;
enum D3D11_RESOURCE_DIMENSION : unsigned;
struct ID3D11DeviceChild : IUnknown {
  virtual void GetDevice(ID3D11Device **) = 0;
  virtual long GetPrivateData(const _GUID &, unsigned *, void *) = 0;
  virtual long SetPrivateData(const _GUID &, unsigned, const void *) = 0;
  virtual long SetPrivateDataInterface(const _GUID &, const IUnknown *) = 0;
};
struct ID3D11Resource : ID3D11DeviceChild {
  virtual void GetType(D3D11_RESOURCE_DIMENSION *) = 0;
  virtual void SetEvictionPriority(unsigned) = 0;
  virtual unsigned GetEvictionPriority() = 0;
};
struct ID3D11Texture2D : ID3D11Resource {
  virtual void GetDesc(D3D11_TEXTURE2D_DESC *) = 0;
};
struct ID3D11ShaderResourceView : ID3D11DeviceChild {
  virtual void GetResource(ID3D11Resource **) = 0;
};
struct ID3D11Device : IUnknown {
  virtual long CreateBuffer(const D3D11_BUFFER_DESC *,
                            const D3D11_SUBRESOURCE_DATA *,
                            ID3D11Buffer **) = 0;
  virtual long CreateTexture1D(const D3D11_TEXTURE1D_DESC *,
                               const D3D11_SUBRESOURCE_DATA *,
                               ID3D11Texture1D **) = 0;
  virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC *,
                               const D3D11_SUBRESOURCE_DATA *,
                               ID3D11Texture2D **) = 0;
  virtual long CreateTexture3D(const D3D11_TEXTURE3D_DESC *,
                               const D3D11_SUBRESOURCE_DATA *,
                               ID3D11Texture3D **) = 0;
  virtual long CreateShaderResourceView(ID3D11Resource *,
                                        const D3D11_SHADER_RESOURCE_VIEW_DESC *,
                                        ID3D11ShaderResourceView **) = 0;
};
struct ID3D11DeviceContext;

namespace DirectX {
struct Image;
struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  unsigned miscFlags;
  DXGI_FORMAT format;
  unsigned dimension;
};
struct Rect {
  size_t x, y, w, h;
  Rect(size_t left, size_t top, size_t width, size_t height)
      : x(left), y(top), w(width), h(height) {}
};
class ScratchImage {
public:
  size_t imageCount, allocationSize;
  TexMetadata metadata;
  Image *images;
  unsigned char *pixels;
  ScratchImage() : imageCount(0), allocationSize(0), images(0), pixels(0) {}
  const Image *GetImage(size_t, size_t, size_t) const;
  void Release();
  ~ScratchImage() { Release(); }
};
} // namespace DirectX

namespace DirectX {
long CaptureTexture(ID3D11Device *, ID3D11DeviceContext *, ID3D11Resource *,
                    ScratchImage &);
long CopyRectangle(const Image &, const Rect &, const Image &, unsigned long,
                   size_t, size_t);
long CreateTexture(ID3D11Device *, const Image *, size_t, const TexMetadata &,
                   ID3D11Resource **);
} // namespace DirectX
namespace BSGraphics {
class Texture {
public:
  ID3D11ShaderResourceView *view;
};
struct RendererData {
  char deviceState[0x48];
  ID3D11Device *device;
  ID3D11DeviceContext *context;
};
class Renderer {
public:
  bool bSkipNextPresent;
  void (*ResetRenderTargets)();
  RendererData Data;
  void GetTextureDimensions(Texture *texture, unsigned &width,
                            unsigned &height) {
    if (texture->view) {
      ID3D11Resource *resource;
      texture->view->GetResource(&resource);
      D3D11_TEXTURE2D_DESC desc;
      static_cast<ID3D11Texture2D *>(resource)->GetDesc(&desc);
      width = desc.Width;
      height = desc.Height;
      resource->Release();
    }
  }
  void CopyTexturesOffline(Texture *, unsigned, Texture **, const int *,
                           const int *);
};
} // namespace BSGraphics
extern ID3D11Device *BSGraphics_pDevice;

// src: PC_PDB_2019 0x141d101a0
void BSGraphics::Renderer::CopyTexturesOffline(Texture *apDst,
                                               unsigned auiTextureCount,
                                               Texture **apSrc,
                                               const int *aiDstX,
                                               const int *aiDstY) {
  ID3D11Resource *pdst;
  apDst->view->GetResource(&pdst);
  DirectX::ScratchImage dst;
  DirectX::CaptureTexture(Data.device, Data.context, pdst, dst);
  const DirectX::Image *destination = dst.GetImage(0, 0, 0);
  unsigned src_w, src_h;
  for (unsigned i = 0; i < auiTextureCount; ++i) {
    ID3D11Resource *psrc;
    apSrc[i]->view->GetResource(&psrc);
    DirectX::ScratchImage src;
    DirectX::CaptureTexture(Data.device, Data.context, psrc, src);
    const DirectX::Image *image = src.GetImage(0, 0, 0);
    GetTextureDimensions(apSrc[i], src_w, src_h);
    DirectX::Rect rect(0, 0, src_w, src_h);
    DirectX::CopyRectangle(*image, rect, *destination, 0x100000, aiDstX[i],
                           aiDstY[i]);
    psrc->Release();
  }
  ID3D11Resource *pnewTex = 0;
  DirectX::CreateTexture(Data.device, destination, 1, dst.metadata, &pnewTex);
  D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc;
  memset(static_cast<void *>(&SRVDesc), 0, sizeof(SRVDesc));
  SRVDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
  SRVDesc.Texture2D.MipLevels = 1;
  BSGraphics_pDevice->CreateShaderResourceView(pnewTex, &SRVDesc, &apDst->view);
  pnewTex->Release();
  pdst->Release();
}
}   // namespace f4m_141d101a0

// @f4 0x141d103f0
// BSGraphics::Renderer::SetShaders   bsgraphicsrenderer.cpp:7587
namespace f4m_141d10400 {
namespace BSGraphics {
class DomainShader;
class HullShader;
class PixelShader;
class Renderer;
class VertexShader;
}
namespace BSGraphics {
class Renderer {
public:
    void SetShaders(BSGraphics::VertexShader * apVShader, BSGraphics::HullShader * apHShader, BSGraphics::DomainShader * apDShader, BSGraphics::PixelShader * apPShader);
};
}

extern int64_t BSGraphics_pDefaultContext;
extern __declspec(thread) int64_t * BSGraphics_pContext;
extern __declspec(thread) int64_t BSGraphics_pCurContext;

// src: PC_PDB_2019 0x141d10400
void BSGraphics::Renderer::SetShaders(BSGraphics::VertexShader * apVShader, BSGraphics::HullShader * apHShader, BSGraphics::DomainShader * apDShader, BSGraphics::PixelShader * apPShader)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apVShader;
    uint8_t * a2 = (uint8_t *)apHShader;
    uint8_t * a3 = (uint8_t *)apDShader;
    uint8_t * a4 = (uint8_t *)apPShader;
    uint64_t v2;
    uint32_t *v3;
    uint64_t v5;
    int64_t v4;

        v4 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
    v3 = (uint32_t *)(v4);
    v5 = 0;
    if (a1 != *(uint8_t **)(v4 + 0x688)) {
        v2 = v5;
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*BSGraphics_pContext + 0x58))(BSGraphics_pContext,(a1 != (uint8_t *)0x0 ? *(uint64_t *)(a1 + 8) : v2),0,0);
        *v3 = *v3 | 0x20;
        *(uint8_t **)(v4 + 0x688) = a1;
    }
    if (a2 != *(uint8_t **)(v4 + 0x698)) {
        v2 = v5;
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*BSGraphics_pContext + 0x1e0))(BSGraphics_pContext,(a2 != (uint8_t *)0x0 ? *(uint64_t *)(a2 + 8) : v2),0,0);
        *(uint8_t **)(v4 + 0x698) = a2;
    }
    if (a3 != *(uint8_t **)(v4 + 0x690)) {
        v2 = v5;
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*BSGraphics_pContext + 0x200))(BSGraphics_pContext,(a3 != (uint8_t *)0x0 ? *(uint64_t *)(a3 + 8) : v2),0,0);
        *(uint8_t **)(v4 + 0x690) = a3;
    }
    if (a4 != *(uint8_t **)(v4 + 0x6a0)) {
        if (a4 != (uint8_t *)0x0) {
            v5 = *(uint64_t *)(a4 + 8);
        }
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*BSGraphics_pContext + 0x48))(BSGraphics_pContext,v5,0,0);
        *(uint8_t **)(v4 + 0x6a0) = a4;
    }
    if ((a2 == (uint8_t *)0x0) && (a3 == (uint8_t *)0x0)) {
        if (*(int *)(v4 + 0x6a8) == 4) {
            return;
        }
        *(uint32_t *)(v4 + 0x6a8) = 4;
    }
    else {
        if (*(int *)(v4 + 0x6a8) == 0x23) {
            return;
        }
        *(uint32_t *)(v4 + 0x6a8) = 0x23;
    }
    *v3 = *v3 | 0x40;
    return;
}
}   // namespace f4m_141d10400

// @f4 0x141d10570
// BSGraphics::Renderer::CreateVertexShaderFromStream   bsgraphicsrenderer.cpp:6444
namespace f4m_141d10580 {
struct BSIStream_141d10580 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct Shader_141d10580 {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint32_t size;
    uint32_t pad14;
    uint64_t f18;
    void* f20;
    uint64_t pad28;
    uint64_t f30;
    void* f38;
    uint64_t pad40;
    uint64_t f48;
    void* f50;
    uint64_t pad58;
    uint64_t f60;
    uint8_t f68[0x20];
    uint8_t bytecode[1];
};

struct D3DDevice_141d10580 {
    void** vtbl;
};

extern "C" {
    extern void* VS_CB_SCRATCH[];
    extern D3DDevice_141d10580* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    Shader_141d10580* BSGraphics_AllocateUCodeBuffer(uint32_t bytes);
}

struct Renderer_141d10580 {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10580
    Shader_141d10580* CreateShaderFromStream_141d10580(BSIStream_141d10580* stream);
};

Shader_141d10580* Renderer_141d10580::CreateShaderFromStream_141d10580(BSIStream_141d10580* stream) {
    Shader_141d10580* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        BSIOStreamTraits_Read(traits, &magic, 4);
        if (magic == 0x11223344) {
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            s = BSGraphics_AllocateUCodeBuffer(size + 0x88);
            s->size = size;
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, &s->f60, 8);
            BSIOStreamTraits_Read(traits, s->f68, 0x20);
            uint8_t flags[4];
            BSIOStreamTraits_Read(traits, flags, 4);
            BSIOStreamTraits_Read(traits, s->bytecode, size);
            if (flags[0]) {
                s->f18 = flags[0];
            } else {
                s->f18 = 0;
                s->f20 = VS_CB_SCRATCH;
            }
            if (flags[1]) {
                s->f30 = flags[1];
            } else {
                s->f30 = 0;
                s->f38 = VS_CB_SCRATCH;
            }
            if (flags[2]) {
                s->f48 = flags[2];
            } else {
                s->f48 = 0;
                s->f50 = VS_CB_SCRATCH;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[12]))(BSGraphics_pDevice, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace f4m_141d10580

// @f4 0x141d106f0
// BSGraphics::Renderer::CreateVertexShaderFromBuffer   bsgraphicsrenderer.cpp:6366
namespace f4m_141d10700 {
// src: PC_PDB_2019 0x141d10700
//
// Creates a vertex shader object from a compiled byte-code buffer. The object and
// its copy of the byte code are one allocation; the constant groups fall back to
// the scratch buffer when the constant-buffer description does not ask for one.

namespace BSGraphics {
    struct ConstantGroup {
        unsigned __int64 uiData;   // +0x00
        void* pBuffer;             // +0x08
        unsigned __int64 uiUnused; // +0x10
    };

    struct VertexShader {
        unsigned int uiID;                    // +0x00
        void* pShader;                        // +0x08
        unsigned int uiByteCodeSize;          // +0x10
        ConstantGroup ConstantBuffers[3];     // +0x18
        unsigned __int64 uiShaderDesc;        // +0x60
        unsigned char ConstantTable[32];      // +0x68
    };

    class Renderer {
    public:
        VertexShader* CreateVertexShaderFromBuffer(void const* apBuffer, unsigned __int64 auiBufferSize,
                                                   unsigned int auiID, unsigned __int64 auiShaderDesc,
                                                   unsigned char* apConstantBuffer, unsigned char* apConstantTable);
    };

    void* AllocateUCodeBuffer(unsigned int auiSize);
}

extern char VS_CB_SCRATCH;
extern void* BSGraphics_pDevice;

typedef long (*CreateVertexShaderProc)(void* apDevice, void const* apBuffer, unsigned __int64 auiBufferSize,
                                       void* apClassLinkage, void** appShader);

BSGraphics::VertexShader* BSGraphics::Renderer::CreateVertexShaderFromBuffer(void const* apBuffer, unsigned __int64 auiBufferSize,
                                                                            unsigned int auiID, unsigned __int64 auiShaderDesc,
                                                                            unsigned char* apConstantBuffer, unsigned char* apConstantTable)
{
    BSGraphics::VertexShader* pShader = nullptr;
    if (apBuffer && auiBufferSize) {
        pShader = (BSGraphics::VertexShader*)BSGraphics::AllocateUCodeBuffer(
            (unsigned int)(auiBufferSize + sizeof(BSGraphics::VertexShader)));
        pShader->uiByteCodeSize = (unsigned int)auiBufferSize;
        memcpy_s(pShader + 1, auiBufferSize, apBuffer, auiBufferSize);

        pShader->uiID = auiID;
        pShader->uiShaderDesc = auiShaderDesc;
        if (apConstantTable) {
            memcpy_s(pShader->ConstantTable, sizeof(pShader->ConstantTable), apConstantTable, sizeof(pShader->ConstantTable));
        } else {
            memset(pShader->ConstantTable, 0, sizeof(pShader->ConstantTable));
        }

        if (apConstantBuffer) {
            for (int i = 0; i < 3; ++i) {
                if (apConstantBuffer[i]) {
                    pShader->ConstantBuffers[i].uiData = apConstantBuffer[i];
                } else {
                    pShader->ConstantBuffers[i].uiData = 0;
                    pShader->ConstantBuffers[i].pBuffer = &VS_CB_SCRATCH;
                }
            }
        } else {
            for (int i = 0; i < 3; ++i) {
                pShader->ConstantBuffers[i].uiData = 0;
                pShader->ConstantBuffers[i].pBuffer = &VS_CB_SCRATCH;
            }
        }

        void** ppVtbl = *(void***)BSGraphics_pDevice;
        ((CreateVertexShaderProc)ppVtbl[12])(BSGraphics_pDevice, apBuffer, auiBufferSize, nullptr, &pShader->pShader);
    }

    return pShader;
}
}   // namespace f4m_141d10700

// @f4 0x141d10850
// BSGraphics::Renderer::DestroyShader   bsgraphicsrenderer.cpp:7542
namespace f4m_141d10860 {
struct Listener {
    virtual void OnAttach();
    virtual void OnDetach();
    virtual void Notify();
};
struct ListenerEntry {
    const void* owner;
    Listener* listener;
};
struct NotificationDispatcher {
    void BSGraphics_Renderer_DestroyShader(const ListenerEntry& entry);
};

void NotificationDispatcher::BSGraphics_Renderer_DestroyShader(const ListenerEntry& entry)
{
    if (entry.listener)
        entry.listener->Notify();
}
}   // namespace f4m_141d10860

// @f4 0x141d10870
// BSGraphics::Renderer::CreateHullShaderFromStream   bsgraphicsrenderer.cpp:6782
namespace f4m_141d10880 {
struct BSIStream_141d10880 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct Shader_141d10880 {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint32_t size;
    uint32_t pad14;
    uint64_t f18;
    void* f20;
    uint64_t pad28;
    uint64_t f30;
    void* f38;
    uint64_t pad40;
    uint64_t f48;
    void* f50;
    uint64_t pad58;
    uint64_t f60;
    uint8_t f68[0x20];
    uint8_t bytecode[1];
};

struct D3DDevice_141d10880 {
    void** vtbl;
};

extern "C" {
    extern void* SCRATCH[];
    extern D3DDevice_141d10880* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    Shader_141d10880* BSGraphics_AllocateUCodeBuffer(uint32_t bytes);
}

struct Renderer_141d10880 {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10880
    Shader_141d10880* CreateShaderFromStream_141d10880(BSIStream_141d10880* stream);
};

Shader_141d10880* Renderer_141d10880::CreateShaderFromStream_141d10880(BSIStream_141d10880* stream) {
    Shader_141d10880* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        BSIOStreamTraits_Read(traits, &magic, 4);
        if (magic == 0x11223344) {
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            s = BSGraphics_AllocateUCodeBuffer(size + 0x88);
            s->size = size;
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, &s->f60, 8);
            BSIOStreamTraits_Read(traits, s->f68, 0x20);
            uint8_t flags[4];
            BSIOStreamTraits_Read(traits, flags, 4);
            BSIOStreamTraits_Read(traits, s->bytecode, size);
            if (flags[0]) {
                s->f18 = flags[0];
            } else {
                s->f18 = 0;
                s->f20 = SCRATCH;
            }
            if (flags[1]) {
                s->f30 = flags[1];
            } else {
                s->f30 = 0;
                s->f38 = SCRATCH;
            }
            if (flags[2]) {
                s->f48 = flags[2];
            } else {
                s->f48 = 0;
                s->f50 = SCRATCH;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[16]))(BSGraphics_pDevice, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace f4m_141d10880

// @f4 0x141d10a00
// BSGraphics::Renderer::DestroyShader   bsgraphicsrenderer.cpp:7551
namespace f4m_141d10a10 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct Container
{
    uint8_t unknown000[8];
    VirtualObject* object;
};

void BSGraphics_Renderer_DestroyShader_2(void* context, Container* container)
{
    VirtualObject* object = container->object;
    if (object != NULL)
        object->unknown010();
}
}   // namespace f4m_141d10a10

// @f4 0x141d10a20
// BSGraphics::Renderer::CreateDomainShaderFromStream   bsgraphicsrenderer.cpp:7121
namespace f4m_141d10a30 {
struct BSIStream_141d10a30 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct Shader_141d10a30 {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint32_t size;
    uint32_t pad14;
    uint64_t f18;
    void* f20;
    uint64_t pad28;
    uint64_t f30;
    void* f38;
    uint64_t pad40;
    uint64_t f48;
    void* f50;
    uint64_t pad58;
    uint64_t f60;
    uint8_t f68[0x20];
    uint8_t bytecode[1];
};

struct D3DDevice_141d10a30 {
    void** vtbl;
};

extern "C" {
    extern void* SCRATCH_2[];
    extern D3DDevice_141d10a30* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    Shader_141d10a30* BSGraphics_AllocateUCodeBuffer(uint32_t bytes);
}

struct Renderer_141d10a30 {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10a30
    Shader_141d10a30* CreateShaderFromStream_141d10a30(BSIStream_141d10a30* stream);
};

Shader_141d10a30* Renderer_141d10a30::CreateShaderFromStream_141d10a30(BSIStream_141d10a30* stream) {
    Shader_141d10a30* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        BSIOStreamTraits_Read(traits, &magic, 4);
        if (magic == 0x11223344) {
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            s = BSGraphics_AllocateUCodeBuffer(size + 0x88);
            s->size = size;
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, &s->f60, 8);
            BSIOStreamTraits_Read(traits, s->f68, 0x20);
            uint8_t flags[4];
            BSIOStreamTraits_Read(traits, flags, 4);
            BSIOStreamTraits_Read(traits, s->bytecode, size);
            if (flags[0]) {
                s->f18 = flags[0];
            } else {
                s->f18 = 0;
                s->f20 = SCRATCH_2;
            }
            if (flags[1]) {
                s->f30 = flags[1];
            } else {
                s->f30 = 0;
                s->f38 = SCRATCH_2;
            }
            if (flags[2]) {
                s->f48 = flags[2];
            } else {
                s->f48 = 0;
                s->f50 = SCRATCH_2;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[17]))(BSGraphics_pDevice, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace f4m_141d10a30

// @f4 0x141d10bb0
// BSGraphics::Renderer::DestroyShader   bsgraphicsrenderer.cpp:7560
namespace f4m_141d10bc0 {
// Forwards to the held object's third virtual when one is attached.
struct HeldObject
{
    virtual ~HeldObject();
    virtual void Unk01();
    virtual void Unk02();
};

struct Holder
{
    void* unk00;
    HeldObject* object;
};

void BSGraphics_Renderer_DestroyShader_3(void* context, Holder* holder)
{
    if (holder->object)
        holder->object->Unk02();
}
}   // namespace f4m_141d10bc0

// @f4 0x141d10bd0
// BSGraphics::Renderer::CreatePixelShaderFromBuffer   bsgraphicsrenderer.cpp:8037
namespace f4m_141d10be0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern ID3D11Device* BSGraphics_pDevice;
extern float PS_CB_SCRATCH[];

namespace BSGraphics {
class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

class PixelShader {
public:
    unsigned int uiID;
    ID3D11PixelShader* pShader;
    ConstantGroup ConstantBuffers[3];
    unsigned char ConstantTable[32]; // Shader constant lookup table.
};

class Renderer {
public:
    PixelShader* CreatePixelShaderFromBuffer(const void* apBuffer, size_t auiBufferSize,
        unsigned int auiID, unsigned char* apConstantBuffers, unsigned char* apConstantTable);
};

// src: PC_PDB_2019 0x141d10be0
PixelShader* Renderer::CreatePixelShaderFromBuffer(const void* apBuffer, size_t auiBufferSize,
    unsigned int auiID, unsigned char* apConstantBuffers, unsigned char* apConstantTable)
{
    PixelShader* shader = 0;
    if (apBuffer && auiBufferSize) {
        shader = static_cast<PixelShader*>(
            MemoryManager::GetSingleton().Allocate(sizeof(PixelShader), 0, false));
        shader->uiID = auiID;
        if (apConstantTable)
            memcpy_s(shader->ConstantTable, sizeof(shader->ConstantTable), apConstantTable, sizeof(shader->ConstantTable));
        else
            memset(shader->ConstantTable, 0, sizeof(shader->ConstantTable));

        if (apConstantBuffers) {
            for (unsigned int i = 0; i < 3; ++i) {
                if (apConstantBuffers[i]) {
                    shader->ConstantBuffers[i].pBuffer = reinterpret_cast<ID3D11Buffer*>(static_cast<uintptr_t>(apConstantBuffers[i]));
                } else {
                    shader->ConstantBuffers[i].pBuffer = 0;
                    shader->ConstantBuffers[i].pData = PS_CB_SCRATCH;
                }
            }
        } else {
            for (unsigned int i = 0; i < 3; ++i) {
                shader->ConstantBuffers[i].pBuffer = 0;
                shader->ConstantBuffers[i].pData = PS_CB_SCRATCH;
            }
        }

        BSGraphics_pDevice->CreatePixelShader(apBuffer, auiBufferSize, 0, &shader->pShader);
    }
    return shader;
}
}
}   // namespace f4m_141d10be0

// @f4 0x141d10d30
// BSGraphics::Renderer::CreatePixelShaderFromStream   bsgraphicsrenderer.cpp:8113
namespace f4m_141d10d40 {
struct BSIStream_141d10d40 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct PixelShader_141d10d40 {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint64_t f10;
    void* f18;
    uint64_t pad20;
    uint64_t f28;
    void* f30;
    uint64_t pad38;
    uint64_t f40;
    void* f48;
    uint64_t pad50;
    uint8_t f58[0x20];
};

struct D3DDevice_141d10d40 {
    void** vtbl;
};

extern "C" {
    extern uint8_t DAT_1438cc980[];
    extern uint32_t DAT_1438cce00;
    extern void* PS_CB_SCRATCH[];
    extern D3DDevice_141d10d40* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    PixelShader_141d10d40* BSGraphics_CreatePixelShader();
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* MemoryManager_GetThreadScrapHeap(void* mgr);
    void* ScrapHeap_Allocate(void* heap, size_t size, size_t align);
    void ScrapHeap_Deallocate(void* heap, void* ptr);
}

static inline void* GetMemMgr_141d10d40() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct Renderer_141d10d40 {
    // src: PC_PDB_2019 0x141d10d40
    PixelShader_141d10d40* CreatePixelShaderFromStream(BSIStream_141d10d40* stream);
};

PixelShader_141d10d40* Renderer_141d10d40::CreatePixelShaderFromStream(BSIStream_141d10d40* stream) {
    PixelShader_141d10d40* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        BSIOStreamTraits_Read(traits, &magic, 4);
        if (magic == 0x11223344) {
            s = BSGraphics_CreatePixelShader();
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, s->f58, 0x20);
            uint8_t flags[4];
            BSIOStreamTraits_Read(traits, flags, 4);
            void* bc = ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(GetMemMgr_141d10d40()), size, 8);
            BSIOStreamTraits_Read(traits, bc, size);
            if (flags[0]) {
                s->f10 = flags[0];
            } else {
                s->f10 = 0;
                s->f18 = PS_CB_SCRATCH;
            }
            if (flags[1]) {
                s->f28 = flags[1];
            } else {
                s->f28 = 0;
                s->f30 = PS_CB_SCRATCH;
            }
            if (flags[2]) {
                s->f40 = flags[2];
            } else {
                s->f40 = 0;
                s->f48 = PS_CB_SCRATCH;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[15]))(BSGraphics_pDevice, bc, size, 0, &s->dxShader);
            ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(GetMemMgr_141d10d40()), bc);
        }
    }
    return s;
}
}   // namespace f4m_141d10d40

// @f4 0x141d10f00
// BSGraphics::Renderer::DestroyShader   bsgraphicsrenderer.cpp:7569
namespace f4m_141d10f10 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct Container
{
    uint8_t unknown000[8];
    VirtualObject* object;
};

void BSGraphics_Renderer_DestroyShader_4(void* context, Container* container)
{
    VirtualObject* object = container->object;
    if (object != NULL)
        object->unknown010();
}
}   // namespace f4m_141d10f10

// @f4 0x141d10f20
// BSGraphics::Renderer::ClearPixelShader   bsgraphicsrenderer.cpp:7632
namespace f4m_141d10f30 {
struct ThreadLocalObject_141d10f30
{
    void** vtable;
};

extern __declspec(thread) ThreadLocalObject_141d10f30* BSGraphics_pContext;

void BSGraphics_Renderer_ClearPixelShader()
{
    ((void (*)(ThreadLocalObject_141d10f30*, uint64_t, uint64_t, uint32_t))BSGraphics_pContext->vtable[9])(BSGraphics_pContext, 0, 0, 0);
}
}   // namespace f4m_141d10f30

// @f4 0x141d10f60
// BSGraphics::Renderer::ClearComputeShader   bsgraphicsrenderer.cpp:7636
namespace f4m_141d10f70 {
class Type_146a8cb18;

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69(unsigned int, unsigned int, unsigned int);
};

extern __declspec(thread) Type_146a8cb18* BSGraphics_pContext;

void BSGraphics_Renderer_ClearComputeShader()
{
	BSGraphics_pContext->V69(0, 0, 0);
}
}   // namespace f4m_141d10f70

// @f4 0x141d10fa0
// BSGraphics::Renderer::CreateComputeShaderFromStream   bsgraphicsrenderer.cpp:7465
namespace f4m_141d10fb0 {
struct BSIStream_141d10fb0 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct Shader_141d10fb0 {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint32_t size;
    uint32_t pad14;
    uint64_t f18;
    void* f20;
    uint64_t pad28;
    uint64_t f30;
    void* f38;
    uint64_t pad40;
    uint64_t f48;
    void* f50;
    uint64_t pad58;
    uint64_t f60;
    uint8_t f68[0x20];
    uint8_t bytecode[1];
};

struct D3DDevice_141d10fb0 {
    void** vtbl;
};

extern "C" {
    extern void* SCRATCH_3[];
    extern D3DDevice_141d10fb0* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    Shader_141d10fb0* BSGraphics_AllocateUCodeBuffer(uint32_t bytes);
}

struct Renderer_141d10fb0 {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10fb0
    Shader_141d10fb0* CreateShaderFromStream_141d10fb0(BSIStream_141d10fb0* stream);
};

Shader_141d10fb0* Renderer_141d10fb0::CreateShaderFromStream_141d10fb0(BSIStream_141d10fb0* stream) {
    Shader_141d10fb0* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        BSIOStreamTraits_Read(traits, &magic, 4);
        if (magic == 0x11223344) {
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            s = BSGraphics_AllocateUCodeBuffer(size + 0x88);
            s->size = size;
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, &s->f60, 8);
            BSIOStreamTraits_Read(traits, s->f68, 0x20);
            uint8_t flags[4];
            BSIOStreamTraits_Read(traits, flags, 4);
            BSIOStreamTraits_Read(traits, s->bytecode, size);
            if (flags[0]) {
                s->f18 = flags[0];
            } else {
                s->f18 = 0;
                s->f20 = SCRATCH_3;
            }
            if (flags[1]) {
                s->f30 = flags[1];
            } else {
                s->f30 = 0;
                s->f38 = SCRATCH_3;
            }
            if (flags[2]) {
                s->f48 = flags[2];
            } else {
                s->f48 = 0;
                s->f50 = SCRATCH_3;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[18]))(BSGraphics_pDevice, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace f4m_141d10fb0

// @f4 0x141d15150
// BSGraphics::Renderer::CreateDepthStencilTarget   bsgraphicsrenderer.cpp:3181
namespace f4m_141d15160 {
class BSD3DResourceCreator;
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0> DAT_1461df380, DAT_1461df680;
extern volatile long DAT_14384f884;
extern __declspec(thread) unsigned int etMemContextS;
extern ID3D11Device* BSGraphics_pDevice;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    unsigned int previous;
};
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    struct DepthStencilTargetProperties
    {
        unsigned int uiWidth, uiHeight, uiArraySize, uiMultiSample;
        int iAlias;
        bool bSampleable, bHTILE, Stencil, Use16BitsDepth;
    };
    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };


    class Renderer
    {
    public:
    protected:
        unsigned int CreateDepthStencilTarget(int aId, const wchar_t* apName, const DepthStencilTargetProperties& aProperties);
    public:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d15160
unsigned int BSGraphics::Renderer::CreateDepthStencilTarget(int aId, const wchar_t* apName,
                                                           const DepthStencilTargetProperties& aProperties)
{
    MemoryContextScope tempMemContext24(0x25);
    unsigned int index;
    unsigned int* entry = DAT_1461df380.Next();
    if (entry) {
        index = *entry;
        DAT_1461df680.Add(entry);
    } else {
        index = InterlockedExchangeAdd(&DAT_14384f884, 1);
    }

    DXGI_FORMAT textureFormat, viewFormat, sampleFormat;
    if (aProperties.Use16BitsDepth) {
        textureFormat = aProperties.Stencil ? DXGI_FORMAT_R24G8_TYPELESS : DXGI_FORMAT_R16_TYPELESS;
        viewFormat = aProperties.Stencil ? DXGI_FORMAT_D24_UNORM_S8_UINT : DXGI_FORMAT_D16_UNORM;
        sampleFormat = aProperties.Stencil ? DXGI_FORMAT_R24_UNORM_X8_TYPELESS : DXGI_FORMAT_R16_UNORM;
    } else {
        textureFormat = aProperties.Stencil ? DXGI_FORMAT_R24G8_TYPELESS : DXGI_FORMAT_R32_TYPELESS;
        viewFormat = aProperties.Stencil ? DXGI_FORMAT_D24_UNORM_S8_UINT : DXGI_FORMAT_D32_FLOAT;
        sampleFormat = aProperties.Stencil ? DXGI_FORMAT_R24_UNORM_X8_TYPELESS : DXGI_FORMAT_R32_FLOAT;
    }

    D3D11_TEXTURE2D_DESC desc;
    desc.Width = aProperties.uiWidth;
    desc.Height = aProperties.uiHeight;
    desc.MipLevels = 1;
    desc.ArraySize = aProperties.uiArraySize;
    desc.Format = textureFormat;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_DEPTH_STENCIL;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    Data.device->CreateTexture2D(&desc, 0, &Data.depthStencilTargets[index].texture);

    D3D11_DEPTH_STENCIL_VIEW_DESC dsvd = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, 0};
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvrod = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, D3D11_DSV_READ_ONLY_DEPTH};
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvros = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, D3D11_DSV_READ_ONLY_STENCIL};
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvrods = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, D3D11_DSV_READ_ONLY_DEPTH};
    if (aProperties.Stencil)
        dsvrods.Flags |= D3D11_DSV_READ_ONLY_STENCIL;

    for (unsigned int slice = 0; slice < aProperties.uiArraySize; ++slice) {
        if (aProperties.uiArraySize > 1) {
            dsvd.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
            dsvd.Texture2DArray.MipSlice = 0;
            dsvd.Texture2DArray.ArraySize = 1;
            dsvd.Texture2DArray.FirstArraySlice = slice;
            dsvrod.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
            dsvrod.Texture2DArray.MipSlice = 0;
            dsvrod.Texture2DArray.ArraySize = 1;
            dsvrod.Texture2DArray.FirstArraySlice = slice;
        }
        BSGraphics_pDevice->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvd, &Data.depthStencilTargets[index].dsView[slice]);
        BSGraphics_pDevice->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvrod, &Data.depthStencilTargets[index].dsViewReadOnlyDepth[slice]);
        if (aProperties.Stencil)
            BSGraphics_pDevice->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvros, &Data.depthStencilTargets[index].dsViewReadOnlyStencil[slice]);
        BSGraphics_pDevice->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvrods, &Data.depthStencilTargets[index].dsViewReadOnlyDepthStencil[slice]);
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC dsrvd = {sampleFormat, D3D11_SRV_DIMENSION_TEXTURE2D, {0, 1}};
    if (aProperties.uiArraySize > 1) {
        dsrvd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
        dsrvd.Texture2DArray.MostDetailedMip = 0;
        dsrvd.Texture2DArray.MipLevels = 1;
        dsrvd.Texture2DArray.FirstArraySlice = 0;
        dsrvd.Texture2DArray.ArraySize = aProperties.uiArraySize;
    } else {
        dsrvd.Texture2D.MipLevels = 1;
    }
    BSGraphics_pDevice->CreateShaderResourceView(Data.depthStencilTargets[index].texture, &dsrvd, &Data.depthStencilTargets[index].srViewDepth);
    if (aProperties.Stencil) {
        dsrvd.Format = DXGI_FORMAT_X24_TYPELESS_G8_UINT;
        BSGraphics_pDevice->CreateShaderResourceView(Data.depthStencilTargets[index].texture, &dsrvd, &Data.depthStencilTargets[index].srViewStencil);
    }
    return index;
}



}   // namespace f4m_141d15160

// @f4 0x141d154b0
// BSGraphics::Renderer::CreateCubeMapRenderTarget   bsgraphicsrenderer.cpp:3364
namespace f4m_141d154c0 {
class BSD3DResourceCreator;
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0> DAT_1461dfa00, DAT_1461dfc80;
extern volatile long DAT_1461ddc98;
extern __declspec(thread) unsigned int etMemContextS;
extern ID3D11Device* BSGraphics_pDevice;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    unsigned int previous;
};
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int;
    struct CubeMapRenderTargetProperties
    {
        unsigned int uiWidth, uiHeight;
        Format eFormat;
        unsigned int uiMultiSample;
        bool bSampleable;
        int iAlias, i360Alias, i360Group, i360TileHeight;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };


    class Renderer
    {
    public:
    protected:
        unsigned int CreateCubeMapRenderTarget(int aId, const wchar_t* apName, const CubeMapRenderTargetProperties& aProperties);
    public:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d154c0
unsigned int BSGraphics::Renderer::CreateCubeMapRenderTarget(int aId, const wchar_t* apName,
                                                           const CubeMapRenderTargetProperties& aProperties)
{
    MemoryContextScope tempMemContext25(0x25);
    unsigned int index;
    unsigned int* entry = DAT_1461dfa00.Next();
    if (entry) {
        index = *entry;
        DAT_1461dfc80.Add(entry);
    } else {
        index = InterlockedExchangeAdd(&DAT_1461ddc98, 1);
    }
    D3D11_TEXTURE2D_DESC desc;
    desc.Width = aProperties.uiWidth;
    desc.Height = aProperties.uiHeight;
    desc.MipLevels = 1;
    desc.ArraySize = 6;
    desc.Format = static_cast<DXGI_FORMAT>(aProperties.eFormat);
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = D3D11_RESOURCE_MISC_TEXTURECUBE;
    Data.device->CreateTexture2D(&desc, 0, &Data.cubeMapRenderTargets[index].texture);

    D3D11_RENDER_TARGET_VIEW_DESC descRT;
    descRT.Format = desc.Format;
    descRT.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
    descRT.Texture2DArray.MipSlice = 0;
    descRT.Texture2DArray.ArraySize = 1;
    for (int face = 0; face < 6; ++face) {
        descRT.Texture2DArray.FirstArraySlice = face;
        BSGraphics_pDevice->CreateRenderTargetView(Data.cubeMapRenderTargets[index].texture, &descRT,
                                              &Data.cubeMapRenderTargets[index].rtView[face]);
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC dsrvd = {};
    dsrvd.Format = desc.Format;
    dsrvd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBE;
    dsrvd.TextureCube.MostDetailedMip = 0;
    dsrvd.TextureCube.MipLevels = 1;
    BSGraphics_pDevice->CreateShaderResourceView(Data.cubeMapRenderTargets[index].texture, &dsrvd,
                                            &Data.cubeMapRenderTargets[index].srView);
    return index;
}
}   // namespace f4m_141d154c0

// @f4 0x141d15670
// BSGraphics::Renderer::DestroyRenderTarget   bsgraphicsrenderer.cpp:3133
namespace f4m_141d15680 {
class BSD3DResourceCreator;
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0> DAT_1461de900, DAT_1461ddf00;
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
    };


    class Renderer
    {
    public:
    protected:
        void DestroyRenderTarget(unsigned int aTarget);
    public:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

template <class T>
static void ReleaseView(T*& view)
{
    if (view) {
        view->Release();
        view = 0;
    }
}

// src: PC_PDB_2019 0x141d15680
void BSGraphics::Renderer::DestroyRenderTarget(unsigned int aTarget)
{
    ReleaseView(Data.renderTargets[aTarget].rtView);
    ReleaseView(Data.renderTargets[aTarget].srView);
    ReleaseView(Data.renderTargets[aTarget].uaView);
    ReleaseView(Data.renderTargets[aTarget].copySRView);
    ReleaseView(Data.renderTargets[aTarget].copyTexture);
    ReleaseView(Data.renderTargets[aTarget].texture);
    unsigned int* index = DAT_1461de900.Next();
    if (index) {
        *index = aTarget;
        DAT_1461ddf00.Add(index);
    }
}
}   // namespace f4m_141d15680

// @f4 0x141d15790
// BSGraphics::Renderer::DestroyDepthStencilTarget   bsgraphicsrenderer.cpp:3311
namespace f4m_141d157a0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_141d157a0;
struct Object2_141d157a0;
struct Object3_141d157a0;
struct Object4_141d157a0;
struct Object5_141d157a0;
struct Object6_141d157a0;
struct Object7_141d157a0;
struct Object8_141d157a0;
struct Object9_141d157a0;
struct Object10_141d157a0;

struct Object_141d157a0
{
    uint8_t pad0[0x1d58];
    Object9_141d157a0* m1d58; // +0x1d58
    uint8_t pad1d60[0x20];
    unsigned char m1d80; // +0x1d80
    uint8_t pad1d81[0x5f];
    Object7_141d157a0* m1de0; // +0x1de0
    Object8_141d157a0* m1de8; // +0x1de8
};

struct Object2_141d157a0
{
    Object3_141d157a0* m0; // +0x0
    uint8_t pad8[0x18];
    Object4_141d157a0* m20; // +0x20
    uint8_t pad28[0x18];
    Object5_141d157a0* m40; // +0x40
    uint8_t pad48[0x18];
    Object6_141d157a0* m60; // +0x60
};

struct Object3_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object4_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object5_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object6_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object7_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object8_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object9_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object10_141d157a0
{
    int m0; // +0x0
};

extern unsigned char DAT_1461df380[];
extern unsigned char DAT_1461df680[];
void* BSTLocklessQueue_PtrMultiProdCons_Add(void*, Object10_141d157a0*);
Object10_141d157a0* BSTLocklessQueue_PtrMultiProdCons_Next(void*);

struct Renderer
{
    void DestroyDepthStencilTarget(int aTarget);
};

// src: PC_PDB_2019 0x141d157a0
void Renderer::DestroyDepthStencilTarget(int aTarget)
{
    Object_141d157a0* sub = (Object_141d157a0*)((uint8_t*)this + (((unsigned __int64)(unsigned int)aTarget) * 0x98));
    Object2_141d157a0* cur = (Object2_141d157a0*)&sub->m1d80;
    __int64 cur2 = 4;
    do
    {
        if ((((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m0) != 0)
        {
            (((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m0)->vf2();
            ((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m0 = 0;
        }
        if ((((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m20) != 0)
        {
            (((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m20)->vf2();
            ((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m20 = 0;
        }
        if ((((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m40) != 0)
        {
            (((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m40)->vf2();
            ((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m40 = 0;
        }
        if ((((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m60) != 0)
        {
            (((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m60)->vf2();
            ((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m60 = 0;
        }
        cur = (Object2_141d157a0*)((uint8_t*)cur + 0x8);
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    if (sub->m1de0 != 0)
    {
        sub->m1de0->vf2();
        sub->m1de0 = 0;
    }
    if (sub->m1de8 != 0)
    {
        sub->m1de8->vf2();
        sub->m1de8 = 0;
    }
    if (sub->m1d58 != 0)
    {
        sub->m1d58->vf2();
        sub->m1d58 = 0;
    }
    Object10_141d157a0* result8 = (Object10_141d157a0*)BSTLocklessQueue_PtrMultiProdCons_Next(DAT_1461df680);
    if (result8 != 0)
    {
        result8->m0 = aTarget;
        BSTLocklessQueue_PtrMultiProdCons_Add(DAT_1461df380, result8);
    }
}
}   // namespace f4m_141d157a0

// @f4 0x141d158b0
// BSGraphics::Renderer::DestroyCubeMapRenderTarget   bsgraphicsrenderer.cpp:3413
namespace f4m_141d158c0 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_2(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_2(void* self, void* ptr);
extern "C" uint8_t DAT_1461dfc80[];
extern "C" uint8_t DAT_1461dfa00[];

struct Cls_141d158c0 {
    uint8_t unk00[0x2510];
    void* unk2510;
    uint8_t unk2518[0x30];
};

extern "C" void BSGraphics_Renderer_DestroyCubeMapRenderTarget(Cls_141d158c0* self, uint32_t index)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + (static_cast<uint64_t>(index) << 6);
    void* p2548 = *reinterpret_cast<void**>(base + 0x2548);
    void** vtbl = *reinterpret_cast<void***>(p2548);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(p2548);

    uint8_t* slot = base + 0x2518;
    uint64_t i = 6;
    do {
        void* p = *reinterpret_cast<void**>(slot);
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[2])(p);
        *reinterpret_cast<void**>(slot) = nullptr;
        slot += 8;
        --i;
    } while (i != 0);

    void* p2510 = *reinterpret_cast<void**>(base + 0x2510);
    if (p2510 != nullptr) {
        void** vt = *reinterpret_cast<void***>(p2510);
        reinterpret_cast<void(*)(void*)>(vt[2])(p2510);
        *reinterpret_cast<void**>(base + 0x2510) = nullptr;
    }

    void* r = BSTLocklessQueue_PtrMultiProdCons_Next_2(DAT_1461dfc80);
    if (r != nullptr) {
        *reinterpret_cast<uint32_t*>(r) = index;
        BSTLocklessQueue_PtrMultiProdCons_Add_2(DAT_1461dfa00, r);
    }
}
}   // namespace f4m_141d158c0

// @f4 0x141d15970
// BSGraphics::Renderer::SaveRenderTargetToFile   bsgraphicsrenderer.cpp:5723
namespace f4m_141d15980 {
// Windows CRITICAL_SECTION (winnt.h layout; the SDK headers are not part of this build).
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

struct Channel;

// One channel slot: the channel and its bookkeeping.
struct ChannelSlot
{
    Channel* channel;
    uint8_t slotData[0x28];
};

// Owner of the channel slots, guarded by one critical section.
struct ChannelSet
{
    uint8_t headerData[0xa68];
    ChannelSlot slots[0x2a];      // 0xa68
    uint8_t pad1288[0x2590 - 0xa68 - 0x2a * 0x30];
    _RTL_CRITICAL_SECTION lock;   // 0x2590
};

void BSGraphics_SaveD3D11TextureToFile(Channel* channel, void* data, uint32_t size, bool flag, bool immediate);

// Forwards the data to the indexed channel while holding the set's lock.
void BSGraphics_Renderer_SaveRenderTargetToFile(ChannelSet* set, uint32_t index, void* data, uint32_t size, bool flag)
{
    Channel* channel = set->slots[index].channel;
    EnterCriticalSection(&set->lock);
    BSGraphics_SaveD3D11TextureToFile(channel, data, size, flag, false);
    LeaveCriticalSection(&set->lock);
}
}   // namespace f4m_141d15980

// @f4 0x141d159f0
// BSGraphics::Renderer::SaveRenderTargetToTexture   bsgraphicsrenderer.cpp:5808
namespace f4m_141d15a00 {
class BSEventFlag;
class BSD3DResourceCreator;
namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int;
    enum Usage : int { Staging = 3 };
    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
        CRITICAL_SECTION rendererLock;
    };


    class Renderer
    {
    public:
        Texture* CreateTextureFromBuffer(unsigned int, unsigned int, char*, bool, bool, Usage, Format, bool);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;

    protected:
        Texture* SaveRenderTargetToTexture(unsigned int auiTarget, bool abForceSRGB, bool abMipMaps, Usage aeUsage);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d15a00
BSGraphics::Texture* BSGraphics::Renderer::SaveRenderTargetToTexture(unsigned int auiTarget, bool abForceSRGB,
                                                                     bool abMipMaps, Usage aeUsage)
{
    if (!Data.renderTargets[auiTarget].texture)
        return 0;

    D3D11_TEXTURE2D_DESC desc;
    Data.renderTargets[auiTarget].texture->GetDesc(&desc);
    Texture* texture = BSGraphics_gRenderer.CreateTextureFromBuffer(desc.Width, desc.Height, 0, abForceSRGB, false,
                                                            aeUsage, static_cast<Format>(desc.Format), abMipMaps);
    if (aeUsage != Staging) {
        ID3D11Resource* presource;
        texture->pSRView->GetResource(&presource);
        EnterCriticalSection(&Data.rendererLock);
        BSGraphics_pContext->CopyResource(presource, Data.renderTargets[auiTarget].texture);
        LeaveCriticalSection(&Data.rendererLock);
        presource->Release();
    } else {
        EnterCriticalSection(&Data.rendererLock);
        BSGraphics_pContext->CopyResource(texture->pTexture2D, Data.renderTargets[auiTarget].texture);
        LeaveCriticalSection(&Data.rendererLock);
    }
    return texture;
}
}   // namespace f4m_141d15a00

// @f4 0x141d15b60
// BSGraphics::Renderer::CopyRenderTargetToRenderTargetCopy   bsgraphicsrenderer.cpp:5838
namespace f4m_141d15b70 {
// Thread-local slot holding the active graphics device context.
extern __declspec(thread) struct DeviceContext* BSGraphics_pContext; // src: reasoned

struct ID3D11Resource;
struct ID3D11Texture2D;

struct ShaderResourceView
{
    void* vtable;
    // virtual slot 7: GetResource
};

struct RenderTarget
{
    ID3D11Texture2D* pTexture;   // +0x00
    char pad08[0x10];
    ShaderResourceView* pSRView; // +0x18
    char pad20[0x10];
};

struct DeviceContext
{
    void* vtable;
    // virtual slot 47: CopyResource
};

struct Renderer
{
    char pad0[0xa68];
    RenderTarget pRenderTargetsA[1]; // src: PDB 1.10.155
};

// GetResource is virtual slot 7 on the shader-resource view.
typedef void (*GetResourceFn)(ShaderResourceView*, ID3D11Resource**);
// CopyResource is virtual slot 47 on the device context.
typedef void (*CopyResourceFn)(DeviceContext*, ID3D11Resource*, ID3D11Texture2D*);

void BSGraphics_Renderer_CopyRenderTargetToRenderTargetCopy(Renderer* pRenderer, unsigned int auiTarget, unsigned int auiTargetCopy) // src: PDB 1.10.155
{
    ID3D11Resource* presource;
    ShaderResourceView* pSRView = pRenderer->pRenderTargetsA[auiTargetCopy].pSRView;
    ((GetResourceFn)((void**)pSRView->vtable)[7])(pSRView, &presource);

    DeviceContext* pContext = BSGraphics_pContext;
    ((CopyResourceFn)((void**)pContext->vtable)[47])(pContext, presource,
                                                     pRenderer->pRenderTargetsA[auiTarget].pTexture);
}
}   // namespace f4m_141d15b70

// @f4 0x141d15be0
// BSGraphics::Renderer::AliasRenderTarget   bsgraphicsrenderer.cpp:5850
namespace f4m_141d15bf0 {
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_AliasRenderTarget()
{
}
}   // namespace f4m_141d15bf0

// @f4 0x141d15bf0
// BSGraphics::Renderer::CopyRenderTargetToTexture   bsgraphicsrenderer.cpp:5864
namespace f4m_141d15c00 {
struct RenderResource;
struct RenderView;
struct RenderContext;
struct ResourceProvider;

struct ResourceProviderMethods
{
    void (*precedingMethods[7])(ResourceProvider*);
    void (*GetResource)(ResourceProvider*, RenderResource**);
};

struct ResourceProvider
{
    ResourceProviderMethods* methods;
};

struct RenderContextMethods
{
    void (*precedingMethods[46])(RenderContext*);
    void (*SetResourceRange)(RenderContext*, RenderResource*, uint32_t, uint32_t,
                             uint32_t, uint32_t, RenderView*, uint32_t, void*);
    void (*SetResource)(RenderContext*, RenderResource*, RenderView*);
};

struct RenderContext
{
    RenderContextMethods* methods;
};

struct RenderSlot
{
    RenderView* view;
    void* resource;
    void* state;
    uint32_t width;
    uint32_t height;
    uint32_t format;
    uint32_t flags;
    void* owner;
};

struct RenderBindings
{
    uint8_t bindingState[0xa68];
    RenderSlot slots[1];
};

extern __declspec(thread) RenderContext* BSGraphics_pContext;

void BSGraphics_Renderer_CopyRenderTargetToTexture(RenderBindings* bindings, uint32_t slot, ResourceProvider* const* provider, bool immediate)
{
    RenderResource* resource;
    ResourceProvider* source = *provider;
    source->methods->GetResource(source, &resource);
    if (immediate)
    {
        RenderContext* context = BSGraphics_pContext;
        context->methods->SetResource(context, resource, bindings->slots[slot].view);
    }
    else
    {
        RenderContext* context = BSGraphics_pContext;
        context->methods->SetResourceRange(context, resource, 0, 0, 0, 0, bindings->slots[slot].view, 0, 0);
    }
}
}   // namespace f4m_141d15c00

// @f4 0x141d15cd0
// BSGraphics::Renderer::CopyRenderTargetToClipboard   bsgraphicsrenderer.cpp:5782
namespace f4m_141d15ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x2590];
    unsigned char m2590; // +0x2590
};

extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char*, unsigned int, int, int, int, int, __int64);
extern "C" __declspec(dllimport) void* __stdcall DeleteFileA(const char*);
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* BSGraphics_SaveD3D11TextureToFile(void*, const char*, int, unsigned char, unsigned char);
void* BSGraphics_DebugPrintLastComError();
unsigned char BSGraphics_CopyBitmapToClipboard(void*, int);
extern "C" __declspec(dllimport) int __stdcall GetFileSize(void*, int);
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void*, int, int);
extern "C" __declspec(dllimport) void* __stdcall HeapFree(void*, int, void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void*, void*, int, void*, __int64);

void BSGraphics_Renderer_CopyRenderTargetToClipboard(Object* apArg1, int apArg2)
{
    int tmp;
    void* value = ((void**)apArg1)[(((unsigned __int64)(unsigned int)apArg2) * 3) + (((unsigned __int64)(unsigned int)apArg2) * 3) + 333];
    EnterCriticalSection(&apArg1->m2590);
    BSGraphics_SaveD3D11TextureToFile(value, "clip.bmp", 0, 1, 0);
    LeaveCriticalSection(&apArg1->m2590);
    void* result4 = CreateFileA("clip.bmp", 0x80000000, 0, 0, 3, 0x80, 0);
    int result5 = GetFileSize(result4, 0);
    void* result6 = GetProcessHeap();
    void* result7 = HeapAlloc(result6, 0, result5);
    int result8 = ReadFile(result4, result7, result5, &tmp, 0);
    if (result8 != 0)
    {
        CloseHandle(result4);
    }
    unsigned char result10 = BSGraphics_CopyBitmapToClipboard(result7, result5);
    if (result10 == 0)
    {
        BSGraphics_DebugPrintLastComError();
    }
    void* result12 = GetProcessHeap();
    HeapFree(result12, 0, result7);
    DeleteFileA("clip.bmp");
}
}   // namespace f4m_141d15ce0

// @f4 0x141d15df0
// BSGraphics::Renderer::GenerateMipsForRenderTarget   bsgraphicsrenderer.cpp:5929
namespace f4m_141d15e00 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern __declspec(thread) uint32_t BSGraphics_pContext;

void BSGraphics_Renderer_GenerateMipsForRenderTarget(int64_t argument1,uint64_t argument2)
{
  int64_t *value1;

  value1 = *(int64_t **)
            &BSGraphics_pContext;
                     ((Callback2V)(*(uint64_t *)(*value1 + 0x1b0)))((uint64_t)(value1), (uint64_t)(*(uint64_t *)(argument1 + ((argument2 & 0xffffffff) + 0x38) * 0x30)));
  return;
}
}   // namespace f4m_141d15e00

// @f4 0x141d15e40
// BSGraphics::ShutdownOcclusionQueries   bsgraphicsrenderer.cpp:8215
namespace f4m_141d15e50 {
extern "C" uint8_t BSGraphics_OcclusionQueryA[];

extern "C" void BSGraphics_ShutdownOcclusionQueries()
{
    uint8_t* entry = BSGraphics_OcclusionQueryA;
    uint64_t count = 0x100;
    do {
        void* obj = *reinterpret_cast<void**>(entry);
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[2])(obj);
        }
        entry += 0x10;
    } while (--count);
}
}   // namespace f4m_141d15e50

// @f4 0x141d15e80
// BSGraphics::CreateInputLayout   bsgraphicsrenderer.cpp:8351
namespace f4m_141d15e90 {
struct ID3D11InputLayout;
struct ID3D11Device;

enum DXGI_FORMAT {
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R16G16B16A16_FLOAT = 10,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R16G16_FLOAT = 34,
    DXGI_FORMAT_R32_FLOAT = 41
};

enum D3D11_INPUT_CLASSIFICATION {
    D3D11_INPUT_PER_VERTEX_DATA,
    D3D11_INPUT_PER_INSTANCE_DATA
};

struct D3D11_INPUT_ELEMENT_DESC {
    const char* SemanticName;
    unsigned int SemanticIndex;
    DXGI_FORMAT Format;
    unsigned int InputSlot;
    unsigned int AlignedByteOffset;
    D3D11_INPUT_CLASSIFICATION InputSlotClass;
    unsigned int InstanceDataStepRate;
};

struct DeviceMethods {
    void* earlierMethods[11];
    long (*CreateInputLayout)(ID3D11Device*, const D3D11_INPUT_ELEMENT_DESC*, unsigned int,
        const void*, unsigned __int64, ID3D11InputLayout**);
};

struct ID3D11Device {
    const DeviceMethods* methods;
};

typedef unsigned __int64 VertexDescriptor;

struct VertexShaderRecord {
    unsigned char header[0x10];
    unsigned int bytecodeLength;
    unsigned char shaderData[0x74];
    unsigned char bytecode[1];
};

struct PipelineState {
    unsigned char state[0x688];
    VertexShaderRecord* vertexShader;
};

struct RenderContext {
    unsigned char contextData[0x1b70];
    PipelineState pipeline;
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;
extern ID3D11Device* BSGraphics_pDevice;

ID3D11InputLayout* BSGraphics_CreateInputLayout(VertexDescriptor descriptor)
{
    D3D11_INPUT_ELEMENT_DESC elements[16];

    const VertexDescriptor positionMask = (1ULL << 44) | (1ULL << 54);
    D3D11_INPUT_ELEMENT_DESC& position = elements[0];
    position.SemanticName = "POSITION";
    position.SemanticIndex = 0;
    const VertexDescriptor positionFlags = descriptor & positionMask;
    const unsigned int fullPosition = positionFlags == positionMask || positionFlags == 0;
    position.Format = fullPosition ? DXGI_FORMAT_R32G32B32A32_FLOAT : DXGI_FORMAT_R16G16B16A16_FLOAT;
    position.InputSlot = (descriptor & (1ULL << 44)) ? 0 : 1;
    position.AlignedByteOffset = 0;
    position.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
    position.InstanceDataStepRate = 0;
    unsigned int count = 1;

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 45))
            slot = 0;
        else if (descriptor & (1ULL << 55))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 6) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R16G16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 46))
            slot = 0;
        else if (descriptor & (1ULL << 56))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 10) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 1;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 47))
            slot = 0;
        else if (descriptor & (1ULL << 57))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 14) & 0x3c;
        elements[count].SemanticName = "NORMAL";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 48))
            slot = 0;
        else if (descriptor & (1ULL << 58))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 18) & 0x3c;
        elements[count].SemanticName = "BINORMAL";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 49))
            slot = 0;
        else if (descriptor & (1ULL << 59))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 22) & 0x3c;
        elements[count].SemanticName = "COLOR";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 50))
            slot = 0;
        else if (descriptor & (1ULL << 60))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 26) & 0x3c;
        elements[count].SemanticName = "BLENDWEIGHT";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
        elements[count].SemanticName = "BLENDINDICES";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 8;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 51))
            slot = 0;
        else if (descriptor & (1ULL << 61))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 30) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 3;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 52))
            slot = 0;
        else if (descriptor & (1ULL << 62))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 34) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 2;
        elements[count].Format = DXGI_FORMAT_R32_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 53))
            slot = 0;
        else if (descriptor & (1ULL << 63))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 38) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 4;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 5;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 8;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 6;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 16;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 7;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 24;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
    } while (false);

    PipelineState* pipeline = BSGraphics_pCurContext ? &BSGraphics_pCurContext->pipeline : &BSGraphics_pDefaultContext->pipeline;
    VertexShaderRecord* shader = pipeline->vertexShader;
    ID3D11InputLayout* layout;
    BSGraphics_pDevice->methods->CreateInputLayout(BSGraphics_pDevice, elements, count, shader->bytecode, shader->bytecodeLength, &layout);
    return layout;
}
}   // namespace f4m_141d15e90

// @f4 0x141d17bd0
// BSGraphics::CreateSwapChainRenderTarget   bsgraphicsrenderer.cpp:1686
namespace f4m_141d17be0 {
class BSD3DResourceCreator;
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int { RGBA8 = DXGI_FORMAT_R8G8B8A8_UNORM };
    struct RenderTargetProperties
    {
        unsigned int uiWidth, uiHeight;
        Format eFormat;
        unsigned int uiMultiSample;
        bool bCopyable, bSupportUnorderedAccess, bAllowMipGeneration, bForceLinear;
        int iMipLevel;
        unsigned int uiTextureTarget;
        bool bEnableFastClear;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };



    class RenderTargetManager
    {
    public:
        void SetFrameBufferProperties(const RenderTargetProperties&);
    };
    void CreateSwapChainRenderTarget(unsigned int auiIndex);
}
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::RendererData* BSGraphics_pData;
extern ID3D11Device* BSGraphics_pDevice;
extern const IID GUID_6f15aaf2_d208_4e89_9ab4_489535d34f9c; // IID_ID3D11Texture2D
extern unsigned int DAT_146541f68, DAT_146541f6c, DAT_146541f70, DAT_146541f74;

// src: PC_PDB_2019 0x141d17be0
void BSGraphics::CreateSwapChainRenderTarget(unsigned int auiIndex)
{
    ID3D11Texture2D* ptex;
    BSGraphics_pData->renderWindow[auiIndex].swapChain->GetBuffer(0, GUID_6f15aaf2_d208_4e89_9ab4_489535d34f9c, reinterpret_cast<void**>(&ptex));
    BSGraphics_pDevice->CreateRenderTargetView(ptex, 0, &BSGraphics_pData->renderWindow[auiIndex].swapChainRenderTarget.rtView);
    BSGraphics_pDevice->CreateShaderResourceView(ptex, 0, &BSGraphics_pData->renderWindow[auiIndex].swapChainRenderTarget.srView);
    BSGraphics_pDevice->CreateUnorderedAccessView(ptex, 0, &BSGraphics_pData->renderWindow[auiIndex].swapChainRenderTarget.uaView);
    D3D11_TEXTURE2D_DESC desc;
    ptex->GetDesc(&desc);
    if (auiIndex < 2) {
        DAT_146541f68 = desc.Width;
        DAT_146541f6c = desc.Height;
        DAT_146541f70 = desc.Width;
        DAT_146541f74 = desc.Height;
    } else {
        DAT_146541f68 = desc.Width > DAT_146541f68 ? desc.Width : DAT_146541f68;
        DAT_146541f6c = desc.Height > DAT_146541f6c ? desc.Height : DAT_146541f6c;
    }
    RenderTargetProperties props;
    props.uiHeight = desc.Height;
    props.uiWidth = desc.Width;
    props.bCopyable = false;
    props.bSupportUnorderedAccess = true;
    props.eFormat = RGBA8;
    props.uiMultiSample = 0;
    BSGraphics_gRenderTargetManager.SetFrameBufferProperties(props);
    BSGraphics_pData->renderWindow[auiIndex].swapChainRenderTarget.copyTexture = 0;
    ptex->Release();
}
}   // namespace f4m_141d17be0

// @f4 0x141d200f0
// BSTLocklessQueue::PtrMultiProdCons<unsigned int,4,0>::Next   bstlocklessqueue.h:289
namespace f4m_141d20100 {
namespace BSTLocklessQueue
{

template <class T, unsigned int SIZE, unsigned int FLAGS>
class PtrMultiProdCons
{
public:
	unsigned int* Next();

private:
	T* QueueA[4];
	unsigned char pad80[0x80 - 0x20];
	volatile long uiQueueStart;
	unsigned char pad180[0x80 - 4];
	volatile long uiQueueFetched;
	unsigned char pad280[0x80 - 4];
	volatile long uiQueueEnd;
	unsigned char pad380[0x80 - 4];
	volatile long uiQueueAlloced;
};

}

// src: PC_PDB_2019 0x141d20100
unsigned int* BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0>::Next()
{
	unsigned int* result;
	unsigned int start = (unsigned int)uiQueueStart;
	unsigned int end = (unsigned int)uiQueueEnd;

	for (;;)
	{
		if (start == end)
			return 0;

		if (_InterlockedCompareExchange(&uiQueueStart, (long)start + 1, (long)start) == (long)start)
			break;

		start = (unsigned int)uiQueueStart;
		end = (unsigned int)uiQueueEnd;
	}

	result = QueueA[start & 3];
	QueueA[start & 3] = 0;

	unsigned int fetched = (unsigned int)uiQueueFetched;
	while (QueueA[(unsigned int)uiQueueFetched & 3] == 0)
	{
		unsigned int current = (unsigned int)uiQueueFetched;
		if (current == (unsigned int)uiQueueStart)
			break;

		if (_InterlockedCompareExchange(&uiQueueFetched, (long)fetched + 1, (long)fetched) != (long)fetched)
			break;

		fetched = (unsigned int)uiQueueFetched;
	}

	return result;
}
}   // namespace f4m_141d20100
