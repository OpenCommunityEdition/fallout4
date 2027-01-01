#include "f4_common.h"
#include <string.h>
#include <new>
#include <math.h>
#include <intrin.h>
#include <stdlib.h>
#include <stddef.h>
#include <new.h>
#include <xmmintrin.h>

// @f4 0x14208fbf0
// Scaleform::GFx::AS3::EventChains::Dispatch   as3_movieroot.cpp:3005
namespace f4m_14208fc00 {
// src: PC_PDB_2019 0x14208fc00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, template
// arguments)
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
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (member, constructors, destructor, Clear, the conversion to a pointer, the member access)
    template <class Element>
    class Ptr
    {
    public:
        Ptr(Element* object)
        {
            if (object)
            {
                object->AddRef();
            }
            pObject = object;
        }

        Ptr(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            pObject = src.pObject;
        }

        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        operator Element*() const { return pObject; }
        Element* operator->() const { return pObject; }

    private:
        Element* pObject;
    };

    // src: PDB 1.10.155 (slot 0, member, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    private:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base, members, IsAlive, GetObject, AddRef, Release): stays behind when its object dies
    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        RefCountWeakSupportImpl* GetObject() const { return pObject; }

        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
            {
                delete this;
            }
        }

    private:
        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    // src: PDB 1.10.155 (member, comparison with a pointer, the conversion to a Ptr, GetObjectThroughProxy)
    template <class Element>
    class WeakPtr
    {
    public:
        bool operator==(Element* ptr) { return GetObjectThroughProxy() == ptr; }

        operator Ptr<Element>() const { return Ptr<Element>(GetObjectThroughProxy()); }

    private:
        // the object, or none once it has died (the proxy is then let go) or is dying
        Element* GetObjectThroughProxy() const
        {
            Element* object = 0;

            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    object = (Element*)pProxy->GetObject();
                    if (object->GetRefCount() == 0)
                    {
                        object = 0;
                    }
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return object;
        }

        mutable Ptr<WeakPtrProxy> pProxy;
    };

    // src: PDB 1.10.155 (base)
    template <class Parent, int Id>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Id>
    {
    };

    // src: PDB 1.10.155 (members, GetPtr)
    template <class Element>
    class AutoPtr
    {
    public:
        Element* GetPtr() const { return pObject; }

    private:
        Element* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Destruct, CopyArrayForward): elements that may be moved in memory
    template <class Element>
    class ConstructorMov
    {
    public:
        static void Destruct(Element* item) { item->~Element(); }
        static void CopyArrayForward(Element* to, const Element* from, unsigned __int64 elementCount)
        {
            memmove(to, from, elementCount * sizeof(Element));
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class Element, int Id>
    struct AllocatorLH : AllocatorBaseLH<Id>, ConstructorMov<Element>
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class Element, class Store, class Growth>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapOwner, unsigned __int64 elementCount);

        Element* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (base, Resize): the array itself is the address that names its heap
    template <class Element, class Store, class Growth>
    struct ArrayData : public ArrayDataBase<Element, Store, Growth>
    {
        void Resize(unsigned __int64 elementCount) { this->ResizeNoConstruct(this, elementCount); }
    };

    template <class Contents> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], Clear, RemoveAt)
    template <class Element, class Store, class Growth>
    class ArrayBase<ArrayData<Element, Store, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Element& operator[](unsigned __int64 slot) { return Data.Data[slot]; }

        void Clear() { Data.Resize(0); }

        // takes out one element; the ones after it move down
        void RemoveAt(unsigned __int64 slot)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                Store::Destruct(Data.Data + slot);
                Store::CopyArrayForward(Data.Data + slot, Data.Data + slot + 1, Data.Size - 1 - slot);
                --Data.Size;
            }
        }

    private:
        ArrayData<Element, Store, Growth> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Id, class Growth>
    class ArrayLH : public ArrayBase<ArrayData<Element, AllocatorLH<Element, Id>, Growth> >
    {
    };

    // src: PDB 1.10.155 (operator()): the key itself
    template <class KeyType>
    class IdentityHash
    {
    public:
        unsigned __int64 operator()(const KeyType& value) const { return (unsigned __int64)value; }
    };

    // src: PDB 1.10.155 (members, GetHash, CalcHash, operator==, NodeHashF, NodeAltHashF): a key and its value
    template <class KeyType, class MappedType, class HashFunction>
    struct HashNode
    {
        template <class Wanted>
        bool operator==(const Wanted& other) const { return First == other; }

        template <class Wanted>
        static unsigned __int64 CalcHash(const Wanted& lookup) { return HashFunction()(lookup); }

        unsigned __int64 GetHash() const { return HashFunction()(First); }

        struct NodeHashF
        {
            template <class Item>
            unsigned __int64 operator()(const Item& item) const { return item.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class Item>
            unsigned __int64 operator()(const Item& item) const { return HashNode::CalcHash(item); }
        };

        KeyType First;
        MappedType Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash): an entry that recomputes its hash; -2 marks it unused
    template <class KeyedNode, class HashFunction>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64 mask) const { return HashFunction()(Value) & mask; }

        __int64 NextInChain;
        KeyedNode Value;
    };

    // src: PDB 1.10.155 (member, TableType with its members, GetAlt, findIndexAlt, findIndexCore, E): an open hash
    // table; the entries follow the table header in memory
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSetBase
    {
    public:
        template <class Wanted>
        Element* GetAlt(const Wanted& wanted)
        {
            __int64 found = findIndexAlt(wanted);
            if (found >= 0)
            {
                return &E(found).Value;
            }
            return 0;
        }

    private:
        template <class Wanted>
        __int64 findIndexAlt(const Wanted& wanted) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hash = AltHashFunction()(wanted) & pTable->SizeMask;
            return findIndexCore(wanted, hash);
        }

        // the entry holding the key, found through the chain that starts at its own bucket
        template <class Wanted>
        __int64 findIndexCore(const Wanted& wanted, unsigned __int64 hash) const
        {
            unsigned __int64 position = hash;
            const EntryType* entry = &E(position);

            if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != position))
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hash && entry->Value == wanted)
                {
                    return position;
                }

                position = entry->NextInChain;
                if (position == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(position);
            }
            return -1;
        }

        EntryType& E(unsigned __int64 position) { return *(((EntryType*)(pTable + 1)) + position); }
        const EntryType& E(unsigned __int64 position) const { return *(((EntryType*)(pTable + 1)) + position); }

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        TableType* pTable;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSet : public HashSetBase<Element, HashFunction, AltHashFunction, Store, EntryType>
    {
    };

    // src: PDB 1.10.155 (member, Get): a map from keys to values
    template <class KeyType, class MappedType, class HashFunction, class Store, class KeyedNode, class EntryType,
              class ContainerType = HashSet<KeyedNode, typename KeyedNode::NodeHashF, typename KeyedNode::NodeAltHashF,
                                            Store, EntryType> >
    class Hash
    {
    public:
        // the value under the key, none without one
        MappedType* Get(const KeyType& wanted)
        {
            KeyedNode* node = mHash.GetAlt(wanted);
            return node ? &node->Second : 0;
        }

    private:
        ContainerType mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, class HashFunction, int Id, class KeyedNode, class EntryType>
    class HashLH : public Hash<KeyType, MappedType, HashFunction, AllocatorLH<KeyType, Id>, KeyedNode, EntryType>
    {
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, class HashFunction, int Id>
    class HashUncachedLH
        : public HashLH<KeyType, MappedType, HashFunction, Id, HashNode<KeyType, MappedType, HashFunction>,
                        HashsetNodeEntry<HashNode<KeyType, MappedType, HashFunction>,
                                         typename HashNode<KeyType, MappedType, HashFunction>::NodeHashF> >
    {
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, int Id, class HashFunction>
    class HashIdentityLH : public HashUncachedLH<KeyType, MappedType, HashFunction, Id>
    {
    };

    // src: PDB 1.10.155 (member, constructor)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}

    private:
        unsigned char States;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, the event codes, constructor): an event and its input details
        class EventId
        {
        public:
            enum IdCode
            {
                Event_Invalid = 0
            };

            EventId(unsigned long id)
                : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), MouseWheelDelta(0)
            {
                ControllerIndex = -1;
            }

        private:
            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union
            {
                unsigned char AsciiCode;
                unsigned char ButtonId;
                unsigned int TouchID;
            };
            unsigned char RollOverCnt;
            union
            {
                char ControllerIndex;
                char MouseIndex;
                char KeyboardIndex;
            };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        // src: PDB 1.10.155 (bases, member, GetAvmObjImpl): the display object's ActionScript side sits
        // AvmObjOffset four-byte units into it
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown018[0x55];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (bases, FireEvent)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                void FireEvent(const EventId& id);
            };

            // src: PDB 1.10.155 (function name and parameter): the ActionScript side of a display object, none for
            // none
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            // src: PDB 1.10.155 (member, Dispatch): the display objects listening to each event
            class EventChains
            {
            public:
                typedef ArrayLH<WeakPtr<DisplayObject>, 2, ArrayDefaultPolicy> Chain;

                void Dispatch(EventId::IdCode evtId);

            private:
                HashIdentityLH<int, AutoPtr<Chain>, 2, IdentityHash<int> > Chains;
            };

            // Fires the event at every display object of its chain still alive; the entries of dead ones are taken
            // out on the way.
            void EventChains::Dispatch(EventId::IdCode evtId)
            {
                AutoPtr<Chain>* listeners = Chains.Get(evtId);
                if (listeners)
                {
                    Chain* entries = listeners->GetPtr();
                    for (unsigned __int64 position = 0; position < entries->GetSize();)
                    {
                        if ((*entries)[position] == 0)
                        {
                            entries->RemoveAt(position);
                            continue;
                        }
                        EventId evt(evtId);
                        Ptr<DisplayObject> target = (*entries)[position];
                        ToAvmDisplayObj(target)->FireEvent(evt);
                        ++position;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14208fc00

// @f4 0x14209a670
// Scaleform::GFx::AS3::MovieRoot::FindExtensionContexts   as3_movieroot.cpp:2777
namespace f4m_14209a680 {
namespace Scaleform {

struct MemoryHeap
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Free(void* pMem);   // slot 0x60 (placeholders above are unused slots)
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
typedef unsigned __int64 UPInt;

namespace GFx {

struct ASStringManager;

struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    uint64_t         uiUnknown10;   // meaning unknown
    uint64_t         uiUnknown18;   // meaning unknown
    uint32_t         Size;
};

struct ASStringManager
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    ASStringNode EmptyStringNode;   // shared empty-string node, at 0x68
};

struct ASConstString
{
    ASStringNode* pNode;
};

struct ASString : ASConstString
{
};

namespace AS3 {

namespace Instances { namespace fl_external {
struct ExtensionContext
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    ASString ExtensionID;
    ASString ContextType;
};
} }

} // namespace AS3
} // namespace GFx

// Reduced form of the Scaleform SDK array templates (Kernel/SF_Array.h).
struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template<class T>
struct ArrayDataLH
{
    void Reserve(UPInt newCapacity)
    {
        if (newCapacity == 0) {
            if (Data) {
                Scaleform_Memory_pGlobalHeap->Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
    }

    void Resize(UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(newSize);
        }
        Size = newSize;
    }

    T*                 Data;
    UPInt              Size;
    ArrayDefaultPolicy Policy;
};

template<class T>
struct ArrayLH
{
    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
    void Clear() { Data.Resize(0); }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1) {
            Clear();
        } else {
            memmove(Data.Data + index, Data.Data + index + 1, sizeof(T) * (Data.Size - 1 - index));
            --Data.Size;
        }
    }

    ArrayDataLH<T> Data;
};

template<class C>
struct AutoPtr
{
    C*   GetPtr() const     { return pObject; }
    C*   operator->() const { return pObject; }
    C&   operator*() const  { return *pObject; }

    C*   pObject;
    bool Owner;
};

namespace GFx {
namespace AS3 {

namespace Instances { namespace fl_sensors {
struct Accelerometer;
struct Geolocation;
} }

struct MovieRoot
{
    // Bases ASMovieRootBase, FlashUI, KeyboardState::IListener and the members MemContext .. Flags
    // (pdb offsets 0x40 .. 0x470); none of them is used here.
    uint8_t Base[0x478];
    AutoPtr<ArrayLH<Instances::fl_sensors::Accelerometer*> >         AccelerometerArray;
    AutoPtr<ArrayLH<Instances::fl_sensors::Geolocation*> >           GeolocationArray;
    AutoPtr<ArrayLH<Instances::fl_external::ExtensionContext*> >     ExtensionContextArray;

    unsigned __int64 FindExtensionContexts(ASString const& extensionID, ASString const& contextType);
};

} } }


// src: PC_PDB_2019 0x14209a680
unsigned __int64 Scaleform::GFx::AS3::MovieRoot::FindExtensionContexts(Scaleform::GFx::ASString const& extensionID, Scaleform::GFx::ASString const& contextType)
{
    if (ExtensionContextArray.GetPtr()) {
        for (__int64 i = (__int64)ExtensionContextArray->GetSize() - 1; i >= 0; i--) {
            Instances::fl_external::ExtensionContext* ctx = (*ExtensionContextArray)[i];
            if (!ctx) {
                ExtensionContextArray->RemoveAt(i);
            } else if (extensionID.pNode == ctx->ExtensionID.pNode) {
                ASStringNode* node = ctx->ContextType.pNode;
                if (contextType.pNode == node)
                    return i;
                if (contextType.pNode->Size == 0 && node == &node->pManager->EmptyStringNode)
                    return i;
            }
        }
    }
    return (unsigned __int64)-1;
}
}   // namespace f4m_14209a680

// @f4 0x1420ae2a0
// Scaleform::GFx::AS3::VM::GetUserDefinedTraits   as3_vm.cpp:4558
namespace f4m_1420ae2b0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;
    typedef long SInt32;

    class StringDataPtr
    {
    public:
        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class VMAppDomain;

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI string is reached here
                    class Namespace
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }

                        void* unk00;
                        void* unk08;
                        void* unk10;
                        void* unk18;
                        void* unk20;
                        void* unk28;
                        void* unk30;
                        ASString Uri;
                    };
                }
            }

            namespace Abc
            {
                // stand-in: only the name index is reached here
                class Instance
                {
                public:
                    SInt32 GetNameInd() const { return name_ind; }

                    void* unk00;
                    UPInt unk08;
                    UPInt unk10;
                    UInt32 unk18;
                    SInt32 unk1c;
                    SInt32 unk20;
                    SInt32 name_ind;
                };

                class ClassInfo
                {
                public:
                    const Instance& GetInstanceInfo() const { return inst_info; }

                    Instance inst_info;
                };

                class Multiname
                {
                public:
                    bool IsAnyType() const { return Kind == 0 && NameIndex == 0 && Ind == 0; }
                    SInt32 GetNamespaceInd() const { return Ind; }
                    SInt32 GetNextMultinameIndex() const { return NextIndex; }
                    SInt32 GetNameInd() const { return NameIndex; }

                    long Ind;
                    long NextIndex;
                    long NameIndex;
                    int Kind;
                };
            }

            class StringManager
            {
            public:
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
            };

            enum BuiltinType
            {
                // index of the "*" type name in the builtin string table
                AS3Builtin_any = 3
            };

            class Class;

            namespace ClassTraits
            {
                class Traits;
            }

            // stand-in: only the lookup is reached here
            template <class T, int SID>
            class MultinameHash
            {
            public:
                T* Get(const ASString& name, const Instances::fl::Namespace& ns);

                void* unk00;
                void* unk08;
            };

            // stand-in: GASRefCountBase fields are not reached here
            class VMAppDomain
            {
            public:
                ClassTraits::Traits** GetClassTrait(const ASString& name, const Instances::fl::Namespace& ns)
                {
                    ClassTraits::Traits** ptr = NULL;
                    if (ParentDomain)
                        ptr = ParentDomain->GetClassTrait(name, ns);
                    if (ptr == NULL)
                        ptr = ClassTraitsSet.Get(name, ns);
                    return ptr;
                }

                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                VMAppDomain* ParentDomain;
                MultinameHash<ClassTraits::Traits*, 329> ClassTraitsSet;
            };

            class Traits
            {
            public:
                // Traits::GetClass: no decorated name in the symbol map
                Class& AS3_Traits_GetClass() const;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // stand-in: only the instance traits pointer is reached here
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
                    bool HasInstanceTraits() const { return ITraits != NULL; }

                    void* unk00[25];
                    InstanceTraits::Traits* ITraits;
                };
            }

            namespace Classes
            {
                namespace fl_vec
                {
                    // the Vector class object; a shared header owns the name Vector, so its
                    // Resolve2Vector is reached through the address placeholder
                    class VectorClass
                    {
                    public:
                        const ClassTraits::Traits& fl_vec_Vector_Resolve2Vector(const ClassTraits::Traits& elem) const;
                    };
                }
            }

            // stand-in: vtable slot 3 is GetMultiname; the app domain follows the VM reference
            class VMFile
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual const Abc::Multiname& GetMultiname(UPInt ind) const;

                ASString GetInternedString(UPInt ind);
                Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
                VMAppDomain& GetAppDomain() const { return *AppDomain; }

                void* unk08[5];
                VMAppDomain* AppDomain;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
                const ClassTraits::Traits* AS3_VM_GetUserDefinedTraits(VMFile& file, const Abc::ClassInfo& ci);
                const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[55];
                ClassTraits::Traits* TraitsClassClass;
                ClassTraits::Traits* TraitsObject;
                ClassTraits::Traits* TraitsNamespace;
                ClassTraits::Traits* TraitsFunction;
                ClassTraits::Traits* TraitsBoolean;
                ClassTraits::Traits* TraitsNumber;
                ClassTraits::Traits* TraitsInt;
                ClassTraits::Traits* TraitsUint;
                ClassTraits::Traits* TraitsString;
                ClassTraits::Traits* TraitsArray;
                ClassTraits::Traits* TraitsQName;
                ClassTraits::Traits* TraitsCatch;
                ClassTraits::Traits* TraitsVector;
                ClassTraits::Traits* TraitsVector_int;
                ClassTraits::Traits* TraitsVector_uint;
                ClassTraits::Traits* TraitsVector_Number;
                ClassTraits::Traits* TraitsVector_String;
            };

            // src: reasoned (VM user-defined class traits lookup by the ClassInfo instance name)
            const ClassTraits::Traits* VM::AS3_VM_GetUserDefinedTraits(VMFile& file, const Abc::ClassInfo& ci)
            {
            const Abc::Multiname& mn = file.GetMultiname(ci.GetInstanceInfo().GetNameInd());
            const ASString name = file.GetInternedString(mn.GetNameInd());
            const Instances::fl::Namespace& ns = file.GetInternedNamespace(mn.GetNamespaceInd());
            ClassTraits::Traits** ptr = file.GetAppDomain().GetClassTrait(name, ns);
            if (ptr == NULL)
            {
                StringDataPtr uri;
                uri.pStr = ns.GetUri().pNode->pData;
                uri.Size = ns.GetUri().pNode->Size;
                if (uri.Size >= 13 && strncmp(uri.pStr, "scaleform.gfx", 13) == 0)
                    return Resolve2ClassTraits(file, mn);
            }
            return *ptr;
            }
        }
    }
}
}   // namespace f4m_1420ae2b0

// @f4 0x1420c32b0
// Scaleform::GFx::AS3::EventChains::QueueEvents   as3_movieroot.cpp:3027
namespace f4m_1420c32c0 {
// src: PC_PDB_2019 0x1420c32c0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, template
// arguments)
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
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (member, constructors, destructor, Clear, the conversion to a pointer, the member access)
    template <class Element>
    class Ptr
    {
    public:
        Ptr(Element* object)
        {
            if (object)
            {
                object->AddRef();
            }
            pObject = object;
        }

        Ptr(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            pObject = src.pObject;
        }

        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        operator Element*() const { return pObject; }
        Element* operator->() const { return pObject; }

    private:
        Element* pObject;
    };

    // src: PDB 1.10.155 (slot 0, member, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    private:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base, members, IsAlive, GetObject, AddRef, Release): stays behind when its object dies
    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        RefCountWeakSupportImpl* GetObject() const { return pObject; }

        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
            {
                delete this;
            }
        }

    private:
        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    // src: PDB 1.10.155 (member, comparison with a pointer, the conversion to a Ptr, GetObjectThroughProxy)
    template <class Element>
    class WeakPtr
    {
    public:
        bool operator==(Element* ptr) { return GetObjectThroughProxy() == ptr; }

        operator Ptr<Element>() const { return Ptr<Element>(GetObjectThroughProxy()); }

    private:
        // the object, or none once it has died (the proxy is then let go) or is dying
        Element* GetObjectThroughProxy() const
        {
            Element* object = 0;

            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    object = (Element*)pProxy->GetObject();
                    if (object->GetRefCount() == 0)
                    {
                        object = 0;
                    }
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return object;
        }

        mutable Ptr<WeakPtrProxy> pProxy;
    };

    // src: PDB 1.10.155 (base)
    template <class Parent, int Id>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Id>
    {
    };

    // src: PDB 1.10.155 (members, GetPtr)
    template <class Element>
    class AutoPtr
    {
    public:
        Element* GetPtr() const { return pObject; }

    private:
        Element* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Destruct, CopyArrayForward): elements that may be moved in memory
    template <class Element>
    class ConstructorMov
    {
    public:
        static void Destruct(Element* item) { item->~Element(); }
        static void CopyArrayForward(Element* to, const Element* from, unsigned __int64 elementCount)
        {
            memmove(to, from, elementCount * sizeof(Element));
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class Element, int Id>
    struct AllocatorLH : AllocatorBaseLH<Id>, ConstructorMov<Element>
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class Element, class Store, class Growth>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapOwner, unsigned __int64 elementCount);

        Element* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (base, Resize): the array itself is the address that names its heap
    template <class Element, class Store, class Growth>
    struct ArrayData : public ArrayDataBase<Element, Store, Growth>
    {
        void Resize(unsigned __int64 elementCount) { this->ResizeNoConstruct(this, elementCount); }
    };

    template <class Contents> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], Clear, RemoveAt)
    template <class Element, class Store, class Growth>
    class ArrayBase<ArrayData<Element, Store, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Element& operator[](unsigned __int64 slot) { return Data.Data[slot]; }

        void Clear() { Data.Resize(0); }

        // takes out one element; the ones after it move down
        void RemoveAt(unsigned __int64 slot)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                Store::Destruct(Data.Data + slot);
                Store::CopyArrayForward(Data.Data + slot, Data.Data + slot + 1, Data.Size - 1 - slot);
                --Data.Size;
            }
        }

    private:
        ArrayData<Element, Store, Growth> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Id, class Growth>
    class ArrayLH : public ArrayBase<ArrayData<Element, AllocatorLH<Element, Id>, Growth> >
    {
    };

    // src: PDB 1.10.155 (operator()): the key itself
    template <class KeyType>
    class IdentityHash
    {
    public:
        unsigned __int64 operator()(const KeyType& value) const { return (unsigned __int64)value; }
    };

    // src: PDB 1.10.155 (members, GetHash, CalcHash, operator==, NodeHashF, NodeAltHashF): a key and its value
    template <class KeyType, class MappedType, class HashFunction>
    struct HashNode
    {
        template <class Wanted>
        bool operator==(const Wanted& other) const { return First == other; }

        template <class Wanted>
        static unsigned __int64 CalcHash(const Wanted& lookup) { return HashFunction()(lookup); }

        unsigned __int64 GetHash() const { return HashFunction()(First); }

        struct NodeHashF
        {
            template <class Item>
            unsigned __int64 operator()(const Item& item) const { return item.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class Item>
            unsigned __int64 operator()(const Item& item) const { return HashNode::CalcHash(item); }
        };

        KeyType First;
        MappedType Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash): an entry that recomputes its hash; -2 marks it unused
    template <class KeyedNode, class HashFunction>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64 mask) const { return HashFunction()(Value) & mask; }

        __int64 NextInChain;
        KeyedNode Value;
    };

    // src: PDB 1.10.155 (member, TableType with its members, GetAlt, findIndexAlt, findIndexCore, E): an open hash
    // table; the entries follow the table header in memory
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSetBase
    {
    public:
        template <class Wanted>
        Element* GetAlt(const Wanted& wanted)
        {
            __int64 found = findIndexAlt(wanted);
            if (found >= 0)
            {
                return &E(found).Value;
            }
            return 0;
        }

    private:
        template <class Wanted>
        __int64 findIndexAlt(const Wanted& wanted) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hash = AltHashFunction()(wanted) & pTable->SizeMask;
            return findIndexCore(wanted, hash);
        }

        // the entry holding the key, found through the chain that starts at its own bucket
        template <class Wanted>
        __int64 findIndexCore(const Wanted& wanted, unsigned __int64 hash) const
        {
            unsigned __int64 position = hash;
            const EntryType* entry = &E(position);

            if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != position))
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hash && entry->Value == wanted)
                {
                    return position;
                }

                position = entry->NextInChain;
                if (position == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(position);
            }
            return -1;
        }

        EntryType& E(unsigned __int64 position) { return *(((EntryType*)(pTable + 1)) + position); }
        const EntryType& E(unsigned __int64 position) const { return *(((EntryType*)(pTable + 1)) + position); }

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        TableType* pTable;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSet : public HashSetBase<Element, HashFunction, AltHashFunction, Store, EntryType>
    {
    };

    // src: PDB 1.10.155 (member, Get): a map from keys to values
    template <class KeyType, class MappedType, class HashFunction, class Store, class KeyedNode, class EntryType,
              class ContainerType = HashSet<KeyedNode, typename KeyedNode::NodeHashF, typename KeyedNode::NodeAltHashF,
                                            Store, EntryType> >
    class Hash
    {
    public:
        // the value under the key, none without one
        MappedType* Get(const KeyType& wanted)
        {
            KeyedNode* node = mHash.GetAlt(wanted);
            return node ? &node->Second : 0;
        }

    private:
        ContainerType mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, class HashFunction, int Id, class KeyedNode, class EntryType>
    class HashLH : public Hash<KeyType, MappedType, HashFunction, AllocatorLH<KeyType, Id>, KeyedNode, EntryType>
    {
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, class HashFunction, int Id>
    class HashUncachedLH
        : public HashLH<KeyType, MappedType, HashFunction, Id, HashNode<KeyType, MappedType, HashFunction>,
                        HashsetNodeEntry<HashNode<KeyType, MappedType, HashFunction>,
                                         typename HashNode<KeyType, MappedType, HashFunction>::NodeHashF> >
    {
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, int Id, class HashFunction>
    class HashIdentityLH : public HashUncachedLH<KeyType, MappedType, HashFunction, Id>
    {
    };

    // src: PDB 1.10.155 (member, constructor)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}

    private:
        unsigned char States;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, the event codes, constructor): an event and its input details
        class EventId
        {
        public:
            enum IdCode
            {
                Event_Invalid = 0
            };

            EventId(unsigned long id)
                : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), MouseWheelDelta(0)
            {
                ControllerIndex = -1;
            }

        private:
            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union
            {
                unsigned char AsciiCode;
                unsigned char ButtonId;
                unsigned int TouchID;
            };
            unsigned char RollOverCnt;
            union
            {
                char ControllerIndex;
                char MouseIndex;
                char KeyboardIndex;
            };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        // src: PDB 1.10.155 (bases, member, GetAvmObjImpl): the display object's ActionScript side sits
        // AvmObjOffset four-byte units into it
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown018[0x55];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (bases, virtual slot 8 with its name); the slots this function does not call are named
            // by their vtable offsets
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                virtual void unknown008();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual bool OnEvent(const EventId& id);
            };

            // src: PDB 1.10.155 (function name and parameter): the ActionScript side of a display object, none for
            // none
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            // src: PDB 1.10.155 (member, QueueEvents): the display objects listening to each event
            class EventChains
            {
            public:
                typedef ArrayLH<WeakPtr<DisplayObject>, 2, ArrayDefaultPolicy> Chain;

                void QueueEvents(EventId::IdCode evtId);

            private:
                HashIdentityLH<int, AutoPtr<Chain>, 2, IdentityHash<int> > Chains;
            };

            // Queues the event on every display object of its chain still alive; the entries of dead ones are taken
            // out on the way.
            void EventChains::QueueEvents(EventId::IdCode evtId)
            {
                AutoPtr<Chain>* listeners = Chains.Get(evtId);
                if (listeners)
                {
                    Chain* entries = listeners->GetPtr();
                    for (unsigned __int64 position = 0; position < entries->GetSize();)
                    {
                        if ((*entries)[position] == 0)
                        {
                            entries->RemoveAt(position);
                            continue;
                        }
                        EventId evt(evtId);
                        Ptr<DisplayObject> target = (*entries)[position];
                        ToAvmDisplayObj(target)->OnEvent(evt);
                        ++position;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1420c32c0

// @f4 0x1420cd370
// Scaleform::GFx::AS3::SF_ECMA_dtostr   as3_value.cpp:759
namespace f4m_1420cd380 {
// src: PC_PDB_2019 0x1420cd380 (function name, parameter and local names)
// src: PDB 1.10.155 (the helpers' names, parameters and the local u)
namespace Scaleform
{
    // src: PDB 1.10.155 (function name and parameters)
    inline char* SFitoa(int val, char* dest, unsigned __int64 destsize, int radix)
    {
        _itoa_s(val, dest, destsize, radix);
        return dest;
    }

    // src: PDB 1.10.155 (function name and parameter)
    inline unsigned __int64 SFstrlen(const char* str)
    {
        return strlen(str);
    }

    namespace Alg
    {
        // src: PDB 1.10.155 (class, Copy)
        class MemUtil
        {
        public:
            static void* Copy(void* to, const void* from, unsigned __int64 size) { return memcpy(to, from, size); }
        };
    }

    // src: PDB 1.10.155 (function name)
    unsigned __int64 SFsprintf(char* dest, unsigned __int64 destsize, const char* format, ...);

    namespace GFx
    {
        namespace NumberUtil
        {
            // src: PDB 1.10.155 (function name, parameter, the local u): all exponent bits set and a fraction
            inline bool IsNaN(double v)
            {
                union
                {
                    unsigned __int64 bits;
                    double number;
                } u;
                u.number = v;
                return (u.bits & 0x7FF0000000000000ull) == 0x7FF0000000000000ull && (u.bits & 0xFFFFFFFFFFFFFull) != 0;
            }

            // src: PDB 1.10.155 (function name, parameter, the local u)
            inline bool IsPOSITIVE_INFINITY(double v)
            {
                union
                {
                    unsigned __int64 bits;
                    double number;
                } u;
                u.number = v;
                return u.bits == 0x7FF0000000000000ull;
            }

            // src: PDB 1.10.155 (function name, parameter, the local u)
            inline bool IsNEGATIVE_INFINITY(double v)
            {
                union
                {
                    unsigned __int64 bits;
                    double number;
                } u;
                u.number = v;
                return u.bits == 0xFFF0000000000000ull;
            }
        }

        namespace AS3
        {
            // Writes val into buffer the way ECMA-262 9.8.1 turns a number into a string and returns its length:
            // integers directly; otherwise with up to 16 significant digits (more for large values), a point for a
            // comma, no leading zeros in the exponent, and small negative exponents (down to e-6) written out as
            // leading zeros.
            unsigned __int64 SF_ECMA_dtostr(char* buffer, int bufflen, double val)
            {
                const int whole = static_cast<int>(val);
                if (val == whole)
                {
                    SFitoa(whole, buffer, bufflen, 10);
                    return SFstrlen(buffer);
                }

                if (NumberUtil::IsNaN(val))
                {
                    Alg::MemUtil::Copy(buffer, "NaN", 4);
                    return 3;
                }
                if (NumberUtil::IsPOSITIVE_INFINITY(val))
                {
                    Alg::MemUtil::Copy(buffer, "Infinity", sizeof("Infinity"));
                    return sizeof("Infinity") - 1;
                }
                if (NumberUtil::IsNEGATIVE_INFINITY(val))
                {
                    Alg::MemUtil::Copy(buffer, "-Infinity", sizeof("-Infinity"));
                    return sizeof("-Infinity") - 1;
                }

                char temp[40] = { 0 };
                char* out;
                char* in;

                // values from 1e16 up to 1e21 keep all their integer digits (17 to 21); the others 16 at most, the
                // digits a double holds exactly
                char format[] = "%.16g";
                const double magnitude = fabs(val);
                if (magnitude >= 1.0e16 && magnitude < 1.0e21)
                {
                    format[3] = '7';
                    if (magnitude >= 1.0e17)
                    {
                        format[3] = '8';
                        if (magnitude >= 1.0e18)
                        {
                            format[3] = '9';
                            if (magnitude >= 1.0e19)
                            {
                                format[2] = '2';
                                format[3] = '0';
                                if (magnitude >= 1.0e20)
                                {
                                    format[2] = '2';
                                    format[3] = '1';
                                }
                            }
                        }
                    }
                }

                const int length = static_cast<int>(SFsprintf(temp, sizeof(temp), format, val));

                // without an exponent, a last digit that follows zeros after the point is rounding noise: cut it off
                // with the zeros
                {
                    bool hasExponent = false;
                    for (int at = 0; at < length; ++at)
                    {
                        if (temp[at] == 'e')
                        {
                            hasExponent = true;
                            break;
                        }
                    }

                    if (!hasExponent)
                    {
                        int dotAt = 0;
                        bool hasDot = false;
                        for (; temp[dotAt] != 0; ++dotAt)
                        {
                            const char ch = temp[dotAt];
                            if (ch == '.' || ch == ',')
                            {
                                hasDot = true;
                                break;
                            }
                        }

                        if (hasDot && temp[length - 1] != '0')
                        {
                            int at = length - 2;
                            for (; at > dotAt; --at)
                            {
                                if (temp[at] != '0')
                                {
                                    break;
                                }
                            }

                            // at least one digit other than zero stays after the point
                            if (at < length - 2 && at != dotAt)
                            {
                                temp[at + 1] = 0;
                            }
                        }
                    }
                }

                // copy to buffer: a comma (from the locale) becomes a point, the exponent loses its leading zeros
                bool exponentNegative = false;
                int exponent = 0;
                for (out = buffer, in = temp; *in != 0; in++)
                {
                    if (*in == ',')
                    {
                        *out++ = '.';
                        continue;
                    }

                    if (*in == 'e')
                    {
                        *out++ = *in++;

                        if (*in == '-' || *in == '+')
                        {
                            if (*in == '-')
                            {
                                exponentNegative = true;
                            }
                            *out++ = *in++;
                        }

                        while (*in == '0')
                        {
                            in++;
                        }

                        while (*in >= '0' && *in <= '9')
                        {
                            exponent = exponent * 10 + (*in - '0');
                            *out++ = *in++;
                        }
                        break;
                    }

                    *out++ = *in;
                }

                // an exponent from e-1 to e-6 is written out instead: "0.", the zeros, then the digits without the point
                if (exponentNegative && exponent > 0 && exponent <= 6)
                {
                    in = temp;
                    out = buffer;
                    if (*in == '-')
                    {
                        in++;
                        out++;
                    }

                    // a single digit before the point, as printf writes an exponent
                    if (*in >= '1' && *in <= '9' && out[1] == '.')
                    {
                        *out++ = '0';
                        *out++ = '.';
                        for (int zeros = 1; zeros < exponent; zeros++)
                        {
                            *out++ = '0';
                        }

                        while (*in != 'e')
                        {
                            if (*in >= '0' && *in <= '9')
                            {
                                *out++ = *in;
                            }
                            in++;
                        }
                    }
                }

                *out = 0;
                return out - buffer;
            }
        }
    }
}
}   // namespace f4m_1420cd380

