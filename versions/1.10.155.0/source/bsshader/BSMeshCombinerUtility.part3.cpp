#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>
#include <windows.h>

// @f4 0x14285a080
// BSMeshCombinerUtility::TryScrapAlloc   bsmeshcombinerutility.cpp:17
namespace f4m_14285a090 {
void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* allocator, size_t size, size_t alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Allocates sixteen-byte aligned memory: small sizes come from the pool's allocator, large ones directly from the pool.
void* BSMeshCombinerUtility_TryScrapAlloc(uint32_t size)
{
    if (size < 0x100000) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), size, 16);
    }
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_14285a090

// @f4 0x14285a110
// BSMeshCombinerUtility::TryScrapFree   bsmeshcombinerutility.cpp:29
namespace f4m_14285a120 {
class ScrapHeap;

class MemoryManager
{
public:
	ScrapHeap* GetThreadScrapHeap();
	void Deallocate(void* memory, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
bool ScrapHeap_IsHeapOf(ScrapHeap* heap, void* block);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

inline MemoryManager* GetManager_14285a120()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return &DAT_1438cc980;
}

void BSMeshCombinerUtility_TryScrapFree(void* block)
{
	if (ScrapHeap_IsHeapOf(GetManager_14285a120()->GetThreadScrapHeap(), block))
		ScrapHeap_Deallocate(GetManager_14285a120()->GetThreadScrapHeap(), block);
	else
		GetManager_14285a120()->Deallocate(block, true);
}
}   // namespace f4m_14285a120

// @f4 0x14285a1d0
// BSMeshCombinerUtility::CopyVertexBuffer   bsmeshcombinerutility.cpp:63
namespace f4m_14285a1e0 {
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
struct ID3D11Query;
class BSEventFlag;

namespace BSGraphics
{
	class Buffer;

	class VertexBuffer;

	class StructuredBuffer
	{
	public:
		ID3D11Buffer*              pBuffer;
		ID3D11ShaderResourceView*  pShaderResource;
		ID3D11UnorderedAccessView* pUnorderedAccess;
		ID3D11Buffer*              pReadBackBuffer;
		ID3D11Query*               pQuery;
		BSEventFlag*               pRequestEventToWait;
		unsigned int               PendingRequests;
		unsigned int               uiElements;
		unsigned int               uiRefCount;
	};

	// Per-thread render context (class name from the symbol map, Context::Context at 0x141d09960).
	// Only the first field is used here.
	struct Context
	{
		void* pUnknown00;   // meaning unknown; when set the thread does not take the renderer lock
	};

	class Renderer
	{
	public:
		void CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer* apBuffer);
		void SetComputeConstants(unsigned char* apData, unsigned int auiSize);
		void ClearComputeShader();
		void ClearBufferUAVSRV(VertexBuffer* apBuffer);
	};
}

class BSComputeShader
{
public:
	virtual ~BSComputeShader();
	virtual void UnknownVirtual08();   // placeholder, not used here
	virtual void Run(unsigned int auiTechnique, unsigned int auiX, unsigned int auiY, unsigned int auiZ);
};

class BSMeshCombinerUtility
{
public:
	struct VBCopyConstantBuffer
	{
		unsigned int DstDescOffset;
		unsigned int SrcDescSize;
		unsigned int DstDescSize;
		unsigned int ShapeId;
		unsigned int VertexOffset;
		unsigned int VertCount;
		unsigned int pad[2];   // pdb: real padding to 32 bytes for the constant buffer
	};

	static void CopyVertexBuffer(BSGraphics::VertexBuffer* apSrc, BSGraphics::VertexBuffer* apDst, VBCopyConstantBuffer& arConstantBuffer, BSGraphics::StructuredBuffer* apShapeIds);
};

void BSGraphics_Renderer_Lock(BSGraphics::Renderer* apRenderer);   // pdb: BSGraphics::Renderer::Unlock (enters the renderer lock)
void BSGraphics_Renderer_Unlock(BSGraphics::Renderer* apRenderer);   // pdb: BSGraphics::Renderer::Unlock
void BSGraphics_Renderer_CSSetBufferUAV(BSGraphics::Renderer* apRenderer, unsigned int auiSlot, BSGraphics::VertexBuffer* apBuffer);   // pdb: BSGraphics::Renderer::CSSetBufferSR
void BSGraphics_Renderer_CSSetBufferSR(BSGraphics::Renderer* apRenderer, unsigned int auiSlot, BSGraphics::VertexBuffer* apBuffer);   // pdb: BSGraphics::Renderer::CSSetBufferSR
void BSGraphics_Renderer_CreateBufferSR(BSGraphics::Renderer* apRenderer, BSGraphics::VertexBuffer* apBuffer);   // pdb: BSGraphics::Renderer::CreateBufferUAV

extern BSGraphics::Renderer BSGraphics_gRenderer;                    // the renderer
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext; // this thread's render context
extern BSComputeShader* BSMeshCombinerComputeShader_pVertexBufferCopyCS;                        // the vertex copy compute shader (guess)
extern unsigned int BSMeshCombinerComputeShader_Threads2ExponentS;                            // log2 of the thread group size

// src: PC_PDB_2019 0x14285a1e0
void BSMeshCombinerUtility::CopyVertexBuffer(BSGraphics::VertexBuffer* apSrc, BSGraphics::VertexBuffer* apDst, VBCopyConstantBuffer& arConstantBuffer, BSGraphics::StructuredBuffer* apShapeIds)
{
	bool bHasContext = false;
	if (BSGraphics_pCurContext->pUnknown00)
		bHasContext = true;
	unsigned int uiTechnique = apShapeIds ? 0 : 1;
	unsigned int uiGroupSize = 1 << BSMeshCombinerComputeShader_Threads2ExponentS;
	unsigned int uiGroups = ((arConstantBuffer.VertCount - 1 + uiGroupSize) & ~(uiGroupSize - 1)) >> BSMeshCombinerComputeShader_Threads2ExponentS;

	// take the renderer lock only when the thread has no context of its own (the game tests the field again)
	if (!bHasContext && !BSGraphics_pCurContext->pUnknown00)
		BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);

	BSGraphics_Renderer_CreateBufferSR(&BSGraphics_gRenderer, apSrc);
	BSGraphics_Renderer_CSSetBufferSR(&BSGraphics_gRenderer, 0, apSrc);
	BSGraphics_Renderer_CSSetBufferUAV(&BSGraphics_gRenderer, 0, apDst);
	if (apShapeIds)
		BSGraphics_gRenderer.CSSetStructuredBufferUAV(1, apShapeIds);
	BSGraphics_gRenderer.SetComputeConstants((unsigned char*)&arConstantBuffer, sizeof(VBCopyConstantBuffer));
	BSMeshCombinerComputeShader_pVertexBufferCopyCS->Run(uiTechnique, uiGroups, 1, 1);

	BSGraphics_Renderer_CSSetBufferSR(&BSGraphics_gRenderer, 0, 0);
	BSGraphics_Renderer_CSSetBufferUAV(&BSGraphics_gRenderer, 0, 0);
	if (apShapeIds)
		BSGraphics_gRenderer.CSSetStructuredBufferUAV(1, 0);
	BSGraphics_gRenderer.ClearComputeShader();

	if (!bHasContext && !BSGraphics_pCurContext->pUnknown00)
		BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);

	BSGraphics_gRenderer.ClearBufferUAVSRV(apSrc);
}
}   // namespace f4m_14285a1e0

// @f4 0x14285a380
// BSMeshCombinerUtility::CopyIndexBuffer   bsmeshcombinerutility.cpp:114
namespace f4m_14285a390 {
namespace BSGraphics {
    class Buffer {
    public:
        char pad00[0x50];
    };

    class IndexBuffer : public Buffer {
    };

    // The per-thread render context (layout as used here).
    struct RenderContext {
        void* pLockedContext;  // 00: set while the renderer is locked
    };

    class Renderer {
    public:
        void BSGraphics_Renderer_Lock();  // lock
        void BSGraphics_Renderer_Unlock();  // unlock
        void BSGraphics_Renderer_CSSetBufferUAV_2(unsigned int uiSlot, Buffer* pBuffer);  // bind a compute buffer
        void BSGraphics_Renderer_CSSetBufferSR_2(unsigned int uiSlot, Buffer* pBuffer);  // bind a compute buffer
        void SetComputeConstants(unsigned char* pData, unsigned int uiSize);
    };
}

extern __declspec(thread) BSGraphics::RenderContext* BSGraphics_pCurContext;  // this thread's render context
extern BSGraphics::Renderer BSGraphics_gRenderer;                           // the renderer
extern unsigned int BSMeshCombinerComputeShader_Threads2ExponentS;                                   // log2 of the copy shader's group size

// The compute shader that copies index ranges.
class IndexCopyShader {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Dispatch(unsigned int uiTechnique, unsigned int uiGroupsX, unsigned int uiGroupsY,
                          unsigned int uiGroupsZ);  // 10
};

extern IndexCopyShader* BSMeshCombinerComputeShader_pIndexBufferOffsetCS;

class BSMeshCombinerUtility {
public:
    struct IBOffsetConstantBuffer {
        unsigned int NumThreads;    // 00
        unsigned int SrcStartByte;  // 04
        unsigned int DstStartByte;  // 08
        unsigned int Offsets;       // 0C
        unsigned int IndexCount;    // 10
        unsigned int pad[3];        // 14
    };

    static void CopyIndexBuffer(BSGraphics::IndexBuffer* apSrc, BSGraphics::IndexBuffer* apDst,
                                IBOffsetConstantBuffer& arConstantBuffer);
};

// src: PC_PDB_2019 0x14285a390
void BSMeshCombinerUtility::CopyIndexBuffer(BSGraphics::IndexBuffer* apSrc, BSGraphics::IndexBuffer* apDst,
                                            IBOffsetConstantBuffer& arConstantBuffer)
{
    bool bAlreadyLocked = false;
    if (BSGraphics_pCurContext->pLockedContext)
        bAlreadyLocked = true;

    unsigned int uiGroupMask = (1 << BSMeshCombinerComputeShader_Threads2ExponentS) - 1;
    unsigned int uiGroups = ((arConstantBuffer.NumThreads + uiGroupMask) & ~uiGroupMask) >> BSMeshCombinerComputeShader_Threads2ExponentS;
    unsigned int uiTechnique = ((arConstantBuffer.DstStartByte & 3) ? 1 : 0) |
                               ((arConstantBuffer.SrcStartByte & 3) ? 2 : 0) |
                               ((arConstantBuffer.IndexCount & 1) << 2);

    if (!bAlreadyLocked && !BSGraphics_pCurContext->pLockedContext)
        BSGraphics_gRenderer.BSGraphics_Renderer_Lock();
    BSGraphics_gRenderer.BSGraphics_Renderer_CSSetBufferUAV_2(0, apDst);
    BSGraphics_gRenderer.BSGraphics_Renderer_CSSetBufferSR_2(0, apSrc);
    BSGraphics_gRenderer.SetComputeConstants(reinterpret_cast<unsigned char*>(&arConstantBuffer),
                                      sizeof(IBOffsetConstantBuffer));
    BSMeshCombinerComputeShader_pIndexBufferOffsetCS->Dispatch(uiTechnique, uiGroups, 1, 1);
    if (!bAlreadyLocked && !BSGraphics_pCurContext->pLockedContext)
        BSGraphics_gRenderer.BSGraphics_Renderer_Unlock();
}
}   // namespace f4m_14285a390

// @f4 0x14285a4c0
// BSMeshCombinerUtility::ProcessBuffers   bsmeshcombinerutility.cpp:144
namespace f4m_14285a4d0 {
namespace BSGraphics {
class Context;
class StructuredBuffer;
class VertexBuffer;

class Renderer {
public:
    StructuredBuffer* CreateStructuredBuffer(unsigned int, unsigned int, bool, bool, const void*, bool, bool);
    void BSGraphics_Renderer_Lock(); // Enter the renderer critical section.
    void BSGraphics_Renderer_Unlock(); // Leave the renderer critical section.
    void CSSetStructuredBufferSR(unsigned int, StructuredBuffer*);
    void BSGraphics_Renderer_CSSetBufferUAV(unsigned int, VertexBuffer*); // Bind a vertex buffer as a compute UAV.
    void CSSetStructuredBufferUAV(unsigned int, StructuredBuffer*);
    void SetComputeConstants(unsigned char*, unsigned int);
    void ClearComputeShader();
    void DecRef(StructuredBuffer*);
};
}

class BSComputeShader {
public:
    virtual ~BSComputeShader();
    virtual void DeleteThis();
    virtual void Run(unsigned int technique, unsigned int groupsX, unsigned int groupsY, unsigned int groupsZ);
};

struct RendererThreadContext {
    BSGraphics::Context* context;
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSComputeShader* BSMeshCombinerComputeShader_pMeshCombinerCS;
extern unsigned int BSMeshCombinerComputeShader_Threads2ExponentS;
extern __declspec(thread) RendererThreadContext* BSGraphics_pCurContext;

struct MeshCombinerVertexTransform;

struct MeshCombinerOrigin {
    float x;
    float y;
    float z;
};

class BSMeshCombinerUtility {
public:
    struct VertexBufferCSData {
        const MeshCombinerVertexTransform* transforms;
        BSGraphics::StructuredBuffer* vertexTransformIndices;
        BSGraphics::VertexBuffer* destination;
        const MeshCombinerOrigin* origin;
        uint64_t sourceDesc;
        uint64_t destinationDesc;
        unsigned int sourcePositionOffset;
        unsigned int vertexCount;
        unsigned int transformCount;
        bool writeColors;
        bool expandPositions;
    };

    static void ProcessBuffers(VertexBufferCSData& data);
};

namespace {
struct MeshCombinerConstants {
    unsigned int sourceNormalOffset;
    unsigned int destinationNormalOffset;
    unsigned int sourceTangentOffset;
    unsigned int destinationTangentOffset;
    unsigned int sourceColorOffset;
    unsigned int destinationColorOffset;
    unsigned int sourcePositionOffset;
    unsigned int destinationStride;
    MeshCombinerOrigin origin;
    unsigned int vertexCount;
};

const uint64_t kNormalAttributes = (1ULL << 47) | (1ULL << 57);
const uint64_t kTangentAttributes = (1ULL << 48) | (1ULL << 58);
const uint64_t kColorAttributes = (1ULL << 49) | (1ULL << 59);
const unsigned int kOffsetMask = 0x3c;

enum MeshCombinerTechnique {
    kExpandPositions = 1,
    kWriteNormals = 2,
    kWriteTangents = 4,
    kWriteColors = 8,
    kReadColors = 16
};
}

// src: PC_PDB_2019 0x14285a4d0
void BSMeshCombinerUtility::ProcessBuffers(VertexBufferCSData& data)
{
    bool hasRenderContext = false;
    if (BSGraphics_pCurContext->context) {
        hasRenderContext = true;
    }

    const unsigned int groupShift = BSMeshCombinerComputeShader_Threads2ExponentS;
    const unsigned int groupSize = 1u << groupShift;
    const unsigned int paddedCount = (groupSize - 1) + data.vertexCount;
    const unsigned int groupsX = (paddedCount & ~(groupSize - 1)) >> groupShift;

    unsigned int technique = data.writeColors ? kWriteColors : 0;
    if (data.expandPositions) {
        technique |= kExpandPositions;
    }

    MeshCombinerConstants constants;
    const uint64_t destinationDesc = data.destinationDesc;
    if (destinationDesc & kNormalAttributes) {
        constants.sourceNormalOffset = ((data.sourceDesc >> 14) & kOffsetMask) + data.sourcePositionOffset;
        constants.destinationNormalOffset = (destinationDesc >> 14) & kOffsetMask;
        technique |= kWriteNormals;
    }
    if (destinationDesc & kTangentAttributes) {
        constants.sourceTangentOffset = ((data.sourceDesc >> 18) & kOffsetMask) + data.sourcePositionOffset;
        constants.destinationTangentOffset = (destinationDesc >> 18) & kOffsetMask;
        technique |= kWriteTangents;
    }
    if (data.writeColors) {
        technique |= kWriteColors;
        constants.sourceColorOffset = ((data.sourceDesc >> 22) & kOffsetMask) + data.sourcePositionOffset;
        constants.destinationColorOffset = (destinationDesc >> 22) & kOffsetMask;
        if (data.sourceDesc & kColorAttributes) {
            technique |= kReadColors;
        }
    }

    constants.sourcePositionOffset = data.sourcePositionOffset;
    constants.vertexCount = data.vertexCount;
    constants.destinationStride = static_cast<unsigned int>((destinationDesc & 0xf) << 2);
    constants.origin.x = data.origin->x;
    constants.origin.y = data.origin->y;
    constants.origin.z = data.origin->z;

    BSGraphics::StructuredBuffer* transforms = BSGraphics_gRenderer.CreateStructuredBuffer(
        80, data.transformCount, false, false, data.transforms, false, false);
    if (!hasRenderContext && !BSGraphics_pCurContext->context) {
        BSGraphics_gRenderer.BSGraphics_Renderer_Lock();
    }
    BSGraphics_gRenderer.CSSetStructuredBufferSR(0, transforms);
    BSGraphics_gRenderer.CSSetStructuredBufferSR(1, data.vertexTransformIndices);
    BSGraphics_gRenderer.BSGraphics_Renderer_CSSetBufferUAV(0, data.destination);
    BSGraphics_gRenderer.SetComputeConstants(reinterpret_cast<unsigned char*>(&constants), sizeof(constants));
    BSMeshCombinerComputeShader_pMeshCombinerCS->Run(technique, groupsX, 1, 1);
    BSGraphics_gRenderer.CSSetStructuredBufferSR(0, nullptr);
    BSGraphics_gRenderer.CSSetStructuredBufferSR(1, nullptr);
    BSGraphics_gRenderer.CSSetStructuredBufferUAV(0, nullptr);
    BSGraphics_gRenderer.ClearComputeShader();
    if (!hasRenderContext && !BSGraphics_pCurContext->context) {
        BSGraphics_gRenderer.BSGraphics_Renderer_Unlock();
    }
    BSGraphics_gRenderer.DecRef(transforms);
}
}   // namespace f4m_14285a4d0

// @f4 0x14285a770
// BSMeshCombinerUtility::QComputeShaderEnabledS   bsmeshcombinerutility.cpp:53
namespace f4m_14285a780 {
extern uint8_t BSMeshCombinerUtility_ComputeShaderEnabledS;
extern uint8_t DAT_1438c9500;

bool BSMeshCombinerUtility_QComputeShaderEnabledS()
{
    if (BSMeshCombinerUtility_ComputeShaderEnabledS != 0) {
        if (DAT_1438c9500 == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14285a780

// @f4 0x14285a790
// <lambda_9dda3d21c31c24e33d5f7da7ad2501c4>::<lambda_9dda3d21c31c24e33d5f7da7ad2501c4>   bsqueuedresourcecollection.h:216
namespace f4m_14285a7a0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_9dda3d21_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14285a7a0

// @f4 0x14285a7a0
// <lambda_9dda3d21c31c24e33d5f7da7ad2501c4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14285a7b0 {
struct Manager14285a7b0 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager14285a7b0* DAT_1438ccfd8;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor14285a7b0 {
    uint32_t id;

    bool lambda_9dda3d21_op_call(void* const* object);
};

bool Visitor14285a7b0::lambda_9dda3d21_op_call(void* const* object)
{
    if (*object != NULL)
    {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_14285a7b0

// @f4 0x14285a830
// <lambda_46394764700ea2e6e798555e616f83d1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14285a840 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_46394764_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14285a840

// @f4 0x14285a850
// <lambda_46394764700ea2e6e798555e616f83d1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14285a860 {
// A global object pointer passed as the first argument to the helper below.
extern void* DAT_1438ccfd8;

// Helper bound to its address in the shared symbol map.
void BSResource_EntryDB_Force(void* a, void* b);

bool lambda_46394764(void* arg)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, arg);
    return true;
}
}   // namespace f4m_14285a860

// @f4 0x142b4ca00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142b4ca10 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4ca10

// @f4 0x142c09d30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142c09d40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c09d40
