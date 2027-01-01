#include "f4_common.h"
#include <stdint.h>
#include <d3d11.h>
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x141d0dff0
// BSGraphics::Renderer::UpdateIndexBufferForInstancing   bsgraphicsrenderer.cpp:4747
namespace f4m_141d0e000 {
struct InstanceBatch;
struct RenderGeometry
{
    uint8_t geometryState[0x160];
    uint32_t triangleCount;
    uint16_t vertexCount;
};

uint32_t BSGraphics_Renderer_UpdateIndexBufferForInstancing(const InstanceBatch*, const RenderGeometry* geometry)
{
    const uint32_t maxIndexCount = UINT16_MAX;
    const uint32_t indexLimit = maxIndexCount / (geometry->triangleCount * 3);
    const uint32_t vertexLimit = maxIndexCount / geometry->vertexCount;
    return vertexLimit < indexLimit ? vertexLimit : indexLimit;
}
}   // namespace f4m_141d0e000

// @f4 0x141d0e030
// BSGraphics::Renderer::CreateStructuredBuffer   bsgraphicsrenderer.cpp:4757
namespace f4m_141d0e040 {
uint64_t BSD3DResourceCreator_AddStructuredBufferToCreate(uint64_t, uint64_t, uint64_t);

uint64_t BSGraphics_Renderer_CreateStructuredBuffer(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint32_t value3;
        uint32_t value4;
        uint8_t value5;
        uint8_t value6;
        uint8_t value7;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    localState1.value4 = static_cast<uint32_t>(arg3);
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = static_cast<uint64_t>(0);
    localState1.value3 = static_cast<uint32_t>(arg2);
    localState1.value6 = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg5)));
    localState1.value5 = static_cast<uint8_t>(arg4);
    localState1.value7 = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg8)));
    const uint64_t callResult1 = BSD3DResourceCreator_AddStructuredBufferToCreate(value1, reinterpret_cast<uintptr_t>(&localState1), arg6);
    return callResult1;
}
}   // namespace f4m_141d0e040

// @f4 0x141d0e090
// BSGraphics::Renderer::CSSetStructuredBufferUAV   bsgraphicsrenderer.cpp:4769
namespace f4m_141d0e0a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long ms, int alertable);

struct ID3D11UnorderedAccessView;

struct DeviceContext_141d0e0a0
{
    struct Methods
    {
        void* before[68];
        void (*CSSetUnorderedAccessViews)(DeviceContext_141d0e0a0* self, unsigned start, unsigned num, ID3D11UnorderedAccessView* const* views, const unsigned* counts);
    };
    Methods* methods;
};

struct EventFlag_141d0e0a0
{
    void* handle;
};

struct RenderState_141d0e0a0
{
    char pad[0x24];
    unsigned dirtyMask;
};

struct Context_141d0e0a0
{
    char pad[0x1b70];
    RenderState_141d0e0a0 state;
};

namespace BSGraphics {

class StructuredBuffer
{
public:
    void* pBuffer;
    void* pShaderResource;
    ID3D11UnorderedAccessView* pUnorderedAccess;
    void* pReadBackBuffer;
    void* pQuery;
    EventFlag_141d0e0a0* pRequestEventToWait;
    unsigned PendingRequests;
    unsigned uiElements;
    unsigned uiRefCount;
};

class Renderer
{
public:
    void CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer* apBuffer);
};

}

extern __declspec(thread) DeviceContext_141d0e0a0* BSGraphics_pContext;
extern __declspec(thread) Context_141d0e0a0* BSGraphics_pCurContext;
extern Context_141d0e0a0* BSGraphics_pDefaultContext;
extern ID3D11UnorderedAccessView* pnullview;

// src: PC_PDB_2019 0x141d0e0a0
void BSGraphics::Renderer::CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer* apBuffer)
{
    ID3D11UnorderedAccessView** view;
    if (apBuffer) {
        if (apBuffer->PendingRequests > 0)
            WaitForSingleObjectEx(apBuffer->pRequestEventToWait->handle, 0xffffffff, 0);
        view = &apBuffer->pUnorderedAccess;
    } else {
        view = &pnullview;
    }
    DeviceContext_141d0e0a0* ctx = BSGraphics_pContext;
    ctx->methods->CSSetUnorderedAccessViews(ctx, auiSlot, 1, view, 0);
    RenderState_141d0e0a0& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    state.dirtyMask &= ~(1u << auiSlot);
}
}   // namespace f4m_141d0e0a0

// @f4 0x141d0e150
// BSGraphics::Renderer::CSSetStructuredBufferSR   bsgraphicsrenderer.cpp:4782
namespace f4m_141d0e160 {
// src: PC_PDB_2019 0x141d0e160

namespace BSGraphics {

class StructuredBuffer
{
public:
    void* pBuffer;                       // +0x00
    void* pShaderResource;               // +0x08
    void* pUnorderedAccess;              // +0x10
    void* pReadBackBuffer;               // +0x18
    void* pQuery;                        // +0x20
    void* pRequestEventToWait;           // +0x28
    unsigned int PendingRequests;        // +0x30
};

class Renderer
{
public:
    void CSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
};

} // namespace BSGraphics

extern "C" __declspec(thread) void* BSGraphics_pContext;
extern "C" __declspec(thread) void* BSGraphics_pCurContext;
extern "C" unsigned char pnullview_2;
extern "C" void* BSGraphics_pDefaultContext;
extern "C" __declspec(dllimport) unsigned long WaitForSingleObjectEx(void* handle, unsigned long wait, unsigned long alertable);

void BSGraphics::Renderer::CSSetStructuredBufferSR(unsigned int auiSlot, BSGraphics::StructuredBuffer* apBuffer)
{
    void* pView;
    if (apBuffer)
    {
        if (apBuffer->PendingRequests > 0)
            WaitForSingleObjectEx(*(void**)apBuffer->pRequestEventToWait, 0xffffffff, 0);
        pView = &apBuffer->pShaderResource;
    }
    else
    {
        pView = &pnullview_2;
    }

    void* d3dDevice = BSGraphics_pContext;
    unsigned int one = 1;
    ((void (__fastcall **)(void*, unsigned int, unsigned int, void*))*(void**)((char*)d3dDevice))[0x218 / 8](
        d3dDevice, auiSlot, one, pView);

    void* pFinal;
    if (BSGraphics_pCurContext)
        pFinal = (void*)((char*)BSGraphics_pCurContext + 0x1b70);
    else
        pFinal = (void*)((char*)BSGraphics_pDefaultContext + 0x1b70);
    unsigned int mask = ~(one << auiSlot);
    *(unsigned int*)((char*)pFinal + 0x1c) &= mask;
}
}   // namespace f4m_141d0e160

// @f4 0x141d0e200
// BSGraphics::Renderer::VSSetStructuredBufferSR   bsgraphicsrenderer.cpp:4795
namespace f4m_141d0e210 {
// src: PC_PDB_2019 0x141d0e210

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the first member)
class BSEventFlag
{
public:
    HANDLE hEvent;
};

namespace BSGraphics
{
// src: PDB 1.10.155 (members)
class StructuredBuffer
{
public:
    uint8_t unknown000[8];
    ID3D11ShaderResourceView* pShaderResource;
    uint8_t unknown010[0x18];
    BSEventFlag* pRequestEventToWait;
    unsigned int PendingRequests;
    uint8_t unknown034[0xC];
};

// src: PDB 1.10.155 (member, size 0x910)
struct RendererShadowState
{
    uint8_t unknown000[4];
    int uiVSTextureDirty;
    uint8_t unknown008[0x908];
};

// src: PDB 1.10.155 (member)
class Context
{
public:
    uint8_t unknown0000[0x1B70];
    RendererShadowState ShadowState;
    uint8_t unknown2480[0xB70];
};
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;  // this thread's device context
extern ID3D11ShaderResourceView* pnullview_3;                // the null shader resource view

namespace BSGraphics
{
// The renderer state of this thread's context, else of the default context.
inline RendererShadowState& GetRendererShadowState()
{
    Context* pcontext = BSGraphics_pCurContext;
    return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}

// src: PDB 1.10.155 (VSSetStructuredBufferSR and its parameters)
class Renderer
{
public:
    void VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
};

void Renderer::VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer)
{
    ID3D11ShaderResourceView** ppResource;
    if (apBuffer)
    {
        if (apBuffer->PendingRequests > 0)
            WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, INFINITE, FALSE);
        ppResource = &apBuffer->pShaderResource;
    }
    else
    {
        ppResource = &pnullview_3;
    }
    BSGraphics_pContext->VSSetShaderResources(auiSlot, 1, ppResource);
    GetRendererShadowState().uiVSTextureDirty &= ~(1 << auiSlot);
}
}
}   // namespace f4m_141d0e210

// @f4 0x141d0e2b0
// BSGraphics::Renderer::PSSetStructuredBufferSR   bsgraphicsrenderer.cpp:4808
namespace f4m_141d0e2c0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(
    void* event, unsigned long milliseconds, int alertable);

struct GUID;
struct IUnknown;
struct ID3D11Device;

struct ID3D11Buffer;
struct ID3D11UnorderedAccessView;
struct ID3D11Query;
struct ID3D11ShaderResourceView;

struct PixelShaderDeviceContext
{
    virtual long QueryInterface(const GUID& iid, void** object) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual void GetDevice(ID3D11Device** device) = 0;
    virtual long GetPrivateData(const GUID& guid, unsigned int* size, void* data) = 0;
    virtual long SetPrivateData(const GUID& guid, unsigned int size, const void* data) = 0;
    virtual long SetPrivateDataInterface(const GUID& guid, const IUnknown* object) = 0;
    virtual void VSSetConstantBuffers(unsigned int startSlot, unsigned int count, ID3D11Buffer* const* buffers) = 0;
    virtual void PSSetShaderResources(unsigned int startSlot, unsigned int count, ID3D11ShaderResourceView* const* resources) = 0;
};

class BSEventFlag
{
public:
    void* event;

    void Wait() const
    {
        WaitForSingleObjectEx(event, 0xffffffffUL, 0);
    }
};

namespace BSGraphics
{
    class StructuredBuffer
    {
    public:
        ID3D11Buffer* pBuffer;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        ID3D11Buffer* pReadBackBuffer;
        ID3D11Query* pQuery;
        BSEventFlag* pRequestEventToWait;
        unsigned int PendingRequests;
        unsigned int uiElements;
        unsigned int uiRefCount;
    };

    class Renderer
    {
    public:
        void BSGraphics_Renderer_PSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
    };
}

struct ShaderResourceBindings
{
    unsigned int dirtyState;
    unsigned int dirtyVertexResources;
    unsigned int dirtyPixelResources;
    unsigned int dirtyVertexSamplers;
    unsigned int dirtyPixelSamplers;
    unsigned int pendingPixelResources;
};

struct RenderContext
{
    ShaderResourceBindings& Bindings()
    {
        const size_t bindingsOffset = 0x1b70;
        return *reinterpret_cast<ShaderResourceBindings*>(reinterpret_cast<char*>(this) + bindingsOffset);
    }
};

extern __declspec(thread) PixelShaderDeviceContext* BSGraphics_pContext;
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;
extern ID3D11ShaderResourceView* pnullview_4;

void BSGraphics::Renderer::BSGraphics_Renderer_PSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer)
{
    ID3D11ShaderResourceView* const* resources;
    if (apBuffer)
    {
        if (apBuffer->PendingRequests > 0)
            apBuffer->pRequestEventToWait->Wait();
        resources = &apBuffer->pShaderResource;
    }
    else
    {
        resources = &pnullview_4;
    }

    const unsigned int count = 1;
    BSGraphics_pContext->PSSetShaderResources(auiSlot, count, resources);

    RenderContext* context = BSGraphics_pCurContext;
    ShaderResourceBindings& bindings = context ? context->Bindings() : BSGraphics_pDefaultContext->Bindings();
    bindings.pendingPixelResources &= ~(count << auiSlot);
}
}   // namespace f4m_141d0e2c0

// @f4 0x141d0e360
// BSGraphics::Renderer::MarkStructuredBufferForReadBack   bsgraphicsrenderer.cpp:4836
namespace f4m_141d0e370 {
class BSEventFlag
{
public:
    HANDLE event;
};

template <class T>
class BSTAtomicValue
{
public:
    T value;
};

namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
    };
}

struct BSTObjectArenaHeapAlloc;
template <class T, class Allocator, int Count>
class BSTObjectArena
{
public:
    void Add(T value)
    {
        void* entry = Reserve();
        if (entry)
            new (entry) T(value);
    }

private:
    void* Reserve();
};

namespace BSGraphics
{
    class StructuredBuffer
    {
    public:
        ID3D11Buffer* pBuffer;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        ID3D11Buffer* pReadBackBuffer;
        ID3D11Query* pQuery;
        BSEventFlag* pRequestEventToWait;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int uiElements;
        unsigned int uiRefCount;
    };

    class Renderer
    {
    public:
        void MarkStructuredBufferForReadBack(StructuredBuffer* apBuffer);
    };
}

extern BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0> DAT_1461dff00;
extern ID3D11Device* BSGraphics_pDevice;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern ID3D11DeviceContext* BSGraphics_pImmediateContext;
extern BSTObjectArena<BSGraphics::StructuredBuffer*, BSTObjectArenaHeapAlloc, 128>* BSGraphics_pPendingStructuredBuffer;

// src: PC_PDB_2019 0x141d0e370
void BSGraphics::Renderer::MarkStructuredBufferForReadBack(StructuredBuffer* apBuffer)
{
    if (apBuffer) {
        ID3D11Query* query = DAT_1461dff00.Next();
        if (!query) {
            D3D11_QUERY_DESC desc = { D3D11_QUERY_EVENT, 0 };
            BSGraphics_pDevice->CreateQuery(&desc, &query);
        }
        apBuffer->pQuery = query;
        if (apBuffer->PendingRequests.value > 0)
            WaitForSingleObjectEx(apBuffer->pRequestEventToWait->event, INFINITE, FALSE);

        ID3D11Resource* presource;
        apBuffer->pShaderResource->GetResource(&presource);
        BSGraphics_pContext->CopyResource(apBuffer->pReadBackBuffer, presource);
        BSGraphics_pImmediateContext->End(apBuffer->pQuery);
        presource->Release();

        if (BSGraphics_pPendingStructuredBuffer)
            BSGraphics_pPendingStructuredBuffer->Add(apBuffer);
    }
}
}   // namespace f4m_141d0e370

// @f4 0x141d0e450
// BSGraphics::Renderer::UpdateStructuredBuffer   bsgraphicsrenderer.cpp:4918
namespace f4m_141d0e460 {
// src: PC_PDB_2019 0x141d0e460

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

struct ID3D11Buffer;
struct ID3D11Resource;

// The mapped view of a resource.
struct MappedSubresource141d0e460 {
    void* pData;
    unsigned int RowPitch;
    unsigned int DepthPitch;
};

// The immediate device context: Map and Unmap by vtable position.
class DeviceContext141d0e460 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual long Map(ID3D11Resource* pResource, unsigned int Subresource, int MapType, unsigned int MapFlags,
                     MappedSubresource141d0e460* pMappedResource);
    virtual void Unmap(ID3D11Resource* pResource, unsigned int Subresource);
};

extern DeviceContext141d0e460* BSGraphics_pImmediateContext;

class BSD3DResourceCreator {
public:
    enum EscalationResourceId { };
    void EscalatePriorityForResource(const void* apResource, EscalationResourceId aeId);
};

struct ResourceOwner141d0e460 {
    uint8_t unk00[0x08];
    BSD3DResourceCreator* pCreator;
};

extern ResourceOwner141d0e460* BSGraphics_pData;

// An event handle the loader signals when a request finishes.
struct BSEventFlag {
    void* hEvent;
};

namespace BSGraphics {

class StructuredBuffer {
public:
    ID3D11Buffer* pBuffer;
    void* pShaderResource;
    void* pUnorderedAccess;
    ID3D11Buffer* pReadBackBuffer;
    void* pQuery;
    BSEventFlag* pRequestEventToWait;
    unsigned int PendingRequests;
    unsigned int uiElements;
    unsigned int uiRefCount;
};

class Renderer {
public:
    void UpdateStructuredBuffer(StructuredBuffer* apBuffer, const void* apSrc, unsigned int auiElementSize,
                                unsigned int auiElementCount);
};

// Waits for any pending load of the buffer, then copies the elements into it.
void Renderer::UpdateStructuredBuffer(StructuredBuffer* apBuffer, const void* apSrc, unsigned int auiElementSize,
                                      unsigned int auiElementCount)
{
    if (apBuffer->PendingRequests > 0)
        BSGraphics_pData->pCreator->EscalatePriorityForResource(apBuffer, (BSD3DResourceCreator::EscalationResourceId)1);
    if (apBuffer->PendingRequests > 0)
        WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, 0xffffffff, 0);
    unsigned int uiCount = auiElementCount;
    if (!uiCount)
        uiCount = apBuffer->uiElements;
    MappedSubresource141d0e460 kmappedResource;
    BSGraphics_pImmediateContext->Map((ID3D11Resource*)apBuffer->pBuffer, 0, 4, 0, &kmappedResource);
    unsigned int uiBytes = uiCount * auiElementSize;
    memcpy_s(kmappedResource.pData, uiBytes, apSrc, uiBytes);
    BSGraphics_pImmediateContext->Unmap((ID3D11Resource*)apBuffer->pBuffer, 0);
}

}
}   // namespace f4m_141d0e460

// @f4 0x141d0e520
// BSGraphics::Renderer::ReadBackStructuredBuffer   bsgraphicsrenderer.cpp:4861
namespace f4m_141d0e530 {
struct Arg1;
class Type_1461ddc60;
struct Localm18;

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x14];
	unsigned int u34;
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
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void V15(unsigned __int64, unsigned int);
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

extern Type_1461ddc60* BSGraphics_pImmediateContext;
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void BSGraphics_Renderer_ReadBackStructuredBuffer(void*, Arg1* apArg1, unsigned __int64 auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	Localm18 kLocalm18;
	unsigned int v0;
	v0 = (unsigned int)auiArg4;
	if (!(unsigned int)auiArg4)
	{
	v0 = apArg1->u34;
	}
	BSGraphics_pImmediateContext->V14(apArg1->u18, 0, 1, 0, &kLocalm18);
	memcpy_s((void*)auiArg2, v0 * (unsigned int)auiArg3, (const void*)kLocalm18.u0, v0 * (unsigned int)auiArg3);
	BSGraphics_pImmediateContext->V15(apArg1->u18, 0);
}
}   // namespace f4m_141d0e530

// @f4 0x141d0e5c0
// BSGraphics::Renderer::WriteToStructuredBuffer   bsgraphicsrenderer.cpp:4961
namespace f4m_141d0e5d0 {
struct Arg1;
struct Type1_28;
struct Localm18;
class Type_1461ddc60;
class Type4_8;
struct Local10;
class Type_146a8cb18;
class Type7_0;

struct Arg1
{
	char pad00[0x8];
	Type4_8* p8;
	char pad10[0x8];
	unsigned __int64 u18;
	char pad20[0x8];
	Type1_28* p28;
	unsigned int u30;
	unsigned int u34;
};

struct Type1_28
{
	unsigned __int64 u0;
};

struct Localm18
{
	unsigned __int64 u0;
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
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void V15(unsigned __int64, unsigned int);
};

class Type4_8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7(void*);
};

struct Local10
{
	Type7_0* p0;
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
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47(Type7_0*, unsigned __int64);
};

class Type7_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

extern Type_1461ddc60* BSGraphics_pImmediateContext;
extern __declspec(thread) Type_146a8cb18* BSGraphics_pContext;
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void BSGraphics_Renderer_WriteToStructuredBuffer(void*, Arg1* apArg1, unsigned __int64 auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	Localm18 kLocalm18;
	Local10 kLocal10;
	if (apArg1)
	{
	if (apArg1->u30 > 0)
	{
	WaitForSingleObjectEx((void*)apArg1->p28->u0, (unsigned int)apArg1 | 0xffffffff, 0);
	}
	}
	unsigned int v0;
	v0 = (unsigned int)auiArg4;
	if (!(unsigned int)auiArg4)
	{
	v0 = apArg1->u34;
	}
	BSGraphics_pImmediateContext->V14(apArg1->u18, 0, 2, 0, &kLocalm18);
	memcpy_s((void*)kLocalm18.u0, v0 * (unsigned int)auiArg3, (const void*)auiArg2, v0 * (unsigned int)auiArg3);
	BSGraphics_pImmediateContext->V15(apArg1->u18, 0);
	apArg1->p8->V7(&kLocal10);
	BSGraphics_pContext->V47(kLocal10.p0, apArg1->u18);
	kLocal10.p0->V2();
}
}   // namespace f4m_141d0e5d0

// @f4 0x141d0e6c0
// BSGraphics::Renderer::UpdatePendingBufferStatus   bsgraphicsrenderer.cpp:4874
namespace f4m_141d0e6d0 {
struct EventQuery;
struct QueryMethods {
  void *unknown, *addRef;
  unsigned (*release)(EventQuery *);
};
struct EventQuery {
  QueryMethods *methods;
};
struct RenderJob {
  char renderState[0x20];
  EventQuery *query;
};
struct DeviceContext;
struct ContextMethods {
  void (*deviceMethods[29])();
  long (*getData)(DeviceContext *, EventQuery *, int *, unsigned, unsigned);
};
struct DeviceContext {
  ContextMethods *methods;
};
extern DeviceContext *BSGraphics_pImmediateContext;
struct QueryPool {
  bool BSTLocklessQueue_PtrMultiProdCons_TryAdd(EventQuery *);
};
extern QueryPool DAT_1461dff00;

struct JobPage {
  RenderJob *items[128];
  JobPage *next;
  RenderJob **end() { return items + 128; }
};
struct JobIterator {
  RenderJob **item;
  JobPage *page;
  JobIterator(RenderJob **value, JobPage *p) : item(value), page(p) {}
  JobIterator(const JobIterator &it) : item(it.item), page(it.page) {}
  void advance() {
    if (++item >= page->end()) {
      page = page->next;
      if (page)
        item = page->items;
    }
  }
};
struct JobQueue {
  JobPage *head, **tailLink, *tail, *spare;
  RenderJob **back, **front;
  unsigned size;
  JobIterator end() const {
    RenderJob **value = back;
    if (tail && value >= tail->end() && tail->next)
      value = tail->next->items;
    return JobIterator(value, 0);
  }
  JobIterator begin() const {
    return front == back ? end() : JobIterator(head ? front : 0, head);
  }
  RenderJob **BSTObjectArena_Reserve();
  void recycle(JobPage *page) {
    JobPage *next = head->next;
    if (page == tail) {
      back = 0;
      front = 0;
      tailLink = &head;
      tail = 0;
    } else {
      front = next->items;
    }
    head->next = spare;
    spare = head;
    head = next;
  }
};
extern JobQueue *BSGraphics_pPendingStructuredBuffer, *BSGraphics_pPendingStructuredBufferSwap;
struct Renderer {
  void BSGraphics_Renderer_UpdatePendingBufferStatus();
};
void Renderer::BSGraphics_Renderer_UpdatePendingBufferStatus() {
  if (BSGraphics_pPendingStructuredBuffer && BSGraphics_pPendingStructuredBufferSwap) {
    for (JobIterator it = BSGraphics_pPendingStructuredBuffer->begin(), stop = BSGraphics_pPendingStructuredBuffer->end();
         it.item != stop.item; it.advance()) {
      RenderJob *job = *it.item;
      if (job->query) {
        int completed;
        if (BSGraphics_pImmediateContext->methods->getData(BSGraphics_pImmediateContext, job->query,
                                            &completed, sizeof(completed),
                                            1) >= 0 &&
            completed) {
          EventQuery *query = job->query;
          if (!DAT_1461dff00.BSTLocklessQueue_PtrMultiProdCons_TryAdd(query))
            query->methods->release(query);
          job->query = 0;
        } else {
          RenderJob **slot = BSGraphics_pPendingStructuredBufferSwap->BSTObjectArena_Reserve();
          if (slot)
            *slot = job;
        }
      }
    }
    JobQueue *queue = BSGraphics_pPendingStructuredBuffer;
    while (queue->size) {
      ++queue->front;
      if (queue->front >= queue->head->end())
        queue->recycle(queue->head);
      --queue->size;
    }
    while (queue->head)
      queue->recycle(queue->head);
    queue->tail = 0;
    queue->back = 0;
    queue->front = 0;
    queue->tailLink = &queue->head;
    JobQueue *old = BSGraphics_pPendingStructuredBuffer;
    BSGraphics_pPendingStructuredBuffer = BSGraphics_pPendingStructuredBufferSwap;
    BSGraphics_pPendingStructuredBufferSwap = old;
  }
}
}   // namespace f4m_141d0e6d0

// @f4 0x141d0e920
// BSGraphics::Renderer::IncRef   bsgraphicsrenderer.cpp:4054
namespace f4m_141d0e930 {
// Object whose reference count is kept at offset 0x38. The fields ahead of the
// count are not known yet, so they are named by their offsets.
struct RefCountedAt38 {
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
    long refCount;
};

// Atomically raises the reference count of the object passed in the second
// argument; the first argument is not used.
void BSGraphics_Renderer_IncRef(void* unused, RefCountedAt38* object)
{
    _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_141d0e930

// @f4 0x141d0e930
// BSGraphics::Renderer::DecRef   bsgraphicsrenderer.cpp:4144
namespace f4m_141d0e940 {
void BSD3DResourceCreator_AddStructuredBufferToRelease(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void BSGraphics_Renderer_DecRef(Object* owner, Object* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        BSD3DResourceCreator_AddStructuredBufferToRelease(owner->target);
}
}   // namespace f4m_141d0e940

// @f4 0x141d0e950
// BSGraphics::Renderer::CopyBuffer   bsgraphicsrenderer.cpp:4999
namespace f4m_141d0e960 {
struct ID3D11Resource;

struct D3D11_BOX
{
    uint32_t left;
    uint32_t top;
    uint32_t front;
    uint32_t right;
    uint32_t bottom;
    uint32_t back;
};

struct ID3D11DeviceContext
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2A() = 0;
    virtual void Slot2B() = 0;
    virtual void Slot2C() = 0;
    virtual void Slot2D() = 0;
    virtual void CopySubresourceRegion(
        ID3D11Resource* pDstResource,
        uint32_t DstSubresource,
        uint32_t DstX,
        uint32_t DstY,
        uint32_t DstZ,
        ID3D11Resource* pSrcResource,
        uint32_t SrcSubresource,
        const D3D11_BOX* pSrcBox) = 0;
};

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

namespace BSGraphics
{
    enum ComputeContextId
    {
        kDefaultComputeContext = 0
    };

    class Buffer
    {
    public:
        ID3D11Resource* pResource;
    };

    class VertexBuffer : public Buffer
    {
    };

    void WaitBufferUntilReady(const Buffer* apBuffer, ID3D11DeviceContext* apContext);

    inline void CopyBufferRegion(
        ID3D11DeviceContext* apContext,
        Buffer* apDstBuffer,
        unsigned int aDstOffsetBytes,
        const Buffer* apSrcBuffer,
        unsigned int aSrcOffsetBytes,
        unsigned int aSizeInBytes)
    {
        D3D11_BOX srcBox;
        srcBox.left = aSrcOffsetBytes;
        srcBox.right = aSrcOffsetBytes + aSizeInBytes;
        srcBox.top = 0;
        srcBox.bottom = 1;
        srcBox.front = 0;
        srcBox.back = 1;

        apContext->CopySubresourceRegion(
            apDstBuffer->pResource,
            0,
            aDstOffsetBytes,
            0,
            0,
            apSrcBuffer->pResource,
            0,
            &srcBox);
    }

    class Renderer
    {
    public:
        void CopyBuffer(
            VertexBuffer* apDstBuffer,
            unsigned int aDstOffsetBytes,
            const VertexBuffer* apSrcBuffer,
            unsigned int aSrcOffsetBytes,
            unsigned int aSizeInBytes,
            bool aFlush,
            ComputeContextId aContextId);
    };
}

// src: PC_PDB_2019 0x141d0e960
void BSGraphics::Renderer::CopyBuffer(
    BSGraphics::VertexBuffer* apDstBuffer,
    unsigned int aDstOffsetBytes,
    const BSGraphics::VertexBuffer* apSrcBuffer,
    unsigned int aSrcOffsetBytes,
    unsigned int aSizeInBytes,
    bool,
    BSGraphics::ComputeContextId)
{
    WaitBufferUntilReady(apDstBuffer, BSGraphics_pContext);
    WaitBufferUntilReady(apSrcBuffer, BSGraphics_pContext);
    CopyBufferRegion(BSGraphics_pContext, apDstBuffer, aDstOffsetBytes, apSrcBuffer, aSrcOffsetBytes, aSizeInBytes);
}
}   // namespace f4m_141d0e960

// @f4 0x141d0ea20
// BSGraphics::Renderer::CopyBuffer   bsgraphicsrenderer.cpp:5011
namespace f4m_141d0ea30 {
namespace BSGraphics {
    enum ComputeContextId {
        COMPUTE_CONTEXT_DEFAULT = 0,
    };

    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
    };

    class IndexBuffer : public Buffer {
    };

    void WaitBufferUntilReady(const Buffer* apBuffer, ID3D11DeviceContext* apContext) throw();
    // The renderer's per-thread state; only the device context at +0 is used here.
    struct ThreadContext {
        ID3D11DeviceContext* pContext;
    };

    class Renderer {
    public:
        void CopyBuffer(IndexBuffer* apDstBuffer, unsigned int aDstOffsetBytes, const IndexBuffer* apSrcBuffer,
                        unsigned int aSrcOffsetBytes, unsigned int aSizeInBytes, bool, ComputeContextId);

        int8_t bSkipNextPresent;
    };
}

extern __declspec(thread) BSGraphics::ThreadContext BSGraphics_pContext;   // .tls + 0xb18

// src: PC_PDB_2019 0x141d0ea30
void BSGraphics::Renderer::CopyBuffer(IndexBuffer* apDstBuffer, uint32_t aDstOffsetBytes, const IndexBuffer* apSrcBuffer,
                                      uint32_t aSrcOffsetBytes, uint32_t aSizeInBytes, bool, ComputeContextId)
{
    __declspec(align(8)) D3D11_BOX srcBox;
    WaitBufferUntilReady(apDstBuffer, BSGraphics_pContext.pContext);
    auto t1 = BSGraphics_pContext.pContext;
    WaitBufferUntilReady(apSrcBuffer, t1);

    ID3D11DeviceContext* __restrict pContext = (&BSGraphics_pContext.pContext)[0];
    
    srcBox.left = aSrcOffsetBytes;
    (&srcBox.right)[0] = aSrcOffsetBytes + aSizeInBytes;
    srcBox.top = 0;
    srcBox.front = 0;
    (&srcBox.bottom)[0] = 1;
    auto t3 = apSrcBuffer->pBuffer;
    (&srcBox.back)[0] = 1;
    pContext->CopySubresourceRegion((apDstBuffer->pBuffer), 0, aDstOffsetBytes, 0, 0, t3, 0, &srcBox);
}
}   // namespace f4m_141d0ea30

// @f4 0x141d0ec60
// BSGraphics::Renderer::CreateTextureFromStream   bsgraphicsrenderer.cpp:5032
namespace f4m_141d0ec70 {
void BSGraphics_CreateLooseDDSTexture(void* target, bool a, bool b);

// Reasoned: an interface method that forwards to a free function; the owner and the third argument are not used.
struct FUN_141d0ec70_Handler
{
    void BSGraphics_Renderer_CreateTextureFromStream(void* target, void*, bool a, bool b);
};

void FUN_141d0ec70_Handler::BSGraphics_Renderer_CreateTextureFromStream(void* target, void*, bool a, bool b)
{
    BSGraphics_CreateLooseDDSTexture(target, a, b);
}
}   // namespace f4m_141d0ec70

// @f4 0x141d0ec80
// BSGraphics::Renderer::CreateStreamingTexture   bsgraphicsrenderer.cpp:5037
namespace f4m_141d0ec90 {
struct Node_141d0ec90
{
    uint8_t pad0[0x18];
    void* link;
    uint8_t pad1[0x3f - 0x20];
    uint8_t flags;
};

struct Src_141d0ec90
{
    uint8_t pad[0xc];
    uint8_t b;
    uint8_t c;
};

struct Made_141d0ec90
{
    uint8_t pad[6];
    uint16_t word;
};

struct Owner_141d0ec90
{
    Node_141d0ec90* BSGraphics_Renderer_CreateStreamingTexture(Src_141d0ec90* src, void* unused, uint8_t d, void** p, uint8_t e);
};

bool BSGraphics_CreateStreamingDDSTexture(Src_141d0ec90* src, Node_141d0ec90** out, uint8_t d, void** p, uint8_t e);
void* BSTextureStreamer_TextureDescHeader_QChunkA(Src_141d0ec90* src);
Made_141d0ec90* BSGraphics_Renderer_CreateTextureStreamData(Owner_141d0ec90* self, void* a, void* b, uint32_t c, uint32_t d);

Node_141d0ec90* Owner_141d0ec90::BSGraphics_Renderer_CreateStreamingTexture(Src_141d0ec90* src, void* unused, uint8_t d, void** p, uint8_t e)
{
    Node_141d0ec90* node = 0;
    if (BSGraphics_CreateStreamingDDSTexture(src, &node, d, p, e))
    {
        if (node->flags & 1)
        {
            uint32_t b = src->b;
            uint32_t c = src->c;
            Made_141d0ec90* made = BSGraphics_Renderer_CreateTextureStreamData(this, BSTextureStreamer_TextureDescHeader_QChunkA(src), *p, c, b);
            node->link = made;
            made->word = ((uint8_t*)node)[0x3c];
        }
        else
        {
            node->link = 0;
        }
    }
    return node;
}
}   // namespace f4m_141d0ec90

// @f4 0x141d0ed40
// BSGraphics::Renderer::FinishStreamingTexture   bsgraphicsrenderer.cpp:5055
namespace f4m_141d0ed50 {
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_FinishStreamingTexture()
{
}
}   // namespace f4m_141d0ed50
