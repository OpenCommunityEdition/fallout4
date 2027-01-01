#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <windows.h>

// @f4 0x142137a30
// Scaleform::Render::TextureManager::TextureManager   render_image.cpp:1519
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142137a40 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::TextureManager vftables (RefCountBase part, ImageUpdateSync part)
extern const void* const DAT_142ebb350[];
extern const void* const DAT_142ebb418[];
// Render::TextureManager::ServiceCommand vftable
extern const void* const DAT_142ebb340[];
// Render::TextureManagerLocks vftable
extern const void* const DAT_142ebb300[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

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
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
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
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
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

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        char cs[40];
    };

    class Mutex
    {
    public:
        Mutex(bool recursive = true, bool multiWait = false);

        void* pImpl;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
    };

    class WaitCondition
    {
    public:
        WaitCondition();

        void* pImpl;
    };

    namespace Render
    {
        class ThreadCommandQueue;
        class TextureCache : public RefCountVImpl
        {
        };
        class DepthStencilSurface;
        struct TextureFormat;

        class Texture : public RefCountBase<Texture, 72>, public ListNode<Texture>
        {
        };

        class DSSurface : public RefCountBase<DSSurface, 72>, public ListNode<DSSurface>
        {
        };

        class SF_NOVTABLE ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync();
        };

        class SF_NOVTABLE ThreadCommand : public RefCountBase<ThreadCommand, 2>
        {
        public:
            virtual void Execute() = 0;
        };

        class ImageUpdateQueue
        {
        public:
            ImageUpdateQueue() : unk00(0), unk08(0), unk10(0) {}

            void* unk00;
            void* unk08;
            void* unk10;
        };

        class TextureManager;

        class SF_NOVTABLE TextureManagerLocks : public RefCountBase<TextureManagerLocks, 72>
        {
        public:
            TextureManagerLocks(TextureManager* pmanager) : pManager((*reinterpret_cast<const void* const**>(this) = DAT_142ebb300, pmanager))
            {
            }

            static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(72)); }
            static void operator delete(void* p, const void* paddr);

            TextureManager* pManager;
            Lock ImageLock;
            Mutex TextureMutex;
            WaitCondition TextureInitWC;
        };

        class SF_NOVTABLE TextureManager : public RefCountBase<TextureManager, 72>, public ImageUpdateSync
        {
        public:
            class SF_NOVTABLE ServiceCommand : public ThreadCommand
            {
            public:
                ServiceCommand(TextureManager* pmanager) : pManager(pmanager) { *reinterpret_cast<const void* const**>(this) = DAT_142ebb340; }
                virtual void Execute();

                TextureManager* pManager;
            };

            TextureManager(void* renderThreadId, ThreadCommandQueue* commandQueue, TextureCache* textureCache);

            ServiceCommand ServiceCommandInstance;
            void* RenderThreadId;
            ThreadCommandQueue* pRTCommandQueue;
            Ptr<TextureCache> pTextureCache;
            Ptr<TextureManagerLocks> pLocks;
            ImageUpdateQueue ImageUpdates;
            ArrayLH<TextureFormat*, 2, ArrayDefaultPolicy> TextureFormats;
            List<Texture, Texture> Textures;
            List<Texture, Texture> TextureInitQueue;
            List<DSSurface, DSSurface> DepthStencilInitQueue;
        };

        // src: PC_PDB_2019 0x142137a40
        TextureManager::TextureManager(void* renderThreadId, ThreadCommandQueue* commandQueue, TextureCache* textureCache)
            : ServiceCommandInstance((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<TextureManager, 72>*>(this)) = DAT_142ebb350, *reinterpret_cast<const void* const**>(static_cast<ImageUpdateSync*>(this)) = DAT_142ebb418, this)), RenderThreadId(renderThreadId), pRTCommandQueue(commandQueue), pTextureCache(textureCache)
        {
            pLocks = *new (this) TextureManagerLocks(this);
        }
    }
}
}   // namespace f4m_142137a40
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142137fd0
// Scaleform::Render::SubImage::~SubImage
namespace f4m_142137fe0 {
void Scaleform_RefCountImplCore_dtor(void* object);

namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const void* info);
    virtual void* Alloc(size_t size, size_t align, const void* info);
    virtual void* Realloc(void* p, size_t newSize);
    virtual void Free(void* p);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class C>
class AtomicPtr {
public:
    C* Exchange_NoSync(C* p) { return (C*)_InterlockedExchangePointer((void**)&pObject, p); }
    C* pObject;
};

template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};

namespace Render {

struct Matrix2F {
    float M[2][4];
};

class Texture {
public:
    virtual ~Texture();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void ImageLost();
    void Scaleform_RefCountImpl_Release();
};

class __declspec(novtable) ImageBase {
public:
    virtual ~ImageBase() { Scaleform_RefCountImplCore_dtor(this); }
    virtual void AddRef();
    virtual void Release();
    int RefCount;
};

class Image : public ImageBase {
public:
    __forceinline virtual ~Image()
    {
        Texture* ptexture = pTexture.Exchange_NoSync(0);
        if (ptexture)
        {
            ptexture->ImageLost();
            ptexture->Scaleform_RefCountImpl_Release();
        }
        if (pInverseMatrix)
            Scaleform_Memory_pGlobalHeap->Free(pInverseMatrix);
    }

    mutable AtomicPtr<Texture> pTexture;
    void* pUpdateSync;
    Matrix2F* pInverseMatrix;
};

class __declspec(novtable) SubImage : public Image {
public:
    virtual ~SubImage();

    Ptr<Image> pImage;
    unsigned long SubRect[4];
};

// src: PC_PDB_2019 0x142137fe0 (Scaleform/Render/Render_Image.cpp)
SubImage::~SubImage()
{
}

}
}
}   // namespace f4m_142137fe0

// @f4 0x1421380a0
// Scaleform::Render::TextureManager::~TextureManager   render_image.cpp:1527
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421380b0 {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::TextureManager vftables (unnamed in the symbol map)
extern const void* const DAT_142ebb350[];
extern const void* const DAT_142ebb418[];
// Scaleform::Render::ImageUpdateSync vftable (unnamed in the symbol map)
extern const void* const DAT_142ebb308[];
// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void Scaleform_RefCountImplCore_dtor(void* pthis);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void VirtualSlot13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info);
    };

    // Memory::pGlobalHeap
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    template <class T, int SID>
    struct AllocatorLH
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
        }
        static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        static void Construct(T* p, const T& src) { ::new (p) T(src); }
        static bool IsMovable() { return true; }
        static void Destruct(T* p) { p->~T(); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    struct ArrayDefaultPolicy
    {
        enum { Granularity = 4 };

        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }
        bool NeverShrinking() const { return false; }

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;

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
                UPInt gran = SizePolicy::Granularity;
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Allocator::IsMovable())
                    {
                        Data = static_cast<T*>(Allocator::Realloc(Data, sizeof(T) * newCapacity));
                    }
                    else
                    {
                        T* newData = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                        UPInt i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Allocator::Construct(&newData[i], Data[i]);
                            Allocator::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Allocator::Destruct(&Data[i]);
                        Allocator::Free(Data);
                        Data = newData;
                    }
                }
                else
                    Data = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(this, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(this, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        ~ArrayDataBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(UPInt newSize) { this->ResizeNoConstruct(newSize); }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        __forceinline void Clear() { Data.Resize(0); }

        void RemoveAt(UPInt index)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                ArrayData::AllocatorType::Destruct(Data.Data + index);
                memmove(Data.Data + index, Data.Data + index + 1, (Data.Size - 1 - index) * sizeof(ValueType));
                --Data.Size;
            }
        }

        ArrayData Data;
    };
}

namespace Scaleform
{
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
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

    template <class T, class B = T>
    class List
    {
    public:
        B* pPrev;
        B* pNext;
    };

    namespace Render
    {
        class ThreadCommandQueue;
        class Texture;
        class DepthStencilSurface;

        class TextureFormat
        {
        public:
            virtual ~TextureFormat();
        };

        class TextureCache : public RefCountVImpl
        {
        };

        class TextureManagerLocks : public RefCountVImpl
        {
        };

        class Image : public RefCountVImpl
        {
        };

        // stand-in: only the release (slot 2) is reached here
        class ImageUpdate
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void Release();
        };

        class ImageUpdateQueue
        {
        public:
            ~ImageUpdateQueue()
            {
                for (unsigned i = 0; i < Queue.GetSize(); i++)
                {
                    UPInt v = Queue[i];
                    if (v & 1)
                        ((ImageUpdate*)(v & ~(UPInt)1))->Release();
                    else
                        ((Image*)v)->Release();
                }
            }

            ArrayLH<UPInt> Queue;
        };

        // stand-in for RefCountBase<TextureManager,72>: its core destructor is out of line and unnamed
        class SF_NOVTABLE TextureManagerBase
        {
        public:
            virtual ~TextureManagerBase() { Scaleform_RefCountImplCore_dtor(this); }

            int RefCount;
        };

        // stand-in: its vftable is unnamed, so it is stored here by hand
        class SF_NOVTABLE ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync() { *reinterpret_cast<const void* const**>(this) = DAT_142ebb308; }
        };

        class SF_NOVTABLE TextureManager : public TextureManagerBase, public ImageUpdateSync
        {
        public:
            // stand-in for the ThreadCommand-derived service command (RefCountBase core only)
            class SF_NOVTABLE ServiceCommand
            {
            public:
                virtual ~ServiceCommand() { Scaleform_RefCountImplCore_dtor(this); }

                int RefCount;
                TextureManager* pManager;
            };

            virtual ~TextureManager();

            ServiceCommand ServiceCommandInstance;
            void* RenderThreadId;
            ThreadCommandQueue* pRTCommandQueue;
            Ptr<TextureCache> pTextureCache;
            Ptr<TextureManagerLocks> pLocks;
            ImageUpdateQueue ImageUpdates;
            ArrayLH<TextureFormat*> TextureFormats;
            List<Texture> Textures;
            List<Texture> TextureInitQueue;
            List<DepthStencilSurface> DepthStencilInitQueue;
        };

        // src: PC_PDB_2019 0x1421380b0
        TextureManager::~TextureManager()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ebb350;
            *reinterpret_cast<const void* const**>(static_cast<ImageUpdateSync*>(this)) = DAT_142ebb418;
            for (unsigned i = 0; i < TextureFormats.GetSize(); i++)
                delete TextureFormats[i];
            TextureFormats.Clear();
        }
    }
}
}   // namespace f4m_1421380b0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142138b00
// Scaleform::Render::TextureImage::`scalar deleting destructor'
namespace f4m_142138b10 {
class Heap_142138b10
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Free(void* memory);   // 0x60
};

extern Heap_142138b10* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountVImpl_FUN_14210ead0
{
public:
    virtual ~RefCountVImpl_FUN_14210ead0();

    void Scaleform_RefCountImpl_Release();   // Release

    uint64_t refCount;
};

namespace Render {

class Texture : public RefCountVImpl_FUN_14210ead0
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();       // 0x40
};

class Image : public RefCountVImpl_FUN_14210ead0
{
public:
    virtual ~Image()
    {
        Texture* texture = (Texture*)_InterlockedExchange64((long long*)&pTexture, 0);
        if (texture) {
            texture->Slot8();
            texture->Scaleform_RefCountImpl_Release();
        }
        if (pData)
            Scaleform_Memory_pGlobalHeap->Free(pData);
    }

    Texture* pTexture;      // 0x10
    uint64_t pad18;
    void* pData;            // 0x20
};

class TextureImage : public Image
{
public:
    static void operator delete(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }

    void* Render_TextureImage_scalar_deleting_destructor(uint32_t flags);

    char pad28[0x18];
};

void* TextureImage::Render_TextureImage_scalar_deleting_destructor(uint32_t flags)
{
    this->Image::~Image();
    if (flags & 1)
        operator delete(this);
    return this;
}

}
}
}   // namespace f4m_142138b10

// @f4 0x14213b760
// Scaleform::Render::Texture::LoseManager   render_image.cpp:1755
namespace f4m_14213b770 {
struct CriticalSectionData
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSectionData* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSectionData* section);

namespace Scaleform
{
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CriticalSectionData cs;
    };

    template <class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }

        C* pObject;
    };

    template <class T>
    class ListNode
    {
    public:
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = pNext = reinterpret_cast<T*>(~static_cast<uintptr_t>(0));
        }

        T* pPrev;  // +0x10 in the texture
        T* pNext;  // +0x18 in the texture
    };

    namespace Render
    {
        class TextureManager;
        class MappedTextureBase;
        class TextureFormat;

        class TextureManagerLocks
        {
        public:
            virtual ~TextureManagerLocks();

            volatile int RefCount;           // +0x08
            TextureManager* pManager;        // +0x10
            Lock TextureMutex;               // +0x18
        };

        class ImageBase
        {
        public:
            virtual ~ImageBase();
            virtual void VSlot01();
            virtual void VSlot02();
            virtual void VSlot03();
            virtual void VSlot04();
            virtual void VSlot05();
            virtual void VSlot06();
            virtual void VSlot07();
            virtual void VSlot08();
            virtual void VSlot09();
            virtual void VSlot10();
            virtual void VSlot11();
            virtual void VSlot12();
            virtual void VSlot13();
            virtual void VSlot14();
            virtual void VSlot15();
            virtual void VSlot16();
            virtual void VSlot17();
            virtual void VSlot18();
            virtual void VSlot19();
            virtual void VSlot20();
            virtual void VSlot21();
            virtual void VSlot22();
            virtual void VSlot23();
            virtual void TextureLost(unsigned int reason);
        };

        class TextureRefCount
        {
        public:
            virtual ~TextureRefCount();

            volatile int RefCount;  // +0x08
        };

        class Texture : public TextureRefCount, public ListNode<Texture>
        {
        public:
            enum CreateState
            {
                State_InitPending,
                State_InitFailed,
                State_Valid,
                State_Dead,
                State_Lost
            };

            virtual void VSlot01();
            virtual void VSlot02();
            virtual void VSlot03();
            virtual void VSlot04();
            virtual void VSlot05();
            virtual void VSlot06();
            virtual void VSlot07();
            virtual void VSlot08();
            virtual void VSlot09();
            virtual void VSlot10();
            virtual void ReleaseHWTextures(bool staging);
            virtual void LoseManager();

            Ptr<TextureManagerLocks> pManagerLocks;  // +0x20
            ImageBase* pImage;                       // +0x28
            uint32_t ImgWidth;                       // +0x30
            uint32_t ImgHeight;                      // +0x34
            CreateState State;                       // +0x38
            uint8_t MipLevels;                       // +0x3c
            uint8_t TextureCount;                    // +0x3d
            uint16_t Use;                            // +0x3e
            uint8_t TextureFlags;                    // +0x40
            MappedTextureBase* pMap;                 // +0x48
            const TextureFormat* pFormat;            // +0x50
            unsigned long textureID;                 // +0x58
        };

        // src: PC_PDB_2019 0x14213b770
        void Texture::LoseManager()
        {
            Lock::Locker lock(&pManagerLocks->TextureMutex);
            RemoveNode();
            pPrev = 0;
            pNext = 0;
            ReleaseHWTextures(true);
            State = State_Lost;
            pFormat = 0;
            ImageBase* image = pImage;
            if (image)
            {
                pImage = 0;
                image->TextureLost(0);
            }
        }
    }
}
}   // namespace f4m_14213b770

// @f4 0x14213b800
// Scaleform::Render::Texture::LoseTextureData   render_image.cpp:1780
namespace f4m_14213b810 {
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

    CRITICAL_SECTION cs;
};

template <class C>
class Ptr {
public:
    C* operator->() const { return pObject; }

    C* pObject;
};

namespace Render {

class TextureManager;

class TextureManagerLocks {
public:
    virtual ~TextureManagerLocks();

    int RefCount;
    TextureManager* pManager;
    Lock TextureMutex;
};

class ImageBase {
public:
    // Image type 6 is the drawable image (the only type whose texture data is unmapped here).
    enum ImageType {
        Type_DrawableImage = 6,
    };
    enum TextureLossReason {
        TLR_ManagerDestroyed = 0,
        TLR_DeviceLost = 1,
    };

    virtual ~ImageBase();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual ImageType GetImageType() const;
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void TextureLost(TextureLossReason reason);
};

class DrawableImage : public ImageBase {
protected:
    void unmapTextureRT();

    friend class Texture;
};

class MappedTextureBase;

class Texture {
public:
    enum CreateState {
        State_Lost = 3,
    };

    virtual ~Texture();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void ReleaseHWTextures(bool staging);
    virtual void LoseTextureData();

    int RefCount;
    Texture* pPrev;
    Texture* pNext;
    Ptr<TextureManagerLocks> pManagerLocks;
    ImageBase* pImage;
    unsigned long ImgSizeWidth;
    unsigned long ImgSizeHeight;
    CreateState State;
    unsigned char MipLevels;
    unsigned char TextureCount;
    unsigned short Use;
    unsigned char TextureFlags;
    MappedTextureBase* pMap;
};

// src: PC_PDB_2019 0x14213b810
void Texture::LoseTextureData() {
    if (pImage && pImage->GetImageType() == ImageBase::Type_DrawableImage) {
        static_cast<DrawableImage*>(pImage)->unmapTextureRT();
    }

    Lock::Locker lock(&pManagerLocks->TextureMutex);
    ReleaseHWTextures(false);
    State = State_Lost;
    if (pImage) {
        pImage->TextureLost(ImageBase::TLR_DeviceLost);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14213b810

// @f4 0x14213d3c0
// Scaleform::Render::TextureManager::UpdateImage   render_image.cpp:1535
namespace f4m_14213d3d0 {
namespace Scaleform {

class Mutex
{
public:
    void DoLock();
    void Unlock();

    class Locker
    {
    public:
        Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
};

namespace Render {

class Image;

class TextureManagerLocks
{
public:
    char pad[0x40];
    Mutex ImageLock;            // 0x40
};

class ImageUpdateQueue
{
public:
    void Add(Image* pimage);
};

class ImageUpdateSync
{
public:
    virtual void v0();
    virtual void v1();
};

class TextureManager : public ImageUpdateSync
{
public:
    virtual void UpdateImage(Image* pimage);

    char pad[0x30];
    TextureManagerLocks* pLocks;        // 0x38
    ImageUpdateQueue ImageUpdates;      // 0x40
};

// src: PC_PDB_2019 0x14213d3d0
void TextureManager::UpdateImage(Image* pimage)
{
    Mutex::Locker locker(&pLocks->ImageLock);
    ImageUpdates.Add(pimage);
}

} }
}   // namespace f4m_14213d3d0

// @f4 0x14213d410
// Scaleform::Render::TextureManager::UpdateImage   render_image.cpp:1541
namespace f4m_14213d420 {
namespace Scaleform {

class Mutex
{
public:
    void DoLock();
    void Unlock();

    class Locker
    {
    public:
        Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
};

namespace Render {

class ImageUpdate;

class TextureManagerLocks
{
public:
    char pad[0x40];
    Mutex ImageLock;            // 0x40
};

class ImageUpdateQueue
{
public:
    void Add(ImageUpdate* pimage);
};

class ImageUpdateSync
{
public:
    virtual void v0();
    virtual void v1();
};

class TextureManager : public ImageUpdateSync
{
public:
    virtual void UpdateImage(ImageUpdate* pimage);

    char pad[0x30];
    TextureManagerLocks* pLocks;        // 0x38
    ImageUpdateQueue ImageUpdates;      // 0x40
};

// src: PC_PDB_2019 0x14213d420
void TextureManager::UpdateImage(ImageUpdate* pimage)
{
    Mutex::Locker locker(&pLocks->ImageLock);
    ImageUpdates.Add(pimage);
}

} }
}   // namespace f4m_14213d420

// @f4 0x14213da30
// Scaleform::Render::TextureManager::postCreateDepthStencilSurface   render_image.cpp:1671
namespace f4m_14213da40 {
// src: PC_PDB_2019 0x14213da40
// Scaleform::Render::TextureManager::postCreateDepthStencilSurface hands a freshly created
// depth-stencil surface to the render thread: when this thread may create textures the
// surface is initialised right away, otherwise it goes on the depth-stencil init queue and
// the call waits until the render thread has initialised it.

namespace Scaleform
{
    class Mutex
    {
    public:
        void DoLock();
        void Unlock();

        void*       m_ownerThread;   // 0x00
        int         m_lockCount;     // 0x08
        int         m_unused;        // 0x0c

        class Locker
        {
        public:
            Locker(Mutex* pmutex);
            ~Locker();

            Mutex* pMutex;
        };
    };

    class WaitCondition
    {
    public:
        bool Wait(Mutex* pmutex, unsigned int timeout);

        void* m_event[2];
    };
}

namespace Scaleform { namespace Render {

    class TextureManager;
    class DepthStencilSurface;

    // Node of the intrusive queues; a surface's node is at +0x10, the manager's queue root
    // is a plain node whose address is the end marker of the queue.
    struct ListNode
    {
        ListNode* pPrev;    // 0x00
        ListNode* pNext;    // 0x08
    };

    class DepthStencilSurface
    {
    public:
        virtual ~DepthStencilSurface();                            // slot 0
        virtual TextureManager* GetTextureManager() const;         // slot 1
        virtual void GetSize(void* psize) const;                   // slot 2
        virtual bool Initialize() = 0;                             // slot 3

        unsigned int RefCount;      // 0x08
        unsigned int RefCountPad;   // 0x0c
        ListNode     Node;          // 0x10
        void*        pManagerLocks; // 0x20
        unsigned int State;         // 0x28
        unsigned int Size[2];       // 0x2c
    };

    class TextureManagerLocks
    {
    public:
        char Reserved[0x40];                                  // 0x00
        Scaleform::Mutex TextureMutex;                        // 0x40
        char Reserved2[0x68 - 0x40 - sizeof(Scaleform::Mutex)];
        Scaleform::WaitCondition InitCondition;               // 0x68
    };

    class ThreadCommandQueue
    {
    public:
        virtual void Unused0();
        virtual void SendCommands(void* pcommand);            // slot 1
    };

    class Texture
    {
    public:
        virtual ~Texture();
    };

    class TextureManager
    {
    public:
        virtual void Unused0();
        virtual Texture* CreateTexture();
        virtual void Unused2();
        virtual unsigned int GetTextureUseCaps();
        virtual void Unused4();
        virtual DepthStencilSurface* CreateDepthStencilSurface();
        virtual void Unused6();
        virtual bool CanCreateTextureCurrentThread() const;     // slot 7
        virtual void Unused8();
        virtual void Unused9();
        virtual void Unused10();
        virtual void Unused11();
        virtual void Unused12();
        virtual void Unused13();
        virtual void Unused14();
        virtual void Unused15();
        virtual void ProcessTextureKillList();                  // slot 16
        virtual void ProcessInitTextures();                     // slot 17

    protected:
        DepthStencilSurface* postCreateDepthStencilSurface(DepthStencilSurface* pdss);

    private:
        char                UnusedBase[0x10];                   // 0x08
        void*               ServiceCommandInstance[3];          // 0x18
        void*               RenderThreadId;                     // 0x30
        ThreadCommandQueue* pRTCommandQueue;                    // 0x38
        void*               pTextureCache;                      // 0x40
        TextureManagerLocks* pLocks;                            // 0x48
        char                ImageUpdates[0x18];                 // 0x50
        char                TextureFormats[0x18];               // 0x68
        char                Textures[0x10];                     // 0x80
        ListNode            DepthStencilInitQueueRoot;          // 0x90
        DepthStencilSurface* DepthStencilInitQueueLast;         // 0xa0
        char                UnusedTail[0x08];                   // 0xa8
    };

    DepthStencilSurface* TextureManager::postCreateDepthStencilSurface(DepthStencilSurface* pdss)
    {
        if (!pdss)
            return 0;

        TextureManagerLocks* pLocks = this->pLocks;
        Mutex::Locker locker(&pLocks->TextureMutex);

        if (CanCreateTextureCurrentThread())
        {
            ProcessTextureKillList();
            ProcessInitTextures();
            pdss->Initialize();
        }
        else
        {
            // Append the surface to the depth-stencil init queue.
            pdss->Node.pPrev = (ListNode*)DepthStencilInitQueueLast;
            pdss->Node.pNext = &DepthStencilInitQueueRoot;
            DepthStencilInitQueueLast->Node.pNext = (ListNode*)pdss;
            DepthStencilInitQueueLast = pdss;

            // Ask the render thread to process the queue; the manager's queue pointer is
            // read here because the render thread can replace it.
            ThreadCommandQueue*& pCommandQueue = pRTCommandQueue;
            if (pCommandQueue)
            {
                this->pLocks->TextureMutex.Unlock();
                pCommandQueue->SendCommands(ServiceCommandInstance);
                this->pLocks->TextureMutex.DoLock();
            }

            while (pdss->State == 0)
                this->pLocks->InitCondition.Wait(&this->pLocks->TextureMutex, 0xFFFFFFFF);
        }

        return pdss;
    }

}}

namespace Scaleform
{
    inline Mutex::Locker::Locker(Mutex* pmutex)
    {
        pMutex = pmutex;
        pMutex->DoLock();
    }

    inline Mutex::Locker::~Locker()
    {
        pMutex->Unlock();
    }
}
}   // namespace f4m_14213da40

// @f4 0x14213db40
// Scaleform::Render::TextureManager::postCreateTexture   render_image.cpp:1613
namespace f4m_14213db50 {
// src: PC_PDB_2019 0x14213db50 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (DoLock, Unlock, Locker)
    class Mutex
    {
    public:
        class Locker
        {
        public:
            Locker(Mutex* mutex)
            {
                pMutex = mutex;
                pMutex->DoLock();
            }
            ~Locker() { pMutex->Unlock(); }

            Mutex* pMutex;
        };

        void DoLock();
        void Unlock();

        uint8_t unknown000[0x28];
    };

    // src: PDB 1.10.155 (Wait)
    class WaitCondition
    {
    public:
        bool Wait(Mutex* pmutex, unsigned int delay = 0xffffffff);
    };

    // src: PDB 1.10.155 (slot 0, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        uint8_t unknown008[0x8];
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T> class Ptr;

    namespace Render
    {
        // src: PDB 1.10.155 (ImageType, slots)
        class ImageBase
        {
        public:
            enum ImageType
            {
                Type_ImageBase = 0,
                Type_Image = 1,
                Type_RawImage = 2
            };

            virtual ~ImageBase();
            virtual void AddRef();
            virtual void Release();
            virtual ImageType GetImageType() const;
        };

        class Image : public ImageBase
        {
        };

        // src: PDB 1.10.155 (freeData)
        class RawImage : public Image
        {
        public:
            void freeData();
        };

        // src: PDB 1.10.155 (ImageUse value)
        enum ImageUse
        {
            ImageUse_NoDataLoss = 0x100
        };

        class TextureManagerLocks;

        // src: PDB 1.10.155 (bases, CreateState, slots, members)
        class Texture : public RefCountImpl, public ListNode<Texture>
        {
        public:
            enum CreateState
            {
                State_InitPending = 0,
                State_InitFailed = 1,
                State_Valid = 2
            };

            virtual bool Initialize() = 0;
            virtual bool IsValid() const = 0;

            void Release() { Scaleform_RefCountImpl_Release(); }

            uint8_t unknown020[0x8];
            ImageBase* pImage;
            uint8_t unknown030[0x8];
            CreateState State;
        };

        // src: PDB 1.10.155 (members)
        class TextureManagerLocks
        {
        public:
            uint8_t unknown000[0x40];
            Mutex TextureMutex;
            WaitCondition TextureInitWC;
        };

        class ThreadCommand
        {
            uint8_t unknown000[0x18];
        };

        // src: PDB 1.10.155 (slot)
        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(ThreadCommand* command) = 0;
        };
    }

    // src: PDB 1.10.155 (member, operator->)
    template <>
    class Ptr<Render::TextureManagerLocks>
    {
    public:
        Render::TextureManagerLocks* operator->() const { return pObject; }

        Render::TextureManagerLocks* pObject;
    };

    template <class T, class B> class List;

    // src: PDB 1.10.155 (member, PushBack)
    template <>
    class List<Render::Texture, Render::Texture>
    {
    public:
        void PushBack(Render::Texture* p)
        {
            p->pPrev = Root.pPrev;
            p->pNext = (Render::Texture*)&Root;
            Root.pPrev->pNext = p;
            Root.pPrev = p;
        }

        ListNode<Render::Texture> Root;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (slots, members, ServiceCommand, postCreateTexture)
        class TextureManager
        {
        public:
            class ServiceCommand : public ThreadCommand
            {
            };

            virtual ~TextureManager();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknownVirtual030();
            virtual bool CanCreateTextureCurrentThread() const;
            virtual void unknownVirtual040();
            virtual void unknown048();
            virtual void unknownVirtual050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void processTextureKillList();
            virtual void processInitTextures();

            uint8_t unknown008[0x10];
            ServiceCommand ServiceCommandInstance;
            uint8_t unknown030[0x8];
            ThreadCommandQueue* pRTCommandQueue;
            uint8_t unknown040[0x8];
            Ptr<TextureManagerLocks> pLocks;
            uint8_t unknown050[0x30];
            List<Texture, Texture> Textures;
            List<Texture, Texture> TextureInitQueue;

        protected:
            Texture* postCreateTexture(Texture* ptexture, unsigned int use);
        };

        Texture* TextureManager::postCreateTexture(Texture* ptexture, unsigned int use)
        {
            if (!ptexture)
            {
                return 0;
            }
            if (!ptexture->IsValid())
            {
                ptexture->Release();
                return 0;
            }

            Mutex::Locker lock(&pLocks->TextureMutex);

            if (CanCreateTextureCurrentThread())
            {
                // finish the earlier requests before this one
                processTextureKillList();
                processInitTextures();

                if (ptexture->Initialize())
                {
                    Textures.PushBack(ptexture);
                }
            }
            else
            {
                // the render thread initializes it: hand it over and wait
                TextureInitQueue.PushBack(ptexture);

                pLocks->TextureMutex.Unlock();
                pRTCommandQueue->PushThreadCommand(&ServiceCommandInstance);
                pLocks->TextureMutex.DoLock();

                while (ptexture->State == Texture::State_InitPending)
                {
                    pLocks->TextureInitWC.Wait(&pLocks->TextureMutex);
                }
            }

            // drop the image unless its data has to be kept; a raw image frees its data too
            if (use & ImageUse_NoDataLoss)
            {
                if (ptexture->pImage && ptexture->pImage->GetImageType() == ImageBase::Type_RawImage)
                {
                    ((RawImage*)ptexture->pImage)->freeData();
                }
                ptexture->pImage = 0;
            }

            if (ptexture->State == Texture::State_InitFailed)
            {
                ptexture->pImage = 0;
                ptexture->Release();
                return 0;
            }

            return ptexture;
        }
    }
}
}   // namespace f4m_14213db50
