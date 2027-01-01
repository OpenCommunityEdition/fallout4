#pragma once
#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_abcdatabuffer.h"
#include "scaleform/gfx/as3/as3_avmdisplayobjcontainer.h"
#include "scaleform/gfx/as3/as3_avmstage.h"
#include "scaleform/gfx/as3/as3_flashui.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_loader.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_event.h"
#include "scaleform/gfx/gfx_input.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_playertasks.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_core.h"

namespace Scaleform { class AmpMovieObjectDesc; class Log; class MemoryHeap; class String; struct ArrayDefaultPolicy; template <class T, int U, class V> class Array; template <class T, int U, class V> class ArrayLH; template <class T, int U, class V> class ArrayPOD; template <class T> class AutoPtr; template <class T> class IdentityHash; template <class T> class WeakPtr; }
namespace Scaleform { namespace GFx { class ASString; class ASStringManager; class ASSupport; class DisplayObjContainer; class DisplayObject; class FunctionHandler; class InputEventsQueueEntry; class InteractiveObject; class LoadStates; class LogState; class MemoryContext; class MouseState; class MovieDefImpl; class MovieImpl; class MoviePreloadTask; class ResourceId; class Sprite; class TimelineDef; struct CharacterCreateInfo; struct ProcessFocusKeyInfo; template <class T> class ASStringHash; }}
namespace Scaleform { namespace GFx { namespace AS3 { class ASRefCountCollector; class ASVM; class AbcDataBuffer; class AvmDisplayObjContainer; class AvmStage; class Class; class FlashUI; class LoadQueueEntry; class MemoryContextImpl; class MovieDefRootNode; class MovieRoot; class NotifyLoadInitC; class Object; class Stage; class StringManager; class VMAbcFile; class Value; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; class Loader; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_external { class ExtensionContext; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net { class URLLoader; class URLRequest; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors { class Accelerometer; class Geolocation; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils { class ByteArray; }}}}}
namespace Scaleform { namespace Render { namespace Text { class Allocator; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class NotifyLoadInitC : public Scaleform::RefCountBase<Scaleform::GFx::AS3::NotifyLoadInitC, 2> {
public:
    virtual void OpenEventCallback() = 0;
    virtual void InitEventCallback() = 0;
    virtual void ErrorEventCallback() = 0;
    virtual void LoadEventCallback() = 0;
};

class LoadQueueEntry : public Scaleform::GFx::LoadQueueEntry {
public:
    LoadQueueEntry(Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_net::URLLoader *, Scaleform::GFx::LoadQueueEntry::LoadMethod, bool);
    LoadQueueEntry(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *, Scaleform::GFx::AS3::Instances::fl_display::Loader *, Scaleform::GFx::LoadQueueEntry::LoadMethod);
    LoadQueueEntry(Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_display::Loader *, Scaleform::GFx::LoadQueueEntry::LoadMethod, bool);
    virtual ~LoadQueueEntry();
    void SetNotifyLoadInitCInterface(Scaleform::Ptr<Scaleform::GFx::AS3::NotifyLoadInitC> pnotify) { NotifyLoadInitCInterface = pnotify; }
    void Cancel(Scaleform::GFx::AS3::LoadQueueEntry * pentry) {
        if ((mLoader && mLoader == pentry->mLoader) || (mURLLoader && mURLLoader == pentry->mURLLoader))
            Canceled = true;
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loader> mLoader;  // 0x28
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::URLLoader> mURLLoader;  // 0x30
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::URLRequest> mURLRequest;  // 0x38
    Scaleform::AutoPtr<Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> > mBytes;  // 0x40
    Scaleform::Ptr<Scaleform::GFx::AS3::NotifyLoadInitC> NotifyLoadInitCInterface;  // 0x50
    bool FirstExec;  // 0x58
};

class LoadQueueEntryMT_LoadMovie : public Scaleform::GFx::LoadQueueEntryMT {
public:
    LoadQueueEntryMT_LoadMovie(Scaleform::GFx::AS3::LoadQueueEntry *, Scaleform::GFx::MovieImpl *);
    virtual ~LoadQueueEntryMT_LoadMovie();
    virtual bool LoadFinished();
    virtual bool IsPreloadingFinished();
private:
    Scaleform::Ptr<Scaleform::GFx::MoviePreloadTask> pPreloadTask;  // 0x28
    bool CharSwitched;  // 0x30
    unsigned int BytesLoaded;  // 0x34
    bool FirstFrameLoaded;  // 0x38
};

class MemoryContextImpl : public Scaleform::GFx::MemoryContext {
public:
    struct HeapLimit : public Scaleform::MemoryHeap::LimitHandler {
        HeapLimit() : MemContext(NULL), UserLevelLimit(0), LastCollectionFootprint(0), CurrentLimit(0), HeapLimitMultiplier(0.25f) { }
        void Collect(Scaleform::MemoryHeap *);
        void Reset(Scaleform::MemoryHeap *);
        virtual bool OnExceedLimit(Scaleform::MemoryHeap *, unsigned __int64);
        virtual void OnFreeSegment(Scaleform::MemoryHeap *, unsigned __int64);
        Scaleform::GFx::AS3::MemoryContextImpl * MemContext;  // 0x10
        unsigned __int64 UserLevelLimit;  // 0x18
        unsigned __int64 LastCollectionFootprint;  // 0x20
        unsigned __int64 CurrentLimit;  // 0x28
        float HeapLimitMultiplier;  // 0x30
    };
    MemoryContextImpl() : Heap(NULL) { LimHandler.MemContext = this; }
    virtual ~MemoryContextImpl() { Heap->SetLimitHandler(NULL); }
    Scaleform::MemoryHeap * Heap;  // 0x10
    Scaleform::Ptr<Scaleform::GFx::ASStringManager> StringMgr;  // 0x18
    Scaleform::Ptr<Scaleform::GFx::AS3::ASRefCountCollector> ASGC;  // 0x20
    Scaleform::Ptr<Scaleform::Render::Text::Allocator> TextAllocator;  // 0x28
    Scaleform::GFx::AS3::MemoryContextImpl::HeapLimit LimHandler;  // 0x30
};

class ASVM : public Scaleform::GFx::AS3::VM {
public:
    class AbcFileWithMovieDef : public Scaleform::GFx::AS3::Abc::File {
    public:
        AbcFileWithMovieDef(Scaleform::GFx::MovieDefImpl * pdefImpl, Scaleform::GFx::AS3::AbcDataBuffer * pabcData) : pDefImpl(pdefImpl), pAbcData(pabcData) {
        }

        virtual ~AbcFileWithMovieDef() { }
        Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> pDefImpl;  // 0x170
        Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer> pAbcData;  // 0x178
    };
private:
    template <class T>
    bool ConstructInstance(SPtr<T> &result, Object *pclass, unsigned argc, const Value *argv) {
        return _constructInstance(reinterpret_cast<SPtr<Object> &>(result), pclass, argc, argv);
    }

    bool _constructInstance(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Object> &, Scaleform::GFx::AS3::Object *, unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    ASVM(Scaleform::GFx::AS3::MovieRoot *, Scaleform::GFx::AS3::FlashUI &, Scaleform::GFx::AS3::StringManager &, Scaleform::GFx::AS3::ASRefCountCollector &);
    Scaleform::GFx::AS3::MovieRoot * GetMovieRoot() const { return pMovieRoot; }
    Scaleform::GFx::MovieImpl * GetMovieImpl() const;
    Scaleform::MemoryHeap * GetHeap() const;
    Scaleform::Log * GetLog() const;
    Scaleform::GFx::LogState * GetLogState() const;
    const Scaleform::GFx::ASString & GetBuiltin(Scaleform::GFx::AS3::BuiltinType name) const;

    Scaleform::GFx::MovieDefImpl * GetResourceMovieDef(Scaleform::GFx::AS3::Instances::fl::Object *) const;
protected:
    Scaleform::GFx::AS3::MovieRoot * pMovieRoot;  // 0x2d0
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> GraphicsClass;  // 0x2d8
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> TransformClass;  // 0x2e0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> MatrixClass;  // 0x2e8
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> Matrix3DClass;  // 0x2f0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> PerspectiveProjectionClass;  // 0x2f8
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> ColorTransformClass;  // 0x300
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> EventClass;  // 0x308
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> MouseEventClass;  // 0x310
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> MouseEventExClass;  // 0x318
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> KeyboardEventClass;  // 0x320
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> KeyboardEventExClass;  // 0x328
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> GamePadAnalogEventClass;  // 0x330
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> FocusEventClass;  // 0x338
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> FocusEventExClass;  // 0x340
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> TextEventClass;  // 0x348
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> TextEventExClass;  // 0x350
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> TimerEventClass;  // 0x358
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> ProgressEventClass;  // 0x360
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> StageOrientationEventClass;  // 0x368
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> AppLifecycleEventClass;  // 0x370
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> StatusEventClass;  // 0x378
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> AccelerometerEventClass;  // 0x380
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> GeolocationEventClass;  // 0x388
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> PointClass;  // 0x390
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> RectangleClass;  // 0x398
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> TextFormatClass;  // 0x3a0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> EventDispatcherClass;  // 0x3a8
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> Vector3DClass;  // 0x3b0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Object> GeneralClipboard;  // 0x3b8
    bool ExtensionsEnabled;  // 0x3c0
};

class EventChains {
public:
    typedef Scaleform::ArrayLH<Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>, 2, Scaleform::ArrayDefaultPolicy> Chain;
    typedef Scaleform::HashIdentityLH<int, Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>, 2, Scaleform::ArrayDefaultPolicy> >, 2, Scaleform::IdentityHash<int> > ChainHash;
private:
    unsigned __int64 FindObjectIndexInChain(Scaleform::ArrayLH<Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>, 2, Scaleform::ArrayDefaultPolicy> *, Scaleform::GFx::DisplayObject *);
public:
    void AddToChain(Scaleform::GFx::EventId::IdCode, Scaleform::GFx::DisplayObject *);
    void RemoveFromChain(Scaleform::GFx::EventId::IdCode, Scaleform::GFx::DisplayObject *);
    const Scaleform::ArrayLH<Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>, 2, Scaleform::ArrayDefaultPolicy> * GetChain(Scaleform::GFx::EventId::IdCode) const;
    void Dispatch(Scaleform::GFx::EventId::IdCode);
    void QueueEvents(Scaleform::GFx::EventId::IdCode);
    void Shutdown() { Chains.Clear(); }
private:
    Scaleform::HashIdentityLH<int, Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>, 2, Scaleform::ArrayDefaultPolicy> >, 2, Scaleform::IdentityHash<int> > Chains;  // 0x0
};

class MovieDefRootNode : public Scaleform::GFx::MovieDefRootNode {
public:
    MovieDefRootNode(Scaleform::GFx::MovieDefImpl * pdefImpl, bool importFlag) : GFx::MovieDefRootNode(pdefImpl, importFlag) { }
    virtual ~MovieDefRootNode();
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2, Scaleform::ArrayDefaultPolicy> AbcFiles;  // 0x40
};

class MovieRoot : public Scaleform::GFx::ASMovieRootBase, public Scaleform::GFx::AS3::FlashUI, public Scaleform::GFx::KeyboardState::IListener {
public:
    enum ActionLevel {
        AL_Highest,
        AL_High,
        AL_EnterFrame,
        AL_Frame,
        AL_ControllerEvents,
        AL_Render,
        AL_Count_,
        AL_Lowest = 5,
        AL_Manual,
        AL_Total,
    };
    struct MemContextPtr : public Scaleform::Ptr<Scaleform::GFx::AS3::MemoryContextImpl> {
        MemContextPtr(Scaleform::Ptr<Scaleform::GFx::AS3::MemoryContextImpl> &);
        MemContextPtr(const Scaleform::GFx::AS3::MovieRoot::MemContextPtr &);
        MemContextPtr(Scaleform::GFx::AS3::MemoryContextImpl * p) : Ptr<MemoryContextImpl>(p) { }
        ~MemContextPtr() { (*this)->ASGC->ForceCollect(NULL, 1); }
    };
    struct MouseState {
        struct DoubleClickInfo {
            DoubleClickInfo() : PrevClickTime(0) { }
            unsigned long PrevClickTime;  // 0x0
            Scaleform::Render::Point<float> PrevPosition;  // 0x4
        };
        Scaleform::GFx::AS3::MovieRoot::MouseState::DoubleClickInfo & GetDoubleClickInfo(unsigned int);
        void Clear() {
            RolloverStack.Resize(0);
            LastMouseOverObj = NULL;
        }

        Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 323, Scaleform::ArrayDefaultPolicy> RolloverStack;  // 0x0
        Scaleform::Ptr<Scaleform::GFx::InteractiveObject> LastMouseOverObj;  // 0x18
        Scaleform::GFx::AS3::MovieRoot::MouseState::DoubleClickInfo DblClick[16];  // 0x20
    };
    struct ActionEntry : public Scaleform::NewOverrideBase<323> {
        enum EntryType {
            Entry_None,
            Entry_Event,
            Entry_Function,
            Entry_CFunction,
        };
        typedef void (*CFunctionPtr)(const Scaleform::GFx::AS3::MovieRoot::ActionEntry &);
        ActionEntry(Scaleform::GFx::DisplayObject *, const Scaleform::GFx::EventId &);
        ActionEntry(const Scaleform::GFx::AS3::MovieRoot::ActionEntry &);
        ActionEntry() {
            pNextEntry = NULL;
            ClearAction();
        }

        const Scaleform::GFx::AS3::MovieRoot::ActionEntry & operator=(const Scaleform::GFx::AS3::MovieRoot::ActionEntry & other) {
            Type = other.Type;
            pCharacter = other.pCharacter;
            pAS3Obj = other.pAS3Obj;
            mEventId = other.mEventId;
            CFunction = other.CFunction;
            pNLoadInitCL = other.pNLoadInitCL;
            return *this;
        }

        void SetAction(Scaleform::GFx::DisplayObject * pcharacter, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject * pobj, void (*function)(const Scaleform::GFx::AS3::MovieRoot::ActionEntry &)) {
            Type = Entry_CFunction;
            pCharacter = pcharacter;
            pAS3Obj = pobj;
            CFunction = function;
            Function.SetUndefined();
            pNLoadInitCL = NULL;
        }

        void SetAction(Scaleform::GFx::DisplayObject * pcharacter, const Scaleform::GFx::AS3::Value & function) {
            Type = Entry_Function;
            pCharacter = pcharacter;
            Function = function;
            CFunction = NULL;
            pAS3Obj = NULL;
            pNLoadInitCL = NULL;
        }

        void SetAction(Scaleform::GFx::DisplayObject * pcharacter, const Scaleform::GFx::EventId & id) {
            Type = Entry_Event;
            pCharacter = pcharacter;
            mEventId = id;
            CFunction = NULL;
            pAS3Obj = NULL;
            Function.SetUndefined();
            pNLoadInitCL = NULL;
        }

        void ClearAction() {
            Type = Entry_None;
            pCharacter = NULL;
            pAS3Obj = NULL;
            CFunction = NULL;
            Function.SetUndefined();
            pNLoadInitCL = NULL;
        }

        void Execute(Scaleform::GFx::AS3::MovieRoot *) const;
    private:
        bool operator==(const Scaleform::GFx::AS3::MovieRoot::ActionEntry &) const;
    public:
        Scaleform::GFx::AS3::MovieRoot::ActionEntry * pNextEntry;  // 0x0
        Scaleform::GFx::AS3::MovieRoot::ActionEntry::EntryType Type;  // 0x8
        Scaleform::Ptr<Scaleform::GFx::DisplayObject> pCharacter;  // 0x10
        Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> pAS3Obj;  // 0x18
        Scaleform::GFx::EventId mEventId;  // 0x20
        Scaleform::GFx::AS3::Value Function;  // 0x38
        void (*CFunction)(const Scaleform::GFx::AS3::MovieRoot::ActionEntry &);  // 0x58
        Scaleform::Ptr<Scaleform::GFx::AS3::NotifyLoadInitC> pNLoadInitCL;  // 0x60
    };
    struct ActionQueueEntry {
        ActionQueueEntry() { Reset(); }
        void Reset() {
            pInsertEntry = 0;
            pLastEntry = 0;
            pActionRoot = 0;
        }
        Scaleform::GFx::AS3::MovieRoot::ActionEntry * pActionRoot;  // 0x0
        Scaleform::GFx::AS3::MovieRoot::ActionEntry * pInsertEntry;  // 0x8
        Scaleform::GFx::AS3::MovieRoot::ActionEntry * pLastEntry;  // 0x10
    };
    struct ActionQueueType {
        ActionQueueType(Scaleform::MemoryHeap *);
        ~ActionQueueType();
        Scaleform::MemoryHeap * GetMovieHeap() const { return pHeap; }
        Scaleform::GFx::AS3::MovieRoot::ActionEntry * GetNewEntry();
        Scaleform::GFx::AS3::MovieRoot::ActionEntry * InsertEntry(Scaleform::GFx::AS3::MovieRoot::ActionLevel);
        Scaleform::GFx::AS3::MovieRoot::ActionEntry * PrependEntry(Scaleform::GFx::AS3::MovieRoot::ActionLevel);
        void AddToFreeList(Scaleform::GFx::AS3::MovieRoot::ActionEntry *);
        void Clear();
        Scaleform::GFx::AS3::MovieRoot::ActionEntry * GetInsertEntry(Scaleform::GFx::AS3::MovieRoot::ActionLevel) const;
        Scaleform::GFx::AS3::MovieRoot::ActionEntry * SetInsertEntry(Scaleform::GFx::AS3::MovieRoot::ActionLevel, Scaleform::GFx::AS3::MovieRoot::ActionEntry *);
        bool HasEntries(Scaleform::GFx::AS3::MovieRoot::ActionLevel lvl) const { return Entries[lvl].pActionRoot != NULL; }
        Scaleform::GFx::AS3::MovieRoot::ActionQueueEntry Entries[7];  // 0x0
        int ModId;  // 0xa8
        Scaleform::GFx::AS3::MovieRoot::ActionEntry * pFreeEntry;  // 0xb0
        unsigned int FreeEntriesCount;  // 0xb8
        Scaleform::MemoryHeap * pHeap;  // 0xc0
    };
    struct ActionQueueIterator {
        ActionQueueIterator(Scaleform::GFx::AS3::MovieRoot::ActionLevel, Scaleform::GFx::AS3::MovieRoot::ActionQueueType *, Scaleform::GFx::AS3::MovieRoot::ActionEntry *);
        ~ActionQueueIterator();
        const Scaleform::GFx::AS3::MovieRoot::ActionEntry * getNext();
        int ModId;  // 0x0
        Scaleform::GFx::AS3::MovieRoot::ActionQueueType * pActionQueue;  // 0x8
        Scaleform::GFx::AS3::MovieRoot::ActionEntry * pCurEntry;  // 0x10
        Scaleform::GFx::AS3::MovieRoot::ActionEntry * pRootEntry;  // 0x18
        Scaleform::GFx::AS3::MovieRoot::ActionEntry * pLastEntry;  // 0x20
        Scaleform::GFx::AS3::MovieRoot::ActionLevel Level;  // 0x28
    };
    struct StickyVarNode : public Scaleform::GFx::MovieImpl::StickyVarNode {
        StickyVarNode(const Scaleform::GFx::AS3::MovieRoot::StickyVarNode &);
        StickyVarNode(const Scaleform::GFx::ASString & name, const Scaleform::GFx::AS3::Value & value, bool permanent) : MovieImpl::StickyVarNode(name, permanent), mValue(value) {
        }

        virtual void Assign(const Scaleform::GFx::MovieImpl::StickyVarNode & node) {
            MovieImpl::StickyVarNode::Assign(node);
            mValue = static_cast<const StickyVarNode &>(node).mValue;
        }

        Scaleform::GFx::AS3::Value mValue;  // 0x20
    };
    struct LoadedMovieDefInfo {
        LoadedMovieDefInfo(Scaleform::GFx::MovieDefImpl * pdefImpl) : pMovieDef(pdefImpl), UseCnt(1) { }
        Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> pMovieDef;  // 0x0
        unsigned int UseCnt;  // 0x8
    };
    virtual void BroadcastGeolocationStatusEvent(const Scaleform::GFx::EventId *);
    MovieRoot(Scaleform::GFx::AS3::MemoryContextImpl *, Scaleform::GFx::MovieImpl *, Scaleform::GFx::ASSupport *);
    virtual ~MovieRoot();
    Scaleform::GFx::MovieDefImpl * GetMovieDefImpl() const { return pMovieImpl->pMainMovieDef; }
    void SetMovieDefImpl(Scaleform::GFx::MovieDefImpl *) const;
    Scaleform::MemoryHeap * GetMovieHeap() const { return pMovieImpl->pHeap; }
    virtual Scaleform::GFx::ASStringManager * GetStringManager() const { return MemContext->StringMgr; }
    Scaleform::GFx::AS3::StringManager * GetStringManager() { return &BuiltinsMgr; }
    Scaleform::Log * GetLog() const { return pMovieImpl->GetLog(); }
    Scaleform::GFx::LogState * GetLogState() const { return pMovieImpl->GetLogState(); }
    const Scaleform::GFx::AS3::StringManager & GetBuiltinsMgr() const { return BuiltinsMgr; }
    const Scaleform::GFx::AS3::MovieRoot::MouseState * GetAS3MouseState(unsigned int mouseIndex) const {
        if (mouseIndex >= 1)
            return NULL;
        return &mMouseState[mouseIndex];
    }

    void SetInsideGotoFrameFlag(bool v) {
        if (v)
            Flags |= 1;
        else
            Flags &= ~1;
    }

    void ClearInsideGotoFrameFlag() { Flags &= ~0x1; }
    bool IsInsideGotoFrameFlagSet() const { return Flags & 1; }
    bool GetRootFilePath(Scaleform::String *) const;
    void AddLoadQueueEntry(Scaleform::GFx::AS3::LoadQueueEntry * ploadQueueEntry) { pMovieImpl->AddLoadQueueEntry(ploadQueueEntry); }
    void AddLoadQueueEntryMT(Scaleform::GFx::AS3::LoadQueueEntry *);
    void AddNewLoadQueueEntry(Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_net::URLLoader *, Scaleform::GFx::LoadQueueEntry::LoadMethod);
    void AddNewLoadQueueEntry(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *, Scaleform::GFx::AS3::Instances::fl_display::Loader *, Scaleform::GFx::LoadQueueEntry::LoadMethod);
    void AddNewLoadQueueEntry(Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_display::Loader *, Scaleform::GFx::LoadQueueEntry::LoadMethod);
    void CreateObjectInterface(Scaleform::GFx::MovieImpl *);
    Scaleform::GFx::AS3::MovieRoot::ActionEntry * InsertEmptyAction(Scaleform::GFx::AS3::MovieRoot::ActionLevel lvl) {
        return ActionQueue.InsertEntry(lvl);
    }

    Scaleform::GFx::AS3::MovieRoot::ActionEntry * PrependEmptyAction(Scaleform::GFx::AS3::MovieRoot::ActionLevel);
    void * GetActionQueueInsertionPoint(Scaleform::GFx::AS3::MovieRoot::ActionLevel) const;
    void ExecuteActionQueue(Scaleform::GFx::AS3::MovieRoot::ActionLevel, void *);
    void ExecuteActionQueue(Scaleform::GFx::AS3::MovieRoot::ActionLevel);
    void ExecuteCtors();
    void ExecuteActionQueues();
    void RequeueActionQueue(Scaleform::GFx::AS3::MovieRoot::ActionLevel, Scaleform::GFx::AS3::MovieRoot::ActionLevel);
    void QueueFrameActions();
    void RemoveActionQueueEntriesFor(Scaleform::GFx::AS3::MovieRoot::ActionLevel, Scaleform::GFx::DisplayObject *);
    virtual void Output(Scaleform::GFx::AS3::FlashUI::OutputMessageType, const char *);
    virtual bool OnOpCode(unsigned __int64);
    virtual void AdvanceFrame(bool);
    virtual bool CheckAvm();
    virtual void ChangeMouseCursorType(unsigned int, unsigned int);
    virtual void ClearDisplayList();
    virtual Scaleform::GFx::AS3::MovieDefRootNode * CreateMovieDefRootNode(Scaleform::MemoryHeap *, Scaleform::GFx::MovieDefImpl *, bool);
    virtual void DoActions();
    virtual Scaleform::GFx::InteractiveObject * FindTarget(const Scaleform::GFx::ASString &) const { return 0; }
    virtual void ForceCollect(unsigned int);
    virtual void ForceEmergencyCollect();
    virtual void SuspendGC(bool);
    virtual void ScheduleGC(unsigned int);
    virtual void GenerateMouseEvents(unsigned int);
    virtual Scaleform::GFx::DisplayObjContainer * GetRootMovie(Scaleform::GFx::DisplayObject *) const;
    virtual bool Init(Scaleform::GFx::MovieDefImpl *);
    virtual void NotifyMouseEvent(const Scaleform::GFx::InputEventsQueueEntry *, const Scaleform::GFx::MouseState &, int) { }
    virtual void NotifyOnResize();
    virtual void NotifyQueueSetFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual void NotifyTransferFocus(Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *, unsigned int);
    virtual bool NotifyOnFocusChange(Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType, Scaleform::GFx::ProcessFocusKeyInfo *);
    virtual void NotifyGamePadAnalogEvent(const Scaleform::GFx::EventId *);
    virtual void NotifyStatusEvent(const Scaleform::GFx::EventId *);
    virtual void NotifyAccelerometerEvent(const Scaleform::GFx::EventId *, int);
    virtual void NotifyGeolocationEvent(const Scaleform::GFx::EventId *, int);
    virtual void OnMovieFocus(bool);
    virtual void OnNextFrame();
    virtual Scaleform::GFx::MemoryContext * GetMemoryContext() const { return MemContext; }
    virtual Scaleform::Render::Text::Allocator * GetTextAllocator();
    virtual void PrintObjectsReport(unsigned long, Scaleform::Log *, const char *);
    virtual void GetObjectsTree(Scaleform::Array<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2, Scaleform::ArrayDefaultPolicy> *, Scaleform::MemoryHeap *);
    virtual Scaleform::AmpMovieObjectDesc * GetDisplayObjectsTree(Scaleform::MemoryHeap *) const;
    virtual void ProcessLoadQueueEntry(Scaleform::GFx::LoadQueueEntry *, Scaleform::GFx::LoadStates *);
    virtual void ProcessLoadVarsMT(Scaleform::GFx::LoadQueueEntry *, Scaleform::GFx::LoadStates *, const Scaleform::String &, unsigned __int64, bool);
    virtual void ProcessLoadBinaryMT(Scaleform::GFx::LoadQueueEntry *, Scaleform::GFx::LoadStates *, const Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> &, unsigned __int64, bool);
    virtual void RegisterAuxASClasses() { }
    virtual void ResolveStickyVariables(Scaleform::GFx::InteractiveObject *);
    virtual void SetExternalInterfaceRetVal(const Scaleform::GFx::Value &);
    virtual void SetMemoryParams(unsigned int, unsigned int) { }
    virtual void Shutdown();
    void GFxValue2ASValue(const Scaleform::GFx::Value &, Scaleform::GFx::AS3::Value *);
    void ASValue2GFxValue(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::Value *) const;
    bool CreateObjectValue(Scaleform::GFx::Value *, Scaleform::GFx::Value::ObjectInterface *, void *, bool);
    virtual void CreateString(Scaleform::GFx::Value *, const char *);
    virtual void CreateStringW(Scaleform::GFx::Value *, const wchar_t *);
    virtual void CreateObject(Scaleform::GFx::Value *, const char *, const Scaleform::GFx::Value *, unsigned int);
    virtual void CreateArray(Scaleform::GFx::Value *);
    virtual void CreateFunction(Scaleform::GFx::Value *, Scaleform::GFx::FunctionHandler *, void *);
    virtual bool GetVariable(Scaleform::GFx::Value *, const char *) const;
    virtual bool SetVariable(const char *, const Scaleform::GFx::Value &, Scaleform::GFx::Movie::SetVarType);
    virtual bool GetVariableArray(Scaleform::GFx::Movie::SetArrayType, const char *, unsigned int, void *, unsigned int);
    virtual unsigned int GetVariableArraySize(const char *);
    virtual bool SetVariableArray(Scaleform::GFx::Movie::SetArrayType, const char *, unsigned int, const void *, unsigned int, Scaleform::GFx::Movie::SetVarType);
    virtual bool SetVariableArraySize(const char *, unsigned int, Scaleform::GFx::Movie::SetVarType);
    virtual bool IsAvailable(const char *) const;
    virtual bool Invoke(const char *, Scaleform::GFx::Value *, const char *, ...);
    virtual bool Invoke(const char *, Scaleform::GFx::Value *, const Scaleform::GFx::Value *, unsigned int);
    virtual bool InvokeArgs(const char *, Scaleform::GFx::Value *, const char *, char *);
    virtual void OnKeyDown(Scaleform::GFx::InteractiveObject *, const Scaleform::GFx::EventId &, int);
    virtual void OnKeyUp(Scaleform::GFx::InteractiveObject *, const Scaleform::GFx::EventId &, int);
    virtual void Update(const Scaleform::GFx::EventId &);
    Scaleform::GFx::Sprite * CreateMovieClip(Scaleform::GFx::TimelineDef *, Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId, bool);
    Scaleform::GFx::Sprite * CreateSprite(Scaleform::GFx::TimelineDef *, Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId, bool);
    Scaleform::GFx::AS3::AvmStage * CreateStage(Scaleform::GFx::MovieDefImpl *);
    Scaleform::GFx::DisplayObjContainer * GetMainContainer() const { return static_cast<DisplayObjContainer *>(pMovieImpl->pMainMovie); }
    Scaleform::GFx::AS3::AvmDisplayObjContainer * GetAvmMainMovie() const;

    Scaleform::GFx::DisplayObjContainer * GetMainTimeline() const;
    bool ExecuteAbc(Scaleform::GFx::AS3::AbcDataBuffer *, Scaleform::GFx::DisplayObjContainer *);
    Scaleform::GFx::AS3::ASVM * GetAVM() const { return pAVM.GetPtr(); }
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> CreateEventObject(const Scaleform::GFx::ASString &, bool, bool);
    Scaleform::GFx::AS3::Stage * GetStage() const { return pStage; }
    void IncASFramesCnt(unsigned int value) { ASFramesToExecute += value; }
    void AddToEventChain(Scaleform::GFx::EventId::IdCode idCode, Scaleform::GFx::DisplayObject * pdisplayObject) {
        mEventChains.AddToChain(idCode, pdisplayObject);
    }
    void RemoveFromEventChain(Scaleform::GFx::EventId::IdCode idCode, Scaleform::GFx::DisplayObject * pdisplayObject) {
        mEventChains.RemoveFromChain(idCode, pdisplayObject);
    }
    void QueueEventChain(Scaleform::GFx::EventId::IdCode idCode) { mEventChains.QueueEvents(idCode); }
    void AddToAccelerometers(Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer *);
    unsigned __int64 FindAccelerometer(Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer *);
    void RemoveFromAccelerometers(Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer *);
    void AddToGeolocations(Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation *);
    unsigned __int64 FindGeolocation(Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation *);
    void RemoveFromGeolocations(Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation *);
    void AddToExtensionContexts(Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext *);
    unsigned __int64 FindExtensionContexts(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    unsigned __int64 FindExtensionContexts(Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext *);
    void RemoveFromExtensionContexts(Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext *);
    void InvalidateStage() { StageInvalidated = true; }
    void ValidateStage() { StageInvalidated = false; }
    bool IsStageInvalidated() const { return StageInvalidated; }
    void AddInvokeAlias(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value * ResolveInvokeAlias(const char *);
    void AddScriptableMovieClip(Scaleform::GFx::DisplayObjContainer *);
    void UnloadMovie(Scaleform::GFx::AS3::Instances::fl_display::Loader *, bool, bool);
    void AddLoadedMovieDef(Scaleform::GFx::MovieDefImpl *);
    bool RemoveLoadedMovieDef(Scaleform::GFx::MovieDefImpl *);
    bool FindLibrarySymbolInAllABCs(const Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, Scaleform::GFx::CharacterCreateInfo *);
    void SetMouseCursorType(const Scaleform::GFx::ASString &, unsigned long);
    void GetMouseCursorType(Scaleform::GFx::ASString &, unsigned long);
protected:
    void GetMouseCursorTypeString(Scaleform::GFx::ASString &, unsigned int) const;
    void AddStickyVariable(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::Movie::SetVarType);
    bool ExtractPathAndName(const char *, Scaleform::GFx::ASString *, Scaleform::GFx::ASString *);
    bool GetASVariableAtPath(Scaleform::GFx::AS3::Value *, const char *) const;
    void ParseValueArguments(Scaleform::Array<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &, const char *, const char *, char *) const;
    Scaleform::GFx::AS3::MovieRoot::MemContextPtr MemContext;  // 0x40
    Scaleform::AutoPtr<Scaleform::GFx::AS3::ASVM> pAVM;  // 0x48
public:
    Scaleform::GFx::AS3::Value ExternalIntfRetVal;  // 0x58
protected:
    unsigned int NumAdvancesSinceCollection;  // 0x78
    unsigned int LastCollectionFrame;  // 0x7c
    Scaleform::GFx::ASStringHash<Scaleform::GFx::AS3::Value> * pInvokeAliases;  // 0x80
    Scaleform::GFx::AS3::MovieRoot::ActionQueueType ActionQueue;  // 0x88
    Scaleform::GFx::AS3::EventChains mEventChains;  // 0x150
    Scaleform::Ptr<Scaleform::GFx::AS3::Stage> pStage;  // 0x158
    Scaleform::GFx::AS3::StringManager BuiltinsMgr;  // 0x160
    unsigned int ASFramesToExecute;  // 0x378
    Scaleform::GFx::AS3::MovieRoot::MouseState mMouseState[1];  // 0x380
    bool StageInvalidated;  // 0x460
    unsigned char MainLoaderInfoEventsState;  // 0x461
    Scaleform::HashIdentityLH<Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::AS3::MovieRoot::LoadedMovieDefInfo, 2, Scaleform::IdentityHash<Scaleform::GFx::MovieDefImpl *> > LoadedMovieDefs;  // 0x468
    unsigned char Flags;  // 0x470
public:
    Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer *, 2, Scaleform::ArrayDefaultPolicy> > AccelerometerArray;  // 0x478
    Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation *, 2, Scaleform::ArrayDefaultPolicy> > GeolocationArray;  // 0x488
    Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext *, 2, Scaleform::ArrayDefaultPolicy> > ExtensionContextArray;  // 0x498
};

inline Scaleform::GFx::MovieImpl * ASVM::GetMovieImpl() const {
    return pMovieRoot->GetMovieImpl();
}

inline Scaleform::MemoryHeap * ASVM::GetHeap() const {
    return GetMovieImpl()->pHeap;
}

inline Scaleform::Log * ASVM::GetLog() const {
    return pMovieRoot->GetLog();
}

inline Scaleform::GFx::LogState * ASVM::GetLogState() const {
    return pMovieRoot->GetLogState();
}

inline const Scaleform::GFx::ASString & ASVM::GetBuiltin(Scaleform::GFx::AS3::BuiltinType name) const {
    return pMovieRoot->GetBuiltinsMgr().GetBuiltin(name);
}

inline Scaleform::GFx::AS3::AvmDisplayObjContainer * MovieRoot::GetAvmMainMovie() const {
    DisplayObjContainer *pmain = GetMainContainer();
    return pmain ? ToAvmDisplayObjContainer(pmain) : NULL;
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
