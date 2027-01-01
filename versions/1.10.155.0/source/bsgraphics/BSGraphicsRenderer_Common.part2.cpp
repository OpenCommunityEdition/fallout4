#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x141d358b0
// BSGraphics::Renderer::CreateTextureStreamData   bsgraphicsrenderer_common.cpp:39
namespace f4m_141d358c0 {
// src: PC_PDB_2019 0x141d358c0

namespace BSTextureStreamer {
    // src: PC_PDB_2019 0x141d358c0
    struct ChunkDesc {
        uint64_t ulOffset;
        unsigned int uiCompressedSize;
        unsigned int uiUncompressedSize;
        unsigned short usMipFirst;
        unsigned short usMipLast;
        unsigned int uiPadding;
        ChunkDesc& BSTextureStreamer_ChunkDesc_op_assign(const ChunkDesc& rhs);
    };
}

namespace BSGraphics {
    // src: PC_PDB_2019 0x141d358c0
    struct TextureStreamData {
        unsigned int uiRefCount;
        unsigned char ucDataFileIndex;
        unsigned char ucChunkCount;
        unsigned short usMinLOD;
    };

    // src: PC_PDB_2019 0x141d358c0
    class Renderer {
    public:
        TextureStreamData* CreateTextureStreamData(
            const BSTextureStreamer::ChunkDesc* apChunkA,
            const unsigned int* apuiUncompressedSizesA,
            unsigned int auiChunkCount,
            unsigned int auiDataFileIndex);
    };
}

extern __declspec(thread) unsigned int etMemContextS;

// src: PC_PDB_2019 0x141d358c0
struct ScopedMemoryContext {
    unsigned int uiPrev;
    ScopedMemoryContext(unsigned int auiContext) {
        uiPrev = etMemContextS;
        etMemContextS = auiContext;
    }
    ~ScopedMemoryContext() {
        etMemContextS = uiPrev;
    }
};

BSGraphics::TextureStreamData* BSGraphics::Renderer::CreateTextureStreamData(
    const BSTextureStreamer::ChunkDesc* apChunkA,
    const unsigned int* apuiUncompressedSizesA,
    unsigned int auiChunkCount,
    unsigned int auiDataFileIndex)
{
    ScopedMemoryContext tempMemContext19(0x18);
    TextureStreamData* pData = static_cast<TextureStreamData*>(
        MemoryManager::Instance().Allocate(
            sizeof(TextureStreamData) + static_cast<uint64_t>(auiChunkCount) * (sizeof(BSTextureStreamer::ChunkDesc) + sizeof(unsigned int)),
            0,
            false));
    pData->uiRefCount = 1;
    pData->ucDataFileIndex = static_cast<unsigned char>(auiDataFileIndex);
    pData->ucChunkCount = static_cast<unsigned char>(auiChunkCount);
    pData->usMinLOD = 0;

    BSTextureStreamer::ChunkDesc* pChunks = reinterpret_cast<BSTextureStreamer::ChunkDesc*>(pData + 1);
    unsigned int* pSizes = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + sizeof(TextureStreamData) + pData->ucChunkCount * sizeof(BSTextureStreamer::ChunkDesc));
    
    const BSTextureStreamer::ChunkDesc* pSrc = apChunkA;
    for (unsigned int i = 0; i < auiChunkCount; ++i) {
        (pChunks++)->BSTextureStreamer_ChunkDesc_op_assign(*pSrc++);
        *pSizes++ = apuiUncompressedSizesA[i];
    }
    return pData;
}
}   // namespace f4m_141d358c0

// @f4 0x141d359e0
// BSGraphics::Renderer::DecRef   bsgraphicsrenderer_common.cpp:61
namespace f4m_141d359f0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void BSGraphics_Renderer_DecRef_2(void* self, volatile long* refcount)
{
    if (_InterlockedDecrement(refcount) == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, const_cast<long*>(refcount), 0);
    }
}
}   // namespace f4m_141d359f0
