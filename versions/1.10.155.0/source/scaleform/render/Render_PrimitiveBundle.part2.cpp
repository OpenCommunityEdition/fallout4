#include "f4_common.h"


// @f4 0x142398950
// Scaleform::Render::UserDataBundle::UserDataBundle   render_primitivebundle.cpp:289
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142398960 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::Bundle, Render::UserDataBundle vftables
extern const void* const DAT_142f00910[];
extern const void* const DAT_142f00a48[];
// Render::UserDataPrimitive vftables (RefCountBase part, RenderQueueItem::Interface part)
extern const void* const DAT_142f00880[];
extern const void* const DAT_142f00888[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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

    class RefCountNTSImplCore
    {
    public:
        RefCountNTSImplCore() : RefCount(1) {}
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        RefCountNTSImpl() {}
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

    template <class C, int StatType>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType>
    {
    public:
        RefCountBaseNTS() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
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

    namespace Render
    {
        class BundleEntry;

        struct UserDataState
        {
            struct Data : public RefCountVImpl
            {
            };
        };

        struct RenderQueueItem
        {
            class Interface
            {
            public:
                virtual ~Interface();
            };
        };

        class Bundle;
    }

    // The Bundle vftable (DAT_142f00910, no symbol-map name) is stored by hand right after the
    // refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBaseNTS<Render::Bundle, 67>::RefCountBaseNTS()
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142f00910;
    }

    namespace Render
    {
        // The game's Bundle vftable (DAT_142f00910) has no symbol-map name, so its ctor stores it by hand.
        class SF_NOVTABLE Bundle : public RefCountBaseNTS<Bundle, 67>
        {
        public:
            Bundle(BundleEntry* top) : NeedUpdate(true), FrameId(0)
            {
                UpdateChain(top);
                NeedUpdate = true;
            }

            void UpdateChain(BundleEntry* pentry);

            ArrayLH<BundleEntry*, 2, ArrayDefaultPolicy> Entries;
            BundleEntry* pTop;
            bool NeedUpdate;
            unsigned int FrameId;
        };

        // The game's UserDataPrimitive vftables (DAT_142f00880 / DAT_142f00888) have no
        // symbol-map names, so its ctor stores them by hand.
        class SF_NOVTABLE UserDataPrimitive : public RefCountBase<UserDataPrimitive, 67>, public RenderQueueItem::Interface
        {
        public:
            UserDataPrimitive(UserDataState::Data* data)
                : pData((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<UserDataPrimitive, 67>*>(this)) = DAT_142f00880,
                         *reinterpret_cast<const void* const**>(static_cast<RenderQueueItem::Interface*>(this)) = DAT_142f00888, data))
            {
            }

            Ptr<UserDataState::Data> pData;
        };

        // The game's UserDataBundle vftable (DAT_142f00a48) has no symbol-map name, so the ctor stores it by hand.
        class SF_NOVTABLE UserDataBundle : public Bundle
        {
        public:
            UserDataBundle(UserDataState::Data* data);

            UserDataPrimitive Prim;
        };

        // src: PC_PDB_2019 0x142398960
        UserDataBundle::UserDataBundle(UserDataState::Data* data) : Bundle(0), Prim((*reinterpret_cast<const void* const**>(this) = DAT_142f00a48, data))
        {
        }
    }
}
}   // namespace f4m_142398960
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142399260
// Scaleform::Render::UserDataBundle::~UserDataBundle
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142399270 {
#define SF_NOVTABLE __declspec(novtable)

// vftables of Bundle, UserDataPrimitive (two parts) and its interface base (unnamed in the symbol map)
extern const void* const DAT_142f00910[];
extern const void* const DAT_142f00880[];
extern const void* const DAT_142f00888[];
extern const void* const DAT_142eeb0a8[];

namespace Scaleform
{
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
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void Scaleform_RefCountImplCore_dtor(void* pthis);
// Scaleform::RefCountNTSImplCore::~RefCountNTSImplCore (unnamed in the symbol map)
void Scaleform_RefCountNTSImplCore_dtor(void* pthis);

namespace Scaleform
{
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

    namespace Render
    {
        class UserDataState : public RefCountVImpl
        {
        };

        // stand-ins for the bases of UserDataPrimitive: their destructors only reset vftables / run the core destructor
        struct UserDataPrimitiveCore
        {
            ~UserDataPrimitiveCore() { Scaleform_RefCountImplCore_dtor(this); }

            const void* const* vfptr;
            int RefCount;
        };

        struct UserDataPrimitiveNotify
        {
            ~UserDataPrimitiveNotify() { vfptr = DAT_142eeb0a8; }

            const void* const* vfptr;
        };

        struct UserDataPrimitive : public UserDataPrimitiveCore, public UserDataPrimitiveNotify
        {
            ~UserDataPrimitive()
            {
                UserDataPrimitiveCore::vfptr = DAT_142f00880;
                UserDataPrimitiveNotify::vfptr = DAT_142f00888;
            }

            Ptr<UserDataState> pData;
        };

        class SF_NOVTABLE BundleCore
        {
        public:
            virtual ~BundleCore() { Scaleform_RefCountNTSImplCore_dtor(this); }

            int RefCount;
        };

        class SF_NOVTABLE Bundle : public BundleCore
        {
        public:
            struct BundleEntry;
            struct EntryArray
            {
                ~EntryArray()
                {
                    BundleEntry** p = Data + Size - 1;
                    for (unsigned __int64 i = Size; i; --i, --p)
                        p->~PtrT();
                    Scaleform_Memory_pGlobalHeap->Free(Data);
                }
                typedef BundleEntry* PtrT;

                BundleEntry** Data;
                unsigned __int64 Size;
                unsigned __int64 Capacity;
            };

            virtual ~Bundle() { *reinterpret_cast<const void* const**>(this) = DAT_142f00910; }

            EntryArray Entries;
            void* unk28[2];
        };

        class SF_NOVTABLE UserDataBundle : public Bundle
        {
        public:
            virtual ~UserDataBundle();

            UserDataPrimitive Prim;
        };

        // src: PC_PDB_2019 0x142399270
        UserDataBundle::~UserDataBundle()
        {
        }
    }
}
}   // namespace f4m_142399270
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142399930
// Scaleform::Render::FilterBundle::`scalar deleting destructor'
namespace f4m_142399940 {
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
extern void* DAT_142f00910[];  // Scaleform::Render::Bundle vftable

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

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

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;  // 08
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void Release();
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

    template <class T>
    class ArrayLH_POD
    {
    public:
        ~ArrayLH_POD() { Memory::Free(Data); }

        T* Data;
        size_t Size;
        size_t Capacity;
    };

    namespace Render
    {
        class BundleEntry;

        class FilterSet : public RefCountVImpl
        {
        };

        class CacheablePrimitive
        {
        public:
            virtual ~CacheablePrimitive();

            uint64_t uiUnk08[9];  // 08
        };

        class FilterPrimitive : public CacheablePrimitive
        {
        public:
            Ptr<FilterSet> Filters;  // 50
        };

        // Bundle's own destructor (a vftable store, then its members and base) is written out in the
        // scalar deleting destructor below; its vftable is only known by address.
        class Bundle : public RefCountBaseNTS<Bundle, 0>
        {
        public:
            ArrayLH_POD<BundleEntry*> Entries;  // 10
            BundleEntry* pTop;                  // 28
            bool NeedUpdate;                    // 30
        };

        class FilterBundle : public Bundle
        {
        public:
            void* Render_FilterBundle_scalar_deleting_destructor(unsigned int flags);

            FilterPrimitive Prim;  // 38
        };

        // src: PC_PDB_2019 0x142399940
        // Q14: the compiler-generated scalar deleting destructor, written by hand.
        void* FilterBundle::Render_FilterBundle_scalar_deleting_destructor(unsigned int flags)
        {
            Prim.FilterPrimitive::~FilterPrimitive();
            *reinterpret_cast<void**>(this) = DAT_142f00910;  // Q14: ~Bundle's vftable store, written by hand
            Entries.~ArrayLH_POD();
            this->RefCountNTSImplCore::~RefCountNTSImplCore();
            if (flags & 1)
                operator delete(this);
            return this;
        }
    }
}
}   // namespace f4m_142399940

// @f4 0x14239aca0
// Scaleform::Render::BlendModeBundle::InsertEntry   render_primitivebundle.cpp:250
namespace f4m_14239acb0 {
namespace Scaleform { namespace Render {

struct Counted_14239acb0
{
    char pad00[8];
    int refs;                   // 0x08
};

namespace MatrixPoolImpl { struct DataHeader { void Release(); }; }

extern Counted_14239acb0* MatrixPoolImpl_HMatrix_NullHandle;      // empty handle sentinel

struct Handle_14239acb0
{
    Counted_14239acb0** slot;

    Handle_14239acb0(const Handle_14239acb0& other) throw() : slot(other.slot)
    {
        if (slot != &MatrixPoolImpl_HMatrix_NullHandle)
            ++(*slot)->refs;
    }
    ~Handle_14239acb0() throw()
    {
        if (slot != &MatrixPoolImpl_HMatrix_NullHandle)
            ((MatrixPoolImpl::DataHeader*)*slot)->Release();
    }
};

class Node_14239acb0
{
public:
    virtual void v0();
    virtual int GetType();                  // slot 1
    Node_14239acb0* next;                   // 0x08
    char pad10[0x98 - 0x10];
    Handle_14239acb0 handle;                // 0x98
};

class TreeCacheNode
{
public:
    char pad00[0x38];
    Node_14239acb0* first;                  // 0x38
};

class BundleEntry
{
public:
    char pad00[0x38];
    TreeCacheNode* pSourceNode;             // 0x38
};

class Bundle
{
public:
    virtual void InsertEntry(unsigned __int64 index, BundleEntry* entry);
};

void Render_CacheablePrimitive_Insert(void* prim, unsigned __int64 index, const Handle_14239acb0* handle);

class BlendModeBundle : public Bundle
{
public:
    char pad08[0x38 - 0x08];
    char Prim[1];                           // 0x38

    virtual void InsertEntry(unsigned __int64 index, BundleEntry* entry);
};

// src: PC_PDB_2019 0x14239acb0
void BlendModeBundle::InsertEntry(unsigned __int64 index, BundleEntry* entry)
{
    Bundle::InsertEntry(index, entry);
    Node_14239acb0* node = entry->pSourceNode->first;
    while (node)
    {
        if (node->GetType() == 1)
            break;
        node = node->next;
    }
    Handle_14239acb0 handle(node->handle);
    Render_CacheablePrimitive_Insert(Prim, index, &handle);
}

}}
}   // namespace f4m_14239acb0

// @f4 0x14239adf0
// Scaleform::Render::FilterBundle::InsertEntry   render_primitivebundle.cpp:227
namespace f4m_14239ae00 {
// src: PC_PDB_2019 0x14239ae00

namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
struct EntryHandle;
class HMatrix;
} } }

extern Scaleform::Render::MatrixPoolImpl::EntryHandle MatrixPoolImpl_HMatrix_NullHandle;
void Render_CacheablePrimitive_Insert(void* prim, uint64_t index, const Scaleform::Render::MatrixPoolImpl::HMatrix& m);

namespace Scaleform { namespace Render {

class BundleEntry;
class Effect;
class TreeCacheNode;

namespace MatrixPoolImpl {

class DataHeader {
public:
    EntryHandle* pHandle;                // +0
    uint32_t RefCount;                   // +8
    void AddRef() { ++RefCount; }
    void Release();
};

struct EntryHandle {
    DataHeader* pHeader;                 // +0
    void AddRef() { pHeader->AddRef(); }
    void Release() { pHeader->Release(); }
};

class HMatrix {
    EntryHandle* pHandle;                // +0
public:
    HMatrix() : pHandle(0) {}
    HMatrix(const HMatrix& other) : pHandle(other.pHandle) {
        if (pHandle != &MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->AddRef();
    }
    ~HMatrix() {
        if (pHandle != &MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->Release();
    }
};

} // namespace MatrixPoolImpl

using MatrixPoolImpl::HMatrix;

class TreeCacheNode {
    uint8_t reserved[0x38];
public:
    Effect* Effects;                     // +0x38
};

class Effect {
public:
    virtual void EffectSlot0() = 0;      // vtable slot 0
    virtual int GetType() const = 0;     // vtable slot 1
    Effect* pNext;                       // +0x08
private:
    uint8_t reserved[0x90];              // up to +0xa0
public:
    HMatrix BoundsMatrix;                // +0xa0
};

class BundleEntry {
    uint8_t reserved[0x38];
public:
    TreeCacheNode* pSourceNode;          // +0x38
};

class Bundle {
public:
    virtual void InsertEntry(uint64_t index, BundleEntry* entry);
private:
    uint8_t reserved[0x30];
};

struct FilterPrimitive {
    uint8_t reserved[8];
};

class FilterBundle : public Bundle {
public:
    virtual void InsertEntry(uint64_t index, BundleEntry* entry);
    FilterPrimitive Prim;                // +0x38
};

void FilterBundle::InsertEntry(uint64_t index, BundleEntry* entry)
{
    Bundle::InsertEntry(index, entry);
    TreeCacheNode* source = entry->pSourceNode;
    Effect* effect = source->Effects;
    while (effect) {
        if (effect->GetType() == 3)
            break;
        effect = effect->pNext;
    }
    HMatrix matrix(effect->BoundsMatrix);
    Render_CacheablePrimitive_Insert(&Prim, index, matrix);
}

} } // namespace Scaleform::Render
}   // namespace f4m_14239ae00
