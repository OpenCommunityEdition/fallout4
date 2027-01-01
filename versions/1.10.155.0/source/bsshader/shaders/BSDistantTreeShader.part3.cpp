#include "f4_common.h"
#include <intrin.h>
#include <d3d11.h>
#include <DirectXMath.h>
#include "NiPoint3A.h"

// @f4 0x142889370
// BSDistantTreeShader::BSDistantTreeShader   bsdistanttreeshader.cpp:48
namespace f4m_142889380 {
extern "C" void BSShader_ctor(void* self, const char* name);
extern "C" void* DAT_143099aa8;
extern "C" void* DAT_143099b18;
extern "C" void* BSDistantTreeShader_pInstance;

struct BSDistantTreeShader_142889380 {
    void* vtable;
    void* unk08;
    void* vtable10;
    uint32_t unk18;
    uint8_t unk1c[0x100];
    uint32_t unk11c;
};

extern "C" BSDistantTreeShader_142889380* BSDistantTreeShader_ctor(BSDistantTreeShader_142889380* self)
{
    BSShader_ctor(self, "DistantTree");
    self->unk11c = 0;
    self->vtable = &DAT_143099aa8;
    self->unk18 = 2;
    self->vtable10 = &DAT_143099b18;
    BSDistantTreeShader_pInstance = self;
    return self;
}
}   // namespace f4m_142889380

// @f4 0x1428893d0
// BSDistantTreeShader::~BSDistantTreeShader   bsdistanttreeshader.cpp:54
namespace f4m_1428893e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
};

extern unsigned __int64 BSDistantTreeShader_pInstance;
extern void* DAT_143099aa8[];
extern void* DAT_143099b18[];
void BSShader_DeleteShaders();
void BSShader_dtor(Object*);

void BSDistantTreeShader_dtor(Object* apThis)
{
	apThis->pVtable = DAT_143099aa8;
	apThis->pVtable10 = DAT_143099b18;
	BSDistantTreeShader_pInstance = 0;
	BSShader_DeleteShaders();
	BSShader_dtor(apThis);
}
}   // namespace f4m_1428893e0

// @f4 0x142889420
// BSDistantTreeShader::RestoreTechnique   bsdistanttreeshader.cpp:195
namespace f4m_142889430 {
void BSShader_EndTechnique();

void BSDistantTreeShader_RestoreTechnique(void)
{
    BSShader_EndTechnique();
    return;
}
}   // namespace f4m_142889430

// @f4 0x142889990
// BSDistantTreeShader::SetupGeometry   bsdistanttreeshader.cpp:206
namespace f4m_1428899a0 {
class BSShader;
class BSShaderProperty;

// src: reasoned (NiAVObject world transform at 0x70: rotation rows, then translate with scale in w)
class BSGeometry {
public:
    uint8_t pad_0000[0x70];
    DirectX::XMVECTOR kWorldRotate[3];
    DirectX::XMVECTOR kWorldTranslateScale;
};

class BSRenderPass {
public:
    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
};

namespace BSGraphics {

enum ConstantGroupLevel {
    CONSTANT_GROUP_LEVEL_GEOMETRY = 2
};

class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
};

class VertexShader {
public:
    uint8_t pad_0000[0x58];
    uint8_t ucConstantOffsets[20];
};

struct RendererShadowState {
    uint8_t pad_0000[0x620];
    ID3D11Buffer* pVSConstantBuffers[3];
    uint8_t pad_0638[0x6b0 - 0x638];
    NiPoint3A kPosAdjust;
    uint8_t pad_06c0[0x7a0 - 0x6c0];
    DirectX::XMMATRIX kViewProj;
};

class Context {
public:
    ConstantGroup& GetConstantBuffer(VertexShader* apShader, ConstantGroupLevel aeLevel);

    uint8_t pad_0000[0x1b70];
    RendererShadowState kCurrentState;
};

void CheckCurrentThread();

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

class Renderer {
public:
    const NiPoint3A& QPosAdjust() const;
};

// @f4-second-body 0x141c95a70
inline const NiPoint3A& Renderer::QPosAdjust() const {
    Context* pContext = BSGraphics_pCurContext;
    RendererShadowState* pState = pContext ? &pContext->kCurrentState : &BSGraphics_pDefaultContext->kCurrentState;
    return pState->kPosAdjust;
}

} // namespace BSGraphics

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::VertexShader* BSShader_pCurrentVertexShader;
extern float DAT_146722200[];

class BSDistantTreeShader {
public:
    virtual void SetupGeometry(BSRenderPass* apCurrentPass);
};

// src: PC_PDB_2019 0x1428899a0
void BSDistantTreeShader::SetupGeometry(BSRenderPass* apCurrentPass) {
    using namespace DirectX;
    BSGeometry* pGeometry = apCurrentPass->pGeometry;

    XMMATRIX kobjmat;
    XMVECTOR kTranslateScale = pGeometry->kWorldTranslateScale;
    const NiPoint3A& kPosAdjust = BSGraphics_gRenderer.QPosAdjust();
    XMVECTOR kScale = XMVectorSplatW(kTranslateScale);
    XMVECTOR kPos = XMVectorSubtract(kTranslateScale, _mm_load_ps(&kPosAdjust.x));
    kPos = XM_PERMUTE_PS(kPos, _MM_SHUFFLE(0, 2, 1, 3));
    kPos = _mm_move_ss(kPos, g_XMOne);
    kobjmat.r[1] = XMVectorMultiply(pGeometry->kWorldRotate[1], kScale);
    kobjmat.r[0] = XMVectorMultiply(pGeometry->kWorldRotate[0], kScale);
    kobjmat.r[3] = XM_PERMUTE_PS(kPos, _MM_SHUFFLE(0, 2, 1, 3));
    kobjmat.r[2] = XMVectorMultiply(pGeometry->kWorldRotate[2], kScale);

    BSGraphics::VertexShader* pShader = BSShader_pCurrentVertexShader;
    BSGraphics::CheckCurrentThread();
    BSGraphics::ConstantGroup& kGroup = BSGraphics::BSGraphics_pCurContext->GetConstantBuffer(pShader, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    if (kGroup.pBuffer) {
        D3D11_MAPPED_SUBRESOURCE kMapped;
        BSGraphics::BSGraphics_pContext->Map(kGroup.pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &kMapped);
        kGroup.pData = static_cast<float*>(kMapped.pData);
    }

    uint8_t ucOffset = BSShader_pCurrentVertexShader->ucConstantOffsets[17];
    XMMATRIX* pDest = reinterpret_cast<XMMATRIX*>((ucOffset != 0xff) ? (kGroup.pData + ucOffset) : DAT_146722200);
    BSGraphics::Context* pContext = BSGraphics::BSGraphics_pCurContext;
    BSGraphics::RendererShadowState* pState = pContext ? &pContext->kCurrentState : &BSGraphics::BSGraphics_pDefaultContext->kCurrentState;
    *pDest = XMMatrixMultiplyTranspose(kobjmat, pState->kViewProj);

    BSGraphics::CheckCurrentThread();
    if (kGroup.pBuffer)
        BSGraphics::BSGraphics_pContext->Unmap(kGroup.pBuffer, 0);

    BSGraphics::CheckCurrentThread();
    pContext = BSGraphics::BSGraphics_pCurContext;
    BSGraphics::RendererShadowState* pCurrent = pContext ? &pContext->kCurrentState : &BSGraphics::BSGraphics_pDefaultContext->kCurrentState;
    if (kGroup.pBuffer != pCurrent->pVSConstantBuffers[BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY]) {
        BSGraphics::BSGraphics_pContext->VSSetConstantBuffers(BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY, 1, &kGroup.pBuffer);
        pCurrent->pVSConstantBuffers[BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY] = kGroup.pBuffer;
    }
}
}   // namespace f4m_1428899a0

// @f4 0x142889ba0
// BSDistantTreeShader::RestoreGeometry   bsdistanttreeshader.cpp:227
namespace f4m_142889bb0 {
class BSRenderPass;

class BSDistantTreeShader {
public:
    virtual void RestoreGeometry(BSRenderPass* currentPass);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDistantTreeShader::RestoreGeometry(BSRenderPass* currentPass)
{
}
}   // namespace f4m_142889bb0

// @f4 0x142889bb0
// BSDistantTreeShader::GetTechniqueName   bsdistanttreeshader.cpp:239
namespace f4m_142889bc0 {
void BSsprintf(void* buffer, uint32_t size, const char* text);

// Writes the name of distant-tree pass index into the buffer.
void BSDistantTreeShader_GetTechniqueName(void* unused, uint32_t index, void* buffer, uint32_t size)
{
    switch (index) {
    case 0:
        BSsprintf(buffer, size, "BSDistantTree");
        break;
    case 1:
        BSsprintf(buffer, size, "BSDistantTreeDepth");
        break;
    }
}
}   // namespace f4m_142889bc0

// @f4 0x142889bf0
// BSDistantTreeShader::GetTechniqueID   bsdistanttreeshader.cpp:253
namespace f4m_142889c00 {
// Returns argument 1 unchanged.
int BSDistantTreeShader_GetTechniqueID(int value) { return value; }
}   // namespace f4m_142889c00

// @f4 0x142889c00
// BSDistantTreeShader::Shutdown   bsdistanttreeshader.cpp:63
namespace f4m_142889c10 {
void BSShader_DeleteShaders();

void BSDistantTreeShader_Shutdown(void)
{
    BSShader_DeleteShaders();
    return;
}
}   // namespace f4m_142889c10

// @f4 0x142889c10
// <lambda_3060215cda68d2ba6abe26f06dd1d302>::<lambda_3060215cda68d2ba6abe26f06dd1d302>   bsqueuedresourcecollection.h:216
namespace f4m_142889c20 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3060215c_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142889c20

// @f4 0x142889c20
// <lambda_3060215cda68d2ba6abe26f06dd1d302>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142889c30 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3060215c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142889c30

// @f4 0x142889cb0
// <lambda_3a27b8b24812287c7d9faafd49f04f88>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142889cc0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3a27b8b2_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142889cc0

// @f4 0x142889cd0
// <lambda_3a27b8b24812287c7d9faafd49f04f88>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142889ce0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_3a27b8b2(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142889ce0

// @f4 0x142889d00
// BSDistantTreeShader::`scalar deleting destructor'
namespace f4m_142889d10 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSDistantTreeShader (src: RTTI)
struct BSDistantTreeShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSDistantTreeShader@@6B@
extern const void* const DAT_143099aa8[];
// src: RTTI vtable ??_7BSDistantTreeShader@@6BBSReloadShaderI@@@
extern const void* const DAT_143099b18[];
extern void* BSDistantTreeShader_pInstance;
void BSShader_DeleteShaders(void* object);
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSDistantTreeShader vtable)
BSDistantTreeShader* BSDistantTreeShader_ScalarDeletingDestructor(BSDistantTreeShader* object, uint32_t flags)
{
    object->vtable = DAT_143099aa8;
    object->vtableBSReloadShaderI = DAT_143099b18;
    BSDistantTreeShader_pInstance = 0;
    BSShader_DeleteShaders(object);
    BSShader_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142889d10

// @f4 0x142b4e340
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4e350 {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void atexit_f(void (*callback)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4e350
