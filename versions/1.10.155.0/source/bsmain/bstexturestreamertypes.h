#pragma once
#include "bsresource/bsresourceid.h"
#include "bssystem/bsfixedstring.h"

namespace BSResource { struct ID; }
namespace BSTextureStreamer { struct ChunkDesc; struct TextureDescHeader; template <class T> struct NativeDesc; }

namespace BSTextureStreamer {

template <int T, int U, int V, int W>
struct MakeFourCC {
};

template <class T>
struct NativeMagic {
};

struct ChunkDesc {
    ChunkDesc(const BSTextureStreamer::ChunkDesc & arRhs);
    ChunkDesc();
    ~ChunkDesc();
    const BSTextureStreamer::ChunkDesc & operator=(const BSTextureStreamer::ChunkDesc & arRhs);
    unsigned __int64 uiDataFileOffset;  // 0x0
    unsigned int uiSize;  // 0x8
    unsigned int uiUncompressedSize;  // 0xc
    unsigned short usMipFirst;  // 0x10
    unsigned short usMipLast;  // 0x12
    unsigned int uiPadding;  // 0x14
};

struct TextureDescHeader {
    TextureDescHeader(const BSTextureStreamer::TextureDescHeader & ausChunkOffset);
    TextureDescHeader(unsigned short ausChunkOffset);
    ~TextureDescHeader();
    const BSTextureStreamer::TextureDescHeader & operator=(const BSTextureStreamer::TextureDescHeader & arRhs);
    BSTextureStreamer::ChunkDesc * QChunkA();
    const BSTextureStreamer::ChunkDesc * QChunkA() const;
    BSResource::ID ID;  // 0x0
    unsigned char ucDataFileIndex;  // 0xc
    unsigned char ucChunkCount;  // 0xd
    unsigned short usChunkOffset;  // 0xe
};

template <class T>
struct NativeDesc : public BSTextureStreamer::TextureDescHeader {
    // TODO NativeDesc: DEPENDENT NativeDesc(const BSTextureStreamer::NativeDesc<T> &)
    // TODO NativeDesc: DEPENDENT NativeDesc()
    // TODO ~NativeDesc: DEPENDENT ~NativeDesc()
    const BSTextureStreamer::NativeDesc<T> & operator=(const BSTextureStreamer::NativeDesc<T> & arRhs);
    const BSResource::ID & QKey() const;
    T Info;
    BSTextureStreamer::ChunkDesc ChunkA[4];
    BSFixedString StreamName;
};

}  // namespace BSTextureStreamer
