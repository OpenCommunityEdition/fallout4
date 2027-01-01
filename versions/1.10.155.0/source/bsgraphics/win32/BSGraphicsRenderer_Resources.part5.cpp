#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <dxgiformat.h>
#include <d3d11.h>

// @f4 0x141d37790
// BSGraphics::CreateLooseDDSTexture   bsgraphicsrenderer_resources.cpp:901
namespace f4m_141d377a0 {
// The resource system's binary stream, as far as this function needs it (PC_PDB_2019: BSResourceNiBinaryStream is
// 48 bytes, NiBinaryStream at 0, then spStream (16), pBuffer (24), uiStreamPos (32) and eLastError (40)).
class NiBinaryStream
{
public:
    // What GetBufferInfo reports about a stream (48 bytes).
    struct BufferInfo
    {
        void* pExternalBuffer;    // 0: null unless the whole stream sits in one external buffer
        uint64_t uiTotalSize;     // 8: size of the stream
        void* pBuffer;            // 0x10: the locked read buffer
        uint64_t uiBufferSize;    // 0x18: its size
        uint64_t uiStreamPos;     // 0x20: stream position the buffer starts at
        uint64_t unk28;           // 0x28: meaning unknown
    };

    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(int64_t aiOffset);
    virtual uint64_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arInfo);
    virtual uint64_t Read(void* apBuffer, uint64_t auiSize);

    uint64_t m_uiAbsoluteCurrentPos;    // 8: running total of the bytes Read() handed out
};

class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    void* spStream;        // 16: BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
    void* pBuffer;         // 24: BSResourceNiBinaryStream::BufferType*
    uint64_t uiStreamPos;  // 32
    int32_t eLastError;    // 40: BSResource::ErrorCode
};

// The serialized DDS file: the four-byte magic, then the header.
struct DdsPixelFormat
{
    uint32_t dwSize;          // 0x4c
    uint32_t dwFlags;         // 0x50
    uint32_t dwFourCC;        // 0x54
    uint32_t dwRGBBitCount;   // 0x58
    uint32_t dwRBitMask;      // 0x5c
    uint32_t dwGBitMask;      // 0x60
    uint32_t dwBBitMask;      // 0x64
    uint32_t dwABitMask;      // 0x68
};

struct DdsHeader
{
    uint32_t dwSize;               // 0x04
    uint32_t dwFlags;              // 0x08
    uint32_t dwHeight;             // 0x0c
    uint32_t dwWidth;              // 0x10
    uint32_t dwPitchOrLinearSize;  // 0x14
    uint32_t dwDepth;              // 0x18
    uint32_t dwMipMapCount;        // 0x1c
    uint32_t dwReserved1[11];      // 0x20
    DdsPixelFormat ddspf;          // 0x4c
    uint32_t dwCaps;               // 0x6c
    uint32_t dwCaps2;              // 0x70
    uint32_t dwCaps3;              // 0x74
    uint32_t dwCaps4;              // 0x78
    uint32_t dwReserved2;          // 0x7c
};

// Follows the header when the pixel format's fourCC is 'DX10'.
struct DdsHeaderDx10
{
    DXGI_FORMAT dxgiFormat;      // 0x80
    uint32_t resourceDimension;  // 0x84
    uint32_t miscFlag;           // 0x88
    uint32_t arraySize;          // 0x8c
    uint32_t miscFlags2;         // 0x90
};

struct DdsFile
{
    uint32_t magic;      // 0
    DdsHeader header;    // 4
};

const uint32_t DDPF_FOURCC = 0x4;
const uint32_t DDSCAPS2_CUBEMAP = 0x200;
const uint32_t DDS_FOURCC_DX10 = 0x30315844;

struct ID3D11ShaderResourceView;
struct ID3D11Texture2D;
struct ID3D11UnorderedAccessView;
class BSEventFlag;

template <class T>
class BSTAtomicValue
{
    volatile T unk00;    // layout from the PDB (one T); the member's name is not known
};

namespace BSGraphics
{
    struct TextureHeader
    {
        uint16_t usHeight;      // 0
        uint16_t usWidth;       // 2
        uint8_t uiMipLevels;    // 4
        uint8_t eFormat;        // 5: DXGI_FORMAT
        uint8_t bCube;          // 6
        uint8_t unk07;          // 7: meaning unknown
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;           // 0
        ID3D11Texture2D* pTexture2D;                 // 8
        ID3D11UnorderedAccessView* pUAView;          // 16
        class TextureStreamData* pStreamData;        // 24
        class BSEventFlag* pRequestEventToWait;      // 32
        TextureHeader Header;                        // 40
        BSTAtomicValue<unsigned int> PendingRequests;// 48
        uint32_t uiRefCount;                         // 52
        uint32_t uiCreationFrame;                    // 56
        uint8_t uiMinLOD;                            // 60
        uint8_t uiDegradeLevel;                      // 61
        uint8_t usDesiredDegradeLevel;               // 62
        uint8_t usFlags;                             // 63
    };

    Texture* CreateTexture(const TextureHeader& arHeader, bool abForceSRGB);
    void LoadTextureData(Texture* apTexture, const char* apData, unsigned int auiSize, unsigned int auiFlags);
    Texture* CreateLooseDDSTexture(BSResourceNiBinaryStream* apStream, bool abForceSRGB, bool aAllowDegrade);
}

DXGI_FORMAT GetDdsDxgiFormat(const DdsPixelFormat& arFormat);

// Reads a whole DDS file from the stream, makes a texture from its header and queues the texel data for upload.
// A texture of at least 256x256 may be degraded when aAllowDegrade is set.
// src: PC_PDB_2019 0x141d377a0
BSGraphics::Texture* BSGraphics::CreateLooseDDSTexture(BSResourceNiBinaryStream* apStream, bool abForceSRGB, bool aAllowDegrade)
{
    NiBinaryStream::BufferInfo kfileinfo;
    kfileinfo.pExternalBuffer = nullptr;
    kfileinfo.uiTotalSize = 0;
    kfileinfo.pBuffer = nullptr;
    kfileinfo.uiBufferSize = 0;
    kfileinfo.uiStreamPos = 0;
    kfileinfo.unk28 = 0;
    apStream->GetBufferInfo(kfileinfo);

    uint32_t uiTotalSize = static_cast<uint32_t>(kfileinfo.uiTotalSize);
    Texture* pResult = nullptr;    // Q14: shares the zero of the buffer info.
    if (uiTotalSize)
    {
        // Q14: the file buffer never overlaps the local texture header, and __restrict says so; with it the
        // mip-count load is hoisted up to the width load.
        DdsFile* __restrict pFile = static_cast<DdsFile*>(MemoryManager::Instance().Allocate(uiTotalSize, 0, false));
        apStream->m_uiAbsoluteCurrentPos += apStream->Read(pFile, uiTotalSize);

        const DdsPixelFormat& pixelFormat = pFile->header.ddspf;
        const bool bDX10 = (pixelFormat.dwFlags & DDPF_FOURCC) != 0 && pixelFormat.dwFourCC == DDS_FOURCC_DX10;
        const char* pFileBytes = reinterpret_cast<const char*>(pFile);
        const DdsHeaderDx10* pDx10Header = bDX10 ? reinterpret_cast<const DdsHeaderDx10*>(pFileBytes + sizeof(DdsFile)) : nullptr;
        const uint32_t uiDataOffset = sizeof(DdsFile) + (bDX10 ? sizeof(DdsHeaderDx10) : 0);
        const char* pTextureData = pFileBytes + uiDataOffset;
        const DXGI_FORMAT eFormat = pDx10Header ? pDx10Header->dxgiFormat : GetDdsDxgiFormat(pixelFormat);

        uint32_t uiDegrade = 1;
        TextureHeader header;
        header.usWidth = static_cast<uint16_t>(pFile->header.dwWidth);
        uint32_t uiMipCount = pFile->header.dwMipMapCount;
        header.usHeight = static_cast<uint16_t>(pFile->header.dwHeight);
        header.eFormat = static_cast<uint8_t>(eFormat);
        header.uiMipLevels = uiMipCount < 1 ? 1 : static_cast<uint8_t>(uiMipCount);
        header.bCube = (pFile->header.dwCaps2 & DDSCAPS2_CUBEMAP) != 0;
        header.unk07 = 0;

        Texture* pTexture = CreateTexture(header, abForceSRGB);
        if (pFile->header.dwWidth < 0x100 || pFile->header.dwHeight < 0x100 || !aAllowDegrade)
            uiDegrade = 0;
        pTexture->usFlags |= static_cast<uint8_t>(uiDegrade);

        LoadTextureData(pTexture, pTextureData, uiTotalSize - uiDataOffset, 0);
        MemoryManager::Instance().Deallocate(pFile, false);
        pResult = pTexture;
    }
    return pResult;
}
}   // namespace f4m_141d377a0

// @f4 0x141d37980
// BSGraphics::InitImagespaceLUT   bsgraphicsrenderer_resources.cpp:1017
namespace f4m_141d37990 {
namespace MemoryManager
{
class AutoScrapBuffer
{
public:
    AutoScrapBuffer(size_t aSize, size_t aAlignment);
    ~AutoScrapBuffer();

    void* m_pBuffer;
};
}

extern "C" void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(void* aPool);

struct Texture141d37990
{
    void* spSRV;            // 0x00
    void* spResource;       // 0x08
    uint64_t a10;           // 0x10
    uint64_t a18;           // 0x18
    uint64_t a20;           // 0x20
    uint64_t a28;           // 0x28
    union
    {
        uint64_t a30;       // 0x30
        struct
        {
            uint32_t pad30; // 0x30
            uint32_t refCount;  // 0x34
        };
    };
    uint32_t format;        // 0x38
    union
    {
        uint32_t flags3c;   // 0x3c
        uint8_t byte3c;     // 0x3c
    };
};

extern "C"
{
    extern ID3D11Device* BSGraphics_pDevice;
    extern uint8_t* BSGraphics_pData;
    extern unsigned int DAT_146541f88;
    extern Texture141d37990* DAT_146542018;
}

namespace BSGraphics
{
// src: PC_PDB_2019 0x141d37990
void InitImagespaceLUT()
{
    MemoryManager::AutoScrapBuffer buffer(0x4000, 8);

    uint8_t* pixels = (uint8_t*)buffer.m_pBuffer;
    uint32_t blue = 0;
    do
    {
        uint32_t green = 0;
        do
        {
            uint32_t red = 0;
            do
            {
                *pixels++ = (uint8_t)red;
                *pixels++ = (uint8_t)green;
                *pixels++ = (uint8_t)blue;
                *pixels++ = 0xff;
                red += 0x11;
            } while (red <= 0xff);
            green += 0x11;
        } while (green <= 0xff);
        blue += 0x11;
    } while (blue <= 0xff);

    D3D11_SUBRESOURCE_DATA srd;
    srd.pSysMem = buffer.m_pBuffer;
    srd.SysMemSlicePitch = 0x400;
    srd.SysMemPitch = 0x40;

    D3D11_TEXTURE3D_DESC desc;
    desc.Depth = 0x10;
    desc.Width = 0x10;
    desc.Height = 0x10;
    desc.MipLevels = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;

    ID3D11Texture3D* pD3DTex3D;
    BSGraphics_pDevice->CreateTexture3D(&desc, &srd, &pD3DTex3D);

    D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc = {};
    SRVDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE3D;
    SRVDesc.Texture3D.MipLevels = 1;

    void* pPool = *(void**)(*(uint8_t**)(BSGraphics_pData + 8) + 0x90);
    Texture141d37990* pTexture = (Texture141d37990*)BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(pPool);
    if (pTexture)
    {
        pTexture->spSRV = 0;
        pTexture->spResource = 0;
        pTexture->a10 = 0;
        pTexture->a18 = 0;
        pTexture->a20 = 0;
        pTexture->a28 = 0;
        pTexture->a30 = 0;
        pTexture->format = DAT_146541f88;
        pTexture->flags3c = 0;
    }
    else
    {
        pTexture = 0;
    }
    DAT_146542018 = pTexture;
    DAT_146542018->refCount = 1;
    DAT_146542018->spResource = 0;
    DAT_146542018->byte3c = 0;

    BSGraphics_pDevice->CreateShaderResourceView(pD3DTex3D, &SRVDesc, (ID3D11ShaderResourceView**)DAT_146542018);
    pD3DTex3D->Release();
}
}
}   // namespace f4m_141d37990

// @f4 0x141d37b40
// BSGraphics::CreateStreamingDDSTexture   bsgraphicsrenderer_resources.cpp:1078
namespace f4m_141d37b50 {
namespace BSResource {
struct ID {
  unsigned file, ext, dir;
};
} // namespace BSResource
namespace BSGraphics {
struct TextureHeader {
  unsigned short height, width;
  unsigned char mipCount, format, flags, tiling;
};
class Texture {
public:
  char pad00[0x3f];
  unsigned char flags;
};
Texture *CreateTexture(const TextureHeader &arHeader, bool abForceSRGB);
} // namespace BSGraphics
namespace BSTextureStreamer {
struct ChunkDesc {
  unsigned __int64 offset;
  unsigned packedSize, size;
  unsigned short first, last;
  unsigned align;
};
struct TextureDescHeader {
  BSResource::ID id;
  unsigned char dataFileIndex, chunkCount;
  unsigned short chunkOffset;
};
template <class T> struct NativeDesc : TextureDescHeader {
  T header;
};
struct ChunkReadDesc {
  unsigned *pSizes;
  void *pBuffer;
  unsigned short chunkCount, dataFileIndex;
  unsigned short firstChunk, lastChunk;
};
} // namespace BSTextureStreamer
extern BSTextureStreamer::ChunkDesc *BSTextureStreamer_TextureDescHeader_QChunkA(const BSTextureStreamer::TextureDescHeader *self);
extern bool BSGraphics_bEnableDegrades;
extern __declspec(thread) unsigned BSGraphics_uiLODLevel;

namespace BSGraphics {
bool CreateStreamingDDSTexture(const BSTextureStreamer::NativeDesc<TextureHeader> &arInDesc, Texture **ppTexture,
                               bool abForceSRGB, BSTextureStreamer::ChunkReadDesc &arOutDesc, bool aAllowDegrade);
}

// src: PC_PDB_2019 0x141d37b50
bool BSGraphics::CreateStreamingDDSTexture(const BSTextureStreamer::NativeDesc<TextureHeader> &arInDesc,
                                           Texture **ppTexture, bool abForceSRGB,
                                           BSTextureStreamer::ChunkReadDesc &arOutDesc, bool aAllowDegrade) {
  TextureHeader desc = arInDesc.header;
  unsigned faces = (desc.flags & 1) ? 6 : 1;
  unsigned mipCount = desc.mipCount;
  Texture *pTexture = CreateTexture(arInDesc.header, abForceSRGB);
  unsigned count = arInDesc.chunkCount;
  const BSTextureStreamer::ChunkDesc *pChunks = BSTextureStreamer_TextureDescHeader_QChunkA(&arInDesc);
  unsigned *pSizes = arOutDesc.pSizes;
  for (unsigned i = 0; i < count; ++i)
    pSizes[i] = pChunks[i].size;
  arOutDesc.pBuffer = 0;
  arOutDesc.chunkCount = arInDesc.chunkCount;
  arOutDesc.dataFileIndex = arInDesc.dataFileIndex;
  if (arInDesc.chunkCount != 1 && BSGraphics_bEnableDegrades && (desc.height >= 0x200 || desc.width >= 0x200) &&
      mipCount != 1 && faces != 6 && aAllowDegrade) {
    unsigned last = arInDesc.chunkCount - 1;
    unsigned first = (last == 3) + 1;
    unsigned mip = BSTextureStreamer_TextureDescHeader_QChunkA(&arInDesc)[first].first;
    unsigned limit = BSGraphics_uiLODLevel;
    if (limit > mip && limit <= mipCount - 1)
      mip = limit;
    while (mip > BSTextureStreamer_TextureDescHeader_QChunkA(&arInDesc)[first].last && first <= last)
      ++first;
    if (first <= last)
      BSTextureStreamer_TextureDescHeader_QChunkA(&arInDesc);
    pTexture->flags |= 1;
    arOutDesc.firstChunk = first;
    arOutDesc.lastChunk = last;
  } else {
    arOutDesc.firstChunk = 0;
    arOutDesc.lastChunk = arInDesc.chunkCount - 1;
  }
  *ppTexture = pTexture;
  return true;
}
}   // namespace f4m_141d37b50
