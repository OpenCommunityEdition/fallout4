#include "f4_common.h"
#include <emmintrin.h>
#include "NiTransform.h"
#include <new>
#include <string.h>
#include <stdint.h>

// @f4 0x141d1b3e0
// BSGraphics::CreateTriShapeDataAccess   bsgraphicsrenderer.cpp:8696
namespace f4m_141d1b3f0 {
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct ID3D11Buffer;
struct ID3D11Query;
struct D3D11_QUERY_DESC {
  unsigned Query, MiscFlags;
};
enum {
  D3D11_QUERY_EVENT = 0,
  D3D11_USAGE_STAGING = 3,
  D3D11_CPU_ACCESS_READ = 0x20000
};
struct D3D11_BUFFER_DESC {
  unsigned ByteWidth, Usage, BindFlags, CPUAccessFlags, MiscFlags,
      StructureByteStride;
};
struct D3D11_BOX {
  unsigned left, top, front, right, bottom, back;
};
struct ID3D11Device;
struct ID3D11DeviceContext;
struct DeviceMethods {
  void *unknown[3];
  long (*CreateBuffer)(ID3D11Device *, const D3D11_BUFFER_DESC *, const void *,
                       ID3D11Buffer **);
  void *resourcesAndShaders[20];
  long (*CreateQuery)(ID3D11Device *, const D3D11_QUERY_DESC *, ID3D11Query **);
};
struct ID3D11Device {
  const DeviceMethods *methods;
};
struct ContextMethods {
  void *beforeEnd[28];
  void (*End)(ID3D11DeviceContext *, ID3D11Query *);
  void *beforeCopy[17];
  void (*CopySubresourceRegion)(ID3D11DeviceContext *, ID3D11Buffer *, unsigned,
                                unsigned, unsigned, unsigned, ID3D11Buffer *,
                                unsigned, const D3D11_BOX *);
};
struct ID3D11DeviceContext {
  const ContextMethods *methods;
};

namespace BSGraphics {
class Buffer {
public:
  ID3D11Buffer *pBuffer;
  void *pData;
  char resourceState[0x20];
  unsigned uiSize;
  char allocationState[0x14];
  unsigned uiDataOffset;
  bool bPendingCopy;
};
class TriShapeDataAccess {
public:
  ID3D11Query *pQuery;
  ID3D11Buffer *pStagingBuffer;
  Buffer *pVertexBuffer;
  Buffer *pIndexBuffer;
  unsigned uiVertexSize;
  void *pVertexData;
  void *pIndexData;
};
class Renderer {
public:
  bool GetTriShapeDataIsReady(TriShapeDataAccess *);
};
void WaitBufferUntilReady(const Buffer *, ID3D11DeviceContext *);
} // namespace BSGraphics
class TriShapeAccessPool;
class QueryQueue;
extern TriShapeAccessPool *DAT_1461e3080;
extern QueryQueue DAT_1461dff00;
extern CRITICAL_SECTION DAT_1461e2e90;
extern ID3D11Device *BSGraphics_pDevice;
extern ID3D11DeviceContext *BSGraphics_pImmediateContext;
extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void *BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(TriShapeAccessPool *);
extern ID3D11Query *BSTLocklessQueue_PtrMultiProdCons_Next(QueryQueue *);

namespace BSGraphics {
// src: PC_PDB_2019 0x141d1b3f0
TriShapeDataAccess *CreateTriShapeDataAccess(Buffer *apVB, Buffer *apIB,
                                             bool abWait) {
  TriShapeDataAccess *access =
      static_cast<TriShapeDataAccess *>(BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(DAT_1461e3080));
  access->pVertexBuffer = apVB;
  access->pIndexBuffer = apIB;
  bool ready = !apIB->bPendingCopy && (apVB ? !apVB->bPendingCopy : 1);
  if (apIB->pData && ready) {
    access->pStagingBuffer = 0;
    access->pVertexData = apVB ? apVB->pData : 0;
    access->pIndexData = apIB->pData;
    access->pQuery = 0;
    access->uiVertexSize = 0;
  } else {
    EnterCriticalSection(&DAT_1461e2e90);
    access->pVertexData = 0;
    access->pIndexData = 0;
    access->uiVertexSize = apVB ? apVB->uiSize : 0;
    ID3D11Query *query = BSTLocklessQueue_PtrMultiProdCons_Next(&DAT_1461dff00);
    if (!query) {
      D3D11_QUERY_DESC queryDesc = {D3D11_QUERY_EVENT, 0};
      BSGraphics_pDevice->methods->CreateQuery(BSGraphics_pDevice, &queryDesc, &query);
    }
    access->pQuery = query;
    WaitBufferUntilReady(apVB, BSGraphics_pImmediateContext);
    WaitBufferUntilReady(apIB, BSGraphics_pImmediateContext);
    D3D11_BUFFER_DESC bufferdesc = {access->uiVertexSize + apIB->uiSize,
                                    D3D11_USAGE_STAGING,
                                    0,
                                    D3D11_CPU_ACCESS_READ,
                                    0,
                                    0};
    BSGraphics_pDevice->methods->CreateBuffer(BSGraphics_pDevice, &bufferdesc, 0,
                                         &access->pStagingBuffer);
    D3D11_BOX box;
    box.top = box.front = 0;
    box.bottom = 1;
    box.back = 1;
    if (apVB) {
      box.left = apVB->uiDataOffset;
      box.right = box.left + apVB->uiSize;
      BSGraphics_pContext->methods->CopySubresourceRegion(
          BSGraphics_pContext, access->pStagingBuffer, 0, 0, 0, 0, apVB->pBuffer, 0,
          &box);
    }
    box.left = apIB->uiDataOffset;
    box.right = box.left + apIB->uiSize;
    BSGraphics_pImmediateContext->methods->CopySubresourceRegion(
        BSGraphics_pImmediateContext, access->pStagingBuffer, 0, access->uiVertexSize, 0, 0,
        apIB->pBuffer, 0, &box);
    BSGraphics_pImmediateContext->methods->End(BSGraphics_pImmediateContext, access->pQuery);
    while (abWait) {
      if (BSGraphics_gRenderer.GetTriShapeDataIsReady(access))
        break;
      Sleep(1);
    }
    LeaveCriticalSection(&DAT_1461e2e90);
  }
  return access;
}
} // namespace BSGraphics
}   // namespace f4m_141d1b3f0
