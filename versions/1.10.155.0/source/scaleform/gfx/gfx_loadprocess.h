#pragma once
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/gfx/gfx_tags.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/imagefiles/jpeg_imagefile.h"

namespace Scaleform { class File; class Log; class MemoryHeap; class String; template <class T, class U> class HashsetCachedEntry; template <class T> class FixedSizeHash; template <int T, int U, int V> struct ArrayConstPolicy; }
namespace Scaleform { namespace GFx { class CharacterDef; class ExecuteTag; class ImportData; class LoadProcess; class LoadStates; class LogState; class MovieBindProcess; class MovieDefBindStates; class PathAllocator; class Resource; class ResourceData; class ResourceHandle; class ResourceId; class ResourceWeakLib; class Stream; class TimelineIODef; struct ExporterInfo; struct FontDataUseNode; struct FrameBindData; struct ImageFileInfo; struct ResourceBindData; struct ResourceDataNode; struct SubImageResourceInfo; struct TagInfo; struct TempBindData; }}
namespace Scaleform { namespace Render { class Color; class Font; class ImageSource; }}
namespace Scaleform { namespace Render { namespace JPEG { struct TablesHeader; }}}

namespace Scaleform {

namespace GFx {

struct TempBindData : public Scaleform::NewOverrideBase<2> {
    Scaleform::HashSetLH<unsigned int, Scaleform::FixedSizeHash<unsigned int>, Scaleform::FixedSizeHash<unsigned int>, 2, Scaleform::HashsetCachedEntry<unsigned int, Scaleform::FixedSizeHash<unsigned int> > > FillStyleImageWrap;  // 0x0
};

class LoadProcess : public Scaleform::GFx::LoaderTask, public Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess> {
public:
    enum LoadStateType {
        LS_LoadingRoot,
        LS_LoadingSprite,
        LS_LoadState_Count,
    };
    typedef Scaleform::ArrayConstPolicy<32, 16, 0> SizePolicyType;
    typedef Scaleform::Array<Scaleform::GFx::ExecuteTag *, 2, Scaleform::ArrayConstPolicy<32, 16, 0> > ExecuteTagArrayType;
    LoadProcess(Scaleform::GFx::MovieDataDef *, Scaleform::GFx::LoadStates *, unsigned int);
    virtual ~LoadProcess();
    bool BeginSWFLoading(Scaleform::File *);
    void SetBindProcess(Scaleform::GFx::MovieBindProcess * pbindProcess) { pBindProcess = pbindProcess; }
    void SetJpegHeader(Scaleform::Render::JPEG::TablesHeader * pjpegTables) { pJpegTables = pjpegTables; }
    Scaleform::Render::JPEG::TablesHeader * GetJpegHeader() const { return pJpegTables; }
    Scaleform::GFx::MovieDataDef * GetDataDef_Unsafe() const { return pDataDef_Unsafe; }
    const Scaleform::GFx::SWFProcessInfo & GetProcessInfo() const { return ProcessInfo; }
    Scaleform::GFx::MovieDataDef::LoadTaskData * GetLoadTaskData() const;
    const char * GetFileURL() const { return pLoadData->GetFileURL(); }
    unsigned int GetVersion() const { return pLoadData->GetVersion(); }
    unsigned int GetLoadingFrame() const { return pLoadData->LoadingFrame; }
    unsigned int GetTotalFrames() const { return pLoadData->GetTotalFrames(); }
    const Scaleform::GFx::ExporterInfo * GetExporterInfo() const { return pLoadData->GetExporterInfo(); }
    Scaleform::GFx::ResourceWeakLib * GetWeakLib() const;
    Scaleform::GFx::LoadStates * GetLoadStates() const { return pLoadStates; }
    Scaleform::GFx::MovieDefBindStates * GetBindStates() const;
    Scaleform::GFx::Stream * GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }
    void SetAltStream(Scaleform::GFx::Stream * pstream) { pAltStream = pstream; }
    bool HasAltStream() const;
    unsigned char ReadU8() { return GetStream()->ReadU8(); }
    unsigned short ReadU16() { return GetStream()->ReadU16(); }
    unsigned long ReadU32() { return GetStream()->ReadU32(); }
    char ReadS8();
    short ReadS16() { return GetStream()->ReadS16(); }
    long ReadS32();
    void AlignStream() { GetStream()->Align(); }
    Scaleform::File * GetUnderlyingFile() { return GetStream()->GetUnderlyingFile(); }
    int GetTagEndPosition() { return GetStream()->GetTagEndPosition(); }
    int Tell() { return GetStream()->Tell(); }
    void SetPosition(int pos) { GetStream()->SetPosition(pos); }
    void ReadRgbaTag(Scaleform::Render::Color *, Scaleform::GFx::TagType);
    Scaleform::GFx::LogState * GetLogState() const { return pLoadStates->GetLogState(); }
    Scaleform::Log * GetLog() const { return pLoadStates->GetLog(); }
    bool IsVerboseParse() const { return ParseFlags & 1; }
    bool IsVerboseParseShape() const;
    bool IsVerboseParseMorphShape() const;
    bool IsVerboseParseAction() const;
    bool IsLoadingImageData() const { return true; }
    bool IsLoadingFontShapes() const { return true; }
    Scaleform::MemoryHeap * GetLoadHeap() const { return pLoadData->GetHeap(); }
    Scaleform::MemoryHeap * GetLoadImageHeap() const;
    void SetMetadata(unsigned char * pdata, unsigned int size) { pLoadData->SetMetadata(pdata, size); }
    void SetFileAttributesA(unsigned int attrs) { pLoadData->SetFileAttributesA(attrs); }
    unsigned int GetFileAttributesA() const { return pLoadData->GetFileAttributesA(); }
    void * AllocTagMemory(unsigned __int64 bytes) { return pLoadData->AllocTagMemory(bytes); }
    Scaleform::GFx::ResourceId GetNextGradientId();
    Scaleform::GFx::ResourceHandle AddNewResourceHandle(Scaleform::GFx::ResourceId rid) { return pLoadData->AddNewResourceHandle(rid); }
    void AddResource(Scaleform::GFx::ResourceId rid, Scaleform::GFx::Resource * pres) {
        if (LoadState == LS_LoadingRoot)
            pLoadData->AddResource(rid, pres);
    }

    void AddCharacter(Scaleform::GFx::ResourceId rid, Scaleform::GFx::CharacterDef * pdef) {
        pdef->SetId(rid);
        pLoadData->AddCharacter(rid, pdef);
    }

    Scaleform::GFx::ResourceHandle AddDataResource(Scaleform::GFx::ResourceId, const Scaleform::GFx::ResourceData &);
    Scaleform::GFx::ResourceHandle AddFontDataResource(Scaleform::GFx::ResourceId, Scaleform::Render::Font *);
    void AddImageResource(Scaleform::GFx::ResourceId, Scaleform::Render::ImageSource *);
    void AddImportData(Scaleform::GFx::ImportData *);
    void ExportResource(const Scaleform::String & symbol, Scaleform::GFx::ResourceId rid, const Scaleform::GFx::ResourceHandle & pres) {
        pLoadData->ExportResource(symbol, rid, pres);
    }

    bool GetResourceHandle(Scaleform::GFx::ResourceHandle * phandle, Scaleform::GFx::ResourceId rid) const {
        return pLoadData->GetResourceHandle(phandle, rid);
    }

    Scaleform::Render::Font * GetFontData(Scaleform::GFx::ResourceId rid) { return pLoadData->GetFontData(rid); }
    Scaleform::GFx::FrameBindData * CreateFrameBindData();
    void EnterSpriteDef(Scaleform::GFx::TimelineIODef * pdef) {
        LoadState = LS_LoadingSprite;
        pTimelineDef = pdef;
    }

    void LeaveSpriteDef() {
        LoadState = LS_LoadingRoot;
        pTimelineDef = 0;
    }

    Scaleform::GFx::PathAllocator * GetPathAllocator() const { return pLoadData->GetPathAllocator(); }
    void AddFrameName(const Scaleform::String & name, Scaleform::GFx::LogState * plog) {
        if (LoadState == LS_LoadingSprite)
            pTimelineDef->AddFrameName(name, plog);
        else
            pLoadData->AddFrameName(name, plog);
    }

    void AddScene(const Scaleform::String & name, unsigned int offset) { pLoadData->AddScene(name, offset); }
    bool HasScenes() const { return pLoadData->HasScenes(); }
    Scaleform::GFx::MovieDataDef::SceneInfo * GetScene(unsigned __int64 index) { return pLoadData->GetScene(index); }
    const Scaleform::GFx::MovieDataDef::SceneInfo * GetScene(unsigned __int64) const;
    Scaleform::GFx::MovieDataDef::SceneInfo * GetScenes(unsigned __int64 *);
    const Scaleform::GFx::MovieDataDef::SceneInfo * GetScenes(unsigned __int64 *) const;
    void AddExecuteTag(Scaleform::GFx::ExecuteTag * ptag) { FrameTags[LoadState].PushBack(ptag); }
    void AddInitAction(Scaleform::GFx::ResourceId spriteId, Scaleform::GFx::ExecuteTag * ptag) { InitActionTags.PushBack(ptag); }
    unsigned __int64 GetInitActionTagsNum() const;
    unsigned int GetASInitActionTagsNum() const { return ASInitActionTagsNum; }
    void IncASInitActionTagsNum() { ++ASInitActionTagsNum; }
    Scaleform::GFx::TimelineDef::Frame TagArrayToFrame(Scaleform::Array<Scaleform::GFx::ExecuteTag *, 2, Scaleform::ArrayConstPolicy<32, 16, 0> > &);
    void CommitFrameTags();
    void CleanupFrameTags();
    bool FrameTagsAvailable() const {
        return FrameTags[LoadState].GetSize() > 0 || (LoadState == LS_LoadingRoot && InitActionTags.GetSize() > 0);
    }

    void SetTempBindData(Scaleform::GFx::TempBindData * pdata) { pTempBindData = pdata; }
    Scaleform::GFx::TempBindData * GetTempBindData() const { return pTempBindData; }
    void ReportProgress(const Scaleform::String & fileUrl, const Scaleform::GFx::TagInfo & info, bool loadedAll) {
        ProgressHandler *phandler = pLoadStates->GetProgressHandler();
        if (phandler)
            phandler->LoadTagUpdate(ProgressHandler::TagInfo(fileUrl, info.TagType, info.TagOffset, info.TagLength, info.TagDataOffset), loadedAll);
    }

    virtual void Execute() { pLoadData->Read(this, pBindProcess); }
    virtual void OnAbandon(bool started) {
        if (started)
            pLoadData->OnMovieDataDefRelease();
        if (pBindProcess && !started)
            pBindProcess->SetBindState(MovieDefImpl::BS_Canceled);
    }

    bool GetNextCodeOffset(int *);
private:
    unsigned int ParseFlags;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::MovieBindProcess> pBindProcess;  // 0x30
    Scaleform::Ptr<Scaleform::GFx::MovieDataDef::LoadTaskData> pLoadData;  // 0x38
    Scaleform::GFx::MovieDataDef * pDataDef_Unsafe;  // 0x40
    Scaleform::GFx::SWFProcessInfo ProcessInfo;  // 0x50
    Scaleform::Ptr<Scaleform::Render::JPEG::TablesHeader> pJpegTables;  // 0x360
    unsigned int LoadFlags;  // 0x368
    unsigned int ImportIndex;  // 0x36c
    Scaleform::GFx::TempBindData * pTempBindData;  // 0x370
    unsigned int ImportDataCount;  // 0x378
    unsigned int ResourceDataCount;  // 0x37c
    unsigned int FontDataCount;  // 0x380
    Scaleform::GFx::ImportData * pImportDataLast;  // 0x388
    Scaleform::GFx::ImportData * pImportData;  // 0x390
    Scaleform::GFx::ResourceDataNode * pResourceData;  // 0x398
    Scaleform::GFx::ResourceDataNode * pResourceDataLast;  // 0x3a0
    Scaleform::GFx::FontDataUseNode * pFontData;  // 0x3a8
    Scaleform::GFx::FontDataUseNode * pFontDataLast;  // 0x3b0
    Scaleform::GFx::LoadProcess::LoadStateType LoadState;  // 0x3b8
    Scaleform::GFx::TimelineIODef * pTimelineDef;  // 0x3c0
    Scaleform::Array<Scaleform::GFx::ExecuteTag *, 2, Scaleform::ArrayConstPolicy<32, 16, 0> > FrameTags[2];  // 0x3c8
    Scaleform::Array<Scaleform::GFx::ExecuteTag *, 2, Scaleform::ArrayConstPolicy<32, 16, 0> > InitActionTags;  // 0x3f8
    unsigned int ASInitActionTagsNum;  // 0x410
    Scaleform::GFx::Stream * pAltStream;  // 0x418
};

class ImageFileResourceCreator : public Scaleform::GFx::ResourceData::DataInterface {
public:
    typedef void * DataHandle;
private:
    virtual bool CreateResource(void *, Scaleform::GFx::ResourceBindData *, Scaleform::GFx::LoadStates *, Scaleform::MemoryHeap *) const;
public:
    static Scaleform::GFx::ResourceData CreateImageFileResourceData(Scaleform::GFx::ImageFileInfo *);
};

class ImageResourceCreator : public Scaleform::GFx::ResourceData::DataInterface {
public:
    typedef void * DataHandle;
private:
    virtual bool CreateResource(void *, Scaleform::GFx::ResourceBindData *, Scaleform::GFx::LoadStates *, Scaleform::MemoryHeap *) const;
public:
    static Scaleform::GFx::ResourceData CreateImageResourceData(Scaleform::Render::ImageSource *);
};

class SubImageResourceCreator : public Scaleform::GFx::ResourceData::DataInterface {
public:
    typedef void * DataHandle;
private:
    virtual bool CreateResource(void *, Scaleform::GFx::ResourceBindData *, Scaleform::GFx::LoadStates *, Scaleform::MemoryHeap *) const;
public:
    static Scaleform::GFx::ResourceData CreateSubImageResourceData(Scaleform::GFx::SubImageResourceInfo *);
};

class FontResourceCreator : public Scaleform::GFx::ResourceData::DataInterface {
public:
    typedef void * DataHandle;
private:
    virtual bool CreateResource(void *, Scaleform::GFx::ResourceBindData *, Scaleform::GFx::LoadStates *, Scaleform::MemoryHeap *) const;
};

}  // namespace GFx

}  // namespace Scaleform
