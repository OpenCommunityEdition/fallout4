#pragma once
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_charposinfo.h"
#include "scaleform/gfx/gfx_imagecreator.h"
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
#include "scaleform/render/render_font.h"
#include "scaleform/render/render_shapemeshprovider.h"
#include "scaleform/render/render_twips.h"
#include "scaleform/src/gfx/gfx_moviedef.h"

namespace Scaleform { class File; class Log; class MemoryHeap; class StatBag; struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedEntry; template <class T, class U> class HashsetCachedNodeEntry; template <class T, int U, class V> class Array; template <class T, int U, class V> class ArrayLH; template <class T, int U> struct AllocatorGH; template <class T> class FixedSizeHash; }
namespace Scaleform { namespace GFx { class ASSupport; class ActionControl; class CharacterDef; class DisplayObjContainer; class FileOpener; class FontCompactorParams; class FontPackParams; class FontResource; class GFxPlaceObjectUnpacked; class ImageCreator; class ImageFileHandlerRegistry; class ImagePackParamsBase; class ImagePacker; class ImageResource; class ImportData; class ImportVisitor; class LoadProcess; class LoadStates; class LoadUpdateSync; class LoaderImpl; class LoaderTask; class LogState; class MemoryContext; class Movie; class MovieBindProcess; class MovieDataDef; class MovieDef; class MovieDefBindStates; class MovieDefImpl; class ParseControl; class PathAllocator; class PlaceObject2Tag; class PlaceObject2Taga; class PlaceObject3Tag; class PlaceObjectTag; class ProgressHandler; class Resource; class ResourceHandle; class ResourceId; class ResourceKey; class ResourceWeakLib; class SoundStreamDef; class StateBag; class StateBagImpl; class Stream; class SwfEvent; class TaskManager; class TimelineSnapshot; class URLBuilder; class ZlibSupportBase; struct CharPosInfoFlags; struct CharacterCreateInfo; struct ExporterInfo; struct FontDataUseNode; struct FrameBindData; struct MemoryParams; struct MovieInfo; struct ResourceBindData; struct ResourceDataNode; struct StreamContext; struct TempBindData; }}
namespace Scaleform { namespace Render { class Font; class ShapeMeshProvider; class ThreadCommandQueue; template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

class ImportData {
public:
    struct Symbol {
        Scaleform::String SymbolName;
        int CharacterId;
        unsigned int BindIndex;
    };
    ImportData(const char *, unsigned int);
    ImportData() : Frame(0), ImportIndex(0) { }
    void AddSymbol(const char * name, int characterId, unsigned int bindIndex) {
        Symbol symbol;
        symbol.SymbolName = name;
        symbol.CharacterId = characterId;
        symbol.BindIndex = bindIndex;
        Imports.PushBack(symbol);
    }

    Scaleform::ArrayLH<Scaleform::GFx::ImportData::Symbol, 2, Scaleform::ArrayDefaultPolicy> Imports;
    Scaleform::StringLH SourceUrl;
    unsigned int Frame;
    unsigned int ImportIndex;
    Scaleform::AtomicPtr<Scaleform::GFx::ImportData> pNext;
};

struct ResourceDataNode {
    ResourceDataNode() { }
    Scaleform::GFx::ResourceData Data;
    unsigned int BindIndex;
    Scaleform::AtomicPtr<Scaleform::GFx::ResourceDataNode> pNext;
};

struct FontDataUseNode {
    FontDataUseNode() : BindIndex(0) { }
    Scaleform::GFx::ResourceId Id;
    Scaleform::Ptr<Scaleform::Render::Font> pFontData;
    unsigned int BindIndex;
    Scaleform::AtomicPtr<Scaleform::GFx::FontDataUseNode> pNext;
};

struct FrameBindData {
    FrameBindData() :
        Frame(0), BytesLoaded(0), FontCount(0), ImportCount(0), ResourceCount(0), pImportData(0), pFontData(0), pResourceData(0) {
    }

    unsigned int Frame;
    unsigned int BytesLoaded;
    unsigned int FontCount;
    unsigned int ImportCount;
    unsigned int ResourceCount;
    Scaleform::GFx::ImportData * pImportData;
    Scaleform::GFx::FontDataUseNode * pFontData;
    Scaleform::GFx::ResourceDataNode * pResourceData;
    Scaleform::AtomicPtr<Scaleform::GFx::FrameBindData> pNextFrame;
};

class DataAllocator {
public:
    enum AllocConstants {
        BlockSize = 0x1ff0,
    };
    struct Block {
        Scaleform::GFx::DataAllocator::Block * pNext;
    };
private:
    void * OverflowAlloc(unsigned __int64);
public:
    DataAllocator(Scaleform::MemoryHeap *);
    ~DataAllocator();
    void * Alloc(unsigned __int64 bytes) {
        const UPInt size = (bytes + 7) & ~UPInt(7);
        if (size <= BytesLeft) {
            void *presult = pCurrent;
            pCurrent += size;
            BytesLeft -= size;
            return presult;
        }
        return OverflowAlloc(size);
    }

    void * AllocIndividual(unsigned __int64);
private:
    unsigned char * pCurrent;
    unsigned __int64 BytesLeft;
    Scaleform::GFx::DataAllocator::Block * pAllocations;
    Scaleform::MemoryHeap * pHeap;
};

class LoadUpdateSync : public Scaleform::RefCountBase<Scaleform::GFx::LoadUpdateSync, 264> {
public:
    LoadUpdateSync() : mMutex(true, false), LoadFinished(false) { }
    virtual ~LoadUpdateSync() { }
    Scaleform::Mutex & GetMutex() { return mMutex; }
    void UpdateNotify() { WC.NotifyAll(); }
    void WaitForNotify() { WC.Wait(&mMutex, 0xFFFFFFFF); }
    void NotifyLoadFinished() {
        Mutex::Locker lock(&mMutex);
        LoadFinished = true;
        WC.NotifyAll();
    }

    bool IsLoadFinished() const { return LoadFinished; }
    void WaitForLoadFinished() {
        Mutex::Locker lock(&mMutex);
        while (!LoadFinished)
            WC.Wait(&mMutex, 0xFFFFFFFF);
    }

private:
    Scaleform::Mutex mMutex;
    Scaleform::WaitCondition WC;
    bool LoadFinished;
};

class MovieDataDef : public Scaleform::GFx::TimelineDef, public Scaleform::GFx::ResourceReport {
public:
    enum MovieDataType {
        MT_Empty,
        MT_Flash,
        MT_Image,
    };
    struct DefBindingData {
        DefBindingData() : pFrameDataLast(0), pImportsLast(0), pFontsLast(0), pResourceNodesLast(0) { }

        ~DefBindingData();
        Scaleform::AtomicPtr<Scaleform::GFx::FrameBindData> pFrameData;
        Scaleform::GFx::FrameBindData * pFrameDataLast;
        Scaleform::AtomicPtr<Scaleform::GFx::ImportData> pImports;
        Scaleform::GFx::ImportData * pImportsLast;
        Scaleform::AtomicPtr<Scaleform::GFx::FontDataUseNode> pFonts;
        Scaleform::GFx::FontDataUseNode * pFontsLast;
        Scaleform::AtomicPtr<Scaleform::GFx::ResourceDataNode> pResourceNodes;
        Scaleform::GFx::ResourceDataNode * pResourceNodesLast;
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
        LoadTaskDataBase(Scaleform::MemoryHeap * pheap) : TagMemAllocator(pheap), pPathAllocator(0) { }
        Scaleform::GFx::DataAllocator TagMemAllocator;
        Scaleform::GFx::PathAllocator * pPathAllocator;
    };
    struct FrameLabelInfo {
        FrameLabelInfo(Scaleform::MemoryHeap * pheap, const Scaleform::String & name, unsigned long number) : Name(pheap, name), Number(number) {
        }

        Scaleform::StringDH Name;
        unsigned long Number;
    };
    struct SceneInfo {
        SceneInfo(Scaleform::MemoryHeap * pheap, const Scaleform::String & name, unsigned long offset) : Name(pheap, name), Offset(offset), NumFrames(0), Labels(pheap) {
        }

        void AddFrameLabel(const Scaleform::String & name, unsigned long number) {
            Labels.PushBack(FrameLabelInfo(Name.GetHeap(), name, number));
        }

        Scaleform::StringDH Name;
        unsigned long Offset;
        unsigned long NumFrames;
        Scaleform::ArrayDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo, 2, Scaleform::ArrayDefaultPolicy> Labels;
    };
    class LoadTaskData : public Scaleform::GFx::MovieDataDef::LoadTaskDataBase {
        friend class Scaleform::GFx::LoadProcess;
        friend class Scaleform::GFx::MovieDataDef;

    public:
        struct ResourceLocker {
            ResourceLocker(const Scaleform::GFx::MovieDataDef::LoadTaskData * ploadData) : pLoadData(0) {
                if (ploadData->LoadState < LS_LoadFinished) {
                    pLoadData = ploadData;
                    pLoadData->ResourceLock.DoLock();
                }
            }

            ~ResourceLocker() {
                if (pLoadData)
                    pLoadData->ResourceLock.Unlock();
            }

            const Scaleform::GFx::MovieDataDef::LoadTaskData * pLoadData;
        };
        virtual void AddFrameName(const Scaleform::String &, Scaleform::GFx::LogState *);
        virtual void SetLoadingPlaylistFrame(const Scaleform::GFx::TimelineDef::Frame &, Scaleform::GFx::LogState *);
        virtual void SetLoadingInitActionFrame(const Scaleform::GFx::TimelineDef::Frame &, Scaleform::GFx::LogState *);
        LoadTaskData(Scaleform::GFx::MovieDataDef *, const char *, Scaleform::MemoryHeap *);
        virtual ~LoadTaskData();
        void OnMovieDataDefRelease();
        void InitEmptyMovieDef();
        bool InitImageFileMovieDef(unsigned int, Scaleform::GFx::ImageResource *, Scaleform::GFx::ImageCreator *, Scaleform::Log *, bool);
        Scaleform::MemoryHeap * GetHeap() const { return pHeap; }
        Scaleform::MemoryHeap * GetImageHeap();
        Scaleform::GFx::PathAllocator * GetPathAllocator() { return pPathAllocator; }
        const char * GetFileURL() const { return FileURL.ToCStr(); }
        unsigned int GetTotalFrames() const { return Header.FrameCount; }
        unsigned int GetVersion() const { return Header.Version; }
        const Scaleform::GFx::ExporterInfo * GetExporterInfo() const { return Header.mExporterInfo.GetExporterInfo(); }
        Scaleform::GFx::LoadUpdateSync * GetFrameUpdateSync() const { return pFrameUpdate; }
        void BeginSWFLoading(const Scaleform::GFx::MovieHeaderData &);
        void Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::MovieBindProcess *);
        bool FinishLoadingFrame(Scaleform::GFx::LoadProcess *, bool);
        void UpdateLoadState(unsigned int, Scaleform::GFx::MovieDataDef::MovieLoadState);
        void NotifyFrameUpdated();
        void WaitForLoadFinish();
        void WaitForFrame(unsigned int);
        unsigned int GetMetadata(char * pbuff, unsigned int buffSize) const {
            if (!pbuff)
                return MetadataSize;
            const unsigned size = buffSize < MetadataSize ? buffSize : MetadataSize;
            if (pMetadata)
                memcpy(pbuff, pMetadata, size);
            return size;
        }

        void SetMetadata(unsigned char *, unsigned int);
        void SetFileAttributesA(unsigned int fileAttributes) { FileAttributes = fileAttributes; }
        unsigned int GetFileAttributesA() const { return FileAttributes; }
        void * AllocTagMemory(unsigned __int64 bytes) { return TagMemAllocator.Alloc(bytes); }
        Scaleform::GFx::ResourceId GetNextGradientId();
        Scaleform::GFx::ResourceHandle AddNewResourceHandle(Scaleform::GFx::ResourceId);
        void AddResource(Scaleform::GFx::ResourceId, Scaleform::GFx::Resource *);
        void AddCharacter(Scaleform::GFx::ResourceId rid, Scaleform::GFx::CharacterDef * pdef) {
            pdef->SetId(rid);
            AddResource(rid, pdef);
        }

        void ExportResource(const Scaleform::String &, Scaleform::GFx::ResourceId, const Scaleform::GFx::ResourceHandle &);
        bool GetResourceHandle(Scaleform::GFx::ResourceHandle *, Scaleform::GFx::ResourceId) const;
        Scaleform::Render::Font * GetFontData(Scaleform::GFx::ResourceId);
        Scaleform::GFx::FrameBindData * GetFirstFrameBindData() const { return BindData.pFrameData.Value; }
        Scaleform::GFx::FontDataUseNode * GetFirstFont() const { return BindData.pFonts.Value; }
        Scaleform::GFx::ImportData * GetFirstImport() const { return BindData.pImports.Value; }
        bool GetLabeledFrame(const char *, unsigned int *, bool) const;
        const Scaleform::String * GetFrameLabel(unsigned int, unsigned int *) const;
        Scaleform::Array<Scaleform::String, 2, Scaleform::ArrayDefaultPolicy> * GetFrameLabels(unsigned int, Scaleform::Array<Scaleform::String, 2, Scaleform::ArrayDefaultPolicy> *) const;
        void AddScene(const Scaleform::String &, unsigned int);
        bool HasScenes() const { return Scenes.GetPtr() != NULL; }
        Scaleform::GFx::MovieDataDef::SceneInfo * GetScene(unsigned __int64);
        const Scaleform::GFx::MovieDataDef::SceneInfo * GetScene(unsigned __int64) const;
        Scaleform::GFx::MovieDataDef::SceneInfo * GetScenes(unsigned __int64 *);
        const Scaleform::GFx::MovieDataDef::SceneInfo * GetScenes(unsigned __int64 *) const;
        const Scaleform::GFx::TimelineDef::Frame GetPlaylist(int) const;
        bool GetInitActions(Scaleform::GFx::TimelineDef::Frame *, int) const;
        unsigned int GetInitActionListSize() const;
        bool HasInitActions() const { return InitActionsCnt > 0; }
        Scaleform::GFx::SoundStreamDef * GetSoundStream() const;
        void SetSoundStream(Scaleform::GFx::SoundStreamDef *);
        void SetSwdHandle(unsigned long);
        unsigned long GetSwdHandle() const;
        void SetExtMovieDef(Scaleform::GFx::MovieDef *);
    private:
        Scaleform::MemoryHeap * pHeap;
        Scaleform::Ptr<Scaleform::MemoryHeap> pImageHeap;
        Scaleform::StringLH FileURL;
        Scaleform::GFx::MovieHeaderData Header;
        unsigned int FileAttributes;
        unsigned char * pMetadata;
        unsigned int MetadataSize;
        Scaleform::GFx::MovieDataDef::MovieLoadState LoadState;
        unsigned int LoadingFrame;
        volatile bool LoadingCanceled;
        unsigned int TagCount;
        Scaleform::Ptr<Scaleform::GFx::LoadUpdateSync> pFrameUpdate;
        Scaleform::GFx::MovieDataDef::DefBindingData BindData;
        unsigned int ResIndexCounter;
        mutable Scaleform::Lock ResourceLock;
        Scaleform::Ptr<Scaleform::GFx::MovieDef> pExtMovieDef;
        Scaleform::HashUncachedLH<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourceHandle, Scaleform::GFx::ResourceId::HashOp, 2> Resources;
        Scaleform::StringHashLH<Scaleform::GFx::ResourceHandle, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > Exports;
        Scaleform::HashLH<Scaleform::GFx::ResourceId, Scaleform::StringLH, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>, 2, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::StringLH, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::StringLH, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::StringLH, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::NodeHashF> > InvExports;
        Scaleform::Lock PlaylistLock;
        Scaleform::ArrayLH<Scaleform::GFx::TimelineDef::Frame, 2, Scaleform::ArrayDefaultPolicy> Playlist;
        Scaleform::ArrayLH<Scaleform::GFx::TimelineDef::Frame, 2, Scaleform::ArrayDefaultPolicy> InitActionList;
        int InitActionsCnt;
        Scaleform::StringHashLH<unsigned int, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > NamedFrames;
        Scaleform::GFx::ResourceId GradientIdGenerator;
        unsigned long SwdHandle;
        Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo, 2, Scaleform::ArrayDefaultPolicy> > Scenes;
    };
    typedef Scaleform::HashUncachedLH<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourceHandle, Scaleform::GFx::ResourceId::HashOp, 2> ResourceHash;
    virtual unsigned int GetLoadingFrame() const { return pData->LoadingFrame; }
    virtual unsigned int GetSWFFlags() const { return pData->Header.SWFFlags; }
    MovieDataDef(const Scaleform::GFx::ResourceKey &, Scaleform::GFx::MovieDataDef::MovieDataType, const char *, Scaleform::MemoryHeap *, bool, unsigned __int64);
    virtual ~MovieDataDef();
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const { return Scaleform::GFx::CharacterDef::MovieData; }
    static Scaleform::GFx::MovieDataDef * Create(const Scaleform::GFx::ResourceKey & creationKey, Scaleform::GFx::MovieDataDef::MovieDataType type, const char * purl, Scaleform::MemoryHeap * pheap, bool fullyLoaded, unsigned __int64 memoryArena) {
        return SF_HEAP_NEW(pheap ? pheap : Memory::GetGlobalHeap()) MovieDataDef(creationKey, type, purl, pheap, fullyLoaded, memoryArena);
    }

    Scaleform::MemoryHeap * GetHeap() const { return pData->GetHeap(); }
    Scaleform::MemoryHeap * GetImageHeap() { return pData->GetImageHeap(); }
    void InitEmptyMovieDef();
    bool InitImageFileMovieDef(unsigned int fileLength, Scaleform::GFx::ImageResource * pimageResource, Scaleform::GFx::ImageCreator * pimageCreator, Scaleform::Log * plog, bool bilinear) {
        return pData->InitImageFileMovieDef(fileLength, pimageResource, pimageCreator, plog, bilinear);
    }

    void WaitForLoadFinish(bool cancel) const {
        if (cancel && pData->LoadState <= LS_LoadingFrames)
            pData->LoadingCanceled = true;
        pData->WaitForLoadFinish();
    }

    void WaitForFrame(unsigned int frame) const { pData->WaitForFrame(frame); }
    float GetFrameRate() const { return pData->Header.FPS; }
    const Scaleform::Render::Rect<float> & GetFrameRectInTwips() const { return pData->Header.FrameRect; }
    Scaleform::Render::Rect<float> GetFrameRect() const { return Render::TwipsToPixels(pData->Header.FrameRect); }
    float GetWidth() const { return ceilf(Render::TwipsToPixels(pData->Header.FrameRect.Width())); }
    float GetHeight() const { return ceilf(Render::TwipsToPixels(pData->Header.FrameRect.Height())); }
    virtual unsigned int GetVersion() const { return pData->Header.Version; }
    Scaleform::GFx::MovieDataDef::MovieLoadState GetLoadState() const { return pData->LoadState; }
    unsigned long GetFileBytes() const { return pData->Header.FileLength; }
    unsigned int GetTagCount() const { return pData->TagCount; }
    const char * GetFileURL() const { return pData->GetFileURL(); }
    virtual unsigned int GetFrameCount() const { return pData->Header.FrameCount; }
    const Scaleform::GFx::ExporterInfo * GetExporterInfo() const { return pData->GetExporterInfo(); }
    void GetMovieInfo(Scaleform::GFx::MovieInfo * pinfo) const { pData->Header.GetMovieInfo(pinfo); }
    int GetASVersion() const { return (pData->FileAttributes & 8) ? 3 : 2; }
    Scaleform::Ptr<Scaleform::GFx::ASSupport> GetASSupport() const;
    unsigned int GetFileAttributesA() const { return pData->FileAttributes; }
    unsigned int GetMetadata(char * pbuff, unsigned int buffSize) const { return pData->GetMetadata(pbuff, buffSize); }
    virtual bool GetLabeledFrame(const char * label, unsigned int * frameNumber, bool translateNumbers) const {
        return pData->GetLabeledFrame(label, frameNumber, translateNumbers);
    }

    virtual const Scaleform::String * GetFrameLabel(unsigned int frameNumber, unsigned int * pframeLabelNumber) const {
        return pData->GetFrameLabel(frameNumber, pframeLabelNumber);
    }

    virtual Scaleform::Array<Scaleform::String, 2, Scaleform::ArrayDefaultPolicy> * GetFrameLabels(unsigned int frameNumber, Scaleform::Array<Scaleform::String, 2, Scaleform::ArrayDefaultPolicy> * pdestArr) const {
        return pData->GetFrameLabels(frameNumber, pdestArr);
    }

    const Scaleform::GFx::MovieDataDef::SceneInfo * GetScenes(unsigned __int64 * pcount) const { return pData->GetScenes(pcount); }
    bool GetResourceHandle(Scaleform::GFx::ResourceHandle * phandle, Scaleform::GFx::ResourceId rid) const {
        return pData->GetResourceHandle(phandle, rid);
    }

    Scaleform::GFx::FontDataUseNode * GetFirstFont() const { return pData->BindData.pFonts; }
    Scaleform::GFx::ImportData * GetFirstImport() const { return pData->BindData.pImports; }
    static bool TranslateFrameString(const Scaleform::StringHashLH<unsigned int, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > &, const char *, unsigned int *, bool);
    static const Scaleform::String * TranslateNumberToFrameString(const Scaleform::StringHashLH<unsigned int, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > &, unsigned int, unsigned int *);
    virtual const Scaleform::GFx::TimelineDef::Frame GetPlaylist(int frame) const { return pData->GetPlaylist(frame); }
    unsigned int GetInitActionListSize() const { return pData->GetInitActionListSize(); }
    bool HasInitActions() const { return pData->InitActionsCnt > 0; }
    virtual bool GetInitActions(Scaleform::GFx::TimelineDef::Frame * pframe, int frame) const {
        return pData->GetInitActions(pframe, frame);
    }

    static Scaleform::GFx::ResourceKey CreateMovieFileKey(const char *, __int64, Scaleform::GFx::FileOpener *, Scaleform::GFx::ImageCreator *);
    virtual Scaleform::GFx::ResourceKey GetKey() { return mResourceKey; }
    virtual unsigned int GetResourceTypeCode() const { return 0x8000; }
    virtual Scaleform::GFx::ResourceReport * GetResourceReport() { return this; }
    virtual Scaleform::String GetResourceName() const;
    virtual Scaleform::MemoryHeap * GetResourceHeap() const { return GetHeap(); }
    virtual void GetStats(Scaleform::StatBag *, bool) { }
    Scaleform::GFx::ResourceKey mResourceKey;
    Scaleform::GFx::MovieDataDef::MovieDataType MovieType;
    Scaleform::Ptr<Scaleform::GFx::MovieDataDef::LoadTaskData> pData;
};

class MovieDefBindStates : public Scaleform::RefCountBase<Scaleform::GFx::MovieDefBindStates, 2> {
public:
    MovieDefBindStates(Scaleform::GFx::MovieDefBindStates * pother) {
        pFileOpener = pother->pFileOpener;
        pURLBulider = pother->pURLBulider;
        pImageCreator = pother->pImageCreator;
        pImportVisitor = pother->pImportVisitor;
        pFontPackParams = pother->pFontPackParams;
        pFontCompactorParams = pother->pFontCompactorParams;
        pImagePackParams = pother->pImagePackParams;
    }

    MovieDefBindStates(Scaleform::GFx::StateBag * psharedState) {
        static const State::StateType stateQuery[7] = {
            State::State_FileOpener, State::State_URLBuilder, State::State_ImageCreator, State::State_ImportVisitor,
            State::State_FontPackParams, State::State_FontCompactorParams, State::State_ImagePackerParams
        }
        ;State *pstates[7] = { 0, 0, 0, 0, 0, 0, 0 };
        psharedState->GetStatesAddRef(pstates, stateQuery, 7);
        pFileOpener = *(FileOpener *)pstates[0];
        pURLBulider = *(URLBuilder *)pstates[1];
        pImageCreator = *(ImageCreator *)pstates[2];
        pImportVisitor = *(ImportVisitor *)pstates[3];
        pFontPackParams = *(FontPackParams *)pstates[4];
        pFontCompactorParams = *(FontCompactorParams *)pstates[5];
        pImagePackParams = *(ImagePackParamsBase *)pstates[6];
    }

    unsigned __int64 GetHashCode() const;
    bool operator==(Scaleform::GFx::MovieDefBindStates &) const;
    bool operator!=(Scaleform::GFx::MovieDefBindStates &) const;
    Scaleform::Ptr<Scaleform::GFx::FileOpener> pFileOpener;
    Scaleform::Ptr<Scaleform::GFx::URLBuilder> pURLBulider;
    Scaleform::Ptr<Scaleform::GFx::ImageCreator> pImageCreator;
    Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    Scaleform::Ptr<Scaleform::GFx::ImportVisitor> pImportVisitor;
    Scaleform::Ptr<Scaleform::GFx::FontPackParams> pFontPackParams;
    Scaleform::Ptr<Scaleform::GFx::FontCompactorParams> pFontCompactorParams;
    Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase> pImagePackParams;
};

class LoadStates : public Scaleform::RefCountBase<Scaleform::GFx::LoadStates, 2> {
public:
    LoadStates(Scaleform::GFx::LoaderImpl *, Scaleform::GFx::StateBag *, Scaleform::GFx::MovieDefBindStates *);
    LoadStates();
    virtual ~LoadStates();
    Scaleform::GFx::LoadStates * CloneForImport() const;
    Scaleform::GFx::ResourceWeakLib * GetLib() const { return pWeakResourceLib; }
    Scaleform::GFx::MovieDefBindStates * GetBindStates() const { return pBindStates; }
    Scaleform::GFx::LogState * GetLogState() const { return pLog; }
    Scaleform::Log * GetLog() const { return pLog ? pLog->GetLog() : 0; }
    Scaleform::GFx::TaskManager * GetTaskManager() const;
    Scaleform::GFx::ProgressHandler * GetProgressHandler() const { return pProgressHandler; }
    Scaleform::GFx::ImageFileHandlerRegistry * GetImageFileHandlerRegistry() const { return pImageFileHandlerRegistry; }
    Scaleform::GFx::ZlibSupportBase * GetZlibSupport() const { return pZlibSupport; }
    Scaleform::GFx::FontCompactorParams * GetFontCompactorParams() const { return pBindStates->pFontCompactorParams; }
    Scaleform::GFx::FileOpener * GetFileOpener() const { return pBindStates->pFileOpener; }
    Scaleform::GFx::FontPackParams * GetFontPackParams() const { return pBindStates->pFontPackParams; }
    void SetRelativePathForDataDef(Scaleform::GFx::MovieDataDef *);
    const Scaleform::String & GetRelativePath() const { return RelativePath; }
    Scaleform::GFx::ImageCreator * GetLoadTimeImageCreator(unsigned int) const;
    Scaleform::GFx::ImageCreator * GetImageCreator() const;
    Scaleform::File * OpenFile(const char *, unsigned int);
    void BuildURL(Scaleform::String *, const Scaleform::GFx::URLBuilder::LocationInfo &) const;
    bool SubmitBackgroundTask(Scaleform::GFx::LoaderTask *);
    bool IsThreadedLoading() const { return ThreadedLoading || pTaskManager; }
    Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates> pBindStates;
    Scaleform::Ptr<Scaleform::GFx::LogState> pLog;
    Scaleform::Ptr<Scaleform::GFx::ParseControl> pParseControl;
    Scaleform::Ptr<Scaleform::GFx::ProgressHandler> pProgressHandler;
    Scaleform::Ptr<Scaleform::GFx::TaskManager> pTaskManager;
    Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> pZlibSupport;
    Scaleform::Ptr<Scaleform::GFx::ASSupport> pAS2Support;
    Scaleform::Ptr<Scaleform::GFx::ASSupport> pAS3Support;
    Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> pWeakResourceLib;
    Scaleform::Ptr<Scaleform::GFx::LoaderImpl> pLoaderImpl;
    Scaleform::String RelativePath;
    bool ThreadedLoading;
    Scaleform::Array<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2, Scaleform::ArrayDefaultPolicy> SubstituteFontMovieDefs;
};

struct CharacterCreateInfo {
    CharacterCreateInfo(Scaleform::GFx::CharacterDef * pdef, Scaleform::GFx::MovieDefImpl * pbindDefImpl) : pCharDef(pdef), pBindDefImpl(pbindDefImpl), pResource(0) {
    }

    CharacterCreateInfo() : pCharDef(0), pBindDefImpl(0), pResource(0) { }
    Scaleform::GFx::CharacterDef * pCharDef;
    Scaleform::GFx::MovieDefImpl * pBindDefImpl;
    Scaleform::GFx::Resource * pResource;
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
        friend class Scaleform::GFx::MovieDefImpl;

    public:
        BindTaskData(Scaleform::MemoryHeap *, Scaleform::GFx::MovieDataDef *, Scaleform::GFx::MovieDefImpl *, unsigned int, bool);
        virtual ~BindTaskData();
        Scaleform::MemoryHeap * GetBindDataHeap() const { return pHeap; }
        void OnMovieDefRelease();
        Scaleform::GFx::MovieDataDef * GetDataDef() const { return pDataDef; }
        Scaleform::GFx::MovieDefImpl * GetMovieDefImplAddRef();
        void SetBindState(unsigned int);
        unsigned int GetBindState() const { return BindState; }
        Scaleform::GFx::MovieDefImpl::BindStateType GetBindStateType() const { return static_cast<BindStateType>(BindState & BS_StateMask); }
        unsigned int GetBindStateFlags() const { return BindState & 0xFFFFFFF0; }
        Scaleform::GFx::LoadUpdateSync * GetBindUpdateSync() const { return pBindUpdate; }
        void ReleaseBindUpdateSync();
        bool WaitForBindStateFlags(unsigned int);
        unsigned int GetLoadingFrame() const { return BindingFrame; }
        unsigned long GetBytesLoaded() const { return BytesLoaded; }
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
        Scaleform::MemoryHeap * pHeap;
        Scaleform::Ptr<Scaleform::GFx::MovieDataDef> pDataDef;
        Scaleform::GFx::MovieDefImpl * pDefImpl_Unsafe;
        unsigned int LoadFlags;
        Scaleform::GFx::ResourceBinding ResourceBinding;
        Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264, Scaleform::ArrayDefaultPolicy> ImportSourceMovies;
        Scaleform::Lock ImportSourceLock;
        Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264, Scaleform::ArrayDefaultPolicy> ResourceImports;
        Scaleform::HashLH<Scaleform::Render::ShapeMeshProvider *, Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>, Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>, 2, Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *, Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>, Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *, Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>, Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >, Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *, Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>, Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >::NodeHashF> > BoundShapeMeshProviders;
        volatile unsigned int BindState;
        Scaleform::Ptr<Scaleform::GFx::LoadUpdateSync> pBindUpdate;
        volatile unsigned int BindingFrame;
        volatile unsigned long BytesLoaded;
        volatile bool BindingCanceled;

        friend class Scaleform::GFx::MovieBindProcess;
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
        Scaleform::GFx::MovieDefImpl::SearchInfo::SearchStatus Status;
        Scaleform::HashSet<Scaleform::String, Scaleform::String::NoCaseHashFunctor, Scaleform::String::NoCaseHashFunctor, Scaleform::AllocatorGH<Scaleform::String, 2>, Scaleform::HashsetCachedEntry<Scaleform::String, Scaleform::String::NoCaseHashFunctor> > ImportSearchUrls;
        Scaleform::String ImportFoundUrl;
    };
    virtual Scaleform::GFx::FontResource * GetFontResource(const char *, unsigned int, Scaleform::GFx::MovieDefImpl::SearchInfo *);
    MovieDefImpl(Scaleform::GFx::MovieDataDef *, Scaleform::GFx::MovieDefBindStates *, Scaleform::GFx::LoaderImpl *, unsigned int, Scaleform::GFx::StateBagImpl *, Scaleform::MemoryHeap *, bool, unsigned __int64);
    virtual ~MovieDefImpl();
    virtual Scaleform::GFx::MemoryContext * CreateMemoryContext(const char *, const Scaleform::GFx::MemoryParams &, bool);
    virtual Scaleform::GFx::Movie * CreateInstance(Scaleform::GFx::MemoryContext *, bool, Scaleform::GFx::ActionControl *, Scaleform::Render::ThreadCommandQueue *);
    virtual Scaleform::GFx::Movie * CreateInstance(const Scaleform::GFx::MemoryParams &, bool, Scaleform::GFx::ActionControl *, Scaleform::Render::ThreadCommandQueue *);
    virtual Scaleform::MemoryHeap * GetLoadDataHeap() const { return GetDataDef()->GetHeap(); }
    virtual Scaleform::MemoryHeap * GetBindDataHeap() const { return pBindData->pHeap; }
    virtual Scaleform::MemoryHeap * GetImageHeap() const { return GetDataDef()->GetImageHeap(); }
    virtual Scaleform::GFx::Resource * GetMovieDataResource() const { return GetDataDef(); }
    static Scaleform::GFx::ResourceKey CreateMovieKey(Scaleform::GFx::MovieDataDef *, Scaleform::GFx::MovieDefBindStates *);
    Scaleform::GFx::MovieDataDef * GetDataDef() const { return pBindData->pDataDef; }
    virtual unsigned int GetFrameCount() const { return GetDataDef()->GetFrameCount(); }
    virtual float GetFrameRate() const { return GetDataDef()->GetFrameRate(); }
    virtual Scaleform::Render::Rect<float> GetFrameRect() const { return GetDataDef()->GetFrameRect(); }
    virtual float GetWidth() const { return GetDataDef()->GetWidth(); }
    virtual float GetHeight() const { return GetDataDef()->GetHeight(); }
    virtual unsigned int GetVersion() const { return GetDataDef()->GetVersion(); }
    virtual unsigned int GetSWFFlags() const { return GetDataDef()->GetSWFFlags(); }
    virtual const char * GetFileURL() const { return GetDataDef()->GetFileURL(); }
    unsigned long GetFileBytes() const { return GetDataDef()->GetFileBytes(); }
    virtual unsigned int GetLoadingFrame() const { return pBindData->BindingFrame; }
    unsigned long GetBytesLoaded() const { return pBindData->BytesLoaded; }
    Scaleform::GFx::MovieDataDef::MovieLoadState GetLoadState() const { return GetDataDef()->GetLoadState(); }
    unsigned int GetTagCount() const { return GetDataDef()->GetTagCount(); }
    unsigned int GetLoadFlags() const { return pBindData->LoadFlags; }
    virtual void WaitForLoadFinish(bool cancel) const {
        GetDataDef()->WaitForLoadFinish(cancel);
        pBindData->pBindUpdate->WaitForLoadFinished();
    }

    virtual void WaitForFrame(unsigned int frame) const { GetDataDef()->WaitForFrame(frame); }
    virtual const Scaleform::GFx::ExporterInfo * GetExporterInfo() const { return GetDataDef()->GetExporterInfo(); }
    Scaleform::Render::Rect<float> GetFrameRectInTwips() const { return GetDataDef()->GetFrameRectInTwips(); }
    Scaleform::GFx::ResourceWeakLib * GetWeakLib() const { return pLoaderImpl->GetWeakLib(); }
    virtual Scaleform::GFx::StateBag * GetStateBagImpl() const { return pStateBag.GetPtr(); }
    virtual unsigned int GetMetadata(char * pbuff, unsigned int buffSize) const { return GetDataDef()->GetMetadata(pbuff, buffSize); }
    virtual unsigned int GetFileAttributesA() const { return GetDataDef()->GetFileAttributesA(); }
    void LogError(const char *, ...);
    bool WaitForBindStateFlags(unsigned int flags) { return pBindData->WaitForBindStateFlags(flags); }
    Scaleform::GFx::CharacterCreateInfo GetCharacterCreateInfo(Scaleform::GFx::ResourceId);
    Scaleform::GFx::ResourceBinding & GetResourceBinding() { return pBindData->ResourceBinding; }
    const Scaleform::GFx::ResourceBinding & GetResourceBinding() const { return pBindData->ResourceBinding; }
    virtual void VisitImportedMovies(Scaleform::GFx::MovieDef::ImportVisitor *);
    virtual void VisitResources(Scaleform::GFx::MovieDef::ResourceVisitor *, unsigned int);
    virtual Scaleform::GFx::Resource * GetResource(const char *) const;
    bool GetExportedResource(Scaleform::GFx::ResourceBindData *, const Scaleform::String &, Scaleform::GFx::MovieDefImpl *);
    const Scaleform::String * GetNameOfExportedResource(Scaleform::GFx::ResourceId) const;
    Scaleform::GFx::ResourceId GetExportedResourceIdByName(const Scaleform::String &) const;
    Scaleform::Ptr<Scaleform::GFx::ASSupport> GetASSupport() const;
    bool DoesDirectlyImport(const Scaleform::GFx::MovieDefImpl *);
    virtual Scaleform::GFx::ResourceKey GetKey() { return CreateMovieKey(GetDataDef(), pBindStates); }
    virtual unsigned int GetResourceTypeCode() const { return 768; }
    Scaleform::Ptr<Scaleform::GFx::StateBagImpl> pStateBag;
    Scaleform::Ptr<Scaleform::GFx::LoaderImpl> pLoaderImpl;
    Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates> pBindStates;
    Scaleform::Ptr<Scaleform::GFx::MovieDefImpl::BindTaskData> pBindData;
};

class MovieBindProcess : public Scaleform::GFx::LoaderTask {
public:
    MovieBindProcess(Scaleform::GFx::LoadStates *, Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::LoaderImpl::LoadStackItem *);
    virtual ~MovieBindProcess();
    Scaleform::GFx::MovieDefImpl::BindStateType BindNextFrame();
    void SetBindState(unsigned int newState) {
        if (pBindData)
            pBindData->SetBindState(newState);
    }

    unsigned int GetBindState() const { return pBindData->GetBindState(); }
    Scaleform::GFx::MovieDefImpl::BindStateType GetBindStateType() const { return pBindData->GetBindStateType(); }
    unsigned int GetBindStateFlags() const { return pBindData->GetBindStateFlags(); }
    Scaleform::GFx::FrameBindData * GetNextFrameBindData() {
        if (pFrameBindData)
            return pFrameBindData->pNextFrame;
        return pDataDef->pData->GetFirstFrameBindData();
    }

    void FinishBinding();
    void SetTempBindData(Scaleform::GFx::TempBindData *);
    Scaleform::GFx::TempBindData * GetTempBindData() const { return pTempBindData; }
    virtual void Execute() {
        while (BindNextFrame() == MovieDefImpl::BS_InProgress)
            ;
    }

    virtual void OnAbandon(bool started) {
        if (pBindData) {
            if (started)
                pBindData->BindingCanceled = true;
            else
                pBindData->SetBindState(MovieDefImpl::BS_Canceled);
        }
    }

private:
    Scaleform::GFx::FrameBindData * pFrameBindData;
    Scaleform::GFx::ResourceId GlyphTextureIdGen;
    Scaleform::Ptr<Scaleform::GFx::ImagePacker> pImagePacker;
    Scaleform::Ptr<Scaleform::GFx::MovieDefImpl::BindTaskData> pBindData;
    Scaleform::GFx::MovieDataDef * pDataDef;
    bool Stripped;
    Scaleform::GFx::LoaderImpl::LoadStackItem * pLoadStack;
    Scaleform::GFx::TempBindData * pTempBindData;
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
        int Depth;
        Scaleform::GFx::ResourceId Id;
    };
    virtual ~ExecuteTag() { }
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *) { }
    virtual void ExecuteWithPriority(Scaleform::GFx::DisplayObjContainer * pdisplayObjContainer, Scaleform::GFx::ActionPriority::Priority prio) {
        Execute(pdisplayObjContainer);
    }

    virtual bool IsRemoveTag() const { return false; }
    virtual bool IsActionTag() const { return false; }
    virtual bool IsInitImportActionsTag() const { return false; }
    virtual void AddToTimelineSnapshot(Scaleform::GFx::TimelineSnapshot *, unsigned int) { }
    virtual void Trace(const char *) { }
    static void LoadData(Scaleform::GFx::Stream * pin, unsigned char * pdata, unsigned __int64 size, unsigned __int64 offset) {
        pin->ReadToBuffer(pdata + offset, static_cast<unsigned>(size));
    }
};

class GFxPlaceObjectBase : public Scaleform::GFx::ExecuteTag {
public:
    enum PlaceActionType {
        Place_Add,
        Place_Move,
        Place_Replace,
    };
    struct UnpackedData {
        Scaleform::GFx::CharPosInfo Pos;
        Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> * pEventHandlers;
        const char * Name;
        Scaleform::GFx::GFxPlaceObjectBase::PlaceActionType PlaceType;
    };
    typedef Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> EventArrayType;
    virtual void Unpack(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &) = 0;
    virtual Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> * UnpackEventHandlers() { return 0; }
    virtual Scaleform::GFx::CharPosInfoFlags GetFlags() const = 0;
    virtual void Trace(const char *) = 0;
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *) = 0;
};

class GFxPlaceObjectUnpacked : public Scaleform::GFx::GFxPlaceObjectBase {
public:
    GFxPlaceObjectUnpacked() { }
private:
    GFxPlaceObjectUnpacked(const Scaleform::GFx::GFxPlaceObjectUnpacked &);
    Scaleform::GFx::GFxPlaceObjectUnpacked & operator=(const Scaleform::GFx::GFxPlaceObjectUnpacked &);
public:
    virtual ~GFxPlaceObjectUnpacked() { }
    virtual void Unpack(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData & data) {
        data.Name = 0;
        data.pEventHandlers = 0;
        data.PlaceType = GFxPlaceObjectBase::Place_Add;
        data.Pos = Pos;
    }

    virtual Scaleform::GFx::CharPosInfoFlags GetFlags() const { return Pos.Flags; }
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    virtual void AddToTimelineSnapshot(Scaleform::GFx::TimelineSnapshot *, unsigned int);
    virtual void Trace(const char *);
    void InitializeToAdd(const Scaleform::GFx::CharPosInfo & pos) { Pos = pos; }
    Scaleform::GFx::CharPosInfo Pos;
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
    bool HasCxForm;
    unsigned char pData[1];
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
    virtual void ProcessEventHandlers(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &, Scaleform::GFx::StreamContext &, const unsigned char *, unsigned char) {
    }
public:
    PlaceObject2Tag() { }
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
    virtual void Unpack(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData & unpackedData) { UnpackBase(unpackedData, 6); }
    virtual Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> * UnpackEventHandlers();
    virtual Scaleform::GFx::CharPosInfoFlags GetFlags() const;
    virtual void Execute(Scaleform::GFx::DisplayObjContainer * pdisplayObjContainer) { ExecuteBase(pdisplayObjContainer, 6); }
    virtual void AddToTimelineSnapshot(Scaleform::GFx::TimelineSnapshot *, unsigned int);
    virtual void Trace(const char * pstr) { TraceBase(pstr, 6); }
protected:
    unsigned short GetDepth() const;
    Scaleform::GFx::GFxPlaceObjectBase::PlaceActionType GetPlaceType() const;
    void ExecuteBase(Scaleform::GFx::DisplayObjContainer *, unsigned char);
    void AddToTimelineSnapshotBase(Scaleform::GFx::TimelineSnapshot *, unsigned int, unsigned char);
    void TraceBase(const char *, unsigned char);
    void UnpackBase(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &, unsigned char);
public:
    unsigned char pData[1];
};

class PlaceObject2Taga : public Scaleform::GFx::PlaceObject2Tag {
public:
    PlaceObject2Taga() { }
private:
    PlaceObject2Taga(const Scaleform::GFx::PlaceObject2Taga &);
    Scaleform::GFx::PlaceObject2Taga & operator=(const Scaleform::GFx::PlaceObject2Taga &);
public:
    virtual void Unpack(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData & unpackedData) { UnpackBase(unpackedData, 3); }
    virtual void Execute(Scaleform::GFx::DisplayObjContainer * pdisplayObjContainer) { ExecuteBase(pdisplayObjContainer, 3); }
    virtual void Trace(const char * pstr) { TraceBase(pstr, 3); }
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
    virtual void ProcessEventHandlers(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &, Scaleform::GFx::StreamContext &, const unsigned char *) {
    }
public:
    PlaceObject3Tag() { }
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
    unsigned char pData[1];
};

class RemoveObject2Tag : public Scaleform::GFx::ExecuteTag {
public:
    virtual void Read(Scaleform::GFx::LoadProcess *);
protected:
    virtual void CheckEventHandlers(void **, Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> *) { }
public:
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    virtual bool IsRemoveTag() const { return true; }
protected:
    void AddToTimelineSnapshot(unsigned short, Scaleform::GFx::TimelineSnapshot *);
public:
    virtual void AddToTimelineSnapshot(Scaleform::GFx::TimelineSnapshot *, unsigned int);
    virtual void Trace(const char *);
    unsigned short Depth;
};

class RemoveObjectTag : public Scaleform::GFx::RemoveObject2Tag {
public:
    virtual void Read(Scaleform::GFx::LoadProcess *);
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    virtual void Trace(const char *);
    unsigned short Id;
};

class SetBackgroundColorTag : public Scaleform::GFx::ExecuteTag {
public:
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    void ExecuteState(Scaleform::GFx::DisplayObjContainer *);
    void Read(Scaleform::GFx::LoadProcess *);
    Scaleform::Render::Color Color;
};

class GFxInitImportActions : public Scaleform::GFx::ExecuteTag {
public:
    GFxInitImportActions() : ImportIndex(0) { }
    void SetImportIndex(unsigned int importIndex) { ImportIndex = importIndex; }
    virtual void Execute(Scaleform::GFx::DisplayObjContainer *);
    void ExecuteInContext(Scaleform::GFx::DisplayObjContainer *, Scaleform::GFx::MovieDefImpl *, bool);
    virtual bool IsInitImportActionsTag() const { return true; }
private:
    unsigned int ImportIndex;
};

}  // namespace GFx

}  // namespace Scaleform
