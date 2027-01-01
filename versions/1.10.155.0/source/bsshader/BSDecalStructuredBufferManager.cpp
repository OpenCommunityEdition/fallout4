#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsshader/bsdecalstructuredbuffermanager.h"

namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace BSGraphics { extern Renderer gRenderer; }

BSDecalStructuredBufferManager::BSDecalStructuredBufferManager() : pOutputBuffer(0), BufferSize(100), AverageSize(100),
                                                               RemainingFrameCount(120), BufferIndex(0) {
    pInputBuffer[0] = 0;
    pInputBuffer[1] = 0;
}

BSDecalStructuredBufferManager::~BSDecalStructuredBufferManager() {
    InvalidateBuffers();
}

void BSDecalStructuredBufferManager::CheckBuffers(unsigned int aElementCount) {
    if (aElementCount > BufferSize) {
        InvalidateBuffers();
        RemainingFrameCount = 120;
        BufferSize = AverageSize - aElementCount % AverageSize + aElementCount;
    } else if (BufferSize > AverageSize && aElementCount < BufferSize - AverageSize) {
        --RemainingFrameCount;
        if (RemainingFrameCount == 0) {
            InvalidateBuffers();
            BufferSize -= AverageSize;
            RemainingFrameCount = 120;
        }
    } else {
        RemainingFrameCount = 120;
    }
}

void BSDecalStructuredBufferManager::InvalidateBuffers() {
    for (unsigned int i = 0; i < 2; ++i) {
        if (pInputBuffer[i]) {
            BSGraphics::gRenderer.DecRef(pInputBuffer[i]);
            pInputBuffer[i] = 0;
        }
    }
    if (pOutputBuffer) {
        BSGraphics::gRenderer.DecRef(pOutputBuffer);
        pOutputBuffer = 0;
    }
}

void BSDecalStructuredBufferManager::AcquireBuffers(const BSDecalStructuredBufferManager::DecalBuffersDesc &arDesc,
    BSGraphics::StructuredBuffer **apInputBuffer, BSGraphics::StructuredBuffer **apOutputBuffer) {
    CheckBuffers(arDesc.ElementCount);
    unsigned int size = BufferSize;
    pInputBuffer[BufferIndex] = !pInputBuffer[BufferIndex] ? BSGraphics::gRenderer.CreateStructuredBuffer(arDesc.InputBufferElementSize,
        size, false, false, size != arDesc.ElementCount ? 0 : arDesc.pInputData, true, true) : pInputBuffer[BufferIndex];
    bool bResult = arDesc.pInputData && pInputBuffer[BufferIndex];
    if (bResult)
        BSGraphics::gRenderer.UpdateStructuredBuffer(pInputBuffer[BufferIndex], arDesc.pInputData, arDesc.InputBufferElementSize,
            arDesc.ElementCount);
    pOutputBuffer = pOutputBuffer ? pOutputBuffer : BSGraphics::gRenderer.CreateStructuredBuffer(arDesc.OutputBufferElementSize, size,
        true, false, 0, true, false);
    *apInputBuffer = pInputBuffer[BufferIndex];
    *apOutputBuffer = pOutputBuffer;
}

void BSDecalStructuredBufferManager::UpdateInputBuffer(unsigned int aElementSize, unsigned int aElementCount, const void *apSrc) {
    if (pInputBuffer[BufferIndex] && apSrc)
        BSGraphics::gRenderer.UpdateStructuredBuffer(pInputBuffer[BufferIndex], apSrc, aElementSize, aElementCount);
}

void BSDecalStructuredBufferManager::ReleaseBuffers() {
    BufferIndex = BufferIndex - 1 & 1;
}
