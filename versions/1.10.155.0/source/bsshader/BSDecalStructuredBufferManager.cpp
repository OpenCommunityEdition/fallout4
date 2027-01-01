#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1428dd760
// BSDecalStructuredBufferManager::AcquireBuffers   bsdecalstructuredbuffermanager.cpp:93
namespace f4m_1428dd770 {
namespace BSGraphics
{
    class StructuredBuffer;

    class Renderer
    {
    public:
        StructuredBuffer* CreateStructuredBuffer(unsigned int auiElementSize, unsigned int auiElements, bool abUnorderedAccess, bool abReadBack, const void* apData, bool abShaderResource, bool abDynamic);
        void UpdateStructuredBuffer(StructuredBuffer* apBuffer, const void* apData, unsigned int auiElementSize, unsigned int auiElements);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSDecalStructuredBufferManager
{
public:
    struct DecalBuffersDesc
    {
        uint32_t InputBufferElementSize;   // +0x0
        uint32_t OutputBufferElementSize;  // +0x4
        uint32_t ElementCount;             // +0x8
        const void* pInputData;            // +0x10
    };

    void AcquireBuffers(const DecalBuffersDesc& arDesc, BSGraphics::StructuredBuffer** apInputBuffer, BSGraphics::StructuredBuffer** apOutputBuffer);

private:
    void CheckBuffers(unsigned int auiElementCount);

    BSGraphics::StructuredBuffer* pInputBuffer[2];  // +0x0
    BSGraphics::StructuredBuffer* pOutputBuffer;    // +0x10
    uint32_t BufferSize;                            // +0x18
    uint32_t AverageSize;                           // +0x1c
    uint32_t RemainingFrameCount;                   // +0x20
    uint32_t BufferIndex;                           // +0x24
};

// src: PC_PDB_2019 0x1428dd770
void BSDecalStructuredBufferManager::AcquireBuffers(const DecalBuffersDesc& arDesc, BSGraphics::StructuredBuffer** apInputBuffer, BSGraphics::StructuredBuffer** apOutputBuffer)
{
    CheckBuffers(arDesc.ElementCount);
    uint32_t uiSize = BufferSize;

    pInputBuffer[BufferIndex] = (pInputBuffer[BufferIndex] == nullptr) ? BSGraphics_gRenderer.CreateStructuredBuffer(arDesc.InputBufferElementSize, uiSize, false, false, (uiSize != arDesc.ElementCount) ? nullptr : arDesc.pInputData, true, true) : pInputBuffer[BufferIndex];
    if (arDesc.pInputData && pInputBuffer[BufferIndex])
    {
        BSGraphics_gRenderer.UpdateStructuredBuffer(pInputBuffer[BufferIndex], arDesc.pInputData, arDesc.InputBufferElementSize, arDesc.ElementCount);
    }

    pOutputBuffer = pOutputBuffer ? pOutputBuffer : BSGraphics_gRenderer.CreateStructuredBuffer(arDesc.OutputBufferElementSize, uiSize, true, false, nullptr, true, false);

    *apInputBuffer = pInputBuffer[BufferIndex];
    *apOutputBuffer = pOutputBuffer;
}
}   // namespace f4m_1428dd770

// @f4 0x1428dd870
// BSDecalStructuredBufferManager::ReleaseBuffers   bsdecalstructuredbuffermanager.cpp:133
namespace f4m_1428dd880 {
struct Object_1428dd880 {
    char pad00[0x24];
    uint32_t parity;  // 24
};

// Flips the low bit of the counter at +0x24.
void BSDecalStructuredBufferManager_ReleaseBuffers(Object_1428dd880* object)
{
    object->parity = (object->parity - 1) & 1;
}
}   // namespace f4m_1428dd880

// @f4 0x1428dd890
// BSDecalStructuredBufferManager::InvalidateBuffers   bsdecalstructuredbuffermanager.cpp:70
namespace f4m_1428dd8a0 {
extern int BSGraphics_gRenderer;

void BSGraphics_Renderer_DecRef(void* manager, void* handle);

struct HandleOwner_1428dd8a0 {
    void* handles[2];
    void* extra;
};

void BSDecalStructuredBufferManager_InvalidateBuffers(HandleOwner_1428dd8a0* owner)
{
    void** slot = owner->handles;
    uint64_t remaining = 2;
    while (remaining != 0)
    {
        void* handle = *slot;
        if (handle != 0)
        {
            BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, handle);
            *slot = 0;
        }
        ++slot;
        --remaining;
    }

    void* extra = owner->extra;
    if (extra != 0)
    {
        BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, extra);
        owner->extra = 0;
    }
}
}   // namespace f4m_1428dd8a0

// @f4 0x1428dd910
// BSDecalStructuredBufferManager::BSDecalStructuredBufferManager   bsdecalstructuredbuffermanager.cpp:27
namespace f4m_1428dd920 {
uint64_t * BSDecalStructuredBufferManager_ctor(uint64_t *argument1)



{

  *(uint32_t *)(argument1 + 3) = 100;

  *(uint32_t *)((int64_t)argument1 + 0x1c) = 100;

  argument1[2] = 0;

  argument1[4] = 0x78;

  *argument1 = 0;

  argument1[1] = 0;

  return argument1;

}
}   // namespace f4m_1428dd920

// @f4 0x1428dd940
// BSDecalStructuredBufferManager::~BSDecalStructuredBufferManager   bsdecalstructuredbuffermanager.cpp:37
namespace f4m_1428dd950 {
void BSDecalStructuredBufferManager_InvalidateBuffers();

void BSDecalStructuredBufferManager_dtor(void)
{
    BSDecalStructuredBufferManager_InvalidateBuffers();
    return;
}
}   // namespace f4m_1428dd950

// @f4 0x1428dd950
// BSDecalStructuredBufferManager::UpdateInputBuffer   bsdecalstructuredbuffermanager.cpp:122
namespace f4m_1428dd960 {
extern char BSGraphics_gRenderer[];
struct Object_1428dd960 {
    void* targets[4];  // 00
    char pad20[4];
    uint32_t index;    // 24
};
void BSGraphics_Renderer_UpdateStructuredBuffer(void* renderer, void* target, void* data, uint32_t a, uint32_t b);

// Hands the data to the renderer at 0x1461e0900 for the current target, when both exist.
void BSDecalStructuredBufferManager_UpdateInputBuffer(Object_1428dd960* object, uint32_t a, uint32_t b, void* data)
{
    void* target = object->targets[object->index];
    if (target && data) {
        BSGraphics_Renderer_UpdateStructuredBuffer(BSGraphics_gRenderer, target, data, a, b);
    }
}
}   // namespace f4m_1428dd960

// @f4 0x1428dd990
// BSDecalStructuredBufferManager::CheckBuffers   bsdecalstructuredbuffermanager.cpp:46
namespace f4m_1428dd9a0 {
struct HandleOwner_1428dd8a0
{
    uint8_t unk00[0x18];   
    uint32_t unk18;        
    uint32_t unk1c;        
    uint32_t unk20;        
};

void BSDecalStructuredBufferManager_InvalidateBuffers(HandleOwner_1428dd8a0* buffer);

void BSDecalStructuredBufferManager_CheckBuffers(HandleOwner_1428dd8a0* buffer, uint32_t amount)
{
    uint32_t pos = buffer->unk18;
    if (amount > pos)
    {
        BSDecalStructuredBufferManager_InvalidateBuffers(buffer);
        uint32_t block = buffer->unk1c;
        uint32_t remainder = amount % block;
        buffer->unk20 = 0x78;
        buffer->unk18 = amount + (block - remainder);
        return;
    }

    uint32_t block = buffer->unk1c;
    if (pos > block && amount < pos - block)
    {
        if (--buffer->unk20 != 0)
            return;
        BSDecalStructuredBufferManager_InvalidateBuffers(buffer);
        buffer->unk18 -= buffer->unk1c;
    }
    buffer->unk20 = 0x78;
}
}   // namespace f4m_1428dd9a0

// @f4 0x1428dda20
// <lambda_fce800ae4c696762457764af6eb93800>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428dda30 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fce800ae_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428dda30

// @f4 0x1428ddab0
// <lambda_8e37d6c12611c11aa6aa91e97f329f28>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428ddac0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8e37d6c1_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428ddac0

// @f4 0x1428ddad0
// <lambda_8e37d6c12611c11aa6aa91e97f329f28>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428ddae0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_8e37d6c1(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428ddae0

// @f4 0x142b502e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b502f0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142b502f0

// @f4 0x142c0bc10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c0bc20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142c0bc20
