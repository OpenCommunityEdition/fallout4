#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>

// @f4 0x14212f980
// Scaleform::GFx::GFx_NullLoader   gfx_tagloaders.cpp:231
namespace f4m_14212f990 {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_GFx_NullLoader() {
}
}   // namespace f4m_14212f990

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

// @f4 0x1421310c0
// Scaleform::GFx::GFx_EndLoader   gfx_tagloaders.cpp:938
namespace f4m_1421310d0 {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_GFx_EndLoader() {
}
}   // namespace f4m_1421310d0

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

// @f4 0x142131df0
// Scaleform::GFx::GFx_ExporterInfoLoader   gfx_tagloaders.cpp:1212
namespace f4m_142131e00 {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_GFx_ExporterInfoLoader() {
}
}   // namespace f4m_142131e00

// @f4 0x142132e70
// Scaleform::GFx::GFx_DefineGradientMapLoader   gfx_tagloaders.cpp:1700
namespace f4m_142132e80 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void GFx_LogBase_LogWarning(void*, const char*);

void Scaleform_GFx_GFx_DefineGradientMapLoader(Object* apArg1)
{
    GFx_LogBase_LogWarning(&apArg1->m20, "Deprecated tag 1004 - DefineGradientMapLoader encountered, ignored");
}
}   // namespace f4m_142132e80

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

// @f4 0x142133c70
// Scaleform::Ptr<Scaleform::Render::Image>::Ptr<Scaleform::Render::Image>   sf_refcount.h:402
namespace f4m_142133c80 {
struct RefObject_142133c80 {
    virtual void unk00();
    virtual void unk08();
};

struct Source_142133c80 {
    RefObject_142133c80* ref;
};

struct Holder_142133c80 {
    RefObject_142133c80* ref;
};

Holder_142133c80* Scaleform_Ptr_ctor(Holder_142133c80* holder, Source_142133c80* source)
{
    RefObject_142133c80* previous = source->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = source->ref;
    return holder;
}
}   // namespace f4m_142133c80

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

// @f4 0x142133eb0
// Scaleform::GFx::MovieDataDef::FrameLabelInfo::FrameLabelInfo
namespace f4m_142133ec0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

void Scaleform_StringDH_CopyConstructHelper(void*, Object*, void*);

void* MovieDataDef_FrameLabelInfo_ctor(Object2* apArg1, Object* apArg2)
{
    Scaleform_StringDH_CopyConstructHelper(apArg1, apArg2, apArg2->m8);
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_142133ec0

// @f4 0x142133ee0
// Scaleform::GFx::MovieDataDef::FrameLabelInfo::FrameLabelInfo   gfx_moviedef.h:489
namespace f4m_142133ef0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

void Scaleform_StringDH_CopyConstructHelper(void*, void*, void*, int);

void* MovieDataDef_FrameLabelInfo_ctor_2(Object* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    Scaleform_StringDH_CopyConstructHelper(apArg1, apArg3, apArg2, apArg4);
    apArg1->m10 = apArg4;
    return apArg1;
}
}   // namespace f4m_142133ef0

// @f4 0x142133f40
// Scaleform::GFx::ImageFileInfo::ImageFileInfo   gfx_imageresource.h:46
namespace f4m_142133f50 {
extern "C" {
extern uint8_t DAT_142eba300[];
void GFx_ResourceFileInfo_ctor(void*);
void Scaleform_String_ctor(void*);
}

struct ResourceFileInfo
{
    void* vftable;
    uint64_t reserved8;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
};

struct String
{
    void* data;
};

struct ImageFileInfo : ResourceFileInfo
{
    uint16_t TargetWidth;
    uint16_t TargetHeight;
    uint32_t Use;
    String ExportName;

    ImageFileInfo* GFx_ImageFileInfo_ctor();
};

ImageFileInfo* ImageFileInfo::GFx_ImageFileInfo_ctor()
{
    GFx_ResourceFileInfo_ctor(this);
    vftable = DAT_142eba300;
    Scaleform_String_ctor(&ExportName);
    TargetWidth = static_cast<uint16_t>(0);
    TargetHeight = static_cast<uint16_t>(0);
    Use = 1;
    return this;
}
}   // namespace f4m_142133f50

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

// @f4 0x142134110
// Scaleform::StringDH::StringDH   sf_string.h:494
namespace f4m_142134120 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_StringDH_CopyConstructHelper(void*, Object*, void*);

void* Scaleform_StringDH_ctor_2(void* apArg1, Object* apArg2)
{
    Scaleform_StringDH_CopyConstructHelper(apArg1, apArg2, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_142134120

// @f4 0x142134130
// Scaleform::StringDH::StringDH   sf_string.h:496
namespace f4m_142134140 {
void Scaleform_StringDH_CopyConstructHelper(void*, void*, void*);

void* Scaleform_StringDH_ctor_3(void* apArg1, void* apArg2, void* apArg3)
{
    Scaleform_StringDH_CopyConstructHelper(apArg1, apArg3, apArg2);
    return apArg1;
}
}   // namespace f4m_142134140

// @f4 0x142134180
// Scaleform::GFx::ImportData::Symbol::Symbol
namespace f4m_142134190 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

void Scaleform_String_ctor_2(void*, void*);

void* ImportData_Symbol_ctor(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_ctor_2(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    return apArg1;
}
}   // namespace f4m_142134190

// @f4 0x1421341b0
// Scaleform::GFx::ImportData::Symbol::Symbol
namespace f4m_1421341c0 {
void Scaleform_String_ctor(void*);

void* ImportData_Symbol_ctor_2(void* apArg1)
{
    Scaleform_String_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_1421341c0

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

// @f4 0x1421343b0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureGlyph,Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph,261>,Scaleform::ArrayDefaultPolicy> >::~ArrayBase<Scaleform::ArrayData<
namespace f4m_1421343c0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor(int64_t *argument1)
{
  uint64_t *value1;
  int64_t value2;

  value2 = argument1[1];
  value1 = (uint64_t *)(*argument1 + -0x40 + value2 * 0x40);
  for (; value2 != 0; value2 = value2 + -1) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
    value1 = value1 + -8;
  }
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*argument1));
  return;
}
}   // namespace f4m_1421343c0

// @f4 0x142134440
// Scaleform::ArrayData<Scaleform::Render::TextureGlyph,Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph,261>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Render::TextureGlyph,Scaleform::A
namespace f4m_142134450 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor(int64_t *argument1)
{
  uint64_t *value1;
  int64_t value2;

  value2 = argument1[1];
  value1 = (uint64_t *)(*argument1 + -0x40 + value2 * 0x40);
  for (; value2 != 0; value2 = value2 + -1) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
    value1 = value1 + -8;
  }
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*argument1));
  return;
}
}   // namespace f4m_142134450

// @f4 0x1421344b0
// Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::GFx::ImportData::Symb   sf_array.h:94
namespace f4m_1421344c0 {
// src: PC_PDB_2019 0x1421344c0
// Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<...>

struct SF_RefObject {
    uint64_t reserved0;
    volatile long refCount;
};

struct SF_AllocVtbl {
    uint8_t reserved[0x60];
    void (*Deallocate)(void* alloc, void* ptr);
};

struct SF_Allocator {
    SF_AllocVtbl* vtbl;
};

extern SF_Allocator* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy {
    uint8_t reserved[8];
};

template <class T, int N>
struct AllocatorLH {};

namespace GFx {
namespace ImportData {

struct Symbol {
    SF_RefObject* pRef;
    uint64_t reserved8;
};

}  // namespace ImportData
}  // namespace GFx
}  // namespace Scaleform

struct ArrayData {
    Scaleform::GFx::ImportData::Symbol* Data;
    uint64_t Size;
    Scaleform::ArrayDefaultPolicy Policy;
};

void Scaleform_ArrayDataBase_dtor(ArrayData* self) {
    uint64_t count = self->Size;
    Scaleform::GFx::ImportData::Symbol* elem = self->Data + count - 1;
    if (count) {
        do {
            SF_RefObject* obj = reinterpret_cast<SF_RefObject*>(reinterpret_cast<uintptr_t>(elem->pRef) & ~static_cast<uintptr_t>(3));
            if (_InterlockedDecrement(&obj->refCount) == 0) {
                SF_Allocator* alloc = Scaleform_Memory_pGlobalHeap;
                alloc->vtbl->Deallocate(alloc, obj);
            }
            --elem;
        } while (--count);
    }
    SF_Allocator* alloc = Scaleform_Memory_pGlobalHeap;
    alloc->vtbl->Deallocate(alloc, self->Data);
}
}   // namespace f4m_1421344c0

// @f4 0x142134530
// Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph,Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Render::TextureGlyph,Scalef   sf_array.h:94
namespace f4m_142134540 {
// src: PC_PDB_2019 0x142134540
class MemMgr_142134540
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemMgr_142134540* Scaleform_Memory_pGlobalHeap;

struct Elem_142134540
{
	virtual ~Elem_142134540();

	char m_pad[0x38];
};

class Array_142134540
{
public:
	Elem_142134540* m_pData;
	unsigned __int64 m_uiSize;

	~Array_142134540();
};

// src: PC_PDB_2019 0x142134540
Array_142134540::~Array_142134540()
{
	Elem_142134540* pData = m_pData;
	unsigned __int64 uiCount = m_uiSize;
	Elem_142134540* p = &pData[uiCount - 1];
	if (uiCount != 0)
	{
		do
		{
			p->~Elem_142134540();
			--p;
		} while (--uiCount != 0);
	}

	if (m_pData != 0)
	{
		MemMgr_142134540& mgr = *Scaleform_Memory_pGlobalHeap;
		mgr.Free(m_pData);
	}
}
}   // namespace f4m_142134540

// @f4 0x1421345a0
// Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph,Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph,261>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Render::TextureGlyph,Scal   sf_array.h:94
namespace f4m_1421345b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_2(int64_t *argument1)
{
  uint64_t *value1;
  int64_t value2;

  value2 = argument1[1];
  value1 = (uint64_t *)(*argument1 + -0x40 + value2 * 0x40);
  for (; value2 != 0; value2 = value2 + -1) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
    value1 = value1 + -8;
  }
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*argument1));
  return;
}
}   // namespace f4m_1421345b0

// @f4 0x142134620
// Scaleform::ArrayLH<Scaleform::Render::TextureGlyph,261,Scaleform::ArrayDefaultPolicy>::~ArrayLH<Scaleform::Render::TextureGlyph,261,Scaleform::ArrayDefaultPolicy>
namespace f4m_142134630 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayLH_dtor(int64_t *argument1)
{
  uint64_t *value1;
  int64_t value2;

  value2 = argument1[1];
  value1 = (uint64_t *)(*argument1 + -0x40 + value2 * 0x40);
  for (; value2 != 0; value2 = value2 + -1) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
    value1 = value1 + -8;
  }
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*argument1));
  return;
}
}   // namespace f4m_142134630

// @f4 0x1421346e0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashN   sf_hash.h:202
namespace f4m_1421346f0 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedNodeEntry {};
template <class T> struct FixedSizeHash {};

namespace GFx {

class Resource
{
public:
    void Release();
};

class ImageResource : public Resource {};
struct ResourceId { unsigned int Id; };

template <class T>
class ResourcePtr
{
public:
    ~ResourcePtr() throw()
    {
        if (Type == 0 && pResource)
            pResource->Release();
    }
    int Type;
    Resource* pResource;
};

}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;
    U Second;
};

typedef HashNode<GFx::ResourceId, GFx::ResourcePtr<GFx::ImageResource>, FixedSizeHash<GFx::ResourceId> > ImageNode_1421346f0;

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    ImageNode_1421346f0 value;      // 0x10
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1421346f0
template <>
HashSetBase<ImageNode_1421346f0, ImageNode_1421346f0::NodeHashF, ImageNode_1421346f0::NodeAltHashF,
            AllocatorLH<GFx::ResourceId, 261>, HashsetCachedNodeEntry<ImageNode_1421346f0, ImageNode_1421346f0::NodeHashF> >::~HashSetBase()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~HashNode();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_1421346f0

// @f4 0x142134880
// Scaleform::Render::JPEG::ExtraData::~ExtraData   jpeg_imagefile.h:100
namespace f4m_142134890 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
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
extern unsigned char DAT_142eba320[];
void Scaleform_RefCountImplCore_dtor(void*);

void JPEG_ExtraData_dtor(Object* apArg1)
{
    void* value = apArg1->m10;
    apArg1->m0 = DAT_142eba320;
    Scaleform_Memory_pGlobalHeap->vf12(value);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_142134890

// @f4 0x142134900
// Scaleform::GFx::ImageFileInfo::~ImageFileInfo
namespace f4m_142134910 {
struct Object_142138f80;

struct RefCountedBlock_142134910
{
    uint64_t unk00;              
    long refCount;               
};

struct Owner_142134910
{
    uint8_t unk00[0x20];         
    uintptr_t blockB;            
    uint8_t unk28[0x8];          
    uintptr_t blockA;            
};

struct Allocator_142134910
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
    virtual void unk60(void* block);
};

extern Object_142138f80* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountNTSImplCore_dtor(Owner_142134910* owner);

void GFx_ImageFileInfo_dtor(Owner_142134910* owner)
{
    RefCountedBlock_142134910* first = (RefCountedBlock_142134910*)(owner->blockA & ~(uintptr_t)3);
    if (_InterlockedDecrement(&first->refCount) == 0)
        (*reinterpret_cast<Allocator_142134910**>(&Scaleform_Memory_pGlobalHeap))->unk60(first);

    RefCountedBlock_142134910* second = (RefCountedBlock_142134910*)(owner->blockB & ~(uintptr_t)3);
    if (_InterlockedDecrement(&second->refCount) == 0)
        (*reinterpret_cast<Allocator_142134910**>(&Scaleform_Memory_pGlobalHeap))->unk60(second);

    Scaleform_RefCountNTSImplCore_dtor(owner);
}
}   // namespace f4m_142134910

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

// @f4 0x142134a40
// Scaleform::Render::JPEG::TablesHeader::~TablesHeader
namespace f4m_142134a50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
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
extern unsigned char DAT_142eba320[];
void Scaleform_RefCountImplCore_dtor(void*);

void JPEG_TablesHeader_dtor(Object* apArg1)
{
    void* value = apArg1->m10;
    apArg1->m0 = DAT_142eba320;
    Scaleform_Memory_pGlobalHeap->vf12(value);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_142134a50

// @f4 0x142134a80
// Scaleform::Render::TextureGlyph::~TextureGlyph
namespace f4m_142134a90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

void Scaleform_RefCountImplCore_dtor(void*);

void Render_TextureGlyph_dtor(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2();
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_142134a90

// @f4 0x142134ab0
// Scaleform::GFx::TextureGlyphData::~TextureGlyphData
namespace f4m_142134ac0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountNTSImplCore_dtor(uint64_t);
extern void Scaleform_HashSetBase_dtor(uint64_t);

void GFx_TextureGlyphData_dtor(int64_t argument1)
{
  uint64_t *value1;
  int64_t value2;

  Scaleform_HashSetBase_dtor((uint64_t)(argument1 + 0x38));
  value2 = *(int64_t *)(argument1 + 0x28);
  value1 = (uint64_t *)(*(int64_t *)(argument1 + 0x20) + -0x40 + value2 * 0x40);
  for (; value2 != 0; value2 = value2 + -1) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
    value1 = value1 + -8;
  }
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  Scaleform_RefCountNTSImplCore_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_142134ac0

// @f4 0x142134b50
// Scaleform::NewOverrideBase<258>::operator new   sf_memory.h:238
namespace f4m_142134b60 {
struct Object;

struct Object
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_NewOverrideBase_op_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x102;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_142134b60

// @f4 0x142134c20
// Scaleform::Ptr<Scaleform::Render::JPEG::TablesHeader>::operator=   sf_refcount.h:455
namespace f4m_142134c30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_142134c30

// @f4 0x142134c60
// Scaleform::Ptr<Scaleform::Render::Font>::operator=   sf_refcount.h:462
namespace f4m_142134c70 {
// src: PC_PDB_2019 0x142134c70
namespace Scaleform
{
	class Unnamed_142134c70;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_142134c70>;
}
}   // namespace f4m_142134c70

// @f4 0x142134ca0
// Scaleform::Ptr<Scaleform::GFx::TextureGlyphData>::operator=   sf_refcount.h:462
namespace f4m_142134cb0 {
// src: PC_PDB_2019 0x142134cb0
namespace Scaleform
{
	class Unnamed_142134cb0;
	void Scaleform_RefCountNTSImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountNTSImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_142134cb0>;
}
}   // namespace f4m_142134cb0

// @f4 0x142134d00
// Scaleform::GFx::ResourceHandle::operator=   gfx_resourcehandle.h:107
namespace f4m_142134d10 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void GFx_Resource_AddRef(void*, Object*);
void GFx_Resource_Release(void*);

void* GFx_ResourceHandle_op_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 == 0)
    {
        if (apArg2->m8 != 0)
        {
            GFx_Resource_AddRef(apArg2->m8, apArg2);
        }
    }
    if (apArg1->m0 == 0)
    {
        if (apArg1->m8 != 0)
        {
            GFx_Resource_Release(apArg1->m8);
        }
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_142134d10

// @f4 0x142134ee0
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::`scalar deleting destructor'
namespace f4m_142134ef0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void op_delete(Object*);
void GFx_Resource_Release(void*, int);

Object* Scaleform_HashNode_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            GFx_Resource_Release(apArg1->m10, apArg2);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142134ef0

// @f4 0x142134f20
// Scaleform::RefCountBase<Scaleform::Render::JPEG::ExtraData,2>::`scalar deleting destructor'
namespace f4m_142134f30 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142134f30

// @f4 0x142134f60
// Scaleform::RefCountBase<Scaleform::Render::TextureGlyph,2>::`scalar deleting destructor'
namespace f4m_142134f70 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142134f70

// @f4 0x142134fa0
// Scaleform::RefCountBaseNTS<Scaleform::GFx::SubImageResourceInfo,2>::`scalar deleting destructor'
namespace f4m_142134fb0 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142134fb0

// @f4 0x142134fe0
// Scaleform::RefCountBaseNTS<Scaleform::GFx::TextureGlyphData,261>::`scalar deleting destructor'
namespace f4m_142134ff0 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142134ff0

// @f4 0x142135020
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl,261>::`scalar deleting destructor'
namespace f4m_142135030 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142135030

// @f4 0x142135060
// Scaleform::GFx::ConstShapeWithStyles::`scalar deleting destructor'
namespace f4m_142135070 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_ConstShapeWithStyles_dtor(void*, int);

void* GFx_ConstShapeWithStyles_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_ConstShapeWithStyles_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142135070

// @f4 0x1421350a0
// Scaleform::GFx::ExecuteTag::`scalar deleting destructor'
namespace f4m_1421350b0 {
void op_delete(void *object);

extern void *DAT_142eba370;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *GFx_ExecuteTag_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eba370;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1421350b0

// @f4 0x1421350d0
// Scaleform::Render::JPEG::ExtraData::`scalar deleting destructor'
namespace f4m_1421350e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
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
extern unsigned char DAT_142eba320[];
void Scaleform_RefCountImplCore_dtor(void*);

void* JPEG_ExtraData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m10;
    apArg1->m0 = DAT_142eba320;
    Scaleform_Memory_pGlobalHeap->vf12(value);
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421350e0

// @f4 0x142135130
// Scaleform::GFx::MovieDataDef::FrameLabelInfo::`scalar deleting destructor'
namespace f4m_142135140 {
// src: reasoned
struct Heap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
struct DataDesc { uint64_t a; int32_t RefCount; };
extern Heap* Scaleform_Memory_pGlobalHeap;
struct String {
    uint64_t HeapTypeBits;
};
String* MovieDataDef_FrameLabelInfo_scalar_deleting_destructor(String* self, unsigned int flags)
{
    DataDesc* d = (DataDesc*)(self->HeapTypeBits & ~(uint64_t)3);
    if (_InterlockedDecrement(reinterpret_cast<long*>(&d->RefCount)) == 0)
        Scaleform_Memory_pGlobalHeap->Free(d);
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace f4m_142135140

// @f4 0x142135180
// Scaleform::GFx::GFxInitImportActions::`scalar deleting destructor'
namespace f4m_142135190 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eba370[];
void op_delete(Object*, unsigned char);

void* GFx_GFxInitImportActions_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eba370;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142135190

// @f4 0x1421351b0
// Scaleform::GFx::GFxPlaceObjectBase::`scalar deleting destructor'
namespace f4m_1421351c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eba370[];
void op_delete(Object*, unsigned char);

void* GFx_GFxPlaceObjectBase_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eba370;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421351c0

// @f4 0x1421351e0
// Scaleform::GFx::ImageFileInfo::`scalar deleting destructor'
namespace f4m_1421351f0 {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef unsigned int T;
        typedef volatile long* InterlockTPtr;

        static T ExchangeAdd_NoSync(volatile T* p, T val) { return (T)_InterlockedExchangeAdd((InterlockTPtr)p, (long)val); }
    };

    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw_4ByteImpl Ops;
        typedef Ops::T T;
        typedef volatile T* PT;
        union C2T_union
        {
            C c;
            T t;
        };

    public:
        static C ExchangeAdd_NoSync(volatile C* p, C val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };
}

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };
}

namespace Scaleform
{
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;  // 08
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        static void checkInvalidDelete(RefCountNTSImpl*) {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        void operator delete(void* p)
        {
            Base::checkInvalidDelete((Base*)p);
            Memory::Free(p);
        }
    };

    template <class C, int Stat>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
    {
    };

    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;              // 00
            volatile int RefCount;    // 08
            char Data[1];             // 0C

            void Release()
            {
                if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        typedef union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(size_t)3);
            return u.pData;
        }

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    namespace GFx
    {
        struct ResourceFileInfo : public RefCountBaseNTS<ResourceFileInfo, 2>
        {
            unsigned int Format;    // 10
            unsigned char Pad14[0xc];
            String FileName;        // 20
        };

        struct ImageFileInfo : public ResourceFileInfo
        {
            void* GFx_ImageFileInfo_scalar_deleting_destructor(unsigned int flags);

            unsigned short TargetWidth;   // 28
            unsigned short TargetHeight;  // 2A
            unsigned int Use;             // 2C
            String ExportName;            // 30
        };

        // Q14: the compiler-generated scalar deleting destructor, written by hand.
        // src: PC_PDB_2019 0x1421351f0
        void* ImageFileInfo::GFx_ImageFileInfo_scalar_deleting_destructor(unsigned int flags)
        {
            ExportName.~String();
            FileName.~String();
            this->RefCountNTSImplCore::~RefCountNTSImplCore();
            if (flags & 1)
                operator delete(this);
            return this;
        }
    }
}
}   // namespace f4m_1421351f0

// @f4 0x142135260
// Scaleform::GFx::PlaceObject2Tag::`scalar deleting destructor'
namespace f4m_142135270 {
void op_delete(void*);
void GFx_PlaceObject2Tag_dtor(void*, int);

void* GFx_PlaceObject2Tag_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_PlaceObject2Tag_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142135270

// @f4 0x142135290
// Scaleform::GFx::PlaceObject2Taga::`scalar deleting destructor'
namespace f4m_1421352a0 {
void op_delete(void*);
void GFx_PlaceObject2Tag_dtor(void*, int);

void* GFx_PlaceObject2Taga_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_PlaceObject2Tag_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421352a0

// @f4 0x1421352c0
// Scaleform::GFx::PlaceObject3Tag::`scalar deleting destructor'
namespace f4m_1421352d0 {
void op_delete(void*);
void GFx_PlaceObject3Tag_dtor(void*, int);

void* GFx_PlaceObject3Tag_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_PlaceObject3Tag_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421352d0

// @f4 0x1421352f0
// Scaleform::GFx::RemoveObject2Tag::`scalar deleting destructor'
namespace f4m_142135300 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eba370[];
void op_delete(Object*, unsigned char);

void* GFx_RemoveObject2Tag_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eba370;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142135300

// @f4 0x142135320
// Scaleform::GFx::RemoveObjectTag::`scalar deleting destructor'
namespace f4m_142135330 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eba370[];
void op_delete(Object*, unsigned char);

void* GFx_RemoveObjectTag_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eba370;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142135330

// @f4 0x142135350
// Scaleform::GFx::SetBackgroundColorTag::`scalar deleting destructor'
namespace f4m_142135360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eba370[];
void op_delete(Object*, unsigned char);

void* GFx_SetBackgroundColorTag_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eba370;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142135360

// @f4 0x142135380
// Scaleform::GFx::ShapeDataBase::`scalar deleting destructor'
namespace f4m_142135390 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* GFx_ShapeDataBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142135390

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

// @f4 0x142135410
// Scaleform::GFx::ImportData::Symbol::`scalar deleting destructor'
namespace f4m_142135420 {
namespace Scaleform {

class SysAllocBase_142135420 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 0x60
};

}

extern Scaleform::SysAllocBase_142135420* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct StringNode_142135420 {
    char pad00[8];
    volatile long RefCount;     // 0x08
};

class String {
public:
    ~String() throw()
    {
        StringNode_142135420* node = (StringNode_142135420*)(pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&node->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(node);
    }
    uintptr_t pData;
};

namespace GFx {
struct ImportData {
    struct Symbol {
        void* ImportData_Symbol_scalar_deleting_destructor(unsigned int flags);

        String SymbolName;
        int CharacterId;
        unsigned int BindIndex;
    };
};

// src: PC_PDB_2019 0x142135420
void* ImportData::Symbol::ImportData_Symbol_scalar_deleting_destructor(unsigned int flags)
{
    this->Symbol::~Symbol();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
}}
}   // namespace f4m_142135420

// @f4 0x142135460
// Scaleform::Render::JPEG::TablesHeader::`scalar deleting destructor'
namespace f4m_142135470 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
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
extern unsigned char DAT_142eba320[];
void Scaleform_RefCountImplCore_dtor(void*);

void* JPEG_TablesHeader_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m10;
    apArg1->m0 = DAT_142eba320;
    Scaleform_Memory_pGlobalHeap->vf12(value);
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142135470

// @f4 0x1421354c0
// Scaleform::Render::TextureGlyph::`scalar deleting destructor'
namespace f4m_1421354d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

struct Object3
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

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);

void* Render_TextureGlyph_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2(apArg2);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421354d0

// @f4 0x142135510
// Scaleform::GFx::TextureGlyphData::`scalar deleting destructor'
namespace f4m_142135520 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_TextureGlyphData_dtor(void*, int);

void* GFx_TextureGlyphData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_TextureGlyphData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142135520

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

// @f4 0x142135580
// Scaleform::GFx::MovieDataDef::LoadTaskData::AddCharacter   gfx_moviedef.h:717
namespace f4m_142135590 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void MovieDataDef_LoadTaskData_AddResource(void*, void*, Object2*);

void MovieDataDef_LoadTaskData_AddCharacter(void* apArg1, Object* apArg2, Object2* apArg3)
{
    int tmp;
    apArg3->m18 = apArg2->m0;
    tmp = apArg2->m0;
    MovieDataDef_LoadTaskData_AddResource(apArg1, &tmp, apArg3);
}
}   // namespace f4m_142135590

// @f4 0x1421355a0
// Scaleform::GFx::LoadProcess::AddExecuteTag   gfx_loadprocess.h:474
namespace f4m_1421355b0 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorGH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
namespace GFx {
class ExecuteTag;
typedef ArrayData<ExecuteTag*, AllocatorGH<ExecuteTag*, 2>, ArrayConstPolicy<32, 16, false> > ExecuteTagArray;
class LoadProcess {
public:
    enum { TagArray_Normal, TagArray_Init, TagArray_Count };
    void AddExecuteTag(ExecuteTag* ptag);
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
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
    int CurrentTagArray;                         // 3b8
    uint32_t unk3bc;
    uint64_t unk3c0;
    ExecuteTagArray TagArrays[TagArray_Count];   // 3c8
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421355b0
void LoadProcess::AddExecuteTag(ExecuteTag* ptag) {
    TagArrays[CurrentTagArray].PushBack(ptag);
}
}   // namespace f4m_1421355b0

// @f4 0x1421356f0
// Scaleform::GFx::LoadProcess::AddInitAction   gfx_loadprocess.h:480
namespace f4m_142135700 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorGH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
namespace GFx {
class ExecuteTag;
class ResourceId { public: unsigned Id; };
class LoadProcess {
public:
    void AddInitAction(ResourceId spriteId, ExecuteTag* ptag);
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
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
    ArrayData<ExecuteTag*, AllocatorGH<ExecuteTag*, 2>, ArrayConstPolicy<32, 16, false> > InitActionTags;   // 3f8
};
}}

// src: PC_PDB_2019 0x142135700
void Scaleform::GFx::LoadProcess::AddInitAction(ResourceId spriteId, ExecuteTag* ptag) {
    (void)spriteId;
    InitActionTags.PushBack(ptag);
}
}   // namespace f4m_142135700

// @f4 0x142135770
// Scaleform::GFx::LoadProcess::AddNewResourceHandle   gfx_loadprocess.h:310
namespace f4m_142135780 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

void MovieDataDef_LoadTaskData_AddNewResourceHandle(void*, void*, void*);

void* GFx_LoadProcess_AddNewResourceHandle(Object2* apArg1, void* apArg2, Object* apArg3)
{
    int tmp;
    void* value = apArg1->m38;
    tmp = apArg3->m0;
    MovieDataDef_LoadTaskData_AddNewResourceHandle(value, apArg2, &tmp);
    return apArg2;
}
}   // namespace f4m_142135780

// @f4 0x1421357a0
// Scaleform::GFx::LoadProcess::AddResource   gfx_loadprocess.h:315
namespace f4m_1421357b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0x378];
    int m3b8; // +0x3b8
};

struct Object2
{
    int m0; // +0x0
};

void MovieDataDef_LoadTaskData_AddResource(void*, void*);

void GFx_LoadProcess_AddResource(Object* apArg1, Object2* apArg2)
{
    int tmp;
    if (apArg1->m3b8 == 0)
    {
        void* value = apArg1->m38;
        tmp = apArg2->m0;
        MovieDataDef_LoadTaskData_AddResource(value, &tmp);
    }
}
}   // namespace f4m_1421357b0

// @f4 0x1421357e0
// Scaleform::GFx::ImportData::AddSymbol   gfx_moviedef.h:176
namespace f4m_1421357f0 {
struct Object_142138f80;

struct Element_1421357f0
{
    void* object;                
    uint32_t third;              
    uint32_t fourth;             
};

struct Object_1421357f0
{
    Element_1421357f0* elements; 
    uint64_t count;              
};

struct Local_1421357f0
{
    void* object;                
    uint32_t third;              
    uint32_t fourth;             
};

struct RefCounted_1421357f0
{
    void* unk00;                 
    long refCount;               
};

struct Deleter_1421357f0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(RefCounted_1421357f0* object) = 0;
};

extern Object_142138f80* Scaleform_Memory_pGlobalHeap;

void Scaleform_String_ctor(Local_1421357f0* local);
void Scaleform_String_op_assign(Local_1421357f0* local, void* value);
void Scaleform_ArrayDataBase_ResizeNoConstruct(Object_1421357f0* array, Object_1421357f0* other, uint64_t newCount);
struct DataPair_142135a30;
void Scaleform_String_ctor_2(DataPair_142135a30* destination);

static inline void ReleaseRef_1421357f0(void* tagged)
{
    RefCounted_1421357f0* object = (RefCounted_1421357f0*)((uintptr_t)tagged & ~(uintptr_t)3);
    if (_InterlockedDecrement(&object->refCount) == 0)
        (*reinterpret_cast<Deleter_1421357f0**>(&Scaleform_Memory_pGlobalHeap))->unk60(object);
}

void GFx_ImportData_AddSymbol(Object_1421357f0* array, void* value, uint32_t third, uint32_t fourth)
{
    Local_1421357f0 local;
    Scaleform_String_ctor(&local);
    Scaleform_String_op_assign(&local, value);
    uint64_t newCount = array->count + 1;
    local.third = third;
    local.fourth = fourth;
    Scaleform_ArrayDataBase_ResizeNoConstruct(array, array, newCount);

    Element_1421357f0* element = array->elements + array->count - 1;
    if (element != 0)
    {
        reinterpret_cast<void (*)(Element_1421357f0*, const Local_1421357f0*)>(&Scaleform_String_ctor_2)(element, &local);
        element->third = local.third;
        element->fourth = local.fourth;
    }

    ReleaseRef_1421357f0(local.object);
}
}   // namespace f4m_1421357f0

// @f4 0x1421358a0
// Scaleform::GFx::ExecuteTag::AddToTimelineSnapshot   gfx_moviedef.h:1734
namespace f4m_1421358b0 {
// Empty stub: returns immediately without touching any state.
void GFx_ExecuteTag_AddToTimelineSnapshot() {
}
}   // namespace f4m_1421358b0

// @f4 0x1421358b0
// Scaleform::AllocatorBaseLH<261>::Alloc   sf_allocator.h:154
namespace f4m_1421358c0 {
// src: PC_PDB_2019 0x1421358c0

// The global memory router; only the allocation slot this wrapper reaches is described.
class MemoryRouter
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void* Alloc(const void* p, unsigned __int64 size, const int* alignment);  // 0x70
};

extern MemoryRouter* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

template <int Alignment>
class AllocatorBaseLH
{
public:
    static void* Alloc(const void* p, unsigned __int64 size, const char* file, int line)
    {
        int alignment = Alignment;
        return Scaleform_Memory_pGlobalHeap->Alloc(p, size, &alignment);
    }
};

}  // namespace Scaleform

template class Scaleform::AllocatorBaseLH<261>;
}   // namespace f4m_1421358c0

// @f4 0x142135980
// Scaleform::GFx::ShapeDataBase::BindResourcesInStyles   gfx_shapeswf.h:141
namespace f4m_142135990 {
// Empty stub: returns immediately without touching any state.
void GFx_ShapeDataBase_BindResourcesInStyles() {
}
}   // namespace f4m_142135990

// @f4 0x142135990
// Scaleform::GFx::RemoveObject2Tag::CheckEventHandlers   gfx_moviedef.h:2017
namespace f4m_1421359a0 {
// Empty stub: returns immediately without touching any state.
void GFx_RemoveObject2Tag_CheckEventHandlers() {
}
}   // namespace f4m_1421359a0

// @f4 0x1421359a0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scale   sf_hash.h:1244
namespace f4m_1421359b0 {
struct RefCounted_1421359b0
{
    uint64_t unk00;          
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;          
    uint32_t unk1c;
    void* unk20;             
};

void GFx_Resource_Release(void* ptr);

void Scaleform_HashsetCachedNodeEntry_Clear(RefCounted_1421359b0* object)
{
    if (object->unk18 == 0)
    {
        void* ptr = object->unk20;
        if (ptr != 0)
            GFx_Resource_Release(ptr);
    }
    object->unk00 = 0xfffffffffffffffe;
}
}   // namespace f4m_1421359b0

// @f4 0x1421359f0
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::FrameLabelInfo>::Construct   sf_allocator.h:326
namespace f4m_142135a00 {
extern void Scaleform_StringDH_CopyConstructHelper(uint64_t, uint64_t, uint64_t);

void Scaleform_ConstructorMov_Construct(int64_t argument1,int64_t argument2)
{
  if (argument1 != 0) {
    Scaleform_StringDH_CopyConstructHelper((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument2 + 8)));
    *(uint32_t *)(argument1 + 0x10) = *(uint32_t *)(argument2 + 0x10);
  }
  return;
}
}   // namespace f4m_142135a00

// @f4 0x142135a20
// Scaleform::ConstructorMov<Scaleform::GFx::ImportData::Symbol>::Construct   sf_allocator.h:326
namespace f4m_142135a30 {
struct DataPair_142135a30
{
    uint64_t unk00;
    uint32_t first;
    uint32_t second;
};

void Scaleform_String_ctor_2(DataPair_142135a30* destination);

void Scaleform_ConstructorMov_Construct_2(DataPair_142135a30* destination, DataPair_142135a30* source)
{
    if (destination == 0)
        return;
    Scaleform_String_ctor_2(destination);
    destination->first = source->first;
    destination->second = source->second;
}
}   // namespace f4m_142135a30

// @f4 0x142135b80
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::FrameLabelInfo>::DestructArray   sf_allocator.h:365
namespace f4m_142135b90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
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
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;

void Scaleform_ConstructorMov_DestructArray(void* apArg1, unsigned __int64 apArg2)
{
    Object* cur = (Object*)((uint8_t*)apArg1 + ((apArg2 - 1) * 3) * 8);
    unsigned __int64 cur2 = apArg2;
    while ((cur2) != 0)
    {
        Object2* sub = (Object2*)(((unsigned __int64)cur->m0) & 0xfffffffffffffffc);
        if (_InterlockedDecrement((long*)&sub->m8) == 0)
        {
            Scaleform_Memory_pGlobalHeap->vf12(sub);
        }
        cur = (Object*)((uint8_t*)cur - 0x18);
        cur2 = cur2 - 1;
    }
}
}   // namespace f4m_142135b90

// @f4 0x142135bd0
// Scaleform::ConstructorMov<Scaleform::GFx::ImportData::Symbol>::DestructArray   sf_allocator.h:365
namespace f4m_142135be0 {
// src: PC_PDB_2019 0x142135be0
// Scaleform ConstructorMov<GFx::ImportData::Symbol>::DestructArray: destroys count imported symbols (releasing their
// names), last first.

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }

        unsigned __int64 Size;
        volatile long RefCount;
    };

    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(unsigned __int64)3); }

    unsigned __int64 pData;
};

namespace GFx
{
class ImportData
{
public:
    struct Symbol
    {
        String SymbolName;
        int CharacterId;
        unsigned BindIndex;
    };
};
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<GFx::ImportData::Symbol>::DestructArray(GFx::ImportData::Symbol* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~Symbol();
}
}
}   // namespace f4m_142135be0

// @f4 0x142135c20
// Scaleform::ConstructorMov<Scaleform::Render::TextureGlyph>::DestructArray   sf_allocator.h:365
namespace f4m_142135c30 {
namespace Scaleform {
namespace Render { struct TextureGlyph { virtual ~TextureGlyph(); uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; }; }
template <class T>
struct ConstructorMov {
    static void DestructArray(T* p, size_t count);
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x142135c30
template <>
void ConstructorMov<Render::TextureGlyph>::DestructArray(Render::TextureGlyph* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p)
        p->~TextureGlyph();
}
}   // namespace f4m_142135c30

// @f4 0x142135c90
// Scaleform::GFx::ExecuteTag::Execute   gfx_moviedef.h:1711
namespace f4m_142135ca0 {
// Empty stub: returns immediately without touching any state.
void GFx_ExecuteTag_Execute() {
}
}   // namespace f4m_142135ca0

// @f4 0x142135ca0
// Scaleform::GFx::PlaceObject2Tag::Execute   gfx_moviedef.h:1904
namespace f4m_142135cb0 {
void GFx_PlaceObject2Tag_ExecuteBase(void*, void*, unsigned char);

void GFx_PlaceObject2Tag_Execute(void* apArg1, void* apArg2)
{
    GFx_PlaceObject2Tag_ExecuteBase(apArg1, apArg2, 6);
}
}   // namespace f4m_142135cb0

// @f4 0x142135cb0
// Scaleform::GFx::PlaceObject2Taga::Execute   gfx_moviedef.h:1941
namespace f4m_142135cc0 {
void GFx_PlaceObject2Tag_ExecuteBase(void*, void*, unsigned char);

void GFx_PlaceObject2Taga_Execute(void* apArg1, void* apArg2)
{
    GFx_PlaceObject2Tag_ExecuteBase(apArg1, apArg2, 3);
}
}   // namespace f4m_142135cc0

// @f4 0x142135cc0
// Scaleform::GFx::ExecuteTag::ExecuteWithPriority   gfx_moviedef.h:1712
namespace f4m_142135cd0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void GFx_ExecuteTag_ExecuteWithPriority(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_142135cd0

// @f4 0x142135cd0
// Scaleform::GFx::LoadProcess::ExportResource   gfx_loadprocess.h:337
namespace f4m_142135ce0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

void MovieDataDef_LoadTaskData_ExportResource(void*, void*, void*);

void GFx_LoadProcess_ExportResource(Object2* apArg1, void* apArg2, Object* apArg3)
{
    int tmp;
    void* value = apArg1->m38;
    tmp = apArg3->m0;
    MovieDataDef_LoadTaskData_ExportResource(value, apArg2, &tmp);
}
}   // namespace f4m_142135ce0

// @f4 0x142135d10
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scale   sf_hash.h:1250
namespace f4m_142135d20 {
struct RefCounted_142135d20
{
    uint64_t unk00;          
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;          
    uint32_t unk1c;
    void* unk20;             
};

void GFx_Resource_Release(void* ptr);

void Scaleform_HashsetCachedNodeEntry_Free(RefCounted_142135d20* object)
{
    if (object->unk18 == 0)
    {
        void* ptr = object->unk20;
        if (ptr != 0)
            GFx_Resource_Release(ptr);
    }
    object->unk00 = 0xfffffffffffffffe;
}
}   // namespace f4m_142135d20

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

// @f4 0x142135ef0
// Scaleform::GFx::ConstShapeWithStyles::GetBoundsLocal   gfx_shapeswf.h:200
namespace f4m_142135f00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};


Object2* GFx_ConstShapeWithStyles_GetBoundsLocal(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m30;
    apArg2->m4 = apArg1->m34;
    apArg2->m8 = apArg1->m38;
    apArg2->mc = apArg1->m3c;
    return apArg2;
}
}   // namespace f4m_142135f00

// @f4 0x142135f10
// Scaleform::GFx::ShapeDataBase::GetBoundsLocal   gfx_shapeswf.h:102
namespace f4m_142135f20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* GFx_ShapeDataBase_GetBoundsLocal(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_142135f20

// @f4 0x142135f20
// Scaleform::ArrayConstPolicy<32,16,0>::GetCapacity   sf_array.h:68
namespace f4m_142135f30 {
struct Obj_142135f30
{
    __int64 f;
    __int64 Scaleform_ArrayConstPolicy_GetCapacity();
};

__int64 Obj_142135f30::Scaleform_ArrayConstPolicy_GetCapacity()
{
    return f;
}
}   // namespace f4m_142135f30

// @f4 0x142135f30
// Scaleform::ArrayDataBase<Scaleform::GFx::ExecuteTag *,Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *,2>,Scaleform::ArrayConstPolicy<32,16,0> >::GetCapacity   sf_array.h:100
namespace f4m_142135f40 {
// Scaleform_ArrayDataBase_GetCapacity: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142135f40

// @f4 0x142135f40
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_142135f50 {
// Scaleform_ArrayDataBase_GetCapacity_2: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_2(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142135f50

// @f4 0x142135f50
// Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_142135f60 {
// Scaleform_ArrayDataBase_GetCapacity_3: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_3(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142135f60

// @f4 0x142135f60
// Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph,Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_142135f70 {
// Scaleform_ArrayDataBase_GetCapacity_4: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_4(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142135f70

// @f4 0x142135f70
// Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph,Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph,261>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_142135f80 {
// Scaleform_ArrayDataBase_GetCapacity_5: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_5(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142135f80

// @f4 0x142135f80
// Scaleform::GFx::LoadProcess::GetDataDef_Unsafe   gfx_loadprocess.h:196
namespace f4m_142135f90 {
struct Obj_142135f90
{
    char pad[64];
    void* f;
    void* GFx_LoadProcess_GetDataDef_Unsafe();
};

void* Obj_142135f90::GFx_LoadProcess_GetDataDef_Unsafe()
{
    return f;
}
}   // namespace f4m_142135f90

// @f4 0x142135f90
// Scaleform::GFx::LoadProcess::GetExporterInfo   gfx_loadprocess.h:204
namespace f4m_142135fa0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

struct ExporterInfo
{
    uint32_t unknown000;
};

struct ExporterHolder
{
    uint8_t unknown000[0x80];
    ExporterInfo exporterInfo;
};

class LoadProcess
{
public:
    uint8_t unknown000[0x38];
    ExporterHolder* exporterHolder;

    ExporterInfo const * GFx_LoadProcess_GetExporterInfo() const;
};

ExporterInfo const * LoadProcess::GFx_LoadProcess_GetExporterInfo() const
{
    ExporterInfo* info = &exporterHolder->exporterInfo;
    if (info->unknown000 == 0)
        return nullptr;
    return info;
}

}
}
}   // namespace f4m_142135fa0

// @f4 0x142135fb0
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetExporterInfo   gfx_moviedef.h:661
namespace f4m_142135fc0 {
struct Object
{
    uint8_t unknown000[0x80];
    uint32_t unknown080;
};

uint32_t* MovieDataDef_LoadTaskData_GetExporterInfo(Object* object)
{
    if (object->unknown080 == 0)
        return nullptr;
    return &object->unknown080;
}
}   // namespace f4m_142135fc0

// @f4 0x142135fc0
// Scaleform::GFx::LoadProcess::GetFileAttributesA   gfx_loadprocess.h:290
namespace f4m_142135fd0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
};


int GFx_LoadProcess_GetFileAttributesA(Object* apArg1)
{
    return apArg1->m38->md0;
}
}   // namespace f4m_142135fd0

// @f4 0x142135fd0
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetFileAttributesA   gfx_moviedef.h:699
namespace f4m_142135fe0 {
// GetFileAttributesA() const: FileAttributes (unsigned int) lives at byte
// offset 0xd0 of Scaleform::GFx::MovieDataDef::LoadTaskData (PC_PDB_2019).
unsigned int MovieDataDef_LoadTaskData_GetFileAttributesA(const unsigned char *data)
{
    return *reinterpret_cast<const unsigned int *>(data + 0xd0);
}
}   // namespace f4m_142135fe0

// @f4 0x142135fe0
// Scaleform::GFx::ConstShapeWithStyles::GetFillStyleCount   gfx_shapeswf.h:206
namespace f4m_142135ff0 {
// src: PC_PDB_2019 0x142135ff0
namespace Scaleform {
namespace GFx {
class ConstShapeWithStyles {
public:
    virtual unsigned int GetFillStyleCount() const;
};
}
}

unsigned int Scaleform::GFx::ConstShapeWithStyles::GetFillStyleCount() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x28);
}
}   // namespace f4m_142135ff0

// @f4 0x142135ff0
// Scaleform::GFx::LoadStates::GetFontCompactorParams   gfx_moviedef.h:1121
namespace f4m_142136000 {
// The loader state classes are not in the shared headers yet: only the
// pieces this accessor reaches are declared here.

namespace Scaleform
{
namespace GFx
{

class FontCompactorParams;
class FontPackParams;
class ImageCreator;
class ImageFileHandlerRegistry;
class ImagePackParamsBase;
class ImportVisitor;
class MovieDefBindStates;
class URLBuilder;
class FileOpener;

template <class T, int Stat>
class RefCountBase
{
public:
    virtual ~RefCountBase()
    {
    }

private:
    int RefCount;
};

template <class T>
class Ptr
{
public:
    Ptr() : pObject(0)
    {
    }
    T* GetPtr() const
    {
        return pObject;
    }
    T* operator->() const
    {
        return pObject;
    }
    operator T*() const
    {
        return pObject;
    }

private:
    T* pObject;
};

// The states a movie binding depends on; the states themselves are found in
// the loader and snapshotted here.
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    Ptr<FileOpener> pFileOpener;
    Ptr<URLBuilder> pURLBuilder;
    Ptr<ImageCreator> pImageCreator;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    Ptr<ImportVisitor> pImportVisitor;
    Ptr<FontPackParams> pFontPackParams;
    Ptr<FontCompactorParams> pFontCompactorParams;
    Ptr<ImagePackParamsBase> pImagePackParams;
};

class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    FontCompactorParams* GetFontCompactorParams() const;

private:
    Ptr<MovieDefBindStates> pBindStates;
};

// src: PC_PDB_2019 0x142136000
FontCompactorParams* LoadStates::GetFontCompactorParams() const
{
    return pBindStates->pFontCompactorParams;
}

}
}
}   // namespace f4m_142136000

// @f4 0x142136000
// Scaleform::GFx::LoadProcess::GetFontData   gfx_loadprocess.h:346
namespace f4m_142136010 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

void MovieDataDef_LoadTaskData_GetFontData(void*, void*);

void GFx_LoadProcess_GetFontData(Object2* apArg1, Object* apArg2)
{
    int tmp;
    void* value = apArg1->m38;
    tmp = apArg2->m0;
    MovieDataDef_LoadTaskData_GetFontData(value, &tmp);
}
}   // namespace f4m_142136010

// @f4 0x1421360d0
// Scaleform::GFx::ConstShapeWithStyles::GetRectBoundsLocal   gfx_shapeswf.h:203
namespace f4m_1421360e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    int m4c; // +0x4c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};


Object2* GFx_ConstShapeWithStyles_GetRectBoundsLocal(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m40;
    apArg2->m4 = apArg1->m44;
    apArg2->m8 = apArg1->m48;
    apArg2->mc = apArg1->m4c;
    return apArg2;
}
}   // namespace f4m_1421360e0

// @f4 0x1421360f0
// Scaleform::GFx::ShapeDataBase::GetRectBoundsLocal   gfx_shapeswf.h:104
namespace f4m_142136100 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* GFx_ShapeDataBase_GetRectBoundsLocal(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_142136100

// @f4 0x142136100
// Scaleform::GFx::LoadProcess::GetResourceHandle   gfx_loadprocess.h:342
namespace f4m_142136110 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

void MovieDataDef_LoadTaskData_GetResourceHandle(void*, void*, void*);

void GFx_LoadProcess_GetResourceHandle(Object2* apArg1, void* apArg2, Object* apArg3)
{
    int tmp;
    void* value = apArg1->m38;
    tmp = apArg3->m0;
    MovieDataDef_LoadTaskData_GetResourceHandle(value, apArg2, &tmp);
}
}   // namespace f4m_142136110

// @f4 0x142136140
// Scaleform::GFx::ShapeDataBase::GetStartingPos   gfx_shapeswf.h:120
namespace f4m_142136150 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int GFx_ShapeDataBase_GetStartingPos();
};

int BGSActionData::GFx_ShapeDataBase_GetStartingPos() {
    return 0;
}
}   // namespace f4m_142136150

// @f4 0x142136150
// Scaleform::GFx::LoadProcess::GetStream   gfx_loadprocess.h:213
namespace f4m_142136160 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

class Stream
{
};

class LoadProcess
{
public:
    uint8_t unknown000[0x50];
    Stream inlineStream;
    uint8_t unknown051[0x3C7];
    Stream* stream;
};

}}

Scaleform::GFx::Stream* GFx_LoadProcess_GetStream(Scaleform::GFx::LoadProcess* object)
{
    if (object->stream)
        return object->stream;
    return &object->inlineStream;
}
}   // namespace f4m_142136160

// @f4 0x142136170
// Scaleform::GFx::ConstShapeWithStyles::GetStrokeStyleCount   gfx_shapeswf.h:207
namespace f4m_142136180 {
struct Obj_142136180
{
    char pad[44];
    int f;
};

int GFx_ConstShapeWithStyles_GetStrokeStyleCount(Obj_142136180* p)
{
    return p->f;
}
}   // namespace f4m_142136180

// @f4 0x142136180
// Scaleform::GFx::LoadProcess::GetTagEndPosition   gfx_loadprocess.h:231
namespace f4m_142136190 {
struct Object_142136190 {
    char pad00[0x50];
    char inlineStorage[0x418 - 0x50];
    void* pData;                 
};

void GFx_Stream_GetTagEndPosition(void* data);

void GFx_LoadProcess_GetTagEndPosition(Object_142136190* object)
{
    void* data = object->pData;
    if (data == 0)
        data = &object->inlineStorage;
    GFx_Stream_GetTagEndPosition(data);
}
}   // namespace f4m_142136190

// @f4 0x1421361a0
// Scaleform::GFx::LoadProcess::GetTotalFrames   gfx_loadprocess.h:203
namespace f4m_1421361b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x74];
    int m74; // +0x74
};


int GFx_LoadProcess_GetTotalFrames(Object* apArg1)
{
    return apArg1->m38->m74;
}
}   // namespace f4m_1421361b0

// @f4 0x1421361b0
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetTotalFrames   gfx_moviedef.h:659
namespace f4m_1421361c0 {
// src: PC_PDB_2019 0x1421361c0
namespace Scaleform {
namespace GFx {
namespace MovieDataDef {
class LoadTaskData {
public:
    unsigned int GetTotalFrames() const;
};
}
}
}

unsigned int Scaleform::GFx::MovieDataDef::LoadTaskData::GetTotalFrames() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x74);
}
}   // namespace f4m_1421361c0

// @f4 0x1421361c0
// Scaleform::GFx::LoadProcess::GetUnderlyingFile   gfx_loadprocess.h:230
namespace f4m_1421361d0 {
extern void GFx_Stream_SyncFileStream(uint64_t);

uint64_t GFx_LoadProcess_GetUnderlyingFile(int64_t argument1)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x418);
  if (value1 == 0) {
    value1 = argument1 + 0x50;
  }
  GFx_Stream_SyncFileStream((uint64_t)(value1));
  *(uint8_t *)(value1 + 0x58) = 1;
  return *(uint64_t *)(value1 + 0x20);
}
}   // namespace f4m_1421361d0

// @f4 0x1421361f0
// Scaleform::GFx::Stream::GetUnderlyingFile   gfx_stream.h:348
namespace f4m_142136200 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x30];
    unsigned char m58; // +0x58
};

void GFx_Stream_SyncFileStream(void*);

void* GFx_Stream_GetUnderlyingFile(Object* apArg1)
{
    GFx_Stream_SyncFileStream(apArg1);
    void* value = apArg1->m20;
    apArg1->m58 = 1;
    return value;
}
}   // namespace f4m_142136200

// @f4 0x142136260
// Scaleform::GFx::ExecuteTag::IsActionTag   gfx_moviedef.h:1715
namespace f4m_142136270 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool GFx_ExecuteTag_IsActionTag()
{
    return false;
}
}   // namespace f4m_142136270

// @f4 0x142136270
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scale   sf_hash.h:1238
namespace f4m_142136280 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEmpty(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_142136280

// @f4 0x142136280
// Scaleform::GFx::ResourceHandle::IsIndex   gfx_resourcehandle.h:129
namespace f4m_142136290 {
namespace Scaleform {
namespace GFx {

class Resource;

class ResourceHandle
{
public:
    enum HandleType
    {
        HT_Invalid = 0,
        HT_Index   = 1,
        HT_Pointer = 2
    };

    HandleType HType;
    union
    {
        unsigned int  BindIndex;
        Resource*     pResource;
    };

    bool IsIndex() const;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142136290
bool Scaleform::GFx::ResourceHandle::IsIndex() const
{
    return HType == HT_Index;
}
}   // namespace f4m_142136290

// @f4 0x142136290
// Scaleform::GFx::ExecuteTag::IsInitImportActionsTag   gfx_moviedef.h:1716
namespace f4m_1421362a0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool GFx_ExecuteTag_IsInitImportActionsTag()
{
    return false;
}
}   // namespace f4m_1421362a0

// @f4 0x1421362a0
// Scaleform::GFx::GFxInitImportActions::IsInitImportActionsTag   gfx_moviedef.h:2081
namespace f4m_1421362b0 {
// Constant affirmative answer for the interior-cell world location query.
bool GFx_GFxInitImportActions_IsInitImportActionsTag()
{
    return true;
}
}   // namespace f4m_1421362b0

// @f4 0x1421362b0
// Scaleform::GFx::LoadProcess::IsLoadingImageData   gfx_loadprocess.h:253
namespace f4m_1421362c0 {
// Constant affirmative answer for the interior-cell world location query.
bool GFx_LoadProcess_IsLoadingImageData()
{
    return true;
}
}   // namespace f4m_1421362c0

// @f4 0x1421362c0
// Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::IsLogNotNull   gfx_log.h:190
namespace f4m_1421362d0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool GFx_LogBase_IsLogNotNull()
{
    return false;
}
}   // namespace f4m_1421362d0

// @f4 0x1421362d0
// Scaleform::ConstructorMov<Scaleform::GFx::ExecuteTag *>::IsMovable   sf_allocator.h:381
namespace f4m_1421362e0 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable()
{
    return true;
}
}   // namespace f4m_1421362e0

// @f4 0x1421362e0
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::FrameLabelInfo>::IsMovable   sf_allocator.h:381
namespace f4m_1421362f0 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_2()
{
    return true;
}
}   // namespace f4m_1421362f0

// @f4 0x1421362f0
// Scaleform::ConstructorMov<Scaleform::GFx::ImportData::Symbol>::IsMovable   sf_allocator.h:381
namespace f4m_142136300 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_3()
{
    return true;
}
}   // namespace f4m_142136300

// @f4 0x142136300
// Scaleform::ConstructorMov<Scaleform::Render::TextureGlyph>::IsMovable   sf_allocator.h:381
namespace f4m_142136310 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_4()
{
    return true;
}
}   // namespace f4m_142136310

// @f4 0x142136310
// Scaleform::GFx::ExecuteTag::IsRemoveTag   gfx_moviedef.h:1714
namespace f4m_142136320 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool GFx_ExecuteTag_IsRemoveTag()
{
    return false;
}
}   // namespace f4m_142136320

// @f4 0x142136320
// Scaleform::GFx::RemoveObject2Tag::IsRemoveTag   gfx_moviedef.h:2007
namespace f4m_142136330 {
// Constant affirmative answer for the interior-cell world location query.
bool GFx_RemoveObject2Tag_IsRemoveTag()
{
    return true;
}
}   // namespace f4m_142136330

// @f4 0x142136330
// Scaleform::Render::JPEG::ExtraData::IsTableHeader   jpeg_imagefile.h:111
namespace f4m_142136340 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool JPEG_ExtraData_IsTableHeader()
{
    return false;
}
}   // namespace f4m_142136340

// @f4 0x142136340
// Scaleform::Render::JPEG::TablesHeader::IsTableHeader   jpeg_imagefile.h:122
namespace f4m_142136350 {
// Constant affirmative answer for the interior-cell world location query.
bool JPEG_TablesHeader_IsTableHeader()
{
    return true;
}
}   // namespace f4m_142136350

// @f4 0x142136350
// Scaleform::GFx::LoadProcess::IsVerboseParse   gfx_loadprocess.h:247
namespace f4m_142136360 {
// src: PC_PDB_2019 0x142136360

namespace Scaleform {
namespace GFx {

// Minimal stand-in for Scaleform::GFx::LoadProcess (size 1056).
// Only the fields touched here are modelled, at their original offsets.
class LoadProcess {
public:
    unsigned int unk00;      // 0x00  LoaderTask base region
    unsigned int unk04;      // 0x04
    unsigned int unk08;      // 0x08
    unsigned int unk0C;      // 0x0C
    unsigned int unk10;      // 0x10
    unsigned int unk14;      // 0x14
    unsigned int unk18;      // 0x18
    unsigned int unk1C;      // 0x1C
    unsigned int unk20;      // 0x20  LogBase<LoadProcess> base region
    unsigned int unk24;      // 0x24
    unsigned int ParseFlags; // 0x28

    bool IsVerboseParse() const;
};

bool LoadProcess::IsVerboseParse() const {
    return (ParseFlags & 1u) != 0u;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142136360

// @f4 0x142136360
// Scaleform::GFx::ExecuteTag::LoadData   gfx_moviedef.h:1707
namespace f4m_142136370 {
namespace Scaleform {
namespace GFx {

class Stream;

class ExecuteTag
{
public:
    virtual ~ExecuteTag();

    static void LoadData(Stream* pin, unsigned char* pdata, unsigned __int64 datalen, unsigned __int64 offsetInBytes);
};

}
}

// Reads datalen bytes from the stream into the given buffer.
void GFx_Stream_ReadToBuffer(Scaleform::GFx::Stream* pin, unsigned char* pdata, unsigned __int64 datalen);

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 0x142136370
// Loads a tag's data from the stream into pdata, starting offsetInBytes into the buffer.
void ExecuteTag::LoadData(Stream* pin, unsigned char* pdata, unsigned __int64 datalen, unsigned __int64 offsetInBytes)
{
    GFx_Stream_ReadToBuffer(pin, pdata + offsetInBytes, datalen);
}

}
}
}   // namespace f4m_142136370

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

// @f4 0x1421363e0
// Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::LogParse   gfx_log.h:252
namespace f4m_1421363f0 {
// src: PC_PDB_2019 0x1421363f0

namespace Scaleform
{
    namespace GFx
    {
        class LoadProcess
        {
        };

        // A log sink; the parse log takes printf-style arguments.
        template <class T>
        class LogBase
        {
        public:
            void LogParse(char const* pfmt, ...) const;
        };

        template <class T>
        void LogBase<T>::LogParse(char const* pfmt, ...) const
        {
            va_list args;
            va_start(args, pfmt);
            va_end(args);
        }

        template class LogBase<LoadProcess>;
    }
}
}   // namespace f4m_1421363f0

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

// @f4 0x1421364b0
// Scaleform::GFx::PlaceObject2Tag::ProcessEventHandlers   gfx_moviedef.h:1920
namespace f4m_1421364c0 {
// Empty stub: returns immediately without touching any state.
void GFx_PlaceObject2Tag_ProcessEventHandlers() {
}
}   // namespace f4m_1421364c0

// @f4 0x1421364c0
// Scaleform::GFx::PlaceObject3Tag::ProcessEventHandlers   gfx_moviedef.h:1989
namespace f4m_1421364d0 {
// Empty stub: returns immediately without touching any state.
void GFx_PlaceObject3Tag_ProcessEventHandlers() {
}
}   // namespace f4m_1421364d0

// @f4 0x1421364d0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *,Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *,2>,Scaleform::ArrayConstPolicy<32,16,0> > >::PushBack   sf_array.h:503
namespace f4m_1421364e0 {
void Scaleform_ArrayData_PushBack();

void Scaleform_ArrayBase_PushBack(void)
{
    Scaleform_ArrayData_PushBack();
    return;
}
}   // namespace f4m_1421364e0

// @f4 0x1421364e0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421364f0 {
extern void Scaleform_String_ctor_2(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_2(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x10 + argument1[1] * 0x10;
  if (value1 != 0) {
    Scaleform_String_ctor_2((uint64_t)(value1), (uint64_t)(argument2));
    *(uint32_t *)(value1 + 8) = *(uint32_t *)(argument2 + 8);
    *(uint32_t *)(value1 + 0xc) = *(uint32_t *)(argument2 + 0xc);
  }
  return;
}
}   // namespace f4m_1421364f0

// @f4 0x142136540
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureGlyph,Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph,2>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_142136550 {
extern void Render_TextureGlyph_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_2(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_3(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_2((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x40 + argument1[1] * 0x40;
  if (value1 != 0) {
    Render_TextureGlyph_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_142136550

// @f4 0x142136590
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy> >::PushBa   sf_array.h:503
namespace f4m_1421365a0 {
extern void Scaleform_StringDH_CopyConstructHelper(uint64_t, uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_3(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_4(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_3((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x18 + argument1[1] * 0x18;
  if (value1 != 0) {
    Scaleform_StringDH_CopyConstructHelper((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument2 + 8)));
    *(uint32_t *)(value1 + 0x10) = *(uint32_t *)(argument2 + 0x10);
  }
  return;
}
}   // namespace f4m_1421365a0

// @f4 0x1421365f0
// Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *,Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *,2>,Scaleform::ArrayConstPolicy<32,16,0> >::PushBack   sf_array.h:242
namespace f4m_142136600 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
class ExecuteTag;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142136600
template <>
void ArrayData<Scaleform::GFx::ExecuteTag*, AllocatorGH<Scaleform::GFx::ExecuteTag*, 2>, ArrayConstPolicy<32, 16, false>>::PushBack(Scaleform::GFx::ExecuteTag* const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_142136600

// @f4 0x142136670
// Scaleform::ArrayData<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_142136680 {
extern void Scaleform_String_ctor_2(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_2(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x10 + argument1[1] * 0x10;
  if (value1 != 0) {
    Scaleform_String_ctor_2((uint64_t)(value1), (uint64_t)(argument2));
    *(uint32_t *)(value1 + 8) = *(uint32_t *)(argument2 + 8);
    *(uint32_t *)(value1 + 0xc) = *(uint32_t *)(argument2 + 0xc);
  }
  return;
}
}   // namespace f4m_142136680

// @f4 0x1421366d0
// Scaleform::ArrayData<Scaleform::Render::TextureGlyph,Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421366e0 {
extern void Render_TextureGlyph_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_2(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_3(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_2((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x40 + argument1[1] * 0x40;
  if (value1 != 0) {
    Render_TextureGlyph_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1421366e0

// @f4 0x142136720
// Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:306
namespace f4m_142136730 {
extern void Scaleform_StringDH_CopyConstructHelper(uint64_t, uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_3(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_3((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x18 + argument1[1] * 0x18;
  if (value1 != 0) {
    Scaleform_StringDH_CopyConstructHelper((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument2 + 8)));
    *(uint32_t *)(value1 + 0x10) = *(uint32_t *)(argument2 + 0x10);
  }
  return;
}
}   // namespace f4m_142136730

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

// @f4 0x142136800
// Scaleform::GFx::LoadProcess::ReadU16   gfx_loadprocess.h:222
namespace f4m_142136810 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform
{
    namespace GFx
    {
        class LoadProcess;

        class Stream
        {
        public:
            char pad00[0x29];
            uint8_t UnusedBits;             // 0x29
            char pad2a[0x4c - 0x2a];
            unsigned Pos;                       // 0x4c
            int DataSize;                  // 0x50
            char pad54[0x60 - 0x54];
            uint8_t* pBuffer;               // 0x60
            char pad68[0x3c8 - 0x68];

            int16_t ReadS16_142136810()
            {
                UnusedBits = 0;
                if ((int)(DataSize - Pos) < 2)
                    PopulateBuffer(2);
                uint16_t value = (uint16_t)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
                Pos += 2;
                return (int16_t)value;
            }

        private:
            bool PopulateBuffer(int needBytes);
        };

        class LoadProcess
        {
        public:
            char pad00[0x50];
            Stream ProcessInfo;             // 0x50
            Stream* pAltStream;             // 0x418

            short ReadS16_142136810();
        };

        // src: PC_PDB_2019 0x142136810
        short LoadProcess::ReadS16_142136810()
        {
            Stream* s = pAltStream ? pAltStream : &ProcessInfo;
            return s->ReadS16_142136810();
        }
    }
}
}   // namespace f4m_142136810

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

// @f4 0x1421368e0
// Scaleform::GFx::LoadProcess::ReadU8   gfx_loadprocess.h:221
namespace f4m_1421368f0 {
extern void GFx_Stream_PopulateBuffer1(uint64_t);

uint8_t GFx_LoadProcess_ReadU8(int64_t argument1)
{
  uint8_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1 + 0x418);
  if (value2 == 0) {
    value2 = argument1 + 0x50;
  }
  *(uint8_t *)(value2 + 0x29) = 0;
  if (*(int *)(value2 + 0x50) - *(int *)(value2 + 0x4c) < 1) {
    GFx_Stream_PopulateBuffer1((uint64_t)(value2));
  }
  value1 = *(uint8_t *)((uint64_t)*(uint32_t *)(value2 + 0x4c) + *(int64_t *)(value2 + 0x60));
  *(uint32_t *)(value2 + 0x4c) = *(uint32_t *)(value2 + 0x4c) + 1;
  return value1;
}
}   // namespace f4m_1421368f0

// @f4 0x142136930
// Scaleform::GFx::Stream::ReadU8   gfx_stream.h:268
namespace f4m_142136940 {
struct Reader_142136940
{
    uint8_t unk00[0x29];
    uint8_t flag29;          
    uint8_t unk2a[0x4c - 0x2a];
    uint32_t pos;            
    uint32_t end;            
    uint8_t unk54[0x60 - 0x54];
    uint8_t* buffer;         
};

void GFx_Stream_PopulateBuffer1(Reader_142136940* reader);

uint8_t GFx_Stream_ReadU8(Reader_142136940* reader)
{
    reader->flag29 = 0;
    if ((int)(reader->end - reader->pos) < 1)
        GFx_Stream_PopulateBuffer1(reader);

    uint32_t index = reader->pos;
    uint8_t value = reader->buffer[index];
    reader->pos = index + 1;
    return value;
}
}   // namespace f4m_142136940

// @f4 0x142136990
// Scaleform::GFx::RegisterTagLoader   gfx_tagloaders.cpp:218
namespace f4m_1421369a0 {
namespace Scaleform {
namespace GFx {

class LoadProcess;
struct TagInfo;

typedef void (*TagLoaderFunction)(LoadProcess*, const TagInfo&);

} // namespace GFx
} // namespace Scaleform

extern "C" Scaleform::GFx::TagLoaderFunction Scaleform_GFx_SWF_TagLoaderTable[0x5c];

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 0x1421369a0
bool RegisterTagLoader(unsigned int tagType, TagLoaderFunction tagLoaderFunc) {
    if (tagType >= 0x5c) {
        return false;
    }
    Scaleform_GFx_SWF_TagLoaderTable[tagType] = tagLoaderFunc;
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421369a0

// @f4 0x1421369b0
// Scaleform::ArrayDataBase<Scaleform::GFx::ExecuteTag *,Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *,2>,Scaleform::ArrayConstPolicy<32,16,0> >::Reserve   sf_array.h:114
namespace f4m_1421369c0 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace GFx { class ExecuteTag; }

	template <int MinCap, int Gran, int NoShrink>
	struct ArrayConstPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return MinCap; }
		UPInt GetGranularity() const { return Gran; }
		bool NeverShrinking() const { return NoShrink != 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1421369c0
	template <>
	void ArrayDataBase<GFx::ExecuteTag*, AllocatorGH<GFx::ExecuteTag*, 2>, ArrayConstPolicy<32, 16, 0>>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<GFx::ExecuteTag*, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::ExecuteTag**)AllocatorGH<GFx::ExecuteTag*, 2>::Realloc(Data, sizeof(GFx::ExecuteTag*) * newCapacity);
			else
				Data = (GFx::ExecuteTag**)AllocatorGH<GFx::ExecuteTag*, 2>::Alloc(pheapAddr, sizeof(GFx::ExecuteTag*) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_1421369c0

// @f4 0x142136a60
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142136a70 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace MovieDataDef { struct FrameLabelInfo { char pad[24]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x142136a70
template void ArrayDataBase<GFx::MovieDataDef::FrameLabelInfo, AllocatorDH<GFx::MovieDataDef::FrameLabelInfo, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_142136a70

// @f4 0x142136b10
// Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142136b20 {
// Scaleform array storage (SF_Array.h): growing or releasing the buffer of an array of import symbols.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace GFx {
class ImportData
{
public:
    struct Symbol
    {
        void* pName;
        void* pExtra;
    };
};
}

// src: PC_PDB_2019 0x142136b20
template void ArrayDataBase<GFx::ImportData::Symbol, AllocatorLH<GFx::ImportData::Symbol, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_142136b20

// @f4 0x142136bb0
// Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph,Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142136bc0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace Render { struct TextureGlyph { char pad[64]; }; }}
namespace Scaleform {

// src: PC_PDB_2019 0x142136bc0
template void ArrayDataBase<Render::TextureGlyph, AllocatorGH<Render::TextureGlyph, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_142136bc0

// @f4 0x142136c50
// Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph,Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph,261>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142136c60 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace Render { struct TextureGlyph { char pad[64]; }; }}
namespace Scaleform {

// src: PC_PDB_2019 0x142136c60
template void ArrayDataBase<Render::TextureGlyph, AllocatorLH<Render::TextureGlyph, 261>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_142136c60

// @f4 0x142136da0
// Scaleform::ArrayDataBase<Scaleform::GFx::ExecuteTag *,Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *,2>,Scaleform::ArrayConstPolicy<32,16,0> >::ResizeNoConstruct   sf_array.h:176
namespace f4m_142136db0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve(ArrData* self, void* heap, uint64_t newCap);

void target_142136db0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_142136db0

// @f4 0x142136e00
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142136e10 {
// src: PC_PDB_2019 0x142136e10 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (the atomic operation templates, written after the Scaleform GFx 4.3 source)
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef long T;
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw
    {
    };

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Elem>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(Elem)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            Elem c;
            T t;
        };

    public:
        static Elem ExchangeAdd_NoSync(volatile Elem* p, Elem val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (class StringDH, a string with its heap)
    class StringDH : public String
    {
    public:
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        size_t GetCapacity() const { return Capacity; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (allocator class templates, DestructArray)
    template <class Elem, int id>
    struct AllocatorDH
    {
    public:
        static void DestructArray(Elem* pdata, size_t count)
        {
            pdata += count - 1;
            for (size_t i = 0; i < count; ++i, --pdata)
                pdata->~Elem();
        }
    };

    // src: PDB 1.10.155 (class template, members Data, Size, Policy; Reserve, ResizeNoConstruct)
    template <class Elem, class Alloc, class Pol>
    class ArrayDataBase
    {
    public:
        void Reserve(const void* pheapAddr, size_t newCapacity);
        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        Elem* Data;
        size_t Size;
        Pol Policy;
    };

    namespace GFx
    {
        class MovieDataDef
        {
        public:
            // src: PDB 1.10.155 (struct, members Name, Number)
            struct FrameLabelInfo
            {
                StringDH Name;
                unsigned long Number;
            };
        };
    }

    // The target is an explicit specialization of the array base's member for this instance.
    template <>
    void ArrayDataBase<GFx::MovieDataDef::FrameLabelInfo, AllocatorDH<GFx::MovieDataDef::FrameLabelInfo, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocatorDH<GFx::MovieDataDef::FrameLabelInfo, 2>::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
}
}   // namespace f4m_142136e10

// @f4 0x142136ec0
// Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142136ed0 {
// src: PC_PDB_2019 0x142136ed0 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (the atomic operation templates, written after the Scaleform GFx 4.3 source)
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef long T;
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw
    {
    };

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Elem>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(Elem)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            Elem c;
            T t;
        };

    public:
        static Elem ExchangeAdd_NoSync(volatile Elem* p, Elem val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        size_t GetCapacity() const { return Capacity; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (allocator class templates, DestructArray)
    template <class Elem, int id>
    struct AllocatorLH
    {
    public:
        static void DestructArray(Elem* pdata, size_t count)
        {
            pdata += count - 1;
            for (size_t i = 0; i < count; ++i, --pdata)
                pdata->~Elem();
        }
    };

    // src: PDB 1.10.155 (class template, members Data, Size, Policy; Reserve, ResizeNoConstruct)
    template <class Elem, class Alloc, class Pol>
    class ArrayDataBase
    {
    public:
        void Reserve(const void* pheapAddr, size_t newCapacity);
        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        Elem* Data;
        size_t Size;
        Pol Policy;
    };

    namespace GFx
    {
        class ImportData
        {
        public:
            // src: PDB 1.10.155 (struct, members SymbolName, CharacterId, BindIndex)
            struct Symbol
            {
                String SymbolName;
                int CharacterId;
                unsigned int BindIndex;
            };
        };
    }

    // The target is an explicit specialization of the array base's member for this instance.
    template <>
    void ArrayDataBase<GFx::ImportData::Symbol, AllocatorLH<GFx::ImportData::Symbol, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocatorLH<GFx::ImportData::Symbol, 2>::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
}
}   // namespace f4m_142136ed0

// @f4 0x142136f90
// Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph,Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142136fa0 {
struct Item_142136fa0
{
    virtual void unk00(int flags) = 0;  
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
};

struct Container_142136fa0
{
    Item_142136fa0* data;               
    uint64_t count;                     
    uint64_t capacity;                  
};

void Scaleform_ArrayDataBase_Reserve_2(Container_142136fa0* container, void* allocator, uint64_t capacity);

void Scaleform_ArrayDataBase_ResizeNoConstruct_2(Container_142136fa0* container, void* allocator, uint64_t newCount)
{
    uint64_t count = container->count;
    if (newCount < count) {
        count -= newCount;
        Item_142136fa0* item = container->data + count + newCount - 1;
        while (count != 0) {
            item->unk00(0);
            --item;
            --count;
        }
        if (newCount < container->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_2(container, allocator, newCount);
        container->count = newCount;
    } else if (newCount > container->capacity) {
        Scaleform_ArrayDataBase_Reserve_2(container, allocator, newCount + newCount / 4);
        container->count = newCount;
    } else {
        container->count = newCount;
    }
}
}   // namespace f4m_142136fa0

// @f4 0x142137040
// Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph,Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph,261>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142137050 {
namespace Scaleform
{
namespace Render
{
struct TextureGlyph
{
    virtual ~TextureGlyph();

    unsigned char m_pad[0x38];
};
}

template <class T, int Stat>
struct AllocatorLH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + count * sizeof(T) - sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

// src: PC_PDB_2019 0x142137050
template <>
void ArrayDataBase<Render::TextureGlyph, AllocatorLH<Render::TextureGlyph, 261>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorLH<Render::TextureGlyph, 261>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace f4m_142137050

// @f4 0x1421370f0
// Scaleform::GFx::ConstShapeWithStyles::SetBoundsLocal   gfx_shapeswf.h:201
namespace f4m_142137100 {
namespace Scaleform {
namespace Render {

template <class T>
struct RectData {
    T x1, y1, x2, y2;
};

template <class T>
struct Rect : public RectData<T> {
    void SetRect(T ax1, T ay1, T ax2, T ay2) { x1 = ax1; y1 = ay1; x2 = ax2; y2 = ay2; }
    Rect<T>& operator=(const Rect<T>& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
};

}

namespace GFx {

class ShapeDataBase {
public:
    virtual ~ShapeDataBase();
    char pad08[0x20 - 8];
};

class ConstShapeWithStyles : public ShapeDataBase {
public:
    virtual void SetBoundsLocal(const Render::Rect<float>& r);

    unsigned char* Styles;              // 0x20
    unsigned int FillStylesNum;         // 0x28
    unsigned int StrokeStylesNum;       // 0x2c
    Render::Rect<float> Bound;          // 0x30
    Render::Rect<float> RectBound;      // 0x40
};

// src: PC_PDB_2019 0x142137100
void ConstShapeWithStyles::SetBoundsLocal(const Render::Rect<float>& r)
{
    Bound.SetRect(r.x1, r.y1, r.x2, r.y2);
}

}
}
}   // namespace f4m_142137100

// @f4 0x142137120
// Scaleform::GFx::ShapeDataBase::SetBoundsLocal   gfx_shapeswf.h:103
namespace f4m_142137130 {
// Empty stub: returns immediately without touching any state.
void GFx_ShapeDataBase_SetBoundsLocal() {
}
}   // namespace f4m_142137130

// @f4 0x142137130
// Scaleform::ArrayConstPolicy<32,16,0>::SetCapacity   sf_array.h:69
namespace f4m_142137140 {
struct Obj_142137140
{
    __int64 f;
};

void Scaleform_ArrayConstPolicy_SetCapacity(Obj_142137140* p, __int64 v)
{
    p->f = v;
}
}   // namespace f4m_142137140

// @f4 0x142137140
// Scaleform::GFx::LoadProcess::SetFileAttributesA   gfx_loadprocess.h:289
namespace f4m_142137150 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
};


void* GFx_LoadProcess_SetFileAttributesA(Object* apArg1, int apArg2)
{
    void* value = apArg1->m38;
    apArg1->m38->md0 = apArg2;
    return value;
}
}   // namespace f4m_142137150

// @f4 0x142137150
// Scaleform::GFx::MovieDataDef::LoadTaskData::SetFileAttributesA   gfx_moviedef.h:698
namespace f4m_142137160 {
// src: PC_PDB_2019 0x142137160
namespace Scaleform {
namespace GFx {
namespace MovieDataDef {

class LoadTaskData {
public:
    void SetFileAttributesA(unsigned int attrs);

private:
    unsigned char baseAndEarlierFields[208]; // stand-ins for the base and fields up to offset 0xd0
    unsigned int FileAttributes;            // 0xd0
};

void LoadTaskData::SetFileAttributesA(unsigned int attrs) {
    FileAttributes = attrs;
}

} // namespace MovieDataDef
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142137160

// @f4 0x142137160
// Scaleform::GFx::CharacterDef::SetId   gfx_characterdef.h:156
namespace f4m_142137170 {
// src: PC_PDB_2019 0x142137170

namespace Scaleform {
namespace GFx {

struct ResourceId {
    unsigned long Id;
};

class Resource {
    int unk00, unk04, unk08, unk0c, unk10, unk14;
};

class CharacterDef : public Resource {
public:
    ResourceId m_Id;
    void SetId(const ResourceId &id);
};

void CharacterDef::SetId(const ResourceId &id)
{
    m_Id = id;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142137170

// @f4 0x142137170
// Scaleform::GFx::GFxInitImportActions::SetImportIndex   gfx_moviedef.h:2068
namespace f4m_142137180 {
// src: PC_PDB_2019 0x142137180
namespace Scaleform {
namespace GFx {
class GFxInitImportActions {
public:
    void SetImportIndex(unsigned int);
};
}
}

void Scaleform::GFx::GFxInitImportActions::SetImportIndex(unsigned int value)
{
    *reinterpret_cast<unsigned int*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8) = value;
}
}   // namespace f4m_142137180

// @f4 0x142137180
// Scaleform::GFx::LoadProcess::SetJpegHeader   gfx_loadprocess.h:191
namespace f4m_142137190 {
struct Object;

struct Object
{
    uint8_t pad0[0x360];
    void* m360; // +0x360
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void GFx_LoadProcess_SetJpegHeader(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m360 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m360);
    }
    apArg1->m360 = apArg2;
}
}   // namespace f4m_142137190

// @f4 0x1421371f0
// Scaleform::GFx::ConstShapeWithStyles::SetRectBoundsLocal   gfx_shapeswf.h:204
namespace f4m_142137200 {
namespace Scaleform { namespace Render {
template <class T> class Rect {
public:
    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    Rect& operator=(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); return *this; }
    T x1, y1, x2, y2;
};
}
namespace GFx {
class ConstShapeWithStyles {
public:
    virtual void SetRectBoundsLocal(const Render::Rect<float>& r);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Render::Rect<float> RectBound;   // 40
};
}}

using namespace Scaleform;

// src: PC_PDB_2019 0x142137200
void GFx::ConstShapeWithStyles::SetRectBoundsLocal(const Render::Rect<float>& r) {
    RectBound = r;
}
}   // namespace f4m_142137200

// @f4 0x142137220
// Scaleform::GFx::ShapeDataBase::SetRectBoundsLocal   gfx_shapeswf.h:105
namespace f4m_142137230 {
// Empty stub: returns immediately without touching any state.
void GFx_ShapeDataBase_SetRectBoundsLocal() {
}
}   // namespace f4m_142137230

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

// @f4 0x1421372e0
// Scaleform::GFx::SpriteDef::SetScale9Grid   gfx_spritedef.h:176
namespace f4m_1421372f0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo {
    unsigned StatId;
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
};

class MemoryHeap {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class Memory {
public:
    static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
};

namespace Render {

template <class T>
struct RectData {
    T x1, y1, x2, y2;
};

template <class T>
struct Rect : public RectData<T> {
    Rect() { x1 = 0; y1 = 0; x2 = 0; y2 = 0; }
    Rect<T>& operator=(const Rect<T>& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
};

}

namespace GFx {

struct Scale9Grid : public Render::Rect<float> {
};

class SpriteDef
{
public:
    void SetScale9Grid(const Render::Rect<float>& r);

    char pad00[0x50];
    Scale9Grid* pScale9Grid;        // 0x50
};

void SpriteDef::SetScale9Grid(const Render::Rect<float>& r)
{
    if (!pScale9Grid)
    {
        Scale9Grid* pGrid = static_cast<Scale9Grid*>(Memory::AllocAutoHeap(this, 0x10, AllocInfo(0x102)));
        pScale9Grid = pGrid ? new (pGrid) Scale9Grid : 0;
    }
    Scale9Grid* g = pScale9Grid;
    float d = r.y2; float c = r.x2; float b = r.y1; float a = r.x1;
    g->x1 = a; g->y1 = b; g->x2 = c; g->y2 = d;
}

}}
}   // namespace f4m_1421372f0

// @f4 0x1421373c0
// Scaleform::GFx::ExecuteTag::Trace   gfx_moviedef.h:1735
namespace f4m_1421373d0 {
// Empty stub: returns immediately without touching any state.
void GFx_ExecuteTag_Trace() {
}
}   // namespace f4m_1421373d0

// @f4 0x1421373d0
// Scaleform::GFx::PlaceObject2Tag::Trace   gfx_moviedef.h:1906
namespace f4m_1421373e0 {
void GFx_PlaceObject2Tag_TraceBase(void*, void*, unsigned char);

void GFx_PlaceObject2Tag_Trace(void* apArg1, void* apArg2)
{
    GFx_PlaceObject2Tag_TraceBase(apArg1, apArg2, 6);
}
}   // namespace f4m_1421373e0

// @f4 0x1421373e0
// Scaleform::GFx::PlaceObject2Taga::Trace   gfx_moviedef.h:1942
namespace f4m_1421373f0 {
void GFx_PlaceObject2Tag_TraceBase(void*, void*, unsigned char);

void GFx_PlaceObject2Taga_Trace(void* apArg1, void* apArg2)
{
    GFx_PlaceObject2Tag_TraceBase(apArg1, apArg2, 3);
}
}   // namespace f4m_1421373f0

// @f4 0x1421373f0
// Scaleform::GFx::PlaceObject2Tag::Unpack   gfx_moviedef.h:1898
namespace f4m_142137400 {
void GFx_PlaceObject2Tag_UnpackBase(void*, void*, unsigned char);

void GFx_PlaceObject2Tag_Unpack(void* apArg1, void* apArg2)
{
    GFx_PlaceObject2Tag_UnpackBase(apArg1, apArg2, 6);
}
}   // namespace f4m_142137400

// @f4 0x142137400
// Scaleform::GFx::PlaceObject2Taga::Unpack   gfx_moviedef.h:1937
namespace f4m_142137410 {
void GFx_PlaceObject2Tag_UnpackBase(void*, void*, unsigned char);

void GFx_PlaceObject2Taga_Unpack(void* apArg1, void* apArg2)
{
    GFx_PlaceObject2Tag_UnpackBase(apArg1, apArg2, 3);
}
}   // namespace f4m_142137410

// @f4 0x142137410
// Scaleform::GFx::GFxPlaceObjectBase::UnpackEventHandlers   gfx_moviedef.h:1766
namespace f4m_142137420 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int GFx_GFxPlaceObjectBase_UnpackEventHandlers();
};

int BGSActionData::GFx_GFxPlaceObjectBase_UnpackEventHandlers() {
    return 0;
}
}   // namespace f4m_142137420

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
