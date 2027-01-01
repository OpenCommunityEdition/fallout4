#include "f4_common.h"
#include <d3d11.h>
#include <intrin.h>
#include <new>
#include <string.h>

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
