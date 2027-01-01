#include "f4_common.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x1421f11c0
// Scaleform::GFx::MovieDefImpl::BindTaskData::BindTaskData   gfx_moviedef.cpp:1847
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421f11d0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::MovieDefImpl::BindTaskData vftable (no symbol-map name)
extern const void* const DAT_142eca368[];
// GFx::LoadUpdateSync vftable (no symbol-map name)
extern const void* const DAT_142eca278[];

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
        virtual void vf58();
        virtual void Free(void* p);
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
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        String(const char* pdata);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<UPInt>(pData) & ~UPInt(3)); }
        const char* ToCStr() const { return reinterpret_cast<const char*>(GetData()) + 12; }

        DataDesc* pData;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    class Mutex
    {
    public:
        Mutex(bool recursive = true, bool multiWait = false);

        char Data[40];
    };

    class WaitCondition
    {
    public:
        WaitCondition();

        void* pImpl;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    template <class K, class V, int SID>
    class HashLH
    {
    public:
        HashLH() : pTable(0) {}

        void* pTable;
    };

    namespace Render
    {
        class ShapeMeshProvider;
    }

    namespace GFx
    {
        class MovieDefImpl;
        class Resource
        {
        public:
            virtual ~Resource();
            void AddRef();
            void Release();
        };

        class ResourceBinding
        {
        public:
            ResourceBinding(MemoryHeap* pheap);
            void SetOwnerDefImpl(MovieDefImpl* powner)
            {
                Lock::Locker lock(&ResourceLock);
                pOwnerDefImpl = powner;
            }

            MemoryHeap* pHeap;
            unsigned ResourceCount;
            void* pResources;
            Lock ResourceLock;
            bool Frozen;
            MovieDefImpl* pOwnerDefImpl;
        };

        class LoaderImpl
        {
        public:
            static bool IsProtocolImage(const String& path, bool* usebilinearSmoothing = 0, bool* pisVideo = 0);
        };

        class MovieDataDef : public Resource
        {
        public:
            enum MovieDataType
            {
                MT_Empty,
                MT_Flash,
                MT_Image
            };

            struct LoadTaskData
            {
                char Pad[72];
                String FileURL;
                unsigned FileBytes;
            };

            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual void vf38();
            virtual void vf40();
            virtual void vf48();
            virtual void vf50();
            virtual void vf58();
            virtual void vf60();
            virtual void vf68();
            virtual void vf70();
            virtual void vf78();
            virtual unsigned GetLoadingFrame() const;

            const char* GetFileURL() const { return pData->FileURL.ToCStr(); }

            char Pad[48];
            MovieDataType MovieType;
            LoadTaskData* pData;
        };

        class SF_NOVTABLE LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
        {
        public:
            LoadUpdateSync() : RefCountBase<LoadUpdateSync, 264>(DAT_142eca278), LoadFinished(false) {}

            Mutex mMutex;
            WaitCondition WC;
            bool LoadFinished;
        };

        class MovieDefImpl
        {
        public:
            class SF_NOVTABLE BindTaskData : public RefCountBase<BindTaskData, 2>
            {
            public:
                BindTaskData(MemoryHeap* pheap, MovieDataDef* pdataDef, MovieDefImpl* pdefImpl, unsigned loadFlags, bool fullyLoaded);

                MemoryHeap* pHeap;
                Ptr<MovieDataDef> pDataDef;
                MovieDefImpl* pDefImpl_Unsafe;
                unsigned LoadFlags;
                ResourceBinding mResourceBinding;
                ArrayLH<Ptr<MovieDefImpl>, 264> ImportSourceMovies;
                Lock ImportSourceLock;
                ArrayLH<Ptr<MovieDefImpl>, 264> ResourceImports;
                HashLH<Render::ShapeMeshProvider*, Ptr<Render::ShapeMeshProvider>, 2> BoundShapeMeshProviders;
                volatile unsigned BindState;
                Ptr<LoadUpdateSync> pBindUpdate;
                volatile unsigned BindingFrame;
                volatile unsigned long BytesLoaded;
                volatile bool BindingCanceled;
            };
        };

        // src: PC_PDB_2019 0x1421f11d0
        MovieDefImpl::BindTaskData::BindTaskData(MemoryHeap* pheap, MovieDataDef* pdataDef, MovieDefImpl* pdefImpl, unsigned loadFlags, bool fullyLoaded)
            : RefCountBase<BindTaskData, 2>(DAT_142eca368), pHeap(pheap), pDataDef(pdataDef), pDefImpl_Unsafe(pdefImpl), mResourceBinding(pheap)
        {
            mResourceBinding.SetOwnerDefImpl(pdefImpl);
            LoadFlags = loadFlags;
            BindingCanceled = false;
            BindingFrame = 0;
            BytesLoaded = 0;
            BindState = 0;

            if (pdataDef->MovieType != MovieDataDef::MT_Image || !LoaderImpl::IsProtocolImage(pdataDef->GetFileURL()))
                pBindUpdate = *new LoadUpdateSync();

            if (fullyLoaded)
            {
                BindingFrame = pDataDef->GetLoadingFrame();
                BytesLoaded = pDataDef->pData->FileBytes;
            }
        }
    }
}
}   // namespace f4m_1421f11d0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421f16d0
// Scaleform::GFx::GFxMovieDefImplKey::GFxMovieDefImplKey   gfx_moviedef.cpp:2271
namespace f4m_1421f16e0 {
extern void* DAT_142eca8b0;

namespace Scaleform {

class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
    volatile int RefCount;
};

class __declspec(novtable) RefCountImpl : public RefCountImplCore
{
public:
    RefCountImpl() { *reinterpret_cast<void**>(this) = &DAT_142eca8b0; }
};

namespace GFx {

class Resource
{
public:
    void AddRef();
};

class MovieDataDef : public Resource
{
};

class MovieDefBindStates
{
public:
    void Scaleform_RefCountImpl_AddRef();
    void AddRef() { Scaleform_RefCountImpl_AddRef(); }
};

}

template <class C>
class Ptr
{
public:
    Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
    C* pObject;
};

namespace GFx {

class __declspec(novtable) GFxMovieDefImplKey : public RefCountImpl
{
public:
    GFxMovieDefImplKey(MovieDataDef* pdataDef, MovieDefBindStates* pbindStates);

    Ptr<MovieDataDef> pDataDef;
    Ptr<MovieDefBindStates> pBindStates;
};

// src: PC_PDB_2019 0x1421f16e0
GFxMovieDefImplKey::GFxMovieDefImplKey(MovieDataDef* pdataDef, MovieDefBindStates* pbindStates)
    : pDataDef(pdataDef), pBindStates(pbindStates)
{
}

}
}
}   // namespace f4m_1421f16e0

// @f4 0x1421f18e0
// Scaleform::GFx::MovieDataDef::LoadTaskData::LoadTaskData   gfx_moviedef.cpp:284
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421f18f0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::MovieDataDef::LoadTaskData vftable (no symbol-map name)
extern const void* const DAT_142eca290[];
// GFx::LoadUpdateSync vftable (no symbol-map name)
extern const void* const DAT_142eca278[];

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
        virtual void vf58();
        virtual void Free(void* p);
        void AddRef();
        void Release();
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
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        Ptr(C& robj) : pObject(&robj) {}
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        String(const char* pdata);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<UPInt>(pData) & ~UPInt(3)); }
        const char* ToCStr() const { return reinterpret_cast<const char*>(GetData()) + 12; }

        DataDesc* pData;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    class Mutex
    {
    public:
        Mutex(bool recursive = true, bool multiWait = false);

        char Data[40];
    };

    class WaitCondition
    {
    public:
        WaitCondition();

        void* pImpl;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    template <class K, class V, int SID>
    class HashLH
    {
    public:
        HashLH() : pTable(0) {}

        void* pTable;
    };


    class StringLH : public String
    {
    public:
        StringLH(const char* pdata);
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        volatile T Value;
    };

    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    public:
        AtomicPtr() { this->Value = 0; }
    };

    template <class T>
    class AutoPtr
    {
    public:
        AutoPtr() : pObject(0), Owner(true) {}

        T* pObject;
        bool Owner;
    };

    template <class K, class V>
    class HashUncachedLH
    {
    public:
        HashUncachedLH() : pTable(0) {}

        void* pTable;
    };

    template <int StatType>
    class NewOverrideBase
    {
    public:
        void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
        void operator delete(void* p, MemoryHeap* pheap);
        void operator delete(void* p);
    };

    namespace Render
    {
        class SF_NOVTABLE ShapeDataInterface : public RefCountBase<ShapeDataInterface, 2>
        {
        public:
            void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* pheap);
            void operator delete(void* p);
        };
    }

    namespace GFx
    {
        class Resource
        {
        public:
            virtual ~Resource();
            void AddRef();
            void Release();
            void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* pheap);
            void operator delete(void* p);
        };

        class ResourceId
        {
        public:
            enum IdTypeConstants
            {
                IdType_InternalConstant = 0x10000,
                IdType_GradientImage = 0x50000
            };

            ResourceId(unsigned id) : Id(id) {}
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        class CharacterDef : public Resource
        {
        public:
            enum
            {
                CharId_EmptyMovieClip = ResourceId::IdType_InternalConstant | 1,
                CharId_EmptyTextField = ResourceId::IdType_InternalConstant | 2,
                CharId_EmptyButton = ResourceId::IdType_InternalConstant | 3,
                CharId_EmptyShape = ResourceId::IdType_InternalConstant | 4
            };
        };

        class MovieDataDef;

        class SpriteDef : public CharacterDef
        {
        public:
            SpriteDef(MovieDataDef* pdataDef);
            void InitEmptyClipDef();

            char Pad[0x58];
        };

        class TextFieldDef : public CharacterDef
        {
        public:
            TextFieldDef();
            void InitEmptyTextDef();

            char Pad[0x88];
        };

        class ButtonDef : public CharacterDef
        {
        public:
            ButtonDef();

            char Pad[0x58];
        };

        class ShapeDataBase : public Render::ShapeDataInterface
        {
        public:
            enum EmptyShape
            {
                Empty_Shape
            };

            ShapeDataBase(EmptyShape);

            const unsigned char* Paths;
            unsigned char Flags;
        };

        class ConstShapeNoStyles : public ShapeDataBase
        {
        public:
            ConstShapeNoStyles() : ShapeDataBase(Empty_Shape) {}
            virtual ~ConstShapeNoStyles();
        };

        class SwfShapeCharacterDef : public CharacterDef
        {
        public:
            SwfShapeCharacterDef(ShapeDataBase* shapeData);

            char Pad[0x28];
        };

        class PathAllocator : public NewOverrideBase<258>
        {
        public:
            PathAllocator(unsigned pageSize = 0x2000);

            void* pFirstPage;
            void* pLastPage;
            unsigned short FreeBytes;
            unsigned short DefaultPageSize;
        };

        class DataAllocator
        {
        public:
            DataAllocator(MemoryHeap* pheap) : pHeap(pheap)
            {
                pAllocations = 0;
                pCurrent = 0;
                BytesLeft = 0;
            }

            unsigned char* pCurrent;
            UPInt BytesLeft;
            void* pAllocations;
            MemoryHeap* pHeap;
        };

        class MovieHeaderData
        {
        public:
            MovieHeaderData();

            char Data[128];
        };

        class LoaderImpl
        {
        public:
            static bool IsProtocolImage(const String& path, bool* usebilinearSmoothing = 0, bool* pisVideo = 0);
        };

        class SF_NOVTABLE LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
        {
        public:
            LoadUpdateSync() : RefCountBase<LoadUpdateSync, 264>(DAT_142eca278), LoadFinished(false) {}

            Mutex mMutex;
            WaitCondition WC;
            bool LoadFinished;
        };

        class MovieDef : public Resource
        {
        };
        struct FrameBindData;
        struct ImportData;
        struct FontDataUseNode;
        struct ResourceDataNode;

        class MovieDataDef : public Resource
        {
        public:
            enum MovieDataType
            {
                MT_Empty,
                MT_Flash,
                MT_Image
            };

            enum MovieLoadState
            {
                LS_Uninitialized,
                LS_LoadingFrames,
                LS_LoadFinished,
                LS_LoadCanceled,
                LS_LoadError
            };

            struct DefBindingData
            {
                AtomicPtr<FrameBindData> pFrameData;
                FrameBindData* pFrameDataLast;
                AtomicPtr<ImportData> pImports;
                ImportData* pImportsLast;
                AtomicPtr<FontDataUseNode> pFonts;
                FontDataUseNode* pFontsLast;
                AtomicPtr<ResourceDataNode> pResourceNodes;
                ResourceDataNode* pResourceNodesLast;

                DefBindingData() : pFrameDataLast(0), pImportsLast(0), pFontsLast(0), pResourceNodesLast(0) {}
            };

            class SF_NOVTABLE LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 2>
            {
            public:
                LoadTaskDataBase(MemoryHeap* pheap) : TagMemAllocator(pheap), pPathAllocator(0) {}

                DataAllocator TagMemAllocator;
                PathAllocator* pPathAllocator;
            };

            struct Frame
            {
                void* pTagPtrList;
                UPInt TagCount;
            };

            struct SceneInfo;

            class SF_NOVTABLE LoadTaskData : public LoadTaskDataBase
            {
            public:
                LoadTaskData(MovieDataDef* pdataDef, const char* purl, MemoryHeap* pheap);

                void AddResource(ResourceId rid, Resource* pres);

                MemoryHeap* pHeap;
                Ptr<MemoryHeap> pImageHeap;
                StringLH FileURL;
                MovieHeaderData Header;
                unsigned FileAttributes;
                unsigned char* pMetadata;
                unsigned MetadataSize;
                MovieLoadState LoadState;
                unsigned LoadingFrame;
                volatile bool LoadingCanceled;
                unsigned TagCount;
                Ptr<LoadUpdateSync> pFrameUpdate;
                DefBindingData BindData;
                unsigned ResIndexCounter;
                Lock ResourceLock;
                Ptr<MovieDef> pExtMovieDef;
                HashUncachedLH<ResourceId, void*> Resources;
                HashLH<String, void*, 2> Exports;
                HashLH<ResourceId, StringLH, 2> InvExports;
                Lock PlaylistLock;
                ArrayLH<Frame, 2> Playlist;
                ArrayLH<Frame, 2> InitActionList;
                int InitActionsCnt;
                HashLH<String, unsigned, 2> NamedFrames;
                ResourceId GradientIdGenerator;
                unsigned long SwdHandle;
                AutoPtr<ArrayLH<SceneInfo, 2> > Scenes;
            };

            char Pad[48];
            MovieDataType MovieType;
        };

        // src: PC_PDB_2019 0x1421f18f0
        MovieDataDef::LoadTaskData::LoadTaskData(MovieDataDef* pdataDef, const char* purl, MemoryHeap* pheap)
            : LoadTaskDataBase(pheap), pHeap((*reinterpret_cast<const void* const**>(this) = DAT_142eca290, pheap)), FileURL(purl),
              GradientIdGenerator(ResourceId::IdType_GradientImage)
        {
            FileAttributes = 0;
            pMetadata = 0;
            MetadataSize = 0;
            pPathAllocator = new (pHeap) PathAllocator();
            LoadState = LS_Uninitialized;
            LoadingFrame = 0;
            TagCount = 0;
            LoadingCanceled = false;
            ResIndexCounter = 0;
            InitActionsCnt = 0;

            if (pdataDef->MovieType != MT_Image || !LoaderImpl::IsProtocolImage(purl))
                pFrameUpdate = *new LoadUpdateSync();

            Ptr<SpriteDef> pemptySprite = *new (pHeap) SpriteDef(pdataDef);
            pemptySprite->InitEmptyClipDef();
            AddResource(ResourceId(CharacterDef::CharId_EmptyMovieClip), pemptySprite);

            Ptr<TextFieldDef> pemptyTextField = *new (pHeap) TextFieldDef();
            pemptyTextField->InitEmptyTextDef();
            AddResource(ResourceId(CharacterDef::CharId_EmptyTextField), pemptyTextField);

            Ptr<ButtonDef> pemptyButton = *new (pHeap) ButtonDef();
            AddResource(ResourceId(CharacterDef::CharId_EmptyButton), pemptyButton);

            Ptr<SwfShapeCharacterDef> pemptyShape = *new (pHeap) SwfShapeCharacterDef(Ptr<ShapeDataBase>(*new (pHeap) ConstShapeNoStyles()));
            AddResource(ResourceId(CharacterDef::CharId_EmptyShape), pemptyShape);
        }
    }
}
}   // namespace f4m_1421f18f0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421f1db0
// Scaleform::GFx::MovieBindProcess::MovieBindProcess   gfx_moviedef.cpp:1228
namespace f4m_1421f1dc0 {
extern void* DAT_142eca480;

namespace Scaleform {

class MemoryHeap {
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
    virtual void* Alloc(size_t size, void* pinfo = 0);
    virtual void vf58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountVImpl {
public:
    void AddRef();
};

class RefCountNTSImpl {
public:
    virtual void vf00();
    void Release() const;
};

template <class C>
class Ptr {
public:
    C* pObject;

    Ptr() : pObject(0) {}
    Ptr(const Ptr<C>& src) {
        if (src.pObject) {
            src.pObject->AddRef();
        }
        pObject = src.pObject;
    }

    Ptr<C>& operator=(C* psrc) {
        if (pObject) {
            pObject->Release();
        }
        pObject = psrc;
        return *this;
    }

    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

class String {
public:
    struct DataDesc {
        size_t Size;
        volatile long RefCount;
        char Data[1];
    };

    union {
        DataDesc* pData;
        size_t HeapTypeBits;
    };

    String();
    ~String() {
        DataDesc* pdata = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
        if (_InterlockedDecrement(&pdata->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(pdata);
        }
    }
};

class Log;

namespace GFx {

class LoadStates;
class MovieDefImpl;
class MovieDataDef;
class FrameBindData;
class ImagePacker;
class MovieDefBindStates;
class LogState;
class TempBindData;
class ImageFileHandlerRegistry;
class FileOpenerBase;
class ImageCreator;
class ResourceId {
public:
    uint32_t Id;
    ResourceId(uint32_t id) : Id(id) {}
};

class ImageCreateInfo {
public:
    uint32_t Type;
    uint32_t pad04;
    MemoryHeap* pHeap;
    uint32_t Use;
    uint32_t RUse;
    Log* pLog;
    FileOpenerBase* pFileOpener;
    ImageFileHandlerRegistry* pImageFileHandlerRegistry;
    void* pRenderSync;
    uint64_t unk38;
    uint64_t unk40;
    String ExportName;
    uint64_t unk50;

    ImageCreateInfo(uint32_t type)
        : Type(type), pHeap(0), Use(1), RUse(1), pLog(0),
          pFileOpener(0), pImageFileHandlerRegistry(0), pRenderSync(0) {}

    void SetStates(Log* plog, FileOpenerBase* pfo, ImageFileHandlerRegistry* pifhr) {
        pLog = plog;
        pFileOpener = pfo;
        pImageFileHandlerRegistry = pifhr;
    }
};

class Task {
public:
    enum TaskId {
        Id_MovieBind = 0x20003
    };
};

class LoaderTask {
public:
    void* pVtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;

    LoaderTask(LoadStates* pls, Task::TaskId id);
};

class LoaderImpl {
public:
    struct LoadStackItem {
        MovieDefImpl* pDefImpl;
        LoadStackItem* pNext;
    };
};

class ImagePacker : public RefCountNTSImpl {
public:
    virtual void SetBindData(void* pbindData);
};

class ImagePackParamsBase {
public:
    virtual void vf00();
    virtual void vf08();
    virtual ImagePacker* Begin(ResourceId* pidGen, ImageCreator* pcreator, ImageCreateInfo* pinfo);
};

class MovieDataDef {
public:
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80();
    virtual uint32_t GetSWFFlags();
};

class MovieDefBindStates {
public:
    uint64_t unk00;
    uint64_t unk08;
    FileOpenerBase* pFileOpener;
    uint64_t unk18;
    ImageCreator* pImageCreator;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    ImagePackParamsBase* pImagePackParams;
};

class LogState {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Log* pLog;
};

class LoadStates {
public:
    uint64_t unk00;
    uint64_t unk08;
    MovieDefBindStates* pBindStates;
    LogState* pLog;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ImageFileHandlerRegistry* pImageFileHandlerRegistry;

    Log* GetLog() const;
};

class MovieDefImpl {
public:
    class BindTaskData : public RefCountVImpl {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        MovieDataDef* pDataDef;
    };

    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88();
    virtual MemoryHeap* GetHeap();

    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    uint64_t unk28; uint64_t unk30;
    Ptr<BindTaskData> pBindData;
};

class TempBindData {
public:
    uint64_t unk00;
    TempBindData() : unk00(0) {}
    void* operator new(size_t size) {
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 0);
    }
};

class LoaderTaskVtable : public LoaderTask {
public:
    LoaderTaskVtable(LoadStates* pls, Task::TaskId id) : LoaderTask(pls, id) {
        pVtable = &DAT_142eca480;
    }
};

class MovieBindProcess : public LoaderTaskVtable {
public:
    FrameBindData* pFrameBindData;
    ResourceId GlyphTextureIdGen;
    Ptr<ImagePacker> pImagePacker;
    Ptr<MovieDefImpl::BindTaskData> pBindData;
    MovieDataDef* pDataDef;
    bool Stripped;
    LoaderImpl::LoadStackItem* pLoadStack;
    TempBindData* pTempBindData;

    MovieBindProcess(LoadStates* pls, MovieDefImpl* pdefImpl, LoaderImpl::LoadStackItem* ploadStack);
};

}
}

extern Scaleform::Log* Scaleform_Log_GetGlobalLog();

inline Scaleform::Log* Scaleform::GFx::LoadStates::GetLog() const {
    if (pLog) {
        return pLog->pLog ? pLog->pLog : Scaleform_Log_GetGlobalLog();
    }
    return 0;
}

// src: PC_PDB_2019 0x1421f1dc0
Scaleform::GFx::MovieBindProcess::MovieBindProcess(Scaleform::GFx::LoadStates* pls,
                                                   Scaleform::GFx::MovieDefImpl* pdefImpl,
                                                   Scaleform::GFx::LoaderImpl::LoadStackItem* ploadStack)
    : LoaderTaskVtable(pls, Task::Id_MovieBind),
      pFrameBindData(0),
      GlyphTextureIdGen(0x90000),
      pImagePacker(),
      pBindData(pdefImpl->pBindData),
      pLoadStack(ploadStack)
{
    pDataDef = pBindData->pDataDef;
    Stripped = ((pDataDef->GetSWFFlags() >> 4) & 1) != 0;

    ImagePackParamsBase* ppackParams = pls->pBindStates->pImagePackParams;
    if (ppackParams && !Stripped) {
        ImageCreateInfo icreateInfo(2);
        ImageFileHandlerRegistry* pifhr = pls->pImageFileHandlerRegistry;
        FileOpenerBase* pfo = pls->pBindStates->pFileOpener;
        Log* plog = pls->GetLog();
        icreateInfo.SetStates(plog, pfo, pifhr);
        icreateInfo.pHeap = pdefImpl->GetHeap();

        ImageCreator* pcreator = pls->pBindStates->pImageCreator;
        pImagePacker = ppackParams->Begin(&GlyphTextureIdGen, pcreator, &icreateInfo);
        pImagePacker->SetBindData(pBindData);

        pTempBindData = new TempBindData();
    } else {
        pTempBindData = 0;
    }
}
}   // namespace f4m_1421f1dc0

// @f4 0x1421f39e0
// Scaleform::GFx::MovieDataDef::LoadTaskData::~LoadTaskData   gfx_moviedef.cpp:333
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421f39f0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::MovieDataDef::LoadTaskData vftable (no symbol-map name)
extern const void* const DAT_142eca290[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
        virtual void Release();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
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
    public:
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <int Stat>
    class NewOverrideBase
    {
    public:
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    template <class C>
    class AutoPtr
    {
    public:
        ~AutoPtr()
        {
            if (pObject)
            {
                if (Owner)
                {
                    Owner = false;
                    delete pObject;
                }
                pObject = 0;
            }
            Owner = false;
        }

        C* pObject;
        bool Owner;
    };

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

            UPInt Size;
            volatile long RefCount;
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    class Lock
    {
    public:
        ~Lock();
        void DoLock() const { ::EnterCriticalSection(&cs); }
        void Unlock() const { ::LeaveCriticalSection(&cs); }

        mutable CRITICAL_SECTION cs;
    };

    class LockSafe
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock, bool doLock)
            {
                pLock = 0;
                if (doLock)
                {
                    pLock = plock;
                    pLock->DoLock();
                }
            }
            ~Locker()
            {
                if (pLock)
                    pLock->Unlock();
            }

            Lock* pLock;
        };
    };
    template <class T>
    struct ConstructorMov
    {
        static void DestructArray(T* prange, UPInt count);
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class T, int SID>
    struct AllocatorLH_Mov
    {
        static void DestructArray(T* prange, UPInt count) { ConstructorMov<T>::DestructArray(prange, count); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ~ArrayLH() { AllocatorLH<T, SID>::Free(Data); }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayLH_Mov : public NewOverrideBase<SID>
    {
    public:
        ~ArrayLH_Mov()
        {
            AllocatorLH_Mov<T, SID>::DestructArray(Data, Size);
            AllocatorLH_Mov<T, SID>::Free(Data);
        }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class C>
    class FixedSizeHash
    {
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();

        void* pTable;
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned Id;
        };

        class Resource
        {
        public:
            void Release();
        };

        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer,
                RH_Index
            };

            ~ResourceHandle()
            {
                if (HType == RH_Pointer && pResource)
                    pResource->Release();
            }

            HandleType HType;
            union
            {
                Resource* pResource;
                unsigned BindIndex;
            };
        };

        // HashUncachedLH<ResourceId, ResourceHandle, FixedSizeHash<ResourceId> > (inlined clear)
        class ResourceHash
        {
        public:
            struct Entry
            {
                bool IsEmpty() const { return NextInChain == -2; }
                void Free()
                {
                    Value.~ResourceHandle();
                    NextInChain = -2;
                }

                SPInt NextInChain;
                ResourceId Key;
                ResourceHandle Value;
            };

            struct TableType
            {
                UPInt EntryCount;
                UPInt SizeMask;
            };

            ~ResourceHash() { Clear(); }
            void Clear()
            {
                if (pTable)
                {
                    for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
                    {
                        Entry* e = &E(i);
                        if (!e->IsEmpty())
                            e->Free();
                    }
                    AllocatorLH<ResourceId, 2>::Free(pTable);
                    pTable = 0;
                }
            }
            Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }

            TableType* pTable;
        };

        typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NamedFrameNode;
        typedef HashSetBase<NamedFrameNode, NamedFrameNode::NodeHashF, NamedFrameNode::NodeAltHashF, AllocatorLH<unsigned int, 2>,
                            HashsetCachedNodeEntry<NamedFrameNode, NamedFrameNode::NodeHashF> >
            NamedFrameHash;
        typedef StringLH_HashNode<ResourceHandle, String::NoCaseHashFunctor> ExportNode;
        typedef HashSetBase<ExportNode, ExportNode::NodeHashF, ExportNode::NodeAltHashF, AllocatorLH<ResourceHandle, 2>,
                            HashsetCachedNodeEntry<ExportNode, ExportNode::NodeHashF> >
            ExportHash;
        typedef HashNode<ResourceId, StringLH, FixedSizeHash<ResourceId> > InvExportNode;
        typedef HashSetBase<InvExportNode, InvExportNode::NodeHashF, InvExportNode::NodeAltHashF, AllocatorLH<ResourceId, 2>,
                            HashsetCachedNodeEntry<InvExportNode, InvExportNode::NodeHashF> >
            InvExportHash;

        class PathAllocator : public NewOverrideBase<258>
        {
        public:
            ~PathAllocator();

            void* pFirstPage;
            void* pLastPage;
            unsigned short FreeBytes;
            unsigned short DefaultPageSize;
        };

        class DataAllocator
        {
        public:
            ~DataAllocator()
            {
                while (pAllocations)
                {
                    void* pnext = *reinterpret_cast<void**>(pAllocations);
                    Scaleform_Memory_pGlobalHeap->Free(pAllocations);
                    pAllocations = pnext;
                }
            }

            unsigned char* pCurrent;
            UPInt BytesLeft;
            void* pAllocations;
            MemoryHeap* pHeap;
        };

        class MovieHeaderData
        {
        public:
            struct ExporterInfoImpl
            {
                ~ExporterInfoImpl()
                {
                    if (pCodeOffsets)
                        Scaleform_Memory_pGlobalHeap->Free(pCodeOffsets);
                }

                StringLH Prefix;
                StringLH SWFName;
                unsigned* pCodeOffsets;
                UPInt CodeOffsetsSize;
                UPInt CodeOffsetsCap;
            };

            char Data[0x50];
            ExporterInfoImpl mExporterInfo;
            char Pad[8];
        };

        class MovieDef;
        class LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
        {
        };

        class TimelineDef
        {
        public:
            class Frame
            {
            public:
                void DestroyTags();

                void* pTagPtrList;
                UPInt TagCount;
            };
        };

        class MovieDataDef
        {
        public:
            enum MovieLoadState
            {
                LS_Uninitialized,
                LS_LoadingFrames,
                LS_LoadFinished,
                LS_LoadCanceled,
                LS_LoadError
            };

            struct DefBindingData
            {
                ~DefBindingData();

                void* Data[8];
            };

            struct SceneInfo;

            class SF_NOVTABLE LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 2>
            {
            public:
                DataAllocator TagMemAllocator;
                PathAllocator* pPathAllocator;
            };

            class SF_NOVTABLE LoadTaskData : public LoadTaskDataBase
            {
            public:
                class ResourceLocker
                {
                public:
                    ResourceLocker(const LoadTaskData* ptaskData)
                    {
                        pTaskData = 0;
                        if (ptaskData->LoadState < LS_LoadFinished)
                        {
                            pTaskData = ptaskData;
                            pTaskData->ResourceLock.DoLock();
                        }
                    }
                    ~ResourceLocker()
                    {
                        if (pTaskData)
                            pTaskData->ResourceLock.Unlock();
                    }

                    const LoadTaskData* pTaskData;
                };

                ~LoadTaskData();

                MemoryHeap* pHeap;
                Ptr<MemoryHeap> pImageHeap;
                StringLH FileURL;
                MovieHeaderData Header;
                unsigned FileAttributes;
                unsigned char* pMetadata;
                unsigned MetadataSize;
                MovieLoadState LoadState;
                unsigned LoadingFrame;
                volatile bool LoadingCanceled;
                unsigned TagCount;
                Ptr<LoadUpdateSync> pFrameUpdate;
                DefBindingData BindData;
                unsigned ResIndexCounter;
                Lock ResourceLock;
                Ptr<Resource> pExtMovieDef;
                ResourceHash Resources;
                ExportHash Exports;
                InvExportHash InvExports;
                Lock PlaylistLock;
                ArrayLH<TimelineDef::Frame, 2> Playlist;
                ArrayLH<TimelineDef::Frame, 2> InitActionList;
                int InitActionsCnt;
                NamedFrameHash NamedFrames;
                ResourceId GradientIdGenerator;
                unsigned long SwdHandle;
                AutoPtr<ArrayLH_Mov<SceneInfo, 2> > Scenes;
            };
        };

        // src: PC_PDB_2019 0x1421f39f0
        MovieDataDef::LoadTaskData::~LoadTaskData()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142eca290;

            {
                ResourceLocker lock(this);

                for (unsigned i = 0; i < Playlist.Size; i++)
                    Playlist.Data[i].DestroyTags();
                for (unsigned i = 0; i < InitActionList.Size; i++)
                    InitActionList.Data[i].DestroyTags();

                if (pPathAllocator)
                    delete pPathAllocator;
                if (pMetadata)
                {
                    Scaleform_Memory_pGlobalHeap->Free(pMetadata);
                    pMetadata = 0;
                }

            }
        }
    }
}
}   // namespace f4m_1421f39f0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421f6b30
// Scaleform::GFx::MovieBindProcess::BindNextFrame   gfx_moviedef.cpp:1304
namespace f4m_1421f6b40 {
// src: PC_PDB_2019 0x1421f6b40 (function name, local names loadStack, loc, bd, fonts and rbd)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

// src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
template <class Owner>
struct ListNode
{
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class, base and its slots up to Free)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
    virtual void SetLimitHandler(LimitHandler*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (GetGlobalHeap, Alloc, Free)
class Memory
{
public:
    static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    static void* Alloc(size_t amount) { return Scaleform_Memory_pGlobalHeap->Alloc(amount); }
    static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
};

// src: PDB 1.10.155 (class template, the new and delete operators in the global heap)
template <int Tag>
class NewOverrideBase
{
public:
    static void* operator new(size_t amount) { return Memory::Alloc(amount); }
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class, GetGlobalLog)
class Log
{
public:
    // Log::GetGlobalLog (src: PDB 1.10.155): the shared map has no name at this address.
    static Log* Scaleform_Log_GetGlobalLog();
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the comparison, the assignments, the accessors); the library declares every member forced inline
template <class Elem>
class Ptr
{
protected:
    Elem* pObject;

public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem& target) : pObject(&target) {}
    __forceinline Ptr(Elem* target)
    {
        if (target)
            target->AddRef();
        pObject = target;
    }
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline bool operator==(const Ptr& peer) const { return pObject == peer.pObject; }
    __forceinline const Ptr<Elem>& operator=(const Ptr<Elem>& from)
    {
        if (from)
            from->AddRef();
        if (pObject)
            pObject->Release();
        pObject = from;
        return *this;
    }
    __forceinline const Ptr<Elem>& operator=(Elem* from)
    {
        if (from)
            from->AddRef();
        if (pObject)
            pObject->Release();
        pObject = from;
        return *this;
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }
};

// src: PDB 1.10.155 (struct, member Capacity, the constructor, GetCapacity)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t GetCapacity() const { return Capacity; }

    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap array allocator and its Free)
template <int StatTag>
class AllocatorBaseGH
{
public:
    // an empty array has no storage to give back
    static void Free(void* block)
    {
        if (block)
            Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, the local-heap array allocator)
template <int StatTag>
class AllocatorBaseLH
{
};

// src: PDB 1.10.155 (class template, the copy into place and the destruction of movable elements, last to first)
template <class Elem>
class ConstructorMov
{
public:
    static void Construct(void* place, const Elem& from)
    {
        ::new (place) Elem(from);
    }
    static void DestructArray(Elem* last, size_t number)
    {
        last += number - 1;
        for (size_t done = 0; done < number; ++done, --last)
            last->~Elem();
    }
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorGH : AllocatorBaseGH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorLH : AllocatorBaseLH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the constructor, the destructor, Reserve, ResizeNoConstruct)
template <class Elem, class AllocType, class PolicyType>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0) {}
    ~ArrayDataBase()
    {
        AllocType::DestructArray(Data, Size);
        AllocType::Free(Data);
    }

    void Reserve(const void*, unsigned __int64);

    void ResizeNoConstruct(const void* owner, unsigned __int64 wanted)
    {
        unsigned __int64 before = Size;

        if (wanted < before)
        {
            AllocType::DestructArray(Data + wanted, before - wanted);
            if (wanted < (Policy.GetCapacity() >> 1))
            {
                Reserve(owner, wanted);
            }
        }
        else if (wanted > Policy.GetCapacity())
        {
            Reserve(owner, wanted + (wanted >> 2));
        }
        Size = wanted;
    }

    Elem* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base, the constructor, PushBack)
template <class Elem, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<Elem, AllocType, PolicyType>
{
    typedef Elem Item;

    ArrayData() : ArrayDataBase<Elem, AllocType, PolicyType>() {}

    void PushBack(const Elem& item)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        AllocType::Construct(this->Data + this->Size - 1, item);
    }
};

// src: PDB 1.10.155 (class template, member Data, the constructor, GetSize, the element access, PushBack)
template <class DataType>
class ArrayBase
{
public:
    ArrayBase() : Data() {}

    size_t GetSize() const { return Data.Size; }
    const typename DataType::Item& operator[](size_t at) const { return Data.Data[at]; }
    void PushBack(const typename DataType::Item& item) { Data.PushBack(item); }

protected:
    DataType Data;
};

// src: PDB 1.10.155 (class template, base, the constructor)
template <class Elem, int StatTag = 2, class Policy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, Policy> >
{
public:
    Array() : ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, Policy> >() {}
};

// src: PDB 1.10.155 (class template, base)
template <class Elem, int StatTag = 2, class Policy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<Elem, AllocatorLH<Elem, StatTag>, Policy> >
{
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef and Release, both out of line)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, bases)
template <class Owner, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word, the releasing store, the acquiring load)
template <class Elem>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(Elem)> RawOps;
    union Overlay
    {
        Elem typed;
        long raw;
    };

public:
    static Elem ExchangeAdd_NoSync(volatile Elem* target, Elem amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
    static void Store_Release(volatile Elem* target, Elem value) { *target = value; }
    static Elem Load_Acquire(const volatile Elem* source) { return *source; }
};

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data union, the data descriptor with its size and release; the constructors, Clear, AppendString and CompareNoCase are out of line)
class String
{
protected:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
        // the size without the top flag bit
        size_t GetSize() const { return Size & ~(static_cast<size_t>(1) << 63); }
    };

    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    // the data pointer without the heap-type bits, read and masked through the class's data union
    union DataDescUnion
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    DataDesc* GetData() const
    {
        DataDescUnion bits;
        bits.pData = pData;
        bits.HeapTypeBits = bits.HeapTypeBits & ~static_cast<unsigned __int64>(3);
        return bits.pData;
    }

public:
    String(const char*);
    String(const String&);
    ~String() { GetData()->Release(); }
    const char* ToCStr() const { return GetData()->Data; }
    size_t GetSize() const { return GetData()->GetSize(); }
    void Clear();
    void AppendString(const char*, __int64 = -1);
    void operator+=(const char* text) { AppendString(text); }
    bool operator==(const char* text) const { return strcmp(GetData()->Data, text) == 0; }
    static int CompareNoCase(const char*, const char*);
};

// src: PDB 1.10.155 (class, base)
class StringLH : public String
{
};

// src: PDB 1.10.155 (class template, the atomic value, its acquiring load)
template <class Elem>
class AtomicValueBase
{
public:
    Elem Load_Acquire() const { return AtomicOps<Elem>::Load_Acquire(&Value); }

    volatile Elem Value;
};

// src: PDB 1.10.155 (class template, base)
template <class Elem>
class AtomicInt : public AtomicValueBase<Elem>
{
};

// src: PDB 1.10.155 (class template, base, the pointer access)
template <class Elem>
class AtomicPtr : public AtomicValueBase<Elem*>
{
public:
    Elem* operator->() const { return this->Load_Acquire(); }
    operator Elem*() const { return this->Load_Acquire(); }
};

class MutexImpl;
class WaitConditionImpl;

// src: PDB 1.10.155 (class, its bases and member pImpl as one gap, DoLock, Unlock, the scoped locker)
class Mutex
{
    unsigned char unknown000[0x28];

public:
    void DoLock();
    void Unlock();

    // src: PDB 1.10.155 (class, member pMutex, the constructor, the destructor)
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* target)
        {
            pMutex = target;
            pMutex->DoLock();
        }
        ~Locker() { pMutex->Unlock(); }
    };
};

// src: PDB 1.10.155 (class, member pImpl, Wait, NotifyAll)
class WaitCondition
{
    WaitConditionImpl* pImpl;

public:
    bool Wait(Mutex*, unsigned int = 0xffffffff);
    void NotifyAll();
};

namespace Render
{
template <class Coord>
class Rect;
template <class Coord>
class Point;
class Font;
}

namespace GFx
{
class ImageCreator;
class ImageFileHandlerRegistry;
class ParseControl;
class TaskManager;
class ZlibSupportBase;
class ASSupport;
class ResourceWeakLib;
class FileOpener;
class URLBuilder;
class FontPackParams;
class FontCompactorParams;
class ImagePackParamsBase;
class ResourceKey;
class ResourceLibBase;
class DisplayContext;
class DisplayObjectBase;
class MovieDefImpl;
class LoaderImpl;
class StateBagImpl;
class TempBindData;
class LoadStates;
class MovieBindProcess;

// src: PDB 1.10.155 (class template, the virtual destructor, LogError and LogWarning)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
    void LogError(const char*, ...) const;
    void LogWarning(const char*, ...) const;
};

// src: PDB 1.10.155 (class, the empty base of the file type constants)
class FileTypeConstants
{
};

// src: PDB 1.10.155 (class, base, the font library's state type, member SType)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_FontLib = 20
    };

protected:
    StateType SType;
};

class FontLib;

// src: PDB 1.10.155 (class, base, the first virtual slots, GetDefaultFontLibName, GetFontLib)
class StateBag : public FileTypeConstants
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(State::StateType, State*);
    virtual State* GetStateAddRef(State::StateType) const;

    inline Ptr<FontLib> GetFontLib() const;
    const char* GetDefaultFontLibName() const;
};

// src: PDB 1.10.155 (class, bases, member pLog, GetLog)
class LogState : public State, public LogBase<LogState>
{
    Ptr<Log> pLog;

public:
    Log* GetLog() const { return pLog ? pLog.GetPtr() : Log::Scaleform_Log_GetGlobalLog(); }
};

// src: PDB 1.10.155 (class, base)
class FontLib : public State
{
};

// src: PDB 1.10.155 (StateBag::GetFontLib, defined after the font library's class)
inline Ptr<FontLib> StateBag::GetFontLib() const
{
    return *(FontLib*)GetStateAddRef(State::State_FontLib);
}

class ImportVisitor;

// src: PDB 1.10.155 (class, base, members pFileOpener, pURLBulider, pImageCreator, pImageFileHandlerRegistry, pImportVisitor, pFontPackParams, pFontCompactorParams and pImagePackParams)
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    Ptr<FileOpener> pFileOpener;
    Ptr<URLBuilder> pURLBulider;
    Ptr<ImageCreator> pImageCreator;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    Ptr<ImportVisitor> pImportVisitor;
    Ptr<FontPackParams> pFontPackParams;
    Ptr<FontCompactorParams> pFontCompactorParams;
    Ptr<ImagePackParamsBase> pImagePackParams;
};

// src: PDB 1.10.155 (class, base, the loader's constants)
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadWaitCompletion = 1,
        LoadDisableImports = 0x100000
    };
};

// src: PDB 1.10.155 (class, base, the uses of a file, the location of a file)
class URLBuilder : public State
{
public:
    enum FileUse
    {
        File_Regular = 0,
        File_Import = 1
    };

    struct LocationInfo
    {
        FileUse Use;
        String FileName;
        String ParentPath;

        LocationInfo(FileUse kind, const String& name = "", const String& parent = "")
            : Use(kind), FileName(name), ParentPath(parent)
        {
        }
    };
};

// src: PDB 1.10.155 (class, the identifier of a resource)
class ResourceId
{
private:
    unsigned long Id;
};

class ResourceReport;

// src: PDB 1.10.155 (class, base, its friend ResourceWeakLib, the image type and the bitmap use, members RefCount and pLib, the first virtual slots, AddRef, Release, GetResourceType, GetResourceUse)
class Resource : public NewOverrideBase<2>
{
    friend class ResourceWeakLib;

public:
    enum ResourceType
    {
        RT_Image = 1
    };
    enum ResourceUse
    {
        Use_Bitmap = 1
    };

    virtual ~Resource();
    virtual ResourceKey GetKey();
    virtual unsigned int GetResourceTypeCode() const;
    virtual ResourceReport* GetResourceReport();

    void AddRef();
    void Release();

    // the type code's second byte
    ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xff00) >> 8); }
    // the type code's low byte
    ResourceUse GetResourceUse() const { return (ResourceUse)(GetResourceTypeCode() & 0xff); }

private:
    AtomicInt<long> RefCount;
    ResourceLibBase* pLib;
};

// src: PDB 1.10.155 (class, base)
class ImageResource : public Resource
{
};

// src: PDB 1.10.155 (class, base, ResolveTextureGlyphs)
class FontResource : public Resource
{
public:
    void ResolveTextureGlyphs();
};

// src: PDB 1.10.155 (class, base, the definition type, the identifier, its virtual slots)
class CharacterDef : public Resource
{
    ResourceId Id;

public:
    enum CharacterDefType
    {
        Unknown = 0
    };

    virtual CharacterDefType GetType() const;
    virtual void Display(DisplayContext&, DisplayObjectBase*);
    virtual bool DefPointTestLocal(const Render::Point<float>&, bool, const DisplayObjectBase*) const;
    virtual Render::Rect<float> GetBoundsLocal(float) const;
    virtual Render::Rect<float> GetRectBoundsLocal(float) const;
};

// src: PDB 1.10.155 (class, base, GetVersion and GetFrameCount)
class TimelineDef : public CharacterDef
{
public:
    virtual unsigned int GetVersion() const;
    virtual unsigned int GetFrameCount() const;
};

// src: PDB 1.10.155 (class, vfptr)
class ResourceReport
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (class, bases, the import visitor interface, the ActionScript 3 attribute, the pure virtual slots up to GetFileAttributes)
class MovieDef : public Resource, public StateBag
{
public:
    // src: PDB 1.10.155 (struct, the virtual destructor and Visit)
    struct ImportVisitor
    {
        virtual ~ImportVisitor() {}
        virtual void Visit(MovieDef*, MovieDef*, const char*) = 0;
    };

    enum FileAttrFlags
    {
        FileAttr_UseActionScript3 = 0x8
    };

    virtual unsigned int GetVersion() const = 0;
    virtual unsigned int GetLoadingFrame() const = 0;
    virtual float GetWidth() const = 0;
    virtual float GetHeight() const = 0;
    virtual unsigned int GetFrameCount() const = 0;
    virtual float GetFrameRate() const = 0;
    virtual Render::Rect<float> GetFrameRect() const = 0;
    virtual unsigned int GetSWFFlags() const = 0;
    virtual const char* GetFileURL() const = 0;
    virtual void WaitForLoadFinish(bool) const = 0;
    virtual void WaitForFrame(unsigned int) const = 0;
    virtual unsigned int GetFileAttributesA() const = 0;
};

// src: PDB 1.10.155 (class, bases, Visit)
class ImportVisitor : public State, public MovieDef::ImportVisitor, public FileTypeConstants
{
public:
    virtual void Visit(MovieDef*, MovieDef*, const char*) = 0;
};

// src: PDB 1.10.155 (class, base, the progress information, ProgressUpdate)
class ProgressHandler : public State
{
public:
    // src: PDB 1.10.155 (struct, members FileUrl, BytesLoaded, TotalBytes, FrameLoading and TotalFrames, the constructor)
    struct Info
    {
        String FileUrl;
        unsigned int BytesLoaded;
        unsigned int TotalBytes;
        unsigned int FrameLoading;
        unsigned int TotalFrames;

        Info(const String& url, unsigned int loaded, unsigned int total, unsigned int loading, unsigned int frames)
            : FileUrl(url), BytesLoaded(loaded), TotalBytes(total), FrameLoading(loading), TotalFrames(frames)
        {
        }
    };

    virtual void ProgressUpdate(const Info&) = 0;
};

class ResourceBinding;

// src: PDB 1.10.155 (struct, members pResource and pBinding, the constructor, the assignment)
struct ResourceBindData
{
    Ptr<Resource> pResource;
    ResourceBinding* pBinding;

    ResourceBindData()
    {
        pBinding = 0;
    }
    ResourceBindData& operator=(const ResourceBindData& from)
    {
        pResource = from.pResource;
        pBinding = from.pBinding;
        return *this;
    }
};

// src: PDB 1.10.155 (class, members pHeap, ResourceCount, pResources and Frozen with the lock as a gap, its friend MovieDefImpl, SetBindData, GetResourceData_Locked, GetResourceData)
class ResourceBinding
{
    friend class MovieDefImpl;

private:
    MemoryHeap* pHeap;
    volatile unsigned int ResourceCount;
    ResourceBindData* volatile pResources;
    unsigned char unknown018[0x28];
    volatile bool Frozen;
    unsigned char unknown048[0x8];

public:
    void SetBindData(unsigned int, const ResourceBindData&);
    void GetResourceData_Locked(ResourceBindData*, unsigned int) const;
    inline void GetResourceData(ResourceBindData* into, unsigned int slot) const
    {
        if (Frozen && (slot < ResourceCount))
            *into = pResources[slot];
        else
            GetResourceData_Locked(into, slot);
    }
};

// src: PDB 1.10.155 (class, the data interface with its slots up to CreateResource, members pInterface and hData, IsValid, CreateResource)
class ResourceData
{
public:
    class DataInterface
    {
    public:
        virtual ~DataInterface() {}
        virtual void AddRef(void*);
        virtual void Release(void*);
        virtual bool CreateResource(void*, ResourceBindData*, LoadStates*, MemoryHeap*) const = 0;
    };

protected:
    DataInterface* pInterface;
    void* hData;

public:
    bool IsValid() const { return pInterface != 0; }
    bool CreateResource(ResourceBindData* into, LoadStates* states, MemoryHeap* heap) const
    {
        return pInterface ? pInterface->CreateResource(hData, into, states, heap) : 0;
    }
};

// src: PDB 1.10.155 (class, the imported symbol, members Imports, SourceUrl, Frame, ImportIndex and pNext)
class ImportData
{
public:
    struct Symbol
    {
        String SymbolName;
        int CharacterId;
        unsigned int BindIndex;
    };

    ArrayLH<Symbol> Imports;
    StringLH SourceUrl;
    unsigned int Frame;
    unsigned int ImportIndex;
    AtomicPtr<ImportData> pNext;
};

// src: PDB 1.10.155 (struct, members Data, BindIndex and pNext)
struct ResourceDataNode
{
    ResourceData Data;
    unsigned int BindIndex;
    AtomicPtr<ResourceDataNode> pNext;
};

// src: PDB 1.10.155 (struct, members Id, pFontData, BindIndex and pNext)
struct FontDataUseNode
{
    ResourceId Id;
    Ptr<Render::Font> pFontData;
    unsigned int BindIndex;
    AtomicPtr<FontDataUseNode> pNext;
};

// src: PDB 1.10.155 (struct, members Frame, BytesLoaded, FontCount, ImportCount, ResourceCount, pImportData, pFontData, pResourceData and pNextFrame)
struct FrameBindData
{
    unsigned int Frame;
    unsigned int BytesLoaded;
    unsigned int FontCount;
    unsigned int ImportCount;
    unsigned int ResourceCount;
    ImportData* pImportData;
    FontDataUseNode* pFontData;
    ResourceDataNode* pResourceData;
    AtomicPtr<FrameBindData> pNextFrame;
};

// src: PDB 1.10.155 (class, base, members mMutex, WC and LoadFinished, GetMutex, UpdateNotify, WaitForNotify, NotifyLoadFinished)
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
{
    Mutex mMutex;
    WaitCondition WC;
    bool LoadFinished;

public:
    Mutex& GetMutex() { return mMutex; }
    void UpdateNotify() { WC.NotifyAll(); }
    void WaitForNotify() { WC.Wait(&mMutex); }
    void NotifyLoadFinished()
    {
        Mutex::Locker guard(&mMutex);
        LoadFinished = true;
        WC.NotifyAll();
    }
};

// src: PDB 1.10.155 (struct, the file length; the rest of the header as one gap)
struct MovieHeaderData
{
    unsigned long FileLength;
    unsigned char unknown004[0x7c];
};

// src: PDB 1.10.155 (class, bases, the load states, the binding data, member pData, its load data, GetFileBytes, GetFileAttributes)
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieLoadState
    {
        LS_Uninitialized = 0,
        LS_LoadingFrames = 1,
        LS_LoadFinished = 2,
        LS_LoadCanceled = 3
    };

    // src: PDB 1.10.155 (struct, members pFrameData, pFrameDataLast, pImports, pImportsLast, pFonts, pFontsLast, pResourceNodes and pResourceNodesLast)
    struct DefBindingData
    {
        AtomicPtr<FrameBindData> pFrameData;
        FrameBindData* pFrameDataLast;
        AtomicPtr<ImportData> pImports;
        ImportData* pImportsLast;
        AtomicPtr<FontDataUseNode> pFonts;
        FontDataUseNode* pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode* pResourceNodesLast;
    };

    // src: PDB 1.10.155 (class, base; its members as one gap)
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    protected:
        unsigned char unknown010[0x28];
    };
    // src: PDB 1.10.155 (class, base, members FileURL, Header, FileAttributes, LoadState, pFrameUpdate and BindData with gaps, its friends, the public GetFirstFrameBindData)
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDataDef;
        friend class LoadProcess;
        friend class MovieDefImpl;
        friend class MovieBindProcess;

        unsigned char unknown038[0x10];
        StringLH FileURL;
        MovieHeaderData Header;
        unsigned int FileAttributes;
        unsigned char unknown0d4[0x10];
        MovieLoadState LoadState;
        unsigned char unknown0e8[0x10];
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData BindData;
        unsigned char unknown140[0xd0];

    public:
        FrameBindData* GetFirstFrameBindData() const { return BindData.pFrameData; }
    };

    unsigned long GetFileBytes() const { return pData->Header.FileLength; }
    unsigned int GetFileAttributesA() const { return pData->FileAttributes; }

    unsigned char unknown028[0x18];
    Ptr<LoadTaskData> pData;
};

// src: PDB 1.10.155 (class, base, the bind states, members pStateBag, pLoaderImpl, pBindStates and pBindData, the binding data)
class MovieDefImpl : public MovieDef
{
public:
    enum BindStateType
    {
        BS_NotStarted = 0,
        BS_InProgress = 1,
        BS_Finished = 2,
        BS_Canceled = 3,
        BS_Error = 4,
        BS_StateMask = 0xf,
        BSF_Frame1Loaded = 0x100,
        BSF_LastFrameLoaded = 0x200
    };

    // src: PDB 1.10.155 (class, base, its friends, members pHeap, pDataDef, pDefImpl_Unsafe, LoadFlags, ResourceBinding, BindState, pBindUpdate, BindingFrame, BytesLoaded and BindingCanceled with the import tables as one gap, the accessors, GetMovieDefImplAddRef, SetBindState, ResolveImport, ResolveImportThroughFontLib)
    class BindTaskData : public RefCountBase<BindTaskData, 2>
    {
        friend class MovieDefImpl;
        friend class MovieBindProcess;

        MemoryHeap* pHeap;
        Ptr<MovieDataDef> pDataDef;
        MovieDefImpl* pDefImpl_Unsafe;
        unsigned int LoadFlags;
        GFx::ResourceBinding ResourceBinding;
        unsigned char unknown080[0x60];
        volatile unsigned int BindState;
        Ptr<LoadUpdateSync> pBindUpdate;
        volatile unsigned int BindingFrame;
        volatile unsigned long BytesLoaded;
        volatile bool BindingCanceled;

    public:
        MemoryHeap* GetBindDataHeap() const { return pHeap; }
        MovieDataDef* GetDataDef() const { return pDataDef; }
        MovieDefImpl* GetMovieDefImplAddRef();
        void SetBindState(unsigned int);
        unsigned int GetBindState() const { return BindState; }
        BindStateType GetBindStateType() const { return (BindStateType)(BindState & BS_StateMask); }
        unsigned int GetBindStateFlags() const { return BindState & ~BS_StateMask; }
        LoadUpdateSync* GetBindUpdateSync() const { return pBindUpdate; }
        void ResolveImport(ImportData*, MovieDefImpl*, LoadStates*, bool);
        bool ResolveImportThroughFontLib(ImportData*);
    };

    Ptr<StateBagImpl> pStateBag;
    Ptr<LoaderImpl> pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<BindTaskData> pBindData;
};

// src: PDB 1.10.155 (class, base, members pBindStates, pLog, pProgressHandler, pTaskManager, RelativePath and ThreadedLoading with gaps, CloneForImport and the accessors)
class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    Ptr<ParseControl> pParseControl;
    Ptr<ProgressHandler> pProgressHandler;
    Ptr<TaskManager> pTaskManager;
    unsigned char unknown038[0x30];
    String RelativePath;
    bool ThreadedLoading;
    unsigned char unknown078[0x18];

    LoadStates* CloneForImport() const;

    MovieDefBindStates* GetBindStates() const { return pBindStates.GetPtr(); }
    LogState* GetLogState() const { return pLog; }
    Log* GetLog() const { return pLog ? pLog->GetLog() : 0; }
    ProgressHandler* GetProgressHandler() const { return pProgressHandler; }
    FontPackParams* GetFontPackParams() const { return pBindStates->pFontPackParams; }
    const String& GetRelativePath() const { return RelativePath; }
    bool IsThreadedLoading() const { return ThreadedLoading || pTaskManager; }
};

// src: PDB 1.10.155 (class, bases, the load stack item, CreateMovie_LoadState)
class LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
{
public:
    // src: PDB 1.10.155 (struct, members pDefImpl and pNext, the constructor)
    struct LoadStackItem
    {
        LoadStackItem(MovieDefImpl* owner) : pDefImpl(owner), pNext(NULL) {}
        MovieDefImpl* pDefImpl;
        LoadStackItem* pNext;
    };

    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const URLBuilder::LocationInfo&, unsigned int, LoadStackItem* = 0,
                                               size_t = 0);
};

// src: PDB 1.10.155 (class, base, the virtual destructor and Execute; the task id and state as one gap)
class Task : public RefCountBase<Task, 2>
{
public:
    virtual ~Task();
    virtual void Execute() = 0;

protected:
    unsigned char unknown010[0x8];
};

// src: PDB 1.10.155 (class, base, member pLoadStates)
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates> pLoadStates;
};

// src: PDB 1.10.155 (class, its virtual slots up to AddResource; its reference-count base is not written, the function never counts it)
class ImagePacker
{
public:
    virtual ~ImagePacker();
    virtual void SetBindData(MovieDefImpl::BindTaskData*) = 0;
    virtual void AddImageFromResource(ImageResource*, const char*) = 0;
    virtual void AddResource(ResourceDataNode*, ImageResource*) = 0;
};

// src: PDB 1.10.155 (class, base, members pFrameBindData, GlyphTextureIdGen, pImagePacker, pBindData, pDataDef, Stripped, pLoadStack and pTempBindData, BindNextFrame, the bind state accessors, GetNextFrameBindData, FinishBinding)
class MovieBindProcess : public LoaderTask
{
    FrameBindData* pFrameBindData;
    ResourceId GlyphTextureIdGen;
    Ptr<ImagePacker> pImagePacker;
    Ptr<MovieDefImpl::BindTaskData> pBindData;
    MovieDataDef* pDataDef;
    bool Stripped;
    LoaderImpl::LoadStackItem* pLoadStack;
    TempBindData* pTempBindData;

public:
    MovieDefImpl::BindStateType BindNextFrame();

    void SetBindState(unsigned int state)
    {
        if (pBindData)
            pBindData->SetBindState(state);
    }
    unsigned int GetBindState() const { return pBindData->GetBindState(); }
    MovieDefImpl::BindStateType GetBindStateType() const { return pBindData->GetBindStateType(); }
    unsigned int GetBindStateFlags() const { return pBindData->GetBindStateFlags(); }

    FrameBindData* GetNextFrameBindData()
    {
        if (pFrameBindData)
            return pFrameBindData->pNextFrame;
        return pDataDef->pData->GetFirstFrameBindData();
    }

    void FinishBinding();
};

void GFx_GenerateFontBitmaps(FontPackParams*, const Array<FontResource*, 2, ArrayDefaultPolicy>&, ImageCreator*, Log*, ResourceId*,
                             MemoryHeap*, bool);

// MatchFileNames (src: PDB 1.10.155): the shared map's only name at this address is a placeholder-kind name, not the
// function's own.
bool Scaleform_GFx_MatchFileNames(const String&, const String&);

// src: PC_PDB_2019 0x1421f6b40
MovieDefImpl::BindStateType MovieBindProcess::BindNextFrame()
{
    // after a cancel the bind data may already be gone
    if (!pBindData)
        return MovieDefImpl::BS_Canceled;

    MovieDefImpl::BindStateType first = GetBindStateType();

    if (first != MovieDefImpl::BS_InProgress)
    {
        if (first == MovieDefImpl::BS_NotStarted)
        {
            SetBindState(MovieDefImpl::BS_InProgress | GetBindStateFlags());
        }
        else
        {
            return first;
        }
    }

    // the next frame's data, waiting for the loader when it is not there yet
    FrameBindData* frame = GetNextFrameBindData();

    if (!frame)
    {
        MovieDataDef::LoadTaskData* loading = pDataDef->pData;

        Mutex::Locker guard(&loading->pFrameUpdate->GetMutex());
        frame = GetNextFrameBindData();
        while ((frame == 0) &&
               (loading->LoadState == MovieDataDef::LS_LoadingFrames) &&
               !pBindData->BindingCanceled)
        {
            loading->pFrameUpdate->WaitForNotify();
            frame = GetNextFrameBindData();
        }
        if (loading->LoadState == MovieDataDef::LS_LoadCanceled)
            pBindData->BindingCanceled = true;
    }

    if (!frame || pBindData->BindingCanceled)
    {
        // a failed load ends the binding too
        FinishBinding();
        MovieDefImpl::BindStateType ending = pBindData->BindingCanceled ?
                        MovieDefImpl::BS_Canceled : MovieDefImpl::BS_Error;
        SetBindState(ending | GetBindStateFlags());
        Ptr<LoadUpdateSync> sync = pBindData->GetBindUpdateSync();
        pBindData = 0;
        sync->NotifyLoadFinished();
        return ending;
    }

    pFrameBindData = frame;

    LoadStates* states = pLoadStates;
    unsigned int flags = pBindData->LoadFlags;

    // the frame's imports
    if (!(flags & Loader::LoadDisableImports))
    {
        unsigned int index;
        ImportData* import = frame->pImportData;

        Ptr<FontLib> fontLib;
        Ptr<MovieDefImpl> self = *pBindData->GetMovieDefImplAddRef();
        if (self)
        {
            fontLib = self->GetFontLib();
        }

        for (index = 0; index < frame->ImportCount;
                        index++, import = import->pNext)
        {
            const String& url = import->SourceUrl;

            // the IME candidate list font, or a font library file, is taken from the font library
            if ((import->Imports.GetSize() > 0 && import->Imports[0].SymbolName == "$IMECandidateListFont") ||
                (fontLib && ((self && Scaleform_GFx_MatchFileNames(url, self->GetDefaultFontLibName())) ||
                             Scaleform_GFx_MatchFileNames(url, String("gfxfontlib.swf")))))
            {
                pBindData->ResolveImportThroughFontLib(import);
                continue;
            }

            MovieDefImpl* imported = 0;

            Ptr<LoadStates> importStates = *states->CloneForImport();
            unsigned int importFlags = flags | Loader::LoadWaitCompletion;

            // this file joins the load stack while its import loads
            LoaderImpl::LoadStackItem loadStack(pBindData->pDefImpl_Unsafe);
            if (!pLoadStack)
                pLoadStack = &loadStack;
            else
            {
                LoaderImpl::LoadStackItem* last = pLoadStack;
                while (last->pNext)
                    last = last->pNext;
                last->pNext = &loadStack;
            }

            // a stripped file tries the import's .gfx file first
            if (Stripped && (url.GetSize() > 4) &&
                    (String::CompareNoCase(url.ToCStr() +
                    (url.GetSize() - 4), ".swf") == 0))
            {
                URLBuilder::LocationInfo loc(URLBuilder::File_Import,
                                             url, states->GetRelativePath());
                loc.FileName.Clear();
                loc.FileName.AppendString(url.ToCStr(), url.GetSize() - 4);
                loc.FileName += ".gfx";

                imported = LoaderImpl::CreateMovie_LoadState(importStates,
                                                             loc, importFlags, pLoadStack);
            }

            if (!imported)
            {
                URLBuilder::LocationInfo loc(URLBuilder::File_Import,
                                             url, states->GetRelativePath());
                imported = LoaderImpl::CreateMovie_LoadState(importStates,
                                                             loc, importFlags, pLoadStack);
            }

            // and leaves it again
            if (pLoadStack == &loadStack)
                pLoadStack = NULL;
            else
            {
                LoaderImpl::LoadStackItem* last = pLoadStack;
                while (last->pNext)
                {
                    if (last->pNext == &loadStack)
                    {
                        last->pNext = last->pNext->pNext;
                        break;
                    }
                    last = last->pNext;
                }
            }

            // an import must use the same ActionScript version as this file
            if (imported &&
                ((imported->GetFileAttributesA() & MovieDef::FileAttr_UseActionScript3) !=
                 (pDataDef->GetFileAttributesA() & MovieDef::FileAttr_UseActionScript3)))
            {
                imported->Release();
                imported = NULL;
                if (states->GetLogState())
                    states->GetLogState()->LogError("ActionScript version mismatched between main and import '%s' files",
                        url.ToCStr());
            }

            if (!imported)
            {
                FinishBinding();
                SetBindState(MovieDefImpl::BS_Error | GetBindStateFlags());
                return MovieDefImpl::BS_Error;
            }
            else
            {
                bool itself = (imported->pBindData == pBindData);
                if (itself && states->GetLogState())
                    states->GetLogState()->LogWarning("Self recursive import detected in '%s'",
                                                      url.ToCStr());

                pBindData->ResolveImport(import, imported, states, itself);

                // the import visitor hears of each resolved import
                ImportVisitor* visitor = states->GetBindStates()->pImportVisitor;
                if (visitor)
                {
                    Ptr<MovieDefImpl> owner = *pBindData->GetMovieDefImplAddRef();
                    if (owner)
                        visitor->Visit(owner, imported, url.ToCStr());
                }

                imported->Release();
            }
        }
    }

    // the frame's resources
    ResourceDataNode* node = frame->pResourceData;
    unsigned int made;
    ResourceBinding& binding = pBindData->ResourceBinding;
    MemoryHeap* heap = pBindData->GetBindDataHeap();

    for (made = 0; made < frame->ResourceCount; made++, node = node->pNext)
    {
        // a node without data keeps its slot empty
        if (node->Data.IsValid())
        {
            ResourceBindData bd;
            bd.pBinding = &binding;
            bd.pResource = 0;

            if (!pBindData->BindingCanceled && node->Data.CreateResource(&bd, states, heap))
            {
                if (pImagePacker && bd.pResource->GetResourceType() == Resource::RT_Image)
                {
                    if (bd.pResource->GetResourceUse() == Resource::Use_Bitmap)
                    {
                        ImageResource* image = (ImageResource*)(Resource*)bd.pResource;
                        pImagePacker->AddResource(node, image);
                    }
                }

                binding.SetBindData(node->BindIndex, bd);
            }
            else
            {
                if (pBindData->BindingCanceled)
                {
                    FinishBinding();
                    SetBindState(MovieDefImpl::BS_Canceled | GetBindStateFlags());
                    Ptr<LoadUpdateSync> sync = pBindData->GetBindUpdateSync();
                    pBindData = 0;
                    sync->NotifyLoadFinished();
                    return MovieDefImpl::BS_Canceled;
                }

                binding.SetBindData(node->BindIndex, bd);
            }
        }
    }

    // the fonts of this frame
    if (frame->FontCount)
    {
        Array<FontResource*> fonts;

        FontDataUseNode* use = frame->pFontData;
        unsigned int seen;

        for (seen = 0; seen < frame->FontCount;
                       seen++, use = use->pNext)
        {
            ResourceBindData rbd;
            binding.GetResourceData(&rbd, use->BindIndex);

            if (rbd.pResource)
            {
                FontResource* font = (FontResource*)rbd.pResource.GetPtr();
                font->ResolveTextureGlyphs();
                fonts.PushBack(font);
            }
        }

        if (fonts.GetSize())
        {
            if (states->GetFontPackParams() != 0)
            {
                GFx_GenerateFontBitmaps(states->GetFontPackParams(), fonts,
                    states->GetBindStates()->pImageCreator,
                    states->GetLog(),
                    &GlyphTextureIdGen,
                    heap,
                    states->IsThreadedLoading());
            }
        }
    }

    // the frame is bound: advance
    pBindData->BytesLoaded = frame->BytesLoaded;

    AtomicOps<unsigned int>::Store_Release(&pBindData->BindingFrame, pBindData->BindingFrame + 1);

    if (pBindData->BindingFrame == 1)
    {
        SetBindState(GetBindState() | MovieDefImpl::BSF_Frame1Loaded);
    }

    if (pBindData->BindingFrame == pDataDef->GetFrameCount())
    {
        // the last frame counts the whole file
        pBindData->BytesLoaded = pDataDef->GetFileBytes();

        FinishBinding();
        SetBindState(MovieDefImpl::BS_Finished |
                     GetBindStateFlags() | MovieDefImpl::BSF_LastFrameLoaded);
    }

    ProgressHandler* progress = states->GetProgressHandler();
    if (progress)
    {
        progress->ProgressUpdate(ProgressHandler::Info(pBindData->GetDataDef()->pData->FileURL,
            pBindData->BytesLoaded, pBindData->GetDataDef()->GetFileBytes(),
            pBindData->BindingFrame, pBindData->GetDataDef()->GetFrameCount()));
    }

    return GetBindStateType();
}

// @f4-second-body 0x1421fddf0
// src: PC_PDB_2019 0x1421fddf0
void MovieDefImpl::BindTaskData::SetBindState(unsigned int state)
{
    if (pBindUpdate)
    {
        Mutex::Locker guard(&pBindUpdate->GetMutex());
        BindState = state;
        pBindUpdate->UpdateNotify();
    }
    else
        BindState = state;
}
}
}
}   // namespace f4m_1421f6b40

// @f4 0x1421f8260
// Scaleform::GFx::MovieDefImpl::CreateInstance   gfx_moviedef.cpp:1796
namespace f4m_1421f8270 {
// src: PC_PDB_2019 0x1421f8270 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; gaps and unnamed virtual slots are named by offset)
namespace Scaleform
{
    class MemoryHeap;
    class AmpMovieObjectDesc;

    // src: PDB 1.10.155 (class, the count of the shared objects with the virtual destructor)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

    protected:
        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef, Release)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Subject, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(Obj& robj) : pObject(&robj) {}
        Ptr(Obj* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        Ptr(const Ptr<Obj>& source)
        {
            if (source.pObject)
                source.pObject->AddRef();
            pObject = source.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Obj* operator->() const { return pObject; }
        operator Obj*() const { return pObject; }

    protected:
        Obj* pObject;
    };

    namespace Render
    {
        class ThreadCommandQueue;
    }

    namespace GFx
    {
        class MovieDef;
    }

    // src: PDB 1.10.155 (class, base, the slots up to SetMovieDef; the earlier ones are named by offset)
    class AmpStats : public RefCountBase<AmpStats, 2>
    {
    public:
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void SetMovieDef(GFx::MovieDef* pmovieDef) = 0;
    };

    namespace GFx
    {
        class MemoryContext;
        class MemoryParams;
        class ExporterInfo;
        class ResourceReport;
        class StateBagImpl;
        class LoaderImpl;
        class MovieDefBindStates;
        class ResourceBinding;
        class MovieDefImpl;
        class MovieImpl;

        // src: PDB 1.10.155 (class, base, the state type and the state kinds the text names)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_ActionControl = 3,
                State_AS2Support = 0x26,
                State_AS3Support = 0x27
            };

            virtual ~State();

        protected:
            StateType SType;
        };

        // src: PDB 1.10.155 (class, base, the action flags)
        class ActionControl : public State
        {
        public:
            unsigned int ActionFlags;
        };

        // src: PDB 1.10.155 (class, base, the movie creation slot)
        class ASSupport : public State
        {
        public:
            virtual MovieImpl* CreateMovie(MemoryContext* memContext) = 0;
        };

        // src: PDB 1.10.155 (class, empty base)
        class FileTypeConstants
        {
        };

        // src: PDB 1.10.155 (class, base, the first four slots, the state accessors the text uses)
        class StateBag : public FileTypeConstants
        {
        protected:
            virtual StateBag* GetStateBagImpl() const;

        public:
            virtual ~StateBag();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            inline void SetActionControl(ActionControl* pac) { SetState(State::State_ActionControl, pac); }
            inline Ptr<ASSupport> GetAS2Support() const { return *static_cast<ASSupport*>(GetStateAddRef(State::State_AS2Support)); }
            inline Ptr<ASSupport> GetAS3Support() const { return *static_cast<ASSupport*>(GetStateAddRef(State::State_AS3Support)); }
        };

        // src: PDB 1.10.155 (class, the base of the interface to the movie definition)
        class MovieDef;
        class Movie;

        // src: PDB 1.10.155 (class, base, the root of the script side; the slots before Init are named by offset)
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
        {
        public:
            virtual ~ASMovieRootBase();
            virtual void unknown008() = 0;
            virtual void unknown010() = 0;
            virtual void unknown018() = 0;
            virtual void unknown020() = 0;
            virtual void unknown028() = 0;
            virtual void unknown030() = 0;
            virtual void unknown038() = 0;
            virtual void unknown040() = 0;
            virtual void unknown048() = 0;
            virtual void unknown050() = 0;
            virtual void unknown058() = 0;
            virtual void unknown060() = 0;
            virtual void unknown068() = 0;
            virtual void unknown070() = 0;
            virtual void unknown078() = 0;
            virtual void unknown080() = 0;
            virtual bool Init(MovieDefImpl* pmovieDef) = 0;

            MovieImpl* pMovieImpl;
            Ptr<ASSupport> pASSupport;
            unsigned char AVMVersion;
        };

        // src: PDB 1.10.155 (class, bases, members; the slots before Advance are named by offset)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        public:
            virtual ~Movie();
            virtual MovieDef* GetMovieDef() const = 0;
            virtual void unknown010() = 0;
            virtual void unknown018() = 0;
            virtual void unknown020() = 0;
            virtual void unknown028() = 0;
            virtual void unknown030() = 0;
            virtual void unknown038() = 0;
            virtual void unknown040() = 0;
            virtual void unknown048() = 0;
            virtual void unknown050() = 0;
            virtual void unknown058() = 0;
            virtual void unknown060() = 0;
            virtual void unknown068() = 0;
            virtual void unknown070() = 0;
            virtual void unknown078() = 0;
            virtual void unknown080() = 0;
            virtual void unknown088() = 0;
            virtual void unknown090() = 0;
            virtual void unknown098() = 0;
            virtual void unknown0a0() = 0;
            virtual void unknown0a8() = 0;
            virtual void unknown0b0() = 0;
            virtual void unknown0b8() = 0;
            virtual float Advance(float deltaT, unsigned int frameCatchUpCount, bool capture) = 0;

            void Release();

            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (class, base, members AdvanceStats and pRTCommandQueue, Init, SetThreadCommandQueue); the rest are gaps
        class MovieImpl : public Movie
        {
        public:
            bool Init(MovieDefImpl* pmovieDef)
            {
                return pASMovieRoot->Init(pmovieDef);
            }

            void SetThreadCommandQueue(Render::ThreadCommandQueue* p) { pRTCommandQueue = p; }

            unsigned char unknown020[0x10];
            Ptr<AmpStats> AdvanceStats;
            unsigned char unknown038[0x30c8];
            Render::ThreadCommandQueue* pRTCommandQueue;
            unsigned char unknown3108[0x38];
        };

        // src: PDB 1.10.155 (struct ResourceKey)
        struct ResourceKey
        {
            struct KeyInterface;

            KeyInterface* pKeyInterface;
            void* hKeyData;
        };

        // src: PDB 1.10.155 (class Resource: the first slots and the count)
        class Resource
        {
        public:
            virtual ~Resource();
            virtual ResourceKey GetKey();
            virtual unsigned int GetResourceTypeCode() const;
            virtual ResourceReport* GetResourceReport();

            unsigned char unknown008[0x8];
            void* pLib;
        };

        // src: PDB 1.10.155 (class MovieDataDef: the data pointer; its nested LoadTaskData holds the header and the file attributes)
        class MovieDataDef
        {
        public:
            class LoadTaskData
            {
                friend class MovieDataDef;

            public:
                enum FileAttrType
                {
                    FileAttr_UseActionScript3 = 8
                };

            private:
                unsigned char unknown000[0xd0];
                unsigned int FileAttributes;
                unsigned char unknown0d4[0x13c];
            };

            int GetASVersion() const { return (pData->FileAttributes & LoadTaskData::FileAttr_UseActionScript3) ? 3 : 2; }

            unsigned char unknown000[0x38];
            int MovieType;
            unsigned char unknown03c[0x4];
            Ptr<LoadTaskData> pData;
        };

        // src: PDB 1.10.155 (class MovieDef: the pure virtual slots 4 to 27, declared where the PDB declares them)
        class MovieDef : public Resource, public StateBag
        {
        public:
            class ImportVisitor;
            class ResourceVisitor;

            virtual unsigned int GetVersion() const = 0;
            virtual unsigned int GetLoadingFrame() const = 0;
            virtual float GetWidth() const = 0;
            virtual float GetHeight() const = 0;
            virtual unsigned int GetFrameCount() const = 0;
            virtual float GetFrameRate() const = 0;
            virtual unsigned int GetSWFFlags() const = 0;
            virtual const char* GetFileURL() const = 0;
            virtual void WaitForLoadFinish(bool cancel) const = 0;
            virtual void WaitForFrame(unsigned int frame) const = 0;
            virtual unsigned int GetFileAttributesA() const = 0;
            virtual unsigned int GetMetadata(char* pbuff, unsigned int buffSize) const = 0;
            virtual MemoryHeap* GetLoadDataHeap() const = 0;
            virtual MemoryHeap* GetBindDataHeap() const = 0;
            virtual MemoryHeap* GetImageHeap() const = 0;
            virtual Resource* GetMovieDataResource() const = 0;
            virtual const ExporterInfo* GetExporterInfo() const = 0;
            virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams, bool debugHeap) = 0;
            virtual Movie* CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue) = 0;
            virtual Movie* CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue) = 0;
        };

        // src: PDB 1.10.155 (class MovieDefImpl: the bind data holds the data definition)
        class MovieDefImpl : public MovieDef
        {
        public:
            class BindTaskData : public RefCountBase<BindTaskData, 2>
            {
            public:
                MovieDataDef* GetDataDef() const { return pDataDef; }

                MemoryHeap* pHeap;
                Ptr<MovieDataDef> pDataDef;
                unsigned char unknown020[0xe0];
            };

            virtual Movie* CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue);

            MovieDataDef* GetDataDef() const { return pBindData->GetDataDef(); }
            Ptr<ASSupport> GetASSupport() const;

            Ptr<StateBagImpl> pStateBag;
            Ptr<LoaderImpl> pLoaderImpl;
            Ptr<MovieDefBindStates> pBindStates;
            Ptr<BindTaskData> pBindData;
        };

        // src: PC_PDB_2019 0x1421f9400 (function name)
        // @f4-second-body 0x1421f9400
        Ptr<ASSupport> MovieDefImpl::GetASSupport() const
        {
            int avmVersion = GetDataDef()->GetASVersion();
            ASSupport* chosen = 0;
            if (avmVersion <= 2)
                chosen = GetAS2Support();
            else
                chosen = GetAS3Support();
            if (chosen == 0)
                return 0;
            return chosen;
        }

        // src: PC_PDB_2019 0x1421f8270
        Movie* MovieDefImpl::CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue)
        {
            ASSupport* scriptSupport = GetASSupport();
            if (scriptSupport == 0)
                return 0;

            MovieImpl* newMovie = scriptSupport->CreateMovie(memContext);
            if (newMovie == 0)
                return 0;

            if (actionControl != 0)
                newMovie->SetActionControl(actionControl);

            if (!newMovie->Init(this))
            {
                newMovie->Release();
                return 0;
            }

            if (newMovie->AdvanceStats)
                newMovie->AdvanceStats->SetMovieDef(newMovie->GetMovieDef());

            newMovie->SetThreadCommandQueue(queue);

            if (initFirstFrame)
                newMovie->Advance(0.0f, 0, true);

            return newMovie;
        }
    }
}
}   // namespace f4m_1421f8270

// @f4 0x1421f8ef0
// Scaleform::GFx::MovieBindProcess::FinishBinding   gfx_moviedef.cpp:1732
namespace f4m_1421f8f00 {
extern "C" {
extern void (__stdcall * imp_EnterCriticalSection)(void*);
extern void (__stdcall * imp_LeaveCriticalSection)(void*);
extern void* DAT_142eca820[];
extern void* DAT_142eca150[];
}

namespace Scaleform
{
namespace GFx
{

class Resource
{
public:
    virtual ~Resource();
    bool AddRef_NotZero();
    void Release();
};

class ImagePacker
{
public:
    virtual void Reset();
    virtual void AddImage();
    virtual void AddSubImage();
    virtual void SetParams();
    virtual void Pack();
    virtual void Finish();
};

class TempBindData;

// Stack-allocated visitor passed to MovieDefImpl::VisitResources during binding.
struct ResourceVisitor
{
    void** pVtable;
    ImagePacker* pImagePacker;
    TempBindData* pTempBindData;

    ~ResourceVisitor()
    {
        pVtable = DAT_142eca150;
    }
};

class MovieDefImpl : public Resource
{
public:
    virtual void VSlot01(); virtual void VSlot02(); virtual void VSlot03();
    virtual void VSlot04(); virtual void VSlot05(); virtual void VSlot06(); virtual void VSlot07();
    virtual void VSlot08(); virtual void VSlot09(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25();
    virtual void VisitResources(ResourceVisitor* pVisitor, unsigned int visitMask);
};

// Shared cross-thread state for a background MovieBindProcess loader task.
class BindTaskData
{
public:
    uint8_t headerData[0x20];
    MovieDefImpl* pMovieDef;
    uint8_t stateData[0x48];
    volatile bool BindingComplete;
    uint8_t trailingData[0x27];
    uint8_t lockStorage[0x28];
};

// RAII critical-section guard for BindTaskData's lock.
struct CriticalSectionLocker
{
    void* pLock;

    explicit CriticalSectionLocker(void* pCriticalSection)
        : pLock(pCriticalSection)
    {
        imp_EnterCriticalSection(pLock);
    }

    ~CriticalSectionLocker()
    {
        imp_LeaveCriticalSection(pLock);
    }
};

// src: PC_PDB_2019 Scaleform::GFx::MovieBindProcess
class MovieBindProcess
{
public:
    uint8_t baseFields[0x30];
    ImagePacker* pImagePacker;
    BindTaskData* pBindData;
    uint8_t loaderFields[0x18];
    TempBindData* pTempBindData;

    void FinishBinding();
};

} // namespace GFx
} // namespace Scaleform

static inline Scaleform::GFx::MovieDefImpl* AcquireBoundMovieDef(Scaleform::GFx::BindTaskData* pBindData)
{
    Scaleform::GFx::CriticalSectionLocker lock(pBindData->lockStorage);
    if (pBindData->pMovieDef && pBindData->pMovieDef->AddRef_NotZero())
    {
        return pBindData->pMovieDef;
    }
    return 0;
}

// Finishes packing bound movie resources if an image packer is active, then marks
// the shared BindTaskData as complete for waiting threads.
// src: PC_PDB_2019 0x1421f8f00
void Scaleform::GFx::MovieBindProcess::FinishBinding()
{
    if (pImagePacker)
    {
        ResourceVisitor visitor;
        visitor.pVtable = DAT_142eca820;
        visitor.pImagePacker = pImagePacker;
        visitor.pTempBindData = pTempBindData;

        MovieDefImpl* pMovieDef = AcquireBoundMovieDef(pBindData);
        pMovieDef->VisitResources(&visitor, 2);
        pImagePacker->Finish();
        if (pMovieDef)
        {
            pMovieDef->Release();
        }
    }
    pBindData->BindingComplete = true;
}
}   // namespace f4m_1421f8f00

// @f4 0x1421f93f0
// Scaleform::GFx::MovieDefImpl::GetASSupport   gfx_moviedef.cpp:2428
namespace f4m_1421f9400 {
namespace Scaleform {

class MemoryHeap;

// src: PC_PDB_2019 0x14210ebf0
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release(); // src: PC_PDB_2019 0x14210ec90

private:
    int RefCount; // src: reasoned name for the intrusive reference count
};

// src: PC_PDB_2019 0x1421f9400
template <class T>
class Ptr {
public:
    Ptr(T* object)
    {
        if (object) {
            object->AddRef();
            pObject = object;
        } else {
            pObject = nullptr;
        }
    }

    Ptr(const Ptr& other) : Ptr(other.pObject) {}

    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

namespace GFx {

class ResourceLibBase;
class LoadUpdateSync;
class StateBagImpl;
class LoaderImpl;
class MovieDefBindStates;
class ExecuteTag;
struct FrameBindData; // src: PC_PDB_2019 0x1421f9e10

// src: PC_PDB_2019 0x1421281b0
class Resource {
public:
    virtual ~Resource();

private:
    int RefCount;           // src: reasoned name for the resource reference count
    ResourceLibBase* pLib; // src: reasoned name for the owning resource library
};

// src: PC_PDB_2019 0x1421016c0
class State : public RefCountVImpl {
public:
    enum StateType {
        State_AS2Support = 0x26,
        State_AS3Support = 0x27,
    };
};

class ASSupport : public State {}; // src: PC_PDB_2019 0x142113870

// src: PC_PDB_2019 0x1421fb8f0
class StateBag {
public:
    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(State::StateType type, State* state);
    virtual State* GetStateAddRef(State::StateType type) const;

    // src: reasoned name for selecting the ActionScript support state
    State* GetASSupportAddRef(int version) const
    {
        if (version <= 2)
            return GetStateAddRef(State::State_AS2Support);
        return GetStateAddRef(State::State_AS3Support);
    }
};

// src: PC_PDB_2019 0x142113000
class MovieDef : public Resource, public StateBag {};

// src: PC_PDB_2019 0x142137170
class CharacterDef : public Resource {
    unsigned int Id;
};

// src: PC_PDB_2019 0x14239d820
class TimelineDef : public CharacterDef {
protected:
    struct Frame {
        ExecuteTag** pTags;
        unsigned int TagCount;
    };
};

// src: PC_PDB_2019 0x1421f6b10
struct MovieHeaderData {
    float FrameRectLeft;
    float FrameRectTop;
    float FrameRectRight;
    float FrameRectBottom;
    float FrameRate;
    unsigned int FrameCount;
    unsigned int Version;
    unsigned int SWFFlags;
    unsigned int FileLength;
    unsigned int TagStart;
};

// src: PC_PDB_2019 0x1421fb6b0
class MovieDataDef : public TimelineDef {
public:
    // src: PC_PDB_2019 0x1421f3d20
    class LoadTaskDataBase : public RefCountVImpl {
    protected:
        // src: reasoned names for the frame lists and their storage
        struct FrameArray {
            Frame* Data;
            size_t Size;
            size_t Capacity;
        };

        FrameArray Playlist;
        FrameArray InitActions;
    };

    // src: PC_PDB_2019 0x142135fe0
    struct SceneInfo; // src: PC_PDB_2019 0x1421f65b0

    class LoadTaskData : public LoadTaskDataBase {
    public:
        unsigned int GetFileAttributesA() const { return FileAttributes; }

    private:
        // src: reasoned names for the loading resources and frame data
        MovieDataDef* pMovieDataDef;
        MemoryHeap* pHeap;
        Ptr<LoadUpdateSync> pFrameUpdateSync;
        const char* pFileURL;
        void* pResources;
        void* pExportedResources;
        void* pFrameLabels;
        SceneInfo* pSceneInfo;
        FrameBindData* pFirstFrameBindData;
        FrameBindData* pLastFrameBindData;
        char* pMetadata;
        unsigned int MetadataSize;
        unsigned int LoadingFrame;
        unsigned int LoadState;
        unsigned int ResourceCount;
        MovieHeaderData Header;
        unsigned int FileAttributes;
    };

    const LoadTaskData* GetLoadTaskData() const { return pData.GetPtr(); }

private:
    // src: reasoned names for the resource key and load task
    struct ResourceKey {
        const void* pInterface;
        void* pHandle;
    };
    ResourceKey Key;
    MemoryHeap* pHeap;
    Ptr<LoadUpdateSync> pFrameUpdateSync;
    Ptr<LoadTaskData> pData;
};

// src: PC_PDB_2019 0x1421f9400
class MovieDefImpl : public MovieDef {
public:
    Ptr<ASSupport> GetASSupport() const;

private:
    // src: PC_PDB_2019 0x1421fafe0
    class BindTaskData : public RefCountVImpl {
    public:
        MovieDefImpl* pMovieDef;
        Ptr<MovieDataDef> pDataDef;
    };

    Ptr<StateBagImpl> pStateBag;
    Ptr<LoaderImpl> pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<BindTaskData> pBindData;
};

// src: PC_PDB_2019 0x1421f9400
Ptr<ASSupport> MovieDefImpl::GetASSupport() const
{
    const unsigned int attributes =
        pBindData->pDataDef->GetLoadTaskData()->GetFileAttributesA();
    const int version = ((attributes & 8) | 0x10) >> 3;
    State* support = GetASSupportAddRef(version);
    if (support) {
        support->Release();
        return static_cast<ASSupport*>(support);
    }
    return nullptr;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421f9400

// @f4 0x1421f9ea0
// Scaleform::GFx::MovieDefImpl::GetFontResource   gfx_moviedef.cpp:2674
namespace f4m_1421f9eb0 {
// src: PC_PDB_2019 0x1421f9eb0 (function name, parameter names, the locals rbd and rh, the static fontlibKey)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; gaps and unnamed virtual slots are named by offset)
struct _RTL_CRITICAL_SECTION
{
    uint8_t unknown000[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;

    // src: PDB 1.10.155 (class Lock and its scoped Locker)
    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        _RTL_CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (class template AtomicValueBase and AtomicPtr: the volatile word behind a chained pointer)
    template <class ValueT>
    class AtomicValueBase
    {
    public:
        operator ValueT() const { return Value; }

        ValueT volatile Value;
    };

    template <class Obj>
    class AtomicPtr : public AtomicValueBase<Obj*>
    {
    public:
        Obj* operator->() const { return this->Value; }
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Obj* operator->() const { return pObject; }
        operator Obj*() const { return pObject; }
        Obj* GetPtr() const { return pObject; }

        Ptr<Obj>& operator=(Obj* obj)
        {
            if (obj)
                obj->AddRef();
            if (pObject)
                pObject->Release();
            pObject = obj;
            return *this;
        }
        Ptr<Obj>& operator=(const Ptr<Obj>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        Obj* pObject;
    };

    // src: PDB 1.10.155 (class String: the shared data block behind a tagged pointer; the out-of-line members are declared only)
    class String
    {
    public:
        struct NoCaseHashFunctor
        {
        };

        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;
            char Data[1];

            static UPInt GetLengthFlagBit() { return UPInt(1) << 63; }
            UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        };

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        typedef union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
            return u.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        void operator=(const String& src);
        int CompareNoCase(const char* str) const { return CompareNoCase(GetData()->Data, str); }
        static int CompareNoCase(const char* a, const char* b);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    // src: PDB 1.10.155 (class templates of the case-insensitive string set: Set is an out-of-line member template)
    template <class Elem, int Tag>
    struct AllocatorGH
    {
    };

    template <class Elem, int Tag>
    struct AllocatorLH
    {
    };

    template <class Elem, class HashFn>
    class HashsetCachedEntry
    {
    public:
        __int64 NextInChain;
        UPInt HashValue;
        Elem Value;
    };

    template <class Elem, class HashFn, class AltHashFn, class Alloc, class Entry>
    class HashSetBase
    {
    public:
        typedef HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry> SelfType;

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        class ConstIterator
        {
        public:
            ConstIterator() : pHash(0), Index(0) {}
            ConstIterator(const SelfType* phash, __int64 index) : pHash(phash), Index(index) {}

            bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (__int64)pHash->pTable->SizeMask); }

            bool operator==(const ConstIterator& it) const
            {
                if (IsEnd() && it.IsEnd())
                    return true;
                return (pHash == it.pHash) && (Index == it.Index);
            }
            bool operator!=(const ConstIterator& it) const { return !(*this == it); }

            const Elem* operator->() const { return &pHash->E(Index).Value; }

            const SelfType* pHash;
            __int64 Index;
        };

        template <class QueryT>
        void Set(void* pmemAddr, const QueryT& key);


        struct Iterator : public ConstIterator
        {
            Iterator() : ConstIterator(0, 0) {}
            Iterator(const SelfType* phash, __int64 index) : ConstIterator(phash, index) {}
        };

        Iterator End() { return Iterator(0, 0); }
        ConstIterator End() const { return const_cast<SelfType*>(this)->End(); }

        template <class QueryT>
        Iterator FindAlt(const QueryT& key)
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
                return Iterator(this, index);
            return Iterator(0, 0);
        }

        template <class QueryT>
        ConstIterator FindAlt(const QueryT& key) const
        {
            return const_cast<SelfType*>(this)->FindAlt(key);
        }

        const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

        TableType* pTable;

    private:
        template <class QueryT>
        __int64 findIndexAlt(const QueryT& key) const
        {
            if (pTable == 0)
                return -1;

            UPInt hashValue = AltHashFn()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class QueryT>
        __int64 findIndexCore(const QueryT& key, UPInt hashValue) const;
    };

    template <class Elem, class HashFn, class AltHashFn, class Alloc, class Entry>
    class HashSet : public HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry>
    {
    public:
        typedef HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry> BaseType;

        template <class QueryT>
        void Set(const QueryT& key)
        {
            BaseType::Set(this, key);
        }
    };

    // src: PDB 1.10.155 (class templates of the resource table: a hash of nodes that hold the key and the value)
    template <class KeyT, class ValT, class HashFn>
    struct HashNode
    {
        struct NodeHashF
        {
            UPInt operator()(const HashNode& node) const { return HashFn()(node.First); }
        };

        struct NodeAltHashF
        {
            UPInt operator()(const KeyT& data) const { return HashFn()(data); }
        };

        KeyT First;
        ValT Second;
    };

    template <class Elem, class HashFn>
    class HashsetNodeEntry
    {
    public:
        __int64 NextInChain;
        Elem Value;
    };

    template <class KeyT, class ValT, class HashFn, class Alloc, class NodeT, class Entry, class SetType>
    class Hash
    {
    public:
        typedef typename SetType::ConstIterator ConstIterator;

        ConstIterator End() const { return mHash.End(); }
        ConstIterator Find(const KeyT& key) const { return mHash.FindAlt(key); }

        SetType mHash;
    };

    template <class KeyT, class ValT, class HashFn, int Tag, class NodeT, class Entry>
    class HashLH : public Hash<KeyT, ValT, HashFn, AllocatorLH<KeyT, Tag>, NodeT, Entry,
        HashSet<NodeT, typename NodeT::NodeHashF, typename NodeT::NodeAltHashF, AllocatorLH<KeyT, Tag>, Entry> >
    {
    };

    template <class KeyT, class ValT, class HashFn, int Tag>
    class HashUncachedLH : public HashLH<KeyT, ValT, HashFn, Tag, HashNode<KeyT, ValT, HashFn>,
        HashsetNodeEntry<HashNode<KeyT, ValT, HashFn>, typename HashNode<KeyT, ValT, HashFn>::NodeHashF> >
    {
    };

    // src: PDB 1.10.155 (class template ArrayLH over the array base: data pointer, size and policy)
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class Elem, class Alloc, class Policy>
    struct ArrayDataBase
    {
        typedef Elem ValueType;

        Elem* Data;
        UPInt Size;
        Policy SizePolicy;
    };

    template <class Elem, class Alloc, class Policy>
    struct ArrayData : public ArrayDataBase<Elem, Alloc, Policy>
    {
    };

    template <class Store>
    class ArrayBase
    {
    public:
        typedef typename Store::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }

        Store Data;
    };

    template <class Elem, int Tag, class Policy>
    class ArrayLH : public ArrayBase<ArrayData<Elem, AllocatorLH<Elem, Tag>, Policy> >
    {
    };

    namespace Render
    {
        template <class Num>
        struct Rect;
        class TextureGlyph;
        class ShapeDataInterface;
        class GlyphShape;
        class GlyphRaster;

        // src: PDB 1.10.155 (class RefCountBase of the font: the virtual destructor, then the count)
        class Font
        {
        public:
            enum FontFlags
            {
                FF_Italic = 1,
                FF_Bold = 2,
                FF_BoldItalic = 3,
                FF_Style_Mask = 3,
                FF_DeviceFont = 0x10,
                FF_NotResolved = 0x40,
                FF_CodePage_Mask = 0x300
            };

            virtual ~Font();
            virtual const char* GetName() const = 0;
            virtual int GetGlyphIndex(unsigned short code) = 0;
            virtual float GetAdvance(unsigned int glyphIndex) const = 0;
            virtual float GetKerningAdjustment(unsigned int lastCode, unsigned int thisCode) const = 0;
            virtual float GetGlyphWidth(unsigned int glyphIndex) const = 0;
            virtual float GetGlyphHeight(unsigned int glyphIndex) const = 0;
            virtual Rect<float>& GetGlyphBounds(unsigned int glyphIndex, Rect<float>* prect) const = 0;
            virtual bool IsHintedVectorGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
            virtual bool IsHintedRasterGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
            virtual const TextureGlyph* GetTextureGlyph(unsigned int glyphIndex) const;
            virtual void* GetTextureGlyphData() const;
            virtual void SetTextureGlyphData(void* data);
            virtual float GetTextureGlyphHeight() const;
            virtual const ShapeDataInterface* GetPermanentGlyphShape(unsigned int glyphIndex) const = 0;
            virtual bool GetTemporaryGlyphShape(unsigned int glyphIndex, unsigned int hintedSize, GlyphShape* shape);
            virtual bool GetGlyphRaster(unsigned int glyphIndex, unsigned int hintedSize, GlyphRaster* raster);
            virtual int GetCharValue(unsigned int glyphIndex) const;
            virtual unsigned int GetGlyphShapeCount() const;
            virtual bool HasVectorOrRasterGlyphs() const;
            virtual String GetCharRanges() const;
            virtual float GetNominalGlyphWidth() const;
            virtual float GetNominalGlyphHeight() const;

            unsigned int GetFontFlags() const { return Flags; }
            bool IsResolved() const { return (Flags & FF_NotResolved) == 0; }

            // The game's flag rule: the device flag and the code page are compared only when the query asks for them.
            static bool MatchFontFlags_Static(unsigned int fontFlags, unsigned int matchFlags)
            {
                unsigned int matchMask = (matchFlags & FF_DeviceFont) | ((matchFlags & FF_CodePage_Mask) ? FF_CodePage_Mask : 0);
                unsigned int ourFlags = fontFlags & (FF_Style_Mask | matchMask);
                unsigned int flags = matchFlags & (FF_Style_Mask | FF_DeviceFont | FF_CodePage_Mask);
                return ourFlags == flags;
            }

            bool MatchFontFlags(unsigned int matchFlags) const { return MatchFontFlags_Static(GetFontFlags(), matchFlags); }

            bool MatchFont(const char* name, unsigned int matchFlags) const
            {
                return MatchFontFlags(matchFlags) && !String::CompareNoCase(GetName(), name);
            }

            volatile int RefCount;
            unsigned char unknown00c[0x4];
            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            unsigned char unknown020[0x18];
        };
    }

    namespace GFx
    {
        class ResourceBinding;
        class ResourceId;
        class MovieDefImpl;
        class LoadStates;
        class MemoryContext;
        class MemoryParams;
        class ActionControl;
        class ExporterInfo;
        class ResourceReport;
        class Movie;
        class StateBagImpl;
        class LoaderImpl;
        class MovieDefBindStates;
        class FontResource;
        class FrameBindData;
        class ResourceDataNode;

        // src: PDB 1.10.155 (struct ResourceKey)
        struct ResourceKey
        {
            struct KeyInterface;

            KeyInterface* pKeyInterface;
            void* hKeyData;
        };

        // src: PDB 1.10.155 (class Resource: AddRef and Release are out of line in the game)
        class Resource
        {
        public:
            enum ResourceType
            {
                RT_Font = 2
            };

            virtual ~Resource();
            virtual ResourceKey GetKey();
            virtual unsigned int GetResourceTypeCode() const;
            virtual ResourceReport* GetResourceReport();

            void AddRef();
            void Release();

            ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xff00) >> 8); }

            volatile long RefCount;
            unsigned char unknown00c[0x4];
            void* pLib;
        };

        // src: PDB 1.10.155 (class FontResource: the font behind the resource)
        class FontResource : public Resource
        {
        public:
            Render::Font* GetFont() const { return pFont; }
            const char* GetName() const { return pFont->GetName(); }

            Ptr<Render::Font> pFont;
            ResourceBinding* pBinding;
            ResourceKey FontKey;
            short LowerCaseTop;
            short UpperCaseTop;
        };

        // src: PDB 1.10.155 (class ResourceId: the copy constructor makes it travel by reference)
        class ResourceId
        {
        public:
            ResourceId() : Id(0) {}
            ResourceId(unsigned long id) : Id(id) {}
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            ResourceId operator=(const ResourceId& src)
            {
                Id = src.Id;
                return *this;
            }

            class HashOp
            {
            public:
                UPInt operator()(const ResourceId& rid)
                {
                    UPInt id = rid.Id;
                    return id ^ (id >> 8);
                }
            };

            unsigned long Id;
        };

        // src: PDB 1.10.155 (class ResourceHandle: either a pointer or a binding index)
        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer = 0,
                RH_Index = 1
            };

            ResourceHandle() : HType(RH_Pointer), pResource(0) {}
            ~ResourceHandle()
            {
                if ((HType == RH_Pointer) && pResource)
                    pResource->Release();
            }

            ResourceHandle& operator=(const ResourceHandle& src)
            {
                if ((src.HType == RH_Pointer) && src.pResource)
                    src.pResource->AddRef();
                if ((HType == RH_Pointer) && pResource)
                    pResource->Release();
                HType = src.HType;
                pResource = src.pResource;
                return *this;
            }

            Resource* GetResource(const ResourceBinding* pbinding) const;

            HandleType HType;
            union
            {
                unsigned int BindIndex;
                Resource* pResource;
            };
        };

        // src: PDB 1.10.155 (struct ResourceBindData)
        struct ResourceBindData
        {
            ResourceBindData() : pBinding(0) {}
            ResourceBindData(const ResourceBindData& src)
            {
                pResource = src.pResource;
                pBinding = src.pBinding;
            }

            ResourceBindData& operator=(const ResourceBindData& src)
            {
                pResource = src.pResource;
                pBinding = src.pBinding;
                return *this;
            }

            Ptr<Resource> pResource;
            ResourceBinding* pBinding;
        };

        // src: PDB 1.10.155 (class ResourceBinding: the locked slow path is out of line; frozen tables are read in line)
        class ResourceBinding
        {
        public:
            void GetResourceData_Locked(ResourceBindData* pdata, unsigned int index) const;

            inline void GetResourceData(ResourceBindData* pdata, unsigned int index) const
            {
                if (Frozen && (index < ResourceCount))
                    *pdata = pResources[index];
                else
                    GetResourceData_Locked(pdata, index);
            }

            MemoryHeap* pHeap;
            volatile unsigned int ResourceCount;
            ResourceBindData* volatile pResources;
            Lock ResourceLock;
            volatile bool Frozen;
            Resource* pOwnerDefRes;
        };

        inline Resource* ResourceHandle::GetResource(const ResourceBinding* pbinding) const
        {
            if (HType == RH_Pointer)
                return pResource;

            ResourceBindData rbd;
            pbinding->GetResourceData(&rbd, BindIndex);
            return rbd.pResource;
        }

        // src: PDB 1.10.155 (struct FontDataUseNode)
        struct FontDataUseNode
        {
            ResourceId Id;
            Ptr<Render::Font> pFontData;
            unsigned int BindIndex;
            AtomicPtr<FontDataUseNode> pNext;
        };

        // src: PDB 1.10.155 (class ImportData and its Symbol)
        class ImportData
        {
        public:
            struct Symbol
            {
                String SymbolName;
                int CharacterId;
                unsigned int BindIndex;
            };

            ArrayLH<Symbol, 2, ArrayDefaultPolicy> Imports;
            StringLH SourceUrl;
            unsigned int Frame;
            unsigned int ImportIndex;
            AtomicPtr<ImportData> pNext;
        };

        // src: PDB 1.10.155 (struct DefBindingData of the loaded movie data)
        struct DefBindingData
        {
            AtomicPtr<FrameBindData> pFrameData;
            FrameBindData* pFrameDataLast;
            AtomicPtr<ImportData> pImports;
            ImportData* pImportsLast;
            AtomicPtr<FontDataUseNode> pFonts;
            FontDataUseNode* pFontsLast;
            AtomicPtr<ResourceDataNode> pResourceNodes;
            ResourceDataNode* pResourceNodesLast;
        };

        // src: PDB 1.10.155 (class MovieDataDef: the timeline and report bases, the resource key, then the loaded data;
        // its nested LoadTaskData holds the header, the playlists and the tables, shown here as gaps)
        class MovieDataDef
        {
        public:
            class LoadTaskData
            {
            public:
                enum FileAttrType
                {
                    FileAttr_UseActionScript3 = 8
                };

                enum MovieLoadState
                {
                    LS_Uninitialized = 0,
                    LS_LoadingFrames = 1,
                    LS_LoadFinished = 2,
                    LS_LoadCanceled = 3,
                    LS_LoadError = 4
                };

                typedef HashUncachedLH<ResourceId, ResourceHandle, ResourceId::HashOp, 2> ResourceHash;

                struct ResourceLocker
                {
                    const LoadTaskData* pLoadData;

                    ResourceLocker(const LoadTaskData* ploadData)
                    {
                        pLoadData = 0;
                        if (ploadData->LoadState < LS_LoadFinished)
                        {
                            pLoadData = ploadData;
                            pLoadData->ResourceLock.DoLock();
                        }
                    }
                    ~ResourceLocker()
                    {
                        if (pLoadData)
                            pLoadData->ResourceLock.Unlock();
                    }
                };

                bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;

                FontDataUseNode* GetFirstFont() const { return BindData.pFonts; }
                ImportData* GetFirstImport() const { return BindData.pImports; }

                unsigned char unknown000[0xd0];
                unsigned int FileAttributes;
                unsigned char unknown0d4[0x10];
                MovieLoadState LoadState;
                unsigned char unknown0e8[0x18];
                DefBindingData BindData;
                unsigned char unknown140[0x8];
                mutable Lock ResourceLock;
                unsigned char unknown170[0x8];
                ResourceHash Resources;
                unsigned char unknown180[0x90];
            };

            FontDataUseNode* GetFirstFont() const { return pData->GetFirstFont(); }
            ImportData* GetFirstImport() const { return pData->GetFirstImport(); }
            int GetASVersion() const { return (pData->FileAttributes & LoadTaskData::FileAttr_UseActionScript3) ? 3 : 2; }
            bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const { return pData->GetResourceHandle(phandle, rid); }

            unsigned char unknown000[0x38];
            int MovieType;
            unsigned char unknown03c[0x4];
            Ptr<LoadTaskData> pData;
        };

        // src: PDB 1.10.155 (class StateBag: the second base of the movie definition)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
        };

        // src: PDB 1.10.155 (class MovieDef: the pure virtual slots 4 to 27, declared where the PDB declares them)
        class MovieDef : public Resource, public StateBag
        {
        public:
            class ImportVisitor;
            class ResourceVisitor;

            virtual unsigned int GetVersion() const = 0;
            virtual unsigned int GetLoadingFrame() const = 0;
            virtual float GetWidth() const = 0;
            virtual float GetHeight() const = 0;
            virtual unsigned int GetFrameCount() const = 0;
            virtual float GetFrameRate() const = 0;
            virtual Render::Rect<float> GetFrameRect() const = 0;
            virtual unsigned int GetSWFFlags() const = 0;
            virtual const char* GetFileURL() const = 0;
            virtual void WaitForLoadFinish(bool cancel) const = 0;
            virtual void WaitForFrame(unsigned int frame) const = 0;
            virtual unsigned int GetFileAttributesA() const = 0;
            virtual unsigned int GetMetadata(char* pbuff, unsigned int buffSize) const = 0;
            virtual MemoryHeap* GetLoadDataHeap() const = 0;
            virtual MemoryHeap* GetBindDataHeap() const = 0;
            virtual MemoryHeap* GetImageHeap() const = 0;
            virtual Resource* GetMovieDataResource() const = 0;
            virtual const ExporterInfo* GetExporterInfo() const = 0;
            virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams, bool debugHeap) = 0;
            virtual Movie* CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, void* queue) = 0;
            virtual Movie* CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, void* queue) = 0;
            virtual void VisitImportedMovies(ImportVisitor* visitor) = 0;
            virtual void VisitResources(ResourceVisitor* visitor, unsigned int visitMask) = 0;
            virtual Resource* GetResource(const char* pexportName) const = 0;
        };

        // src: PDB 1.10.155 (class MovieDefImpl: the bind data holds the resource binding, the data definition and the import movies)
        class MovieDefImpl : public MovieDef
        {
        public:
            struct SearchInfo
            {
                enum SearchStatus
                {
                    NotFound = 0,
                    FoundInResources = 1,
                    FoundInResourcesNoGlyphs = 2,
                    FoundInResourcesNeedFaux = 3,
                    FoundInImports = 4,
                    FoundInImportsFontLib = 5,
                    FoundInExports = 6
                };

                SearchStatus Status;
                HashSet<String, String::NoCaseHashFunctor, String::NoCaseHashFunctor, AllocatorGH<String, 2>,
                    HashsetCachedEntry<String, String::NoCaseHashFunctor> > ImportSearchUrls;
                String ImportFoundUrl;
            };

            class BindTaskData
            {
            public:
                MovieDataDef* GetDataDef() const { return pDataDef; }

                unsigned char unknown000[0x10];
                unsigned char unknown010[0x8];
                Ptr<MovieDataDef> pDataDef;
                unsigned char unknown020[0x10];
                ResourceBinding ResourceBinding;
                ArrayLH<Ptr<MovieDefImpl>, 264, ArrayDefaultPolicy> ImportSourceMovies;
                Lock ImportSourceLock;
                unsigned char unknown0c0[0x40];
            };

            virtual FontResource* GetFontResource(const char* pfontName, unsigned int styleFlags, SearchInfo* psearchInfo);

            MovieDataDef* GetDataDef() const { return pBindData->GetDataDef(); }

            Ptr<StateBagImpl> pStateBag;
            Ptr<LoaderImpl> pLoaderImpl;
            Ptr<MovieDefBindStates> pBindStates;
            Ptr<BindTaskData> pBindData;
        };

        // @f4-second-body 0x1421fb4e0
        // src: PC_PDB_2019 0x1421fb4e0
        bool MovieDataDef::LoadTaskData::GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
        {
            ResourceLocker lock(this);

            ResourceHash::ConstIterator ir = Resources.Find(rid);
            if (ir != Resources.End())
            {
                *phandle = ir->Second;
                return 1;
            }
            return 0;
        }

        FontResource* MovieDefImpl::GetFontResource(const char* pfontName, unsigned int styleFlags, SearchInfo* psearchInfo)
        {
            MovieDataDef* pdataDef = GetDataDef();

            for (FontDataUseNode* pfont = pdataDef->GetFirstFont(); pfont != 0; pfont = pfont->pNext)
            {
                if (pfont->pFontData->MatchFont(pfontName, styleFlags))
                {
                    ResourceBindData rbd;
                    pBindData->ResourceBinding.GetResourceData(&rbd, pfont->BindIndex);
                    if (rbd.pResource)
                    {
                        FontResource* pfontRes = (FontResource*)rbd.pResource.GetPtr();
                        if (psearchInfo)
                        {
                            if (!pfontRes->GetFont()->IsResolved())
                                psearchInfo->Status = SearchInfo::FoundInResourcesNoGlyphs;
                            else if ((styleFlags & Render::Font::FF_BoldItalic) && !pfontRes->GetFont()->HasVectorOrRasterGlyphs())
                                psearchInfo->Status = SearchInfo::FoundInResourcesNeedFaux;
                            else
                                psearchInfo->Status = SearchInfo::FoundInResources;
                        }
                        return pfontRes;
                    }
                }
            }

            // Imported names also count as font names, so an imported shared font is found by its import name or its real name.
            ImportData* pimport = pdataDef->GetFirstImport();

            for (; pimport != 0; pimport = pimport->pNext)
            {
                for (unsigned int j = 0; j < pimport->Imports.GetSize(); j++)
                {
                    if (psearchInfo)
                        psearchInfo->ImportSearchUrls.Set(pimport->SourceUrl);

                    ResourceHandle rh;
                    if (pdataDef->GetResourceHandle(&rh, ResourceId(pimport->Imports[j].CharacterId)))
                    {
                        Resource* pres = rh.GetResource(&pBindData->ResourceBinding);
                        if (pres && (pres->GetResourceType() == Resource::RT_Font))
                        {
                            FontResource* pfontRes = (FontResource*)pres;
                            if (pfontRes->GetFont()->MatchFontFlags(styleFlags))
                            {
                                if (!pimport->Imports[j].SymbolName.CompareNoCase(pfontName) ||
                                    !String::CompareNoCase(pfontRes->GetName(), pfontName))
                                {
                                    if (psearchInfo)
                                    {
                                        const UPInt fontlibKeySize = sizeof("gfxfontlib.swf") - 1;

                                        if ((pimport->SourceUrl.GetSize() >= fontlibKeySize) &&
                                            (String::CompareNoCase(pimport->SourceUrl.ToCStr() + (pimport->SourceUrl.GetSize() - fontlibKeySize), "gfxfontlib.swf") == 0))
                                            psearchInfo->Status = SearchInfo::FoundInImportsFontLib;
                                        else
                                            psearchInfo->Status = SearchInfo::FoundInImports;
                                        psearchInfo->ImportFoundUrl = pimport->SourceUrl;
                                    }
                                    return pfontRes;
                                }
                            }
                        }
                    }
                }
            }

            // Exported fonts are looked up by name as well.
            Resource* pres = GetResource(pfontName);
            if (pres && (pres->GetResourceType() == Resource::RT_Font))
            {
                FontResource* pfontRes = (FontResource*)pres;
                if (pfontRes->GetFont()->MatchFontFlags(styleFlags))
                {
                    if (psearchInfo)
                        psearchInfo->Status = SearchInfo::FoundInExports;
                    return pfontRes;
                }
            }

            if (!pres && pdataDef->GetASVersion() >= 3 && pdataDef->GetFirstImport())
            {
                // An AS3 movie also searches every imported source movie for the font by its name.
                Lock::Locker loc(&pBindData->ImportSourceLock);
                for (UPInt i = 0; i < pBindData->ImportSourceMovies.GetSize(); i++)
                {
                    MovieDefImpl* pdef = pBindData->ImportSourceMovies[i];
                    if (pdef)
                    {
                        FontResource* rv = pdef->GetFontResource(pfontName, styleFlags, psearchInfo);
                        if (rv)
                            return rv;
                    }
                }
            }

            if (psearchInfo)
                psearchInfo->Status = SearchInfo::NotFound;
            return 0;
        }
    }
}
}   // namespace f4m_1421f9eb0

// @f4 0x1421fa400
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetFrameLabel   gfx_moviedef.cpp:930
namespace f4m_1421fa410 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

namespace Scaleform {

class String {
public:
    struct NoCaseHashFunctor {};
    void* pData;
};

template<class C, class HashF>
struct StringLH_HashNode {
    struct NodeHashF {};
};

template<class N, class H>
class HashsetCachedNodeEntry {};

template<class C, int SID, class HashF, class NodeT, class EntryT>
class StringHashLH {
    void* pTable;
};

struct Lock {
    char cs[40];
    void DoLock() { EnterCriticalSection(cs); }
    void Unlock() { LeaveCriticalSection(cs); }
    struct Locker {
        Lock* pLock;
        Locker(Lock* l) : pLock(l) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> FrameNode;
typedef StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, FrameNode,
                     HashsetCachedNodeEntry<FrameNode, FrameNode::NodeHashF> > NamedFramesHash;

struct MovieDataDef {
    static const String* TranslateNumberToFrameString(const NamedFramesHash& namedFrames,
                                                      unsigned int frameNumber,
                                                      unsigned int* exactFrameNumberForLabel);
    struct LoadTaskData {
        char pad0[0xe4];
        int LoadState;
        char pad1[0x190 - 0xe8];
        Lock PlaylistLock;
        char pad2[0x1f0 - 0x190 - sizeof(Lock)];
        NamedFramesHash NamedFrames;
        const String* GetFrameLabel(unsigned int frameNumber, unsigned int* exactFrameNumberForLabel) const;
    };
};

// src: PC_PDB_2019 0x1421fa410
const String* MovieDataDef::LoadTaskData::GetFrameLabel(unsigned int frameNumber, unsigned int* exactFrameNumberForLabel) const
{
    if (LoadState >= 2)
        return TranslateNumberToFrameString(NamedFrames, frameNumber, exactFrameNumberForLabel);
    Lock::Locker lock(const_cast<Lock*>(&PlaylistLock));
    return TranslateNumberToFrameString(NamedFrames, frameNumber, exactFrameNumberForLabel);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fa410

// @f4 0x1421fa4a0
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetFrameLabels   gfx_moviedef.cpp:940
namespace f4m_1421fa4b0 {
// src: PC_PDB_2019 0x1421fa4b0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, copy constructor)
    class String
    {
    public:
        String(const String& source);

        // src: PDB 1.10.155 (NoCaseHashFunctor)
        struct NoCaseHashFunctor
        {
        };

        uint64_t unknown000[0x1];
    };

    // src: PDB 1.10.155 (base)
    class StringLH : public String
    {
    };

    // src: PDB 1.10.155 (member, DoLock, Unlock)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    struct ConstructorMov
    {
        static void Construct(void* place, const T& source) { ::new (place) T(source); }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorGH : public ConstructorMov<T>
    {
    };

    template <class T, int Id>
    struct AllocatorLH;

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, NodeHashF, NodeAltHashF)
    template <class T, class Hasher>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        T Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty)
    template <class T, class Hasher>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, ConstIterator, Begin, End)
    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        const Element& E(unsigned __int64 index) const { return reinterpret_cast<const Element*>(pTable + 1)[index]; }

        struct ConstIterator
        {
            ConstIterator(const HashSetBase* owner, __int64 index) : pHash(owner), Index(index) {}

            const T* operator->() const { return &pHash->E(Index).Value; }

            // step to the next filled entry
            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    Index++;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            bool operator==(const ConstIterator& other) const
            {
                if (IsEnd() && other.IsEnd())
                {
                    return true;
                }
                return pHash == other.pHash && Index == other.Index;
            }

            bool operator!=(const ConstIterator& other) const { return !(*this == other); }

            const HashSetBase* pHash;
            __int64 Index;
        };

        // src: PDB 1.10.155 (Iterator, base)
        struct Iterator : public ConstIterator
        {
            Iterator(const HashSetBase* owner, __int64 index) : ConstIterator(owner, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 first = 0;
            while (first <= pTable->SizeMask && E(first).IsEmpty())
            {
                first++;
            }
            return Iterator(this, first);
        }

        Iterator End() { return Iterator(0, 0); }

        ConstIterator Begin() const { return const_cast<HashSetBase*>(this)->Begin(); }
        ConstIterator End() const { return const_cast<HashSetBase*>(this)->End(); }

        TableType* pTable;
    };

    // src: PDB 1.10.155 (member mHash, Begin, End; the member's set type is written as its HashSetBase base)
    template <class T, int Id, class Hasher, class Node, class Element>
    class StringHashLH
    {
    public:
        typedef HashSetBase<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<T, Id>, Element>
            Container;
        typedef typename Container::ConstIterator ConstIterator;

        ConstIterator Begin() const { return mHash.Begin(); }
        ConstIterator End() const { return mHash.End(); }

        Container mHash;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (nested data, members, GetFrameLabels)
        class MovieDataDef
        {
        public:
            enum MovieLoadState
            {
                LS_Uninitialized = 0,
                LS_LoadingFrames = 1,
                LS_LoadFinished = 2
            };

            class LoadTaskData
            {
            public:
                Array<String, 2, ArrayDefaultPolicy>* GetFrameLabels(unsigned int frameNumber,
                                                                     Array<String, 2, ArrayDefaultPolicy>* destArr) const;

                uint8_t unknown000[0xe4];
                MovieLoadState LoadState;
                uint8_t unknown0e8[0xa8];
                mutable Lock PlaylistLock;
                uint8_t unknown1b8[0x38];
                StringHashLH<unsigned int, 2, String::NoCaseHashFunctor,
                             StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                             HashsetCachedNodeEntry<StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                                                    StringLH_HashNode<unsigned int,
                                                                      String::NoCaseHashFunctor>::NodeHashF> >
                    NamedFrames;
                uint8_t unknown1f8[0x18];
            };
        };

        Array<String, 2, ArrayDefaultPolicy>* MovieDataDef::LoadTaskData::GetFrameLabels(
            unsigned int frameNumber, Array<String, 2, ArrayDefaultPolicy>* destArr) const
        {
            // the frame names are only locked while loading is still going on
            bool heldLock = false;
            if (LoadState < LS_LoadFinished)
            {
                PlaylistLock.DoLock();
                heldLock = true;
            }

            typedef StringHashLH<unsigned int, 2, String::NoCaseHashFunctor,
                                 StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                                 HashsetCachedNodeEntry<StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                                                        StringLH_HashNode<unsigned int,
                                                                          String::NoCaseHashFunctor>::NodeHashF> >
                FrameHash;
            FrameHash::ConstIterator it = NamedFrames.Begin();
            int count = 0;
            while (it != NamedFrames.End())
            {
                if (frameNumber == it->Second)
                {
                    destArr->PushBack(it->First);
                    ++count;
                }
                ++it;
            }

            if (heldLock)
            {
                PlaylistLock.Unlock();
            }
            return count ? destArr : 0;
        }
    }
}
}   // namespace f4m_1421fa4b0

// @f4 0x1421fadd0
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetLabeledFrame   gfx_moviedef.cpp:920
namespace f4m_1421fade0 {
// Frame-name lookup table (src: PDB 1.10.155)
struct NamedFramesMap
{
    uint8_t opaque[0x40];
};

extern bool GFx_MovieDataDef_TranslateFrameString(const NamedFramesMap* frames, const char* label,
                          unsigned int* frameNumber, bool translateNumbers);

// Scoped lock over a Windows critical section (src: reasoned)
class ScopedLock
{
public:
    explicit ScopedLock(CRITICAL_SECTION* section) : section_(section) { EnterCriticalSection(section_); }
    ~ScopedLock() { LeaveCriticalSection(section_); }

private:
    CRITICAL_SECTION* section_;
};

namespace Scaleform {
namespace GFx {
namespace MovieDataDef {

// Layout from the 2019-10-20 symbols (src: PC_PDB_2019 0x1421fade0)
class LoadTaskData
{
public:
    bool GetLabeledFrame(char const* label, unsigned int* frameNumber, bool translateNumbers) const;

private:
    uint8_t pad0[0xe4];
    int32_t loadState; // 0xe4
    uint8_t pad1[0x190 - 0xe4 - 4];
    mutable CRITICAL_SECTION playlistLock; // 0x190
    uint8_t pad2[0x1f0 - 0x190 - sizeof(CRITICAL_SECTION)];
    NamedFramesMap namedFrames; // 0x1f0
};

// src: PC_PDB_2019 0x1421fade0
bool LoadTaskData::GetLabeledFrame(char const* label, unsigned int* frameNumber, bool translateNumbers) const
{
    if (loadState >= 2)
        return GFx_MovieDataDef_TranslateFrameString(&namedFrames, label, frameNumber, translateNumbers);

    ScopedLock lock(&playlistLock);
    return GFx_MovieDataDef_TranslateFrameString(&namedFrames, label, frameNumber, translateNumbers);
}

} // namespace MovieDataDef
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fade0

// @f4 0x1421fafd0
// Scaleform::GFx::MovieDefImpl::BindTaskData::GetMovieDefImplAddRef   gfx_moviedef.cpp:1917
namespace f4m_1421fafe0 {
struct CRITICAL_SECTION
{
    void* DebugInfo;                                        // +0x00
    long LockCount;                                         // +0x08
    long RecursionCount;                                    // +0x0C
    void* OwningThread;                                     // +0x10
    void* LockSemaphore;                                    // +0x18
    unsigned __int64 SpinCount;                             // +0x20
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

namespace Scaleform
{
// A critical section with the engine's lock interface.
class Lock
{
public:
    void Enter() { EnterCriticalSection(&m_cs); }
    void Leave() { LeaveCriticalSection(&m_cs); }

    CRITICAL_SECTION m_cs;                                  // +0x00
};

class LockGuard
{
public:
    explicit LockGuard(Lock& rLock) : m_pLock(&rLock) { m_pLock->Enter(); }
    ~LockGuard() { m_pLock->Leave(); }

private:
    Lock* m_pLock;
};

namespace GFx
{
class Resource
{
public:
    bool AddRef_NotZero();
};

class MovieDefImpl : public Resource
{
public:
    class BindTaskData
    {
    public:
        MovieDefImpl* GetMovieDefImplAddRef();

        unsigned char m_pad_0000[0x20];                     // +0x00
        MovieDefImpl* pDefImpl_Unsafe;                      // +0x20
        unsigned char m_pad_0028[0x98 - 0x28];              // +0x28
        Lock ImportSourceLock;                              // +0x98
    };
};
}
}

// src: PC_PDB_2019 0x1421fafe0
Scaleform::GFx::MovieDefImpl* Scaleform::GFx::MovieDefImpl::BindTaskData::GetMovieDefImplAddRef()
{
    Scaleform::LockGuard kGuard(ImportSourceLock);

    return (pDefImpl_Unsafe && pDefImpl_Unsafe->AddRef_NotZero()) ? pDefImpl_Unsafe : 0;
}
}   // namespace f4m_1421fafe0

// @f4 0x1421fb770
// Scaleform::GFx::MovieDefImpl::BindTaskData::GetShapeMeshProvider   gfx_moviedef.cpp:2214
namespace f4m_1421fb780 {
namespace Scaleform {
namespace Render {

struct ShapeMeshProviderVtbl {
    void (*unused)(void*);
    void (*addRef)(void*);
    void (*release)(void*);
};

struct MeshProvider_KeySupport {
    ShapeMeshProviderVtbl* vtbl;
};

class ShapeMeshProvider {
public:
    char header[0x10];
    MeshProvider_KeySupport refSupport;
    char trailing[0x70];
};

} // namespace Render

template<class T>
class Ptr {
    T* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(T* p) { if (p) p->refSupport.vtbl->addRef(&p->refSupport); pObject = p; }
    Ptr(const Ptr& other) { if (other.pObject) other.pObject->refSupport.vtbl->addRef(&other.pObject->refSupport); pObject = other.pObject; }
    ~Ptr() { if (pObject) pObject->refSupport.vtbl->release(&pObject->refSupport); }
};

struct CriticalSection { char opaque[40]; };

extern "C" __declspec(dllimport) void EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CriticalSection*);

class ScopeLock {
    CriticalSection* section;
public:
    explicit ScopeLock(CriticalSection* p) : section(p) { EnterCriticalSection(p); }
    ~ScopeLock() { LeaveCriticalSection(section); }
};

namespace GFx {

class MovieDefImpl {
public:
    class BindTaskData {
        char beforeLock[0x98];
        CriticalSection importSourceLock;
        char betweenLockAndProviders[0xd8 - 0x98 - sizeof(CriticalSection)];
        unsigned char* nodes;
        char providerTail[0x20];

    public:
        Ptr<Render::ShapeMeshProvider> GetShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv);
    };
};

} // namespace GFx
} // namespace Scaleform

using namespace Scaleform;
using namespace Scaleform::Render;

struct HashNode {
    char hashPrefix[8];
    ShapeMeshProvider* key;
    char nodeTail[16];
};

extern "C" long long Scaleform_HashSetBase_findIndexAlt(unsigned char** set, ShapeMeshProvider* const& key);

// src: PC_PDB_2019 0x1421fb780
Ptr<Render::ShapeMeshProvider> GFx::MovieDefImpl::BindTaskData::GetShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv)
{
    ScopeLock locker(&importSourceLock);
    long long index = Scaleform_HashSetBase_findIndexAlt(&nodes, defMeshProv);
    HashNode* node = index >= 0 ? &((HashNode*)nodes)[index + 1] : 0;
    Ptr<Render::ShapeMeshProvider>* entry = node ? (Ptr<Render::ShapeMeshProvider>*)&node->key : 0;
    Ptr<Render::ShapeMeshProvider> result = entry ? *entry : Ptr<Render::ShapeMeshProvider>();
    return result;
}
}   // namespace f4m_1421fb780

// @f4 0x1421fe490
// Scaleform::GFx::MovieDefImpl::BindTaskData::SetResourceBindData   gfx_moviedef.cpp:2178
namespace f4m_1421fe4a0 {
namespace Scaleform { namespace GFx {
class Resource {
public:
    void Release();
};
class ResourceId {
public:
    ResourceId(const ResourceId& o) : Id(o.Id) {}
    uint32_t Id;
};
struct ResourceBindData;
class ResourceHandle {
public:
    enum HandleType { RH_Pointer = 0, RH_Index = 1 };
    ResourceHandle() : HType(RH_Pointer), pResource(0) {}
    ~ResourceHandle() {
        if (HType == RH_Pointer && pResource)
            pResource->Release();
    }
    unsigned GetBindIndex() const { return BindIndex; }
    HandleType HType;
    union {
        Resource* pResource;
        unsigned BindIndex;
    };
};
class ResourceBinding {
public:
    void SetBindData(unsigned index, const ResourceBindData& bindData);
};
class MovieDataDef {
public:
    class LoadTaskData;
    LoadTaskData* GetLoadTaskData() const { return pData; }
    class LoadTaskData {
    public:
        bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
    };
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    LoadTaskData* pData;   // 40
};
class MovieDefImpl {
public:
    class BindTaskData {
    public:
        bool SetResourceBindData(ResourceId rid, ResourceBindData& bindData, const char* pimportSymbolName);
        MovieDataDef* GetDataDef() const { return pDataDef; }
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        MovieDataDef* pDataDef;          // 18
        uint64_t unk20;
        uint64_t unk28;
        ResourceBinding ResourceBinding;  // 30
    };
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421fe4a0
bool MovieDefImpl::BindTaskData::SetResourceBindData(ResourceId rid, ResourceBindData& bindData, const char*) {
    ResourceHandle rh;
    if (GetDataDef()->GetLoadTaskData()->GetResourceHandle(&rh, rid)) {
        ResourceBinding.SetBindData(rh.GetBindIndex(), bindData);
        return true;
    }
    return false;
}
}   // namespace f4m_1421fe4a0

// @f4 0x1421fe550
// Scaleform::GFx::MovieDataDef::TranslateFrameString   gfx_moviedef.cpp:196
namespace f4m_1421fe560 {
// src: PC_PDB_2019 0x1421fe560 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, template arguments, virtual slots)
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
        virtual void CreateArena(size_t, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (members, HeapType, constructor, destructor, GetData, NoCaseHashFunctor)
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

        struct NoCaseHashFunctor;

        String(const char* data);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }

        unsigned __int64 HeapTypeBits;
    };

    // src: PDB 1.10.155 (template arguments, NodeHashF)
    template <class Value, class Hasher>
    struct StringLH_HashNode
    {
        struct NodeHashF;
    };

    template <class Value, class Hasher>
    class HashsetCachedNodeEntry;

    // src: PDB 1.10.155 (template arguments, GetCaseInsensitive)
    template <class Value, int Id, class Hasher, class Node, class Entry>
    class StringHashLH
    {
    public:
        bool GetCaseInsensitive(const String& key, Value* value) const;
    };

    double SFstrtod(const char* str, char** tailPtr);

    namespace GFx
    {
        // src: PDB 1.10.155 (TranslateFrameString)
        class MovieDataDef
        {
        public:
            typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> LabelNode;
            typedef StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, LabelNode,
                                 HashsetCachedNodeEntry<LabelNode, LabelNode::NodeHashF> >
                LabelHash;

            static bool TranslateFrameString(const LabelHash& namedFrames, const char* label,
                                             unsigned int* frameNumber, bool translateNumbers);
        };

        // a label made only of digits, signs before the first digit, spaces and tabs is a 1-based frame number
        // (when numbers are translated); anything else is looked up by name, ignoring case
        bool MovieDataDef::TranslateFrameString(const LabelHash& namedFrames, const char* label,
                                                unsigned int* frameNumber, bool translateNumbers)
        {
            if (!label || !label[0])
            {
                return false;
            }

            if (translateNumbers)
            {
                bool sawDigit = false;
                for (int pos = 0; label[pos] != 0; pos++)
                {
                    unsigned char c = label[pos];
                    if (c >= '0' && c <= '9')
                    {
                        sawDigit = true;
                        continue;
                    }
                    if ((c == '+' || c == '-') && !sawDigit)
                    {
                        continue;
                    }
                    if (c == ' ' || c == '\t')
                    {
                        continue;
                    }
                    goto by_name;
                }

                {
                    char* tail = 0;
                    unsigned int number = (unsigned int)SFstrtod(label, &tail);
                    if (tail == label || *tail != 0)
                    {
                        return false;
                    }
                    *frameNumber = number - 1;
                    return true;
                }
            }

        by_name:
            return namedFrames.GetCaseInsensitive(String(label), frameNumber);
        }
    }
}
}   // namespace f4m_1421fe560

// @f4 0x1421fefd0
// Scaleform::GFx::MovieDefImpl::BindTaskData::WaitForBindStateFlags   gfx_moviedef.cpp:1946
namespace f4m_1421fefe0 {
namespace Scaleform {

class Mutex
{
public:
    void DoLock();
    void Unlock();
    char data[0x28];

    class Locker
    {
    public:
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
};

class WaitCondition
{
public:
    bool Wait(Mutex* pmutex, unsigned delay);
    char data[8];
};

namespace GFx {

class LoadUpdateSync
{
public:
    char pad[0x10];
    Mutex mutex;
    WaitCondition cond;
};

class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        bool WaitForBindStateFlags(unsigned int flags);

        char pad[0xE0];
        volatile unsigned int BindState;
        LoadUpdateSync* pBindUpdate;
    };
};

// src: PC_PDB_2019 0x1421fefe0
bool MovieDefImpl::BindTaskData::WaitForBindStateFlags(unsigned int flags)
{
    LoadUpdateSync* sync = pBindUpdate;
    if (sync)
    {
        Mutex::Locker lock(&sync->mutex);
        while ((int)(BindState & 0xF) < 3 && !(BindState & flags))
            pBindUpdate->cond.Wait(&pBindUpdate->mutex, 0xFFFFFFFF);
    }
    return (BindState & flags) != 0;
}

}
}
}   // namespace f4m_1421fefe0

