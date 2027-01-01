#pragma once
#include "bsresource/bsresourceid.h"
#include "bssystem/bsfixedstring.h"

namespace BSTextureStreamer {

template <int T, int U, int V, int W>
struct MakeFourCC {
};

template <class T>
struct NativeMagic {
};

// Where some mipmaps of a texture are in its data file.
struct ChunkDesc {
    ChunkDesc();
    ChunkDesc(const ChunkDesc &arRhs);
    ~ChunkDesc();

    const ChunkDesc &operator=(const ChunkDesc &arRhs);

    unsigned __int64 uiDataFileOffset;
    unsigned int uiSize;
    unsigned int uiUncompressedSize;
    unsigned short usMipFirst;
    unsigned short usMipLast;
    unsigned int uiPadding;
};

// What is the same for the textures of all platforms. The chunks are at usChunkOffset from here.
struct TextureDescHeader {
    TextureDescHeader(unsigned short ausChunkOffset);
    TextureDescHeader(const TextureDescHeader &arRhs);
    ~TextureDescHeader();

    const TextureDescHeader &operator=(const TextureDescHeader &arRhs);

    ChunkDesc *QChunkA();
    const ChunkDesc *QChunkA() const;

    BSResource::ID ID;
    unsigned char ucDataFileIndex;
    unsigned char ucChunkCount;
    unsigned short usChunkOffset;
};

// T is the header of the texture as the platform has it.
template <class T>
struct NativeDesc : public TextureDescHeader {
    NativeDesc() : TextureDescHeader(0) {
        usChunkOffset = static_cast<unsigned short>(reinterpret_cast<char *>(ChunkA) - reinterpret_cast<char *>(this));
    }
    NativeDesc(const NativeDesc<T> &arRhs) : TextureDescHeader(arRhs), Info(arRhs.Info), StreamName(arRhs.StreamName) {
        CopyChunks(arRhs);
    }
    ~NativeDesc() {}

    const NativeDesc<T> &operator=(const NativeDesc<T> &arRhs) {
        TextureDescHeader::operator=(arRhs);
        Info = arRhs.Info;
        StreamName = arRhs.StreamName;
        CopyChunks(arRhs);
        return *this;
    }

    const BSResource::ID &QKey() const { return ID; }

    T Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

private:
    void CopyChunks(const NativeDesc<T> &arRhs) {
        ChunkDesc *pdest = QChunkA();
        const ChunkDesc *psource = arRhs.QChunkA();
        for (unsigned int uicount = arRhs.ucChunkCount; uicount; --uicount)
            *pdest++ = *psource++;
    }
};

}  // namespace BSTextureStreamer
