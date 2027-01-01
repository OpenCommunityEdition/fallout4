#pragma once

class NiTexture;
namespace BSGraphics { struct TextureHeader; }
namespace BSResource { struct ID; }
namespace BSTextureStreamer { struct TextureRequest; template <class T> struct NativeDesc; }

namespace BSTextureStreamer {

struct ChunkReadDesc {
    unsigned int *puiUncompressedSizesA;
    void *pDestinationBase;
    unsigned short usChunkCount;
    unsigned short usDataFileIndex;
    unsigned short usFirstDesiredChunk;
    unsigned short usLastDesiredChunk;
};

class Manager;

struct TextureModifyBatch {
    friend class Manager;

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

// The description of a texture as it is stored: size, format and the parts that can be loaded one by one.
bool GetDesc(const BSResource::ID &arID, NativeDesc<BSGraphics::TextureHeader> &arDesc);

// Loads a texture into one slice of an array. *apTag becomes 1 when the slice is there.
bool RequestLoadForArraySlice(NiTexture *apTexture, const NativeDesc<BSGraphics::TextureHeader> &arDesc, unsigned int auiSlice,
                              unsigned int auiPriority, volatile unsigned int *apTag);

}  // namespace BSTextureStreamer
