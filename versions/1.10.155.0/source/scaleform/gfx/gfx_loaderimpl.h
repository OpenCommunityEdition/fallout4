#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/gfx/gfx_tags.h"
#include "scaleform/gfx/gfx_taskmanager.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_stringhash.h"
#include "scaleform/render/imagefiles/render_imagefile.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class File; class Log; class MemoryHeap; struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedEntry; template <class T, class U> class HashsetCachedNodeEntry; template <class T, int U, class V> class ArrayPOD; template <class T, int U> struct AllocatorGH; }
namespace Scaleform { namespace GFx { class ExporterInfoImpl; class LoadProcess; class LoadStates; class LoaderImpl; class LoaderTask; class LogState; class MovieBindProcess; class MovieDataDef; class MovieDef; class MovieDefImpl; class ParseControl; class ResourceLib; class ResourceWeakLib; class StateBagImpl; class Stream; class ZlibSupportBase; struct LoadProcessNode; struct MovieInfo; struct TagInfo; }}
namespace Scaleform { namespace Render { class ImageSource; }}

namespace Scaleform {

namespace GFx {

// The functions that load the tags of a file: those of SWF, and those of GFx, whose numbers begin with 1000.
extern void (*SWF_TagLoaderTable[92])(LoadProcess *, const TagInfo &);
extern void (*GFx_GFX_TagLoaderTable[10])(LoadProcess *, const TagInfo &);

class ExporterInfoImpl {
public:
    ExporterInfoImpl(const Scaleform::GFx::ExporterInfoImpl &);
    ExporterInfoImpl() {
        SI.Format = Scaleform::GFx::FileTypeConstants::File_Unopened;
        SI.pSWFName = 0;
        SI.pPrefix = 0;
        SI.ExportFlags = 0;
        SI.Version = 0;
    }
    const Scaleform::GFx::ExporterInfoImpl & operator=(const Scaleform::GFx::ExporterInfoImpl & src) {
        SetData(src.SI.Version, src.SI.Format, src.SI.pSWFName, src.SI.pPrefix, src.SI.ExportFlags, NULL);
        return *this;
    }

    void SetData(unsigned short, Scaleform::GFx::FileTypeConstants::FileFormatType, const char *, const char *, unsigned int, const Scaleform::Array<unsigned long, 2, Scaleform::ArrayDefaultPolicy> *);
    const Scaleform::GFx::ExporterInfo * GetExporterInfo() const { return SI.Format == FileTypeConstants::File_Unopened ? NULL : &SI; }
    void ReadExporterInfoTag(Scaleform::GFx::Stream *, Scaleform::GFx::TagType);
private:
    Scaleform::GFx::ExporterInfo SI;  // 0x0
    Scaleform::String Prefix;  // 0x20
    Scaleform::String SWFName;  // 0x28
public:
    Scaleform::Array<unsigned long, 2, Scaleform::ArrayDefaultPolicy> CodeOffsets;  // 0x30
};

struct MovieHeaderData {
    MovieHeaderData() : FileLength(0), Version(-1), FrameRect(0), FPS(1.0f), SWFFlags(0) { FrameCount = 1; }
    void GetMovieInfo(Scaleform::GFx::MovieInfo * pinfo) const {
        pinfo->Version = Version;
        pinfo->Flags = SWFFlags;
        pinfo->FPS = FPS;
        pinfo->FrameCount = FrameCount;
        pinfo->Width = int(FrameRect.Width() / 20.0f + 0.5f);
        pinfo->Height = int(FrameRect.Height() / 20.0f + 0.5f);
        const ExporterInfo *pexporter = mExporterInfo.GetExporterInfo();
        if (pexporter) {
            pinfo->ExporterVersion = pexporter->Version;
            pinfo->ExporterFlags = pexporter->ExportFlags;
        }
        else {
            pinfo->ExporterVersion = 0;
            pinfo->ExporterFlags = 0;
        }
    }

    unsigned long FileLength;  // 0x0
    int Version;  // 0x4
    Scaleform::Render::Rect<float> FrameRect;  // 0x10
    float FPS;  // 0x20
    unsigned int FrameCount;  // 0x24
    unsigned int SWFFlags;  // 0x28
    Scaleform::GFx::ExporterInfoImpl mExporterInfo;  // 0x30
};

struct SWFProcessInfo {
    SWFProcessInfo(Scaleform::MemoryHeap * pheap) : Stream(NULL, pheap, NULL, NULL), FileAttributes(0) { }
    bool Initialize(Scaleform::File *, Scaleform::GFx::LogState *, Scaleform::GFx::ZlibSupportBase *, Scaleform::GFx::ParseControl *, bool);
    void ShutDown() { Stream.ShutDown(); }
    Scaleform::GFx::Stream Stream;  // 0x0
    unsigned long FileStartPos;  // 0x270
    unsigned long FileEndPos;  // 0x274
    unsigned long NextActionBlock;  // 0x278
    Scaleform::GFx::MovieHeaderData Header;  // 0x280
    unsigned short FileAttributes;  // 0x300
};

class StateBagImpl : public Scaleform::RefCountBase<Scaleform::GFx::StateBagImpl, 2>, public Scaleform::GFx::StateBag, public Scaleform::GFx::LogBase<Scaleform::GFx::StateBagImpl> {
public:
    struct StatePtr {
        StatePtr(const Scaleform::GFx::StateBagImpl::StatePtr & other) : pState(other.pState) { }
        StatePtr(const Scaleform::Ptr<Scaleform::GFx::State> &);
        StatePtr(Scaleform::GFx::State * pstate) : pState(pstate) { }
        StatePtr();
        bool operator==(const Scaleform::GFx::StateBagImpl::StatePtr & other) const {
            return pState->GetStateType() == other.pState->GetStateType();
        }

        bool operator==(Scaleform::GFx::State::StateType state) const { return pState->GetStateType() == state; }
        bool operator!=(const Scaleform::GFx::StateBagImpl::StatePtr &) const;
        bool operator!=(Scaleform::GFx::State::StateType) const;
        Scaleform::Ptr<Scaleform::GFx::State> pState;  // 0x0
    };
    struct StatePtrHashOp {
        unsigned __int64 operator()(Scaleform::GFx::State::StateType state) const { return static_cast<UPInt>(state); }
        unsigned __int64 operator()(const Scaleform::GFx::State *) const;
        unsigned __int64 operator()(const Scaleform::Ptr<Scaleform::GFx::State> &) const;
        unsigned __int64 operator()(const Scaleform::GFx::StateBagImpl::StatePtr & other) const {
            return static_cast<UPInt>(other.pState->GetStateType());
        }
    };
    typedef Scaleform::HashSet<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp> > StateHash;
    StateBagImpl(Scaleform::GFx::StateBagImpl * pdelegate) : StateLock(0) { pDelegate = pdelegate; }
    virtual ~StateBagImpl() { }
    void SetDelegate(Scaleform::GFx::StateBagImpl * pdelegate) { pDelegate = pdelegate; }
    Scaleform::GFx::StateBagImpl * GetDelegate() const { return pDelegate; }
    void CopyStatesFrom(Scaleform::GFx::StateBagImpl * pbag) {
        Lock::Locker lock(&StateLock);
        Lock::Locker bagLock(&pbag->StateLock);
        States = pbag->States;
    }

    virtual void SetState(Scaleform::GFx::State::StateType state, Scaleform::GFx::State * pstate) {
        Lock::Locker lock(&StateLock);
        if (pstate)
            States.Set(StatePtr(pstate));
        else
            States.RemoveAlt(state);
    }

    virtual Scaleform::GFx::State * GetStateAddRef(Scaleform::GFx::State::StateType state) const {
        {
            Lock::Locker lock(&StateLock);
            const StatePtr *pptr = States.GetAlt(state);
            if (pptr) {
                pptr->pState->AddRef();
                return pptr->pState;
            }
        }
        return pDelegate ? pDelegate->GetStateAddRef(state) : NULL;
    }

    virtual void GetStatesAddRef(Scaleform::GFx::State ** pstateList, const Scaleform::GFx::State::StateType * pstates, unsigned int count) const {
        bool missing = false;
        {
            Lock::Locker lock(&StateLock);
            for (unsigned i = 0; i < count; ++i) {
                if (pstateList[i])
                    continue;
                const StatePtr *pptr = States.GetAlt(pstates[i]);
                if (pptr) {
                    pptr->pState->AddRef();
                    pstateList[i] = pptr->pState;
                }
                else
                    missing = true;
            }
        }
        if (missing && pDelegate)
            pDelegate->GetStatesAddRef(pstateList, pstates, count);
    }

protected:
    Scaleform::Ptr<Scaleform::GFx::StateBagImpl> pDelegate;  // 0x20
    Scaleform::HashSet<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp> > States;  // 0x28
    mutable Scaleform::Lock StateLock;  // 0x30
};

class LoaderTask : public Scaleform::GFx::Task {
public:
    LoaderTask(Scaleform::GFx::LoadStates *, Scaleform::GFx::Task::TaskId);
    virtual ~LoaderTask();
protected:
    Scaleform::Ptr<Scaleform::GFx::LoadStates> pLoadStates;  // 0x18
};

struct LoadProcessNode : public Scaleform::ListNode<Scaleform::GFx::LoadProcessNode>, public Scaleform::NewOverrideBase<2> {
    LoadProcessNode(Scaleform::GFx::LoaderTask * ptask) : pTask(ptask) { }
    Scaleform::GFx::LoaderTask * pTask;  // 0x10
};

class LoaderImpl : public Scaleform::RefCountBase<Scaleform::GFx::LoaderImpl, 2>, public Scaleform::GFx::StateBag, public Scaleform::GFx::LogBase<Scaleform::GFx::LoaderImpl> {
public:
    struct LoadStackItem {
        LoadStackItem(Scaleform::GFx::MovieDefImpl * pdefImpl) : pDefImpl(pdefImpl), pNext(NULL) { }
        Scaleform::GFx::MovieDefImpl * pDefImpl;  // 0x0
        Scaleform::GFx::LoaderImpl::LoadStackItem * pNext;  // 0x8
    };
    class HttpFileCache : public Scaleform::RefCountBase<Scaleform::GFx::LoaderImpl::HttpFileCache, 2> {
    public:
        Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy> HttpFileBytes;  // 0x10
    };
    typedef void (*LoaderFunction)(Scaleform::GFx::LoadProcess *, const Scaleform::GFx::TagInfo &);
private:
    virtual Scaleform::GFx::StateBag * GetStateBagImpl() const { return pStateBag.GetPtr(); }
    static Scaleform::GFx::MovieDefImpl * CreateMovieDefImpl(Scaleform::GFx::LoadStates *, Scaleform::GFx::MovieDataDef *, unsigned int, Scaleform::GFx::MovieBindProcess **, bool, Scaleform::GFx::LoaderImpl::LoadStackItem *, unsigned __int64);
    LoaderImpl(const Scaleform::GFx::LoaderImpl &);
public:
    LoaderImpl(Scaleform::GFx::StateBag *, Scaleform::GFx::ResourceLib *, bool);
    LoaderImpl(Scaleform::GFx::LoaderImpl *);
    LoaderImpl(Scaleform::GFx::ResourceLib *, bool);
    virtual ~LoaderImpl();
    void SetWeakResourceLib(Scaleform::GFx::ResourceWeakLib * plib) { pWeakResourceLib = plib; }
    bool GetMovieInfo(const char *, Scaleform::GFx::MovieInfo *, bool, unsigned int);
    bool IsMovieLoaded(const char *, unsigned int);
    Scaleform::GFx::MovieDef * CreateMovie(const char *, unsigned int, unsigned __int64);
    static Scaleform::GFx::MovieDefImpl * CreateMovie_LoadState(Scaleform::GFx::LoadStates *, const Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> &, unsigned int, Scaleform::GFx::LoaderImpl::LoadStackItem *, unsigned __int64);
    static Scaleform::GFx::MovieDefImpl * CreateMovie_LoadState(Scaleform::GFx::LoadStates *, Scaleform::GFx::MovieDataDef *, unsigned int, unsigned __int64);
    static Scaleform::GFx::MovieDefImpl * CreateMovie_LoadState(Scaleform::GFx::LoadStates *, const Scaleform::GFx::URLBuilder::LocationInfo &, unsigned int, Scaleform::GFx::LoaderImpl::LoadStackItem *, unsigned __int64);
    static Scaleform::GFx::MovieDefImpl * BindMovieAndWait(Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::MovieBindProcess *, Scaleform::GFx::LoadStates *, unsigned int, Scaleform::GFx::LoaderImpl::LoadStackItem *);
    static Scaleform::GFx::FileTypeConstants::FileFormatType DetectFileFormat(Scaleform::File *);
    static bool GetTagLoader(unsigned int tag, void (**ploader)(Scaleform::GFx::LoadProcess *, const Scaleform::GFx::TagInfo &)) {
        if (tag < 92)
            *ploader = SWF_TagLoaderTable[tag];
        else if (tag >= 1000 && tag <= 1009)
            *ploader = GFx_GFX_TagLoaderTable[tag - 1000];
        else
            *ploader = NULL;
        return *ploader != NULL;
    }

    bool CheckTagLoader(unsigned int tag) const {
        void (*ploader)(LoadProcess *, const TagInfo &);
        return GetTagLoader(tag, &ploader);
    }

    Scaleform::GFx::ResourceWeakLib * GetWeakLib() const { return pWeakResourceLib; }
    void RegisterLoadProcess(Scaleform::GFx::LoaderTask *);
    void UnRegisterLoadProcess(Scaleform::GFx::LoaderTask *);
    void CancelLoading();
    static Scaleform::Render::ImageSource * LoadBuiltinImage(Scaleform::File *, Scaleform::GFx::FileTypeConstants::FileFormatType, Scaleform::GFx::Resource::ResourceUse, Scaleform::GFx::LoadStates *, Scaleform::Log *, Scaleform::MemoryHeap *);
    static Scaleform::Render::ImageFileFormat FileFormat2RenderImageFile(Scaleform::GFx::FileTypeConstants::FileFormatType);
    static bool IsProtocolImage(const Scaleform::String &, bool *, bool *);
private:
    Scaleform::GFx::LoaderImpl & operator=(const Scaleform::GFx::LoaderImpl &);
    static Scaleform::Lock HttpLock;
    Scaleform::Ptr<Scaleform::GFx::StateBagImpl> pStateBag;  // 0x20
    Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> pWeakResourceLib;  // 0x28
    Scaleform::List<Scaleform::GFx::LoadProcessNode, Scaleform::GFx::LoadProcessNode> LoadProcesses;  // 0x30
    Scaleform::Lock LoadProcessesLock;  // 0x40
    bool DebugHeap;  // 0x68
    Scaleform::StringHashLH<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > HttpFilesOpened;  // 0x70
};

}  // namespace GFx

}  // namespace Scaleform
