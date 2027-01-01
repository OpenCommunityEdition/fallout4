#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x14212a7b0
// Scaleform::GFx::LoaderImpl::LoaderImpl   gfx_loaderimpl.cpp:301
#pragma push_macro("SF_NOVTABLE")
namespace f4m_14212a7c0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::StateBag vftable
extern const void* const DAT_142eae6e8[];
// GFx::StateBagImpl vftables (RefCountBase part, StateBag part, LogBase part)
extern const void* const DAT_142eb4840[];
extern const void* const DAT_142eb4848[];
extern const void* const DAT_142eb4870[];
// GFx::LoaderImpl vftables (RefCountBase part, StateBag part, LogBase part)
extern const void* const DAT_142eb9f48[];
extern const void* const DAT_142eb9f50[];
extern const void* const DAT_142eb9f78[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace Render
    {
        class TextureManager;
    }

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    // (RefCountImpl::AddRef/Release are folded into RefCountVImpl's in the game's symbol map)
    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr(const Ptr& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        char cs[40];
    };

    class Log : public RefCountBaseStatImpl<RefCountVImpl, 2>
    {
    public:
        virtual ~Log();
    };

    template <class C>
    class StringHashLH
    {
    public:
        StringHashLH() : pTable(0) {}

        void* pTable;
    };

    namespace GFx
    {
        class LoadProcessNode;

        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_ImageCreator = 14,
                State_Clipboard = 25,
                State_TextKeyMap = 26
            };
        };

        class SF_NOVTABLE StateBag
        {
        public:
            StateBag() { *reinterpret_cast<const void* const**>(this) = DAT_142eae6e8; }
            virtual ~StateBag();
            virtual void vf08();
            virtual void SetState(int stateType, State* pstate);
            void SetLog(Log* plog);
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        class SF_NOVTABLE StateBagImpl : public RefCountBase<StateBagImpl, 2>, public StateBag, public LogBase<StateBagImpl>
        {
        public:
            StateBagImpl(StateBagImpl* pdelegate)
                : pDelegate((*reinterpret_cast<const void* const**>(this) = DAT_142eb4840, *reinterpret_cast<const void* const**>(static_cast<StateBag*>(this)) = DAT_142eb4848, *reinterpret_cast<const void* const**>(static_cast<LogBase<StateBagImpl>*>(this)) = DAT_142eb4870, Ptr<StateBagImpl>())), States(0)
            {
                pDelegate = pdelegate;
            }

            void CopyStatesFrom(StateBagImpl* pother);

            Ptr<StateBagImpl> pDelegate;
            void* States;
            Lock StateLock;
        };

        class ResourceWeakLib : public RefCountVImpl
        {
        };

        class ResourceLib : public RefCountBase<ResourceLib, 2>
        {
        public:
            ResourceWeakLib* GetWeakLib() const { return pWeakLib; }

            ResourceWeakLib* pWeakLib;
        };

        class ImageCreator : public State
        {
        public:
            ImageCreator(Render::TextureManager* textureManager = 0);

            void* pTextureManager;
            bool IsKeepingImageData;
        };

        class Clipboard : public State
        {
        public:
            Clipboard();

            char Data[48];
        };

        class TextKeyMap : public State
        {
        public:
            TextKeyMap();
            TextKeyMap* InitWindowsKeyMap();

            char Data[32];
        };

        class SF_NOVTABLE LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
        {
        public:
            class HttpFileCache;

            LoaderImpl(ResourceLib* plib, bool debugHeap);

            Ptr<StateBagImpl> pStateBag;
            Ptr<ResourceWeakLib> pWeakResourceLib;
            List<LoadProcessNode, LoadProcessNode> LoadProcesses;
            Lock LoadProcessesLock;
            bool DebugHeap;
            StringHashLH<Ptr<HttpFileCache> > HttpFilesOpened;
        };

        // src: PC_PDB_2019 0x14212a7c0
        LoaderImpl::LoaderImpl(ResourceLib* plib, bool debugHeap)
            : pStateBag((*reinterpret_cast<const void* const**>(this) = DAT_142eb9f48, *reinterpret_cast<const void* const**>(static_cast<StateBag*>(this)) = DAT_142eb9f50, *reinterpret_cast<const void* const**>(static_cast<LogBase<LoaderImpl>*>(this)) = DAT_142eb9f78, Ptr<StateBagImpl>())), DebugHeap(debugHeap)
        {
            if (plib)
                pWeakResourceLib = plib->GetWeakLib();
            pStateBag = *new StateBagImpl(0);
            if (pStateBag)
            {
                pStateBag->SetLog(Ptr<Log>(*new Log));
                pStateBag->SetState(State::State_ImageCreator, Ptr<ImageCreator>(*new ImageCreator()));
                pStateBag->SetState(State::State_Clipboard, Ptr<Clipboard>(*new Clipboard()));
                Ptr<TextKeyMap> keyMap = *(new TextKeyMap())->InitWindowsKeyMap();
                pStateBag->SetState(State::State_TextKeyMap, keyMap);
            }
        }
    }
}
}   // namespace f4m_14212a7c0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14212aa50
// Scaleform::GFx::LoaderImpl::LoaderImpl   gfx_loaderimpl.cpp:351
#pragma push_macro("SF_NOVTABLE")
namespace f4m_14212aa60 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// GFx::LoaderImpl vftables (RefCountBase part, StateBag part, LogBase part)
extern const void* const DAT_142eb9f48[];
extern const void* const DAT_142eb9f50[];
extern const void* const DAT_142eb9f78[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        char cs[40];
    };

    template <class C>
    class StringHashLH
    {
    public:
        StringHashLH() : pTable(0) {}

        void* pTable;
    };

    namespace GFx
    {
        class LoadProcessNode;

        class SF_NOVTABLE StateBag
        {
        public:
            virtual ~StateBag();
        };

        class StateBagImpl : public RefCountVImpl, public StateBag
        {
        };

        class ResourceWeakLib : public RefCountVImpl
        {
        };

        class ResourceLib : public RefCountBase<ResourceLib, 2>
        {
        public:
            ResourceWeakLib* pWeakLib;
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        // The game's LoaderImpl vftables (DAT_142eb9f48 / f50 / f78) have no symbol-map names,
        // so the ctor stores them by hand.
        class SF_NOVTABLE LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
        {
        public:
            class HttpFileCache;

            LoaderImpl(StateBag* pstates, ResourceLib* plib, bool debugHeap);

            Ptr<StateBagImpl> pStateBag;
            Ptr<ResourceWeakLib> pWeakResourceLib;
            List<LoadProcessNode, LoadProcessNode> LoadProcesses;
            Lock LoadProcessesLock;
            bool DebugHeap;
            StringHashLH<Ptr<HttpFileCache> > HttpFilesOpened;
        };

        // src: PC_PDB_2019 0x14212aa60
        LoaderImpl::LoaderImpl(StateBag* pstates, ResourceLib* plib, bool debugHeap)
            : pStateBag((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<LoaderImpl, 2>*>(this)) = DAT_142eb9f48,
                         *reinterpret_cast<const void* const**>(static_cast<StateBag*>(this)) = DAT_142eb9f50,
                         *reinterpret_cast<const void* const**>(static_cast<LogBase<LoaderImpl>*>(this)) = DAT_142eb9f78, (StateBagImpl*)0)),
              DebugHeap(debugHeap)
        {
            if (plib)
                pWeakResourceLib = plib->pWeakLib;
            pStateBag = static_cast<StateBagImpl*>(pstates);
        }
    }
}
}   // namespace f4m_14212aa60
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14212bd40
// Scaleform::GFx::LoaderImpl::CancelLoading   gfx_loaderimpl.cpp:564
namespace f4m_14212bd50 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform {
class Lock {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
        Lock* pLock;
    };
    struct { uint64_t a, b, c, d, e; } cs;
};
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Scaleform_RefCountImpl_Release();   // RefCountVImpl::Release
    int RefCount;
};
namespace GFx {
class Task;
class State : public RefCountVImpl {
public:
    enum StateType { State_TaskManager = 0x18 };
};
class TaskManager : public State {
public:
    virtual void v1();
    virtual void AbandonTask(Task* ptask);   // 10
};
class StateBag {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual State* GetStateAddRef(State::StateType state) const;   // 18
};
class StateBagImpl : public RefCountVImpl, public StateBag {};
template <class C>
class Ptr {
public:
    Ptr(C& obj) : pObject(&obj) {}
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    C* pObject;
};
template <class C>
class PtrS {
public:
    C* operator->() const { return pObject; }
    C* pObject;
};
template <class T>
struct ListNode {
    T* pPrev;   // 00
    T* pNext;   // 08
};
struct LoadProcessNode : public ListNode<LoadProcessNode> {
    Task* pTask;              // 10
};
template <class T>
class List {
public:
    T* GetFirst() const { return Root.pNext; }
    bool IsNull(const T* p) const { return reinterpret_cast<const ListNode<T>*>(p) == &Root; }
    static void Remove(T* p) {
        p->pPrev->pNext = p->pNext;
        p->pNext->pPrev = p->pPrev;
    }
    ListNode<T> Root;
};
class LoaderImpl {
public:
    void CancelLoading();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PtrS<StateBagImpl> pStateBag;                 // 20
    void* pWeakResourceLib;                       // 28
    List<LoadProcessNode> LoadProcesses;          // 30
    Lock LoadProcessesLock;                       // 40
};
}}

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x14212bd50
void LoaderImpl::CancelLoading() {
    Ptr<TaskManager> ptm = *static_cast<TaskManager*>(pStateBag->GetStateAddRef(State::State_TaskManager));
    if (ptm.GetPtr()) {
        Lock::Locker guard(&LoadProcessesLock);
        LoadProcessNode* pnode = LoadProcesses.GetFirst();
        while (!LoadProcesses.IsNull(pnode)) {
            LoadProcesses.Remove(pnode);
            ptm->AbandonTask(pnode->pTask);
            Scaleform_Memory_pGlobalHeap->Free(pnode);
            pnode = LoadProcesses.GetFirst();
        }
    }
}
}   // namespace f4m_14212bd50

// @f4 0x14212bf80
// Scaleform::GFx::LoaderImpl::CreateMovie   gfx_loaderimpl.cpp:515
namespace f4m_14212bf90 {
// src: PC_PDB_2019 0x14212bf90 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values, template arguments)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Alloc, Free)
    class Memory
    {
    public:
        static void* Alloc(size_t size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (members, HeapType, constructors, GetData)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Memory::Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }

        union
        {
            unsigned __int64 HeapTypeBits;
            uint8_t unknown000[0x8];
        };
    };

    // src: PDB 1.10.155 (class, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        int RefCount;
    };

    // src: PDB 1.10.155 (base, operator new in the global heap)
    template <class T, int Id>
    class RefCountBase : public RefCountImpl
    {
    public:
        static void* operator new(size_t size) { return Memory::Alloc(size); }
    };

    // src: PDB 1.10.155 (member, constructor, destructor, operator->, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        // takes over the reference of a new object
        Ptr(T& object) : pObject(&object) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
        }

        T* operator->() const { return pObject; }
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class StateBag;
        class MovieDefBindStates;
        class ResourceWeakLib;

        // src: PDB 1.10.155 (LoadOnThread value)
        class Loader
        {
        public:
            enum LoadConstants
            {
                LoadOnThread = 0x40
            };
        };

        // src: PDB 1.10.155 (FileUse value, LocationInfo)
        class URLBuilder
        {
        public:
            enum FileUse
            {
                File_Regular = 0
            };

            struct LocationInfo
            {
                LocationInfo(FileUse use, const String& fileName = "", const String& parentPath = "")
                    : Use(use), FileName(fileName), ParentPath(parentPath)
                {
                }

                FileUse Use;
                String FileName;
                String ParentPath;
            };
        };

        class LoaderImpl;

        // src: PDB 1.10.155 (base, constructor, members, GetLib)
        class LoadStates : public RefCountBase<LoadStates, 2>
        {
        public:
            LoadStates(LoaderImpl* pimpl, StateBag* pstates = 0, MovieDefBindStates* pbindStates = 0);

            ResourceWeakLib* GetLib() const { return pWeakResourceLib.GetPtr(); }

            uint8_t unknown010[0x48];
            Ptr<ResourceWeakLib> pWeakResourceLib;
            uint8_t unknown060[0x10];
            bool ThreadedLoading;
            uint8_t unknown071[0x1f];
        };

        // src: PDB 1.10.155 (class)
        class MovieDef
        {
        };

        // src: PDB 1.10.155 (base)
        class MovieDefImpl : public MovieDef
        {
        };

        // src: PDB 1.10.155 (CreateMovie, CreateMovie_LoadState, LoadStackItem)
        class LoaderImpl
        {
        public:
            struct LoadStackItem;

            MovieDef* CreateMovie(const char* pfilename, unsigned int loadConstants, unsigned __int64 memoryArena);
            static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const URLBuilder::LocationInfo&, unsigned int,
                                                       LoadStackItem*, unsigned __int64);
        };

        MovieDef* LoaderImpl::CreateMovie(const char* pfilename, unsigned int loadConstants, unsigned __int64 memoryArena)
        {
            // the loading states are captured once for this load
            Ptr<LoadStates> states = *new LoadStates(this);

            // a load started from another thread is always a threaded load
            if (loadConstants & Loader::LoadOnThread)
            {
                states->ThreadedLoading = true;
            }

            // without a resource library nothing can be loaded
            if (!states->GetLib())
            {
                return 0;
            }

            URLBuilder::LocationInfo loc(URLBuilder::File_Regular, pfilename);
            return CreateMovie_LoadState(states.GetPtr(), loc, loadConstants, 0, memoryArena);
        }
    }
}
}   // namespace f4m_14212bf90

// @f4 0x14212d400
// Scaleform::GFx::MovieImageLoadTask::Execute   gfx_loaderimpl.cpp:610
namespace f4m_14212d410 {
namespace Scaleform
{
// src: RTTI and observed reference management.
class RefCountVImpl
{
public:
    void Release();
};

template <class T>
class Ptr
{
public:
    explicit Ptr(T* object) : pObject(object) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }

private:
    T* pObject;
};

// src: Reasoned declarations from the file interface.
class File
{
public:
    virtual ~File();
    virtual const char* GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();
    virtual int64_t LTell();
    virtual int GetLength();
};

struct AllocInfo;
class Log;

// src: RTTI and the allocator overloads.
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
    virtual void* Alloc(size_t size, const AllocInfo* info = nullptr);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
};

extern "C" Log* Scaleform_Log_GetGlobalLog();

namespace Render
{
// src: Reasoned reference operations on the image source.
class ImageSource
{
public:
    virtual ~ImageSource();
    virtual void AddRef();
    virtual void Release();
};
}

namespace GFx
{
class LoadStates;
class State;
class ImageCreator : public RefCountVImpl {};

// src: Symbols for the log lookup and its fallback.
class LogState
{
public:
    Log* GetLog() const
    {
        Log* log = pLog;
        if (!log)
            log = Scaleform_Log_GetGlobalLog();
        return log;
    }

private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Log* pLog;
};

// src: Reasoned partial resource library layout.
class ResourceWeakLib
{
public:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    MemoryHeap* pImageHeap;
};

// src: Symbols for the load state and observed resource library access.
class LoadStates
{
public:
    Log* GetLog() const
    {
        return pLog ? pLog->GetLog() : nullptr;
    }

    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<LogState> pLog;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<ResourceWeakLib> pWeakResourceLib;
};

// src: Symbols for the image loader and resource methods.
class FileTypeConstants
{
public:
    enum FileFormatType {};
};

class Resource
{
public:
    enum ResourceUse
    {
        Use_Bitmap = 1
    };

    void Release();
};

class ImageResource : public Resource
{
public:

};

extern "C" ImageResource* GFx_ImageResource_ctor(void* memory, Render::ImageSource* source,
                                       Resource::ResourceUse use);

class LoaderImpl
{
public:
    static Render::ImageSource* LoadBuiltinImage(File* file, FileTypeConstants::FileFormatType format,
                                                  Resource::ResourceUse use, LoadStates* states,
                                                  Log* log, MemoryHeap* heap);
};

// src: Symbols for StateBag::GetImageCreator and the state lookup.
class StateBag
{
public:
    enum StateType
    {
        State_ImageCreator = 14
    };

    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(StateType type, State* state);
    virtual State* GetStateAddRef(StateType type) const;

    ImageCreator* GetImageCreatorAddRef() const
    {
        return reinterpret_cast<ImageCreator*>(GetStateAddRef(State_ImageCreator));
    }
};

// src: Symbols for the movie data and binding methods.
class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        enum BindState
        {
            BindState_Error = 4,
            BindState_Finished = 0x302
        };

        void SetBindState(unsigned state);
        void UpdateBindingFrame(unsigned frame, unsigned long bytes);
    };

    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    StateBag StateBagImpl;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<BindTaskData> pBindData;
};

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        bool InitImageFileMovieDef(unsigned length, ImageResource* image,
                                   ImageCreator* imageCreator, Log* log, bool bindImage);

        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned long FileLength;
    };

    virtual ~MovieDataDef();
    virtual void UnresolvedVirtual01();
    virtual void UnresolvedVirtual02();
    virtual void UnresolvedVirtual03();
    virtual void UnresolvedVirtual04();
    virtual void UnresolvedVirtual05();
    virtual void UnresolvedVirtual06();
    virtual void UnresolvedVirtual07();
    virtual void UnresolvedVirtual08();
    virtual void UnresolvedVirtual09();
    virtual void UnresolvedVirtual10();
    virtual void UnresolvedVirtual11();
    virtual void UnresolvedVirtual12();
    virtual void UnresolvedVirtual13();
    virtual void UnresolvedVirtual14();
    virtual void UnresolvedVirtual15();
    virtual unsigned GetLoadingFrame() const;

    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<LoadTaskData> pData;
};

// src: Task layout and inherited load state.
class LoaderTask
{
public:
    virtual void Execute() = 0;

    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<LoadStates> pLoadStates;
};

class MovieImageLoadTask : public LoaderTask
{
public:
    virtual void Execute();

private:
    Ptr<MovieDataDef> pDef;
    Ptr<MovieDefImpl> pDefImpl;
    Ptr<File> pImageFile;
    FileTypeConstants::FileFormatType ImageFormat;
    Ptr<ImageResource> pImageRes;
};

// src: PC_PDB_2019 0x14212d410
void MovieImageLoadTask::Execute()
{
    MemoryHeap* imageHeap = pLoadStates->pWeakResourceLib->pImageHeap;
    Log* log = pLoadStates->GetLog();
    Render::ImageSource* imageSource = LoaderImpl::LoadBuiltinImage(
        pImageFile, ImageFormat, Resource::Use_Bitmap, pLoadStates, log, imageHeap);
    if (imageSource)
    {
        const size_t imageResourceSize = 104;  // src: ImageResource heap allocation size.
        void* memory = imageHeap->Alloc(imageResourceSize);
        pImageRes.Pick(memory ? GFx_ImageResource_ctor(memory, imageSource, Resource::Use_Bitmap) : nullptr);
    }

    if (pImageRes)
    {
        bool initialized;
        {
            File* imageFile = pImageFile;
            Log* bindLog = pLoadStates->GetLog();
            Ptr<ImageCreator> creator(pDefImpl->StateBagImpl.GetImageCreatorAddRef());
            ImageResource* resource = pImageRes;
            MovieDataDef* definition = pDef;
            unsigned length = imageFile->GetLength();
            initialized = definition->pData->InitImageFileMovieDef(length, resource, creator,
                                                                 bindLog, true);
        }

        if (initialized)
        {
            const unsigned long fileLength = pDef->pData->FileLength;
            pDefImpl->pBindData->UpdateBindingFrame(pDef->GetLoadingFrame(), fileLength);
            pDefImpl->pBindData->SetBindState(MovieDefImpl::BindTaskData::BindState_Finished);
        }
        else
        {
            pDefImpl->pBindData->SetBindState(MovieDefImpl::BindTaskData::BindState_Error);
            pImageRes.Pick(nullptr);
        }
    }
    else
    {
        pDefImpl->pBindData->SetBindState(MovieDefImpl::BindTaskData::BindState_Error);
    }

    if (imageSource)
        imageSource->Release();
}
}
}
}   // namespace f4m_14212d410

// @f4 0x14212e190
// Scaleform::GFx::LoaderImpl::IsMovieLoaded   gfx_loaderimpl.cpp:475
namespace f4m_14212e1a0 {
namespace Scaleform
{
    typedef uint64_t UPInt;
    typedef int64_t SInt64;

    class MemoryHeap
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const void* pinfo);
        virtual void VirtualSlot11();
        virtual void Free(void* pmemory);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        String();
        String(const char* pdata);
        String(const String& src);

        ~String()
        {
            GetData()->Release();
        }

        DataDesc* GetData() const
        {
            return reinterpret_cast<DataDesc*>(HeapTypeData & ~static_cast<UPInt>(3));
        }

        const char* ToCStr() const
        {
            return GetData()->Data;
        }

        UPInt HeapTypeData;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        volatile int RefCount;
    };

    namespace GFx
    {
        class LoaderImpl;
        class StateBag;
        class MovieDefBindStates;
        class ImageCreator;

        class FileOpener
        {
        public:
            virtual ~FileOpener();
            virtual void OpenFile();
            virtual SInt64 GetFileModifyTime(const char* purl);
        };

        class MovieDefBindStates
        {
        public:
            void* pVtable;
            volatile int RefCount;
            FileOpener* pFileOpener;
        };

        class ResourceKey
        {
        public:
            class KeyInterface
            {
            public:
                virtual void AddRef(const void* hdata);
                virtual void Unused08();
                virtual void Release(const void* hdata);
            };

            ~ResourceKey()
            {
                if (pKeyInterface)
                    pKeyInterface->Release(hKey);
            }

            KeyInterface* pKeyInterface;
            const void* hKey;
        };

        class Resource
        {
        public:
            void Release();
        };

        class ResourceWeakLib
        {
        public:
            Resource* GetResource(const ResourceKey& key);
        };

        class MovieDataDef
        {
        public:
            static ResourceKey CreateMovieFileKey(const char* pfilename, SInt64 modifyTime,
                                                  FileOpener* pfileOpener, ImageCreator* pimageCreator);
        };

        struct URLBuilder
        {
            enum LocationUse
            {
                File_Regular = 0
            };

            struct LocationInfo
            {
                LocationUse Use;
                String FileName;
                String ParentPath;

                LocationInfo(LocationUse use, const String& filename, const String& path)
                    : Use(use), FileName(filename), ParentPath(path)
                {
                }
            };
        };

        class LoadStates : public RefCountVImpl
        {
        public:
            static void* operator new(UPInt size)
            {
                return Scaleform_Memory_pGlobalHeap->Alloc(size, 0);
            }
            static void operator delete(void* pmemory)
            {
                Scaleform_Memory_pGlobalHeap->Free(pmemory);
            }

            LoadStates(LoaderImpl* ploader, StateBag* pstates = 0, MovieDefBindStates* pbindStates = 0);

            void BuildURL(String* pdest, const URLBuilder::LocationInfo& loc) const;
            ImageCreator* GetLoadTimeImageCreator(unsigned int loadConstants) const;

            FileOpener* GetFileOpener() const { return pBindStates->pFileOpener; }
            ResourceWeakLib* GetLib() const { return pWeakResourceLib; }

            MovieDefBindStates* pBindStates;
            void* pLoaderImpl;
            void* pLog;
            void* pParseControl;
            void* pProgressHandler;
            void* pTaskManager;
            void* pJpegSupport;
            void* pZlibSupport;
            void* pLzmaSupport;
            ResourceWeakLib* pWeakResourceLib;
            void* pPNGSupport;
            void* pAS2Support;
            void* pAS3Support;
            void* pImageFileHandlerRegistry;
            void* pRelativePath;
            bool ThreadedLoading;
        };

        template <class C>
        class Ptr
        {
        public:
            Ptr(C& robj) : pObject(&robj) {}
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }
            C* operator->() const { return pObject; }

            C* pObject;
        };

        class LoaderImpl
        {
        public:
            bool IsMovieLoaded(const char* pfilename, unsigned int loadConstants);
        };

        // src: PC_PDB_2019 0x14212e1a0
        bool LoaderImpl::IsMovieLoaded(const char* pfilename, unsigned int loadConstants)
        {
            Ptr<LoadStates> pls = *new LoadStates(this);
            SInt64 modifyTime = 0;
            if (!pls->GetLib())
                return false;
            {
                URLBuilder::LocationInfo loc(URLBuilder::File_Regular, pfilename, "");
                String fileName;
                pls->BuildURL(&fileName, loc);

                ImageCreator* pimageCreator = pls->GetLoadTimeImageCreator(loadConstants);
                FileOpener* pfileOpener = pls->GetFileOpener();
                if (pfileOpener)
                    modifyTime = pfileOpener->GetFileModifyTime(fileName.ToCStr());

                Resource* pres;
                {
                    ResourceKey fileDataKey = MovieDataDef::CreateMovieFileKey(fileName.ToCStr(), modifyTime,
                                                                               pfileOpener, pimageCreator);
                    pres = pls->GetLib()->GetResource(fileDataKey);
                }
                bool loaded = pres != 0;
                if (pres)
                    pres->Release();
                return loaded;
            }
        }
    }
}
}   // namespace f4m_14212e1a0

// @f4 0x14212e5c0
// Scaleform::GFx::LoaderImpl::LoadBuiltinImage   gfx_loaderimpl.cpp:1449
namespace f4m_14212e5d0 {
namespace Scaleform {

class MemoryHeap;

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();

    volatile int RefCount;
};

// A reference-holding pointer.
template <class C>
class Ptr {
public:
    Ptr(const Ptr& src) : pObject(src.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }

    C* pObject;
};

class File {
public:
    virtual ~File();
    virtual const char* GetFilePath();
};

class Log {
public:
    void LogMessage(const char* pfmt, ...);
    void LogError(const char* pfmt, ...);
};

namespace Render {

class ImageSource;
class TextureManager;
class ImageUpdateSync;

enum ImageFileFormat { ImageFile_Unopened, ImageFile_Unknown };

// The arguments of image creation.
struct ImageCreateArgs {
    ImageCreateArgs() : Format(0), pHeap(0), pManager(0), pUpdateSync(0), Use(0) {}

    int Format;
    MemoryHeap* pHeap;
    TextureManager* pManager;
    ImageUpdateSync* pUpdateSync;
    unsigned Use;
};

class ImageFileReader {
public:
    virtual ~ImageFileReader();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual ImageSource* ReadImageSource(File* file, const ImageCreateArgs& args);
};

class ImageFileHandlerRegistry {
public:
    ImageFileReader* GetReader(ImageFileFormat format);

    void* readers[4];
};

} // namespace Render

namespace GFx {

class State : public RefCountVImpl {
public:
    int SType;
};

class ImageFileHandlerRegistry : public State, public Render::ImageFileHandlerRegistry {};

namespace FileTypeConstants {
enum FileFormatType { File_Unopened, File_Unknown };
}

class Resource {
public:
    enum ResourceUse { Use_None };
};

class LoadStates {
public:
    void* vtable;
    int RefCount;
    void* pBindStates;
    void* pLog;
    void* pParseControl;
    void* pProgressHandler;
    void* pTaskManager;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
};

class LoaderImpl {
public:
    static Render::ImageFileFormat FileFormat2RenderImageFile(FileTypeConstants::FileFormatType format);
    static Render::ImageSource* LoadBuiltinImage(File* pfile, FileTypeConstants::FileFormatType format, Resource::ResourceUse use,
                                                 LoadStates* pls, Log* plog, MemoryHeap* pimageHeap);
};

} // namespace GFx
} // namespace Scaleform

// Error messages: no reader for the file's format, and no image file handler registry installed.
extern const char DAT_142eba2a8[];
extern const char DAT_142eba260[];

namespace Scaleform {
namespace GFx {

// Loads an image file of a built-in format through the installed image file readers.  src: PC_PDB_2019 0x14212e5d0
Render::ImageSource* LoaderImpl::LoadBuiltinImage(File* pfile, FileTypeConstants::FileFormatType format, Resource::ResourceUse use,
                                                  LoadStates* pls, Log* plog, MemoryHeap* pimageHeap)
{
    Render::ImageSource* pimageSource = 0;
    const char* pfilePath = pfile->GetFilePath();
    Render::ImageFileFormat ff = FileFormat2RenderImageFile(format);
    if (ff == Render::ImageFile_Unknown) {
        if (plog)
            plog->LogMessage("Default image loader failed to load '%s'", pfilePath);
        return 0;
    }
    Ptr<ImageFileHandlerRegistry> pregistry = pls->pImageFileHandlerRegistry;
    if (pregistry) {
        Render::ImageFileReader* preader = pregistry->GetReader(ff);
        if (!preader) {
            if (plog)
                plog->LogError(DAT_142eba2a8, pfilePath);
        } else {
            Render::ImageCreateArgs args;
            args.pHeap = pimageHeap;
            pimageSource = preader->ReadImageSource(pfile, args);
        }
    } else if (plog) {
        plog->LogError(DAT_142eba260);
    }
    return pimageSource;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14212e5d0

// @f4 0x14212f2b0
// Scaleform::GFx::LoaderImpl::RegisterLoadProcess   gfx_loaderimpl.cpp:539
namespace f4m_14212f2c0 {
// src: PC_PDB_2019 0x14212f2c0
// Scaleform::GFx::LoaderImpl::RegisterLoadProcess
// ?RegisterLoadProcess@LoaderImpl@GFx@Scaleform@@QEAAXPEAVLoaderTask@23@@Z

struct LoadProcessNode
{
    LoadProcessNode* next;   // +0
    LoadProcessNode* prev;   // +8
};  // size 0x10 (list sentinel); allocated nodes are 0x18 with ptask at +0x10

struct LoadProcessNodeFull
{
    LoadProcessNode links;   // +0
    void* ptask;             // +0x10
};  // size 0x18

struct CritGuard {
    CRITICAL_SECTION* p;
    CritGuard(CRITICAL_SECTION* p): p(p) { EnterCriticalSection(p); }
    ~CritGuard() { LeaveCriticalSection(p); }
};
struct AllocVTable
{
    void* pad[10];
    void* (*allocate)(void* alloc, size_t size, unsigned int flags);
};
struct Allocator
{
    AllocVTable* vtbl;
};
extern "C" { extern Allocator* Scaleform_Memory_pGlobalHeap; }

namespace Scaleform { namespace GFx {

class LoaderTask;

class LoaderImpl
{
public:
    void RegisterLoadProcess(LoaderTask* ptask);

private:
    char pad0[0x30];
    LoadProcessNode LoadProcesses;      // +0x30
    CRITICAL_SECTION LoadProcessesLock; // +0x40
};

void LoaderImpl::RegisterLoadProcess(LoaderTask* ptask)
{
    CritGuard guard(&LoadProcessesLock);

    Allocator* alloc = Scaleform_Memory_pGlobalHeap;
    LoadProcessNodeFull* raw = (LoadProcessNodeFull*)alloc->vtbl->allocate(alloc, 0x18, 0);
    LoadProcessNodeFull* node = raw;
    if (raw)
        raw->ptask = ptask;
    else
        node = 0;

    LoadProcessNode* head = &LoadProcesses;
    node->links.next = head->next;
    node->links.prev = head;
    head->next->prev = &node->links;
    head->next = &node->links;

}

} } // namespace Scaleform::GFx
}   // namespace f4m_14212f2c0

// @f4 0x14212f8d0
// Scaleform::GFx::LoaderImpl::UnRegisterLoadProcess   gfx_loaderimpl.cpp:547
namespace f4m_14212f8e0 {
typedef struct _CRITICAL_SECTION_X { void* opaque[5]; } CRITICAL_SECTION_X;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_X*);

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

class Lock
{
public:
    class Locker
    {
    public:
        Locker(Lock* l) : pLock(l) { EnterCriticalSection(&l->cs); }
        ~Locker() { LeaveCriticalSection(&pLock->cs); }
        Lock* pLock;
    };
    CRITICAL_SECTION_X cs;
};

namespace GFx {

class LoaderTask;

struct LoadProcessList
{
    struct LoadProcessNode* pPrev;
    struct LoadProcessNode* pNext;
};

struct LoadProcessNode : LoadProcessList
{
    LoaderTask* pTask;
};

class LoaderImpl
{
public:
    void UnRegisterLoadProcess(LoaderTask* ptask);

    char pad[0x30];
    LoadProcessList LoadProcesses;      // 0x30 (root)
    Lock LoadProcessesLock;             // 0x40
};

// src: PC_PDB_2019 0x14212f8e0
void LoaderImpl::UnRegisterLoadProcess(LoaderTask* ptask)
{
    Lock::Locker locker(&LoadProcessesLock);
    for (LoadProcessNode* n = LoadProcesses.pNext; n != (LoadProcessNode*)&LoadProcesses; n = n->pNext)
    {
        if (n->pTask == ptask)
        {
            n->pPrev->pNext = n->pNext;
            n->pNext->pPrev = n->pPrev;
            GlobalHeap::get().Free(n);
            break;
        }
    }
}

} }
}   // namespace f4m_14212f8e0
