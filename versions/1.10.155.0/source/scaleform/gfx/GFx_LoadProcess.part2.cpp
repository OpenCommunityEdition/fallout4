#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <windows.h>

// @f4 0x1422002a0
// Scaleform::GFx::ImageResource::ImageResource   gfx_imageresource.h:118
namespace f4m_1422002b0 {
// Scaleform::GFx::Resource vftable
extern const void* const DAT_142eafc20[];
// Scaleform::GFx::ImageResource vftable
extern const void* const DAT_142eb02b0[];
// Scaleform::GFx::ImageResource::ImageDelegate vftable
extern const void* const DAT_142eb01e0[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
        AtomicInt& operator=(T v)
        {
            this->Value = v;
            return *this;
        }
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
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

    namespace Render
    {
        class Texture;
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Image : public ImageBase
        {
        public:
            Image() : pUpdateSync(0), pInverseMatrix(0) {}
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };
    }

    namespace GFx
    {
        class ResourceLib;

        class ResourceKey
        {
        public:
            ResourceKey();
            ResourceKey& operator=(const ResourceKey& src);

            void* pKeyInterface;
            void* hKeyData;
        };

        // Stand-in without virtuals: the game's Resource vftable (DAT_142eafc20) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            enum ResourceUse
            {
                Use_None = 0
            };

            Resource() : vfptr(DAT_142eafc20)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class ImageResource : public Resource
        {
        public:
            // The game's ImageDelegate vftable (DAT_142eb01e0) has no symbol-map name,
            // so its ctor stores it by hand.
            class __declspec(novtable) ImageDelegate : public Render::Image
            {
            public:
                ImageDelegate() { *reinterpret_cast<const void* const**>(this) = DAT_142eb01e0; }

                Ptr<Render::Image> pImage;
            };

            ImageResource(Render::Image* pimage, const ResourceKey& key, ResourceUse use);

            Render::ImageBase* pImage;
            ImageDelegate Delegate;
            ResourceKey Key;
            ResourceUse UseType;
        };

        // src: PC_PDB_2019 0x1422002b0
        ImageResource::ImageResource(Render::Image* pimage, const ResourceKey& key, ResourceUse use) : pImage((vfptr = DAT_142eb02b0, (Render::ImageBase*)0))
        {
            if (pImage && pImage != &Delegate)
                pImage->Release();
            Delegate.pImage = pimage;
            pImage = &Delegate;
            Key = key;
            UseType = use;
        }
    }
}
}   // namespace f4m_1422002b0

// @f4 0x1422003d0
// Scaleform::GFx::LoadProcess::LoadProcess   gfx_loadprocess.cpp:197
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1422003e0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::LoadProcess vftables (LoaderTask part, LogBase part; no symbol-map names)
extern const void* const DAT_142ecaa78[];
extern const void* const DAT_142ecaa90[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned short UInt16;

    class MemoryHeap;
    class File;
    class Log;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountVImpl
    {
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T, int SID, class P>
    class Array
    {
    public:
        Array() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <int A, int B, int C>
    struct ArrayConstPolicy
    {
    };

    namespace Render
    {
        namespace JPEG
        {
            class TablesHeader : public RefCountBase<TablesHeader, 2>
            {
            };
        }
    }

    namespace GFx
    {
        class State : public RefCountBase<State, 2>
        {
        public:
            unsigned SType;
        };

        class ParseControl : public State
        {
        public:
            unsigned GetParseFlags() const { return ParseFlags; }

            unsigned ParseFlags;
        };

        class LoadStates : public RefCountBase<LoadStates, 2>
        {
        public:
            void* pBindStates;
            void* pLog;
            Ptr<ParseControl> pParseControl;
        };

        class Task : public RefCountBase<Task, 2>
        {
        public:
            enum TaskId
            {
                Id_MovieDataLoad = 0x20001
            };

            TaskId ThreadingType;
        };

        class SF_NOVTABLE LoaderTask : public Task
        {
        public:
            LoaderTask(LoadStates* pls, TaskId id);

            Ptr<LoadStates> pLoadStates;
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        class ParseControl;

        class Stream
        {
        public:
            Stream(File* pinput, MemoryHeap* pheap, Log* plog, ParseControl* pparseControl);

            char Data[0x280];
        };

        class MovieHeaderData
        {
        public:
            MovieHeaderData();

            char Data[128];
        };

        struct __declspec(align(16)) SWFProcessInfo
        {
            SWFProcessInfo(MemoryHeap* pheap) : Stream(0, pheap, 0, 0), FileAttributes(0) {}

            GFx::Stream Stream;
            MovieHeaderData Header;
            UInt16 FileAttributes;
            char Pad[14];
        };

        class MovieBindProcess : public RefCountBase<MovieBindProcess, 2>
        {
        };
        class TempBindData;
        class ImportData;
        class ResourceDataNode;
        class FontDataUseNode;
        class TimelineIODef;
        class ExecuteTag;

        class MovieDataDef
        {
        public:
            class LoadTaskData : public RefCountBase<LoadTaskData, 2>
            {
            public:
                char Pad[0x28];
                MemoryHeap* pHeap;
            };

            char Pad[0x40];
            Ptr<LoadTaskData> pData;
        };

        class SF_NOVTABLE LoadProcess : public LoaderTask, public LogBase<LoadProcess>
        {
        public:
            enum LoadStateType
            {
                LS_LoadingRoot,
                LS_LoadingSprite,
                LS_LoadFinished,
                LS_LoadCanceled,
                LS_LoadError
            };

            LoadProcess(MovieDataDef* pdataDef, LoadStates* pstates, unsigned loadFlags);

            unsigned ParseFlags;
            Ptr<MovieBindProcess> pBindProcess;
            Ptr<MovieDataDef::LoadTaskData> pLoadData;
            MovieDataDef* pDataDef_Unsafe;
            SWFProcessInfo ProcessInfo;
            Ptr<Render::JPEG::TablesHeader> pJpegTables;
            unsigned LoadFlags;
            unsigned ImportIndex;
            TempBindData* pTempBindData;
            unsigned ImportDataCount;
            unsigned ResourceDataCount;
            unsigned FontDataCount;
            ImportData* pImportDataLast;
            ImportData* pImportData;
            ResourceDataNode* pResourceData;
            ResourceDataNode* pResourceDataLast;
            FontDataUseNode* pFontData;
            FontDataUseNode* pFontDataLast;
            LoadStateType LoadState;
            TimelineIODef* pTimelineDef;
            Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, 0> > FrameTags[2];
            Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, 0> > InitActionTags;
            unsigned ASInitActionTagsNum;
            Stream* pAltStream;
        };

        // src: PC_PDB_2019 0x1422003e0
        LoadProcess::LoadProcess(MovieDataDef* pdataDef, LoadStates* pstates, unsigned loadFlags)
            : LoaderTask(pstates, Id_MovieDataLoad),
              pBindProcess((*reinterpret_cast<const void* const**>(static_cast<LoaderTask*>(this)) = DAT_142ecaa78, *reinterpret_cast<const void* const**>(static_cast<LogBase<LoadProcess>*>(this)) = DAT_142ecaa90, Ptr<MovieBindProcess>())),
              ProcessInfo(pdataDef->pData->pHeap)
        {
            ParseFlags = pstates->pParseControl ? pstates->pParseControl->GetParseFlags() : 0;
            pLoadData = pdataDef->pData;
            pDataDef_Unsafe = pdataDef;
            pTimelineDef = 0;
            LoadFlags = loadFlags;
            LoadState = LS_LoadingRoot;
            ImportIndex = 0;
            ImportDataCount = 0;
            ResourceDataCount = 0;
            FontDataCount = 0;
            pImportData = pImportDataLast = 0;
            pResourceData = pResourceDataLast = 0;
            pFontData = pFontDataLast = 0;
            pAltStream = 0;
            pTempBindData = 0;
            ASInitActionTagsNum = 0;
        }
    }
}
}   // namespace f4m_1422003e0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142200560
// Scaleform::GFx::LoadStates::LoadStates   gfx_loadprocess.cpp:44
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142200570 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::LoadStates vftable (no symbol-map name)
extern const void* const DAT_142ecaa60[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }
        Ptr& operator=(C* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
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

        C* pObject;
    };

    class String
    {
    public:
        String();
        ~String();

        void* pData;
    };

    template <class T, int SID = 2>
    class Array
    {
    public:
        Array() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    namespace GFx
    {
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_ImageFileHandlerRegistry = 15,
                State_ParseControl = 16,
                State_ProgressHandler = 17,
                State_TaskManager = 24,
                State_ZlibSupport = 29,
                State_AS3Support = 39
            };
        };

        class LogState : public State {};
        class ParseControl : public State {};
        class ProgressHandler : public State {};
        class TaskManager : public State {};
        class ImageFileHandlerRegistry : public State {};
        class ZlibSupportBase : public State {};
        class ASSupport : public State {};
        class ResourceWeakLib : public RefCountBase<ResourceWeakLib, 2> {};
        class MovieDefImpl;

        class SF_NOVTABLE StateBag
        {
        public:
            virtual ~StateBag();
            virtual void vf08();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            Ptr<LogState> GetLogState() const;
            Ptr<ParseControl> GetParseControl() const { return *(ParseControl*)GetStateAddRef(State::State_ParseControl); }
            Ptr<ProgressHandler> GetProgressHandler() const { return *(ProgressHandler*)GetStateAddRef(State::State_ProgressHandler); }
            Ptr<TaskManager> GetTaskManager() const { return *(TaskManager*)GetStateAddRef(State::State_TaskManager); }
            Ptr<ImageFileHandlerRegistry> GetImageFileHandlerRegistry() const { return *(ImageFileHandlerRegistry*)GetStateAddRef(State::State_ImageFileHandlerRegistry); }
            Ptr<ZlibSupportBase> GetZlibSupport() const { return *(ZlibSupportBase*)GetStateAddRef(State::State_ZlibSupport); }
            Ptr<ASSupport> GetAS3Support() const { return *(ASSupport*)GetStateAddRef(State::State_AS3Support); }
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        class SF_NOVTABLE LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
        {
        public:
            ResourceWeakLib* GetWeakResourceLib() const { return pWeakResourceLib.pObject; }

            void* pStateBag;
            Ptr<ResourceWeakLib> pWeakResourceLib;
        };

        class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
        {
        public:
            MovieDefBindStates(MovieDefBindStates* pother);
            MovieDefBindStates(StateBag* pstates);

            char Data[64];
        };

        class SF_NOVTABLE LoadStates : public RefCountBase<LoadStates, 2>
        {
        public:
            LoadStates(LoaderImpl* pimpl, StateBag* pstates, MovieDefBindStates* pbindStates);

            Ptr<MovieDefBindStates> pBindStates;
            Ptr<LogState> pLog;
            Ptr<ParseControl> pParseControl;
            Ptr<ProgressHandler> pProgressHandler;
            Ptr<TaskManager> pTaskManager;
            Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
            Ptr<ZlibSupportBase> pZlibSupport;
            Ptr<ASSupport> pAS2Support;
            Ptr<ASSupport> pAS3Support;
            Ptr<ResourceWeakLib> pWeakResourceLib;
            Ptr<LoaderImpl> pLoaderImpl;
            String RelativePath;
            bool ThreadedLoading;
            Array<Ptr<MovieDefImpl> > SubstituteFontMovieDefs;
        };

        // src: PC_PDB_2019 0x142200570
        LoadStates::LoadStates(LoaderImpl* pimpl, StateBag* pstates, MovieDefBindStates* pbindStates)
            : RefCountBase<LoadStates, 2>(DAT_142ecaa60), ThreadedLoading(false)
        {
            pLoaderImpl = pimpl;
            pWeakResourceLib = pimpl->GetWeakResourceLib();
            if (!pstates)
                pstates = pimpl;
            pBindStates = *(pbindStates ? new MovieDefBindStates(pbindStates) : new MovieDefBindStates(pstates));
            pLog = pstates->GetLogState();
            pParseControl = pstates->GetParseControl();
            pProgressHandler = pstates->GetProgressHandler();
            pTaskManager = pstates->GetTaskManager();
            pImageFileHandlerRegistry = pstates->GetImageFileHandlerRegistry();
            pZlibSupport = pstates->GetZlibSupport();
            pAS3Support = pstates->GetAS3Support();
        }
    }
}
}   // namespace f4m_142200570
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142201f50
// Scaleform::GFx::LoadProcess::AddDataResource   gfx_loadprocess.cpp:372
namespace f4m_142201f60 {
// src: PC_PDB_2019 0x142201f60 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, virtual slots, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member and Store_Release; volatile as the PDB declares it)
    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        // a volatile store is a release store under MSVC
        void Store_Release(T newValue) { Value = newValue; }

        volatile T Value;
    };

    // src: PDB 1.10.155 (base, constructor, conversion)
    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    public:
        AtomicPtr() : AtomicValueBase<T*>() { this->Value = 0; }

        operator T*() const { return this->Value; }
    };

    // the library declares this helper forced-inline
    template <class T>
    __forceinline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (member, constructors)
        class ResourceId
        {
        public:
            ResourceId(const ResourceId& other) : Id(other.Id) {}

            unsigned long Id;
        };

        // src: PDB 1.10.155 (members, HandleType, GetBindIndex)
        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer = 0,
                RH_Index = 1
            };

            ~ResourceHandle();

            unsigned int GetBindIndex() const { return BindIndex; }

            HandleType HType;
            uint8_t unknown004[0x4];
            union
            {
                unsigned int BindIndex;
                uint64_t unknown008[0x1];
            };
        };

        // src: PDB 1.10.155 (members, constructors, assignment, interface slots)
        class ResourceData
        {
        public:
            class DataInterface
            {
            public:
                virtual ~DataInterface();
                virtual void AddRef(void* handle);
                virtual void Release(void* handle);
            };

            ResourceData()
            {
                pInterface = 0;
                hData = 0;
            }

            ResourceData& operator=(const ResourceData& other)
            {
                if (other.pInterface)
                {
                    other.pInterface->AddRef(other.hData);
                }
                if (pInterface)
                {
                    pInterface->Release(hData);
                }
                pInterface = other.pInterface;
                hData = other.hData;
                return *this;
            }

            DataInterface* pInterface;
            void* hData;
        };

        // src: PDB 1.10.155 (members)
        struct ResourceDataNode
        {
            ResourceData Data;
            unsigned int BindIndex;
            AtomicPtr<ResourceDataNode> pNext;
        };

        // src: PDB 1.10.155 (members, OverflowAlloc)
        class DataAllocator
        {
        public:
            // rounds the request up to pointer size and takes it from the current block when it fits
            void* Alloc(size_t size)
            {
                size = (size + (sizeof(void*) - 1)) & ~(sizeof(void*) - 1);
                if (size <= BytesLeft)
                {
                    void* block = pCurrent;
                    pCurrent += size;
                    BytesLeft -= size;
                    return block;
                }
                return OverflowAlloc(size);
            }

            uint8_t* pCurrent;
            size_t BytesLeft;
            uint8_t unknown010[0x10];

        private:
            void* OverflowAlloc(size_t size);
        };

        class MovieDataDef
        {
        public:
            // src: PDB 1.10.155 (members)
            struct DefBindingData
            {
                uint8_t unknown000[0x30];
                AtomicPtr<ResourceDataNode> pResourceNodes;
                ResourceDataNode* pResourceNodesLast;
            };

            // src: PDB 1.10.155 (members, AddNewResourceHandle, AllocMovieDefClass)
            class LoadTaskData
            {
            public:
                ResourceHandle AddNewResourceHandle(ResourceId rid);

                template <class T>
                T* AllocMovieDefClass()
                {
                    return Construct<T>(TagMemAllocator.Alloc(sizeof(T)));
                }

                uint8_t unknown000[0x10];
                DataAllocator TagMemAllocator;
                uint8_t unknown030[0xd0];
                DefBindingData BindData;
            };
        };

        // src: PDB 1.10.155 (members, AddDataResource)
        class LoadProcess
        {
        public:
            ResourceHandle AddDataResource(ResourceId rid, const ResourceData& resData);

            uint8_t unknown000[0x38];
            MovieDataDef::LoadTaskData* pLoadData;
            uint8_t unknown040[0x33c];
            unsigned int ResourceDataCount;
            uint8_t unknown380[0x18];
            ResourceDataNode* pResourceData;
        };

        // src: PC_PDB_2019 0x142201f60
        ResourceHandle LoadProcess::AddDataResource(ResourceId rid, const ResourceData& resData)
        {
            ResourceHandle handle = pLoadData->AddNewResourceHandle(rid);
            MovieDataDef::DefBindingData& binding = pLoadData->BindData;

            ResourceDataNode* node = pLoadData->AllocMovieDefClass<ResourceDataNode>();
            if (node)
            {
                node->Data = resData;
                node->BindIndex = handle.GetBindIndex();

                // the first node of this load starts the local list
                if (!pResourceData)
                {
                    pResourceData = node;
                }

                // append to the end of the shared list
                if (!binding.pResourceNodes)
                {
                    binding.pResourceNodes.Store_Release(node);
                }
                else
                {
                    binding.pResourceNodesLast->pNext.Store_Release(node);
                }
                binding.pResourceNodesLast = node;

                ResourceDataCount++;
            }
            return handle;
        }
    }
}
}   // namespace f4m_142201f60

// @f4 0x142202060
// Scaleform::GFx::LoadProcess::AddFontDataResource   gfx_loadprocess.cpp:402
namespace f4m_142202070 {
// src: PC_PDB_2019 0x142202070 (function name, parameter names, the local resData)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; gaps and unnamed virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class)
    class MemoryHeap;

    // src: PDB 1.10.155 (member and Store_Release; volatile as the PDB declares it)
    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        // a volatile store is a release store under MSVC
        void Store_Release(T val) { Value = val; }

        volatile T Value;
    };

    // src: PDB 1.10.155 (base, constructor, conversion)
    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    public:
        AtomicPtr() : AtomicValueBase<T*>() { this->Value = 0; }

        operator T*() const { return this->Value; }
    };

    template <class T>
    T* Construct(void* p)
    {
        return ::new (p) T();
    }

    // src: PDB 1.10.155 (classes RefCountImplCore, RefCountImpl, RefCountBaseStatImpl, RefCountBase)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        virtual ~RefCountImpl();

        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template RefCountBaseStatImpl)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    // src: PDB 1.10.155 (class template RefCountBase)
    template <class OwnerT, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    public:
        virtual ~RefCountBase();
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer; the pointer assignment, operator->)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Obj* operator->() const { return pObject; }

        const Ptr<Obj>& operator=(Obj* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }

        Obj* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class Font: size 0x38, the base and the fields behind it)
        class Font : public RefCountBase<Font, 75>
        {
        public:
            virtual ~Font();

            uint8_t unknown010[0x28];
        };
    }

    namespace GFx
    {
        class LoadStates;
        class ResourceBindData;

        // src: PDB 1.10.155 (member, constructors, assignment)
        class ResourceId
        {
        public:
            ResourceId() : Id(0x40000) {} // the literal is the game's default value; the PDB lists no enumerator for it
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            ResourceId operator=(const ResourceId& src)
            {
                Id = src.Id;
                return *this;
            }

            unsigned long Id;
        };

        // src: PDB 1.10.155 (members, HandleType, GetBindIndex)
        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer = 0,
                RH_Index = 1
            };

            ~ResourceHandle();

            unsigned int GetBindIndex() const { return BindIndex; }

            HandleType HType;
            uint8_t unknown004[0x4];
            union
            {
                unsigned int BindIndex;
                uint64_t unknown008[0x1];
            };
        };

        // src: PDB 1.10.155 (members, constructors, destructor, interface slots)
        class ResourceData
        {
        public:
            class DataInterface
            {
            public:
                virtual ~DataInterface();
                virtual void AddRef(void* handle);
                virtual void Release(void* handle);
                virtual bool CreateResource(void* handle, ResourceBindData* pbindData, LoadStates* pls, MemoryHeap* pheap) const = 0;
            };

            ResourceData()
            {
                pInterface = 0;
                hData = 0;
            }

            ResourceData(DataInterface* pki, void* hk)
            {
                if (pki)
                {
                    pki->AddRef(hk);
                }
                pInterface = pki;
                hData = hk;
            }

            ~ResourceData()
            {
                if (pInterface)
                {
                    pInterface->Release(hData);
                }
            }

            ResourceData& operator=(const ResourceData& src)
            {
                if (src.pInterface)
                {
                    src.pInterface->AddRef(src.hData);
                }
                if (pInterface)
                {
                    pInterface->Release(hData);
                }
                pInterface = src.pInterface;
                hData = src.hData;
                return *this;
            }

            DataInterface* pInterface;
            void* hData;
        };

        // src: PDB 1.10.155 (base, CreateResource)
        class FontResourceCreator : public ResourceData::DataInterface
        {
        public:
            virtual bool CreateResource(void* handle, ResourceBindData* pbindData, LoadStates* pls, MemoryHeap* pheap) const;
        };

        // src: PDB 1.10.155 (members)
        struct ResourceDataNode
        {
            ResourceData Data;
            unsigned int BindIndex;
            AtomicPtr<ResourceDataNode> pNext;
        };

        // src: PDB 1.10.155 (members, constructor)
        struct FontDataUseNode
        {
            FontDataUseNode() : BindIndex(0) {}

            ResourceId Id;
            Ptr<Render::Font> pFontData;
            unsigned int BindIndex;
            AtomicPtr<FontDataUseNode> pNext;
        };

        // src: PDB 1.10.155 (members, OverflowAlloc)
        class DataAllocator
        {
        public:
            // rounds the request up to pointer size and takes it from the current block when it fits
            void* Alloc(size_t bytes)
            {
                bytes = (bytes + (sizeof(void*) - 1)) & ~(sizeof(void*) - 1);
                if (bytes <= BytesLeft)
                {
                    void* block = pCurrent;
                    pCurrent += bytes;
                    BytesLeft -= bytes;
                    return block;
                }
                return OverflowAlloc(bytes);
            }

            uint8_t* pCurrent;
            size_t BytesLeft;
            uint8_t unknown010[0x10];

        private:
            void* OverflowAlloc(size_t bytes);
        };

        // src: PDB 1.10.155 (class MovieDataDef)
        class MovieDataDef
        {
        public:
            // src: PDB 1.10.155 (members)
            struct DefBindingData
            {
                uint8_t unknown000[0x20];
                AtomicPtr<FontDataUseNode> pFonts;
                FontDataUseNode* pFontsLast;
                AtomicPtr<ResourceDataNode> pResourceNodes;
                ResourceDataNode* pResourceNodesLast;
            };

            // src: PDB 1.10.155 (class, base, member TagMemAllocator); the path allocator pointer behind it is one gap
            class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
            {
            public:
                DataAllocator TagMemAllocator;
                uint8_t unknown030[0x8];
            };

            // src: PDB 1.10.155 (class, base, members BindData, AddNewResourceHandle, AllocMovieDefClass)
            class LoadTaskData : public LoadTaskDataBase
            {
            public:
                ResourceHandle AddNewResourceHandle(ResourceId rid);

                template <class T>
                T* AllocMovieDefClass()
                {
                    return Construct<T>(TagMemAllocator.Alloc(sizeof(T)));
                }

                uint8_t unknown038[0xc8];
                DefBindingData BindData;
            };
        };

        // src: PDB 1.10.155 (members, AddDataResource)
        class LoadProcess
        {
        public:
            ResourceHandle AddDataResource(ResourceId rid, const ResourceData& resData);
            ResourceHandle AddFontDataResource(ResourceId rid, Render::Font* pfontData);

            uint8_t unknown000[0x38];
            Ptr<MovieDataDef::LoadTaskData> pLoadData;
            uint8_t unknown040[0x33c];
            unsigned int ResourceDataCount;
            unsigned int FontDataCount;
            uint8_t unknown384[0x14];
            ResourceDataNode* pResourceData;
            uint8_t unknown3a0[0x8];
            FontDataUseNode* pFontData;
        };

        // src: PC_PDB_2019 0x142201f60
        // @f4-second-body 0x142201f60
        ResourceHandle LoadProcess::AddDataResource(ResourceId rid, const ResourceData& resData)
        {
            ResourceHandle handle = pLoadData->AddNewResourceHandle(rid);
            MovieDataDef::DefBindingData& binding = pLoadData->BindData;

            ResourceDataNode* node = pLoadData->AllocMovieDefClass<ResourceDataNode>();
            if (node)
            {
                node->Data = resData;
                node->BindIndex = handle.GetBindIndex();

                // the first node of this load starts the local list
                if (!pResourceData)
                {
                    pResourceData = node;
                }

                // append to the end of the shared list
                if (!binding.pResourceNodes)
                {
                    binding.pResourceNodes.Store_Release(node);
                }
                else
                {
                    binding.pResourceNodesLast->pNext.Store_Release(node);
                }
                binding.pResourceNodesLast = node;

                ResourceDataCount++;
            }
            return handle;
        }

        // static_inst (src: PDB 1.10.155), the font resource creator's one static instance, which the shared map does not name:
        // read through its placeholder at its single use, after the human form was tried first
        extern FontResourceCreator static_inst_f;

        // src: PC_PDB_2019 0x142202070
        ResourceHandle LoadProcess::AddFontDataResource(ResourceId rid, Render::Font* pfontData)
        {
            ResourceData resData(&static_inst_f, pfontData);
            ResourceHandle handle = AddDataResource(rid, resData);

            FontDataUseNode* fontNode = pLoadData->AllocMovieDefClass<FontDataUseNode>();
            if (fontNode)
            {
                MovieDataDef::DefBindingData& binding = pLoadData->BindData;

                fontNode->Id = rid;
                fontNode->pFontData = pfontData;
                fontNode->BindIndex = handle.GetBindIndex();

                // the first node of this load starts the local list
                if (!pFontData)
                {
                    pFontData = fontNode;
                }

                // append to the end of the shared list
                if (!binding.pFonts)
                {
                    binding.pFonts.Store_Release(fontNode);
                }
                else
                {
                    binding.pFontsLast->pNext.Store_Release(fontNode);
                }
                binding.pFontsLast = fontNode;

                FontDataCount++;
            }
            return handle;
        }
    }
}
}   // namespace f4m_142202070

// @f4 0x1422021b0
// Scaleform::GFx::LoadProcess::AddImageResource   gfx_loadprocess.cpp:457
namespace f4m_1422021c0 {
namespace Scaleform
{
    class AllocInfo;
    class MemoryHeap;
}

// src: PC_PDB_2019 0x1422021c0 (function name, class names)
// src: PDB 1.10.155 (parameter and local names, members, layouts, slots, enumerators)
namespace Scaleform
{
    class AllocInfo;
    class String;
    class SysAllocPaged;

    // src: PDB 1.10.155 (class and its slots up to Free)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(unsigned __int64 arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(unsigned __int64 arena) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64 arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(unsigned __int64 limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info) = 0;
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, unsigned __int64 newSize) = 0;
        virtual void Free(void* memory) = 0;

        uint8_t unknown008[0xc0];
    };

    // src: PDB 1.10.155 (operator new and delete in a heap)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(unsigned __int64 size, MemoryHeap* heap) { return heap->Alloc(size, (const AllocInfo*)0); }
        static void operator delete(void* memory, MemoryHeap* heap) { heap->Free(memory); }
    };

    // src: PDB 1.10.155 (member, the destructor)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (AddRef, Release)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (virtual AddRef, Release)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        virtual void AddRef();
        virtual void Release();
    };

    // src: PDB 1.10.155 (class Memory, the global heap pointer)
    class Memory
    {
    public:
        static MemoryHeap* pGlobalHeap;
    };

    // src: PDB 1.10.155 (base, the plain class operator delete)
    template <class TBaseImpl, int Id>
    class RefCountBaseStatImpl : public TBaseImpl
    {
    public:
        static void operator delete(void* p) { Memory::pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (base)
    template <class TImpl, int Id>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Id>
    {
    };


    // src: PDB 1.10.155 (member and Store_Release; volatile as the PDB declares it)
    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        // a volatile store is a release store under MSVC
        void Store_Release(T newValue) { Value = newValue; }

        volatile T Value;
    };

    // src: PDB 1.10.155 (base, constructor, conversion)
    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    public:
        AtomicPtr() : AtomicValueBase<T*>() { this->Value = 0; }

        operator T*() const { return this->Value; }
    };

    // src: PDB 1.10.155 (placement-construction helper)
    // the library declares this helper forced-inline
    template <class T>
    __forceinline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    // src: PDB 1.10.155 (member, the reference constructor, the destructor, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

    private:
        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (partial stand-in: the size and the reference-counted layout only)
        class TextureManager : public RefCountImpl
        {
        public:
            uint8_t unknown010[0xa0];
        };

        // src: PDB 1.10.155 (base)
        class ImageBase : public NewOverrideBase<2>, public RefCountVImpl
        {
        };

        // src: PDB 1.10.155 (base, virtual Release through the base)
        class Image : public ImageBase
        {
        public:
            uint8_t unknown010[0x18];
        };

        // src: PDB 1.10.155 (base)
        class ImageSource : public ImageBase
        {
        };

        // src: PDB 1.10.155 (base, member, constructor)
        class WrapperImageSource : public ImageSource
        {
        public:
            WrapperImageSource(Image* pimage);

            Ptr<Image> pDelegate;   // 10
        };
    }

    namespace GFx
    {
        class FileOpener;
        class Log;
        class Movie;
        class MovieBindProcess;
        class URLBuilder;
        class ResourceBindData;
        class ImageFileHandlerRegistry;
        class LoadStates;
        struct ImageCreateExportInfo;

        // src: PDB 1.10.155 (member, copy constructor)
        class ResourceId
        {
        public:
            ResourceId(const ResourceId& other) : Id(other.Id) {}

            unsigned long Id;
        };

        // src: PDB 1.10.155 (ResourceUse, members, AddRef, Release)
        class Resource : public NewOverrideBase<2>
        {
        public:
            enum ResourceUse
            {
                Use_None = 0,
                Use_Bitmap = 1,
                Use_Gradient = 2,
                Use_FontTexture = 3,
                Use_SoundSample = 4,
                Use_TypeCode_Mask = 0xff
            };

            virtual ~Resource();

            void AddRef();
            void Release();

            int RefCount;
            uint8_t unknown00c[0x4];
            void* pLib;
        };

        // src: PDB 1.10.155 (base, constructor)
        class ImageResource : public Resource
        {
        public:
            ImageResource(Render::Image* pimage, ResourceUse use);

            uint8_t unknown018[0x50];
        };

        // src: PDB 1.10.155 (HandleType, members, the destructor)
        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer = 0,
                RH_Index = 1
            };

            ~ResourceHandle()
            {
                if (HType == RH_Pointer && pResource)
                    pResource->Release();
            }

            unsigned int GetBindIndex() const { return BindIndex; }

            HandleType HType;
            unsigned int unknown004;
            union
            {
                unsigned int BindIndex;
                Resource* pResource;
            };
        };

        // src: PDB 1.10.155 (members, the constructors, the destructor)
        class ResourceData
        {
        public:
            class DataInterface
            {
            public:
                virtual ~DataInterface() {}
                virtual void AddRef(void* hdata);
                virtual void Release(void* hdata);
                virtual bool CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* pls,
                                            MemoryHeap* pbindHeap) const = 0;
            };

            ResourceData() : pInterface(0), hData(0) {}

            ResourceData(DataInterface* pki, void* hk)
            {
                if (pki)
                    pki->AddRef(hk);
                pInterface = pki;
                hData = hk;
            }

            ~ResourceData()
            {
                if (pInterface)
                    pInterface->Release(hData);
            }

            ResourceData& operator=(const ResourceData& src)
            {
                if (src.pInterface)
                {
                    src.pInterface->AddRef(src.hData);
                }
                if (pInterface)
                {
                    pInterface->Release(hData);
                }
                pInterface = src.pInterface;
                hData = src.hData;
                return *this;
            }

            DataInterface* pInterface;
            void* hData;
        };

        // src: PDB 1.10.155 (members)
        struct ResourceDataNode
        {
            ResourceData Data;
            unsigned int BindIndex;
            AtomicPtr<ResourceDataNode> pNext;
        };

        // src: PDB 1.10.155 (members, OverflowAlloc)
        class DataAllocator
        {
        public:
            // rounds the request up to pointer size and takes it from the current block when it fits
            void* Alloc(size_t bytes)
            {
                bytes = (bytes + (sizeof(void*) - 1)) & ~(sizeof(void*) - 1);
                if (bytes <= BytesLeft)
                {
                    void* block = pCurrent;
                    pCurrent += bytes;
                    BytesLeft -= bytes;
                    return block;
                }
                return OverflowAlloc(bytes);
            }

            uint8_t* pCurrent;
            size_t BytesLeft;
            uint8_t unknown010[0x10];

        private:
            void* OverflowAlloc(size_t size);
        };

        // src: PDB 1.10.155 (CreateType, members, constructor)
        class ImageCreateInfo
        {
        public:
            enum CreateType
            {
                Create_Protocol = 0,
                Create_FileImage = 1,
                Create_ExportImage = 2,
                Create_SourceImage = 3
            };

            ImageCreateInfo(CreateType type, MemoryHeap* heap, unsigned int imageUse,
                                          Resource::ResourceUse resourceUse)
                : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse), pLog(0), pFileOpener(0),
                  pIFHRegistry(0), pMovie(0)
            {
            }

            CreateType Type;
            MemoryHeap* pHeap;
            unsigned int Use;
            Resource::ResourceUse RUse;
            Log* pLog;
            FileOpener* pFileOpener;
            ImageFileHandlerRegistry* pIFHRegistry;
            Movie* pMovie;
        };

        // src: PDB 1.10.155 (base, StateType, member)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_None = 0,
                State_ImageCreator = 14
            };

            virtual ~State() {}

            StateType SType;
        };

        // src: PDB 1.10.155 (base, LoadStage, member, slots)
        class ImageCreator : public State
        {
        public:
            enum LoadStage
            {
                Stage_Load = 0,
                Stage_Bind = 1
            };

            ImageCreator(Render::TextureManager* ptextureManager = 0);

            virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const String& url);
            virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const String& url);
            virtual Render::Image* LoadExportedImage(const ImageCreateExportInfo& info, const String& url);
            virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
            virtual RefCountImpl* GetBindKey(LoadStage stage);

            Ptr<Render::TextureManager> pTextureManager;   // 18
        };

        // src: PDB 1.10.155 (base, CreateResource, CreateImageResourceData)
        class ImageResourceCreator : public ResourceData::DataInterface
        {
        public:
            static ResourceData CreateImageResourceData(Render::ImageSource* pimage);

        private:
            virtual bool CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* pls,
                                        MemoryHeap* pbindHeap) const;
        };

        // src: PDB 1.10.155 (base, members)
        class MovieDefBindStates : public RefCountImpl
        {
        public:
            Ptr<FileOpener> pFileOpener;
            Ptr<URLBuilder> pURLBulider;
            Ptr<ImageCreator> pImageCreator;
            uint8_t unknown028[0x28];
        };

        // src: PDB 1.10.155 (base, members, GetLoadTimeImageCreator)
        class LoadStates : public RefCountImpl
        {
        public:
            ImageCreator* GetLoadTimeImageCreator(unsigned int loadConstants) const
            {
                ImageCreator* pkeyImageCreator = 0;
                if (!(loadConstants & 0x80) && pBindStates->pImageCreator)
                    pkeyImageCreator = pBindStates->pImageCreator.GetPtr();
                return pkeyImageCreator;
            }

            Ptr<MovieDefBindStates> pBindStates;
            uint8_t unknown018[0x78];
        };

        // src: PDB 1.10.155 (partial stand-in: the nested load-task data types only)
        class MovieDataDef
        {
        public:
            // src: PDB 1.10.155 (members)
            struct DefBindingData
            {
                uint8_t unknown000[0x30];
                AtomicPtr<ResourceDataNode> pResourceNodes;
                ResourceDataNode* pResourceNodesLast;
            };

            // src: PDB 1.10.155 (pHeap, GetHeap, AddResource, AddNewResourceHandle, AllocMovieDefClass)
            class LoadTaskData
            {
            public:
                void AddResource(ResourceId rid, Resource* pres);
                ResourceHandle AddNewResourceHandle(ResourceId rid);
                MemoryHeap* GetHeap() const { return pHeap; }
                MemoryHeap* GetImageHeap();

                template <class T>
                T* AllocMovieDefClass()
                {
                    return Construct<T>(TagMemAllocator.Alloc(sizeof(T)));
                }

                uint8_t unknown000[0x10];
                DataAllocator TagMemAllocator;
                uint8_t unknown030[0x8];
                MemoryHeap* pHeap;
                uint8_t unknown040[0xc0];
                DefBindingData BindData;
            };
        };

        // src: PDB 1.10.155 (base, member)
        class Task : public RefCountImpl
        {
        public:
            virtual ~Task();
            virtual void Execute() = 0;
            virtual void OnAbandon(bool abandone);

            uint8_t unknown010[0x8];
        };

        // src: PDB 1.10.155 (base, member)
        class LoaderTask : public Task
        {
        public:
            Ptr<LoadStates> pLoadStates;   // 18
        };

        // src: PDB 1.10.155 (the destructor, IsVerboseActionErrors)
        template <class T>
        class LogBase
        {
        public:
            virtual ~LogBase();
            virtual bool IsVerboseActionErrors() const;
        };

        // src: PDB 1.10.155 (bases, members, AddResource, AddDataResource, GetLoadHeap)
        class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
        {
        public:
            enum LoadStateType
            {
                LS_LoadingRoot = 0,
                LS_LoadingSprite = 1,
                LS_LoadState_Count = 2
            };

            void AddImageResource(ResourceId rid, Render::ImageSource* pimage);

            void AddResource(ResourceId rid, Resource* pres)
            {
                if (LoadState == LS_LoadingRoot)
                    pLoadData->AddResource(rid, pres);
            }

            ResourceHandle AddDataResource(ResourceId rid, const ResourceData& resData);
            MemoryHeap* GetLoadHeap() const { return pLoadData->GetHeap(); }

            unsigned int ParseFlags;
            Ptr<MovieBindProcess> pBindProcess;
            Ptr<MovieDataDef::LoadTaskData> pLoadData;
            uint8_t unknown040[0x328];
            unsigned int LoadFlags;
            unsigned int ImportIndex;
            uint8_t unknown370[0xc];
            unsigned int ResourceDataCount;
            uint8_t unknown380[0x18];
            ResourceDataNode* pResourceData;
            uint8_t unknown3a0[0x18];
            LoadStateType LoadState;
            uint8_t unknown3c0[0x60];
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        // The image-resource data interface of CreateImageResourceData: its function-local
        // static inst, which the game inlines here, written out as the compiler generates it
        // (guard bit, construction, registration), because the checker binds only placeholders.
        extern unsigned int DAT_14657eb58;   // guard bit of 'inst' (src: PDB 1.10.155)
        extern ImageResourceCreator inst_f;   // 'inst' (src: PDB 1.10.155)
        void CreateImageResourceData_2_destroy_inst();   // the dynamic atexit destructor for 'inst' (src: PDB 1.10.155)

        ResourceData ImageResourceCreator::CreateImageResourceData(Render::ImageSource* pimage)
        {
            if ((DAT_14657eb58 & 1) == 0)
            {
                DAT_14657eb58 |= 1;
                new (&inst_f) ImageResourceCreator();
                atexit(CreateImageResourceData_2_destroy_inst);
            }

            if (pimage)
                return ResourceData(static_cast<ResourceData::DataInterface*>(&inst_f), pimage);
            else
                return ResourceData();
        }


        // @f4-second-body 0x142201f60
        ResourceHandle LoadProcess::AddDataResource(ResourceId rid, const ResourceData& resData)
        {
            ResourceHandle handle = pLoadData->AddNewResourceHandle(rid);
            MovieDataDef::DefBindingData& binding = pLoadData->BindData;

            ResourceDataNode* node = pLoadData->AllocMovieDefClass<ResourceDataNode>();
            if (node)
            {
                node->Data = resData;
                node->BindIndex = handle.GetBindIndex();

                // the first node of this load starts the local list
                if (!pResourceData)
                {
                    pResourceData = node;
                }

                // append to the end of the shared list
                if (!binding.pResourceNodes)
                {
                    binding.pResourceNodes.Store_Release(node);
                }
                else
                {
                    binding.pResourceNodesLast->pNext.Store_Release(node);
                }
                binding.pResourceNodesLast = node;

                ResourceDataCount++;
            }
            return handle;
        }

        // src: PC_PDB_2019 0x1422021c0
        void LoadProcess::AddImageResource(ResourceId rid, Render::ImageSource* pimage)
        {
            if (!pimage)
                return;

            if (ImageCreator* keyCreator = pLoadStates->GetLoadTimeImageCreator(LoadFlags))
            {
                ImageCreateInfo icreateInfo(ImageCreateInfo::Create_FileImage, GetLoadHeap(), 1,
                                            Resource::Use_Bitmap);
                Ptr<Render::Image> image = *keyCreator->CreateImage(icreateInfo, pimage);
                Ptr<ImageResource> imageResource = *new (icreateInfo.pHeap) ImageResource(image.GetPtr(), Resource::Use_Bitmap);
                AddResource(rid, imageResource.GetPtr());
            }
            else
            {
                ImageCreateInfo icreateInfo(ImageCreateInfo::Create_FileImage, GetLoadHeap(), 1,
                                            Resource::Use_Bitmap);
                ImageCreator imgCr;
                Ptr<Render::Image> image = *imgCr.CreateImage(icreateInfo, pimage);
                Ptr<Render::WrapperImageSource> wrapper =
                    *new (icreateInfo.pHeap) Render::WrapperImageSource(image.GetPtr());
                ResourceData rdata = ImageResourceCreator::CreateImageResourceData(wrapper);
                AddDataResource(rid, rdata);
            }
        }
    }
}
}   // namespace f4m_1422021c0

// @f4 0x1422035c0
// Scaleform::GFx::ImageResourceCreator::CreateResource   gfx_loadprocess.cpp:643
namespace f4m_1422035d0 {
// src: PC_PDB_2019 0x1422035d0 (function name, class names)
// src: PDB 1.10.155 (parameter and local names, members, layouts, slots, helper names)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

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
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (operator new and delete in a heap)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(unsigned __int64 size, MemoryHeap* heap) { return heap->Alloc(size); }
        static void operator delete(void* memory, MemoryHeap* heap) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (member, GetPtr); a holder that owns one reference
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        explicit Ptr(T* owned) : pObject(owned) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        // takes over the reference the caller holds
        Ptr& operator=(T* owned)
        {
            if (pObject)
                pObject->Release();
            pObject = owned;
            return *this;
        }

        template <class U>
        Ptr& operator=(const Ptr<U>& other)
        {
            if (other.GetPtr())
                other.GetPtr()->AddRef();
            if (pObject)
                pObject->Release();
            pObject = other.GetPtr();
            return *this;
        }

        T* GetPtr() const { return pObject; }

    private:
        T* pObject;
    };

    // src: PDB 1.10.155 (GetGlobalLog)
    class Log
    {
    public:
        static Log* Scaleform_Log_GetGlobalLog();   // Log::GetGlobalLog (src: PDB 1.10.155)
    };

    namespace Render
    {
        class ImageSource;

        // src: PDB 1.10.155 (first slots)
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
        };
    }

    namespace GFx
    {
        class FileOpener;
        class ImageFileHandlerRegistry;
        class Movie;
        class ResourceLibBase;
        class ResourceBinding;

        // src: PDB 1.10.155 (base, members, AddRef, Release)
        class Resource : public NewOverrideBase<2>
        {
        public:
            enum ResourceUse
            {
                Use_None = 0,
                Use_Bitmap = 1
            };

            virtual ~Resource();

            void AddRef();
            void Release();

            long RefCount;
            ResourceLibBase* pLib;
        };

        // src: PDB 1.10.155 (base, constructor)
        class ImageResource : public Resource
        {
        public:
            ImageResource(Render::Image* image, ResourceUse use = Use_Bitmap);

            uint8_t unknown018[0x50];
        };

        // src: PDB 1.10.155 (members, constructor, SetStates)
        class ImageCreateInfo
        {
        public:
            enum CreateType
            {
                Create_Protocol = 0,
                Create_FileImage = 1
            };

            ImageCreateInfo(CreateType type, MemoryHeap* heap, unsigned int use, Resource::ResourceUse resourceUse)
                : Type(type), pHeap(heap), Use(use), RUse(resourceUse), pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
            {
            }

            void SetStates(Log* log, FileOpener* opener, ImageFileHandlerRegistry* registry)
            {
                pFileOpener = opener;
                pLog = log;
                pIFHRegistry = registry;
            }

            CreateType Type;
            MemoryHeap* pHeap;
            unsigned int Use;
            Resource::ResourceUse RUse;
            Log* pLog;
            FileOpener* pFileOpener;
            ImageFileHandlerRegistry* pIFHRegistry;
            Movie* pMovie;
        };

        // src: PDB 1.10.155 (slots up to CreateImage)
        class ImageCreator
        {
        public:
            virtual ~ImageCreator();
            virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const void* url);
            virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const void* url);
            virtual Render::Image* LoadExportedImage(const ImageCreateInfo& info, const void* url);
            virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
        };

        // src: PDB 1.10.155 (members, GetLog)
        class LogState
        {
        public:
            Log* GetLog() const { return pLog ? pLog : Log::Scaleform_Log_GetGlobalLog(); }

            uint8_t unknown000[0x20];
            Log* pLog;
        };

        // src: PDB 1.10.155 (members)
        class MovieDefBindStates
        {
        public:
            uint8_t unknown000[0x10];
            FileOpener* pFileOpener;
            void* pURLBulider;
            ImageCreator* pImageCreator;
        };

        // src: PDB 1.10.155 (members, GetLog, GetFileOpener, GetImageFileHandlerRegistry, GetBindStates)
        class LoadStates
        {
        public:
            Log* GetLog() const { return pLog ? pLog->GetLog() : 0; }
            FileOpener* GetFileOpener() const { return pBindStates->pFileOpener; }
            ImageFileHandlerRegistry* GetImageFileHandlerRegistry() const { return pImageFileHandlerRegistry; }
            MovieDefBindStates* GetBindStates() const { return pBindStates; }

            uint8_t unknown000[0x10];
            MovieDefBindStates* pBindStates;
            LogState* pLog;
            uint8_t unknown020[0x18];
            ImageFileHandlerRegistry* pImageFileHandlerRegistry;
        };

        // src: PDB 1.10.155 (members)
        struct ResourceBindData
        {
            Ptr<Resource> pResource;
            ResourceBinding* pBinding;
        };

        // src: PDB 1.10.155 (base slot 0, CreateResource)
        class ImageResourceCreator
        {
        public:
            virtual ~ImageResourceCreator();

        private:
            virtual bool CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* pls, MemoryHeap* pbindHeap) const;
        };

        bool ImageResourceCreator::CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* pls, MemoryHeap* pbindHeap) const
        {
            Render::ImageSource* source = static_cast<Render::ImageSource*>(hdata);

            // describe a file image made in the bind heap
            ImageCreateInfo icreateInfo(ImageCreateInfo::Create_FileImage, pbindHeap, 0, Resource::Use_None);
            icreateInfo.SetStates(pls->GetLog(), pls->GetFileOpener(), pls->GetImageFileHandlerRegistry());
            icreateInfo.pHeap = pbindHeap;

            ImageCreator* creator = pls->GetBindStates()->pImageCreator;
            if (!creator)
                return false;

            Ptr<Render::Image> image;
            if (creator)
                image = creator->CreateImage(icreateInfo, source);
            if (!image.GetPtr())
                return false;

            Ptr<ImageResource> res(new (pbindHeap) ImageResource(image.GetPtr()));
            if (!res.GetPtr())
                return false;

            // the bind data takes its own reference to the new resource
            pbindData->pResource = res;
            return true;
        }
    }
}
}   // namespace f4m_1422035d0
