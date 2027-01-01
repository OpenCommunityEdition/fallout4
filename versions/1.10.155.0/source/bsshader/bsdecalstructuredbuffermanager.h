#pragma once

class BSDecalStructuredBufferManager;
namespace BSGraphics { class StructuredBuffer; }

class BSDecalStructuredBufferManager {
public:
    struct DecalBuffersDesc {
        DecalBuffersDesc(unsigned int aInputBufferElementSize, unsigned int aOutputBufferElementSize, unsigned int aElementCount, const void * apInputData) :
            InputBufferElementSize(aInputBufferElementSize), OutputBufferElementSize(aOutputBufferElementSize),
            ElementCount(aElementCount), pInputData(apInputData) {}
        unsigned int InputBufferElementSize;  // 0x0
        unsigned int OutputBufferElementSize;  // 0x4
        unsigned int ElementCount;  // 0x8
        const void * pInputData;  // 0x10
    };
    void AcquireBuffers(const BSDecalStructuredBufferManager::DecalBuffersDesc & arDesc, BSGraphics::StructuredBuffer ** apInputBuffer, BSGraphics::StructuredBuffer ** apOutputBuffer);
    void ReleaseBuffers();
    void InvalidateBuffers();
private:
    BSDecalStructuredBufferManager(const BSDecalStructuredBufferManager &);
public:
    BSDecalStructuredBufferManager();
    ~BSDecalStructuredBufferManager();
private:
    void UpdateInputBuffer(unsigned int aElementSize, unsigned int aElementCount, const void * apSrc);
    void CheckBuffers(unsigned int aElementCount);
    BSDecalStructuredBufferManager & operator=(const BSDecalStructuredBufferManager &);
    BSGraphics::StructuredBuffer * pInputBuffer[2];  // 0x0
    BSGraphics::StructuredBuffer * pOutputBuffer;  // 0x10
    unsigned int BufferSize;  // 0x18
    unsigned int AverageSize;  // 0x1c
    unsigned int RemainingFrameCount;  // 0x20
    unsigned int BufferIndex;  // 0x24
};
