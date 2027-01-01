#pragma once

namespace BSTextureStreamer { struct TextureRequest; }

namespace BSTextureStreamer {

struct ChunkReadDesc {
    unsigned int * puiUncompressedSizesA;  // 0x0
    void * pDestinationBase;  // 0x8
    unsigned short usChunkCount;  // 0x10
    unsigned short usDataFileIndex;  // 0x12
    unsigned short usFirstDesiredChunk;  // 0x14
    unsigned short usLastDesiredChunk;  // 0x16
};

struct TextureModifyBatch {
    virtual ~TextureModifyBatch();
private:
    virtual BSTextureStreamer::TextureRequest * AllocRequest();
    virtual void Cleanup() {}
public:
    TextureModifyBatch();
private:
    BSTextureStreamer::TextureRequest * pHead;  // 0x8
    BSTextureStreamer::TextureRequest ** ppTail;  // 0x10
};

}  // namespace BSTextureStreamer
