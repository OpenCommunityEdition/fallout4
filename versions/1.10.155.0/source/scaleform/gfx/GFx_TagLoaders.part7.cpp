#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>

// @f4 0x14212f990
// Scaleform::GFx::GFx_SetBackgroundColorLoader   gfx_tagloaders.cpp:249
namespace f4m_14212f9a0 {
// src: PC_PDB_2019 0x14212f9a0

extern "C" char DAT_142eba5d0[];

namespace Scaleform {
namespace GFx {

class LoadProcess;
struct TagInfo;

class ExecuteTag {
public:
    void* vftable;
};

class SetBackgroundColorTag : public ExecuteTag {
public:
    char pad[8];

    SetBackgroundColorTag() {
        vftable = DAT_142eba5d0;
    }

    void Read(LoadProcess* p);
};

class DataAllocator {
    void* OverflowAlloc(size_t size);
public:
    void* pCurrent;
    size_t BytesLeft;

    void* Alloc(size_t size) {
        if (BytesLeft >= size) {
            void* p = pCurrent;
            pCurrent = (char*)pCurrent + size;
            BytesLeft -= size;
            return p;
        }
        return OverflowAlloc(size);
    }
};

namespace MovieDataDef {
    class LoadTaskData {
    public:
        char pad0[0x10];
        DataAllocator Allocator;
    };
}

class LoadProcess {
public:
    char pad0[0x38];
    MovieDataDef::LoadTaskData* pLoadData;

    template <class T>
    T* AllocTag() {
        T* p = (T*)pLoadData->Allocator.Alloc(sizeof(T));
        if (p) {
            new (p) T();
        }
        return p;
    }

    void AddExecuteTag(ExecuteTag* tag);
};

void GFx_SetBackgroundColorLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    SetBackgroundColorTag* pTag = p->AllocTag<SetBackgroundColorTag>();
    pTag->Read(p);
    p->AddExecuteTag(pTag);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14212f9a0

// @f4 0x14212fa00
// Scaleform::GFx::GFx_JpegTablesLoader   gfx_tagloaders.cpp:263
namespace f4m_14212fa10 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual __int64 s10(int, int);
};

extern unsigned char g_142eba790[];
extern unsigned char g_142eba7e0[];
void Scaleform_RefCountImpl_AddRef(__int64);
void Scaleform_RefCountImpl_Release(__int64);
__int64 JPEG_TablesHeader_ctor(__int64, __int64, __int64);
void GFx_LogBase_LogError(__int64, __int64);
void GFx_Stream_ReadToBuffer(__int64, __int64, int);
__int64 Render_ImageFileHandlerRegistry_GetReader(__int64, int);

void Scaleform_GFx_GFx_JpegTablesLoader(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1014;
    __int64 v1010;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1016;
    unsigned int v1017;
    __int64 v1018;
    unsigned int v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1024;
    __int64 v1025;
    __int64 v1023;
    __int64 v1026;
    __int64 v1028;
    __int64 v1027;
    unsigned int v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1033;
    __int64 v1034;
    __int64 v1036;
    __int64 v1035;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 24));
    v1014 = (__int64)((__int64)(a1));
    v1010 = (__int64)((__int64)(a0));
    v1005 = (__int64)(*(__int64*)((char*)(v1004) + 56));
    if (v1005 != (__int64)0) {
        v1006 = (__int64)(v1005);
        Scaleform_RefCountImpl_AddRef((__int64)(v1006));
        v1007 = (__int64)(v1005 + (__int64)24);
        v1008 = (unsigned int)((int)2);
        v1009 = (__int64)Render_ImageFileHandlerRegistry_GetReader((__int64)(v1007), (int)((int)(v1008)));
        if (v1009 == (__int64)0) {
            v1011 = (__int64)(v1010 + (__int64)32);
            v1012 = (__int64)((__int64)g_142eba7e0);
            GFx_LogBase_LogError((__int64)(v1011), (__int64)(v1012));
            v1013 = (__int64)(v1005);
            Scaleform_RefCountImpl_Release((__int64)(v1013));
            return;
        }
        if ((int)*(int*)((char*)(v1014) + 8) > (int)0) {
            v1016 = (__int64)(*(__int64*)((char*)(v1010) + 56));
            v1017 = (unsigned int)((unsigned int)0);
            v1018 = (__int64)(*(__int64*)((char*)(v1016) + 56));
            v1020 = (unsigned int)(v1017 + (unsigned int)32);
            v1021 = (__int64)((vc0*)(v1018))->s10((int)((int)(v1020)), (int)((int)(v1017)));
            if (v1021 != (__int64)0) {
                v1022 = (__int64)(*(__int64*)((char*)(v1010) + 56));
                v1024 = (__int64)(*(int*)((char*)(v1014) + 8));
                v1025 = (__int64)(*(__int64*)((char*)(v1022) + 56));
                v1023 = (__int64)(v1021);
                v1026 = (__int64)JPEG_TablesHeader_ctor((__int64)(v1023), (__int64)(v1025), (__int64)(v1024));
                v1028 = (__int64)(v1026);
            } else {
                v1028 = (unsigned int)((unsigned int)0);
            }
            v1027 = (__int64)(*(__int64*)((char*)(v1010) + 1048));
            if (v1027 == (__int64)0) {
                v1027 = (__int64)(v1010 + (__int64)80);
            }
            v1029 = (unsigned int)(*(int*)((char*)(v1014) + 8));
            v1030 = (__int64)(*(__int64*)((char*)(v1028) + 16));
            GFx_Stream_ReadToBuffer((__int64)(v1027), (__int64)(v1030), (int)((int)(v1029)));
            v1031 = (__int64)(v1028);
            Scaleform_RefCountImpl_AddRef((__int64)(v1031));
            v1032 = (__int64)(*(__int64*)((char*)(v1010) + 864));
            if (v1032 != (__int64)0) {
                if ((__int64)(v1028) & 1) { Scaleform_RefCountImpl_Release((__int64)(v1032)); } else { Scaleform_RefCountImpl_Release((__int64)(v1032)); }
            }
            v1033 = (__int64)(v1028);
            *(__int64*)((char*)(v1010) + 864) = (__int64)(v1028);
            Scaleform_RefCountImpl_Release((__int64)(v1033));
        }
        v1034 = (__int64)(v1005);
        Scaleform_RefCountImpl_Release((__int64)(v1034));
        return;
    }
    v1036 = (__int64)((__int64)g_142eba790);
    v1035 = (__int64)((__int64)(a0) + (__int64)32);
    GFx_LogBase_LogError((__int64)(v1035), (__int64)(v1036));
    return;
}
}   // namespace f4m_14212fa10

// @f4 0x14212ff40
// Scaleform::GFx::GFx_DefineBitsJpeg3Loader   gfx_tagloaders.cpp:487
namespace f4m_14212ff50 {
// Scaleform GFx tag loader: only the members this function uses, at their real offsets.
namespace Scaleform {

typedef unsigned char  UByte;
typedef unsigned short UInt16;
typedef unsigned long  UInt32;

namespace Render {
class ImageSource;
namespace JPEG { class TablesHeader; }
}

namespace GFx {

enum TagType
{
    Tag_DefineBitsJpeg4 = 90
};

struct TagInfo
{
    TagType TagType;        // 00
    int     TagOffset;      // 04
    int     TagLength;      // 08
    int     TagDataOffset;  // 0C
};

class ResourceId
{
public:
    explicit ResourceId(unsigned id) : Id(id) { }
    ResourceId(const ResourceId& src) : Id(src.Id) { }

    unsigned Id;    // 00
};

template <class C>
class LogBase
{
public:
    virtual ~LogBase();

    void LogParse(const char* pfmt, ...) const;
    void LogError(const char* pfmt, ...) const;
};

class Stream : public LogBase<Stream>
{
public:
    void Align() { UnusedBits = 0; }
    void EnsureBufferSize(int size)
    {
        if ((int)(DataSize - Pos) < size)
            PopulateBuffer(size);
    }
    UInt16 ReadU16()
    {
        Align();
        EnsureBufferSize(2);
        UInt16 val = UInt16(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
        Pos += 2;
        return val;
    }
    int Tell() const { return FilePos - DataSize + Pos; }

private:
    bool PopulateBuffer(int size);

public:
    uint64_t  uiUnknown08;      // meaning unknown
    uint64_t  uiUnknown10;      // meaning unknown
    uint64_t  uiUnknown18;      // meaning unknown
    uint64_t  uiUnknown20;      // meaning unknown
    UByte     CurrentByte;      // 28
    UByte     UnusedBits;       // 29
    uint64_t  uiUnknown30;      // meaning unknown (a string object)
    uint64_t  uiUnknown38;      // meaning unknown
    uint64_t  uiUnknown40;      // meaning unknown
    uint32_t  uiUnknown48;      // meaning unknown
    unsigned  Pos;              // 4C
    unsigned  DataSize;         // 50
    int       FilePos;          // 54
    uint64_t  uiUnknown58;      // meaning unknown
    UByte*    pBuffer;          // 60
    unsigned  BufferSize;       // 68
    UByte     BuiltinBuffer[512];   // 6C real built-in read buffer (the constructor sets BufferSize = 512)
    uint32_t  uiUnknown26C;     // meaning unknown
    uint64_t  uiUnknown270;     // meaning unknown
    uint64_t  uiUnknown278;     // meaning unknown
};


class MovieHeaderData
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown (a string)
    uint64_t uiUnknown58;   // meaning unknown (a string)
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
};

struct SWFProcessInfo
{
    Stream          Stream;         // 000
    MovieHeaderData Header;         // 280
    uint16_t        uiUnknown300;   // meaning unknown
    uint64_t        uiUnknown308;   // meaning unknown
};

class LoaderTask
{
public:
    virtual ~LoaderTask();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class MovieBindProcess;
class MovieDataDef
{
public:
    class LoadTaskData;
};
class TempBindData;
class ImportData;
class ResourceDataNode;
class FontDataUseNode;
class TimelineIODef;
class ExecuteTag;

template <class C>
class Ptr
{
public:
    C* pObject;
};

template <class T>
class Array
{
public:
    T*     Data;        // 00
    size_t Size;        // 08
    size_t Capacity;    // 10
};

class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }
    UInt16 ReadU16() { return GetStream()->ReadU16(); }
    UInt32 ReadU32();
    int Tell() { return GetStream()->Tell(); }
    void AddImageResource(ResourceId rid, Render::ImageSource* pimage);

    unsigned                    ParseFlags;             // 028
    Ptr<MovieBindProcess>       pBindProcess;           // 030
    Ptr<MovieDataDef::LoadTaskData> pLoadData;          // 038
    MovieDataDef*               pDataDef_Unsafe;        // 040
    uint64_t                    uiUnknown048;           // meaning unknown
    SWFProcessInfo              ProcessInfo;            // 050
    Ptr<Render::JPEG::TablesHeader> pJpegTables;            // 360
    unsigned                    LoadFlags;              // 368
    unsigned                    ImportIndex;            // 36C
    TempBindData*               pTempBindData;          // 370
    unsigned                    ImportDataCount;        // 378
    unsigned                    ResourceDataCount;      // 37C
    unsigned                    FontDataCount;          // 380
    ImportData*                 pImportDataLast;        // 388
    ImportData*                 pImportData;            // 390
    ResourceDataNode*           pResourceData;          // 398
    ResourceDataNode*           pResourceDataLast;      // 3A0
    FontDataUseNode*            pFontData;              // 3A8
    FontDataUseNode*            pFontDataLast;          // 3B0
    int                         LoadState;              // 3B8
    TimelineIODef*              pTimelineDef;           // 3C0
    Array<ExecuteTag*>          FrameTags[2];           // 3C8 real two-element array
    Array<ExecuteTag*>          InitActionTags;         // 3F8
    unsigned                    ASInitActionTagsNum;    // 410
    Stream*                     pAltStream;             // 418
};

// src: PC_PDB_2019 0x14212ff50
void GFx_DefineBitsJpeg3Loader(LoadProcess* p, const TagInfo& tagInfo)
{
    UInt16 characterId = p->ReadU16();
    UInt32 jpegSize = p->ReadU32();
    (void)jpegSize;

    if (tagInfo.TagType == Tag_DefineBitsJpeg4)
    {
        UInt16 deblocking = p->ReadU16();
        p->LogParse("  GFx_DefineBitsJpeg4Loader: charid = %d pos = %d deblocking = %d\n",
                    characterId, p->Tell(), deblocking);
    }
    else
    {
        p->LogParse("  GFx_DefineBitsJpeg3Loader: charid = %d pos = %d\n", characterId, p->Tell());
    }

    p->LogError("zlib or jpeglib are not linked - can't load jpeg+zipped image data!");
    p->AddImageResource(ResourceId(characterId), 0);
}

}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_14212ff50

// @f4 0x142130380
// Scaleform::GFx::GFx_DefineFontLoader   gfx_tagloaders.cpp:722
namespace f4m_142130390 {
namespace Scaleform {

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    volatile int RefCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

class Resource;

void GFx_Resource_Release(Resource* resource);

} // namespace Scaleform

namespace Scaleform { namespace Render {
class Font : public RefCountVImpl {};
}} // namespace Scaleform::Render

namespace Scaleform { namespace GFx {

template <class T>
class LogBase {
public:
    virtual ~LogBase();
    void LogParse(const char* pfmt, ...) const;
};

class LoadStates;

class LoaderTask {
public:
    virtual ~LoaderTask();
    char taskState[8];
    void* pLoadStates;
    LoadStates* pStates;
};

typedef unsigned short UInt16;

enum TagType : unsigned {
    Tag_DefineFont = 10,
    Tag_DefineFont2 = 48,
    Tag_DefineFont3 = 75,
    Tag_DefineCompactedFont = 1005
};

class Stream {
public:
    virtual ~Stream();
    unsigned char streamState[0x20];
    unsigned char CurrentByte;
    unsigned char UnusedBits;
    unsigned char bufferState[0x22];
    unsigned int Pos;
    int DataSize;
    int TagOffset;
    int bufferOffset;
    unsigned char* pBuffer;

private:
    bool PopulateBuffer(int bytesNeeded);

public:
    UInt16 ReadU16()
    {
        UnusedBits = 0;
        if (DataSize - (int)Pos < 2)
            PopulateBuffer(2);
        UInt16 value = static_cast<UInt16>((static_cast<UInt16>(pBuffer[Pos + 1]) << 8) | pBuffer[Pos]);
        Pos += 2;
        return value;
    }
};

struct TagInfo {
    TagType TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

class ExporterInfo {
public:
    enum ExportFlagConstants {
        EXF_GlyphsStripped = 0x10
    };
};

class FontHeap
{
public:
    virtual ~FontHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void CreateHeap();
    virtual void GetName();
    virtual void GetId();
    virtual void GetFlags();
    virtual void GetParentHeap();
    virtual void* Alloc(size_t size, unsigned flags);
};

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        unsigned char taskState[0x38];
        FontHeap* heap;
        unsigned char movieHeader[0x40];
        int exporterFormat;
        unsigned char exporterInfo[0x18];
        unsigned exporterFlags;
    };
};

class FontCompactorParams;

class FontState
{
public:
    unsigned char auxiliarySettings[0x40];
    FontCompactorParams* compactor;
};

class LoadStates
{
public:
    unsigned char loaderData[0x10];
    FontState* fontState;
};

class SWFProcessInfo {
public:
    Stream Stream;
};

class LoadProcess;

using Render::Font;

class ResourceId {
public:
    ResourceId(unsigned int id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}
    unsigned int Id;
};

class ResourceHandle {
public:
    unsigned int Type;
    Scaleform::Resource* pResource;

    ~ResourceHandle()
    {
        if (Type == 0 && pResource)
            Scaleform::GFx_Resource_Release(pResource);
    }
};

class FontData : public Font {};

class FontDataCompactedSwf : public Font {};

class FontDataCompactedGfx : public Font {};

FontDataCompactedGfx* GFx_FontDataCompactedGfx_ctor(void* memory);
FontDataCompactedSwf* GFx_FontDataCompactedSwf_ctor(void* memory);
FontData* GFx_FontData_ctor(void* memory);
void GFx_FontDataCompactedGfx_Read(FontDataCompactedGfx* font, LoadProcess* process, const TagInfo& tagInfo);
void GFx_FontDataCompactedSwf_Read(FontDataCompactedSwf* font, LoadProcess* process, const TagInfo& tagInfo);
void GFx_FontData_Read(FontData* font, LoadProcess* process, const TagInfo& tagInfo);

class LoadProcess : public LoaderTask, public LogBase<LoadProcess> {
public:
    unsigned ParseFlags;
    void* pBindProcess;
    MovieDataDef::LoadTaskData* pLoadData;
    MovieDataDef* pDataDef_Unsafe;
    void* parser;
    SWFProcessInfo ProcessInfo;
    char otherProcessState[0x360];
    Stream* pAltStream;

    Stream* GetStream() { Stream* stream = pAltStream; return stream ? stream : &ProcessInfo.Stream; }
    UInt16 ReadU16() { return GetStream()->ReadU16(); }
    ResourceHandle AddFontDataResource(ResourceId rid, Font* pfontData);
};

} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;

namespace Scaleform { namespace GFx {
void GFx_DefineFontLoader(LoadProcess* p, TagInfo const& tagInfo);
}}

// src: PC_PDB_2019 0x142130390
void Scaleform::GFx::GFx_DefineFontLoader(Scaleform::GFx::LoadProcess* p, Scaleform::GFx::TagInfo const& tagInfo)
{
    UInt16 fontId = p->ReadU16();
    p->LogParse("  Font: id = %d\n", fontId);

    MovieDataDef::LoadTaskData* loadData = p->pLoadData;
    bool stripped = false;
    if (loadData->exporterFormat && (loadData->exporterFlags & ExporterInfo::EXF_GlyphsStripped))
        stripped = true;

    Font* font;
    if (tagInfo.TagType == Tag_DefineCompactedFont)
    {
        void* memory = loadData->heap->Alloc(0xa8, 0);
        FontDataCompactedGfx* data = memory ? GFx_FontDataCompactedGfx_ctor(memory) : 0;
        GFx_FontDataCompactedGfx_Read(data, p, tagInfo);
        font = data;
    }
    else if ((tagInfo.TagType == Tag_DefineFont2 || tagInfo.TagType == Tag_DefineFont3)
        && !stripped && p->pStates->fontState->compactor)
    {
        void* memory = loadData->heap->Alloc(0xc0, 0);
        FontDataCompactedSwf* data = memory ? GFx_FontDataCompactedSwf_ctor(memory) : 0;
        GFx_FontDataCompactedSwf_Read(data, p, tagInfo);
        font = data;
    }
    else
    {
        void* memory = loadData->heap->Alloc(0x88, 0);
        FontData* data = memory ? GFx_FontData_ctor(memory) : 0;
        GFx_FontData_Read(data, p, tagInfo);
        font = data;
    }

    p->AddFontDataResource(ResourceId(fontId), font);
    if (font)
        font->Scaleform::RefCountVImpl::Release();
}
}   // namespace f4m_142130390

// @f4 0x142130620
// Scaleform::GFx::GFx_DefineFontInfoLoader   gfx_tagloaders.cpp:792
namespace f4m_142130630 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TagLoaders.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142130630
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class   File;
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    inline explicit ResourceId(UInt32 resId)                  { Id = resId; }
    inline ResourceId(const ResourceId &src)               { Id = src.Id; }
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform {
namespace GFx {
class ExecuteTag;
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct TextureGlyph;
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class FileOpenerBase : public State
{
};
class URLBuilder : public State
{
public:
    friend class LoadStates;
};
class ParseControl : public State
{
};
class StateBag : public FileTypeConstants
{
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace Render {
namespace JPEG {
struct ExtraData : public RefCountBase<ExtraData, Stat_Default_Mem>
{
};
struct TablesHeader : public ExtraData
{
};
}}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
public:
    inline void LogError(const char* pfmt, ...) const ;
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
    GFx::TagType TagType;
};
class Stream : public LogBase<Stream>
{
public:
    void            Align()  { UnusedBits = 0; }
    inline UInt16  ReadU16();
private:
    Log*            pLog;
    ParseControl*   pParseControl;
    unsigned        ParseFlags;
    Ptr<File>       pInput;
    UByte           CurrentByte;
    UByte           UnusedBits;
    StringDH        FileName;
    enum {
        Stream_TagStackSize = 2,
        Stream_BufferSize   = 512,
    };
    int             TagStack[Stream_TagStackSize];
    unsigned        TagStackEntryCount;
    unsigned        Pos;
    unsigned        DataSize;
    unsigned        FilePos;
    bool            ResyncFile;
    UByte*          pBuffer;
    unsigned        BufferSize;
    UByte           BuiltinBuffer[Stream_BufferSize];
    inline bool  EnsureBufferSize(int size);
    bool            PopulateBuffer(int size);
};
bool    Stream::EnsureBufferSize(int size)
{
    Align();
    if (((int)DataSize-(int)Pos) < size)
        return PopulateBuffer(size);
    return true;
}
UInt16      Stream::ReadU16()
{
    EnsureBufferSize(sizeof(UInt16));
    UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos+1]<<8));
    Pos += sizeof(UInt16);
    return val;
}
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
public:
    enum TaskType
    {
        Type_Computation    = 0x00010000,
        Type_IO             = 0x00020000,
        Type_Mask           = 0x00FF0000,
    };
    enum TaskId
    {
        Id_Unknown          = Type_Computation | 1,
        Id_MovieDecoding    = Type_Computation | 2,
        Id_MovieDataLoad    = Type_IO | 1,
        Id_MovieImageLoad   = Type_IO | 2,
        Id_MovieBind        = Type_IO | 3,
    };
protected:
    TaskId               ThisTaskId;
};
}}
namespace Scaleform {
namespace GFx {
class MovieBindProcess;
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
struct SWFProcessInfo
{
    GFx::Stream      Stream;
    UInt32           FileStartPos;
    MovieHeaderData  Header;
    UInt16           FileAttributes;
};
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates>         pLoadStates;
};
}}
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<class T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedLH_POD :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};
}
namespace Scaleform { namespace GFx {
template<class ContainerType>
class CompactedFont : public RefCountBaseNTS<CompactedFont<ContainerType>, StatMD_Fonts_Mem >
{
};
class FontCompactor : public RefCountBaseNTS<FontCompactor, StatMD_Fonts_Mem>
{
public:
    enum { SID = StatMD_Fonts_Mem };
};
}}
namespace Scaleform {
namespace GFx {
using Render::Font;
using Render::ShapeDataInterface;
class FontData : public Font
{
public:
    void            ReadFontInfo(Stream* in, TagType tagType);
};
}}
namespace Scaleform {
namespace GFx {
struct TempBindData;
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    };
    class LoadTaskData : public LoadTaskDataBase
    {
    public:
        Font*               GetFontData(ResourceId rid);
    };
};
}}
namespace Scaleform {
namespace GFx {
class ShapeDataBase : public ShapeDataInterface
{
};
}}
namespace Scaleform {
namespace GFx {
class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    typedef MovieDataDef::LoadTaskData LoadTaskData;
private:
    unsigned                ParseFlags;
    Ptr<MovieBindProcess>   pBindProcess;
    Ptr<LoadTaskData>       pLoadData;
    MovieDataDef*           pDataDef_Unsafe;
    SWFProcessInfo          ProcessInfo;
    Ptr<Render::JPEG::TablesHeader> pJpegTables;
    unsigned                LoadFlags;
    TempBindData*           pTempBindData;
    unsigned                ImportDataCount;
    unsigned                ResourceDataCount;
    unsigned                FontDataCount;
    ImportData*          pImportDataLast;
    ImportData*          pImportData;
    ResourceDataNode*    pResourceData;
    ResourceDataNode*    pResourceDataLast;
    FontDataUseNode*     pFontData;
    FontDataUseNode*     pFontDataLast;
    enum LoadStateType
    {
        LS_LoadingRoot      = 0,
        LS_LoadingSprite    = 1,
        LS_LoadState_Count
    };
    LoadStateType           LoadState;
    TimelineIODef*           pTimelineDef;
    typedef ArrayConstPolicy<32, 16, false> SizePolicyType;
    typedef Array<ExecuteTag*, Stat_Default_Mem, SizePolicyType> ExecuteTagArrayType;
    ExecuteTagArrayType     FrameTags[LS_LoadState_Count];
    ExecuteTagArrayType     InitActionTags;
    unsigned                ASInitActionTagsNum;
    Stream*                 pAltStream;
public:
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    inline UInt16   ReadU16()               { return GetStream()->ReadU16(); }
    inline Font*        GetFontData(ResourceId rid) { return pLoadData->GetFontData(rid); }
};
}}
namespace Scaleform { namespace GFx {
void    __stdcall GFx_DefineFontInfoLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    (tagInfo);
    UInt16  fontId = p->ReadU16();
    FontData* pfd = (FontData*)p->GetFontData(ResourceId(fontId));
    if (pfd)
    {
        pfd->ReadFontInfo(p->GetStream(), tagInfo.TagType);
    }
    else
    {
        p->LogError("GFx_DefineFontInfoLoader - can't find FontResource w/ id %d", fontId);
    }
}
}}
}   // namespace f4m_142130630

// @f4 0x142130940
// Scaleform::GFx::GFx_PlaceObject3Loader   gfx_tagloaders.cpp:871
namespace f4m_142130950 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 s8(__int64, __int64);
};

extern unsigned char DAT_142eba4d0[];
extern unsigned char DAT_142ebaad8[];
extern unsigned char DAT_142ebaaf0[];
__int64 GFx_LoadProcess_AddExecuteTag(__int64, __int64);
__int64 GFx_LogBase_LogError(__int64, __int64);
void GFx_LogBase_LogParse(__int64, __int64);
__int64 GFx_DataAllocator_OverflowAlloc(__int64, __int64, __int64);
void GFx_Stream_ReadToBuffer(__int64, __int64, int);
__int64 GFx_PlaceObject3Tag_ComputeDataSize(__int64);
unsigned char GFx_PlaceObject2Tag_HasEventHandlers(__int64);
void GFx_PlaceObject2Tag_RestructureForEventHandlers(__int64);

__int64 Scaleform_GFx_GFx_PlaceObject3Loader(__int64 a0)
{
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1022;
    __int64 v1023;
    __int64 v1028;
    __int64 v1037;
    __int64 v1038;
    unsigned char v1043;
    unsigned int v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    __int64 v1062;
    __int64 v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1086;
    __int64 v1088;
    __int64 v1091;
    __int64 v1092;
    __int64 v1105;
    unsigned int v1106;
    __int64 v1107;
    __int64 v1121;
    __int64 v1135;
    unsigned int v1136;
    __int64 v1150;
    __int64 v1151;
    unsigned char t7;
    v1006 = (__int64)((__int64)(a0));
    v1007 = (__int64)((__int64)DAT_142ebaad8);
    v1008 = (__int64)((__int64)(a0) + (__int64)32);
    GFx_LogBase_LogParse((__int64)(v1008), (__int64)(v1007));
    v1022 = (__int64)(*(__int64*)((char*)(v1006) + 1048));
    if (v1022 == (__int64)0) {
        v1022 = (__int64)(v1006 + (__int64)80);
    }
    v1023 = (__int64)(v1022);
    v1028 = (__int64)GFx_PlaceObject3Tag_ComputeDataSize((__int64)(v1023));
    v1037 = (__int64)(v1022);
    v1038 = (__int64)(v1028);
    v1043 = (unsigned char)GFx_PlaceObject2Tag_HasEventHandlers((__int64)(v1037));
    v1052 = (unsigned int)(v1043);
    if (v1043 != (unsigned char)0) {
        v1053 = (__int64)(*(__int64*)((char*)(v1006) + 56));
        v1038 = (__int64)(v1038 + (__int64)8);
        t7 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1053) + 208) & (unsigned char)8);
        if (t7 == (unsigned char)0) {
            v1054 = (__int64)(*(__int64*)((char*)(v1006) + 24));
            v1055 = (__int64)(*(__int64*)((char*)(v1054) + 72));
            if (v1055 == (__int64)0) {
                v1056 = (__int64)((__int64)DAT_142ebaaf0);
                v1057 = (__int64)(v1006 + (__int64)32);
                v1062 = (__int64)GFx_LogBase_LogError((__int64)(v1057), (__int64)(v1056));
                goto L142130a6b;
            }
            v1071 = (__int64)(*(__int64*)((char*)(v1055)));
            v1072 = (__int64)(v1038);
            v1073 = (__int64)(v1006);
            v1062 = (__int64)((vc0*)(v1055))->s8((__int64)(v1073), (__int64)(v1072));
            v1086 = (__int64)(v1062);
            goto L142130a2f;
        }
    }
    char* alloc = *(char**)((char*)(v1006) + 56);
    v1088 = (__int64)(v1038 + (__int64)22);
    alloc = (char*)((char*)(alloc) + (__int64)16);
    __int64 available = (__int64)(*(__int64*)((char*)(alloc) + 8));
    v1091 = (__int64)(v1088 & (__int64)(-8));
    if ((unsigned __int64)(v1091) <= (unsigned __int64)(available)) {
        char* oldPtr = *(char**)((char*)(alloc));
        v1086 = (__int64)(oldPtr);
        v1092 = (__int64)(available - v1091);
        v1062 = (__int64)(oldPtr + v1091);
        *(__int64*)((char*)(alloc) + 8) = (__int64)(v1092);
        *(char**)((char*)(alloc)) = (char*)(v1062);
    } else {
        v1062 = (__int64)GFx_DataAllocator_OverflowAlloc((__int64)(alloc), (__int64)(v1091), (__int64)(available));
        v1086 = (__int64)(v1062);
    }
    if (v1086 == (__int64)0) goto L142130a6b;
    v1062 = (__int64)((__int64)DAT_142eba4d0);
    *(__int64*)((char*)(v1086)) = (__int64)(v1062);
    L142130a2f:;
    if (v1086 != (__int64)0) {
        v1105 = (__int64)(v1022);
        if ((unsigned char)(v1052) != (unsigned char)0) {
            v1106 = (unsigned int)((unsigned int)(v1038) + (unsigned int)(-8));
            v1107 = (__int64)(v1086 + (__int64)16);
            GFx_Stream_ReadToBuffer((__int64)(v1105), (__int64)(v1107), (int)((int)(v1106)));
            v1121 = (__int64)(v1086 + (__int64)8);
            GFx_PlaceObject2Tag_RestructureForEventHandlers((__int64)(v1121));
        } else {
            v1135 = (__int64)(v1086 + (__int64)8);
            v1136 = (unsigned int)((unsigned int)(v1038));
            GFx_Stream_ReadToBuffer((__int64)(v1105), (__int64)(v1135), (int)((int)(v1136)));
        }
        v1150 = (__int64)(v1086);
        v1151 = (__int64)(v1006);
        v1062 = (__int64)GFx_LoadProcess_AddExecuteTag((__int64)(v1151), (__int64)(v1150));
    }
    L142130a6b:;
    return (__int64)(v1062);
}
}   // namespace f4m_142130950

// @f4 0x1421310d0
// Scaleform::GFx::GFx_RemoveObjectLoader   gfx_tagloaders.cpp:945
namespace f4m_1421310e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    uint8_t pad0[0x18];
    Object3* m18;
    unsigned char m20;
    uint8_t pad21[0x17];
    Object2* m38;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
    uint8_t pad11[0x7];
    void* m18;
    uint8_t pad20[0xb0];
    unsigned char md0;
};

struct Object3
{
    uint8_t pad0[0x48];
    Object4* m48;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual Object8* vf9(void*);
};

struct Object5
{
    Object6* m0;
    void* m8;
};

struct Object6
{
    uint8_t pad0[0x18];
    unsigned char m18;
};

struct Object7
{
    void* m0;
};

struct Object8
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*);
    unsigned short m8;
    uint8_t pada[0x6];
    unsigned short m10;
};

extern unsigned char DAT_142eba580[];
extern const char DAT_142ebab60[];
extern const char DAT_142ebaba8[];

void GFx_LoadProcess_AddExecuteTag(void*, Object8*);
void GFx_LogBase_LogError(void*, const char*);
void GFx_LogBase_LogParse(void*, const char*, int, int);
void* GFx_DataAllocator_OverflowAlloc(void*, int);

void Scaleform_GFx_GFx_RemoveObjectLoader(Object* apArg1)
{
    Object8* value9;
    if ((apArg1->m38->md0 & 8) == 0)
    {
        if (apArg1->m18->m48 == 0)
        {
            GFx_LogBase_LogError(&apArg1->m20, DAT_142ebab60);
            return;
        }
        Object8* result = (Object8*)apArg1->m18->m48->vf9(apArg1);
        value9 = result;
    }
    else
    {
        Object7* value7;
        Object2* sub2 = apArg1->m38;
        void* value3 = sub2->m18;
        Object5* sub = (Object5*)&sub2->m10;
        if ((unsigned __int64)value3 >= 0x18)
        {
            void* value4 = sub->m0;
            (&sub->m0)[0] = (Object6*)((uint8_t*)value4 + 0x18);
            (&sub->m8)[0] = (uint8_t*)((uint8_t*)value3 - 0x18);
            value7 = (Object7*)value4;
        }
        else
        {
            void* result2 = GFx_DataAllocator_OverflowAlloc(sub, 0x18);
            value7 = (Object7*)result2;
        }
        if (value7 == 0)
        {
            return;
        }
        (&value7->m0)[0] = DAT_142eba580;
        value9 = (Object8*)value7;
    }
    if (value9 != 0)
    {
        value9->vf8(apArg1);
        GFx_LogBase_LogParse(&apArg1->m20, DAT_142ebaba8, value9->m10, value9->m8);
        GFx_LoadProcess_AddExecuteTag(apArg1, value9);
    }
}
}   // namespace f4m_1421310e0

// @f4 0x142131270
// Scaleform::GFx::GFx_DoActionLoader   gfx_tagloaders.cpp:1788
namespace f4m_142131280 {
struct Object_142131280
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

struct Flags_142131280
{
    uint8_t unk00[0xd0];
    uint8_t flags;   
};

struct Inner_142131280
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    void* unk48;
};

struct Handler_142131280
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58(void* self, void* arg);
};

extern char DAT_142ebb020;
extern char DAT_142ebb070;

void GFx_LogBase_LogError(void* self, const char* message);

void Scaleform_GFx_GFx_DoActionLoader(Object_142131280* self, void* arg)
{
    Flags_142131280* flags = (Flags_142131280*)self->unk38;
    if (!(flags->flags & 8))
    {
        Inner_142131280* inner = (Inner_142131280*)self->unk18;
        Handler_142131280* handler = (Handler_142131280*)inner->unk48;
        if (handler == 0)
        {
            GFx_LogBase_LogError((uint8_t*)self + 0x20, &DAT_142ebb020);
            return;
        }
        handler->unk58(self, arg);
        return;
    }

    GFx_LogBase_LogError((uint8_t*)self + 0x20, &DAT_142ebb070);
}
}   // namespace f4m_142131280

// @f4 0x1421312c0
// Scaleform::GFx::GFx_ButtonCharacterLoader   gfx_tagloaders.cpp:1005
namespace f4m_1421312d0 {
extern const char DAT_142ebabd8[];

namespace Scaleform {
namespace GFx {

struct TagInfo {
    uint32_t TagType;
    uint32_t TagOffset;
    uint32_t TagLength;
    uint32_t TagDataOffset;
};

struct Stream {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint8_t field28;
    uint8_t UnusedBits;
    uint16_t field2a;
    uint32_t field2c;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint32_t field48;
    uint32_t Pos;
    uint32_t DataSize;
    uint32_t field54;
    uint64_t field58;
    uint8_t* pBuffer;
};

struct MemoryHeap {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void* Alloc(size_t size, void* info) = 0;
};

struct LoadTaskData {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    MemoryHeap* pHeap;
};

struct ButtonDef;

class LoadProcess {
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t LogBase;
    uint64_t field28;
    uint64_t field30;
    LoadTaskData* pLoadData;
    uint64_t field40;
    uint64_t field48;
    Stream ProcessStream;
    uint64_t fieldB8[0x60];
    uint32_t LoadState;
    uint32_t field3bc;
    uint64_t field3c0[11];
    Stream* pAltStream;
};

}
}

bool GFx_Stream_PopulateBuffer(Scaleform::GFx::Stream* stream, int32_t size);
void GFx_LogBase_LogParse(const void* logBase, const char* fmt, ...);
Scaleform::GFx::ButtonDef* GFx_ButtonDef_ctor(void* mem);
void GFx_ButtonDef_Read(Scaleform::GFx::ButtonDef* def, Scaleform::GFx::LoadProcess* p, uint32_t tagType);
void MovieDataDef_LoadTaskData_AddResource(Scaleform::GFx::LoadTaskData* loadData, uint32_t* rid, Scaleform::GFx::ButtonDef* def);
void GFx_Resource_Release(Scaleform::GFx::ButtonDef* def);

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 0x1421312d0
void GFx_ButtonCharacterLoader(LoadProcess* p, TagInfo const& tagInfo)
{
    Stream* stream = p->pAltStream;
    if (!stream) {
        stream = &p->ProcessStream;
    }

    uint32_t dataSize = stream->DataSize;
    stream->UnusedBits = 0;
    if (static_cast<int32_t>(dataSize - stream->Pos) < 2) {
        GFx_Stream_PopulateBuffer(stream, 2);
    }

    uint16_t chId = static_cast<uint16_t>(
        (static_cast<uint16_t>(stream->pBuffer[stream->Pos + 1]) << 8) |
        static_cast<uint16_t>(stream->pBuffer[stream->Pos]));
    stream->Pos += 2;

    GFx_LogBase_LogParse(&p->LogBase, DAT_142ebabd8, chId);

    void* mem = p->pLoadData->pHeap->Alloc(0x60, 0);
    ButtonDef* ch = mem ? GFx_ButtonDef_ctor(mem) : 0;

    GFx_ButtonDef_Read(ch, p, tagInfo.TagType);

    if (p->LoadState == 0) {
        uint32_t rid = chId;
        MovieDataDef_LoadTaskData_AddResource(p->pLoadData, &rid, ch);
    }

    if (ch) {
        GFx_Resource_Release(ch);
    }
}

}
}
}   // namespace f4m_1421312d0

// @f4 0x1421313c0
// Scaleform::GFx::GFx_FrameLabelLoader   gfx_tagloaders.cpp:237
namespace f4m_1421313d0 {
struct Object_142138f80;

struct RefObject_1421313d0
{
    uint64_t unk00;          
    long refCount;           
    uint32_t unk0c;          
};

struct Handle_1421313d0
{
    RefObject_1421313d0* object;    
    void* unk08;                    
};

static inline RefObject_1421313d0* untag_1421313d0(RefObject_1421313d0* value)
{
    return (RefObject_1421313d0*)((uintptr_t)value & ~(uintptr_t)3);
}

struct Destroyer_1421313d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* object);
};

struct NestedVTable_1421313d0
{
    virtual void unk00();
    virtual void dispatch(Handle_1421313d0* handle, void* extra);
    uint8_t unk08[0x30];     
    void* unk38;             
};

struct ExtraHolder_1421313d0
{
    uint8_t unk00[0x18];     
    void* unk18;             
};

struct OutParam_1421313d0
{
    uint8_t unk00[0x18];     
};

struct VTableObj88_1421313d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void dispatch(Handle_1421313d0* handle, void* extra);
};

struct MainObject_1421313d0
{
    uint8_t unk00[0x18];              
    ExtraHolder_1421313d0* unk18;     
    OutParam_1421313d0 unk20;         
    NestedVTable_1421313d0* unk38;    
    uint8_t unk40[0x10];              
    uint8_t unk50[0x368];             
    uint32_t unk3b8;                  
    uint8_t unk3bc[4];                
    VTableObj88_1421313d0* unk3c0;    
    uint8_t unk3c8[0x50];             
    void* unk418;                     
};

extern uint8_t DAT_142eba770;
extern Object_142138f80* Scaleform_Memory_pGlobalHeap;

void Scaleform_StringDH_ctor(Handle_1421313d0* out, void* source);
void GFx_Stream_ReadString(void* target, Handle_1421313d0* handle);
void GFx_LogBase_LogParse(void* out, void* name, void* value);

void Scaleform_GFx_GFx_FrameLabelLoader(MainObject_1421313d0* self)
{
    Handle_1421313d0 handle;
    Scaleform_StringDH_ctor(&handle, self->unk38->unk38);

    void* target = self->unk418;
    if (!target)
        target = &self->unk50;
    GFx_Stream_ReadString(target, &handle);

    ExtraHolder_1421313d0* holder = self->unk18;
    void* extra = holder->unk18;
    if (self->unk3b8 == 1)
        self->unk3c0->dispatch(&handle, extra);
    else
        self->unk38->dispatch(&handle, extra);

    RefObject_1421313d0* memberOwner = untag_1421313d0(handle.object);
    GFx_LogBase_LogParse(&self->unk20, &DAT_142eba770, &memberOwner->unk0c);

    RefObject_1421313d0* dying = untag_1421313d0(handle.object);
    if (_InterlockedDecrement(&dying->refCount) == 0)
        (*reinterpret_cast<Destroyer_1421313d0**>(&Scaleform_Memory_pGlobalHeap))->unk60(dying);
}
}   // namespace f4m_1421313d0

// @f4 0x142131950
// Scaleform::GFx::GFx_DoInitActionLoader   gfx_tagloaders.cpp:1803
namespace f4m_142131960 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_142131960;
struct Object2_142131960;
struct Object3_142131960;
struct Object4_142131960;

struct Object_142131960
{
    uint8_t pad0[0x18];
    Object3_142131960* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x17];
    Object2_142131960* m38; // +0x38
};

struct Object2_142131960
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

struct Object3_142131960
{
    uint8_t pad0[0x48];
    Object4_142131960* m48; // +0x48
};

struct Object4_142131960
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object_142131960*, void*);
};

void GFx_LogBase_LogError(void*, const char*, void*);

// Scaleform::GFx::GFx_DoInitActionLoader in the 2019 PC symbols; placeholder name kept (free function: 2 PDB params vs 3 in source)
void Scaleform_GFx_GFx_DoInitActionLoader(Object_142131960* apArg1, void* apArg2, void* apArg3)
{
    if ((apArg1->m38->md0 & 8) == 0)
    {
        if (apArg1->m18->m48 == 0)
        {
            GFx_LogBase_LogError(&apArg1->m20, "GFx_DoInitActionLoader - AS2 support is not installed. Tag is skipped.", apArg3);
            return;
        }
        apArg1->m18->m48->vf12(apArg1, apArg2);
        return;
    }
    GFx_LogBase_LogError(&apArg1->m20, "GFx_DoInitActionLoader - DoInitAction tag shouldn't appear in AS3 swf. Tag is skipped.", apArg3);
}
}   // namespace f4m_142131960

// @f4 0x1421319a0
// Scaleform::GFx::GFx_SetTabIndexLoader   gfx_tagloaders.cpp:1040
namespace f4m_1421319b0 {
extern void GFx_LogBase_LogParse(uint64_t, uint64_t);
extern void GFx_Stream_PopulateBuffer(uint64_t, uint64_t);

void Scaleform_GFx_GFx_SetTabIndexLoader(int64_t argument1)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x418);
  if (value1 == 0) {
    value1 = argument1 + 0x50;
  }
  *(uint8_t *)(value1 + 0x29) = 0;
  if (*(int *)(value1 + 0x50) - *(int *)(value1 + 0x4c) < 2) {
    GFx_Stream_PopulateBuffer((uint64_t)(value1), (uint64_t)(2));
  }
  *(int *)(value1 + 0x4c) = *(int *)(value1 + 0x4c) + 2;
  value1 = *(int64_t *)(argument1 + 0x418);
  if (value1 == 0) {
    value1 = argument1 + 0x50;
  }
  *(uint8_t *)(value1 + 0x29) = 0;
  if (*(int *)(value1 + 0x50) - *(int *)(value1 + 0x4c) < 2) {
    GFx_Stream_PopulateBuffer((uint64_t)(value1), (uint64_t)(2));
  }
  *(int *)(value1 + 0x4c) = *(int *)(value1 + 0x4c) + 2;
  GFx_LogBase_LogParse((uint64_t)(argument1 + 0x20), (uint64_t)("SetTabIndex (unused) \n"));
  return;
}
}   // namespace f4m_1421319b0

// @f4 0x142131a30
// Scaleform::GFx::GFx_MetadataLoader   gfx_tagloaders.cpp:1192
namespace f4m_142131a40 {
// src: PC_PDB_2019 0x142131a40

namespace Scaleform {
namespace GFx {

class Stream {
private:
    bool PopulateBuffer1();

public:
    virtual ~Stream();
    char pad08[0x20];
    unsigned char CurrentByte;
    unsigned char UnusedBits;
    char pad2A[0x22];
    unsigned int Pos;
    int DataSize;
    int TagOffset;
    int pad58;
    unsigned char* pBuffer;

    int GetTagEndPosition();

    unsigned char ReadU8() {
        UnusedBits = 0;
        if (DataSize - (int)Pos < 1)
            PopulateBuffer1();
        unsigned char value = pBuffer[Pos];
        Pos = Pos + 1;
        return value;
    }
};

class MovieDataDef {
public:
    class LoadTaskData {
    public:
        void SetMetadata(unsigned char*, unsigned int);
    };
};

template <class T>
class LogBase {
public:
    virtual ~LogBase();
    char pad08[8];
    void LogParse(const char*, ...) const;
};

class LoaderTask {
public:
    virtual ~LoaderTask();
    char pad08[0x18];
};

class LoadProcess : public LoaderTask, public LogBase<LoadProcess> {
public:
    char pad30[8];
    MovieDataDef::LoadTaskData* pLoadData;
    char pad40[0x10];
    Stream ProcessInfo;
    char padStream[0x360];
    Stream* pAltStream;

    Stream* GetStream() {
        return pAltStream ? pAltStream : &ProcessInfo;
    }
};

struct GlobalAllocVTable {
    void* pad00[10];
    void* (*allocate)(void*, __int64, unsigned int);
    void* pad58;
    void (*deallocate)(void*, void*);
};
struct GlobalAlloc {
    GlobalAllocVTable* vtbl;
};
extern "C" GlobalAlloc* Scaleform_Memory_pGlobalHeap;
extern "C" char DAT_142ebad00[];

struct TagInfo {
    unsigned int TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

void GFx_MetadataLoader(LoadProcess* p, TagInfo const& tagInfo) {
    Stream* stream = p->pAltStream ? p->pAltStream : &p->ProcessInfo;
    int tagEnd = stream->GetTagEndPosition();
    stream = p->pAltStream ? p->pAltStream : &p->ProcessInfo;
    int length = stream->DataSize;
    length -= stream->TagOffset;
    length -= stream->Pos;
    length += tagEnd;

    unsigned char* data = (unsigned char*)Scaleform_Memory_pGlobalHeap->vtbl->allocate(Scaleform_Memory_pGlobalHeap, length + 1, 0);
    if (data) {
        for (int i = 0; i < length; ++i) {
            Stream* current = p->pAltStream ? p->pAltStream : &p->ProcessInfo;
            data[i] = current->ReadU8();
        }

        p->pLoadData->SetMetadata(data, (unsigned int)length);
        int zeroAt = length < 0xff ? length : 0xff;
        data[zeroAt] = 0;
        p->LogParse(DAT_142ebad00, data);
        Scaleform_Memory_pGlobalHeap->vtbl->deallocate(Scaleform_Memory_pGlobalHeap, data);
    }
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142131a40

// @f4 0x142131b60
// Scaleform::GFx::GFx_FileAttributesLoader   gfx_tagloaders.cpp:1158
namespace f4m_142131b70 {
namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 Scaleform::GFx::Stream
class Stream
{
public:
    // src: PC_PDB_2019 0x14212f200
    uint16_t ReadU16()
    {
        UnusedBits = 0;
        if ((int)(DataSize - Pos) < 2)
            PopulateBuffer(2);
        uint16_t val = (uint16_t)(pBuffer[Pos] | ((uint16_t)pBuffer[Pos + 1] << 8));
        Pos += 2;
        return val;
    }

    uint8_t pad00[0x29];
    uint8_t UnusedBits;      // 0x29
    uint8_t pad2a[0x4c - 0x2a];
    unsigned int Pos;        // 0x4c
    unsigned int DataSize;   // 0x50
    uint8_t pad54[0x60 - 0x54];
    uint8_t* pBuffer;        // 0x60

private:
    // src: PC_PDB_2019 0x1422fa590
    bool PopulateBuffer(int size);
};

struct LoadTaskData_142131b70
{
    uint8_t pad00[0xd0];
    unsigned int FileAttributes;   // 0xd0
};

// src: PC_PDB_2019 Scaleform::GFx::SWFProcessInfo
struct SWFProcessInfo
{
    Stream Stream;
};

// src: PC_PDB_2019 Scaleform::GFx::LoadProcess
class LoadProcess
{
public:
    // src: PC_PDB_2019 0x142136160
    Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }

    uint8_t pad00[0x38];
    LoadTaskData_142131b70* pLoadData;   // 0x38
    uint8_t pad40[0x50 - 0x40];
    SWFProcessInfo ProcessInfo;          // 0x50
    uint8_t padStream[0x418 - 0x50 - sizeof(SWFProcessInfo)];
    Stream* pAltStream;                  // 0x418
};

// src: PC_PDB_2019 Scaleform::GFx::TagInfo
struct TagInfo
{
    int TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

// src: PC_PDB_2019 0x142131b70
void GFx_FileAttributesLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    p->pLoadData->FileAttributes = p->GetStream()->ReadU16();
}

}
}
}   // namespace f4m_142131b70

// @f4 0x142133550
// Scaleform::GFx::LoadProcess::AllocMovieDefClass<Scaleform::GFx::ImportData>   gfx_loadprocess.h:303
namespace f4m_142133560 {
namespace Scaleform {
struct StringLH {
    void* pData;
    StringLH() throw();
};

namespace GFx {

template <class T> struct AtomicPtr {
    T* volatile Value;
    T* Exchange(T* newValue) {
        T* old = Value;
        Value = newValue;
        return old;
    }
    AtomicPtr() {
        Exchange(0);
    }
};

struct ArrayDefaultPolicy {
    unsigned long long Capacity;
    ArrayDefaultPolicy() : Capacity(0) {}
};

struct ArrayData {
    void* Data;
    unsigned long long Size;
    ArrayDefaultPolicy Policy;
    ArrayData() : Data(0), Size(0) {}
};

struct ImportData {
    ArrayData Imports;
    StringLH SourceUrl;
    unsigned int Frame;
    unsigned int ImportIndex;
    AtomicPtr<ImportData> pNext;

    ImportData()
        : Frame(0), ImportIndex(0) {}
};

struct DataAllocator {
    char* pCursor;
    unsigned long long remaining;
    void* OverflowAlloc(unsigned long long size);
    void* Alloc(unsigned long long size) {
        void* p;
        if (remaining >= size) {
            p = pCursor;
            pCursor += size;
            remaining -= size;
        } else {
            p = OverflowAlloc(size);
        }
        return p;
    }
};

struct LoadTaskData {
    char reserved[0x10];
    DataAllocator Allocator;
};

struct LoadProcess {
    char reserved[0x38];
    LoadTaskData* pLoadData;
    template <class T> T* AllocMovieDefClass();
};

// src: PC_PDB_2019 0x142133560
template <>
ImportData* LoadProcess::AllocMovieDefClass<ImportData>() {
    void* mem = pLoadData->Allocator.Alloc(sizeof(ImportData));
    return mem ? new (mem) ImportData() : 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142133560

// @f4 0x1421335e0
// Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::GFxInitImportActions>   gfx_loadprocess.h:296
namespace f4m_1421335f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
    int m8; // +0x8
};

extern unsigned char DAT_142eba610[];
void* GFx_DataAllocator_OverflowAlloc(void*, int, void*);

void* GFx_LoadProcess_AllocTag(Object* apArg1)
{
    Object4* value6;
    if ((unsigned __int64)((unsigned __int64)apArg1->m38->m18) >= 0x10)
    {
        Object2* value = apArg1->m38;
        void* value2 = apArg1->m38->m18;
        void* value3 = apArg1->m38->m10;
        apArg1->m38->m10 = (Object3*)&apArg1->m38->m10->m10;
        value->m18 = ((uint8_t*)value2 - 0x10);
        value6 = (Object4*)value3;
    }
    else
    {
        void* result = GFx_DataAllocator_OverflowAlloc(&apArg1->m38->m10, 0x10, apArg1->m38);
        value6 = (Object4*)result;
    }
    if (value6 != 0)
    {
        value6->m8 = 0;
        value6->m0 = DAT_142eba610;
        return value6;
    }
    return 0;
}
}   // namespace f4m_1421335f0

// @f4 0x142133640
// Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::PlaceObject2Tag>   gfx_loadprocess.h:299
namespace f4m_142133650 {
extern uint8_t* DAT_142eba410;
uint8_t * GFx_DataAllocator_OverflowAlloc(uint8_t *, uint64_t);

uint8_t * GFx_LoadProcess_AllocTag_2(uint8_t *self,uint64_t a1)
{
    int64_t v1;
    uint8_t *v2;
    uint64_t v3;

    v1 = *(int64_t *)(self + 0x38);
    v3 = a1 + 0x16 & 0xfffffffffffffff8;
    if (!(v3 > *(uint64_t *)(v1 + 0x18))) {
        v2 = *(uint8_t **)(v1 + 0x10);
        *(uint8_t **)(v1 + 0x10) = v2 + v3;
        *(uint64_t *)(v1 + 0x18) = *(uint64_t *)(v1 + 0x18) - v3;
    }
    else {
        v2 = GFx_DataAllocator_OverflowAlloc((uint8_t *)(v1 + 0x10),v3);
    }
    if (v2 != (uint8_t *)0x0) {
        *(uint8_t ***)v2 = &DAT_142eba410;
        return v2;
    }
    return (uint8_t *)0x0;
}
}   // namespace f4m_142133650

// @f4 0x1421336a0
// Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::PlaceObject2Taga>   gfx_loadprocess.h:299
namespace f4m_1421336b0 {
extern uint8_t* DAT_142eba470;
uint8_t * GFx_DataAllocator_OverflowAlloc(uint8_t *, uint64_t);

uint8_t * GFx_LoadProcess_AllocTag_3(uint8_t *self,uint64_t a1)
{
    int64_t v1;
    uint8_t *v2;
    uint64_t v3;

    v1 = *(int64_t *)(self + 0x38);
    v3 = a1 + 0x16 & 0xfffffffffffffff8;
    if (!(v3 > *(uint64_t *)(v1 + 0x18))) {
        v2 = *(uint8_t **)(v1 + 0x10);
        *(uint8_t **)(v1 + 0x10) = v2 + v3;
        *(uint64_t *)(v1 + 0x18) = *(uint64_t *)(v1 + 0x18) - v3;
    }
    else {
        v2 = GFx_DataAllocator_OverflowAlloc((uint8_t *)(v1 + 0x10),v3);
    }
    if (v2 != (uint8_t *)0x0) {
        *(uint8_t ***)v2 = &DAT_142eba470;
        return v2;
    }
    return (uint8_t *)0x0;
}
}   // namespace f4m_1421336b0

// @f4 0x142133700
// Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::PlaceObject3Tag>   gfx_loadprocess.h:299
namespace f4m_142133710 {
extern void* DAT_142eba4d0[];

namespace Scaleform
{
    namespace GFx
    {
        class PlaceObject3Tag
        {
        public:
            PlaceObject3Tag() : vptr(DAT_142eba4d0) {}

            void* vptr;
            uint8_t m_pad[0x8];
        };

        class DataAllocator
        {
        public:
            void* Alloc(size_t size)
            {
                size = (size + 7) & ~static_cast<size_t>(7);
                if (size <= BytesLeft)
                {
                    void* p = pCurrent;
                    pCurrent += size;
                    BytesLeft -= size;
                    return p;
                }
                return OverflowAlloc(size);
            }

        private:
            void* OverflowAlloc(size_t bytes);

            uint8_t* pCurrent;
            size_t BytesLeft;
        };

        class LoadTaskData
        {
        public:
            uint8_t m_pad[0x10];
            DataAllocator TagDataAllocator;
        };

        class LoadProcess
        {
        public:
            template <class TagType>
            TagType* AllocTag(unsigned __int64 len);

            uint8_t m_pad[0x38];
            LoadTaskData* pLoadData;
        };
    }
}

// src: PC_PDB_2019 0x142133710
template <>
Scaleform::GFx::PlaceObject3Tag* Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::PlaceObject3Tag>(unsigned __int64 len)
{
    void* mem = pLoadData->TagDataAllocator.Alloc(sizeof(PlaceObject3Tag) + len - 1);
    if (mem)
    {
        return new (mem) PlaceObject3Tag();
    }
    return 0;
}
}   // namespace f4m_142133710

// @f4 0x1421337b0
// Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::RemoveObject2Tag>   gfx_loadprocess.h:296
namespace f4m_1421337c0 {
extern void* DAT_142eba530;
void* GFx_DataAllocator_OverflowAlloc(void* buffer, uint32_t size);

struct Pool_1421337c0
{
    uint8_t* buffer;                      
    uint64_t remaining;                   
};

struct Object_1421337c0
{
    uint8_t unk00[0x10];                  
    Pool_1421337c0 pool;                  
};

struct Context_1421337c0
{
    uint8_t unk00[0x38];                  
    Object_1421337c0* allocator;       
};

void* GFx_LoadProcess_AllocTag_4(Context_1421337c0* context)
{
    Object_1421337c0* allocator = context->allocator;
    Pool_1421337c0* pool = &allocator->pool;
    uint64_t remaining = pool->remaining;
    void* result;

    if (remaining >= 0x10)
    {
        result = pool->buffer;
        pool->buffer = (uint8_t*)result + 0x10;
        pool->remaining = remaining - 0x10;
        result = result;
    }
    else
    {
        result = GFx_DataAllocator_OverflowAlloc(pool, 0x10);
    }

    if (result != 0)
    {
        *(void**)result = &DAT_142eba530;
        return result;
    }

    result = 0;
    return result;
}
}   // namespace f4m_1421337c0

// @f4 0x142133810
// Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::RemoveObjectTag>   gfx_loadprocess.h:296
namespace f4m_142133820 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// RemoveObjectTag's vtable
extern unsigned char DAT_142eba580[];

namespace Scaleform {
namespace GFx {
class DataAllocator
{
public:
    void* OverflowAlloc(unsigned __int64 bytes, void* owner);
    unsigned char* pCurrent;
    unsigned __int64 BytesLeft;
};

struct LoadTaskData
{
    uint8_t pad0[0x10];
    DataAllocator TagMemAllocator;
};

class RemoveObjectTag
{
public:
    void* vtable;
    uint8_t pad8[0x8];
    unsigned short Id;
};

class LoadProcess
{
public:
    template <class T>
    T* AllocTag();
    uint8_t pad0[0x38];
    LoadTaskData* pLoadData;
};
}
}

void* GFx_DataAllocator_OverflowAlloc(Scaleform::GFx::DataAllocator*, unsigned __int64, void*);

namespace Scaleform {
namespace GFx {
// src: PC_PDB_2019 0x142133820
template <>
RemoveObjectTag* LoadProcess::AllocTag<RemoveObjectTag>()
{
    void* mem;
    if (pLoadData->TagMemAllocator.BytesLeft >= sizeof(RemoveObjectTag))
    {
        LoadTaskData* data = pLoadData;
        unsigned __int64 left = pLoadData->TagMemAllocator.BytesLeft;
        unsigned char* current = pLoadData->TagMemAllocator.pCurrent;
        pLoadData->TagMemAllocator.pCurrent = current + sizeof(RemoveObjectTag);
        data->TagMemAllocator.BytesLeft = left - sizeof(RemoveObjectTag);
        mem = current;
    }
    else
    {
        mem = GFx_DataAllocator_OverflowAlloc(&pLoadData->TagMemAllocator, sizeof(RemoveObjectTag), pLoadData);
    }
    if (mem != 0)
    {
        RemoveObjectTag* tag = static_cast<RemoveObjectTag*>(mem);
        tag->vtable = DAT_142eba580;
        return tag;
    }
    return 0;
}
}
}
}   // namespace f4m_142133820

// @f4 0x142133870
// Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::SetBackgroundColorTag>   gfx_loadprocess.h:296
namespace f4m_142133880 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eba5d0[];
void* GFx_DataAllocator_OverflowAlloc(void*, int, void*);

void* GFx_LoadProcess_AllocTag_5(Object* apArg1)
{
    Object4* value6;
    if ((unsigned __int64)((unsigned __int64)apArg1->m38->m18) >= 0x10)
    {
        Object2* value = apArg1->m38;
        void* value2 = apArg1->m38->m18;
        void* value3 = apArg1->m38->m10;
        apArg1->m38->m10 = (Object3*)&apArg1->m38->m10->m10;
        value->m18 = ((uint8_t*)value2 - 0x10);
        value6 = (Object4*)value3;
    }
    else
    {
        void* result = GFx_DataAllocator_OverflowAlloc(&apArg1->m38->m10, 0x10, apArg1->m38);
        value6 = (Object4*)result;
    }
    if (value6 != 0)
    {
        value6->m0 = DAT_142eba5d0;
        return value6;
    }
    return 0;
}
}   // namespace f4m_142133880

// @f4 0x142133e60
// Scaleform::Render::JPEG::ExtraData::ExtraData   jpeg_imagefile.h:96
namespace f4m_142133e70 {
namespace Scaleform {

class MemoryHeap_133e70;

struct MemoryHeapVTable {
    uint8_t pad00[0x50];
    void* (*Alloc)(MemoryHeap_133e70* heap, uint64_t size, uint32_t flags);
};

class MemoryHeap_133e70 {
public:
    MemoryHeapVTable* vtable;
};

namespace Render {
namespace JPEG {

class ExtraData {
public:
    ExtraData(MemoryHeap_133e70* heap, uint64_t sz);

    const void* vtable;
    volatile uint32_t refCount;
    uint32_t pad0C;
    uint8_t* Data;
    uint64_t Size;
};

}
}
}

extern const void* const DAT_142d274a0;
extern const void* const DAT_142eba320;

// src: PC_PDB_2019 0x142133e70
Scaleform::Render::JPEG::ExtraData::ExtraData(Scaleform::MemoryHeap_133e70* heap, uint64_t sz)
{
    Size = sz;
    vtable = &DAT_142d274a0;
    refCount = 1;
    vtable = &DAT_142eba320;
    Data = (uint8_t*)heap->vtable->Alloc(heap, sz, 0);
}
}   // namespace f4m_142133e70

// @f4 0x142133f80
// Scaleform::GFx::ImportData::ImportData   gfx_moviedef.h:169
namespace f4m_142133f90 {
// Scaleform's tag loader builds an ImportData record for every <Import> tag it reads.
// Only the pieces this constructor touches are spelled out: the dynamic array of the
// imported symbols, the URL they come from, the frame that requested them and the link
// to the next record of the same frame.

namespace Scaleform {

// The allocation policy the lightweight arrays use when they grow.
class ArrayDefaultPolicy {
};

// ArrayLH: a dynamic array with a small static reserve.
template <class T, int STATIC_SIZE, class POLICY>
class ArrayLH {
public:
    ArrayLH();

    T* pData;                   // +0x00  heap block holding the elements
    unsigned __int64 Size;      // +0x08  element count
    unsigned __int64 Capacity;  // +0x10  elements the block holds
};

template <class T, int STATIC_SIZE, class POLICY>
ArrayLH<T, STATIC_SIZE, POLICY>::ArrayLH() : pData(0), Size(0), Capacity(0) {}

// StringLH: a heap string with a small static reserve.
class StringLH {
public:
    StringLH();

    const char* pData;  // +0x00
};

// AtomicPtr: a pointer that is published whole, so the loader never caches it in a
// register across an access.  A pointer is published explicitly, so the field holds
// nothing until the owning object assigns one.
template <class T>
class AtomicPtr {
public:
    AtomicPtr() {}

    // Publishes a pointer and answers with the value now published.
    T* operator=(T* value)
    {
        p = value;
        return p;
    }

    T* volatile p;
};

}  // namespace Scaleform

namespace Scaleform {
namespace GFx {

// One imported symbol: the name it is bound to and the value it resolves to.
struct ImportSymbol {
    const char* pName;
    void* pValue;
};

class ImportData {
public:
    explicit ImportData();

    Scaleform::ArrayLH<ImportSymbol, 2, Scaleform::ArrayDefaultPolicy> Imports;  // +0x00
    Scaleform::StringLH SourceUrl;  // +0x18

    // The frame that requested the imports and the index of this record in it share
    // one word, and the constructor clears both of them at once.
    union {
        struct {
            unsigned int Frame;        // +0x20
            unsigned int ImportIndex;  // +0x24
        };
        volatile unsigned __int64 FrameAndIndex;  // +0x20
    };

    Scaleform::AtomicPtr<ImportData> pNext;  // +0x28
};

// src: PC_PDB_2019 0x142133f90
ImportData::ImportData()
    : SourceUrl(), FrameAndIndex(0)
{
    pNext = 0;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142133f90

// @f4 0x142134060
// Scaleform::GFx::ResourceHandle::ResourceHandle   gfx_resourcehandle.h:92
namespace f4m_142134070 {
extern void GFx_Resource_AddRef(void);

int * GFx_ResourceHandle_ctor(int *argument1,int *argument2)
{
  int value1;
  int64_t value2;

  value1 = *argument2;
  *argument1 = value1;
  value2 = *(int64_t *)(argument2 + 2);
  *(int64_t *)(argument1 + 2) = value2;
  if ((value1 == 0) && (value2 != 0)) {
    GFx_Resource_AddRef();
  }
  return argument1;
}
}   // namespace f4m_142134070

// @f4 0x1421341d0
// Scaleform::Render::JPEG::TablesHeader::TablesHeader   jpeg_imagefile.h:120
namespace f4m_1421341e0 {
struct Object;
struct Object2;

struct Object
{
    void* volatile m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(void*, int);
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eba320[];
extern unsigned char DAT_142eba330[];

Object* JPEG_TablesHeader_ctor(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m18 = apArg3;
    (&apArg1->m0)[0] = DAT_142d274a0;
    apArg1->m8 = 1;
    (&apArg1->m0)[0] = DAT_142eba320;
    int zero = 0;
    apArg1->m10 = (apArg2->vf10(apArg3, zero));
    (&apArg1->m0)[0] = DAT_142eba330;
    return apArg1;
}
}   // namespace f4m_1421341e0

// @f4 0x142134320
// Scaleform::GFx::TextureGlyphData::TextureGlyphData   gfx_fontresource.h:143
namespace f4m_142134330 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    int m10;
    int m14;
    int m18;
    int m1c;
    unsigned char m20;
    uint8_t pad21[0x17];
    void* m38;
    unsigned char m40;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char DAT_142eba360[];
extern "C" void Scaleform_ArrayData_Resize(Object2*, uint64_t, unsigned char);

Object* GFx_TextureGlyphData_ctor(Object* apArg1, uint32_t apArg2, unsigned char apArg3)
{
    apArg1->m8 = 1;
    apArg1->m0 = DAT_142eba360;
    (&apArg1->m10)[0] = 0x30;
    apArg1->m14 = 3;
    apArg1->m18 = 0x400;
    apArg1->m1c = 0x400;
    Object2* sub = (Object2*)&apArg1->m20;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = apArg3;
    Scaleform_ArrayData_Resize(sub, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_142134330

// @f4 0x1421349f0
// Scaleform::GFx::SubImageResourceInfo::~SubImageResourceInfo
namespace f4m_142134a00 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_RefCountNTSImplCore_dtor(void*);
void GFx_Resource_Release(void*);

void GFx_SubImageResourceInfo_dtor(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        GFx_Resource_Release(apArg1->m18);
    }
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace f4m_142134a00

// @f4 0x1421353c0
// Scaleform::GFx::SubImageResourceInfo::`scalar deleting destructor'
namespace f4m_1421353d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*);
void GFx_Resource_Release(void*, int);

void* GFx_SubImageResourceInfo_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        GFx_Resource_Release(apArg1->m18, apArg2);
    }
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421353d0

// @f4 0x142135550
// Scaleform::GFx::LoadProcess::AddCharacter   gfx_loadprocess.h:321
namespace f4m_142135560 {
struct Target_142135560
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

struct Out_142135560
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

void MovieDataDef_LoadTaskData_AddResource(void* arg0, uint32_t* value, void* arg2);

void GFx_LoadProcess_AddCharacter(Target_142135560* target, uint32_t* source, Out_142135560* out)
{
    uint32_t value = *source;
    void* field = target->unk38;
    out->unk18 = value;
    uint32_t local = value;
    MovieDataDef_LoadTaskData_AddResource(field, &local, out);
}
}   // namespace f4m_142135560

// @f4 0x142135d50
// Scaleform::GFx::GFx_CreateImageFileResourceHandle   gfx_tagloaders.cpp:1238
namespace f4m_142135d60 {
namespace Scaleform {
class RefCountNTSImpl;
namespace GFx {
class Resource;
}
}
int * Scaleform_GFx_GFx_CreateImageFileResourceHandle(int *a1,uint8_t *a2,uint32_t *a3,char *a4,char *a5, uint16_t a6,uint16_t a7,uint16_t a8);
namespace Scaleform {
namespace GFx {
class Resource {
public:
    void AddRef();
    void Release();
};
}
class RefCountNTSImpl {
public:
    void Release() const;
};
}

extern uint8_t DAT_142eba300;
extern int64_t * Scaleform_Memory_pGlobalHeap;

uint8_t Scaleform_String_ctor(uint8_t *);
void Scaleform_String_op_assign(uint8_t *, char *);
uint8_t GFx_ResourceFileInfo_ctor(uint8_t *);

uint8_t * GFx_LoadProcess_AddDataResource(uint8_t *, uint8_t *, uint8_t, uint8_t *);
uint8_t * GFx_ImageFileResourceCreator_CreateImageFileResourceData(uint8_t *, uint8_t *);

int * Scaleform_GFx_GFx_CreateImageFileResourceHandle(int *a1,uint8_t *a2,uint32_t *a3,char *a4,char *a5, uint16_t a6,uint16_t a7,uint16_t a8)
{
    uint8_t *self;
    int *v1;
    uint8_t *v2;
    uint8_t *v3;
    uint32_t home_8;
    struct { int f0 [2]; uint8_t *f1; } m_s48;
    struct { int64_t *f0; uint64_t f1; } m_s38;

    *a1 = 0;
    a1[2] = 0;
    a1[3] = 0;
    self = (uint8_t *)(*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(*Scaleform_Memory_pGlobalHeap + 0x50))(Scaleform_Memory_pGlobalHeap,0x38,0);
    if (self != (uint8_t *)0x0) {
        GFx_ResourceFileInfo_ctor(self);
        *(uint8_t ***)self = (uint8_t **)(&DAT_142eba300);
        Scaleform_String_ctor((uint8_t *)(self + 0x30));
        *(uint32_t *)(self + 0x28) = 0;
        *(uint32_t *)(self + 0x2c) = 1;
        Scaleform_String_op_assign((uint8_t *)(self + 0x20),a4);
        Scaleform_String_op_assign((uint8_t *)(self + 0x30),a5);
        v1 = (int *)(*(int64_t *)(a2 + 0x38) + 0x80);
        if (*(int *)(*(int64_t *)(a2 + 0x38) + 0x80) == 0) {
            v1 = (int *)0x0;
        }
        *(int **)(self + 0x18) = v1;
        *(uint32_t *)(self + 0x10) = (uint32_t)a6;
        *(uint16_t *)(self + 0x28) = a7;
        *(uint16_t *)(self + 0x2a) = a8;
        if ((*a3 & 0xfff0000) == 0x60000) {
            *(uint32_t *)(self + 0x2c) = 3;
        }
        home_8 = *a3;
        v2 = GFx_ImageFileResourceCreator_CreateImageFileResourceData((uint8_t *)&m_s38.f0,(uint8_t *)self);
        v3 = GFx_LoadProcess_AddDataResource(a2,(uint8_t *)(m_s48.f0),(uint8_t)(&home_8),v2);
        if ((*(int *)v3 == 0) && (*(uint8_t **)(v3 + 8) != (uint8_t *)0x0)) {
            ((Scaleform::GFx::Resource *)(*(uint8_t **)(v3 + 8)))->AddRef();
        }
        if ((*a1 == 0) && (*(uint8_t **)(a1 + 2) != (uint8_t *)0x0)) {
            ((Scaleform::GFx::Resource *)(*(uint8_t **)(a1 + 2)))->Release();
        }
        *a1 = *(int *)v3;
        *(uint64_t *)(a1 + 2) = *(uint64_t *)(v3 + 8);
        if ((m_s48.f0[0] == 0) && (m_s48.f1 != (uint8_t *)0x0)) {
            ((Scaleform::GFx::Resource *)(m_s48.f1))->Release();
        }
        if (m_s38.f0 != (int64_t *)0x0) {
            (*(void (**)(int64_t *, uint64_t))(*m_s38.f0 + 0x10))(m_s38.f0,m_s38.f1);
        }
        ((Scaleform::RefCountNTSImpl *)((uint8_t *)self))->Release();
    }
    return a1;
}
}   // namespace f4m_142135d60

// @f4 0x142136370
// Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::LogError   gfx_log.h:244
namespace f4m_142136380 {
namespace Scaleform {

enum LogMessageType { LogMessage_Error = 0x30000 };
enum LogChannel { LogChannel_General = 0x1000 };
enum LogConstants { Log_Error = LogChannel_General | LogMessage_Error };

class LogMessageId {
public:
    int Id;
    LogMessageId(int id = 0) : Id(id) {}
    LogMessageId(LogMessageId const& other) : Id(other.Id) {}
};

class Log {
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId id, char const* fmt, char* args);
    static Log* GetGlobalLog();
};

}

extern "C" Scaleform::Log* Scaleform_Log_GetGlobalLog();

namespace Scaleform {
inline Log* Log::GetGlobalLog() { return Scaleform_Log_GetGlobalLog(); }

namespace GFx {

template <class C>
class Ptr {
    C* pObject;
public:
    inline Ptr() : pObject(0) {}
    inline Ptr(C* p) : pObject(p) {}
    inline C* GetPtr() const { return pObject; }
    inline operator C*() const { return pObject; }
    inline C* operator->() const { return pObject; }
    inline bool operator!() const { return pObject == 0; }
};

class State {
public:
    virtual ~State();
    int refCount;
    int stateType;
    int pad0C;
};

class LogState;

template <class Derived>
class LogBase {
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
    bool IsLogNotNull() const { return 0; }
    void LogError(char const* pfmt, ...) const;
};

class LogState : public State, public LogBase<LogState> {
public:
    Ptr<Log> pLog;
    Log* GetLog() const { return pLog ? pLog.GetPtr() : Log::GetGlobalLog(); }
    bool IsLogNotNull() const { return 1; }
};

class MovieDefBindStates;

class LoadStates {
public:
    virtual ~LoadStates();
    int refCount;
    int pad0C;
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
};

class LoaderTask {
public:
    virtual ~LoaderTask();
    int unk08, unk0C, unk10, unk14;
    LoadStates* pLoadStates;
};

class LoadProcess : public LoaderTask, public LogBase<LoadProcess> {
public:
    Log* GetLog() const { return pLoadStates->pLog ? pLoadStates->pLog->GetLog() : 0; }
};

template <class Derived>
void LogBase<Derived>::LogError(char const* pfmt, ...) const {
    va_list argList;
    va_start(argList, pfmt);
    Derived* p = (Derived*)this;
    Log* plog = p->GetLog();
    if (p->IsLogNotNull() || plog)
        plog->LogMessageVarg(Log_Error, pfmt, argList);
    va_end(argList);
}

// src: PC_PDB_2019 0x142136380
template void LogBase<LoadProcess>::LogError(char const*, ...) const;

}}
}   // namespace f4m_142136380

// @f4 0x142136420
// Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::LogWarning   gfx_log.h:245
namespace f4m_142136430 {
// src: PC_PDB_2019 0x142136430
// Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::LogWarning

namespace Scaleform {

class Log;
extern "C" Log* Scaleform_Log_GetGlobalLog();

class LogMessageId {
public:
    int Id;
    LogMessageId(int id = 0) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}
};

class Log {
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId messageId, const char* pfmt, char* argList);
};

namespace GFx {

enum LogConstants {
    Log_Warning = 0x21000
};

template <class T>
class Ptr {
public:
    T* pObject;
    T* GetPtr() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <class Derived>
class LogBase {
public:
    virtual ~LogBase() {}
    virtual bool IsVerboseActionErrors() const { return true; }
    bool IsLogNotNull() const { return 0; }

    void LogWarning(const char* pfmt, ...) const;
};

class State {
public:
    virtual ~State();
    void* pad08;
    void* pad10;
};

class LogState : public State, public LogBase<LogState> {
public:
    Ptr<Log> pLog; // offset 0x20

    Log* GetLog() const {
        return pLog ? pLog.GetPtr() : Scaleform_Log_GetGlobalLog();
    }
    bool IsLogNotNull() const { return 1; }
};

class LoadStates {
public:
    char pad00[0x18];
    Ptr<LogState> pLog; // offset 0x18

    LogState* GetLogState() const { return pLog; }
    Log* GetLog() const { return pLog ? pLog->GetLog() : 0; }
};

class LoaderTask {
public:
    virtual ~LoaderTask();
    char pad08[0x10];
    Ptr<LoadStates> pLoadStates; // offset 0x18
};

class LoadProcess : public LoaderTask, public LogBase<LoadProcess> {
public:
    LogState* GetLogState() const { return pLoadStates->pLog; }
    Log* GetLog() const { return pLoadStates->pLog ? pLoadStates->pLog->GetLog() : 0; }
};

template <class Derived>
void LogBase<Derived>::LogWarning(const char* pfmt, ...) const {
    va_list argList;
    va_start(argList, pfmt);
    Derived* p = (Derived*)this;
    Log* plog = p->GetLog();
    if (p->IsLogNotNull() || plog)
        plog->LogMessageVarg(Log_Warning, pfmt, argList);
    va_end(argList);
}

template void LogBase<LoadProcess>::LogWarning(const char* pfmt, ...) const;

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142136430

// @f4 0x142136780
// Scaleform::GFx::Stream::ReadFloat   gfx_stream.h:301
namespace f4m_142136790 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            float ReadFloat();

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a little-endian 32-bit float at the byte-aligned position.
// src: PC_PDB_2019 0x142136790
float Scaleform::GFx::Stream::ReadFloat()
{
    UnusedBits = 0;
    EnsureBufferSize(4);
    union
    {
        float F;
        UInt32 U;
    } u;
    u.U = UInt32(pBuffer[Pos]) | (UInt32(pBuffer[Pos + 1]) << 8) | (UInt32(pBuffer[Pos + 2]) << 16) | (UInt32(pBuffer[Pos + 3]) << 24);
    Pos += 4;
    return u.F;
}
}   // namespace f4m_142136790

// @f4 0x142136860
// Scaleform::GFx::LoadProcess::ReadU32   gfx_loadprocess.h:223
namespace f4m_142136870 {
namespace Scaleform { namespace GFx {
class Stream {
public:
    void Align() { UnusedBits = 0; }
    __forceinline uint32_t ReadU32() {
        Align();
        if (static_cast<int>(DataSize - Pos) < 4)
            PopulateBuffer(4);
        uint32_t val = uint32_t(pBuffer[Pos]) | (uint32_t(pBuffer[Pos + 1]) << 8) | (uint32_t(pBuffer[Pos + 2]) << 16) | (uint32_t(pBuffer[Pos + 3]) << 24);
        Pos += 4;
        return val;
    }
private:
    bool PopulateBuffer(int size);
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t UnusedBits;   // 29
    uint16_t unk2a;
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    unsigned Pos;         // 4c
    unsigned DataSize;    // 50
    uint32_t unk54;
    uint64_t unk58;
    const uint8_t* pBuffer;   // 60
};
struct SWFProcessInfo { Stream ProcessStream; };
class LoadProcess {
public:
    uint32_t ReadU32();
    Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.ProcessStream; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    SWFProcessInfo ProcessInfo;   // 50
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    Stream* pAltStream;           // 418
};
}}

// src: PC_PDB_2019 0x142136870
uint32_t Scaleform::GFx::LoadProcess::ReadU32() {
    return GetStream()->ReadU32();
}
}   // namespace f4m_142136870

// @f4 0x142137230
// Scaleform::GFx::ButtonDef::SetScale9Grid   gfx_buttondef.h:150
namespace f4m_142137240 {
// src: PC_PDB_2019 0x142137240
// Scaleform::GFx::ButtonDef::SetScale9Grid (Scaleform/GFx/GFx_TagLoaders.cpp): stores the button's scale-9 grid,
// allocating it (from the button's own heap) the first time.

namespace Scaleform
{
    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info);
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo* info);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, unsigned __int64 align,
                                    const AllocInfo* info);
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* p, unsigned __int64 size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
        }
    };

    // src: Scaleform SDK (MemAddressPtr: the address whose heap SF_HEAP_AUTO_NEW allocates from)
    struct MemAddressStub;
    typedef MemAddressStub* MemAddressPtr;

    // src: PC_PDB_2019 (NewOverrideBase<Stat>, reduced to its auto-heap operator new)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(size_t size, MemAddressPtr addr) { return Memory::AllocAutoHeap(addr, size, AllocInfo(Stat)); }
        void operator delete(void* p, MemAddressPtr addr);
    };

    namespace Render
    {
        // src: Scaleform SDK (RectData<T> / Rect<T>)
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(const Rect<T>& rc) { SetRect(rc); }
            void SetRect(T l, T t, T r, T b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }
            void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
            const Rect<T>& operator=(const Rect<T>& rc)
            {
                SetRect(rc);
                return *this;
            }
        };
    }

    typedef Render::Rect<float> RectF;

    namespace GFx
    {
        // src: Scaleform SDK (Scale9Grid: a rectangle allocated with the character-definition memory stat)
        class Scale9Grid : public RectF, public NewOverrideBase<258>
        {
        public:
            Scale9Grid(const RectF& r) : RectF(r) {}
        };

        // src: PC_PDB_2019 (Scaleform::GFx::ButtonDef, reduced)
        class ButtonDef
        {
        public:
            void SetScale9Grid(const RectF& r);

            void* vtable;            // 00 CharacterDef
            char CharacterDefData[0x50 - 0x08];
            Scale9Grid* pScale9Grid;   // 50
            bool Menu;               // 58
        };

        void ButtonDef::SetScale9Grid(const RectF& r)
        {
            if (pScale9Grid == 0)
                pScale9Grid = new ((MemAddressPtr)(void*)this) Scale9Grid(r);
            else
                pScale9Grid->SetRect(r);
        }
    }
}
}   // namespace f4m_142137240

// @f4 0x142b15df0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b15e00 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b15e00
