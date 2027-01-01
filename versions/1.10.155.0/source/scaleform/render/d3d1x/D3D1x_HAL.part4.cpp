#include "f4_common.h"
#include <d3d11.h>

// @f4 0x14214d3f0
// Scaleform::Render::PrimitiveFill::GetType   render_primitive.h:677
namespace f4m_14214d400 {
namespace Scaleform {
namespace Render {

enum RenderBufferType {
    RenderBufferType_Invalid = 0,
    RenderBufferType_Normal = 1
};

class RenderBufferManager;
struct RenderTargetData;

class RenderBuffer {
public:
    unsigned long unk00;
    unsigned long unk04;
    unsigned long unk08;
    unsigned long unk0C;
    const RenderBufferType Type;
    unsigned long unk14;
    RenderBufferManager* pManager;
    RenderTargetData* pRenderTargetData;
    unsigned long BufferWidth;
    unsigned long BufferHeight;

    RenderBufferType Render_PrimitiveFill_GetType() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x14214d400
Scaleform::Render::RenderBufferType Scaleform::Render::RenderBuffer::Render_PrimitiveFill_GetType() const
{
    return Type;
}
}   // namespace f4m_14214d400

// @f4 0x14214d400
// Scaleform::Render::RenderBuffer::GetType   render_buffer.h:110
namespace f4m_14214d410 {
// src: PC_PDB_2019 0x14214d410
namespace Scaleform {
namespace Render {

enum RenderBufferType
{
    RBT_Unknown = 0,
    RBT_Vertex,
    RBT_Index,
    RBT_Texture
};

class RenderBuffer
{
public:
    // Scaleform::NewOverrideBase<72> base, 16 bytes at offset 0
    int unk00;
    int unk04;
    int unk08;
    int unk0C;

    const RenderBufferType Type;            // 0x10
    void* pManager;                         // 0x18
    void* pRenderTargetData;                // 0x20
    unsigned long BufferSizeWidth;          // 0x28
    unsigned long BufferSizeHeight;         // 0x2C

    RenderBufferType GetType() const;
};

RenderBufferType RenderBuffer::GetType() const
{
    return Type;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14214d410

// @f4 0x14214d410
// Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderPair>::GetUniformSize   render_shader.h:261
namespace f4m_14214d420 {
namespace Scaleform { namespace Render {
class Texture;
class VertexFormat;
namespace D3D1x {
class VertexShader;
class FragShader;
struct Uniform { enum { SU_Last = 24, SU_Count }; };
struct UniformVar {
    short Location, ShadowOffset;
    unsigned char ElementSize;
    short Size;
    unsigned char ElementCount, BatchSize;
};
struct BatchVar {
    signed char Array, Offset;
    unsigned char Size;
};
struct ShaderDesc {
    unsigned char shaderInfo[32];
    const UniformVar* Uniforms;
    const BatchVar* BatchUniforms;
};
struct VertexShaderDesc : ShaderDesc {};
struct FragShaderDesc : ShaderDesc {};
struct ShaderPair {
    const VertexShader* pVS;
    const VertexShaderDesc* pVDesc;
    const FragShader* pFS;
    const FragShaderDesc* pFDesc;
    const VertexFormat* pVFormat;
};
}
template<class Uniform, class ShaderPair> class ShaderInterfaceBase {
    float UniformData[1088];
    bool UniformSet[Uniform::SU_Count];
    Texture* Textures[4];
    bool PrimitiveOpen;
public:
    unsigned GetUniformSize(const ShaderPair& sd, unsigned i);
};

// src: PC_PDB_2019 0x14214d420
template<> unsigned ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::GetUniformSize(
    const D3D1x::ShaderPair& sd, unsigned i) {
    // Q14: Accumulate the selected size and return it after both stage checks.
    unsigned size = 0;
    const D3D1x::VertexShaderDesc* vertex = sd.pVDesc;
    if (vertex->BatchUniforms[i].Array <= D3D1x::Uniform::SU_Last) {
        size = vertex->Uniforms[vertex->BatchUniforms[i].Array].ElementSize * vertex->BatchUniforms[i].Size;
    } else if (vertex->Uniforms[i].Location >= 0) {
        size = vertex->Uniforms[i].Size;
    } else {
        const D3D1x::FragShaderDesc* frag = sd.pFDesc;
        if (frag->BatchUniforms[i].Array <= D3D1x::Uniform::SU_Last)
            size = frag->Uniforms[frag->BatchUniforms[i].Array].ElementSize * frag->BatchUniforms[i].Size;
        else if (frag->Uniforms[i].Location >= 0)
            size = frag->Uniforms[i].Size;
    }
    return size;
}
} }
}   // namespace f4m_14214d420

// @f4 0x14214d4a0
// Scaleform::Render::MatrixPoolImpl::HMatrix::GetUserData   render_matrixpool.h:376
namespace f4m_14214d4b0 {
// addr: 0x14214d4b0
// src: reasoned

struct DataA_14214d4b0
{
    uint8_t pad[0xf];
    uint8_t flags;
};

struct DataB_14214d4b0
{
    uint8_t pad[0xf];
    volatile uint8_t flags;
};

struct Holder_14214d4b0
{
    DataA_14214d4b0* data;
};

extern uint8_t DAT_143872fd3[];

void* MatrixPoolImpl_HMatrix_GetUserData(Holder_14214d4b0** holder)
{
    DataA_14214d4b0* data = (*holder)->data;
    if ((data->flags & 8) == 0)
        return nullptr;
    DataB_14214d4b0* other = (DataB_14214d4b0*)data;
    uint32_t entry = DAT_143872fd3[(other->flags & 0xf) * 5];
    return (uint8_t*)data + ((int64_t)(int32_t)(entry << 4) + 0x10);
}
}   // namespace f4m_14214d4b0

// @f4 0x14214d4e0
// Scaleform::Render::MatrixPoolImpl::DataHeader::GetUserDataPtr   render_matrixpool.h:239
namespace f4m_14214d4f0 {
extern uint8_t DAT_143872fd3[];

int64_t MatrixPoolImpl_DataHeader_GetUserDataPtr(int64_t argument1)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(DAT_143872fd3)[(uint64_t)(*(uint8_t *)(argument1 + 0xf) & 0xf) * 5] << 4) +
         0x10 + argument1;
}
}   // namespace f4m_14214d4f0

// @f4 0x14214d510
// Scaleform::Render::MatrixPoolImpl::EntryHandle::GetUserDataPtr   render_matrixpool.h:268
namespace f4m_14214d520 {
extern uint8_t DAT_143872fd3[];

int64_t MatrixPoolImpl_EntryHandle_GetUserDataPtr(int64_t *argument1)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(DAT_143872fd3)[(uint64_t)(*(uint8_t *)(*argument1 + 0xf) & 0xf) * 5] << 4)
         + 0x10 + *argument1;
}
}   // namespace f4m_14214d520

// @f4 0x14214d540
// Scaleform::Render::ComplexMesh::GetVertexMatrix   render_primitive.h:1202
namespace f4m_14214d550 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};


void* Render_ComplexMesh_GetVertexMatrix(Object* apArg1)
{
    return &apArg1->md0;
}
}   // namespace f4m_14214d550

// @f4 0x14214d550
// Scaleform::Render::HAL::GetViewportScaling   render_hal.h:690
namespace f4m_14214d560 {
float Render_HAL_GetViewportScaling()
{
    return -1.0f;
}
}   // namespace f4m_14214d560

// @f4 0x14214d560
// Scaleform::Render::MatrixPoolImpl::HMatrix::Has3D   render_matrixpool.h:403
namespace f4m_14214d570 {
// Scaleform's pooled matrix handles: an HMatrix is a thin handle that reaches the
// pooled matrix block through an EntryHandle, and the block records its own format.

namespace Scaleform {
namespace Render {

class MatrixPoolImpl
{
public:
    // A pooled matrix block. The coefficients fill the block up to the format
    // byte; bit 4 of that byte marks a transform that carries a 3D row.
    struct Entry
    {
        uint8_t Payload[15];    // +0x00: matrix coefficients
        uint8_t Flags;          // +0x0F: block format bits
    };

    // Handle kept by an HMatrix while it owns a pooled block.
    struct EntryHandle
    {
        Entry* pEntry;          // +0x00
    };

    // Common base of the matrix handle variants; contributes no storage.
    class HMatrixConstants
    {
    };

    class HMatrix : public HMatrixConstants
    {
    public:
        EntryHandle* pHandle;   // +0x00

        bool Has3D() const;
    };
};

}
}

// src: PC_PDB_2019 0x14214d570
bool Scaleform::Render::MatrixPoolImpl::HMatrix::Has3D() const
{
    return (pHandle->pEntry->Flags >> 4) & 1;
}
}   // namespace f4m_14214d570

// @f4 0x14214d580
// Scaleform::Render::Rect<int>::Height   render_types2d.h:447
namespace f4m_14214d590 {
// src: PC_PDB_2019 0x14214d590

namespace Scaleform
{
namespace Render
{

template<class T>
class RectData
{
public:
    T x1;   // 0x00
    T y1;   // 0x04
    T x2;   // 0x08
    T y2;   // 0x0c
};

template<class T>
class Rect : public RectData<T>
{
public:
    T Height() const;
};

template<>
int Rect<int>::Height() const
{
    return this->y2 - this->y1;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_14214d590

// @f4 0x14214d590
// Scaleform::Render::D3D1x::HAL::InitHAL   d3d1x_hal.cpp:66
namespace f4m_14214d5a0 {
struct Interface_142147d80;
struct Object1478a0_1421478a0;

struct Hal_14214d5a0;
struct Device_14214d5a0;
struct Context_14214d5a0;
struct ShaderManager_14214d5a0;
struct MeshCache_14214d5a0;
struct RenderSync_14214d5a0;
struct TextureManager_14214d5a0;
struct Factory_14214d5a0;

extern Context_14214d5a0* D3D1x_RenderEvent_pContext;
extern Object1478a0_1421478a0* Scaleform_Memory_pGlobalHeap;

struct HalVTable_14214d5a0 {
    uint8_t unk00[8];                                        
    bool (*unk08)(Hal_14214d5a0*);                           
    uint8_t unk10[0xc0];                                     
    bool (*unkD0)(Hal_14214d5a0*);                           
    uint8_t unkD8[0x230];                                    
    void (*unk308)(Hal_14214d5a0*);                          
};

struct DeviceVTable_14214d5a0 {
    uint8_t unk00[8];                                        
    void (*unk08)(Device_14214d5a0*);                        
    void (*unk10)(Device_14214d5a0*);                        
    uint8_t unk18[0x128];                                    
    void (*unk140)(Device_14214d5a0*, Context_14214d5a0**);   
};

struct ContextVTable_14214d5a0 {
    uint8_t unk00[8];                                        
    void (*unk08)(Context_14214d5a0*);                        
    void (*unk10)(Context_14214d5a0*);                        
};

struct FactoryVTable_14214d5a0 {
    uint8_t unk00[0x70];                                     
    void* (*unk70)(Factory_14214d5a0*, Hal_14214d5a0*, uint32_t, uint32_t*); 
};

struct Device_14214d5a0 {
    DeviceVTable_14214d5a0* vtable;                          
};

struct Context_14214d5a0 {
    ContextVTable_14214d5a0* vtable;                         
};

struct Factory_14214d5a0 {
    FactoryVTable_14214d5a0* vtable;                         
};

struct ShaderManager_14214d5a0 {
    uint8_t unk00[0x38330];                                  
};

struct MeshCache_14214d5a0 {
    uint8_t unk00[0x220];                                    
};

struct RenderSync_14214d5a0 {
    uint8_t unk00[0xf0];                                     
};

struct Hal_14214d5a0 {
    HalVTable_14214d5a0* vtable;                             
    uint8_t unk08[8];                                        
    uint32_t flags;                                          
    uint8_t unk14[0x64];                                     
    void* unk78;                                             
    uint8_t unk80[0x20];                                     
    void* unkA0;                                             
    uint8_t unkA8[0x2b0];                                    
    ShaderManager_14214d5a0 shaderManager;                   
    Device_14214d5a0* device;                                
    Context_14214d5a0* context;                              
    uint8_t unk38698[0x10];                                  
    MeshCache_14214d5a0 meshCache;                           
    RenderSync_14214d5a0 renderSync;                         
    TextureManager_14214d5a0* textureManager;                
};

struct Params_14214d5a0 {
    uint8_t unk00[0x10];                                     
    void* unk10;                                             
    TextureManager_14214d5a0* textureManager;                
    void* unk20;                                             
    uint8_t unk28[8];                                        
    Device_14214d5a0* device;                                
    Context_14214d5a0* context;                              
};

bool D3D1x_RenderSync_SetDevice(RenderSync_14214d5a0* sync, Device_14214d5a0* device, Context_14214d5a0* context);
bool D3D1x_HAL_createBlendStates(Hal_14214d5a0* hal);
bool D3D1x_HAL_createDepthStencilStates(Hal_14214d5a0* hal);
bool D3D1x_HAL_createRasterStates(Hal_14214d5a0* hal);
bool D3D1x_HAL_createConstantBuffers(Hal_14214d5a0* hal);
bool D3D1x_ShaderManager_Initialize(ShaderManager_14214d5a0* manager, Hal_14214d5a0* hal);
bool D3D1x_MeshCache_Initialize(MeshCache_14214d5a0* cache, Device_14214d5a0* device, Context_14214d5a0* context, ShaderManager_14214d5a0* manager);
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(Interface_142147d80*);
TextureManager_14214d5a0* D3D1x_TextureManager_ctor(TextureManager_14214d5a0* self, Device_14214d5a0* device, Context_14214d5a0* context, void* unk, void* queue, void* cache);
void D3D1x_MeshCache_Reset(MeshCache_14214d5a0* cache);
void D3D1x_ShaderManager_Reset(ShaderManager_14214d5a0* manager);
void* RBGenericImpl_RenderBufferManager_ctor(void* object, uint32_t count, uint64_t flags, uint32_t mode);
void Render_HAL_notifyHandlers(Hal_14214d5a0* hal, uint32_t mode);

bool D3D1x_HAL_InitHAL(Hal_14214d5a0* hal, const Params_14214d5a0* params)
{
    Device_14214d5a0* device;
    Context_14214d5a0* context;
    TextureManager_14214d5a0* textureManager;
    void* cache;
    uint32_t allocFlags;

    if (!hal->vtable->unk08(hal))
        return false;

    device = params->device;
    if (!device)
        return false;
    hal->device = device;

    context = params->context;
    if (!context)
        device->vtable->unk140(device, &context);
    hal->context = context;
    D3D1x_RenderEvent_pContext = context;

    context->vtable->unk08(context);
    hal->device->vtable->unk08(hal->device);
    hal->context->vtable->unk08(hal->context);

    if (!D3D1x_RenderSync_SetDevice(&hal->renderSync, hal->device, hal->context)) {
        hal->vtable->unk308(hal);
        return false;
    }

    if (!D3D1x_HAL_createBlendStates(hal))
        goto cleanup;
    if (!D3D1x_HAL_createDepthStencilStates(hal))
        goto cleanup;
    if (!D3D1x_HAL_createRasterStates(hal))
        goto cleanup;
    if (!D3D1x_HAL_createConstantBuffers(hal))
        goto cleanup;
    if (!D3D1x_ShaderManager_Initialize(&hal->shaderManager, hal))
        goto cleanup;
    if (!D3D1x_MeshCache_Initialize(&hal->meshCache, hal->device, hal->context, &hal->shaderManager))
        goto cleanup;

    textureManager = params->textureManager;
    if (textureManager) {
        Scaleform_RefCountImpl_AddRef(textureManager);
        if (hal->textureManager)
            Scaleform_RefCountImpl_Release((Interface_142147d80*)hal->textureManager);
        hal->textureManager = textureManager;
    } else {
        allocFlags = 0x48;
        void* memory = (*reinterpret_cast<Factory_14214d5a0**>(&Scaleform_Memory_pGlobalHeap))->vtable->unk70((*reinterpret_cast<Factory_14214d5a0**>(&Scaleform_Memory_pGlobalHeap)), hal, 0x228, &allocFlags);
        textureManager = memory ? D3D1x_TextureManager_ctor((TextureManager_14214d5a0*)memory, hal->device, hal->context,
                                                params->unk10, hal->unk78, 0) : 0;
        if (hal->textureManager)
            Scaleform_RefCountImpl_Release((Interface_142147d80*)hal->textureManager);
        hal->textureManager = textureManager;
        if (!textureManager) {
            D3D1x_MeshCache_Reset(&hal->meshCache);
            D3D1x_ShaderManager_Reset(&hal->shaderManager);
        }
    }

    cache = params->unk20;
    if (cache) {
        Scaleform_RefCountImpl_AddRef(cache);
        if (hal->unkA0)
            Scaleform_RefCountImpl_Release((Interface_142147d80*)hal->unkA0);
        hal->unkA0 = params->unk20;
    } else {
        allocFlags = 0x48;
        void* memory = (*reinterpret_cast<Factory_14214d5a0**>(&Scaleform_Memory_pGlobalHeap))->vtable->unk70((*reinterpret_cast<Factory_14214d5a0**>(&Scaleform_Memory_pGlobalHeap)), hal, 0xb8, &allocFlags);
        cache = memory ? RBGenericImpl_RenderBufferManager_ctor(memory, 1, (uint64_t)-1, 0) : 0;
        if (hal->unkA0)
            Scaleform_RefCountImpl_Release((Interface_142147d80*)hal->unkA0);
        hal->unkA0 = cache;
        if (!cache || !hal->vtable->unkD0(hal)) {
            hal->vtable->unk308(hal);
            return false;
        }
    }

    if (!hal->textureManager)
        goto cleanup;
    if (!hal->unkA0)
        goto cleanup;
    hal->flags |= 1;
    Render_HAL_notifyHandlers(hal, 0);
    return true;

cleanup:
    hal->device->vtable->unk10(hal->device);
    hal->context->vtable->unk10(hal->context);
    hal->device = 0;
    hal->context = 0;
    return false;
}
}   // namespace f4m_14214d5a0

// @f4 0x14214d8c0
// Scaleform::Render::FenceWrapperList::Initialize   render_sync.h:242
namespace f4m_14214d8d0 {
// src: PC_PDB_2019 0x14214d8d0
// Pre-allocates ReservePoolSize FenceWrapper nodes and appends them to WrapperList.

namespace Scaleform
{
    namespace Render
    {
        struct FenceWrapper
        {
            uint64_t pad00;
            uint64_t pad08;
            FenceWrapper* pPrev;
            FenceWrapper* pNext;
        };

        struct FenceWrapperNodeList
        {
            FenceWrapper* pPrev;
            FenceWrapper* pNext;

            void PushBack(FenceWrapper* p)
            {
                p->pPrev = pPrev;
                p->pNext = reinterpret_cast<FenceWrapper*>(reinterpret_cast<uint8_t*>(this) - 0x10);
                pPrev->pNext = p;
                pPrev = p;
            }
        };

        class FenceWrapperList
        {
        public:
            virtual ~FenceWrapperList();
            virtual void Initialize();
            virtual void Shutdown();
            virtual FenceWrapper* allocWrapper();

            FenceWrapperNodeList WrapperList;
            unsigned int ReservePoolSize;
        };

        void FenceWrapperList::Initialize()
        {
            for (unsigned int i = 0; i < ReservePoolSize; ++i)
            {
                WrapperList.PushBack(allocWrapper());
            }
        }
    }
}
}   // namespace f4m_14214d8d0

// @f4 0x14214d950
// Scaleform::Render::ProfileViews::IsBlendCachingEnabled   render_profiler.h:249
namespace f4m_14214d960 {
// Constant affirmative answer for the interior-cell world location query.
bool Render_ProfileViews_IsBlendCachingEnabled()
{
    return true;
}
}   // namespace f4m_14214d960

// @f4 0x14214d960
// Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderPair>::IsBuiltinUniform   render_shader.h:275
namespace f4m_14214d970 {
extern uint8_t D3D1x_Uniform_UniformFlags[];

uint32_t Render_ShaderInterfaceBase_IsBuiltinUniform(uint32_t index)
{
    return D3D1x_Uniform_UniformFlags[index] & 1;
}
}   // namespace f4m_14214d970

// @f4 0x14214d980
// Scaleform::Render::ProfileModifier::IsCxformChanged   render_profiler.h:85
namespace f4m_14214d990 {
// Constant affirmative answer for the interior-cell world location query.
bool Render_ProfileModifier_IsCxformChanged()
{
    return true;
}
}   // namespace f4m_14214d990

// @f4 0x14214d990
// Scaleform::Render::ProfileViews::IsCxformChanged   render_profiler.h:257
namespace f4m_14214d9a0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_ProfileViews_IsCxformChanged()
{
    return false;
}
}   // namespace f4m_14214d9a0

// @f4 0x14214d9a0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::Has   sf_hash.h:1238
namespace f4m_14214d9b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEmpty(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_14214d9b0

// @f4 0x14214d9b0
// Scaleform::List<Scaleform::Render::FenceFrame,Scaleform::Render::FenceFrame>::IsEmpty   sf_list.h:151
namespace f4m_14214d9c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_List_IsEmpty(Object* apArg1)
{
    return ((void*)apArg1->m8 == (void*)apArg1);
}
}   // namespace f4m_14214d9c0

// @f4 0x14214d9c0
// Scaleform::List<Scaleform::Render::FenceWrapper,Scaleform::Render::FenceWrapper>::IsEmpty   sf_list.h:151
namespace f4m_14214d9d0 {
namespace Scaleform {
namespace Render {
class FenceWrapper;
}

template <class T, class S = T>
class ListNode {
public:
    ListNode* pPrev;   // +0x00
    ListNode* pNext;   // +0x08
};

// A circular list: the root node is embedded in the list object.
template <class T, class S = T>
class List {
public:
    bool IsEmpty() const;

private:
    ListNode<T, S> Root;   // +0x00
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14214d9d0
template <class T, class S>
bool Scaleform::List<T, S>::IsEmpty() const
{
    return Root.pNext == (this ? (Scaleform::ListNode<T, S>*)this - 1 : 0);
}

template bool Scaleform::List<Scaleform::Render::FenceWrapper, Scaleform::Render::FenceWrapper>::IsEmpty() const;
}   // namespace f4m_14214d9d0

// @f4 0x14214d9e0
// Scaleform::Render::D3D1x::FenceWrapper::IsFencePending   d3d1x_sync.h:76
namespace f4m_14214d9f0 {
namespace Scaleform
{
    template<class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class FenceWrapper
        {
        public:
            virtual ~FenceWrapper();

            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
        };

        namespace D3D1x
        {
            class FenceWrapper : public Render::FenceWrapper
            {
            public:
                bool IsFencePending();

                Ptr<ID3D11DeviceContext> pDeviceContext;
                Ptr<ID3D11Query>         pQuery;
            };

            // The query's data is not ready (S_FALSE) while the GPU has not reached the fence.
            // src: PC_PDB_2019 0x14214d9f0
            bool FenceWrapper::IsFencePending()
            {
                return pDeviceContext->GetData(pQuery.GetPtr(), 0, 0, D3D11_ASYNC_GETDATA_DONOTFLUSH) != S_OK;
            }
        }
    }
}
}   // namespace f4m_14214d9f0

// @f4 0x14214da10
// Scaleform::Render::ProfileViews::IsFilterCachingEnabled   render_profiler.h:248
namespace f4m_14214da20 {
// Constant affirmative answer for the interior-cell world location query.
bool Render_ProfileViews_IsFilterCachingEnabled()
{
    return true;
}
}   // namespace f4m_14214da20

// @f4 0x14214da20
// Scaleform::Render::HAL::IsInitialized   render_hal.h:289
namespace f4m_14214da30 {
// src: PC_PDB_2019 0x14214da30

namespace Scaleform
{
namespace Render
{

class HAL
{
public:
    virtual bool IsInitialized() const;

private:
    __int64 unk08;          // 0x08
    unsigned int HALState;  // 0x10
};

bool HAL::IsInitialized() const
{
    return (HALState & 1) != 0;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_14214da30

// @f4 0x14214da30
// Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::IsMovable   sf_allocator.h:381
namespace f4m_14214da40 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable()
{
    return true;
}
}   // namespace f4m_14214da40

// @f4 0x14214da40
// Scaleform::ConstructorMov<Scaleform::Render::HAL::RenderTargetEntry>::IsMovable   sf_allocator.h:381
namespace f4m_14214da50 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_2()
{
    return true;
}
}   // namespace f4m_14214da50

// @f4 0x14214da50
// Scaleform::List<Scaleform::Render::HALNotify,Scaleform::Render::HALNotify>::IsNull   sf_list.h:154
namespace f4m_14214da60 {
// src: PC_PDB_2019 0x14214da60

struct MovieDefRootNode
{
    void* m_pValue; // 0x00
};

// A list node wrapper: the node it wraps sits just before the list object.
class List
{
public:
    bool Scaleform_List_IsNull(MovieDefRootNode const* pNode) const;
};

// Whether the given node is the one this list object carries.
bool List::Scaleform_List_IsNull(MovieDefRootNode const* pNode) const
{
    return pNode == (this ? reinterpret_cast<MovieDefRootNode const*>(this) - 1 : 0);
}
}   // namespace f4m_14214da60

// @f4 0x14214da70
// Scaleform::Render::D3D1x::RenderSync::IsPending   d3d1x_sync.h:229
namespace f4m_14214da80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

enum FenceType
{
};

class FenceFrame
{
public:
    uint8_t unknown000[0x20];
    void* unknown020;
    void* unknown028;
};

namespace D3D1x {

class FenceManager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual uint32_t unknown0e8(void* argument, uint8_t second, uint8_t third, uint32_t fourth);
};

struct Fence
{
    uint8_t unknown000[0x20];
    FenceManager* unknown020;
    void* unknown028;
};

struct List
{
    List* unknown000;
    List* unknown008;
};

class RenderSync
{
public:
    uint8_t unknown000[0x10];
    List unknown010;
    uint8_t unknown020[0x88];
    uint64_t unknown0a8;
};

bool D3D1x_RenderSync_IsPending(RenderSync* object, FenceType type, uint64_t index, const FenceFrame& frame)
{
    if (index == 0)
        return false;
    List* list = &object->unknown010;
    if (list->unknown008 == list)
        return false;
    if (index == object->unknown0a8)
        return true;
    Fence* fence = (Fence*)index;
    FenceManager* manager = fence->unknown020;
    void* argument = fence->unknown028;
    uint32_t flag = 1;
    return manager->unknown0e8(argument, 0, 0, flag) != 0;
}

}
}
}
}   // namespace f4m_14214da80

// @f4 0x14214dad0
// Scaleform::Render::HAL::IsPrepassRequired   render_hal.h:399
namespace f4m_14214dae0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_HAL_IsPrepassRequired()
{
    return false;
}
}   // namespace f4m_14214dae0

// @f4 0x14214dae0
// Scaleform::Render::D3D1x::HAL::IsRasterModeSupported   d3d1x_hal.cpp:444
namespace f4m_14214daf0 {
// src: PC_PDB_2019 0x14214daf0

namespace Scaleform
{
namespace Render
{

class HAL
{
public:
    // Raster modes the renderer distinguishes; the D3D1x backend rejects the third one.
    enum RasterModeType
    {
        RasterMode_None     = 0,
        RasterMode_Line     = 1,
        RasterMode_LineAA   = 2,
        RasterMode_Triangle = 3
    };
};

namespace D3D1x
{

class HAL : public Scaleform::Render::HAL
{
public:
    virtual bool IsRasterModeSupported(Scaleform::Render::HAL::RasterModeType mode) const;
};

bool HAL::IsRasterModeSupported(Scaleform::Render::HAL::RasterModeType mode) const
{
    return mode != RasterMode_LineAA;
}

}   // namespace D3D1x
}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_14214daf0

// @f4 0x14214daf0
// Scaleform::Render::HAL::IsRasterModeSupported   render_hal.h:563
namespace f4m_14214db00 {
// Constant affirmative answer for the interior-cell world location query.
bool Render_HAL_IsRasterModeSupported()
{
    return true;
}
}   // namespace f4m_14214db00

// @f4 0x14214db00
// Scaleform::Render::D3D1x::RenderSync::KickOffFences   d3d1x_sync.h:206
namespace f4m_14214db10 {
// Empty stub: returns immediately without touching any state.
void D3D1x_RenderSync_KickOffFences() {
}
}   // namespace f4m_14214db10

// @f4 0x14214db10
// Scaleform::Render::D3D1x::HAL::MapVertexFormat   d3d1x_hal.h:195
namespace f4m_14214db20 {
struct Object;

struct Object
{
    uint8_t pad0[0x358];
    unsigned char m358; // +0x358
};

void D3D1x_ShaderManager_MapVertexFormat(void*);

void D3D1x_HAL_MapVertexFormat(Object* apArg1)
{
    D3D1x_ShaderManager_MapVertexFormat(&apArg1->m358);
}
}   // namespace f4m_14214db20

// @f4 0x14214db20
// Scaleform::Render::MeshCacheItem::MoveToCacheListFront   render_meshcache.h:316
namespace f4m_14214db30 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshCache.h, MeshCacheItem::MoveToCacheListFront
// src: PC_PDB_2019 0x14214db30

typedef size_t UPInt;

namespace Scaleform {
namespace Render {

enum MeshCacheListType
{
    MCL_Uncached,
    MCL_InFlight,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount
};

class MeshCacheListSet;

class MeshCacheItem {
public:
    MeshCacheItem* pPrev;
    MeshCacheItem* pNext;
    MeshCacheListSet* pCacheList;
    MeshCacheListType ListType;
    unsigned int Type;
    uint64_t unk20, unk28, unk30, unk38;
    UPInt AllocSize;
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<MeshCacheItem*>(~UPInt(0));
        pNext = reinterpret_cast<MeshCacheItem*>(~UPInt(0));
    }
    void MoveToCacheListFront(MeshCacheListType list);
};

class MeshCacheListRoot {
public:
    MeshCacheItem* RootPrev;
    MeshCacheItem* RootNext;
    UPInt Size;
    void PushFront(MeshCacheItem* p)
    {
        p->pNext = RootNext;
        p->pPrev = (MeshCacheItem*)this;
        RootNext->pPrev = p;
        RootNext = p;
    }
};

class MeshCacheListSet {
public:
    void* pCache;
    MeshCacheListRoot Slots[MCL_ItemCount];
    void PushFront(MeshCacheListType type, MeshCacheItem* p)
    {
        p->ListType = type;
        Slots[type].PushFront(p);
        Slots[type].Size += p->AllocSize;
    }
    void RemoveNode(MeshCacheItem* p)
    {
        p->RemoveNode();
        Slots[p->ListType].Size -= p->AllocSize;
    }
};

void MeshCacheItem::MoveToCacheListFront(MeshCacheListType list)
{
    pCacheList->RemoveNode(this);
    pCacheList->PushFront(list, this);
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_14214db30

// @f4 0x14214dba0
// Scaleform::ArrayConstPolicy<0,8,1>::NeverShrinking   sf_array.h:66
namespace f4m_14214dbb0 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ArrayConstPolicy_NeverShrinking()
{
    return true;
}
}   // namespace f4m_14214dbb0

// @f4 0x14214dbb0
// Scaleform::Render::Rect<int>::Offset   render_types2d.h:471
namespace f4m_14214dbc0 {
namespace Scaleform { namespace Render {
template <class T>
struct RectData {
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T> {
public:
    Rect& Offset(T x, T y);
};
}}

// src: PC_PDB_2019 0x14214dbc0
template <>
Scaleform::Render::Rect<int>& Scaleform::Render::Rect<int>::Offset(int x, int y) {
    this->x1 += x;
    this->x2 += x;
    this->y1 += y;
    this->y2 += y;
    return *this;
}
}   // namespace f4m_14214dbc0

// @f4 0x14214dbd0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> > >::PopBack   sf_array.h:519
namespace f4m_14214dbe0 {
void Scaleform_ArrayDataBase_ResizeNoConstruct(void* self, void* arg, uint64_t count);

struct Element32_14214dbe0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ArrayOwner_14214dbe0 {
    Element32_14214dbe0* data;
    uint64_t size;
};

void Scaleform_ArrayBase_PopBack(ArrayOwner_14214dbe0* owner, uint64_t newSize)
{
    uint64_t oldSize = owner->size;
    uint64_t removed = oldSize - newSize;

    Scaleform_ArrayDataBase_ResizeNoConstruct(owner, owner, removed);

    if (removed > oldSize) {
        Element32_14214dbe0* element = &owner->data[oldSize];
        uint64_t count = removed - oldSize;
        if (count != 0) {
            do {
                if (element != 0) {
                    element->unk00 = 0;
                    element->unk08 = 0;
                    element->unk10 = 0;
                }
                ++element;
            } while (--count != 0);
        }
    }
}
}   // namespace f4m_14214dbe0

// @f4 0x14214dc40
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> > >::PopBack   sf_array.h:519
namespace f4m_14214dc50 {
struct Container_14214f5a0;

struct Container_14214dc50 {
    void* data;          
    uint64_t count;      
};
void Scaleform_ArrayDataBase_ResizeNoConstruct_2(Container_14214f5a0*,Container_14214f5a0*,uint64_t);
void Scaleform_ConstructorMov_ConstructArray(void* element, uint64_t count);

void Scaleform_ArrayBase_PopBack_2(Container_14214dc50* container, uint64_t newCount)
{
    uint64_t oldCount = container->count;
    uint64_t removed = oldCount - newCount;

    Scaleform_ArrayDataBase_ResizeNoConstruct_2((Container_14214f5a0*)container, (Container_14214f5a0*)container, removed);

    if (removed > oldCount)
    {
        uint64_t extra = removed - oldCount;
        void* element = reinterpret_cast<char*>(container->data) + oldCount * 0x310;
        Scaleform_ConstructorMov_ConstructArray(element, extra);
    }
}
}   // namespace f4m_14214dc50
