#pragma once

namespace BSResource { struct ID; }
namespace BSTextureStreamer { struct TextureRequest; }

namespace BSTextureStreamer {

struct ChunkReadDesc {
    unsigned int *puiUncompressedSizesA;
    void *pDestinationBase;
    unsigned short usChunkCount;
    unsigned short usDataFileIndex;
    unsigned short usFirstDesiredChunk;
    unsigned short usLastDesiredChunk;
};

struct TextureModifyBatch {
    virtual ~TextureModifyBatch();
private:
    virtual BSTextureStreamer::TextureRequest *AllocRequest();
    virtual void Cleanup() {}
public:
    TextureModifyBatch();
private:
    BSTextureStreamer::TextureRequest *pHead;
    BSTextureStreamer::TextureRequest **ppTail;
};

// Asks for a texture before it is needed. False if it cannot be streamed.
bool RequestPrefetch(const BSResource::ID &arID, unsigned int auiMipLevel, unsigned int auiPriority);

}  // namespace BSTextureStreamer
