#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x141d356f0
// BSGraphics::Renderer::SetVertexBuffer   bsgraphicsrenderer_common.cpp:107
namespace f4m_141d35700 {
// src: intrusive handle reassignment in the Fallout 4 engine.  The holder at the
// second argument keeps a ref-counted pointer at offset 8; replacing it retains
// the incoming pointer before releasing the old one.
void BSGraphics_Renderer_IncRef(void* owner, void* ptr);
void BSGraphics_Renderer_DecRef(void* owner, void* ptr);

struct RefCountedHolder
{
    void* field0;
    void* ptr;
};

void BSGraphics_Renderer_SetVertexBuffer(void* owner, RefCountedHolder* holder, void* ptr)
{
    if (ptr == holder->ptr)
        return;

    if (ptr)
        BSGraphics_Renderer_IncRef(owner, ptr);

    void* oldPtr = holder->ptr;
    if (oldPtr)
        BSGraphics_Renderer_DecRef(owner, oldPtr);

    holder->ptr = ptr;
}
}   // namespace f4m_141d35700

// @f4 0x141d35750
// BSGraphics::Renderer::Create3DTextureFrom2D   bsgraphicsrenderer_common.cpp:98
namespace f4m_141d35760 {
namespace BSGraphics
{

class Texture;

}

namespace BSResource
{

class Location;

}

class BSResourceNiBinaryStream
{
public:
    BSResourceNiBinaryStream(const char* filename, bool write, BSResource::Location* location, bool fullReadHint);
    virtual ~BSResourceNiBinaryStream();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

namespace BSGraphics
{

class Renderer
{
public:
    Texture* BSGraphics_Renderer_Create3DTextureFrom2D(const char* apFilename);
    Texture* Create3DTextureFrom2D(BSResourceNiBinaryStream& stream);
};

}

// src: PC_PDB_2019 0x141d35760
BSGraphics::Texture* BSGraphics::Renderer::BSGraphics_Renderer_Create3DTextureFrom2D(const char* apFilename)
{
    BSResourceNiBinaryStream stream(apFilename, false, nullptr, false);
    return Create3DTextureFrom2D(stream);
}
}   // namespace f4m_141d35760

// @f4 0x141d357b0
// BSGraphics::Renderer::GetTextureMaxDegradeLevel   bsgraphicsrenderer_common.cpp:28
namespace f4m_141d357c0 {
uint32_t BSGraphics_Renderer_GetTextureMaxDegradeLevel()
{
    return 3;
}
}   // namespace f4m_141d357c0

// @f4 0x141d357c0
// BSGraphics::Renderer::RasterStateSetScissorRect   bsgraphicsrenderer_common.cpp:128
namespace f4m_141d357d0 {
namespace BSGraphics {

class RenderTargetManager {
public:
    unsigned int QCurrentRenderTargetWidth() const;
    unsigned int QCurrentRenderTargetHeight() const;
};

class Renderer {
public:
    void RasterStateSetScissorRect(unsigned int aLeft, unsigned int aTop, unsigned int aWidth, unsigned int aHeight);
    void RasterStateSetScissorRect(float aLeft, float aTop, float aRight, float aBottom);
};

}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;

// src: PC_PDB_2019 0x141d357d0
void BSGraphics::Renderer::RasterStateSetScissorRect(float aLeft, float aTop, float aRight, float aBottom)
{
    float width = (float)BSGraphics_gRenderTargetManager.QCurrentRenderTargetWidth();
    float height = (float)BSGraphics_gRenderTargetManager.QCurrentRenderTargetHeight();

    unsigned int left = (unsigned int)(width * aLeft);
    unsigned int right = (unsigned int)(width * aRight) + 1;
    unsigned int top = (unsigned int)(height * aTop);
    unsigned int bottom = (unsigned int)(height * aBottom) + 1;

    if (left)
        --left;
    if (top)
        --top;

    RasterStateSetScissorRect(left, top, right - left, bottom - top);
}
}   // namespace f4m_141d357d0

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

// @f4 0x141d35a30
// BSGraphics::Renderer::IsFormatSRGB   bsgraphicsrenderer_common.cpp:68
namespace f4m_141d35a40 {
uint8_t BSGraphics_Renderer_IsFormatSRGB(uint32_t argument1)



{

  uint8_t value1;

  

  value1 = 0;

  switch(argument1) {

  case 0x1d:

  case 0x48:

  case 0x4b:

  case 0x4e:

  case 0x5b:

  case 0x5d:

  case 99:

    value1 = 1;

  }

  return value1;

}
}   // namespace f4m_141d35a40

// @f4 0x142af6f20
// BSGraphics::`dynamic initializer for 'Timer_FrameDurationC''   bsgraphicsrenderer_common.cpp:25
namespace f4m_142af6f30 {
class BSFixedString;

extern BSFixedString Timer_FrameDurationC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSGraphics_destroy_Timer_FrameDurationC();
extern int atexit_f(void (*cleanup)());

void BSGraphics_init_Timer_FrameDurationC()
{
    BSFixedString_ctor(&Timer_FrameDurationC_f, "Frame Duration");
    atexit_f(BSGraphics_destroy_Timer_FrameDurationC);
}
}   // namespace f4m_142af6f30

// @f4 0x142af6f50
// BSGraphics::`dynamic initializer for 'iUseDXDeviceDebug''   bsgraphicsrenderer_common.cpp:22
namespace f4m_142af6f60 {
// src: placeholder name BSGraphics_init_iUseDXDeviceDebug (dynamic initializer for 'iUseDXDeviceDebug', PC_PDB_2019 0x142af6f60)

extern SettingT<INISettingCollection> BSGraphics_iUseDXDeviceDebug;
extern void BSGraphics_destroy_iUseDXDeviceDebug();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&BSGraphics_iUseDXDeviceDebug);
    }
};

int BSGraphics_init_iUseDXDeviceDebug()
{
    reinterpret_cast<SettingInit &>(BSGraphics_iUseDXDeviceDebug).SettingInit::SettingInit();
    return atexit(BSGraphics_destroy_iUseDXDeviceDebug);
}
}   // namespace f4m_142af6f60

// @f4 0x142bff850
// BSGraphics::`dynamic atexit destructor for 'Timer_FrameDurationC''
namespace f4m_142bff860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Timer_FrameDurationC_f;
void BSFixedString_dtor(void *object);

void BSGraphics_destroy_Timer_FrameDurationC() { BSFixedString_dtor(&Timer_FrameDurationC_f); }
}   // namespace f4m_142bff860

// @f4 0x142bff860
// BSGraphics::`dynamic atexit destructor for 'iUseDXDeviceDebug''
namespace f4m_142bff870 {
// src: placeholder name BSGraphics_destroy_iUseDXDeviceDebug (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff870)

extern SettingT<INISettingCollection> BSGraphics_iUseDXDeviceDebug;

void BSGraphics_destroy_iUseDXDeviceDebug()
{
    BSGraphics_iUseDXDeviceDebug.~SettingT();
}
}   // namespace f4m_142bff870
