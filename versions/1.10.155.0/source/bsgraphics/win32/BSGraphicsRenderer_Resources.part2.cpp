#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141d35ab0
// BSGraphics::Renderer::SetTextureLoadLevel   bsgraphicsrenderer_resources.cpp:85
namespace f4m_141d35ac0 {
extern __declspec(thread) unsigned int BSGraphics_uiLODLevel;

// src: reasoned; stores the thread-local value (the second argument). Name unknown.
void BSGraphics_Renderer_SetTextureLoadLevel(void* unused, unsigned int value)
{
    BSGraphics_uiLODLevel = value;
}
}   // namespace f4m_141d35ac0

// @f4 0x141d35ae0
// BSGraphics::Renderer::ReadStreamingTextureData   bsgraphicsrenderer_resources.cpp:1128
namespace f4m_141d35af0 {
// src: PC_PDB_2019 0x141d35af0

namespace BSTextureStreamer
{
    struct Stream
    {
        void* pStreamDetail;                       // 0x00
        const void* pChunkA;                       // 0x08
        const unsigned int* puiUncompressedSizesA; // 0x10
        void* pPreload;                            // 0x18
        void* pRead;                               // 0x20
        void* pEventFlag;                          // 0x28
        void* pShadowBuffer;                       // 0x30
        unsigned int uiShadowBufferSize;           // 0x38
        unsigned int uiShadowAvail;                // 0x3c
        unsigned int uiChunkCount;                 // 0x40
        unsigned int uiCurrentChunk;               // 0x44
        unsigned int uiCurrentMip;                 // 0x48
        unsigned int uiFirstAvailChunk;            // 0x4c
        unsigned int uiLastAvailChunk;             // 0x50
    };

    void GetAvailableMipsFromStream(const Stream& arStream, unsigned int& aruiFirstMip, unsigned int& aruiLastMip);
    void GetChunkUncompressedSizesFromStream(const Stream& arStream, const unsigned int*& arpSizes, unsigned int& aruiChunkCount);
    bool ReadMipsToTexture(Stream& arStream, void* apData);
}

namespace BSGraphics
{
    class Renderer;
    class Texture;
}

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abZeroFill);
    void Deallocate(void* apData, bool abUnknown);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiInitFence);

    friend class BSGraphics::Renderer;
};

extern MemoryManager g_1438cc980;
extern unsigned int g_1438cce00;

namespace BSGraphics
{
    class Texture
    {
    public:
        void* pSRView;                          // 0x00
        void* pTexture2D;                       // 0x08
        void* pUAView;                          // 0x10
        void* pStreamData;                      // 0x18
        void* pRequestEventToWait;              // 0x20
        void* pHeader;                          // 0x28
        volatile unsigned int PendingRequests;  // 0x30
        unsigned int uiRefCount;                // 0x34
        unsigned int uiCreationFrame;           // 0x38
        unsigned char uiMinLOD;                 // 0x3c
        unsigned char uiDegradeLevel;           // 0x3d
        unsigned char usDesiredDegradeLevel;    // 0x3e
        unsigned char usFlags;                  // 0x3f
    };

    void LoadTextureData(Texture* apTexture, const char* apData, unsigned int auiSize, unsigned int auiFirstMip);

    class Renderer
    {
    public:
        bool ReadStreamingTextureData(Texture* apTexture, BSTextureStreamer::Stream& arStream);
    };
}

bool BSGraphics::Renderer::ReadStreamingTextureData(BSGraphics::Texture* apTexture, BSTextureStreamer::Stream& arStream)
{
    unsigned int uifirstmip = 0;
    unsigned int uilastmip = 0;
    BSTextureStreamer::GetAvailableMipsFromStream(arStream, uifirstmip, uilastmip);

    if (uifirstmip < apTexture->uiDegradeLevel)
    {
        const unsigned int* puiSizes = 0;
        unsigned int uichunkcount = 0;
        BSTextureStreamer::GetChunkUncompressedSizesFromStream(arStream, puiSizes, uichunkcount);

        unsigned int uitotalsize = 0;
        if (uichunkcount != 0)
        {
            const unsigned int* puiChunk = puiSizes;
            size_t uichunksleft = uichunkcount;
            do
            {
                uitotalsize += *puiChunk;
                ++puiChunk;
            } while (--uichunksleft != 0);
        }

        if (g_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&g_1438cc980, &g_1438cce00);

        unsigned char* pucA = (unsigned char*)g_1438cc980.Allocate(uitotalsize, 0, false);

        BSTextureStreamer::ReadMipsToTexture(arStream, pucA);
        BSGraphics::LoadTextureData(apTexture, (const char*)pucA, uitotalsize, uifirstmip);

        if (g_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&g_1438cc980, &g_1438cce00);

        g_1438cc980.Deallocate(pucA, false);
        return true;
    }
    return false;
}
}   // namespace f4m_141d35af0

// @f4 0x141d35bf0
// BSGraphics::Renderer::Create3DTextureFrom2D   bsgraphicsrenderer_resources.cpp:929
namespace f4m_141d35c00 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 BSGraphics_pDevice;

// Callees.  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* a_buffer, unsigned* a_fence);
void* MemoryManager_Allocate(void* a_buffer, unsigned __int64 a_size, unsigned int a_align, bool a_clear);
void* MemoryManager_Instance();
void* MemoryManager_GetThreadScrapHeap(void* a_manager);
void* ScrapHeap_Allocate(void* a_heap, unsigned __int64 a_size, unsigned int a_align);
void ScrapHeap_Deallocate(void* a_heap, void* a_memory);
void MemoryManager_Deallocate(void* a_buffer, void* a_memory, bool a_clear);
void* BSGraphics_ResourceCache_Get(void* a_cache);
void BSGraphics_GetSurfaceInfo(unsigned int a_width, unsigned int a_height, int a_format, unsigned int* a_slicePitch, unsigned int* a_pitch);

// Stream vtable order and buffer info.  // src: PDB 1.10.155
struct NiBinaryStream
{
    struct BufferInfo
    {
        void* pvBuffer;                     // 00
        unsigned __int64 uiTotalSize;       // 08
        unsigned __int64 uiBufferAllocSize; // 10
        unsigned __int64 uiBufferReadSize;  // 18
        unsigned __int64 uiBufferPos;       // 20
        unsigned __int64 uiStreamPos;       // 28
    };

    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 a_offset);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& a_info);
    virtual unsigned __int64 DoRead(void* a_buffer, unsigned __int64 a_bytes);

    unsigned __int64 m_uiAbsoluteCurrentPos;  // 08
};
struct BSResourceNiBinaryStream : NiBinaryStream
{
};

struct D3D11_SUBRESOURCE_DATA
{
    const void* pSysMem;         // 00
    unsigned int SysMemPitch;    // 08
    unsigned int SysMemSlicePitch; // 0c
};
struct D3D11_TEXTURE3D_DESC
{
    unsigned int Width;          // 00
    unsigned int Height;         // 04
    unsigned int Depth;          // 08
    unsigned int MipLevels;      // 0c
    int Format;                  // 10
    unsigned int Usage;          // 14
    unsigned int BindFlags;      // 18
    unsigned int CPUAccessFlags; // 1c
    unsigned int MiscFlags;      // 20
};
struct D3D11_SRV_Header
{
    int Format;                  // 00
    unsigned int ViewDimension;  // 04
};
union D3D11_SRV_Head
{
    D3D11_SRV_Header Fields;
    unsigned __int64 Qword;
};
union D3D11_SRV_Body
{
    unsigned int Texture3D[4];   // 00
    unsigned __int64 Qword[2];   // 00
};
struct D3D11_SHADER_RESOURCE_VIEW_DESC
{
    D3D11_SRV_Head Head;         // 00
    D3D11_SRV_Body Body;         // 08
};

struct UnknownVtbl
{
    void* reserved[2];
    void (*Release)(void* a_self);  // 10
};
struct Unknown
{
    UnknownVtbl* vtbl;
};
struct DeviceVtbl
{
    void* reserved[6];
    void (*CreateTexture3D)(void* a_self, void* a_desc, void* a_data, void** a_out);       // 30
    void (*CreateShaderResourceView)(void* a_self, void* a_texture, void* a_desc, void** a_out); // 38
};
struct D3DDevice
{
    DeviceVtbl* vtbl;
};

namespace BSGraphics
{
class Texture;
}

struct BSD3DResourceCreator
{
    char reserved[0x50];
    void* TextureCache;  // 50
};

namespace BSGraphics
{
class Renderer
{
public:
    bool bSkipNextPresent;                 // 00
    char reserved0[7];
    void* ResetRenderTargets;              // 08
    struct RendererData
    {
        char reserved[8];
        BSD3DResourceCreator* D3DResourceCreator; // 08
    } Data;                                // 10

    Texture* Create3DTextureFrom2D(BSResourceNiBinaryStream& arStream);
};
} // namespace BSGraphics

namespace BSGraphics
{
class Texture
{
public:
    void* pSRView;                 // 00
    void* pTexture2D;              // 08
    char reserved[0x24];           // 10
    unsigned int uiRefCount;       // 34
    char reserved2[4];             // 38
    unsigned char uiMinLOD;        // 3c
};
} // namespace BSGraphics

// src: PC_PDB_2019 0x141d35c00
BSGraphics::Texture* BSGraphics::Renderer::Create3DTextureFrom2D(BSResourceNiBinaryStream& arStream)
{
    void* texture3D;
    NiBinaryStream::BufferInfo kfileinfo;
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
    D3D11_TEXTURE3D_DESC desc;
    D3D11_SUBRESOURCE_DATA srd;
    unsigned __int64 nil = 0;
    kfileinfo.pvBuffer = (void*)nil;
    kfileinfo.uiTotalSize = nil;
    kfileinfo.uiBufferAllocSize = nil;
    kfileinfo.uiBufferReadSize = nil;
    kfileinfo.uiBufferPos = nil;
    kfileinfo.uiStreamPos = nil;
    arStream.GetBufferInfo(kfileinfo);

    unsigned int uiTotalSize = (unsigned int)kfileinfo.uiTotalSize;
    Texture* result = nullptr;
    if (uiTotalSize != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        void* data = MemoryManager_Allocate(DAT_1438cc980, uiTotalSize, 0, false);
        arStream.m_uiAbsoluteCurrentPos += arStream.DoRead(data, uiTotalSize);

        unsigned int flags = *(unsigned int*)((char*)data + 0x50);
        bool dxt = (flags & 4) != 0 && *(unsigned int*)((char*)data + 0x54) == 0x30315844;

        if ((flags & 0x40) != 0 &&
            *(unsigned int*)((char*)data + 0x58) == 24 &&
            *(unsigned int*)((char*)data + 0x10) == 256 &&
            *(unsigned int*)((char*)data + 0xc) == 16)
        {
            desc.Depth = 16;
            desc.Width = 16;
            desc.Height = 16;
            desc.MipLevels = 1;
            desc.Format = 28;
            desc.Usage = 0;
            desc.BindFlags = 8;
            desc.CPUAccessFlags = 0;
            desc.MiscFlags = (unsigned int)nil;

            void* instance = MemoryManager_Instance();
            void* heap = MemoryManager_GetThreadScrapHeap(instance);
            void* scratch = ScrapHeap_Allocate(heap, 0x4000, 8);

            unsigned int offset = 0x80 + (dxt ? 0x14 : 0);
            unsigned char* src = (unsigned char*)data + offset;
            unsigned char* dstBase = (unsigned char*)scratch;
            for (__int64 layer = 16; layer != 0; --layer)
            {
                unsigned char* dst = dstBase;
                for (__int64 row = 16; row != 0; --row)
                {
                    for (__int64 pixel = 4; pixel != 0; --pixel)
                    {
                        dst[2] = src[0];
                        dst[1] = src[1];
                        unsigned char red0 = src[2];
                        dst[3] = 0;
                        dst[0] = red0;
                        dst[6] = src[3];
                        dst[5] = src[4];
                        unsigned char red1 = src[5];
                        dst[7] = 0;
                        dst[4] = red1;
                        dst[10] = src[6];
                        dst[9] = src[7];
                        unsigned char red2 = src[8];
                        dst[11] = 0;
                        dst[8] = red2;
                        dst[14] = src[9];
                        dst[13] = src[10];
                        unsigned char red3 = src[11];
                        dst[15] = 0;
                        dst[12] = red3;
                        dst += 16;
                        src += 12;
                    }
                    dst += 960;
                }
                dstBase += 64;
            }

            srd.pSysMem = scratch;
            srd.SysMemPitch = (unsigned int)nil;
            srd.SysMemSlicePitch = (unsigned int)nil;
            BSGraphics_GetSurfaceInfo(desc.Width, desc.Height, desc.Format, &srd.SysMemSlicePitch, &srd.SysMemPitch);

            D3DDevice* device = (D3DDevice*)BSGraphics_pDevice;
            device->vtbl->CreateTexture3D(device, &desc, &srd, &texture3D);

            memset(&srvDesc, 0, sizeof(srvDesc));
            srvDesc.Head.Fields.Format = 28;
            srvDesc.Head.Fields.ViewDimension = 8;
            srvDesc.Body.Texture3D[1] = 1;

            BSD3DResourceCreator* creator = Data.D3DResourceCreator;
            result = (Texture*)BSGraphics_ResourceCache_Get(&creator->TextureCache);
            result->uiRefCount = 1;
            result->pTexture2D = (void*)nil;
            result->uiMinLOD = (unsigned char)nil;
            device = (D3DDevice*)BSGraphics_pDevice;
            device->vtbl->CreateShaderResourceView(device, texture3D, &srvDesc, (void**)&result->pSRView);
            ((Unknown*)texture3D)->vtbl->Release(texture3D);

            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            void* heap2 = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
            ScrapHeap_Deallocate(heap2, scratch);
        }

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, data, false);
    }
    return result;
}
}   // namespace f4m_141d35c00

// @f4 0x141d35f30
// BSGraphics::Renderer::LoadUpgradeTextureDataFromStream   bsgraphicsrenderer_resources.cpp:1298
namespace f4m_141d35f40 {
struct NiBinaryStream
{
    struct BufferInfo
    {
        void* pBuffer;
        unsigned __int64 uiSize;
        unsigned __int64 uiPos;
        unsigned __int64 uiUnk18;
        unsigned __int64 uiUnk20;
        unsigned __int64 uiUnk28;

        BufferInfo()
            : pBuffer(0), uiSize(0), uiPos(0), uiUnk18(0), uiUnk20(0), uiUnk28(0)
        {
        }
    };

    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(__int64 iNumBytes);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arInfo);
    virtual unsigned __int64 DoRead(void* apvBuffer, unsigned __int64 auiBytes);
    virtual unsigned __int64 DoWrite(const void* apvBuffer, unsigned __int64 auiBytes);

    unsigned __int64 Read(void* apvBuffer, unsigned __int64 auiBytes)
    {
        unsigned __int64 uiRead = DoRead(apvBuffer, auiBytes);
        uiCurrentPos += uiRead;
        return uiRead;
    }

    unsigned __int64 uiCurrentPos;
};

class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    void* spStream;
    void* pBuffer;
    unsigned __int64 uiStreamPos;
    unsigned int eLastError;
};

struct DdsPixelFormat
{
    unsigned int dwSize;
    unsigned int dwFlags;
    unsigned int dwFourCC;
    unsigned int dwRGBBitCount;
    unsigned int dwRBitMask;
    unsigned int dwGBitMask;
    unsigned int dwBBitMask;
    unsigned int dwABitMask;
};

struct DdsHeader
{
    unsigned int dwMagic;
    unsigned int dwSize;
    unsigned int dwFlags;
    unsigned int dwHeight;
    unsigned int dwWidth;
    unsigned int dwPitchOrLinearSize;
    unsigned int dwDepth;
    unsigned int dwMipMapCount;
    unsigned int dwReserved1[11];
    DdsPixelFormat ddspf;
    unsigned int dwCaps;
    unsigned int dwCaps2;
    unsigned int dwCaps3;
    unsigned int dwCaps4;
    unsigned int dwReserved2;
};

namespace BSGraphics
{
    class Texture
    {
    public:
        void* pSRView;
        void* pTexture2D;
        void* pUAView;
        void* pStreamData;
        void* pRequestEventToWait;
        unsigned char Header[8];
        unsigned int PendingRequests;
        unsigned int uiRefCount;
        unsigned int uiCreationFrame;
        unsigned char uiMinLOD;
        unsigned char uiDegradeLevel;
        unsigned char usDesiredDegradeLevel;
        unsigned char usFlags;
    };

    void LoadTextureData(Texture* apTexture, const char* apData, unsigned int auiDataSize, unsigned int auiDesiredDegradeLevel);

    class Renderer
    {
    public:
        void LoadUpgradeTextureDataFromStream(Texture* apTexture, BSResourceNiBinaryStream* apStream);
    };
}

extern "C" unsigned __int64 BSGraphics_uiTextureMemoryUpgradeLimit;
extern "C" unsigned __int64 BSGraphics_uiTotalTextureMemory;

// src: PC_PDB_2019 0x141d35f40
void BSGraphics::Renderer::LoadUpgradeTextureDataFromStream(BSGraphics::Texture* apTexture, BSResourceNiBinaryStream* apStream)
{
    if (!apStream)
        return;

    if ((apTexture->usFlags & 1) == 0)
        return;

    if ((apTexture->usFlags & 2) != 0)
        return;

    if (apTexture->uiDegradeLevel <= apTexture->usDesiredDegradeLevel)
        return;

    if (BSGraphics_uiTotalTextureMemory >= BSGraphics_uiTextureMemoryUpgradeLimit)
        return;

    NiBinaryStream::BufferInfo kfileinfo;
    apStream->GetBufferInfo(kfileinfo);

    unsigned int uiSize = static_cast<unsigned int>(kfileinfo.uiSize);
    char* pBuffer = new char[uiSize];
    apStream->Read(pBuffer, uiSize);

    const DdsHeader* pHeader = reinterpret_cast<const DdsHeader*>(pBuffer);
    unsigned int uiPixelFormatFlags = pHeader->ddspf.dwFlags;
    bool bIsDX10 = ((uiPixelFormatFlags & 4) != 0 && pHeader->ddspf.dwFourCC == 0x30315844);
    if ((uiPixelFormatFlags & 4) != 0 && pHeader->ddspf.dwFourCC == 0x30315844)
        bIsDX10 = true;

    unsigned int uiHeaderOffset = 0x80 + (bIsDX10 ? 0x14 : 0);
    BSGraphics::LoadTextureData(
        apTexture,
        pBuffer + uiHeaderOffset,
        uiSize - uiHeaderOffset,
        static_cast<unsigned int>(apTexture->usDesiredDegradeLevel));

    delete[] pBuffer;
}
}   // namespace f4m_141d35f40
