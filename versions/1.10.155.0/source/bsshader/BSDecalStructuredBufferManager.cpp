#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsshader/bsdecalstructuredbuffermanager.h"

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

void BSDecalStructuredBufferManager::UpdateInputBuffer(unsigned int aElementSize, unsigned int aElementCount, const void *apSrc) {
    if (pInputBuffer[BufferIndex] && apSrc)
        BSGraphics::gRenderer.UpdateStructuredBuffer(pInputBuffer[BufferIndex], apSrc, aElementSize, aElementCount);
}

void BSDecalStructuredBufferManager::ReleaseBuffers() {
    BufferIndex = BufferIndex - 1 & 1;
}
