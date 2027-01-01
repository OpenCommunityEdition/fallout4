#include "f4_common.h"
#include <d3d11.h>
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x141d0c150
// BSGraphics::Renderer::DrawTriShape   bsgraphicsrenderer.cpp:3715
namespace f4m_141d0c160 {
namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* buffer;

        unsigned int GetByteOffset() const
        {
            return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
        }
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

    class ShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    class Context
    {
    public:
        ShadowState& GetShadowState()
        {
            return *reinterpret_cast<ShadowState*>(reinterpret_cast<char*>(this) + 0x1B70);
        }
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawTriShape(TriShape*, unsigned int, unsigned int, IndexBuffer*);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0c160
void BSGraphics::Renderer::DrawTriShape(TriShape* apTriShape, unsigned int auiStartIndex,
                                        unsigned int auiNumTriangles, IndexBuffer* apAlternateIndexBuffer)
{
    ShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->GetShadowState() : BSGraphics_pDefaultContext->GetShadowState();
    const unsigned __int64 vertexDesc = apTriShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST &&
        state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
    SetDirtyStates(false, false);

    IndexBuffer* indices = apAlternateIndexBuffer ? apAlternateIndexBuffer : apTriShape->pIB;
    WaitBufferUntilReady(indices, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(indices->buffer, DXGI_FORMAT_R16_UINT, indices->GetByteOffset());

    unsigned int uistride = static_cast<unsigned int>((apTriShape->uiVertexDesc << 2) & 0x3C);
    unsigned int uioffset = apTriShape->pVB->GetByteOffset();
    WaitBufferUntilReady(apTriShape->pVB, BSGraphics_pContext);
    BSGraphics_pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->buffer, &uistride, &uioffset);
    BSGraphics_pContext->DrawIndexed(auiNumTriangles * 3, auiStartIndex, 0);
}
}   // namespace f4m_141d0c160

// @f4 0x141d0c290
// BSGraphics::Renderer::DrawTriShapeLargeIndices   bsgraphicsrenderer.cpp:3620
namespace f4m_141d0c2a0 {
namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* buffer;

        unsigned int GetByteOffset() const
        {
            return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
        }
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

    class ShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    class Context
    {
    public:
        ShadowState& GetShadowState()
        {
            return *reinterpret_cast<ShadowState*>(reinterpret_cast<char*>(this) + 0x1B70);
        }
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawTriShapeLargeIndices(TriShape*, unsigned int, unsigned int);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0c2a0
void BSGraphics::Renderer::DrawTriShapeLargeIndices(TriShape* apTriShape, unsigned int auiStartIndex,
                                        unsigned int auiNumTriangles)
{
    ShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->GetShadowState() : BSGraphics_pDefaultContext->GetShadowState();
    const unsigned __int64 vertexDesc = apTriShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST &&
        state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apTriShape->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(apTriShape->pIB->buffer, DXGI_FORMAT_R32_UINT, apTriShape->pIB->GetByteOffset());

    unsigned int uistride = static_cast<unsigned int>((apTriShape->uiVertexDesc << 2) & 0x3C);
    unsigned int uioffset = apTriShape->pVB->GetByteOffset();
    WaitBufferUntilReady(apTriShape->pVB, BSGraphics_pContext);
    BSGraphics_pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->buffer, &uistride, &uioffset);
    BSGraphics_pContext->DrawIndexed(auiNumTriangles * 3, auiStartIndex, 0);
}
}   // namespace f4m_141d0c2a0

// @f4 0x141d0c3c0
// BSGraphics::Renderer::DrawInstancedTriShape   bsgraphicsrenderer.cpp:3662
namespace f4m_141d0c3d0 {
namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* buffer;

        unsigned int GetByteOffset() const
        {
            return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
        }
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

    class ShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    class Context
    {
    public:
        ShadowState& GetShadowState()
        {
            return *reinterpret_cast<ShadowState*>(reinterpret_cast<char*>(this) + 0x1B70);
        }
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawInstancedTriShape(TriShape*, unsigned int, unsigned int, unsigned int, unsigned __int64, VertexBuffer*);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0c3d0
void BSGraphics::Renderer::DrawInstancedTriShape(TriShape* apTriShape, unsigned int auiStartIndex,
                                        unsigned int auiNumTrianglesPerInstance, unsigned int auiNumInstances,
                                               unsigned __int64 uiVertexDesc, VertexBuffer* apInstanceVB)
{
    ShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->GetShadowState() : BSGraphics_pDefaultContext->GetShadowState();

    if (state.VertexDesc() != uiVertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = uiVertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apTriShape->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(apTriShape->pIB->buffer, DXGI_FORMAT_R16_UINT, apTriShape->pIB->GetByteOffset());

    if (apInstanceVB) {
        unsigned int uistride[2] = {
            static_cast<unsigned int>((uiVertexDesc << 2) & 0x3C),
            static_cast<unsigned int>((uiVertexDesc >> 2) & 0x3C)
        };
        unsigned int uioffset[2] = {apTriShape->pVB->GetByteOffset(), apInstanceVB->GetByteOffset()};
        WaitBufferUntilReady(apTriShape->pVB, BSGraphics_pContext);
        WaitBufferUntilReady(apInstanceVB, BSGraphics_pContext);
        ID3D11Buffer* pbuffers[2] = {apTriShape->pVB->buffer, apInstanceVB->buffer};
        BSGraphics_pContext->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffset);
    } else {
        unsigned int uistride = static_cast<unsigned int>((apTriShape->uiVertexDesc << 2) & 0x3C);
        unsigned int uioffset = apTriShape->pVB->GetByteOffset();
        WaitBufferUntilReady(apTriShape->pVB, BSGraphics_pContext);
        BSGraphics_pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->buffer, &uistride, &uioffset);
    }
    BSGraphics_pContext->DrawIndexedInstanced(auiNumTrianglesPerInstance * 3, auiNumInstances, auiStartIndex, 0, 0);
}
}   // namespace f4m_141d0c3d0

// @f4 0x141d0c5b0
// BSGraphics::Renderer::IncRef   bsgraphicsrenderer.cpp:3996
namespace f4m_141d0c5c0 {
// Object whose reference count is bumped; only the count field is known.
struct RefCountTarget_141d0c5c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    volatile long refCount; // 0x18
};

// src: reasoned name -- atomically increments the second argument's reference count
void BSGraphics_Renderer_IncRef(void* context, RefCountTarget_141d0c5c0* target)
{
    _InterlockedIncrement(&target->refCount);
}
}   // namespace f4m_141d0c5c0

// @f4 0x141d0c5c0
// BSGraphics::Renderer::DecRef   bsgraphicsrenderer.cpp:4062
namespace f4m_141d0c5d0 {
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

extern unsigned __int64 DAT_1461e2f40;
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
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(DAT_1461e2f40, apArg1);
	}
}
}   // namespace f4m_141d0c5d0

// @f4 0x141d0c630
// BSGraphics::Renderer::CreateDynamicTriShape   bsgraphicsrenderer.cpp:3759
namespace f4m_141d0c640 {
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

extern BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator,
                                                   BSNonReentrantSpinLock>* DAT_1461e2f90;
extern __declspec(thread) unsigned char BSD3DResourceCreator_bCreateBypassHeap;

namespace BSGraphics
{
    class TriShape
    {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}

        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class DynamicTriShape : public TriShape
    {
    public:
        DynamicTriShape() : uiDynamicBufferSize(0) {}
        unsigned int uiDynamicBufferSize;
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
        DynamicTriShape* CreateDynamicTriShape(void*, unsigned int, unsigned __int64, unsigned int, unsigned short*, unsigned int);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d0c640
BSGraphics::DynamicTriShape* BSGraphics::Renderer::CreateDynamicTriShape(void* apStaticData, unsigned int auiStaticDataSize,
                                                          unsigned __int64 auiVertexDesc,
                                                          unsigned int auiVertexCount, unsigned short* apIndices, unsigned int auiIndexCount)
{
    const unsigned int stride = static_cast<unsigned int>((auiVertexDesc << 2) & 0x3C);
    DynamicTriShape* shape = new (DAT_1461e2f90->Allocate()) DynamicTriShape;
    shape->pVB = CreateVertexBuffer(auiStaticDataSize, apStaticData, stride, auiVertexDesc);

    BSD3DResourceCreator::BufferCreationRequest request;
    request.bufferType = 1;
    request.byteSize = auiIndexCount * sizeof(*apIndices);
    request.creationFlags = BSD3DResourceCreator_bCreateBypassHeap;
    shape->pIB = reinterpret_cast<IndexBuffer*>(Data.resourceCreator->AddBufferToCreate(request, apIndices));
    shape->uiVertexDesc = auiVertexDesc;
    shape->uiRefCount = 1;
    shape->uiDynamicBufferSize = static_cast<unsigned int>((auiVertexDesc >> 2) & 0x3C) * auiVertexCount;
    return shape;
}
}   // namespace f4m_141d0c640

// @f4 0x141d0c730
// BSGraphics::Renderer::CreateDynamicTriShape   bsgraphicsrenderer.cpp:3771
namespace f4m_141d0c740 {
inline void* operator new(size_t, void* where) { return where; }

struct Pool {
    uint8_t unk00[0x10];
    void* allocator;
};

struct Allocator;
extern Allocator* DAT_1461e2f90;
void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(Allocator* allocator);

struct CacheNode {
    CacheNode() : key(0), value(0), owner(0), refs(0), cost(0) {}

    void* key;
    void* value;
    void* owner;
    uint32_t refs;
    uint32_t unk1c;
    uint32_t cost;
};

struct Cache {
    CacheNode* BSGraphics_Renderer_CreateDynamicTriShape(void* key, uint32_t scale);
    Pool* BSGraphics_Renderer_GetParticlesDynamicTriShape();
    void* BSGraphics_Renderer_CreateVertexBuffer(uint32_t* status, void* a, void* b, void* key);
};

// Creates a cache node for key.
CacheNode* Cache::BSGraphics_Renderer_CreateDynamicTriShape(void* key, uint32_t scale) {
    Pool* pool = BSGraphics_Renderer_GetParticlesDynamicTriShape();
    CacheNode* node = new (BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(DAT_1461e2f90)) CacheNode();
    uint32_t status = 0;
    node->value = BSGraphics_Renderer_CreateVertexBuffer(&status, 0, 0, key);
    node->owner = pool->allocator;
    node->key = key;
    node->refs = 1;
    node->cost = ((reinterpret_cast<uintptr_t>(key) >> 2) & 0x3c) * scale;
    return node;
}
}   // namespace f4m_141d0c740

// @f4 0x141d0c7e0
// BSGraphics::Renderer::GetParticlesDynamicTriShape   bsgraphicsrenderer.cpp:3808
namespace f4m_141d0c7f0 {
// src: PC_PDB_2019 0x141d0c7f0

namespace BSGraphics {

// A dynamic vertex or index buffer: the resource data the renderer owns plus the description it was created from.
class Buffer
{
public:
    void SetData(void* pData)
    {
        uiOffset = 0xFFFFFFFF;
        this->pData = pData;
    }

    void*    pData;          // +0x00  the copy in system memory
    void*    pUnknown08;     // +0x08
    void*    pUnknown10;     // +0x10
    void*    pUnknown18;     // +0x18
    void*    pUnknown20;     // +0x20
    void*    pUnknown28;     // +0x28
    unsigned int uiFlags;    // +0x30  0xFFFFFFFF while the buffer has no resource
    unsigned int uiSize;     // +0x34
    unsigned int uiOffset;   // +0x38  0xFFFFFFFF while the buffer is unbound
    unsigned int uiUnknown3c;// +0x3c
    unsigned int uiCount;    // +0x40
    unsigned int uiUnknown44;// +0x44
    unsigned int uiUnknown48;// +0x48
    unsigned short usUnknown4c; // +0x4c
    unsigned char  ucUnknown4e; // +0x4e
};

// A triangle list kept in the renderer's dynamic buffers.
class DynamicTriShape
{
public:
    unsigned long long uiVertexDesc;        // +0x00  the vertex description the shape needs
    Buffer*            pVertexBuffer;       // +0x08
    Buffer*            pIndexBuffer;        // +0x10
    unsigned int       uiBufferIndex;       // +0x18  0xFFFFFFFF while the shape has no buffer
    unsigned int       uiUnknown1c;         // +0x1c
    unsigned int       uiDynamicBufferSize; // +0x20
    unsigned int       uiUnknown24;         // +0x24
};

class Renderer
{
public:
    DynamicTriShape* GetParticlesDynamicTriShape();
};

}  // namespace BSGraphics

// The renderer's thread-local state: the particle geometry the renderer keeps bound.
struct RENDERER_STATE
{
    unsigned char aucUnknown[0x2e38];   // +0x0000
    void*         pParticleIndexBuffer; // +0x2e38
    void*         pParticleVertexBuffer;// +0x2e40
};

// The particle geometry. The getter fills them in on first use; the mask records which of them are ready.
extern __declspec(align(16)) BSGraphics::Buffer vb_f;   // vb
extern __declspec(align(16)) BSGraphics::Buffer ib_f;   // ib
extern BSGraphics::DynamicTriShape  trishape_f;   // trishape
extern unsigned int                 DAT_146505760;   // initialised mask (bit 0 vb, bit 1 ib, bit 2 trishape)
extern __declspec(thread) RENDERER_STATE* BSGraphics_pCurContext;

BSGraphics::DynamicTriShape* BSGraphics::Renderer::GetParticlesDynamicTriShape()
{
    unsigned int uiMask = DAT_146505760;

    if (!(uiMask & 1))
    {
        vb_f.uiFlags = 0xFFFFFFFF;
        vb_f.pData = 0;
        vb_f.pUnknown08 = 0;
        vb_f.pUnknown10 = 0;
        vb_f.pUnknown18 = 0;
        vb_f.pUnknown20 = 0;
        vb_f.pUnknown28 = 0;
        vb_f.uiSize = 0;
        vb_f.uiOffset = 0;
        vb_f.uiUnknown3c = 0;
        vb_f.uiCount = 0;
        uiMask |= 1;
        DAT_146505760 = uiMask;
        vb_f.uiUnknown44 = 0;
        vb_f.uiUnknown48 = 0;
        vb_f.usUnknown4c = 0;
        vb_f.ucUnknown4e = 0;
    }

    if (!(uiMask & 2))
    {
        ib_f.uiFlags = 0xFFFFFFFF;
        ib_f.pData = 0;
        ib_f.pUnknown08 = 0;
        ib_f.pUnknown10 = 0;
        ib_f.pUnknown18 = 0;
        ib_f.pUnknown20 = 0;
        ib_f.pUnknown28 = 0;
        ib_f.uiSize = 0;
        ib_f.uiOffset = 0;
        ib_f.uiUnknown3c = 0;
        ib_f.uiCount = 0;
        uiMask |= 2;
        DAT_146505760 = uiMask;
        ib_f.uiUnknown44 = 0;
        ib_f.uiUnknown48 = 0;
        ib_f.usUnknown4c = 0;
        ib_f.ucUnknown4e = 0;
    }

    RENDERER_STATE* pState = BSGraphics_pCurContext;

    vb_f.SetData(pState->pParticleVertexBuffer);
    ib_f.SetData(pState->pParticleIndexBuffer);

    if (!(uiMask & 4))
    {
        trishape_f.uiBufferIndex = 0xFFFFFFFF;
        trishape_f.uiVertexDesc = 0x4840203002000041ULL;
        uiMask |= 4;
        DAT_146505760 = uiMask;
        trishape_f.pVertexBuffer = &vb_f;
        trishape_f.uiDynamicBufferSize = 1;
        trishape_f.pIndexBuffer = &ib_f;
    }

    return &trishape_f;
}
}   // namespace f4m_141d0c7f0

// @f4 0x141d0c950
// BSGraphics::Renderer::MapDynamicTriShapeDynamicData   bsgraphicsrenderer.cpp:3831
namespace f4m_141d0c960 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);

extern uint32_t BSGraphics_FrameIndex;

struct ID3D11DeviceContext {
public:
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual uint32_t Map(void* resource, uint32_t subresource, uint32_t mapType, uint32_t flags, void* mapped) = 0;
};

class BufferWrapper {
public:
    void* buffer;           // 0x00
    char pad0[0x1c];
    void** waitHandle;      // 0x28
    char pad1[0x14];
    uint32_t waitCount;     // 0x44
};

class BSDynamicTriShape {
public:
    char pad0[0x190];
    BufferWrapper* dynamicData;   // 0x190
    uint32_t uiOffset;            // 0x198
};

namespace BSGraphics {

class DynamicTriShapeDrawData {
public:
    void* pBuffer;          // 0x00
    uint32_t Offset;        // 0x08
};

class DynamicTriShape {
public:
    char pad0[0x20];
    uint32_t uiDynamicBufferSize;   // 0x20
};

class RendererData {
public:
    char pad0[0x2d90];
    void* buffers[8];       // 0x2d90
};

void* AllocateAndMapDynamicVertexBuffer(ID3D11DeviceContext* context, uint32_t size, uint32_t& offset, uint32_t& bufferIndex);

class Renderer {
public:
    // src: PC_PDB_2019 0x141d0c960
    void* MapDynamicTriShapeDynamicData(BSDynamicTriShape* apDynTriShape, DynamicTriShape* apTriShape, DynamicTriShapeDrawData& arDrawData, uint32_t auiSize);
};

} // namespace BSGraphics

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) BSGraphics::RendererData* BSGraphics_pCurContext;

struct MappedSubresource {
    void* pData;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

// src: PC_PDB_2019 0x141d0c960
void* BSGraphics::Renderer::MapDynamicTriShapeDynamicData(BSDynamicTriShape* apDynTriShape, DynamicTriShape* apTriShape, DynamicTriShapeDrawData& arDrawData, uint32_t auiSize)
{
    if (apDynTriShape) {
        if (apDynTriShape->dynamicData && apDynTriShape->dynamicData->waitCount > 0)
            WaitForSingleObjectEx(*apDynTriShape->dynamicData->waitHandle, 0xFFFFFFFFu, 0);

        arDrawData.pBuffer = apDynTriShape->dynamicData->buffer;
        arDrawData.Offset = apDynTriShape->uiOffset * BSGraphics_FrameIndex;

        MappedSubresource mapped;
        BSGraphics_pContext->Map(arDrawData.pBuffer, 0, 5, 0, &mapped);
        return (char*)mapped.pData + arDrawData.Offset;
    }

    uint32_t size = auiSize;
    if (size == 0 && apTriShape)
        size = apTriShape->uiDynamicBufferSize;

    uint32_t bufferIndex = 0;
    void* mapped = AllocateAndMapDynamicVertexBuffer(BSGraphics_pContext, size, arDrawData.Offset, bufferIndex);
    arDrawData.pBuffer = BSGraphics_pCurContext->buffers[bufferIndex];
    return mapped;
}
}   // namespace f4m_141d0c960

// @f4 0x141d0ca70
// BSGraphics::Renderer::UnmapDynamicTriShapeDynamicData   bsgraphicsrenderer.cpp:3869
namespace f4m_141d0ca80 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern __declspec(thread) uint32_t BSGraphics_pContext;

void BSGraphics_Renderer_UnmapDynamicTriShapeDynamicData(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  int64_t *value1;

  value1 = *(int64_t **)
            &BSGraphics_pContext;
                     ((Callback3V)(*(uint64_t *)(*value1 + 0x78)))((uint64_t)(value1), (uint64_t)(*argument3), (uint64_t)(0));
  return;
}
}   // namespace f4m_141d0ca80

// @f4 0x141d0cab0
// BSGraphics::Renderer::DrawDynamicTriShape   bsgraphicsrenderer.cpp:3884
namespace f4m_141d0cac0 {
struct D3DBuffer;
struct Context;
struct ContextMethods {
  void *deviceMethods[12];
  void (*DrawIndexed)(Context *, unsigned, unsigned, int);
  void *more1[5];
  void (*IASetVertexBuffers)(Context *, unsigned, unsigned, D3DBuffer **,
                             unsigned *, unsigned *);
  void (*IASetIndexBuffer)(Context *, D3DBuffer *, unsigned, unsigned);
};
struct Context {
  ContextMethods *methods;
};
struct GPUBuffer {
  D3DBuffer *buffer;
  char data[0x40];
  unsigned offset;
};
struct DrawState {
  unsigned dirtyFlags;
  char pad0[0x67c];
  unsigned long long vertexDesc;
  char pad1[0x20];
  unsigned topology;
};
struct RenderState {
  char deviceData[0x1b70];
  DrawState draw;
};
struct DynamicTriShape {
  unsigned long long vertexDesc;
  GPUBuffer *vertexBuffer;
  GPUBuffer *indexBuffer;
};
struct DynamicTriShapeDrawData {
  D3DBuffer *buffer;
  unsigned offset;
};
extern __declspec(thread) Context *BSGraphics_pContext;
extern __declspec(thread) RenderState *BSGraphics_pCurContext;
extern RenderState *BSGraphics_pDefaultContext;
extern void BSGraphics_SetDirtyStates(bool abFlush, bool abIsComputeShader);

namespace BSGraphics {
struct Renderer {
  void DrawDynamicTriShape(DynamicTriShape *apTriShape,
                           DynamicTriShapeDrawData &arDrawData,
                           unsigned auiStartIndex, unsigned auiNumTriangles,
                           GPUBuffer *apAlternateIndexBuffer);
};
// src: PC_PDB_2019 0x141d0cac0
void Renderer::DrawDynamicTriShape(DynamicTriShape *apTriShape,
                                   DynamicTriShapeDrawData &arDrawData,
                                   unsigned auiStartIndex,
                                   unsigned auiNumTriangles,
                                   GPUBuffer *apAlternateIndexBuffer) {
  DrawState &state =
      BSGraphics_pCurContext ? BSGraphics_pCurContext->draw : BSGraphics_pDefaultContext->draw;
  unsigned long long desc = apTriShape->vertexDesc;
  if (state.vertexDesc != desc) {
    state.dirtyFlags |= 0x20;
    state.vertexDesc = desc;
  }
  if (state.topology != 4) {
    state.dirtyFlags |= 0x40;
    state.topology = 4;
  }
  BSGraphics_SetDirtyStates(false, false);
  GPUBuffer *ib = apAlternateIndexBuffer ? apAlternateIndexBuffer
                                         : apTriShape->indexBuffer;
  BSGraphics_pContext->methods->IASetIndexBuffer(BSGraphics_pContext, ib->buffer, 0x39,
                                           ib->offset);
  unsigned uioffset[2];
  unsigned uistride[2];
  D3DBuffer *pbuffers[2];
  uistride[0] = (unsigned)(apTriShape->vertexDesc << 2) & 0x3c;
  uistride[1] = (unsigned)(apTriShape->vertexDesc >> 2) & 0x3c;
  uioffset[0] = apTriShape->vertexBuffer->offset;
  uioffset[1] = arDrawData.offset;
  pbuffers[0] = apTriShape->vertexBuffer->buffer;
  pbuffers[1] = arDrawData.buffer;
  BSGraphics_pContext->methods->IASetVertexBuffers(BSGraphics_pContext, 0, 2, pbuffers,
                                             uistride, uioffset);
  BSGraphics_pContext->methods->DrawIndexed(BSGraphics_pContext, auiNumTriangles * 3,
                                      auiStartIndex, 0);
}
}
}   // namespace f4m_141d0cac0

// @f4 0x141d0cc00
// BSGraphics::Renderer::DrawParticleShaderTriShape   bsgraphicsrenderer.cpp:3913
namespace f4m_141d0cc10 {
struct ID3D11InputLayout;
struct ID3D11Device;

enum DXGI_FORMAT {
  DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
  DXGI_FORMAT_R32G32B32_FLOAT = 6,
  DXGI_FORMAT_R8G8B8A8_UINT = 30,
  DXGI_FORMAT_R8G8B8A8_SINT = 32,
  DXGI_FORMAT_R16_UINT = 57,
  DXGI_FORMAT_R8G8B8A8_UNORM = 28,
  DXGI_FORMAT_R16G16_FLOAT = 34,
  DXGI_FORMAT_R32_FLOAT = 41
};

enum D3D11_INPUT_CLASSIFICATION {
  D3D11_INPUT_PER_VERTEX_DATA,
  D3D11_INPUT_PER_INSTANCE_DATA
};

struct D3D11_INPUT_ELEMENT_DESC {
  const char *SemanticName;
  unsigned int SemanticIndex;
  DXGI_FORMAT Format;
  unsigned int InputSlot;
  unsigned int AlignedByteOffset;
  D3D11_INPUT_CLASSIFICATION InputSlotClass;
  unsigned int InstanceDataStepRate;
};

struct DeviceMethods {
  void *earlierMethods[11];
  long (*CreateInputLayout)(ID3D11Device *, const D3D11_INPUT_ELEMENT_DESC *,
                            unsigned int, const void *, unsigned __int64,
                            ID3D11InputLayout **);
};

struct ID3D11Device {
  const DeviceMethods *methods;
};

struct VertexShaderRecord {
  unsigned char header[0x10];
  unsigned int bytecodeLength;
  unsigned char shaderData[0x74];
  unsigned char bytecode[1];
};

struct PipelineState {
  unsigned dirty;
  unsigned char state[0x684];
  VertexShaderRecord *vertexShader;
  char shaderState[0x18];
  unsigned topology;
};

struct RenderContext {
  unsigned char contextData[0x1b70];
  PipelineState pipeline;
  char renderTargets[0x2d90 - 0x1b70 - sizeof(PipelineState)];
  struct ID3D11Buffer *dynamicBuffers[8];
  struct ID3D11Query *completionQueries[8];
  unsigned queryResults[8];
  unsigned currentBuffer, writeOffset;
  ID3D11Buffer *quadIndexBuffer;
  char shaderResources[0x2fe0 - 0x2e40];
  ID3D11InputLayout *quadLayout;
};

extern __declspec(thread) RenderContext *BSGraphics_pCurContext;
extern RenderContext *BSGraphics_pDefaultContext;
extern ID3D11Device *BSGraphics_pDevice;

struct ID3D11DeviceContext;
struct ContextMethods {
  void *deviceMethods[12];
  void (*drawIndexed)(ID3D11DeviceContext *, unsigned, unsigned, int);
  void *misc[2];
  void (*unmap)(ID3D11DeviceContext *, ID3D11Buffer *, unsigned);
  void *setConstantBuffers;
  void (*setLayout)(ID3D11DeviceContext *, ID3D11InputLayout *);
  void (*setVertexBuffers)(ID3D11DeviceContext *, unsigned, unsigned,
                           ID3D11Buffer *const *, const unsigned *,
                           const unsigned *);
  void (*setIndexBuffer)(ID3D11DeviceContext *, ID3D11Buffer *, DXGI_FORMAT,
                         unsigned);
};
struct ID3D11DeviceContext {
  const ContextMethods *methods;
};
extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern void *BSGraphics_AllocateAndMapDynamicVertexBuffer(ID3D11DeviceContext *, unsigned, unsigned &,
                           unsigned &);
extern void BSGraphics_SetDirtyStates(unsigned, unsigned);
struct QuadVertex {
  float position[4], normal[4], texcoord[3];
  unsigned color;
};
void BSGraphics_Renderer_DrawParticleShaderTriShape(void *, const QuadVertex *vertices, unsigned count) {
  PipelineState *pipeline =
      BSGraphics_pCurContext ? &BSGraphics_pCurContext->pipeline : &BSGraphics_pDefaultContext->pipeline;
  unsigned stride = sizeof(QuadVertex), offset = 0, buffer = 0;
  unsigned bytes = count * stride;
  void *target = BSGraphics_AllocateAndMapDynamicVertexBuffer(BSGraphics_pContext, bytes, offset, buffer);
  memcpy_s(target, bytes, vertices, bytes);
  const size_t vertexBuffer = buffer;
  BSGraphics_pContext->methods->unmap(BSGraphics_pContext,
                                BSGraphics_pCurContext->dynamicBuffers[vertexBuffer], 0);
  if (pipeline->topology != 4) {
    pipeline->dirty |= 0x40;
    pipeline->topology = 4;
  }
  pipeline->dirty &= ~0x20u;
  BSGraphics_SetDirtyStates(0, 0);
  ID3D11InputLayout *layout = BSGraphics_pCurContext->quadLayout;
  if (!layout) {
    D3D11_INPUT_ELEMENT_DESC elements[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0,
         D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"NORMAL", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16,
         D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"TEXCOORD", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 32,
         D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"TEXCOORD", 1, DXGI_FORMAT_R8G8B8A8_SINT, 0, 44,
         D3D11_INPUT_PER_VERTEX_DATA, 0}};
    VertexShaderRecord *shader = pipeline->vertexShader;
    BSGraphics_pDevice->methods->CreateInputLayout(BSGraphics_pDevice, elements, 4,
                                              shader->bytecode,
                                              shader->bytecodeLength, &layout);
  }
  BSGraphics_pContext->methods->setLayout(BSGraphics_pContext, layout);
  pipeline->dirty |= 0x20;
  BSGraphics_pContext->methods->setIndexBuffer(
      BSGraphics_pContext, BSGraphics_pCurContext->quadIndexBuffer, DXGI_FORMAT_R16_UINT, 0);
  BSGraphics_pContext->methods->setVertexBuffers(
      BSGraphics_pContext, 0, 1, &BSGraphics_pCurContext->dynamicBuffers[vertexBuffer],
      &stride, &offset);
  BSGraphics_pContext->methods->drawIndexed(BSGraphics_pContext, (count / 4) * 6, 0, 0);
}
}   // namespace f4m_141d0cc10

// @f4 0x141d0ce50
// BSGraphics::Renderer::IncRef   bsgraphicsrenderer.cpp:4004
namespace f4m_141d0ce60 {
struct CounterContext
{
    long* Count()
    {
        return reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(this) + 0x18);
    }
};

void BSGraphics_Renderer_IncRef_2(void*, CounterContext* context)
{
    _InterlockedIncrement(context->Count());
}
}   // namespace f4m_141d0ce60

// @f4 0x141d0ce60
// BSGraphics::Renderer::DecRef   bsgraphicsrenderer.cpp:4075
namespace f4m_141d0ce70 {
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

extern unsigned __int64 DAT_1461e2f90;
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
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_2(DAT_1461e2f90, apArg1);
	}
}
}   // namespace f4m_141d0ce70

// @f4 0x141d0ced0
// BSGraphics::Renderer::CreateLineShape   bsgraphicsrenderer.cpp:4164
namespace f4m_141d0cee0 {
struct JobManager;
struct JobQueue;
struct JobPool;
struct JobInput;
struct JobPayload;
struct JobTicket;
struct JobCompletion;

struct JobEntry
{
    uintptr_t identifier;
    JobPayload* payload;
    JobTicket* ticket;
    uint32_t state;

    JobEntry() : identifier(0), payload(0), ticket(0), state(0) {}
};

struct JobSubmitOptions
{
    void* context;
    uint32_t mode;
    uint32_t batchSize;
    uint8_t threadFlags;
};

struct JobManager
{
    void* dispatch;
    JobPool* entries;
    JobCompletion* completion;
    JobQueue* queue;
};

extern JobPool* DAT_1461e2fe0;
extern __declspec(thread) uint8_t BSD3DResourceCreator_bCreateBypassHeap;

void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_2(JobPool* pool);
JobPayload* BSGraphics_Renderer_CreateVertexBuffer(JobManager* manager, uint32_t* requestKey,
                          JobInput* input, uint32_t slotOffset, uintptr_t identifier);
JobTicket* BSD3DResourceCreator_AddBufferToCreate(JobQueue* queue, const JobSubmitOptions& options, JobCompletion* completion);

JobEntry* BSGraphics_Renderer_CreateLineShape(JobManager* manager, JobInput* input, uint32_t requestKey,
                     uintptr_t identifier, void*, JobCompletion* completion, uint32_t count)
{
    const size_t slotOffset = (identifier * 4) & 0x3c;
    void* memory = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_2(DAT_1461e2fe0);
    JobEntry* entry = memory ? new (memory) JobEntry : 0;
    entry->payload = BSGraphics_Renderer_CreateVertexBuffer(manager, &requestKey, input, static_cast<uint32_t>(slotOffset), identifier);
    JobSubmitOptions options;
    options.mode = 1;
    options.batchSize = count * 2;
    options.threadFlags = BSD3DResourceCreator_bCreateBypassHeap;
    JobTicket* ticket = BSD3DResourceCreator_AddBufferToCreate(manager->queue, options, completion);
    entry->identifier = identifier;
    entry->ticket = ticket;
    entry->state = 1;
    return entry;
}
}   // namespace f4m_141d0cee0

// @f4 0x141d0cfc0
// BSGraphics::Renderer::DrawLineShape   bsgraphicsrenderer.cpp:4230
namespace f4m_141d0cfd0 {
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

    struct __declspec(align(16)) RendererShadowState
    {
    public:
        unsigned int dirtyFlags;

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
        RendererShadowState shadowState;
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawLineShape(LineShape*, unsigned int);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0cfd0
void BSGraphics::Renderer::DrawLineShape(LineShape* apLineShape, unsigned int auiNumLines)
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

    unsigned int uistride = static_cast<unsigned int>((apLineShape->uiVertexDesc << 2) & 0x3C);
    unsigned int uioffset = apLineShape->pVB->DataOffset;
    WaitBufferUntilReady(apLineShape->pVB, BSGraphics_pContext);
    BSGraphics_pContext->IASetVertexBuffers(0, 1, &apLineShape->pVB->pBuffer, &uistride, &uioffset);
    BSGraphics_pContext->DrawIndexed(auiNumLines * 2, 0, 0);
}
}   // namespace f4m_141d0cfd0
