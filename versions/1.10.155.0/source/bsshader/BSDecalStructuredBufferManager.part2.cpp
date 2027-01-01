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
