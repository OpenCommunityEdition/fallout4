#pragma once
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_charposinfo.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_stringhash.h"
#include "scaleform/kernel/sf_threads.h"
#include "scaleform/render/render_color.h"
#include "scaleform/src/gfx/gfx_moviedef.h"

namespace Scaleform { class File; class Log; class MemoryHeap; class StatBag; struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedEntry; template <class T, class U> class HashsetCachedNodeEntry; template <class T, int U, class V> class Array; template <class T, int U, class V> class ArrayLH; template <class T, int U> struct AllocatorGH; template <class T> class FixedSizeHash; }
namespace Scaleform { namespace GFx { class ASSupport; class ActionControl; class CharacterDef; class DisplayObjContainer; class FileOpener; class FontCompactorParams; class FontPackParams; class FontResource; class GFxPlaceObjectUnpacked; class ImageCreator; class ImageFileHandlerRegistry; class ImagePackParamsBase; class ImagePacker; class ImageResource; class ImportData; class ImportVisitor; class LoadProcess; class LoadStates; class LoadUpdateSync; class LoaderImpl; class LoaderTask; class LogState; class MemoryContext; class Movie; class MovieBindProcess; class MovieDataDef; class MovieDef; class MovieDefBindStates; class MovieDefImpl; class ParseControl; class PathAllocator; class PlaceObject2Tag; class PlaceObject2Taga; class PlaceObject3Tag; class PlaceObjectTag; class ProgressHandler; class Resource; class ResourceHandle; class ResourceId; class ResourceKey; class ResourceWeakLib; class SoundStreamDef; class StateBag; class StateBagImpl; class Stream; class SwfEvent; class TaskManager; class TimelineSnapshot; class URLBuilder; class ZlibSupportBase; struct CharPosInfoFlags; struct CharacterCreateInfo; struct ExporterInfo; struct FontDataUseNode; struct FrameBindData; struct MemoryParams; struct MovieInfo; struct ResourceBindData; struct ResourceDataNode; struct StreamContext; struct TempBindData; }}
namespace Scaleform { namespace Render { class Font; class ShapeMeshProvider; class ThreadCommandQueue; template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

class ImportData {
public:
    struct Symbol {
        Scaleform::String SymbolName;  // 0x0
        int CharacterId;  // 0x8
        unsigned int BindIndex;  // 0xc
    };
    ImportData(const char *, unsigned int);
    ImportData();
    void AddSymbol(const char *, int, unsigned int);
    Scaleform::ArrayLH<Scaleform::GFx::ImportData::Symbol, 2, Scaleform::ArrayDefaultPolicy> Imports;  // 0x0
    Scaleform::StringLH SourceUrl;  // 0x18
    unsigned int Frame;  // 0x20
    unsigned int ImportIndex;  // 0x24
    Scaleform::AtomicPtr<Scaleform::GFx::ImportData> pNext;  // 0x28
};

struct ResourceDataNode {
    ResourceDataNode();
    Scaleform::GFx::ResourceData Data;  // 0x0
    unsigned int BindIndex;  // 0x10
    Scaleform::AtomicPtr<Scaleform::GFx::ResourceDataNode> pNext;  // 0x18
};

struct FontDataUseNode {
    FontDataUseNode();
    Scaleform::GFx::ResourceId Id;  // 0x0
    Scaleform::Ptr<Scaleform::Render::Font> pFontData;  // 0x8
    unsigned int BindIndex;  // 0x10
    Scaleform::AtomicPtr<Scaleform::GFx::FontDataUseNode> pNext;  // 0x18
};

struct FrameBindData {
    FrameBindData();
    unsigned int Frame;  // 0x0
    unsigned int BytesLoaded;  // 0x4
    unsigned int FontCount;  // 0x8
    unsigned int ImportCount;  // 0xc
    unsigned int ResourceCount;  // 0x10
    Scaleform::GFx::ImportData * pImportData;  // 0x18
    Scaleform::GFx::FontDataUseNode * pFontData;  // 0x20
    Scaleform::GFx::ResourceDataNode * pResourceData;  // 0x28
    Scaleform::AtomicPtr<Scaleform::GFx::FrameBindData> pNextFrame;  // 0x30
};

class DataAllocator {
public:
    enum AllocConstants {
        BlockSize = 0x1ff0,
    };
    struct Block {
        Scaleform::GFx::DataAllocator::Block * pNext;  // 0x0
    };
private:
    void * OverflowAlloc(unsigned __int64);
public:
    DataAllocator(Scaleform::MemoryHeap *);
    ~DataAllocator();
    void * Alloc(unsigned __int64);
    void * AllocIndividual(unsigned __int64);
private:
    unsigned char * pCurrent;  // 0x0
    unsigned __int64 BytesLeft;  // 0x8
    Scaleform::GFx::DataAllocator::Block * pAllocations;  // 0x10
    Scaleform::MemoryHeap * pHeap;  // 0x18
};

class LoadUpdateSync : public Scaleform::RefCountBase<Scaleform::GFx::LoadUpdateSync, 264> {
public:
    LoadUpdateSync();
    virtual ~LoadUpdateSync();
    Scaleform::Mutex & GetMutex();
    void UpdateNotify();
    void WaitForNotify();
    void NotifyLoadFinished();
    bool IsLoadFinished() const;
    void WaitForLoadFinished();
private:
    Scaleform::Mutex mMutex;  // 0x10
    Scaleform::WaitCondition WC;  // 0x38
    bool LoadFinished;  // 0x40
};

class MovieDataDef : public Scaleform::GFx::TimelineDef, public Scaleform::GFx::ResourceReport {
public:
    enum MovieDataType {
        MT_Empty,
        MT_Flash,
        MT_Image,
    };
    struct DefBindingData {
        DefBindingData();
        ~DefBindingData();
        Scaleform::AtomicPtr<Scaleform::GFx::FrameBindData> pFrameData;  // 0x0
        Scaleform::GFx::FrameBindData * pFrameDataLast;  // 0x8
        Scaleform::AtomicPtr<Scaleform::GFx::ImportData> pImports;  // 0x10
        Scaleform::GFx::ImportData * pImportsLast;  // 0x18
        Scaleform::AtomicPtr<Scaleform::GFx::FontDataUseNode> pFonts;  // 0x20
        Scaleform::GFx::FontDataUseNode * pFontsLast;  // 0x28
        Scaleform::AtomicPtr<Scaleform::GFx::ResourceDataNode> pResourceNodes;  // 0x30
        Scaleform::GFx::ResourceDataNode * pResourceNodesLast;  // 0x38
    };
    enum MovieLoadState {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError,
    };
    class LoadTaskDataBase : public Scaleform::RefCountBase<Scaleform::GFx::MovieDataDef::LoadTaskDataBase, 264> {
    protected:
        LoadTaskDataBase(Scaleform::MemoryHeap *);
        Scaleform::GFx::DataAllocator TagMemAllocator;  // 0x10
        Scaleform::GFx::PathAllocator * pPathAllocator;  // 0x30
    };
    struct FrameLabelInfo {
        FrameLabelInfo(Scaleform::MemoryHeap *, const Scaleform::String &, unsigned long);
        Scaleform::StringDH Name;  // 0x0
        unsigned long Number;  // 0x10
    };
    struct SceneInfo {
        SceneInfo(Scaleform::MemoryHeap *, const Scaleform::String &, unsigned long);
        void AddFrameLabel(const Scaleform::String &, unsigned long);
        Scaleform::StringDH Name;  // 0x0
        unsigned long Offset;  // 0x10
        unsigned long NumFrames;  // 0x14
        Scaleform::ArrayDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo, 2, Scaleform::ArrayDefaultPolicy> Labels;  // 0x18
    };
    class LoadTaskData : public Scaleform::GFx::MovieDataDef::LoadTaskDataBase {
    public:
        struct ResourceLocker {
            ResourceLocker(const Scaleform::GFx::MovieDataDef::LoadTaskData *);
            ~ResourceLocker();
            const Scaleform::GFx::MovieDataDef::LoadTaskData * pLoadData;  // 0x0
        };
        virtual void AddFrameName(const Scaleform::String &, Scaleform::GFx::LogState *);
        virtual void SetLoadingPlaylistFrame(const Scaleform::GFx::TimelineDef::Frame &, Scaleform::GFx::LogState *);
        virtual void SetLoadingInitActionFrame(const Scaleform::GFx::TimelineDef::Frame &, Scaleform::GFx::LogState *);
        LoadTaskData(Scaleform::GFx::MovieDataDef *, const char *, Scaleform::MemoryHeap *);
        virtual ~LoadTaskData();
        void OnMovieDataDefRelease();
        void InitEmptyMovieDef();
        bool InitImageFileMovieDef(unsigned int, Scaleform::GFx::ImageResource *, Scaleform::GFx::ImageCreator *, Scaleform::Log *, bool);
        Scaleform::MemoryHeap * GetHeap() const;
        Scaleform::MemoryHeap * GetImageHeap();
        Scaleform::GFx::PathAllocator * GetPathAllocator();
        const char * GetFileURL() const;
        unsigned int GetTotalFrames() const;
        unsigned int GetVersion() const;
        const Scaleform::GFx::ExporterInfo * GetExporterInfo() const;
        Scaleform::GFx::LoadUpdateSync * GetFrameUpdateSync() const;
        void BeginSWFLoading(const Scaleform::GFx::MovieHeaderData &);
        void Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::MovieBindProcess *);
        bool FinishLoadingFrame(Scaleform::GFx::LoadProcess *, bool);
        void UpdateLoadState(unsigned int, Scaleform::GFx::MovieDataDef::MovieLoadState);
        void NotifyFrameUpdated();
        void WaitForLoadFinish();
        void WaitForFrame(unsigned int);
        unsigned int GetMetadata(char *, unsigned int) const;
        void SetMetadata(unsigned char *, unsigned int);
        void SetFileAttributesA(unsigned int);
        unsigned int GetFileAttributesA() const;
        void * AllocTagMemory(unsigned __int64);
        Scaleform::GFx::ResourceId GetNextGradientId();
        Scaleform::GFx::ResourceHandle AddNewResourceHandle(Scaleform::GFx::ResourceId);
        void AddResource(Scaleform::GFx::ResourceId, Scaleform::GFx::Resource *);
        void AddCharacter(Scaleform::GFx::ResourceId, Scaleform::GFx::CharacterDef *);
        void ExportResource(const Scaleform::String &, Scaleform::GFx::ResourceId, const Scaleform::GFx::ResourceHandle &);
        bool GetResourceHandle(Scaleform::GFx::ResourceHandle *, Scaleform::GFx::ResourceId) const;
        Scaleform::Render::Font * GetFontData(Scaleform::GFx::ResourceId);
        Scaleform::GFx::FrameBindData * GetFirstFrameBindData() const;
        Scaleform::GFx::FontDataUseNode * GetFirstFont() const;
        Scaleform::GFx::ImportData * GetFirstImport() const;
        bool GetLabeledFrame(const char *, unsigned int *, bool) const;
        const Scaleform::String * GetFrameLabel(unsigned int, unsigned int *) const;
        Scaleform::Array<Scaleform::String, 2, Scaleform::ArrayDefaultPolicy> * GetFrameLabels(unsigned int, Scaleform::Array<Scaleform::String, 2, Scaleform::ArrayDefaultPolicy> *) const;
        void AddScene(const Scaleform::String &, unsigned int);
        bool HasScenes() const;
        Scaleform::GFx::MovieDataDef::SceneInfo * GetScene(unsigned __int64);
        const Scaleform::GFx::MovieDataDef::SceneInfo * GetScene(unsigned __int64) const;
        Scaleform::GFx::MovieDataDef::SceneInfo * GetScenes(unsigned __int64 *);
        const Scaleform::GFx::MovieDataDef::SceneInfo * GetScenes(unsigned __int64 *) const;
        const Scaleform::GFx::TimelineDef::Frame GetPlaylist(int) const;
        bool GetInitActions(Scaleform::GFx::TimelineDef::Frame *, int) const;
        unsigned int GetInitActionListSize() const;
        bool HasInitActions() const;
        Scaleform::GFx::SoundStreamDef * GetSoundStream() const;
        void SetSoundStream(Scaleform::GFx::SoundStreamDef *);
        void SetSwdHandle(unsigned long);
        unsigned long GetSwdHandle() const;
        void SetExtMovieDef(Scaleform::GFx::MovieDef *);
    private:
        Scaleform::MemoryHeap * pHeap;  // 0x38
        Scaleform::Ptr<Scaleform::MemoryHeap> pImageHeap;  // 0x40
        Scaleform::StringLH FileURL;  // 0x48
        Scaleform::GFx::MovieHeaderData Header;  // 0x50
        unsigned int FileAttributes;  // 0xd0
        unsigned char * pMetadata;  // 0xd8
        unsigned int MetadataSize;  // 0xe0
        Scaleform::GFx::MovieDataDef::MovieLoadState LoadState;  // 0xe4
        unsigned int LoadingFrame;  // 0xe8
        volatile bool LoadingCanceled;  // 0xec
        unsigned int TagCount;  // 0xf0
        Scaleform::Ptr<Scaleform::GFx::LoadUpdateSync> pFrameUpdate;  // 0xf8
        Scaleform::GFx::MovieDataDef::DefBindingData BindData;  // 0x100
        unsigned int ResIndexCounter;  // 0x140
        Scaleform::Lock ResourceLock;  // 0x148
        Scaleform::Ptr<Scaleform::GFx::MovieDef> pExtMovieDef;  // 0x170
        Scaleform::HashUncachedLH<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourceHandle, Scaleform::GFx::ResourceId::HashOp, 2> Resources;  // 0x178
        Scaleform::StringHashLH<Scaleform::GFx::ResourceHandle, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > Exports;  // 0x180
        Scaleform::HashLH<Scaleform::GFx::ResourceId, Scaleform::StringLH, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>, 2, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::StringLH, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::StringLH, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::StringLH, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::NodeHashF> > InvExports;  // 0x188
        Scaleform::Lock PlaylistLock;  // 0x190
        Scaleform::ArrayLH<Scaleform::GFx::TimelineDef::Frame, 2, Scaleform::ArrayDefaultPolicy> Playlist;  // 0x1b8
        Scaleform::ArrayLH<Scaleform::GFx::TimelineDef::Frame, 2, Scaleform::ArrayDefaultPolicy> InitActionList;  // 0x1d0
        int InitActionsCnt;  // 0x1e8
        Scaleform::StringHashLH<unsigned int, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > NamedFrames;  // 0x1f0
        Scaleform::GFx::ResourceId GradientIdGenerator;  // 0x1f8
        unsigned long SwdHandle;  // 0x1fc
        Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo, 2, Scaleform::ArrayDefaultPolicy> > Scenes;  // 0x200
    };
    typedef Scaleform::HashUncachedLH<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourceHandle, Scaleform::GFx::ResourceId::HashOp, 2> ResourceHash;
    virtual unsigned int GetLoadingFrame() const;
    virtual unsigned int GetSWFFlags() const;
    MovieDataDef(const Scaleform::GFx::ResourceKey &, Scaleform::GFx::MovieDataDef::MovieDataType, const char *, Scaleform::MemoryHeap *, bool, unsigned __int64);
    virtual ~MovieDataDef();
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const;
    static Scaleform::GFx::MovieDataDef * Create(const Scaleform::GFx::ResourceKey &, Scaleform::GFx::MovieDataDef::MovieDataType, const char *, Scaleform::MemoryHeap *, bool, unsigned __int64);
    Scaleform::MemoryHeap * GetHeap() const;
    Scaleform::MemoryHeap * GetImageHeap();
    void InitEmptyMovieDef();
    bool InitImageFileMovieDef(unsigned int, Scaleform::GFx::ImageResource *, Scaleform::GFx::ImageCreator *, Scaleform::Log *, bool);
    void WaitForLoadFinish(bool) const;
    void WaitForFrame(unsigned int) const;
    float GetFrameRate() const;
    const Scaleform::Render::Rect<float> & GetFrameRectInTwips() const;
    Scaleform::Render::Rect<float> GetFrameRect() const;
    float GetWidth() const;
    float GetHeight() const;
    virtual unsigned int GetVersion() const;
    Scaleform::GFx::MovieDataDef::MovieLoadState GetLoadState() const;
    unsigned long GetFileBytes() const;
    unsigned int GetTagCount() const;
    const char * GetFileURL() const;
    virtual unsigned int GetFrameCount() const;
    const Scaleform::GFx::ExporterInfo * GetExporterInfo() const;
    void GetMovieInfo(Scaleform::GFx::MovieInfo *) const;
    int GetASVersion() const;
    Scaleform::Ptr<Scaleform::GFx::ASSupport> GetASSupport() const;
    unsigned int GetFileAttributesA() const;
    unsigned int GetMetadata(char *, unsigned int) const;
    virtual bool GetLabeledFrame(const char *, unsigned int *, bool) const;
    virtual const Scaleform::String * GetFrameLabel(unsigned int, unsigned int *) const;
    virtual Scaleform::Array<Scaleform::String, 2, Scaleform::ArrayDefaultPolicy> * GetFrameLabels(unsigned int, Scaleform::Array<Scaleform::String, 2, Scaleform::ArrayDefaultPolicy> *) const;
    const Scaleform::GFx::MovieDataDef::SceneInfo * GetScenes(unsigned __int64 *) const;
    bool GetResourceHandle(Scaleform::GFx::ResourceHandle *, Scaleform::GFx::ResourceId) const;
    Scaleform::GFx::FontDataUseNode * GetFirstFont() const;
    Scaleform::GFx::ImportData * GetFirstImport() const;
    static bool TranslateFrameString(const Scaleform::StringHashLH<unsigned int, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > &, const char *, unsigned int *, bool);
    static const Scaleform::String * TranslateNumberToFrameString(const Scaleform::StringHashLH<unsigned int, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > &, unsigned int, unsigned int *);
    virtual const Scaleform::GFx::TimelineDef::Frame GetPlaylist(int) const;
    unsigned int GetInitActionListSize() const;
    bool HasInitActions() const;
    virtual bool GetInitActions(Scaleform::GFx::TimelineDef::Frame *, int) const;
    static Scaleform::GFx::ResourceKey CreateMovieFileKey(const char *, __int64, Scaleform::GFx::FileOpener *, Scaleform::GFx::ImageCreator *);
    virtual Scaleform::GFx::ResourceKey GetKey();
    virtual unsigned int GetResourceTypeCode() const;
    virtual Scaleform::GFx::ResourceReport * GetResourceReport();
    virtual Scaleform::String GetResourceName() const;
    virtual Scaleform::MemoryHeap * GetResourceHeap() const;
    virtual void GetStats(Scaleform::StatBag *, bool);
    Scaleform::GFx::ResourceKey mResourceKey;  // 0x28
    Scaleform::GFx::MovieDataDef::MovieDataType MovieType;  // 0x38
    Scaleform::Ptr<Scaleform::GFx::MovieDataDef::LoadTaskData> pData;  // 0x40
};

class MovieDefBindStates : public Scaleform::RefCountBase<Scaleform::GFx::MovieDefBindStates, 2> {
public:
    MovieDefBindStates(Scaleform::GFx::MovieDefBindStates *);
    MovieDefBindStates(Scaleform::GFx::StateBag *);
    unsigned __int64 GetHashCode() const;
    bool operator==(Scaleform::GFx::MovieDefBindStates &) const;
    bool operator!=(Scaleform::GFx::MovieDefBindStates &) const;
    Scaleform::Ptr<Scaleform::GFx::FileOpener> pFileOpener;  // 0x10
    Scaleform::Ptr<Scaleform::GFx::URLBuilder> pURLBulider;  // 0x18
    Scaleform::Ptr<Scaleform::GFx::ImageCreator> pImageCreator;  // 0x20
    Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry> pImageFileHandlerRegistry;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::ImportVisitor> pImportVisitor;  // 0x30
    Scaleform::Ptr<Scaleform::GFx::FontPackParams> pFontPackParams;  // 0x38
    Scaleform::Ptr<Scaleform::GFx::FontCompactorParams> pFontCompactorParams;  // 0x40
    Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase> pImagePackParams;  // 0x48
};

class LoadStates : public Scaleform::RefCountBase<Scaleform::GFx::LoadStates, 2> {
public:
    LoadStates(Scaleform::GFx::LoaderImpl *, Scaleform::GFx::StateBag *, Scaleform::GFx::MovieDefBindStates *);
    LoadStates();
    virtual ~LoadStates();
    Scaleform::GFx::LoadStates * CloneForImport() const;
    Scaleform::GFx::ResourceWeakLib * GetLib() const;
    Scaleform::GFx::MovieDefBindStates * GetBindStates() const;
    Scaleform::GFx::LogState * GetLogState() const;
    Scaleform::Log * GetLog() const;
    Scaleform::GFx::TaskManager * GetTaskManager() const;
    Scaleform::GFx::ProgressHandler * GetProgressHandler() const;
    Scaleform::GFx::ImageFileHandlerRegistry * GetImageFileHandlerRegistry() const;
    Scaleform::GFx::ZlibSupportBase * GetZlibSupport() const;
    Scaleform::GFx::FontCompactorParams * GetFontCompactorParams() const;
    Scaleform::GFx::FileOpener * GetFileOpener() const;
    Scaleform::GFx::FontPackParams * GetFontPackParams() const;
    void SetRelativePathForDataDef(Scaleform::GFx::MovieDataDef *);
    const Scaleform::String & GetRelativePath() const;
    Scaleform::GFx::ImageCreator * GetLoadTimeImageCreator(unsigned int) const;
    Scaleform::GFx::ImageCreator * GetImageCreator() const;
    Scaleform::File * OpenFile(const char *, unsigned int);
    void BuildURL(Scaleform::String *, const Scaleform::GFx::URLBuilder::LocationInfo &) const;
    bool SubmitBackgroundTask(Scaleform::GFx::LoaderTask *);
    bool IsThreadedLoading() const;
    Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates> pBindStates;  // 0x10
    Scaleform::Ptr<Scaleform::GFx::LogState> pLog;  // 0x18
    Scaleform::Ptr<Scaleform::GFx::ParseControl> pParseControl;  // 0x20
    Scaleform::Ptr<Scaleform::GFx::ProgressHandler> pProgressHandler;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::TaskManager> pTaskManager;  // 0x30
    Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry> pImageFileHandlerRegistry;  // 0x38
    Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> pZlibSupport;  // 0x40
    Scaleform::Ptr<Scaleform::GFx::ASSupport> pAS2Support;  // 0x48
    Scaleform::Ptr<Scaleform::GFx::ASSupport> pAS3Support;  // 0x50
    Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> pWeakResourceLib;  // 0x58
    Scaleform::Ptr<Scaleform::GFx::LoaderImpl> pLoaderImpl;  // 0x60
    Scaleform::String RelativePath;  // 0x68
    bool ThreadedLoading;  // 0x70
    Scaleform::Array<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2, Scaleform::ArrayDefaultPolicy> SubstituteFontMovieDefs;  // 0x78
};

struct CharacterCreateInfo {
    CharacterCreateInfo(Scaleform::GFx::CharacterDef *, Scaleform::GFx::MovieDefImpl *);
    CharacterCreateInfo();
    Scaleform::GFx::CharacterDef * pCharDef;  // 0x0
    Scaleform::GFx::MovieDefImpl * pBindDefImpl;  // 0x8
    Scaleform::GFx::Resource * pResource;  // 0x10
};

class MovieDefImpl : public Scaleform::GFx::MovieDef {
public:
    enum BindStateType {
        BS_NotStarted,
        BS_InProgress,
        BS_Finished,
        BS_Canceled,
        BS_Error,
        BS_StateMask = 15,
        BSF_Frame1Loaded = 256,
        BSF_LastFrameLoaded = 512,
    };
    class BindTaskData : public Scaleform::RefCountBase<Scaleform::GFx::MovieDefImpl::BindTaskData, 2> {
    public:
        BindTaskData(Scaleform::MemoryHeap *, Scaleform::GFx::MovieDataDef *, Scaleform::GFx::MovieDefImpl *, unsigned int, bool);
        virtual ~BindTaskData();
        Scaleform::MemoryHeap * GetBindDataHeap() const;
        void OnMovieDefRelease();
        Scaleform::GFx::MovieDataDef * GetDataDef() const;
        Scaleform::GFx::MovieDefImpl * GetMovieDefImplAddRef();
        void SetBindState(unsigned int);
        unsigned int GetBindState() const;
        Scaleform::GFx::MovieDefImpl::BindStateType GetBindStateType() const;
        unsigned int GetBindStateFlags() const;
        Scaleform::GFx::LoadUpdateSync * GetBindUpdateSync() const;
        void ReleaseBindUpdateSync();
        bool WaitForBindStateFlags(unsigned int);
        unsigned int GetLoadingFrame() const;
        unsigned long GetBytesLoaded() const;
        void UpdateBindingFrame(unsigned int, unsigned long);
        Scaleform::GFx::MovieDefImpl * GetImportSourceMovie(unsigned int);
        void AddResourceImportMovie(Scaleform::GFx::MovieDefImpl *);
        void ResolveImport(Scaleform::GFx::ImportData *, Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::LoadStates *, bool);
        bool ResolveImportThroughFontLib(Scaleform::GFx::ImportData *);
        bool SetResourceBindData(Scaleform::GFx::ResourceDataNode *, Scaleform::GFx::Resource *);
        bool SetResourceBindData(Scaleform::GFx::ResourceId, Scaleform::GFx::ResourceBindData &, const char *);
        Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider> GetShapeMeshProvider(Scaleform::Render::ShapeMeshProvider *);
        void AddShapeMeshProvider(Scaleform::Render::ShapeMeshProvider *, Scaleform::Render::ShapeMeshProvider *);
    private:
        Scaleform::MemoryHeap * pHeap;  // 0x10
        Scaleform::Ptr<Scaleform::GFx::MovieDataDef> pDataDef;  // 0x18
        Scaleform::GFx::MovieDefImpl * pDefImpl_Unsafe;  // 0x20
        unsigned int LoadFlags;  // 0x28
        Scaleform::GFx::ResourceBinding ResourceBinding;  // 0x30
        Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264, Scaleform::ArrayDefaultPolicy> ImportSourceMovies;  // 0x80
        Scaleform::Lock ImportSourceLock;  // 0x98
        Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264, Scaleform::ArrayDefaultPolicy> ResourceImports;  // 0xc0
        Scaleform::HashLH<Scaleform::Render::ShapeMeshProvider *, Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>, Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>, 2, Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *, Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>, Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *, Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>, Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >, Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *, Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>, Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >::NodeHashF> > BoundShapeMeshProviders;  // 0xd8
        volatile unsigned int BindState;  // 0xe0
        Scaleform::Ptr<Scaleform::GFx::LoadUpdateSync> pBindUpdate;  // 0xe8
        volatile unsigned int BindingFrame;  // 0xf0
        volatile unsigned long BytesLoaded;  // 0xf4
        volatile bool BindingCanceled;  // 0xf8
    };
    struct SearchInfo {
        enum SearchStatus {
            NotFound,
            FoundInResources,
            FoundInResourcesNoGlyphs,
            FoundInResourcesNeedFaux,
            FoundInImports,
            FoundInImportsFontLib,
            FoundInExports,
        };
        typedef Scaleform::HashSet<Scaleform::String, Scaleform::String::NoCaseHashFunctor, Scaleform::String::NoCaseHashFunctor, Scaleform::AllocatorGH<Scaleform::String, 2>, Scaleform::HashsetCachedEntry<Scaleform::String, Scaleform::String::NoCaseHashFunctor> > StringSet;
        Scaleform::GFx::MovieDefImpl::SearchInfo::SearchStatus Status;  // 0x0
        Scaleform::HashSet<Scaleform::String, Scaleform::String::NoCaseHashFunctor, Scaleform::String::NoCaseHashFunctor, Scaleform::AllocatorGH<Scaleform::String, 2>, Scaleform::HashsetCachedEntry<Scaleform::String, Scaleform::String::NoCaseHashFunctor> > ImportSearchUrls;  // 0x8
        Scaleform::String ImportFoundUrl;  // 0x10
    };
    virtual Scaleform::GFx::FontResource * GetFontResource(const char *, unsigned int, Scaleform::GFx::MovieDefImpl::SearchInfo *);
    MovieDefImpl(Scaleform::GFx::MovieDataDef *, Scaleform::GFx::MovieDefBindStates *, Scaleform::GFx::LoaderImpl *, unsigned int, Scaleform::GFx::StateBagImpl *, Scaleform::MemoryHeap *, bool, unsigned __int64);
    virtual ~MovieDefImpl();
    virtual Scaleform::GFx::MemoryContext * CreateMemoryContext(const char *, const Scaleform::GFx::MemoryParams &, bool);
    virtual Scaleform::GFx::Movie * CreateInstance(Scaleform::GFx::MemoryContext *, bool, Scaleform::GFx::ActionControl *, Scaleform::Render::ThreadCommandQueue *);
    virtual Scaleform::GFx::Movie * CreateInstance(const Scaleform::GFx::MemoryParams &, bool, Scaleform::GFx::ActionControl *, Scaleform::Render::ThreadCommandQueue *);
    virtual Scaleform::MemoryHeap * GetLoadDataHeap() const;
    virtual Scaleform::MemoryHeap * GetBindDataHeap() const;
    virtual Scaleform::MemoryHeap * GetImageHeap() const;
    virtual Scaleform::GFx::Resource * GetMovieDataResource() const;
    static Scaleform::GFx::ResourceKey CreateMovieKey(Scaleform::GFx::MovieDataDef *, Scaleform::GFx::MovieDefBindStates *);
    Scaleform::GFx::MovieDataDef * GetDataDef() const;
    virtual unsigned int GetFrameCount() const;
    virtual float GetFrameRate() const;
    virtual Scaleform::Render::Rect<float> GetFrameRect() const;
    virtual float GetWidth() const;
    virtual float GetHeight() const;
    virtual unsigned int GetVersion() const;
    virtual unsigned int GetSWFFlags() const;
    virtual const char * GetFileURL() const;
    unsigned long GetFileBytes() const;
    virtual unsigned int GetLoadingFrame() const;
    unsigned long GetBytesLoaded() const;
    Scaleform::GFx::MovieDataDef::MovieLoadState GetLoadState() const;
    unsigned int GetTagCount() const;
    unsigned int GetLoadFlags() const;
    virtual void WaitForLoadFinish(bool) const;
    virtual void WaitForFrame(unsigned int) const;
    virtual const Scaleform::GFx::ExporterInfo * GetExporterInfo() const;
    Scaleform::Render::Rect<float> GetFrameRectInTwips() const;
    Scaleform::GFx::ResourceWeakLib * GetWeakLib() const;
    virtual Scaleform::GFx::StateBag * GetStateBagImpl() const;
    virtual unsigned int GetMetadata(char *, unsigned int) const;
    virtual unsigned int GetFileAttributesA() const;
    void LogError(const char *, ...);
    bool WaitForBindStateFlags(unsigned int);
    Scaleform::GFx::CharacterCreateInfo GetCharacterCreateInfo(Scaleform::GFx::ResourceId);
    Scaleform::GFx::ResourceBinding & GetResourceBinding();
    const Scaleform::GFx::ResourceBinding & GetResourceBinding() const;
    virtual void VisitImportedMovies(Scaleform::GFx::MovieDef::ImportVisitor *);
    virtual void VisitResources(Scaleform::GFx::MovieDef::ResourceVisitor *, unsigned int);
    virtual Scaleform::GFx::Resource * GetResource(const char *) const;
    bool GetExportedResource(Scaleform::GFx::ResourceBindData *, const Scaleform::String &, Scaleform::GFx::MovieDefImpl *);
    const Scaleform::String * GetNameOfExportedResource(Scaleform::GFx::ResourceId) const;
    Scaleform::GFx::ResourceId GetExportedResourceIdByName(const Scaleform::String &) const;
    Scaleform::Ptr<Scaleform::GFx::ASSupport> GetASSupport() const;
    bool DoesDirectlyImport(const Scaleform::GFx::MovieDefImpl *);
    virtual Scaleform::GFx::ResourceKey GetKey();
    virtual unsigned int GetResourceTypeCode() const;
    Scaleform::Ptr<Scaleform::GFx::StateBagImpl> pStateBag;  // 0x20
    Scaleform::Ptr<Scaleform::GFx::LoaderImpl> pLoaderImpl;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates> pBindStates;  // 0x30
    Scaleform::Ptr<Scaleform::GFx::MovieDefImpl::BindTaskData> pBindData;  // 0x38
};

class MovieBindProcess : public Scaleform::GFx::LoaderTask {
public:
    MovieBindProcess(Scaleform::GFx::LoadStates *, Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::LoaderImpl::LoadStackItem *);
    virtual ~MovieBindProcess();
    Scaleform::GFx::MovieDefImpl::BindStateType BindNextFrame();
    void SetBindState(unsigned int);
    unsigned int GetBindState() const;
    Scaleform::GFx::MovieDefImpl::BindStateType GetBindStateType() const;
    unsigned int GetBindStateFlags() const;
    Scaleform::GFx::FrameBindData * GetNextFrameBindData();
    void FinishBinding();
    void SetTempBindData(Scaleform::GFx::TempBindData *);
    Scaleform::GFx::TempBindData * GetTempBindData() const;
    virtual void Execute();
    virtual void OnAbandon(bool);
private:
    Scaleform::GFx::FrameBindData * pFrameBindData;  // 0x20
    Scaleform::GFx::ResourceId GlyphTextureIdGen;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::ImagePacker> pImagePacker;  // 0x30
    Scaleform::Ptr<Scaleform::GFx::MovieDefImpl::BindTaskData> pBindData;  // 0x38
    Scaleform::GFx::MovieDataDef * pDataDef;  // 0x40
    bool Stripped;  // 0x48
    Scaleform::GFx::LoaderImpl::LoadStackItem * pLoadStack;  // 0x50
    Scaleform::GFx::TempBindData * pTempBindData;  // 0x58
};

class ExecuteTag {
public:
    struct DepthResId {
        DepthResId(const Scaleform::GFx::ExecuteTag::DepthResId &);
        DepthResId(Scaleform::GFx::ResourceId, int);
        DepthResId();
        Scaleform::GFx::ExecuteTag::DepthResId & operator=(const Scaleform::GFx::ExecuteTag::DepthResId &);
        bool operator==(const Scaleform::GFx::ExecuteTag::DepthResId &) const;
        bool operator!=(const Scaleform::GFx::ExecuteTag::DepthResId &) const;
        int Depth;  // 0x0
        Scaleform::GFx::ResourceId Id;  // 0x4
    };
    virtual ~ExecuteTag();
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    virtual void ExecuteWithPriority(Scaleform::GFx::DisplayObjContainer *, Scaleform::GFx::ActionPriority::Priority);
    virtual bool IsRemoveTag() const;
    virtual bool IsActionTag() const;
    virtual bool IsInitImportActionsTag() const;
    virtual void AddToTimelineSnapshot(Scaleform::GFx::TimelineSnapshot *, unsigned int);
    virtual void Trace(const char *);
    static void LoadData(Scaleform::GFx::Stream *, unsigned char *, unsigned __int64, unsigned __int64);
};

class GFxPlaceObjectBase : public Scaleform::GFx::ExecuteTag {
public:
    enum PlaceActionType {
        Place_Add,
        Place_Move,
        Place_Replace,
    };
    struct UnpackedData {
        Scaleform::GFx::CharPosInfo Pos;  // 0x0
        Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> * pEventHandlers;  // 0x70
        const char * Name;  // 0x78
        Scaleform::GFx::GFxPlaceObjectBase::PlaceActionType PlaceType;  // 0x80
    };
    typedef Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> EventArrayType;
    virtual void Unpack(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &) = 0;
    virtual Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> * UnpackEventHandlers();
    virtual Scaleform::GFx::CharPosInfoFlags GetFlags() const = 0;
    virtual void Trace(const char *) = 0;
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *) = 0;
};

class GFxPlaceObjectUnpacked : public Scaleform::GFx::GFxPlaceObjectBase {
public:
    GFxPlaceObjectUnpacked();
private:
    GFxPlaceObjectUnpacked(const Scaleform::GFx::GFxPlaceObjectUnpacked &);
    Scaleform::GFx::GFxPlaceObjectUnpacked & operator=(const Scaleform::GFx::GFxPlaceObjectUnpacked &);
public:
    virtual ~GFxPlaceObjectUnpacked();
    virtual void Unpack(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &);
    virtual Scaleform::GFx::CharPosInfoFlags GetFlags() const;
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    virtual void AddToTimelineSnapshot(Scaleform::GFx::TimelineSnapshot *, unsigned int);
    virtual void Trace(const char *);
    void InitializeToAdd(const Scaleform::GFx::CharPosInfo &);
    Scaleform::GFx::CharPosInfo Pos;  // 0x10
};

class PlaceObjectTag : public Scaleform::GFx::GFxPlaceObjectBase {
public:
    PlaceObjectTag();
private:
    PlaceObjectTag(const Scaleform::GFx::PlaceObjectTag &);
    Scaleform::GFx::PlaceObjectTag & operator=(const Scaleform::GFx::PlaceObjectTag &);
public:
    virtual ~PlaceObjectTag();
    static unsigned __int64 ComputeDataSize(Scaleform::GFx::Stream *);
    void CheckForCxForm(unsigned __int64);
    virtual void Unpack(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &);
    virtual Scaleform::GFx::CharPosInfoFlags GetFlags() const;
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    virtual void AddToTimelineSnapshot(Scaleform::GFx::TimelineSnapshot *, unsigned int);
    virtual void Trace(const char *);
protected:
    unsigned short GetDepth() const;
public:
    bool HasCxForm;  // 0x8
    unsigned char pData[1];  // 0x9
};

class PlaceObject2Tag : public Scaleform::GFx::GFxPlaceObjectBase {
public:
    enum PlaceObject2Flags {
        PO2_HasActions = 128,
        PO2_HasClipBracket = 64,
        PO2_HasName = 32,
        PO2_HasRatio = 16,
        PO2_HasCxform = 8,
        PO2_HasMatrix = 4,
        PO2_HasChar = 2,
        PO2_FlagMove = 1,
    };
protected:
    virtual void ProcessEventHandlers(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &, Scaleform::GFx::StreamContext &, const unsigned char *, unsigned char);
public:
    PlaceObject2Tag();
private:
    PlaceObject2Tag(const Scaleform::GFx::PlaceObject2Tag &);
    Scaleform::GFx::PlaceObject2Tag & operator=(const Scaleform::GFx::PlaceObject2Tag &);
public:
    virtual ~PlaceObject2Tag();
    static bool HasEventHandlers(Scaleform::GFx::Stream *);
    static void RestructureForEventHandlers(unsigned char *);
    static Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> * GetEventHandlersPtr(const unsigned char *);
    static void SetEventHandlersPtr(unsigned char *, Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> *);
    static unsigned __int64 ComputeDataSize(Scaleform::GFx::Stream *, unsigned int);
    virtual void Unpack(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &);
    virtual Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> * UnpackEventHandlers();
    virtual Scaleform::GFx::CharPosInfoFlags GetFlags() const;
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    virtual void AddToTimelineSnapshot(Scaleform::GFx::TimelineSnapshot *, unsigned int);
    virtual void Trace(const char *);
protected:
    unsigned short GetDepth() const;
    Scaleform::GFx::GFxPlaceObjectBase::PlaceActionType GetPlaceType() const;
    void ExecuteBase(Scaleform::GFx::DisplayObjContainer *, unsigned char);
    void AddToTimelineSnapshotBase(Scaleform::GFx::TimelineSnapshot *, unsigned int, unsigned char);
    void TraceBase(const char *, unsigned char);
    void UnpackBase(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &, unsigned char);
public:
    unsigned char pData[1];  // 0x8
};

class PlaceObject2Taga : public Scaleform::GFx::PlaceObject2Tag {
public:
    PlaceObject2Taga();
private:
    PlaceObject2Taga(const Scaleform::GFx::PlaceObject2Taga &);
    Scaleform::GFx::PlaceObject2Taga & operator=(const Scaleform::GFx::PlaceObject2Taga &);
public:
    virtual void Unpack(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &);
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    virtual void Trace(const char *);
};

class PlaceObject3Tag : public Scaleform::GFx::GFxPlaceObjectBase {
public:
    enum PlaceObject3Flags {
        PO3_Invisible = 32,
        PO3_HasImage = 16,
        PO3_HasClassName = 8,
        PO3_BitmapCaching = 4,
        PO3_HasBlendMode = 2,
        PO3_HasFilters = 1,
    };
protected:
    virtual void ProcessEventHandlers(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &, Scaleform::GFx::StreamContext &, const unsigned char *);
public:
    PlaceObject3Tag();
private:
    PlaceObject3Tag(const Scaleform::GFx::PlaceObject3Tag &);
    Scaleform::GFx::PlaceObject3Tag & operator=(const Scaleform::GFx::PlaceObject3Tag &);
public:
    virtual ~PlaceObject3Tag();
    static unsigned __int64 ComputeDataSize(Scaleform::GFx::Stream *);
    virtual void Unpack(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &);
    virtual Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> * UnpackEventHandlers();
    virtual Scaleform::GFx::CharPosInfoFlags GetFlags() const;
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    virtual void AddToTimelineSnapshot(Scaleform::GFx::TimelineSnapshot *, unsigned int);
    virtual void Trace(const char *);
protected:
    unsigned short GetDepth() const;
    Scaleform::GFx::GFxPlaceObjectBase::PlaceActionType GetPlaceType() const;
public:
    unsigned char pData[1];  // 0x8
};

class RemoveObject2Tag : public Scaleform::GFx::ExecuteTag {
public:
    virtual void Read(Scaleform::GFx::LoadProcess *);
protected:
    virtual void CheckEventHandlers(void **, Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> *);
public:
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    virtual bool IsRemoveTag() const;
protected:
    void AddToTimelineSnapshot(unsigned short, Scaleform::GFx::TimelineSnapshot *);
public:
    virtual void AddToTimelineSnapshot(Scaleform::GFx::TimelineSnapshot *, unsigned int);
    virtual void Trace(const char *);
    unsigned short Depth;  // 0x8
};

class RemoveObjectTag : public Scaleform::GFx::RemoveObject2Tag {
public:
    virtual void Read(Scaleform::GFx::LoadProcess *);
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    virtual void Trace(const char *);
    unsigned short Id;  // 0x10
};

class SetBackgroundColorTag : public Scaleform::GFx::ExecuteTag {
public:
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    void ExecuteState(Scaleform::GFx::DisplayObjContainer *);
    void Read(Scaleform::GFx::LoadProcess *);
    Scaleform::Render::Color Color;  // 0x8
};

class GFxInitImportActions : public Scaleform::GFx::ExecuteTag {
public:
    GFxInitImportActions();
    void SetImportIndex(unsigned int);
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    void ExecuteInContext(Scaleform::GFx::DisplayObjContainer *, Scaleform::GFx::MovieDefImpl *, bool);
    virtual bool IsInitImportActionsTag() const;
private:
    unsigned int ImportIndex;  // 0x8
};

}  // namespace GFx

}  // namespace Scaleform
