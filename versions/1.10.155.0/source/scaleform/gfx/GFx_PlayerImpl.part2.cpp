#include "f4_common.h"
#include <new>
#include <windows.h>
#include <xmmintrin.h>
#include <type_traits>
#include <intrin.h>

// @f4 0x1420fbc90
// Scaleform::GFx::MovieImpl::AddMovieDefToKillList   gfx_playerimpl.cpp:5482
namespace f4m_1420fbca0 {
namespace Scaleform {
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, int Stat> struct AllocatorGH {};

template<class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    Policy PolicyData;
    void ResizeNoConstruct(const void* heapAddress, size_t count);

    void PushBack(const T& value)
    {
        ResizeNoConstruct(this, Size + 1);
        new (Data + (Size - 1)) T(value);
    }
};

namespace GFx {
class Resource {
public:
    void AddRef();
    void Release();
};
class MovieDefImpl : public Resource {};

template<class T> class ResourcePtr {
    T* pObject;
public:
    ResourcePtr(T* object)
    {
        if (object)
            object->AddRef();
        pObject = object;
    }
    ResourcePtr(const ResourcePtr& other)
    {
        T* object = other.pObject;
        if (object)
            object->AddRef();
        pObject = object;
    }
    ~ResourcePtr()
    {
        if (pObject)
            pObject->Release();
    }
    T* GetPtr() const { return pObject; }
};

class MovieImpl {
public:
    void AddMovieDefToKillList(MovieDefImpl* movieDef);

private:
    struct MDKillListEntry {
        uint64_t CaptureFrameId;
        ResourcePtr<MovieDefImpl> pMovieDef;

        MDKillListEntry(uint64_t frameId, MovieDefImpl* movieDef)
            : CaptureFrameId(frameId), pMovieDef(movieDef) {}
    };
    typedef ArrayDataBase<MDKillListEntry, AllocatorGH<MDKillListEntry, 0x147>, ArrayDefaultPolicy> KillListData;

    unsigned char movieState[0x2fc0];
    KillListData MovieDefKillList;
    unsigned char captureState[0xf0];
    uint64_t CaptureFrameId;
};

// src: PC_PDB_2019 0x1420fbca0
void MovieImpl::AddMovieDefToKillList(MovieDefImpl* movieDef)
{
    if (!movieDef)
        return;

    for (size_t index = 0; index < MovieDefKillList.Size; ++index) {
        if (MovieDefKillList.Data[index].pMovieDef.GetPtr() == movieDef) {
            MovieDefKillList.Data[index].CaptureFrameId = CaptureFrameId;
            return;
        }
    }

    MovieDefKillList.PushBack(MDKillListEntry(CaptureFrameId, movieDef));
}
}
}
}   // namespace f4m_1420fbca0

// @f4 0x1420fd470
// Scaleform::GFx::MovieImpl::AdvanceFrame   gfx_playerimpl.cpp:2451
namespace f4m_1420fd480 {
// src: PC_PDB_2019 0x1420fd480 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, virtual slots, template
// arguments)
namespace Scaleform
{
    namespace SIMD
    {
        namespace SSE
        {
            // src: PDB 1.10.155 (Prefetch, PrefetchObj)
            class InstructionSet
            {
            public:
                // into the second-level cache only
                static void Prefetch(const void* p, int offset) { _mm_prefetch((const char*)p + offset, _MM_HINT_T1); }

                // every 32-byte line of the object, for objects up to 256 bytes
                template <class Fetched>
                static void PrefetchObj(const Fetched* obj)
                {
                    static const int lineSize = 32;
                    switch ((sizeof(Fetched) - 1) / lineSize)
                    {
                    default:
                    case 7:
                        Prefetch(obj, 7 * lineSize);
                    case 6:
                        Prefetch(obj, 6 * lineSize);
                    case 5:
                        Prefetch(obj, 5 * lineSize);
                    case 4:
                        Prefetch(obj, 4 * lineSize);
                    case 3:
                        Prefetch(obj, 3 * lineSize);
                    case 2:
                        Prefetch(obj, 2 * lineSize);
                    case 1:
                        Prefetch(obj, 1 * lineSize);
                    case 0:
                        Prefetch(obj, 0 * lineSize);
                    }
                }
            };
        }

        typedef SSE::InstructionSet IS;
    }

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (slots 10, 11 and 12: Alloc, Realloc and Free with their parameters); the slots this function
    // does not call are named by their vtable offsets
    class MemoryHeap
    {
    public:
        virtual void unknownVirtual000();
        virtual void unknownVirtual008();
        virtual void unknownVirtual010();
        virtual void unknownVirtual018();
        virtual void unknownVirtual020();
        virtual void unknownVirtual028();
        virtual void unknownVirtual030();
        virtual void unknownVirtual038();
        virtual void unknownVirtual040();
        virtual void unknownVirtual048();
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, unsigned __int64 newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Alloc, Realloc, Free)
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
        static void* Realloc(void* old, unsigned __int64 newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(old, newSize); }
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { ++RefCount; }
        void Release() const;

    private:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (member, constructors, destructor, the conversion to a pointer)
    template <class Pointee>
    class Ptr
    {
    public:
        Ptr(Pointee* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        Ptr(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        operator Pointee*() const { return pObject; }

    private:
        Pointee* pObject;
    };

    // src: PDB 1.10.155 (StatId, Alloc, Realloc, Free): the global heap's allocator lets an empty block through
    template <int Id>
    class AllocatorBaseGH
    {
    public:
        enum
        {
            StatId = Id
        };

        static void* Alloc(const void*, unsigned __int64 size, const char*, unsigned int)
        {
            return Memory::Alloc(size, AllocInfo(StatId, 0, 0));
        }
        static void* Realloc(void* old, unsigned __int64 newSize, const char*, unsigned int)
        {
            return Memory::Realloc(old, newSize);
        }
        static void Free(void* memory)
        {
            if (memory)
                Memory::Free(memory);
        }
    };

    // src: PDB 1.10.155 (Construct, Destruct, DestructArray, IsMovable)
    template <class Element>
    class ConstructorMov
    {
    public:
        static void Construct(void* p, const Element& source) { ::new (p) Element(source); }
        static void Destruct(Element* p) { p->~Element(); }
        static bool IsMovable() { return true; }

        static void DestructArray(Element* p, unsigned __int64 count)
        {
            p += count - 1;
            for (unsigned __int64 n = 0; n < count; ++n, --p)
                p->~Element();
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class Element, int Id>
    struct AllocatorGH : AllocatorBaseGH<Id>, ConstructorMov<Element>
    {
    };

    // src: PDB 1.10.155 (member, constructor, the capacity rules)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        unsigned __int64 GetMinCapacity() const { return 0; }
        unsigned __int64 GetGranularity() const { return 4; }
        bool NeverShrinking() const { return 0; }

        unsigned __int64 GetCapacity() const { return Capacity; }
        void SetCapacity(unsigned __int64 capacity) { Capacity = capacity; }

    private:
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, constructor, destructor, ResizeNoConstruct and its parameters)
    template <class Element, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}
        ~ArrayDataBase()
        {
            Allocation::DestructArray(Data, Size);
            Allocation::Free(Data);
        }

        unsigned __int64 GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;

            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocation::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                unsigned __int64 granularity = Policy.GetGranularity();
                newCapacity = (newCapacity + granularity - 1) / granularity * granularity;
                if (Data)
                {
                    if (Allocation::IsMovable())
                    {
                        Data = (Element*)Allocation::Realloc(Data, sizeof(Element) * newCapacity, __FILE__, __LINE__);
                    }
                    else
                    {
                        Element* moved = (Element*)Allocation::Alloc(pheapAddr, sizeof(Element) * newCapacity, __FILE__,
                                                                    __LINE__);
                        unsigned __int64 n, kept;
                        kept = (Size < newCapacity) ? Size : newCapacity;
                        for (n = 0; n < kept; ++n)
                        {
                            Allocation::Construct(&moved[n], Data[n]);
                            Allocation::Destruct(&Data[n]);
                        }
                        for (n = kept; n < Size; ++n)
                        {
                            Allocation::Destruct(&Data[n]);
                        }
                        Allocation::Free(Data);
                        Data = moved;
                    }
                }
                else
                {
                    Data = (Element*)Allocation::Alloc(pheapAddr, sizeof(Element) * newCapacity, __FILE__, __LINE__);
                }
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;

            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            // the size changes only once the storage is in place
            Size = newSize;
        }

        Element* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class Element, class Allocation, class Sizing>
    struct ArrayData : ArrayDataBase<Element, Allocation, Sizing>
    {
        void PushBack(const Element& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (member, GetSize, operator[], PushBack)
    template <class Storage>
    class ArrayBase;

    template <class Element, class Allocation, class Sizing>
    class ArrayBase<ArrayData<Element, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Element& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void PushBack(const Element& val) { Data.PushBack(val); }

    private:
        ArrayData<Element, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Id, class Sizing>
    class Array : public ArrayBase<ArrayData<Element, AllocatorGH<Element, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        class MovieImpl;

        // src: PDB 1.10.155 (G_SetFlag, G_IsFlagSet)
        template <unsigned long Mask>
        inline void G_SetFlag(unsigned long& flags, bool state)
        {
            (state) ? (flags |= Mask) : (flags &= (~Mask));
        }

        template <unsigned long Mask>
        inline bool G_IsFlagSet(unsigned long flags)
        {
            return (flags & Mask) != 0;
        }

        // src: PDB 1.10.155 (base, member, the flag mask, virtual slot 71, CanAdvanceChar); the slots this function does
        // not call are named by their vtable offsets
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            enum FlagMasks
            {
                Mask_MarkedForRemove = 0x40
            };

            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void unknownVirtual1a8();
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void unknownVirtual1c0();
            virtual void unknownVirtual1c8();
            virtual void unknownVirtual1d0();
            virtual void unknownVirtual1d8();
            virtual void unknownVirtual1e0();
            virtual void unknownVirtual1e8();
            virtual void unknownVirtual1f0();
            virtual void unknownVirtual1f8();
            virtual void unknownVirtual200();
            virtual void unknownVirtual208();
            virtual void unknownVirtual210();
            virtual void unknownVirtual218();
            virtual void unknownVirtual220();
            virtual void unknownVirtual228();
            virtual void unknownVirtual230();
            virtual void AdvanceFrame(bool nextFrame, float framePos);

            // only an object not marked for removal advances
            bool CanAdvanceChar() const { return !(Flags & Mask_MarkedForRemove); }

        private:
            uint8_t unknown010[0x5a];
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (base, member, the flag mask, IsExecutionAborted)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_ExecutionAborted = 0x20
            };

            bool IsExecutionAborted() const { return (Flags & Mask_ExecutionAborted) != 0; }

        private:
            uint8_t unknown070[0x18];
            unsigned short Flags;
        };

        // src: PDB 1.10.155 (base, members, the flag masks, virtual slot 103, the playlist and flag helpers); the slots
        // this function does not call are named by their vtable offsets
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FlagMasks
            {
                Mask_ReqPartialAdvance = 0x100000,
                Mask_OptAdvList = 0x200000,
                Mask_MarkedToRemoveFromOptAdvList = 0x400000,
                Mask_OptAdvListMarker = 0x800000
            };

            virtual void unknownVirtual240();
            virtual void unknownVirtual248();
            virtual void unknownVirtual250();
            virtual void unknownVirtual258();
            virtual void unknownVirtual260();
            virtual void unknownVirtual268();
            virtual void unknownVirtual270();
            virtual void unknownVirtual278();
            virtual void unknownVirtual280();
            virtual void unknownVirtual288();
            virtual void unknownVirtual290();
            virtual void unknownVirtual298();
            virtual void unknownVirtual2a0();
            virtual void unknownVirtual2a8();
            virtual void unknownVirtual2b0();
            virtual void unknownVirtual2b8();
            virtual void unknownVirtual2c0();
            virtual void unknownVirtual2c8();
            virtual void unknownVirtual2d0();
            virtual void unknownVirtual2d8();
            virtual void unknownVirtual2e0();
            virtual void unknownVirtual2e8();
            virtual void unknownVirtual2f0();
            virtual void unknownVirtual2f8();
            virtual void unknownVirtual300();
            virtual void unknownVirtual308();
            virtual void unknownVirtual310();
            virtual void unknownVirtual318();
            virtual void unknownVirtual320();
            virtual void unknownVirtual328();
            virtual void unknownVirtual330();
            virtual int CheckAdvanceStatus(bool checkChildren);

            void SetOptAdvListFlag(bool v = true) { (v) ? Flags |= Mask_OptAdvList : Flags &= (~Mask_OptAdvList); }
            void ClearOptAdvListFlag() { SetOptAdvListFlag(false); }
            bool IsReqPartialAdvanceFlagSet() const { return (Flags & Mask_ReqPartialAdvance) != 0; }
            bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & Mask_MarkedToRemoveFromOptAdvList) != 0; }
            void SetOptAdvListMarker(bool v)
            {
                (v) ? Flags |= Mask_OptAdvListMarker : Flags &= (~Mask_OptAdvListMarker);
            }
            bool IsValidOptAdvListMember(MovieImpl* proot) const;
            void AddToOptimizedPlayList();
            void RemoveFromOptimizedPlayList();

            InteractiveObject* pPlayNext;
            uint8_t unknown098[0x8];
            InteractiveObject* pPlayNextOpt;
            InteractiveObject* pPlayPrevOpt;
            uint8_t unknown0b0[0x8];
            unsigned long Flags;
            uint8_t unknown0bc[0x1c];
        };

        // src: PDB 1.10.155 (virtual slot 28); the slots this function does not call are named by their vtable offsets
        class ASMovieRootBase
        {
        public:
            virtual void unknownVirtual000();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void OnNextFrame() = 0;
        };

        // src: PDB 1.10.155 (members, the flag enumerators, IsOptAdvanceListInvalid, SetRegisteredFontsChanged,
        // AdvanceFrame and its parameters)
        class MovieImpl
        {
        public:
            enum FlagsType
            {
                Flag_OptimizedAdvanceListInvalid = 0x80000
            };

            enum Flags2Type
            {
                Flag2_RegisteredFontsChanged = 2,
                Flag2_OptAdvListMarker = 8
            };

            bool IsOptAdvanceListInvalid() const { return G_IsFlagSet<Flag_OptimizedAdvanceListInvalid>(Flags); }
            void SetRegisteredFontsChanged(bool changed) { G_SetFlag<Flag2_RegisteredFontsChanged>(Flags2, changed); }

            void AdvanceFrame(bool nextFrame, float framePos);

        private:
            uint8_t unknown000[0x18];
            ASMovieRootBase* pASMovieRoot;
            uint8_t unknown020[0x2f48];
            InteractiveObject* pPlayListHead;
            InteractiveObject* pPlayListOptHead;
            uint8_t unknown2f78[0x8];
            unsigned long Flags;
            unsigned long Flags2;
        };

        // Advances every object on the movie's playlist by a frame (or part of one when nextFrame is false). When the
        // optimized playlist is out of date it is rebuilt on the way from the full playlist; otherwise only the
        // objects on the optimized playlist advance. The objects are held in an array first, as advancing one may
        // change the lists.
        void MovieImpl::AdvanceFrame(bool nextFrame, float framePos)
        {
            if (nextFrame)
                pASMovieRoot->OnNextFrame();

            if (IsOptAdvanceListInvalid())
            {
                SIMD::IS::PrefetchObj(pPlayListHead);
                pPlayListOptHead = 0;
                G_SetFlag<Flag_OptimizedAdvanceListInvalid>(Flags, false);

                // flip the marker: the objects that join the optimized playlist from now on carry the new one
                bool newMarker = !G_IsFlagSet<Flag2_OptAdvListMarker>(Flags2);
                G_SetFlag<Flag2_OptAdvListMarker>(Flags2, newMarker);

                Array<Ptr<InteractiveObject>, 2, ArrayDefaultPolicy> playList;
                for (InteractiveObject* object = pPlayListHead; object != 0; object = object->pPlayNext)
                {
                    playList.PushBack(object);
                }
                for (unsigned __int64 index = 0; index < playList.GetSize(); ++index)
                {
                    InteractiveObject* object = playList[index];
                    InteractiveObject* next = object->pPlayNext;
                    SIMD::IS::PrefetchObj(next);

                    if (!object->IsValidOptAdvListMember(this))
                    {
                        object->ClearOptAdvListFlag();
                        object->SetOptAdvListMarker(newMarker);
                        object->pPlayNextOpt = object->pPlayPrevOpt = 0;
                    }

                    if (object->CanAdvanceChar() && !object->IsExecutionAborted())
                    {
                        if (!object->IsValidOptAdvListMember(this) && object->CheckAdvanceStatus(false) == 1)
                            object->AddToOptimizedPlayList();
                        if (nextFrame || object->IsReqPartialAdvanceFlagSet())
                        {
                            object->AdvanceFrame(nextFrame, framePos);
                        }
                    }
                }
            }
            else
            {
                SIMD::IS::PrefetchObj(pPlayListOptHead);
                Array<Ptr<InteractiveObject>, 2, ArrayDefaultPolicy> playList;
                for (InteractiveObject* object = pPlayListOptHead; object != 0; object = object->pPlayNextOpt)
                {
                    playList.PushBack(object);
                }
                for (unsigned __int64 index = 0; index < playList.GetSize(); ++index)
                {
                    InteractiveObject* object = playList[index];

                    InteractiveObject* next = object->pPlayNextOpt;
                    SIMD::IS::PrefetchObj(next);

                    if (object->IsMarkedToRemoveFromOptimizedPlayList())
                    {
                        object->RemoveFromOptimizedPlayList();
                        continue;
                    }

                    if (object->CanAdvanceChar() && (nextFrame || object->IsReqPartialAdvanceFlagSet()) &&
                        !object->IsExecutionAborted())
                    {
                        object->AdvanceFrame(nextFrame, framePos);
                    }
                }
            }
            SetRegisteredFontsChanged(false);
        }
    }
}
}   // namespace f4m_1420fd480

// @f4 0x1420ff050
// Scaleform::GFx::MovieImpl::CreateDrawingContext   gfx_playerimpl.cpp:5440
namespace f4m_1420ff060 {
namespace Scaleform {

class RefCountVImpl {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(T* p = 0) : pObject(p) {}
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    operator T*() const { return pObject; }
};

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void* Alloc(unsigned __int64 size, const void* info = 0); // +0x50
};

namespace Render {
namespace ContextImpl {
class Context {};
}
}

namespace GFx {

class ImageCreator : public RefCountVImpl {};

class StateBag {
public:
    virtual ~StateBag();
    virtual void v08();
    virtual void v10();
    virtual RefCountVImpl* GetStateAddRef(int state) const; // +0x18

    Ptr<ImageCreator> GetImageCreator() const {
        return Ptr<ImageCreator>(static_cast<ImageCreator*>(GetStateAddRef(14)));
    }
};

class DrawingContext {
public:
    char pad00[0x10];
    DrawingContext* pPrev; // +0x10
    DrawingContext* pNext; // +0x18
    char pad20[0xb0]; // total 0xd0

    static void* operator new(unsigned __int64 sz, MemoryHeap* heap) {
        return heap->Alloc(sz, 0);
    }
    static void operator delete(void*, MemoryHeap*) {}

protected:
    DrawingContext(Render::ContextImpl::Context& context, ImageCreator* imgCreator);

    friend struct MovieImpl_1420ff060;
};

struct ListNode {
    DrawingContext* pPrev; // +0x00 (at +0x2fb0)
    DrawingContext* pNext; // +0x08
};

struct MovieImpl_1420ff060 {
    char pad00[0x10];
    StateBag Bag; // +0x10
    char pad18[0x28];
    MemoryHeap* pHeap; // +0x40
    char pad48[0x2f58];
    char ListRoot[0x10]; // +0x2fa0
    DrawingContext* pTail; // +0x2fb0
    char pad2fb8[0x28];
    Render::ContextImpl::Context RenderContext; // +0x2fe0

    DrawingContext* CreateDrawingContext_1420ff060();
};

DrawingContext* MovieImpl_1420ff060::CreateDrawingContext_1420ff060() {
    DrawingContext* p = new (pHeap) DrawingContext(RenderContext, Bag.GetImageCreator());
    p->pPrev = pTail;
    p->pNext = reinterpret_cast<DrawingContext*>(ListRoot);
    pTail->pNext = p;
    pTail = p;
    return p;
}

}
}
}   // namespace f4m_1420ff060

// @f4 0x1420ffd80
// Scaleform::GFx::MovieImpl::FinalizeProcessFocusKey   gfx_playerimpl.cpp:4312
namespace f4m_1420ffd90 {
namespace Scaleform
{
    // src: PC_PDB_2019 0x14210ecb0
    class RefCountNTSImpl
    {
    public:
        void AddRef() const { ++RefCount; }
        void Release() const;

    protected:
        const void* pVTable;

    private:
        mutable int32_t RefCount;
    };

    // src: PC_PDB_2019 0x142073990
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p) : pObject(p)
        {
            if (pObject)
                pObject->AddRef();
        }
        Ptr(const Ptr<T>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PC_PDB_2019 0x142073990
    template <class T>
    class WeakPtr
    {
    public:
        operator Ptr<T>() const;

        void* pProxy;
        void* pObject;
    };

    namespace Render
    {
        // src: PC_PDB_2019 ProcessFocusKeyInfo::Prev_aRect
        template <class T>
        class Rect
        {
        public:
            void SetRect(T l, T t, T r, T b)
            {
                x1 = l;
                y1 = t;
                x2 = r;
                y2 = b;
            }
            const Rect<T>& operator=(const Rect<T>& r)
            {
                SetRect(r.x1, r.y1, r.x2, r.y2);
                return *this;
            }

            T x1;
            T y1;
            T x2;
            T y2;
        };
    }

    namespace GFx
    {
        // src: PC_PDB_2019 QueueSetFocusTo signature
        enum FocusMovedType
        {
            GFx_FocusMovedByKeyboard = 2
        };

        // src: PC_PDB_2019 DisplayObjectBase::GetType
        enum CharacterDefType
        {
            CharacterDefTextField = 4
        };

        class InteractiveObject;

        // src: reasoned name for the display object's virtual dispatch layout
        struct InteractiveObjectDispatch
        {
            std::aligned_storage<81 * sizeof(void*), __alignof(void*)>::type InheritedMethods;
            CharacterDefType (*GetType)(const InteractiveObject*);
        };

        // src: PC_PDB_2019 0x142073990
        class InteractiveObject : public RefCountNTSImpl
        {
        public:
            CharacterDefType GetType() const
            {
                return static_cast<const InteractiveObjectDispatch*>(pVTable)->GetType(this);
            }

        };

        // src: reasoned name for an owning reference to the previous focus
        class FocusReference : public Ptr<InteractiveObject>
        {
        public:
            explicit FocusReference(InteractiveObject* object) : Ptr<InteractiveObject>(object)
            {
                if (object)
                    object->Release();
            }

            ~FocusReference()
            {
                if (pObject)
                    pObject->Release();
            }
        };

        // src: reasoned names for the focus group's keyboard traversal state
        struct FocusGroupDescr
        {
            void* pHeap;
            InteractiveObject** TabableData;
            size_t TabableSize;
            size_t TabableCapacity;
            void* pModalClip;
            WeakPtr<InteractiveObject> LastFocused;
            unsigned long LastFocusedKeyCode;
            __declspec(align(16)) Render::Rect<float> LastFocusedRect;
            bool FocusRectShown;
            unsigned char TabableArrayStatus;

            enum { TabableArrayValid = 1 };
        };

        // src: PC_PDB_2019 0x1420ffd90
        struct ProcessFocusKeyInfo
        {
            FocusGroupDescr* pFocusGroup;
            Ptr<InteractiveObject> CurFocused;
            int CurFocusIdx;
            __declspec(align(16)) Render::Rect<float> Prev_aRect;
            unsigned long PrevKeyCode;
            unsigned long KeyCode;
            unsigned char KeyboardIndex;
            unsigned char KeysState;
            bool ManualFocus;
            bool InclFocusEnabled;
            bool Initialized;
        };

        // src: PC_PDB_2019 Movie base layout
        class Movie
        {
            std::aligned_storage<32, 8>::type BaseState;
        };

        // src: PC_PDB_2019 0x1420ffd90
        class MovieImpl : public Movie
        {
        public:
            bool QueueSetFocusTo(InteractiveObject* ch, InteractiveObject* pold,
                unsigned int controllerIdx, FocusMovedType fmt, ProcessFocusKeyInfo* pfocusInfo);
            void FinalizeProcessFocusKey(ProcessFocusKeyInfo* pfocusInfo);

        protected:
            // src: PC_PDB_2019 0x1420a6160
            FocusGroupDescr& GetFocusGroup(unsigned int controllerIndex)
            {
                return FocusGroups[FocusGroupIndexes[controllerIndex]];
            }

        private:
            // Members with opaque types retain the size and alignment of their recorded layout.
            void* pLoadQueueHead;
            unsigned long LastLoadQueueEntryCnt;
            void* AdvanceStats;
            void* pObjectInterface;
            void* pHeap;
            void* pMainMovieDef;
            InteractiveObject* pMainMovie;
            std::aligned_storage<24, 8>::type MovieLevels;
            std::aligned_storage<16, 8>::type RootMovieDefNodes;
            void* pStateBag;
            void* pRenderRoot;
            void* hDisplayRoot;
            void* pTopMostRoot;
            std::aligned_storage<52, 4>::type mViewport;
            float PixelScale;
            float ViewScaleX;
            float ViewScaleY;
            float ViewOffsetX;
            float ViewOffsetY;
            int ViewScaleMode;
            int ViewAlignment;
            Render::Rect<float> VisibleFrameRect;
            Render::Rect<float> SafeRect;
            std::aligned_storage<32, 8>::type ViewportMatrix;
            std::aligned_storage<240, 8>::type ScreenToWorld;
            void* pCachedLog;
            void* pUserEventHandler;
            void* pFSCommandHandler;
            void* pExtIntfHandler;
            void* pFontManagerStates;
            void* pXMLObjectManager;
            uint64_t TimeElapsed;
            float TimeRemainder;
            float FrameTime;
            unsigned int ForceFrameCatchUp;
            std::aligned_storage<8032, 8>::type InputEventsQueue;
            uint32_t BackgroundColor;
            std::aligned_storage<80, 8>::type mMouseState;
            unsigned int MouseCursorCount;
            unsigned int ControllerCount;
            void* UserData;
            std::aligned_storage<1672, 8>::type KeyboardStates;
            void* pRetValHolder;
            unsigned long InstanceNameCount;
            std::aligned_storage<48, 8>::type CurrentDragStates;
            void* StickyVariables;
            std::aligned_storage<24, 8>::type TopmostLevelCharacters;
            uint64_t StartTickMs;
            uint64_t PauseTickMs;
            std::aligned_storage<24, 8>::type IntervalTimers;
            int LastIntervalTimerId;
            void* FocusRectContainerNode;
            FocusGroupDescr FocusGroups[16];
            unsigned int FocusGroupsCnt;
            unsigned char FocusGroupIndexes[16];
            bool FocusRectChanged;
        };

        // src: PC_PDB_2019 0x1420ffd90
        void MovieImpl::FinalizeProcessFocusKey(ProcessFocusKeyInfo* pfocusInfo)
        {
            FocusGroupDescr& focusGroup = GetFocusGroup(pfocusInfo->KeyboardIndex);
            if (!pfocusInfo->Initialized || !(focusGroup.TabableArrayStatus & FocusGroupDescr::TabableArrayValid))
                return;

            const int idx = pfocusInfo->CurFocusIdx;
            if (idx < 0 || idx >= static_cast<int>(focusGroup.TabableSize))
                return;

            InteractiveObject* pnewFocus = focusGroup.TabableData[idx];

            // Q14: Copy the resolved weak reference into a scoped owner.
            Ptr<InteractiveObject> resolved = focusGroup.LastFocused.operator Ptr<InteractiveObject>();
            FocusReference plastFocused(resolved);

            if (plastFocused != pnewFocus)
            {
                focusGroup.LastFocusedKeyCode = pfocusInfo->PrevKeyCode;
                focusGroup.LastFocusedRect = pfocusInfo->Prev_aRect;
                QueueSetFocusTo(pnewFocus, 0, pfocusInfo->KeyboardIndex, GFx_FocusMovedByKeyboard, pfocusInfo);
            }
            if (pnewFocus && pnewFocus->GetType() == CharacterDefTextField)
            {
                if (focusGroup.FocusRectShown)
                    FocusRectChanged = true;
                focusGroup.FocusRectShown = false;
            }
            else
            {
                if (!focusGroup.FocusRectShown)
                    FocusRectChanged = true;
                focusGroup.FocusRectShown = true;
            }

        }
    }
}
}   // namespace f4m_1420ffd90

// @f4 0x142101280
// Scaleform::GFx::MovieImpl::GetMaxTouchPoints   gfx_playerimpl.cpp:5599
namespace f4m_142101290 {
void Scaleform_RefCountImpl_Release(void* object);

namespace Scaleform {
namespace GFx {

class MultitouchInterface {
public:
    virtual ~MultitouchInterface() = 0;
    virtual unsigned int GetMaxTouchPoints() const = 0;
};

class MovieBase {
    unsigned __int64 movieBaseData;
public:
    virtual ~MovieBase() = 0;
};

class MovieDefInterface {
public:
    virtual ~MovieDefInterface() = 0;
    virtual void* ReservedSlot1() = 0;
    virtual void* ReservedSlot2() = 0;
    virtual MultitouchInterface* GetMultitouch(unsigned int index) const = 0;
};

class AutoPtr {
public:
    MultitouchInterface* ptr;
    AutoPtr(MultitouchInterface* p) : ptr(p) {}
    ~AutoPtr() { if (ptr) Scaleform_RefCountImpl_Release(ptr); }
};

class MovieImpl : public MovieBase, public MovieDefInterface {
public:
    unsigned int GetMaxTouchPoints() const;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142101290
unsigned int Scaleform::GFx::MovieImpl::GetMaxTouchPoints() const
{
    unsigned int points = 0;
    AutoPtr multi(GetMultitouch(7));
    if (multi.ptr)
        points = multi.ptr->GetMaxTouchPoints();
    return points;
}
}   // namespace f4m_142101290

// @f4 0x142102100
// Scaleform::GFx::MovieImpl::HandleEvent   gfx_playerimpl.cpp:2798
namespace f4m_142102110 {
// src: PC_PDB_2019 0x142102110 (function name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the key modifier bits)
    class KeyModifiers
    {
    public:
        enum
        {
            Key_CapsToggled = 0x08,
            Key_NumToggled = 0x10,
            Key_ScrollToggled = 0x20,
            Key_ExtendedKey = 0x40,
            Initialized_Bit = 0x80,
            Initialized_Mask = 0xFF
        };

        KeyModifiers() : States(0) {}
        KeyModifiers(unsigned char st) : States((unsigned char)(st | Initialized_Bit)) {}

        bool IsCapsToggled() const { return (States & Key_CapsToggled) != 0; }
        bool IsNumToggled() const { return (States & Key_NumToggled) != 0; }
        bool IsScrollToggled() const { return (States & Key_ScrollToggled) != 0; }
        bool IsExtendedKey() const { return (States & Key_ExtendedKey) != 0; }
        bool IsInitialized() const { return (States & Initialized_Mask) != 0; }

        unsigned char States;
    };

    // src: PDB 1.10.155 (struct, the key codes the handler names)
    struct Key
    {
        enum Code
        {
            Shift = 16,
            Control = 17,
            Alt = 18,
            CapsLock = 20,
            NumLock = 144,
            ScrollLock = 145,
            LeftShift = 160,
            RightShift = 161,
            LeftControl = 162,
            RightControl = 163,
            LeftAlt = 164,
            RightAlt = 165
        };
    };

    class String;

    // src: PDB 1.10.155 (class, the base of the reference counted states)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        unsigned char unknown008[0x10];
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, the 2D point)
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x2, T y2) { SetPoint(x2, y2); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }

            T x;
            T y;
        };

        // src: PDB 1.10.155 (class template, the 2x4 matrix: copy, SetInverse, Invert, Transform, TransformByInverse)
        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() {}

            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            void SetInverse(const Matrix2x4& m)
            {
                T det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
                if (det == 0.0f)
                {
                    SetIdentity();
                    M[0][3] = -m.M[0][3];
                    M[1][3] = -m.M[1][3];
                }
                else
                {
                    T invDet = 1.0f / det;
                    M[0][0] = m.M[1][1] * invDet;
                    M[1][1] = m.M[0][0] * invDet;
                    M[0][1] = -m.M[0][1] * invDet;
                    M[1][0] = -m.M[1][0] * invDet;

                    M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
                    M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
                }
            }

            Matrix2x4& Invert()
            {
                SetInverse(Matrix2x4<T>(*this));
                return *this;
            }

            void Transform(Point<T>* result, const Point<T>& p) const
            {
                result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
                result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
            }

            void TransformByInverse(Point<T>* result, const Point<T>& p) const;

            T M[2][4];
        };

        template <class T>
        void Matrix2x4<T>::TransformByInverse(Point<T>* result, const Point<T>& p) const
        {
            Matrix2x4<T>(*this).Invert().Transform(result, p);
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (flag test and set helpers of the library)
        template <unsigned flagBit, class T>
        inline bool G_IsFlagSet(T flags)
        {
            return (flags & flagBit) != 0;
        }

        template <unsigned flagBit, class T>
        inline void G_SetFlag(T& flags, bool state)
        {
            if (state)
                flags |= flagBit;
            else
                flags &= ~flagBit;
        }

        // src: PDB 1.10.155 (class, the event base: Type and Modifiers)
        class Event
        {
        public:
            enum EventType
            {
                Unknown = 0,
                MouseMove = 1,
                MouseDown = 2,
                MouseUp = 3,
                MouseWheel = 4,
                KeyDown = 5,
                KeyUp = 6,
                SetFocus = 8,
                KillFocus = 9,
                GamePadAnalog = 18,
                Accelerometer = 26,
                Geolocation = 27,
                Status = 28,
                Char = 29,
                IME = 30
            };

            EventType Type;
            KeyModifiers Modifiers;
        };

        // src: PDB 1.10.155 (class, the mouse event)
        class MouseEvent : public Event
        {
        public:
            float x;
            float y;
            float ScrollDelta;
            unsigned int Button;
            unsigned int MouseIndex;
        };

        // src: PDB 1.10.155 (class, the keyboard event)
        class KeyEvent : public Event
        {
        public:
            Key::Code KeyCode;
            unsigned char AsciiCode;
            unsigned int WcharCode;
            unsigned char KeyboardIndex;
        };

        // src: PDB 1.10.155 (class, the character event)
        class CharEvent : public Event
        {
        public:
            unsigned long WcharCode;
            unsigned char KeyboardIndex;
        };

        // src: PDB 1.10.155 (class, the set-focus event with the keys states)
        class SetFocusEvent : public Event
        {
        public:
            KeyModifiers KeysStates[1];
        };

        // src: PDB 1.10.155 (class, the analog gamepad event)
        class GamePadAnalogEvent : public Event
        {
        public:
            unsigned long Code;
            unsigned char ControllerIndex;
            float AnalogX;
            float AnalogY;
        };

        // src: PDB 1.10.155 (class, the accelerometer event)
        class AccelerometerEvent : public Event
        {
        public:
            int idAcc;
            double timestamp;
            double accelerationX;
            double accelerationY;
            double accelerationZ;
        };

        // src: PDB 1.10.155 (class, the geolocation event)
        class GeolocationEvent : public Event
        {
        public:
            int idGeo;
            double latitude;
            double longitude;
            double altitude;
            double hAccuracy;
            double vAccuracy;
            double speed;
            double heading;
            double timestamp;
        };

        // src: PDB 1.10.155 (class, the status event)
        class StatusEvent : public Event
        {
        public:
            String* code;
            String* level;
            String* extensionId;
            String* contextId;
        };

        // src: PDB 1.10.155 (class, the IME event)
        class IMEEvent : public Event
        {
        public:
            int IMEEvtType;
        };

        class Movie;

        // src: PDB 1.10.155 (class, the IME manager: HandleIMEEvent and SetActiveMovie)
        class IMEManagerBase : public RefCountVImpl
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual unsigned int HandleIMEEvent(Movie* pmovie, const IMEEvent& imeEvent);
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void SetActiveMovie(Movie* pmovie);
        };

        // src: PDB 1.10.155 (class template, the smart pointer)
        template <class ObjT>
        class Ptr
        {
        public:
            Ptr() : pObject(0) {}
            Ptr(ObjT& robj) : pObject(&robj) {}
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }

            ObjT* GetPtr() const { return pObject; }
            operator ObjT*() const { return pObject; }
            ObjT* operator->() const { return pObject; }

            ObjT* pObject;
        };

        // src: PDB 1.10.155 (class, the state base: the type code at 0x10)
        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };

            StateType SType;
        };

        // src: PDB 1.10.155 (class, the state bag interface: GetStateAddRef is its fourth virtual; GetIMEManager)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual void unknown008();
            virtual void unknown010();
            virtual State* GetStateAddRef(State::StateType state) const;

            inline Ptr<IMEManagerBase> GetIMEManager() const
            {
                return *(IMEManagerBase*)GetStateAddRef(State::State_IMEManager);
            }
        };

        // src: PDB 1.10.155 (class, the keyboard state of one keyboard: size 0x688)
        class KeyboardState
        {
        public:
            void SetKeyToggled(int keyCode, bool state);
            void SetKeyDown(int code, unsigned char ascii, KeyModifiers mods = 0, bool putInQueue = true);
            void SetKeyUp(int code, unsigned char ascii, KeyModifiers mods = 0, bool putInQueue = true);
            void ResetState();

            unsigned char unknown000[0x688];
        };

        // src: PDB 1.10.155 (class, the mouse state of one mouse: size 0x50)
        class MouseState
        {
        public:
            void ResetState();

            unsigned char unknown000[0x50];
        };

        // src: PDB 1.10.155 (class, the input events queue: size 0x1f60)
        class InputEventsQueue
        {
        public:
            enum
            {
                MouseButton_Released = 0x80
            };

            void AddMouseMove(unsigned mouseIndex, const Render::Point<float>& pos);
            void AddMouseButtonEvent(unsigned mouseIndex, const Render::Point<float>& pos, unsigned buttonsSt, unsigned flags);
            void AddMouseWheel(unsigned mouseIndex, const Render::Point<float>& pos, int delta);
            void AddKeyEvent(unsigned long code, unsigned char ascii, unsigned long wcharCode, bool isKeyDown,
                             KeyModifiers specialKeysState = 0, unsigned char keyboardIndex = 0);
            void AddGamePadAnalogEvent(unsigned long code, float analogx, float analogy, unsigned controllerIdx);
            void AddAccelerometerEvent(int idAcc, double timestamp, double accelerationX, double accelerationY, double accelerationZ);
            void AddGeolocationEvent(int idGeo, double latitude, double longitude, double altitude, double hAccuracy,
                                     double vAccuracy, double speed, double heading, double timestamp);
            void AddStatusEvent(String* code, String* level, String* extensionId, String* contextId);

            void AddMousePress(unsigned mouseIndex, const Render::Point<float>& pos, unsigned buttonsSt)
            {
                AddMouseButtonEvent(mouseIndex, pos, buttonsSt, 0);
            }

            void AddMouseRelease(unsigned mouseIndex, const Render::Point<float>& pos, unsigned buttonsSt)
            {
                AddMouseButtonEvent(mouseIndex, pos, buttonsSt, MouseButton_Released);
            }

            void AddKeyDown(unsigned long code, unsigned char ascii, KeyModifiers specialKeysState = 0,
                            unsigned char keyboardIndex = 0)
            {
                AddKeyEvent(code, ascii, 0, true, specialKeysState, keyboardIndex);
            }

            void AddKeyUp(unsigned long code, unsigned char ascii, KeyModifiers specialKeysState = 0,
                          unsigned char keyboardIndex = 0)
            {
                AddKeyEvent(code, ascii, 0, false, specialKeysState, keyboardIndex);
            }

            void AddCharTyped(unsigned long wcharCode, unsigned char keyboardIndex = 0)
            {
                AddKeyEvent(0, 0, wcharCode, true, 0, keyboardIndex);
            }

            unsigned char unknown000[0x1f60];
        };

        // src: PDB 1.10.155 (class, the script root: OnMovieFocus is its 28th virtual)
        class ASMovieRootBase
        {
        public:
            virtual void unknown000();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void OnMovieFocus(bool set);
        };

        // src: PDB 1.10.155 (class, the movie interface: the reference count slots, 41 virtuals before IsMovieFocused)
        class MovieBase
        {
        public:
            virtual void unknown000();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();

            unsigned char padRefCount[8];
        };

        // src: PDB 1.10.155 (class, the movie: the state bag base at 0x10 and the script root at 0x18)
        class Movie : public MovieBase, public StateBag
        {
        public:
            ASMovieRootBase* pASMovieRoot;
        };

        // src: PDB 1.10.155 (class, members ViewportMatrix, InputEventsQueue, mMouseState, MouseCursorCount, KeyboardStates, Flags)
        class MovieImpl : public Movie
        {
        public:
            enum
            {
                Flag_MovieIsFocused = 0x40000
            };

            enum
            {
                HE_NotHandled = 0,
                HE_Handled = 1,
                HE_Completed = 3
            };

            enum
            {
                GFX_MAX_KEYBOARD_SUPPORTED = 1
            };

            virtual bool IsMovieFocused() const;
            virtual unsigned HandleEvent(const Event& event);
            void OnMovieFocus(bool set);

            KeyboardState* GetKeyboardState(unsigned keyboardIndex)
            {
                if (keyboardIndex < GFX_MAX_KEYBOARD_SUPPORTED)
                    return &KeyboardStates[keyboardIndex];
                return 0;
            }

            // src: PDB 1.10.155 (the mouse reset of the library, called by OnMovieFocus)
            void ResetMouseState()
            {
                for (unsigned i = 0; i < sizeof(mMouseState) / sizeof(mMouseState[0]); ++i)
                {
                    mMouseState[i].ResetState();
                }
            }

            // src: PDB 1.10.155 (the keyboard reset of the library, called by OnMovieFocus)
            void ResetKeyboardState()
            {
                for (unsigned i = 0; i < sizeof(KeyboardStates) / sizeof(KeyboardStates[0]); ++i)
                {
                    KeyboardStates[i].ResetState();
                }
            }

            unsigned char unknown020[0x110 - 0x20];
            Render::Matrix2x4<float> ViewportMatrix;
            unsigned char unknown130[0x268 - 0x130];
            InputEventsQueue InputEventsQueue;
            unsigned char unknown21c8[0x21d0 - 0x21c8];
            MouseState mMouseState[1];
            unsigned int MouseCursorCount;
            unsigned char unknown2224[0x2230 - 0x2224];
            KeyboardState KeyboardStates[1];
            unsigned char unknown28b8[0x2f80 - 0x28b8];
            unsigned long Flags;
        };

        // src: PC_PDB_2019 0x142104720 (function name)
        inline void MovieImpl::OnMovieFocus(bool set)
        {
            if (!set)
            {
                ResetKeyboardState();
                ResetMouseState();
            }
            G_SetFlag<Flag_MovieIsFocused>(Flags, set);
            Ptr<IMEManagerBase> pIMEManager = GetIMEManager();
            if (pIMEManager)
            {
                pIMEManager->SetActiveMovie(set ? this : 0);
            }
            pASMovieRoot->OnMovieFocus(set);
        }

        unsigned MovieImpl::HandleEvent(const Event& event)
        {
            if (!IsMovieFocused() && event.Type != Event::SetFocus)
                return HE_NotHandled;

            if (event.Type == Event::SetFocus)
            {
                const SetFocusEvent* pfocusEvent = static_cast<const SetFocusEvent*>(&event);

                for (unsigned i = 0; i < GFX_MAX_KEYBOARD_SUPPORTED; ++i)
                {
                    if (pfocusEvent->KeysStates[i].IsInitialized())
                    {
                        KeyboardState* keyboardState = GetKeyboardState(i);
                        keyboardState->SetKeyToggled(Key::NumLock, pfocusEvent->KeysStates[i].IsNumToggled());
                        keyboardState->SetKeyToggled(Key::CapsLock, pfocusEvent->KeysStates[i].IsCapsToggled());
                        keyboardState->SetKeyToggled(Key::ScrollLock, pfocusEvent->KeysStates[i].IsScrollToggled());
                    }
                }
                OnMovieFocus(true);
                return HE_Handled;
            }
            else if (event.Type == Event::KeyDown || event.Type == Event::KeyUp)
            {
                const KeyEvent* pkeyEvent = static_cast<const KeyEvent*>(&event);
                KeyboardState* keyboardState = GetKeyboardState(pkeyEvent->KeyboardIndex);
                if (keyboardState && pkeyEvent->Modifiers.IsInitialized())
                {
                    keyboardState->SetKeyToggled(Key::NumLock, pkeyEvent->Modifiers.IsNumToggled());
                    keyboardState->SetKeyToggled(Key::CapsLock, pkeyEvent->Modifiers.IsCapsToggled());
                    keyboardState->SetKeyToggled(Key::ScrollLock, pkeyEvent->Modifiers.IsScrollToggled());
                }
            }

            switch (event.Type)
            {
            case Event::MouseMove:
            {
                const MouseEvent* pmouseEvent = static_cast<const MouseEvent*>(&event);
                if (pmouseEvent->MouseIndex < MouseCursorCount)
                {
                    Render::Point<float> pt;
                    ViewportMatrix.TransformByInverse(&pt, Render::Point<float>(pmouseEvent->x, pmouseEvent->y));
                    InputEventsQueue.AddMouseMove(pmouseEvent->MouseIndex, pt);
                    return HE_Completed;
                }
                break;
            }

            case Event::MouseUp:
            {
                const MouseEvent* pmouseEvent = static_cast<const MouseEvent*>(&event);
                if (pmouseEvent->MouseIndex < MouseCursorCount)
                {
                    Render::Point<float> pt;
                    ViewportMatrix.TransformByInverse(&pt, Render::Point<float>(pmouseEvent->x, pmouseEvent->y));
                    InputEventsQueue.AddMouseRelease(pmouseEvent->MouseIndex, pt, (1 << pmouseEvent->Button));
                    return HE_Completed;
                }
                break;
            }

            case Event::MouseDown:
            {
                const MouseEvent* pmouseEvent = static_cast<const MouseEvent*>(&event);
                if (pmouseEvent->MouseIndex < MouseCursorCount)
                {
                    Render::Point<float> pt;
                    ViewportMatrix.TransformByInverse(&pt, Render::Point<float>(pmouseEvent->x, pmouseEvent->y));
                    InputEventsQueue.AddMousePress(pmouseEvent->MouseIndex, pt, (1 << pmouseEvent->Button));
                    return HE_Completed;
                }
                break;
            }

            case Event::MouseWheel:
            {
                const MouseEvent* pmouseEvent = static_cast<const MouseEvent*>(&event);
                if (pmouseEvent->MouseIndex < MouseCursorCount)
                {
                    Render::Point<float> pt;
                    ViewportMatrix.TransformByInverse(&pt, Render::Point<float>(pmouseEvent->x, pmouseEvent->y));
                    InputEventsQueue.AddMouseWheel(pmouseEvent->MouseIndex, pt, (int)pmouseEvent->ScrollDelta);
                    return HE_Completed;
                }
                break;
            }

            case Event::KeyDown:
            {
                const KeyEvent* pkeyEvent = static_cast<const KeyEvent*>(&event);
                KeyboardState* keyboardState = GetKeyboardState(pkeyEvent->KeyboardIndex);
                if (keyboardState)
                {
                    keyboardState->SetKeyDown(pkeyEvent->KeyCode, pkeyEvent->AsciiCode, pkeyEvent->Modifiers);
                    switch (pkeyEvent->KeyCode)
                    {
                    case Key::Shift:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyDown(Key::LeftShift, 0, 0, false);
                        else
                            keyboardState->SetKeyDown(Key::RightShift, 0, 0, false);
                        break;
                    case Key::Control:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyDown(Key::LeftControl, 0, 0, false);
                        else
                            keyboardState->SetKeyDown(Key::RightControl, 0, 0, false);
                        break;
                    case Key::Alt:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyDown(Key::LeftAlt, 0, 0, false);
                        else
                            keyboardState->SetKeyDown(Key::RightAlt, 0, 0, false);
                        break;
                    default:;
                    }
                }
                InputEventsQueue.AddKeyDown(pkeyEvent->KeyCode, pkeyEvent->AsciiCode, pkeyEvent->Modifiers,
                                            pkeyEvent->KeyboardIndex);
                if (pkeyEvent->WcharCode == 13 || (pkeyEvent->WcharCode >= 32 && pkeyEvent->WcharCode != 127))
                {
                    InputEventsQueue.AddCharTyped(pkeyEvent->WcharCode, pkeyEvent->KeyboardIndex);
                }
                return HE_Completed;
            }

            case Event::KeyUp:
            {
                const KeyEvent* pkeyEvent = static_cast<const KeyEvent*>(&event);
                KeyboardState* keyboardState = GetKeyboardState(pkeyEvent->KeyboardIndex);
                if (keyboardState)
                {
                    keyboardState->SetKeyUp(pkeyEvent->KeyCode, pkeyEvent->AsciiCode, pkeyEvent->Modifiers);
                    switch (pkeyEvent->KeyCode)
                    {
                    case Key::Shift:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyUp(Key::LeftShift, 0, 0, false);
                        else
                            keyboardState->SetKeyUp(Key::RightShift, 0, 0, false);
                        break;
                    case Key::Control:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyUp(Key::LeftControl, 0, 0, false);
                        else
                            keyboardState->SetKeyUp(Key::RightControl, 0, 0, false);
                        break;
                    case Key::Alt:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyUp(Key::LeftAlt, 0, 0, false);
                        else
                            keyboardState->SetKeyUp(Key::RightAlt, 0, 0, false);
                        break;
                    default:;
                    }
                }
                InputEventsQueue.AddKeyUp(pkeyEvent->KeyCode, pkeyEvent->AsciiCode, pkeyEvent->Modifiers,
                                          pkeyEvent->KeyboardIndex);
                return HE_Completed;
            }

            case Event::Char:
            {
                const CharEvent* pcharEvent = static_cast<const CharEvent*>(&event);
                InputEventsQueue.AddCharTyped(pcharEvent->WcharCode, pcharEvent->KeyboardIndex);
                return HE_Completed;
            }

            case Event::IME:
            {
                const IMEEvent* pimeEvent = static_cast<const IMEEvent*>(&event);
                Ptr<IMEManagerBase> pIMEManager = GetIMEManager();
                if (pIMEManager)
                {
                    return pIMEManager->HandleIMEEvent(this, *pimeEvent);
                }
            }
            break;

            case Event::KillFocus:
                OnMovieFocus(false);
                break;

            case Event::GamePadAnalog:
            {
                const GamePadAnalogEvent* pgamepadAnalogEvent = static_cast<const GamePadAnalogEvent*>(&event);
                InputEventsQueue.AddGamePadAnalogEvent(pgamepadAnalogEvent->Code, pgamepadAnalogEvent->AnalogX,
                                                       pgamepadAnalogEvent->AnalogY, pgamepadAnalogEvent->ControllerIndex);
                return HE_Completed;
            }

            case Event::Accelerometer:
            {
                const AccelerometerEvent* paccelerometerEvent = static_cast<const AccelerometerEvent*>(&event);
                InputEventsQueue.AddAccelerometerEvent(paccelerometerEvent->idAcc, paccelerometerEvent->timestamp,
                                                       paccelerometerEvent->accelerationX,
                                                       paccelerometerEvent->accelerationY,
                                                       paccelerometerEvent->accelerationZ);
                return HE_Completed;
            }

            case Event::Geolocation:
            {
                const GeolocationEvent* pgeolocationEvent = static_cast<const GeolocationEvent*>(&event);
                InputEventsQueue.AddGeolocationEvent(pgeolocationEvent->idGeo, pgeolocationEvent->latitude,
                                                     pgeolocationEvent->longitude, pgeolocationEvent->altitude,
                                                     pgeolocationEvent->hAccuracy, pgeolocationEvent->vAccuracy,
                                                     pgeolocationEvent->speed, pgeolocationEvent->heading,
                                                     pgeolocationEvent->timestamp);
                return HE_Completed;
            }

            case Event::Status:
            {
                const StatusEvent* pstatusEvent = static_cast<const StatusEvent*>(&event);
                InputEventsQueue.AddStatusEvent(pstatusEvent->code, pstatusEvent->level, pstatusEvent->extensionId,
                                                pstatusEvent->contextId);
                return HE_Completed;
            }

            default:
                break;
            }
            return HE_NotHandled;
        }
    }
}
}   // namespace f4m_142102110

// @f4 0x1421036f0
// Scaleform::GFx::MovieImpl::IsGeolocationMuted   gfx_playerimpl.cpp:5688
namespace f4m_142103700 {
class Value_142103700
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02();
    virtual bool GetBool();
};

class Source_142103700
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02();
    virtual Value_142103700* Get(uint32_t id);
};

struct Holder_142103700
{
    char pad00[0x10];
    Source_142103700 source;        // 0x10

    bool GFx_MovieImpl_IsGeolocationMuted();
};

void Scaleform_RefCountImpl_Release(Value_142103700* value);

struct Ref_142103700
{
    Value_142103700* ptr;
    explicit Ref_142103700(Value_142103700* p) throw() : ptr(p) {}
    ~Ref_142103700() throw() { if (ptr) Scaleform_RefCountImpl_Release(ptr); }
    Value_142103700* operator->() const { return ptr; }
    operator Value_142103700*() const { return ptr; }
};

bool Holder_142103700::GFx_MovieImpl_IsGeolocationMuted()
{
    Ref_142103700 value(source.Get(0xb));
    if (value)
        return value->GetBool();
    return false;
}
}   // namespace f4m_142103700

// @f4 0x142104710
// Scaleform::GFx::MovieImpl::OnMovieFocus   gfx_playerimpl.cpp:3806
namespace f4m_142104720 {
namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        volatile int RefCount;
    };

    namespace GFx
    {
        class MovieImpl;

        // Owning pointer to a reference-counted object.
        template <class T>
        class Ptr
        {
        public:
            Ptr(T* apObject) : pObject(apObject) {}
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }
            T* operator->() const { return pObject; }
            operator T*() const { return pObject; }

            T* pObject;
        };

        class KeyboardState
        {
        public:
            void ResetState();

            uint8_t aData[0x10];
        };

        class MouseState
        {
        public:
            void ResetState();

            uint8_t aData[0x50];
        };

        // A movie state object that is told when the movie gains or loses focus.
        class FocusHandlerState : public RefCountVImpl
        {
        public:
            virtual void Reserved01();
            virtual void Reserved02();
            virtual void Reserved03();
            virtual void Reserved04();
            virtual void Reserved05();
            virtual void Reserved06();
            virtual void Reserved07();
            virtual void Reserved08();
            virtual void Reserved09();
            virtual void Reserved10();
            virtual void Reserved11();
            virtual void Reserved12();
            virtual void Reserved13();
            virtual void Reserved14();
            virtual void Reserved15();
            virtual void Reserved16();
            virtual void Reserved17();
            virtual void Reserved18();
            virtual void Reserved19();
            virtual void Reserved20();
            virtual void Reserved21();
            virtual void Reserved22();
            virtual void Reserved23();
            virtual void Reserved24();
            virtual void Reserved25();
            virtual void Reserved26();
            virtual void Reserved27();
            virtual void Reserved28();
            virtual void SetFocusMovie(MovieImpl* apMovie);
        };

        // Hands out the movie's state objects by type.
        class StateBag
        {
        public:
            virtual void Reserved00();
            virtual void Reserved01();
            virtual void Reserved02();
            virtual FocusHandlerState* GetStateAddRef(int aeStateType);
        };

        // The object that is told about the focus change.
        class FocusOwner
        {
        public:
            virtual void Reserved00();
            virtual void Reserved01();
            virtual void Reserved02();
            virtual void Reserved03();
            virtual void Reserved04();
            virtual void Reserved05();
            virtual void Reserved06();
            virtual void Reserved07();
            virtual void Reserved08();
            virtual void Reserved09();
            virtual void Reserved10();
            virtual void Reserved11();
            virtual void Reserved12();
            virtual void Reserved13();
            virtual void Reserved14();
            virtual void Reserved15();
            virtual void Reserved16();
            virtual void Reserved17();
            virtual void Reserved18();
            virtual void Reserved19();
            virtual void Reserved20();
            virtual void Reserved21();
            virtual void Reserved22();
            virtual void Reserved23();
            virtual void Reserved24();
            virtual void Reserved25();
            virtual void Reserved26();
            virtual void OnMovieFocus(bool abSet);
        };

        // A word of movie flags that can be set or cleared by mask.
        struct MovieFlags
        {
            uint32_t uiValue;

            void SetFlag(uint32_t auiMask, bool abSet)
            {
                if (abSet)
                    uiValue |= auiMask;
                else
                    uiValue &= ~auiMask;
            }
        };

        class MovieRefBase
        {
        public:
            virtual ~MovieRefBase();

            int iRefCount;
        };

        class MovieImpl : public MovieRefBase, public StateBag
        {
        public:
            void OnMovieFocus(bool set);

            FocusOwner* pFocusOwner;
            uint8_t aPad20[0x21B0];
            MouseState kMouseState;
            uint8_t aPad2220[0x10];
            KeyboardState kKeyboardState;
            uint8_t aPad2240[0xD40];
            MovieFlags kFlags;
        };

        // src: PC_PDB_2019 0x142104720
        void MovieImpl::OnMovieFocus(bool set)
        {
            if (!set)
            {
                kKeyboardState.ResetState();
                kMouseState.ResetState();
            }

            kFlags.SetFlag(0x40000, set);

            Ptr<FocusHandlerState> pHandler = GetStateAddRef(0x1B);
            if (pHandler)
                pHandler->SetFocusMovie(set ? this : 0);

            pFocusOwner->OnMovieFocus(set);

        }
    }
}
}   // namespace f4m_142104720

// @f4 0x142105f10
// Scaleform::GFx::MovieImpl::ProcessKeyboard   gfx_playerimpl.cpp:2040
namespace f4m_142105f20 {
// src: PC_PDB_2019 0x142105f20 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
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

    // src: PDB 1.10.155 (class)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        int RefCount;
    };

    // src: PDB 1.10.155 (members, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (members, IsAlive, Release)
    class WeakPtrProxy
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        void Release()
        {
            if (--RefCount == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }

        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    template <class T> class Ptr;
    template <class T> class WeakPtr;

    template <>
    class Ptr<WeakPtrProxy>
    {
    public:
        operator WeakPtrProxy*() const { return pObject; }
        WeakPtrProxy* operator->() const { return pObject; }
        void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        WeakPtrProxy* pObject;
    };

    // src: PDB 1.10.155 (member, constructors)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}
        KeyModifiers(unsigned char states) : States(states | 0x80) {}

        unsigned char States;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        struct ProcessFocusKeyInfo;

        // src: PDB 1.10.155 (header helpers G_Get3WayFlag, G_Is3WayFlagTrue)
        template <unsigned long Position> int G_Get3WayFlag(unsigned long value);
        template <unsigned long Position> bool G_Is3WayFlagTrue(unsigned long value);

        template <>
        inline int G_Get3WayFlag<30>(unsigned long value)
        {
            unsigned long state = (value >> 30) & 3;
            return state == 3 ? -1 : int(state);
        }

        template <>
        inline bool G_Is3WayFlagTrue<30>(unsigned long value)
        {
            return G_Get3WayFlag<30>(value) == 1;
        }

        // src: PDB 1.10.155 (enum values)
        class Event
        {
        public:
            enum EventType
            {
                KeyDown = 5,
                KeyUp = 6
            };
        };

        // src: PDB 1.10.155 (members, IdCode, constructor, ConvertKeyCodeToAscii)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_KeyDown = 0x40,
                Event_KeyUp = 0x80
            };

            EventId(unsigned long id, unsigned long keyCode, unsigned char asciiCode, unsigned long wideCode,
                    unsigned char keyboard)
                : Id(id), WcharCode(wideCode), KeyCode(keyCode), AsciiCode(asciiCode), RollOverCnt(0),
                  KeyboardIndex(keyboard), MouseWheelDelta(0)
            {
            }

            unsigned char ConvertKeyCodeToAscii() const;

            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            unsigned char AsciiCode;
            uint8_t unknown00d[0x3];
            unsigned char RollOverCnt;
            char KeyboardIndex;
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (members, GetKeyEntry)
        class InputEventsQueueEntry
        {
        public:
            struct KeyEntry
            {
                unsigned long WcharCode;
                unsigned long Code;
                unsigned char AsciiCode;
                unsigned char KeysState;
                unsigned char KeyboardIndex;
                bool KeyIsDown;
            };

            union Entry
            {
                KeyEntry keyEntry;
                uint8_t unknown000[0x48];
            };

            const KeyEntry& GetKeyEntry() const { return u.keyEntry; }

            uint8_t unknown000[0x8];
            Entry u;
        };

        // src: PDB 1.10.155 (base, slots)
        class InteractiveObject : public RefCountWeakSupportImpl
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual void unknown300();
            virtual bool OnCharEvent(unsigned long wideCode, unsigned int keyboard);
            virtual void unknown310();
            virtual void unknown318();
            virtual void unknown320();
            virtual void PropagateKeyEvent(const EventId& id, int* keyMask);
        };
    }

    template <>
    class Ptr<GFx::InteractiveObject>
    {
    public:
        Ptr(GFx::InteractiveObject* p)
        {
            if (p)
            {
                p->AddRef();
            }
            pObject = p;
        }
        Ptr(const Ptr& other) : pObject(other.pObject)
        {
            if (pObject)
            {
                pObject->AddRef();
            }
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        operator GFx::InteractiveObject*() const { return pObject; }
        GFx::InteractiveObject* operator->() const { return pObject; }

        GFx::InteractiveObject* pObject;
    };

    // src: PDB 1.10.155 (member, conversion to Ptr, GetObjectThroughProxy)
    template <>
    class WeakPtr<GFx::InteractiveObject>
    {
    public:
        operator Ptr<GFx::InteractiveObject>() const { return Ptr<GFx::InteractiveObject>(GetObjectThroughProxy()); }

    private:
        GFx::InteractiveObject* GetObjectThroughProxy() const
        {
            GFx::InteractiveObject* object = 0;
            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    object = static_cast<GFx::InteractiveObject*>(pProxy->pObject);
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

    public:
        mutable Ptr<WeakPtrProxy> pProxy;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (member)
        struct FocusGroupDescr
        {
            uint8_t unknown000[0x28];
            WeakPtr<InteractiveObject> LastFocused;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (NotifyListeners)
        class KeyboardState
        {
        public:
            void NotifyListeners(InteractiveObject* character, const EventId& id, int keyMask) const;

            uint8_t unknown000[0x688];
        };

        // src: PDB 1.10.155 (slots)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
        };

        // src: PDB 1.10.155 (bases)
        class Movie : public RefCountImpl, public StateBag
        {
        public:
            uint8_t unknown018[0x8];
        };

        // src: PDB 1.10.155 (base, members, LevelInfo, GetKeyboardState, GetFocusGroup, IsDisableFocusKeys)
        class MovieImpl : public Movie
        {
        public:
            struct LevelInfo
            {
                int Level;
                Ptr<InteractiveObject> pSprite;
            };

            void ProcessKeyboard(const InputEventsQueueEntry* qe, ProcessFocusKeyInfo* focusKeyInfo);
            void ProcessFocusKey(Event::EventType event, const InputEventsQueueEntry::KeyEntry& keyEntry,
                                 ProcessFocusKeyInfo* focusKeyInfo);

            KeyboardState* GetKeyboardState(unsigned int keyboardIndex)
            {
                if (keyboardIndex < 1)
                {
                    return &KeyboardStates[keyboardIndex];
                }
                return 0;
            }

            FocusGroupDescr& GetFocusGroup(unsigned int controllerIdx)
            {
                return FocusGroups[FocusGroupIndexes[controllerIdx]];
            }

            bool IsDisableFocusKeys() const { return G_Is3WayFlagTrue<30>(Flags); }

            uint8_t unknown020[0x30];
            InteractiveObject* pMainMovie;
            ArrayLH<LevelInfo, 327, ArrayDefaultPolicy> MovieLevels;
            uint8_t unknown070[0x21c0];
            KeyboardState KeyboardStates[1];
            uint8_t unknown28b8[0x98];
            FocusGroupDescr FocusGroups[16];
            uint8_t unknown2f50[0x4];
            unsigned char FocusGroupIndexes[16];
            uint8_t unknown2f64[0x1c];
            unsigned long Flags;
        };

        void MovieImpl::ProcessKeyboard(const InputEventsQueueEntry* qe, ProcessFocusKeyInfo* focusKeyInfo)
        {
            int keyMask = 0;
            const InputEventsQueueEntry::KeyEntry& key = qe->GetKeyEntry();

            if (key.Code != 0)
            {
                EventId::IdCode code;
                Event::EventType type;
                if (key.KeyIsDown)
                {
                    code = EventId::Event_KeyDown;
                    type = Event::KeyDown;
                }
                else
                {
                    code = EventId::Event_KeyUp;
                    type = Event::KeyUp;
                }

                EventId eventId(static_cast<unsigned char>(code), key.Code, key.AsciiCode, key.WcharCode,
                                key.KeyboardIndex);
                eventId.KeysState = key.KeysState;
                if (!key.AsciiCode)
                {
                    eventId.AsciiCode = eventId.ConvertKeyCodeToAscii();
                }

                for (unsigned int level = static_cast<unsigned int>(MovieLevels.GetSize()); level > 0; --level)
                {
                    MovieLevels[level - 1].pSprite->PropagateKeyEvent(eventId, &keyMask);
                }

                const KeyboardState* keyboard = GetKeyboardState(key.KeyboardIndex);
                keyboard->NotifyListeners(pMainMovie, eventId, keyMask);

                if (!IsDisableFocusKeys())
                {
                    ProcessFocusKey(type, key, focusKeyInfo);
                }
            }
            else if (key.WcharCode != 0)
            {
                FocusGroupDescr& group = GetFocusGroup(key.KeyboardIndex);
                Ptr<InteractiveObject> focused = group.LastFocused;
                if (focused)
                {
                    focused->OnCharEvent(key.WcharCode, key.KeyboardIndex);
                }
            }
        }
    }
}
}   // namespace f4m_142105f20

// @f4 0x142106bc0
// Scaleform::GFx::MovieImpl::QueueSetFocusTo   gfx_playerimpl.cpp:4546
namespace f4m_142106bd0 {
// src: PC_PDB_2019 0x142106bd0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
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

    // src: PDB 1.10.155 (class)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        int RefCount;
    };

    // src: PDB 1.10.155 (members, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (members, IsAlive, Release)
    class WeakPtrProxy
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        void Release()
        {
            if (--RefCount == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }

        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    template <class T> class Ptr;
    template <class T> class WeakPtr;

    template <>
    class Ptr<WeakPtrProxy>
    {
    public:
        operator WeakPtrProxy*() const { return pObject; }
        WeakPtrProxy* operator->() const { return pObject; }
        void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        WeakPtrProxy* pObject;
    };

    namespace GFx
    {
        class Movie;
        class MovieImpl;
        class InteractiveObject;
        struct ProcessFocusKeyInfo;

        // src: PDB 1.10.155 (enum)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 0
        };

        // src: PDB 1.10.155 (members, State_IMEManager)
        class State : public RefCountImpl
        {
        public:
            enum StateType
            {
                State_IMEManager = 0x1b
            };

            StateType SType;
        };

        class ASIMEManager;
        class IMEManagerBase;
    }

    template <>
    class Ptr<GFx::ASIMEManager>
    {
    public:
        operator GFx::ASIMEManager*() const { return pObject; }
        GFx::ASIMEManager* operator->() const { return pObject; }

        GFx::ASIMEManager* pObject;
    };

    template <>
    class Ptr<GFx::IMEManagerBase>
    {
    public:
        Ptr(GFx::IMEManagerBase& obj) : pObject(&obj) {}
        ~Ptr();

        operator GFx::IMEManagerBase*() const { return pObject; }
        GFx::IMEManagerBase* operator->() const { return pObject; }

        GFx::IMEManagerBase* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slots)
        class ASIMEManager : public RefCountImpl
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual InteractiveObject* HandleFocus(Movie* movie, InteractiveObject* oldFocus,
                                                   InteractiveObject* newFocus, InteractiveObject* topMost);
        };

        // src: PDB 1.10.155 (base, member, HandleFocus)
        class IMEManagerBase : public State
        {
        public:
            InteractiveObject* HandleFocus(Movie* movie, InteractiveObject* oldFocus, InteractiveObject* newFocus,
                                           InteractiveObject* topMost)
            {
                if (pASIMEManager)
                {
                    return pASIMEManager->HandleFocus(movie, oldFocus, newFocus, topMost);
                }
                return newFocus;
            }

            Ptr<ASIMEManager> pASIMEManager;
        };
    }

    inline Ptr<GFx::IMEManagerBase>::~Ptr()
    {
        if (pObject)
        {
            pObject->Scaleform_RefCountImpl_Release();
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (base, members, GetParent, slots)
        class InteractiveObject : public RefCountWeakSupportImpl
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknownVirtual018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual bool IsFocusEnabled(FocusMovedType fmt) const;
            virtual void unknown2d0();
            virtual void OnGettingKeyboardFocus(unsigned int controllerIdx, FocusMovedType fmt);
            virtual bool OnLosingKeyboardFocus(InteractiveObject* newFocus, unsigned int controllerIdx,
                                               FocusMovedType fmt);

            InteractiveObject* GetParent() const { return pParent; }

            uint8_t unknown018[0x20];
            InteractiveObject* pParent;
        };
    }

    template <>
    class Ptr<GFx::InteractiveObject>
    {
    public:
        Ptr(GFx::InteractiveObject* p)
        {
            if (p)
            {
                p->AddRef();
            }
            pObject = p;
        }
        Ptr(const Ptr& other) : pObject(other.pObject)
        {
            if (pObject)
            {
                pObject->AddRef();
            }
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        operator GFx::InteractiveObject*() const { return pObject; }
        GFx::InteractiveObject* operator->() const { return pObject; }

        GFx::InteractiveObject* pObject;
    };

    // src: PDB 1.10.155 (member, conversion to Ptr, GetObjectThroughProxy)
    template <>
    class WeakPtr<GFx::InteractiveObject>
    {
    public:
        operator Ptr<GFx::InteractiveObject>() const { return Ptr<GFx::InteractiveObject>(GetObjectThroughProxy()); }

    private:
        GFx::InteractiveObject* GetObjectThroughProxy() const
        {
            GFx::InteractiveObject* object = 0;
            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    object = static_cast<GFx::InteractiveObject*>(pProxy->pObject);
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

    public:
        mutable Ptr<WeakPtrProxy> pProxy;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct FocusGroupDescr
        {
            uint8_t unknown000[0x28];
            WeakPtr<InteractiveObject> LastFocused;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (slots)
        class ASMovieRootBase : public RefCountImpl
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void NotifyQueueSetFocus(InteractiveObject* ch, unsigned int controllerIdx, FocusMovedType fmt) = 0;
            virtual void unknown0a8() = 0;
            virtual bool NotifyOnFocusChange(InteractiveObject* oldFocus, InteractiveObject* newFocus,
                                             unsigned int controllerIdx, FocusMovedType fmt,
                                             ProcessFocusKeyInfo* pfocusKeyInfo) = 0;
        };
    }

    template <>
    class Ptr<GFx::ASMovieRootBase>
    {
    public:
        GFx::ASMovieRootBase* operator->() const { return pObject; }

        GFx::ASMovieRootBase* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slots, GetIMEManager)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            Ptr<IMEManagerBase> GetIMEManager() const
            {
                return *static_cast<IMEManagerBase*>(GetStateAddRef(State::State_IMEManager));
            }
        };

        // src: PDB 1.10.155 (bases, member)
        class Movie : public RefCountImpl, public StateBag
        {
        public:
            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (base, members, GetFocusGroup)
        class MovieImpl : public Movie
        {
        public:
            bool QueueSetFocusTo(InteractiveObject* ch, InteractiveObject* ptopMostCh, unsigned int controllerIdx,
                                 FocusMovedType fmt, ProcessFocusKeyInfo* pfocusKeyInfo);

            FocusGroupDescr& GetFocusGroup(unsigned int controllerIdx)
            {
                return FocusGroups[FocusGroupIndexes[controllerIdx]];
            }

            uint8_t unknown020[0x2930];
            FocusGroupDescr FocusGroups[16];
            unsigned int FocusGroupsCnt;
            unsigned char FocusGroupIndexes[16];
            bool FocusRectChanged;
        };

        bool MovieImpl::QueueSetFocusTo(InteractiveObject* ch, InteractiveObject* ptopMostCh, unsigned int controllerIdx,
                                        FocusMovedType fmt, ProcessFocusKeyInfo* pfocusKeyInfo)
        {
            FocusGroupDescr& group = GetFocusGroup(controllerIdx);
            Ptr<InteractiveObject> current = group.LastFocused;
            if (current == ch)
            {
                return false;
            }

            FocusRectChanged = true;

            Ptr<IMEManagerBase> imeManager = GetIMEManager();
            if (imeManager)
            {
                ch = imeManager->HandleFocus(this, current, ch, ptopMostCh);
                if (current == ch)
                {
                    return false;
                }
            }

            if (!pASMovieRoot->NotifyOnFocusChange(current, ch, controllerIdx, fmt, pfocusKeyInfo))
            {
                return false;
            }

            if (ch && !ch->IsFocusEnabled(fmt))
            {
                ch = 0;
            }

            if (current && current->GetParent())
            {
                if (!current->OnLosingKeyboardFocus(ch, controllerIdx, fmt))
                {
                    return false;
                }
            }

            if (ch)
            {
                ch->OnGettingKeyboardFocus(controllerIdx, fmt);
            }

            pASMovieRoot->NotifyQueueSetFocus(ch, controllerIdx, fmt);
            return true;
        }
    }
}
}   // namespace f4m_142106bd0

// @f4 0x142106e00
// Scaleform::GFx::MovieImpl::ReadTextData   gfx_playerimpl.cpp:5101
namespace f4m_142106e10 {
// src: PC_PDB_2019 0x142106e10 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, virtual slots, enum values, helper names)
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
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class and its first slots)
    class File
    {
    public:
        virtual ~File();
        virtual const char* GetFilePath() = 0;
        virtual bool IsValid() = 0;
        virtual bool IsWritable() = 0;
        virtual int Tell() = 0;
        virtual __int64 LTell() = 0;
        virtual int GetLength() = 0;
        virtual __int64 LGetLength() = 0;
        virtual int GetErrorCode() = 0;
        virtual int Write(const unsigned char* source, int count) = 0;
        virtual int Read(unsigned char* target, int count) = 0;
    };

    // src: PDB 1.10.155 (members, HeapType, constructor, destructor, operator=, AppendString, GetData, ToCStr, GetSize)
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
                    Scaleform_Memory_pGlobalHeap->Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }
        void operator=(const String& src);

        void AppendString(const wchar_t* text, __int64 length);
        void AppendString(const char* text, __int64 length);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }
        const char* ToCStr() const { return GetData()->Data; }
        // the top bit of Size is a flag, not part of the length
        unsigned __int64 GetSize() const { return GetData()->Size & 0x7fffffffffffffff; }

        unsigned __int64 HeapTypeBits;
    };

    namespace GFx
    {
        namespace ASUtils
        {
            void Unescape(const char* text, unsigned __int64 length, String* result);
        }

        // two-byte text units in this machine's byte order (a little-endian machine)
        inline unsigned short LittleEndianUnit(unsigned short unit)
        {
            return unit;
        }

        inline unsigned short BigEndianUnit(unsigned short unit)
        {
            return static_cast<unsigned short>((unit << 8) | (unit >> 8));
        }

        // src: PDB 1.10.155 (ReadTextData)
        class MovieImpl
        {
        public:
            static bool ReadTextData(String* pdata, File* pfile, int* pfileLen, bool urlEncoded);
        };

        bool MovieImpl::ReadTextData(String* pdata, File* pfile, int* pfileLen, bool urlEncoded)
        {
            if ((*pfileLen = pfile->GetLength()) == 0)
            {
                return false;
            }

            String str;
            unsigned char* bytes = static_cast<unsigned char*>(Scaleform_Memory_pGlobalHeap->Alloc(*pfileLen));
            pfile->Read(bytes, *pfileLen);

            // a byte-order mark picks the encoding; wide text is turned into this machine's order in place
            int length = *pfileLen;
            unsigned short* wide = reinterpret_cast<unsigned short*>(bytes);
            if (wide[0] == 0xfeff)
            {
                wide++;
                length = (*pfileLen / 2) - 1;
                // little-endian text is already in this machine's order: each unit is kept as it is
                for (int i = 0; i < length; i++)
                {
                    wide[i] = LittleEndianUnit(wide[i]);
                }
                str.AppendString(reinterpret_cast<const wchar_t*>(wide), length);
            }
            else if (wide[0] == 0xfffe)
            {
                wide++;
                length = (*pfileLen / 2) - 1;
                // big-endian text: the two bytes of each unit change places
                for (int i = 0; i < length; i++)
                {
                    wide[i] = BigEndianUnit(wide[i]);
                }
                str.AppendString(reinterpret_cast<const wchar_t*>(wide), length);
            }
            else if (*pfileLen > 2 && bytes[0] == 0xef && bytes[1] == 0xbb && bytes[2] == 0xbf)
            {
                length -= 3;
                str.AppendString(reinterpret_cast<const char*>(bytes + 3), length);
            }
            else
            {
                str.AppendString(reinterpret_cast<const char*>(bytes), length);
            }

            if (urlEncoded)
            {
                ASUtils::Unescape(str.ToCStr(), str.GetSize(), pdata);
            }
            else
            {
                *pdata = str;
            }

            Scaleform_Memory_pGlobalHeap->Free(bytes);
            return true;
        }
    }
}
}   // namespace f4m_142106e10

// @f4 0x142106fd0
// Scaleform::GFx::MovieImpl::RegisterAccelerometer   gfx_playerimpl.cpp:5619
namespace f4m_142106fe0 {
// RefCountImpl::Release.  src: traced callee 0x14210ec90
extern "C" void Scaleform_RefCountImpl_Release(void* apObject);

namespace Scaleform {

// The accelerometer state interface.  src: reasoned from the v-table slots
// (slot 0 = deleting dtor, +0x08 Register, +0x10 Unregister, +0x18 ?, +0x20
// IsAccelerometerSupported)
class State {
public:
    virtual ~State();                                 // slot 0

    virtual bool RegisterAccelerometer(int aiId);     // v-table +0x08
    virtual bool UnregisterAccelerometer(int aiId);   // v-table +0x10
    virtual void Unk18();                             // v-table +0x18
    virtual bool IsAccelerometerSupported();          // v-table +0x20
};

// The intrusive smart pointer.  src: Scaleform::Ptr
template <class T>
class Ptr {
public:
    T* pObject;   // +0x00

    Ptr(T* apObject = 0) : pObject(apObject) {}
    ~Ptr()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }

    T* operator->() const { return pObject; }
};

// src: reasoned from the v-table slot used here
class StateBag {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual State* GetState(int aeState);   // v-table +0x18
};

// src: PC_PDB_2019 (Scaleform::GFX::Movie)
class Movie {
public:
    virtual void Unk00();
    uint8_t m_pad008[8];   // to +0x10
};

// src: PC_PDB_2019 0x142106fe0 (Scaleform::GFX::MovieImpl)
class MovieImpl : public Movie, public StateBag {
public:
    bool RegisterAccelerometer(int accelerometerId);
};

}

// Registers an accelerometer with the movie's accelerometer state.
//
// The Ptr destructor makes this an /EHsc-less build (the target has no C++
// exception frame), so the checker takes its no-/EHsc pass.  The positive
// guard (`if (pState) return ...; return false;`) is what puts the false-return
// block after the epilogue — `if (!pState) return false;` inlines it and shifts
// every later target.
bool Scaleform::MovieImpl::RegisterAccelerometer(int accelerometerId)
{
    Ptr<State> pState = GetState(10);
    if (pState.pObject)
        return pState->RegisterAccelerometer(accelerometerId);

    return false;
}
}   // namespace f4m_142106fe0

// @f4 0x142107030
// Scaleform::GFx::MovieImpl::RegisterFont   gfx_playerimpl.cpp:5786
namespace f4m_142107040 {
// src: PC_PDB_2019 0x142107040 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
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
    struct AllocatorLH : public ConstructorMov<T>
    {
    };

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

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (AddRef, Release)
        class Resource
        {
        public:
            void AddRef();
            void Release();
        };

        class MovieDef : public Resource
        {
        };

        class FontResource : public Resource
        {
        };
    }

    template <class T> class Ptr;

    template <>
    class Ptr<GFx::MovieDef>
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& other)
        {
            if (other.pObject)
            {
                other.pObject->AddRef();
            }
            pObject = other.pObject;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        Ptr& operator=(GFx::MovieDef* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        operator GFx::MovieDef*() const { return pObject; }

        GFx::MovieDef* pObject;
    };

    template <>
    class Ptr<GFx::FontResource>
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& other)
        {
            if (other.pObject)
            {
                other.pObject->AddRef();
            }
            pObject = other.pObject;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        Ptr& operator=(GFx::FontResource* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        operator GFx::FontResource*() const { return pObject; }

        GFx::FontResource* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (header helper G_SetFlag)
        template <unsigned long Mask> void G_SetFlag(unsigned long& flags, bool state);

        template <>
        inline void G_SetFlag<2>(unsigned long& flags, bool state)
        {
            if (state)
            {
                flags |= 2;
            }
            else
            {
                flags &= ~2;
            }
        }

        // src: PDB 1.10.155 (members, FontDesc, SetRegisteredFontsChanged)
        class MovieImpl
        {
        public:
            struct FontDesc
            {
                Ptr<MovieDef> pMovieDef;
                Ptr<FontResource> pFont;
            };

            bool RegisterFont(MovieDef* md, FontResource* fontRes);

            void SetRegisteredFontsChanged(bool changed) { G_SetFlag<2>(Flags2, changed); }

            uint8_t unknown000[0x2f84];
            unsigned long Flags2;
            uint8_t unknown2f88[0x10];
            ArrayLH<FontDesc, 2, ArrayDefaultPolicy> RegisteredFonts;
        };

        bool MovieImpl::RegisterFont(MovieDef* md, FontResource* fontRes)
        {
            for (unsigned __int64 i = 0, count = RegisteredFonts.GetSize(); i < count; ++i)
            {
                if (RegisteredFonts[i].pFont == fontRes && RegisteredFonts[i].pMovieDef == md)
                {
                    return false;
                }
            }

            FontDesc desc;
            desc.pFont = fontRes;
            desc.pMovieDef = md;
            RegisteredFonts.PushBack(desc);
            SetRegisteredFontsChanged(true);
            return true;
        }
    }
}
}   // namespace f4m_142107040

// @f4 0x142107140
// Scaleform::GFx::MovieImpl::RegisterGeolocation   gfx_playerimpl.cpp:5668
namespace f4m_142107150 {
// RefCountImpl::Release.  src: traced callee 0x14210ec90
extern "C" void Scaleform_RefCountImpl_Release(void* apObject);

namespace Scaleform {

// The geolocation/accelerometer state interface.  src: reasoned from the
// v-table slots (slot 0 = deleting dtor, +0x08 Register, +0x10 Unregister,
// +0x18 ?, +0x20 IsAccelerometerSupported)
class State {
public:
    virtual ~State();                                 // slot 0

    virtual bool RegisterAccelerometer(int aiId);     // v-table +0x08
    virtual bool UnregisterAccelerometer(int aiId);   // v-table +0x10
    virtual void Unk18();                             // v-table +0x18
    virtual bool IsAccelerometerSupported();          // v-table +0x20
};

// The intrusive smart pointer.  src: Scaleform::Ptr
template <class T>
class Ptr {
public:
    T* pObject;   // +0x00

    Ptr(T* apObject = 0) : pObject(apObject) {}
    ~Ptr()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }

    T* operator->() const { return pObject; }
};

// src: reasoned from the v-table slot used here
class StateBag {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual State* GetState(int aeState);   // v-table +0x18
};

// src: PC_PDB_2019 (Scaleform::GFX::Movie)
class Movie {
public:
    virtual void Unk00();
    uint8_t m_pad008[8];   // to +0x10
};

// src: PC_PDB_2019 0x142107150 (Scaleform::GFX::MovieImpl)
class MovieImpl : public Movie, public StateBag {
public:
    bool RegisterGeolocation(int geolocationId);
};

}

// Registers a geolocation with the movie's state object.  The state type is
// 11 (the accelerometer siblings use 10); the register slot is +0x08.
// The Ptr destructor makes this an /EHsc-less build, and the positive guard
// keeps the false-return block after the epilogue.
bool Scaleform::MovieImpl::RegisterGeolocation(int geolocationId)
{
    Ptr<State> pState = GetState(11);
    if (pState.pObject)
        return pState->RegisterAccelerometer(geolocationId);

    return false;
}
}   // namespace f4m_142107150

// @f4 0x1421077d0
// Scaleform::GFx::MovieImpl::RemoveIndirectTransformPair   gfx_playerimpl.cpp:5747
namespace f4m_1421077e0 {
// src: PC_PDB_2019 0x1421077e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], RemoveAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void RemoveAt(unsigned __int64 index);

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (slot 0, member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { RefCount++; }
        void Release() const;

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (member, constructors, destructor, operator==)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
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

        bool operator==(T* p) const { return pObject == p; }

        T* pObject;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            // src: PDB 1.10.155 (member, AddRef, Release, destroyHelper)
            class Entry
            {
            public:
                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        destroyHelper();
                    }
                }

                uint8_t unknown000[0x8];
                unsigned __int64 RefCount;

            protected:
                void destroyHelper();
            };
        }

        // src: PDB 1.10.155 (base)
        class TreeNode : public ContextImpl::Entry
        {
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (base)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        };

        class DisplayObjContainer : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (IndirectTransPair with its members and constructor, member, RemoveIndirectTransformPair)
        class MovieImpl
        {
        public:
            struct IndirectTransPair
            {
                IndirectTransPair() : OrigParentDepth(-1) {}

                Ptr<Render::TreeNode> TransformParent;
                Ptr<DisplayObjectBase> Obj;
                Ptr<DisplayObjContainer> OriginalParent;
                int OrigParentDepth;
            };

            IndirectTransPair RemoveIndirectTransformPair(DisplayObjectBase* obj);

            uint8_t unknown000[0x3128];
            ArrayLH<IndirectTransPair, 2, ArrayDefaultPolicy> IndirectTransformPairs;
        };

        MovieImpl::IndirectTransPair MovieImpl::RemoveIndirectTransformPair(DisplayObjectBase* obj)
        {
            // hands back the pair of the object and drops it from the list; an empty pair when there is none
            for (unsigned __int64 index = 0, count = IndirectTransformPairs.GetSize(); index < count; ++index)
            {
                if (IndirectTransformPairs[index].Obj == obj)
                {
                    IndirectTransPair pair = IndirectTransformPairs[index];
                    IndirectTransformPairs.RemoveAt(index);
                    return pair;
                }
            }
            return IndirectTransPair();
        }
    }
}
}   // namespace f4m_1421077e0

// @f4 0x142108ae0
// Scaleform::GFx::MovieImpl::Restart   gfx_playerimpl.cpp:3489
namespace f4m_142108af0 {
// src: PC_PDB_2019 0x142108af0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the key modifier states of an event)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}

        unsigned char States;
    };

    // src: PDB 1.10.155 (class, the reference count core: the count at 0x8)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, the reference count base: AddRef and Release are plain members)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        virtual ~RefCountImpl();
        void Release();
    };

    // src: PDB 1.10.155 (class template, the statistics wrapper of the reference count base)
    template <class ParentT, int Tag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    // src: PDB 1.10.155 (class template, the reference counted base)
    template <class OwnerT, int Tag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Tag>
    {
    public:
        virtual ~RefCountBase();
    };

    // src: PDB 1.10.155 (class, the heap interface: the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // The library's Memory class wraps the global heap; its pointer has no name in the shared map.
    class Memory
    {
    public:
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (class template, the base of the library's heap-allocated classes: the delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template, the atomic value base: the volatile value)
    template <class T>
    class AtomicValueBase
    {
    public:
        volatile T Value;
    };

    // src: PDB 1.10.155 (class template, the atomic integer)
    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    };

    // src: PDB 1.10.155 (class template, the smart pointer)
    template <class ObjT>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(ObjT& robj) : pObject(&robj) {}
        Ptr(ObjT* pobj) : pObject(pobj)
        {
            if (pobj)
                pobj->AddRef();
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        ObjT* GetPtr() const { return pObject; }
        operator ObjT*() const { return pObject; }
        ObjT* operator->() const { return pObject; }

        ObjT* pObject;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template, the local-heap allocator base: Free goes to the global heap)
    template <int Tag>
    class AllocatorBaseLH
    {
    public:
        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template, construction and destruction of movable objects)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* p) { ::new (p) T; }

        static void ConstructArray(void* p, size_t count)
        {
            for (size_t i = 0; i < count; ++i)
                Construct(static_cast<T*>(p) + i);
        }

        static void DestructArray(T* p, size_t count)
        {
            p += count - 1;
            for (size_t i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    // src: PDB 1.10.155 (struct template, the local-heap allocator of movable objects)
    template <class T, int Tag>
    struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0), Policy() {}

        ~ArrayDataBase()
        {
            AllocT::DestructArray(Data, Size);
            AllocT::Free(Data);
        }

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, the general array data: Resize constructs the new elements)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef ArrayDataBase<T, AllocT, PolicyT> BaseType;

        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    // src: PDB 1.10.155 (struct template, the array data that copy-constructs from a default value)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataCC : ArrayDataBase<T, AllocT, PolicyT>
    {
        T DefaultValue;
    };

    // src: PDB 1.10.155 (class template, the resizable array over its data)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        size_t GetSize() const { return Data.Size; }
        void Clear() { Data.Resize(0); }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, the local-heap array)
    template <class T, int Tag, class PolicyT>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Tag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template, the default-value array)
    template <class T, int Tag, class PolicyT>
    class ArrayCC : public ArrayBase<ArrayDataCC<T, AllocatorLH<T, Tag>, PolicyT> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (flag set helper of the library)
        template <unsigned flagBit, class T>
        inline void G_SetFlag(T& flags, bool state)
        {
            if (state)
                flags |= flagBit;
            else
                flags &= ~flagBit;
        }

        // src: PDB 1.10.155 (3-way flag set helper of the library: two bits at the shift)
        template <unsigned bitShift, class T>
        inline void G_Set3WayFlag(T& value, int state)
        {
            value = (value & (~(3U << bitShift))) | (unsigned)((state & 3) << bitShift);
        }

        // src: PDB 1.10.155 (struct, the string node: the count at 0x18)
        struct ASStringNode
        {
            void ReleaseNode();

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            unsigned char unknown000[0x18];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (class, the holder of the string node)
        class ASStringNodeHolder
        {
        protected:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, the constant string)
        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (class, the script string: the destructor releases the node)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, the event base: Type and Modifiers)
        class Event : public NewOverrideBase<2>
        {
        public:
            enum EventType
            {
                Unknown = 0,
                DoShowMouse = 0x15,
                DoSetMouseCursor = 0x17
            };

            Event(EventType eventType = Unknown) { Type = eventType; }

            EventType Type;
            KeyModifiers Modifiers;
        };

        // src: PDB 1.10.155 (class, the mouse cursor event)
        class MouseCursorEvent : public Event
        {
        public:
            enum CursorShapeType
            {
                ARROW = 0
            };

            MouseCursorEvent(EventType eventType, unsigned mouseIndex)
                : Event(eventType), mCursorShape(ARROW), MouseIndex(mouseIndex)
            {
            }

            MouseCursorEvent(CursorShapeType cursorShape, unsigned mouseIndex)
                : Event(Event::DoSetMouseCursor), mCursorShape(cursorShape), MouseIndex(mouseIndex)
            {
            }

            unsigned mCursorShape;
            unsigned MouseIndex;
        };

        // src: PDB 1.10.155 (class, the state base: the type code at 0x10)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };

            StateType SType;
        };

        class Movie;

        // src: PDB 1.10.155 (class, the user event handler state: HandleEvent is its first virtual)
        class UserEventHandler : public State
        {
        public:
            virtual void HandleEvent(Movie* pmovie, const Event& event) = 0;
        };

        // src: PDB 1.10.155 (class, the IME manager: IsMovieActive and SetActiveMovie)
        class IMEManagerBase : public State
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void SetActiveMovie(Movie* pmovie);
            virtual bool IsMovieActive(Movie* pmovie) const;
        };

        // src: PDB 1.10.155 (class, the IME candidate list style: heap allocated, plain data of 0x2c bytes)
        class IMECandidateListStyle : public NewOverrideBase<327>
        {
        public:
            unsigned long unknown000[11];
        };

        // src: PDB 1.10.155 (class, the state bag interface: GetStateAddRef is its fourth virtual; GetIMEManager)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            inline Ptr<IMEManagerBase> GetIMEManager() const
            {
                return *(IMEManagerBase*)GetStateAddRef(State::State_IMEManager);
            }
        };

        // src: PDB 1.10.155 (class, the keyboard state of one keyboard: size 0x688)
        class KeyboardState
        {
        public:
            void ResetState();

            unsigned char unknown000[0x688];
        };

        // src: PDB 1.10.155 (class, the mouse state of one mouse: size 0x50)
        class MouseState
        {
        public:
            void ResetState();

            unsigned char unknown000[0x50];
        };

        class ResourceLibBase;

        // src: PDB 1.10.155 (class, the shared resource: Release and AddRef are out of line)
        class Resource
        {
        public:
            virtual ~Resource();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();

            void AddRef();
            void Release();

            AtomicInt<long> RefCount;
            ResourceLibBase* pLib;
        };

        // src: PDB 1.10.155 (class, the movie definition base: a Resource and a StateBag)
        class MovieDef : public Resource, public StateBag
        {
        };

        // src: PDB 1.10.155 (class, the movie definition implementation)
        class MovieDefImpl : public MovieDef
        {
        };

        // src: PDB 1.10.155 (class, the interactive object: GetResourceMovieDef is its 67th virtual)
        class InteractiveObject
        {
        public:
            virtual ~InteractiveObject();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual MovieDefImpl* GetResourceMovieDef() const;

            void Release();
        };

        // src: PDB 1.10.155 (class, the script root: ForceCollect, Init and Shutdown are called)
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void ForceCollect(unsigned int flags);
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual bool Init(MovieDefImpl* pmovieDef);
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void Shutdown();
        };

        // src: PDB 1.10.155 (class, the queued load entry: the next pointer at 0x8)
        class LoadQueueEntry : public NewOverrideBase<327>
        {
        public:
            virtual ~LoadQueueEntry();

            LoadQueueEntry* pNext;
        };

        // src: PDB 1.10.155 (class, the queued threaded load entry: the next pointer at 0x8)
        class LoadQueueEntryMT : public NewOverrideBase<327>
        {
        public:
            virtual ~LoadQueueEntryMT();
            virtual bool LoadFinished() = 0;
            virtual bool IsPreloadingFinished();

            void Cancel();

            LoadQueueEntryMT* pNext;
        };

        // src: PDB 1.10.155 (class, the movie: reference counted base, the state bag base at 0x10, the script root at 0x18)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        public:
            enum GCFlags
            {
                GCF_Quick = 0,
                GCF_Medium = 1,
                GCF_Full = 2
            };

            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void Restart(bool advance0);
            virtual float Advance(float deltaT, unsigned frameCatchUpCount = 2, bool capture = true);

            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (struct, the return value holder: the character buffer and the string array)
        struct ReturnValueHolder : public NewOverrideBase<323>
        {
            ~ReturnValueHolder()
            {
                if (CharBuffer)
                    Memory::Free(CharBuffer);
            }

            char* CharBuffer;
            unsigned int CharBufferSize;
            ArrayCC<ASString, 323, ArrayDefaultPolicy> StringArray;
            unsigned int StringArrayPos;
        };

        // src: PDB 1.10.155 (class, members MovieLevels, the load queues, the mouse and keyboard states, Flags, Flags2)
        class MovieImpl : public Movie
        {
        public:
            struct LevelInfo
            {
                int Level;
                Ptr<InteractiveObject> pSprite;
            };

            enum
            {
                Flag_OptimizedAdvanceListInvalid = 0x080000,
                Flag2_Restarting = 0x0004,
                Shift_DisableFocusAutoRelease = 22,
                Shift_AlwaysEnableFocusArrowKeys = 24,
                Shift_AlwaysEnableKeyboardPress = 26,
                Shift_DisableFocusRolloverEvent = 28,
                Shift_DisableFocusKeys = 30
            };

            virtual void Restart(bool advance0);

            void ProcessUnloadQueue();
            bool ReleaseLevelMovie(int level);
            void ClearIndirectTransformPairs();
            void ResetFocusStates();

            void InvalidateOptAdvanceList() { G_SetFlag<Flag_OptimizedAdvanceListInvalid>(Flags, true); }

            void ResetMouseState()
            {
                for (unsigned i = 0; i < sizeof(mMouseState) / sizeof(mMouseState[0]); ++i)
                {
                    mMouseState[i].ResetState();
                }
            }

            void ResetKeyboardState()
            {
                for (unsigned i = 0; i < sizeof(KeyboardStates) / sizeof(KeyboardStates[0]); ++i)
                {
                    KeyboardStates[i].ResetState();
                }
            }

            LoadQueueEntry* pLoadQueueHead;
            unsigned char unknown028[0x50 - 0x28];
            InteractiveObject* pMainMovie;
            ArrayLH<LevelInfo, 327, ArrayDefaultPolicy> MovieLevels;
            unsigned char unknown070[0x228 - 0x70];
            Ptr<UserEventHandler> pUserEventHandler;
            unsigned char unknown230[0x21d0 - 0x230];
            MouseState mMouseState[1];
            unsigned int MouseCursorCount;
            unsigned char unknown2224[0x2230 - 0x2224];
            KeyboardState KeyboardStates[1];
            ReturnValueHolder* pRetValHolder;
            unsigned char unknown28c0[0x2f64 - 0x28c0];
            bool FocusRectChanged;
            InteractiveObject* pPlayListHead;
            InteractiveObject* pPlayListOptHead;
            unsigned char unknown2f78[0x2f80 - 0x2f78];
            unsigned long Flags;
            unsigned long Flags2;
            IMECandidateListStyle* pIMECandidateListStyle;
            LoadQueueEntryMT* pLoadQueueMTHead;
        };

        // src: PC_PDB_2019 0x142108af0 (function name)
        void MovieImpl::Restart(bool advance0)
        {
            if (pMainMovie)
            {
                G_SetFlag<Flag2_Restarting>(Flags2, true);
                ProcessUnloadQueue();

                Ptr<MovieDefImpl> rootMovieDef = pMainMovie->GetResourceMovieDef();

                int levelIndex;
                for (levelIndex = (int)MovieLevels.GetSize() - 1; levelIndex >= 0; levelIndex--)
                    ReleaseLevelMovie(levelIndex);
                MovieLevels.Clear();

                LoadQueueEntryMT* mtEntry = pLoadQueueMTHead;
                unsigned mtCount = 0;
                while (mtEntry)
                {
                    mtCount++;
                    mtEntry->Cancel();
                    mtEntry = mtEntry->pNext;
                }
                unsigned mtDoneCount = 0;
                while (mtCount > mtDoneCount)
                {
                    mtDoneCount = 0;
                    mtEntry = pLoadQueueMTHead;
                    while (mtEntry)
                    {
                        if (mtEntry->LoadFinished())
                            mtDoneCount++;
                        mtEntry = mtEntry->pNext;
                    }
                }

                while (pLoadQueueHead)
                {
                    LoadQueueEntry* entry = pLoadQueueHead;
                    pLoadQueueHead = entry->pNext;
                    delete entry;
                }
                while (pLoadQueueMTHead)
                {
                    LoadQueueEntryMT* entryMT = pLoadQueueMTHead;
                    pLoadQueueMTHead = entryMT->pNext;
                    delete entryMT;
                }
                pLoadQueueHead = 0;
                pLoadQueueMTHead = 0;

                InvalidateOptAdvanceList();
                pPlayListHead = pPlayListOptHead = 0;

                bool imeWasActive = false;

                Ptr<IMEManagerBase> imeManager = GetIMEManager();
                if (imeManager)
                {
                    if (imeManager->IsMovieActive(this))
                    {
                        imeWasActive = true;
                        imeManager->SetActiveMovie(0);
                    }
                }

                delete pIMECandidateListStyle;
                pIMECandidateListStyle = 0;

                pASMovieRoot->Shutdown();
                ClearIndirectTransformPairs();

                delete pRetValHolder;
                pRetValHolder = 0;

                ResetFocusStates();

                G_Set3WayFlag<Shift_DisableFocusAutoRelease>(Flags, 0);
                G_Set3WayFlag<Shift_AlwaysEnableFocusArrowKeys>(Flags, 0);
                G_Set3WayFlag<Shift_AlwaysEnableKeyboardPress>(Flags, 0);
                G_Set3WayFlag<Shift_DisableFocusRolloverEvent>(Flags, 0);
                G_Set3WayFlag<Shift_DisableFocusKeys>(Flags, 0);
                ResetMouseState();

                pASMovieRoot->ForceCollect(Movie::GCF_Full);

                G_SetFlag<Flag2_Restarting>(Flags2, false);
                pASMovieRoot->Init(rootMovieDef);

                if (!pMainMovie)
                {
                    return;
                }

                if (pUserEventHandler)
                {
                    for (unsigned i = 0; i < MouseCursorCount; ++i)
                    {
                        pUserEventHandler->HandleEvent(this, MouseCursorEvent(Event::DoShowMouse, i));
                        pUserEventHandler->HandleEvent(this, MouseCursorEvent(MouseCursorEvent::ARROW, i));
                    }
                }

                FocusRectChanged = true;

                ResetKeyboardState();

                if (imeWasActive)
                    imeManager->SetActiveMovie(this);

                if (advance0)
                    Advance(0.0f, 0);

                pASMovieRoot->ForceCollect(Movie::GCF_Full);
            }
        }
    }
}
}   // namespace f4m_142108af0

// @f4 0x142108f90
// Scaleform::GFx::MovieImpl::SetAccelerometerInterval   gfx_playerimpl.cpp:5659
namespace f4m_142108fa0 {
// Releases an interface obtained from the input service.
void Scaleform_RefCountImpl_Release(void* pInterface);

namespace Scaleform {
namespace GFx {

// Interface returned by the input service for accelerometer devices.
class AccelerometerInterface {
public:
    virtual void reservedVirtual0() = 0;
    virtual void reservedVirtual1() = 0;
    virtual void reservedVirtual2() = 0;
    virtual void reservedVirtual3() = 0;
    virtual void reservedVirtual4() = 0;
    virtual void ApplyInterval(int accelerometerId, int interval) = 0;
};

// Owning handle for an accelerometer interface: the held reference is released
// when the handle leaves its scope.
class InterfacePtr {
public:
    AccelerometerInterface* pInterface;

    InterfacePtr(AccelerometerInterface* pValue) : pInterface(pValue) {}
    ~InterfacePtr() { if (pInterface) Scaleform_RefCountImpl_Release(pInterface); }

    operator bool() const { return pInterface != 0; }
    AccelerometerInterface* operator->() const { return pInterface; }
};

// The input service is embedded in the movie at offset 0x10.
class InputService {
public:
    virtual void reservedVirtual0() {}
    virtual void reservedVirtual1() {}
    virtual void reservedVirtual2() {}
    virtual AccelerometerInterface* GetAccelerometerInterface(int sensorType) { return 0; }
};

class MovieImpl {
    char reserved[0x10];
    InputService inputService;

public:
    void SetAccelerometerInterval(int accelerometerId, int interval);
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142108fa0
void Scaleform::GFx::MovieImpl::SetAccelerometerInterval(int accelerometerId, int interval)
{
    InterfacePtr pAccelerometer(inputService.GetAccelerometerInterface(10));
    if (pAccelerometer)
        pAccelerometer->ApplyInterval(accelerometerId, interval);
}
}   // namespace f4m_142108fa0

// @f4 0x14210aba0
// Scaleform::GFx::MovieImpl::TransferFocus   gfx_playerimpl.cpp:4603
namespace f4m_14210abb0 {
// src: PC_PDB_2019 0x14210abb0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, virtual slots, base
// classes, template arguments)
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

    // src: PDB 1.10.155 (member, constructors, destructor, assignment from an object, comparison, Clear, the
    // conversion to a pointer, the member access)
    template <class Element>
    class Ptr
    {
    public:
        __forceinline Ptr(Element* pobj)
        {
            if (pobj)
            {
                pobj->AddRef();
            }
            pObject = pobj;
        }

        __forceinline Ptr(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            pObject = src.pObject;
        }

        __forceinline ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        // takes over the reference the caller holds
        __forceinline const Ptr& operator=(Element& src)
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = &src;
            return *this;
        }

        __forceinline bool operator==(Element* pobj) const { return pObject == pobj; }

        __forceinline void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        __forceinline operator Element*() const { return pObject; }
        __forceinline Element* operator->() const { return pObject; }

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
        __forceinline void AddRef() const { RefCount++; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member, CreateWeakProxy)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        WeakPtrProxy* CreateWeakProxy() const;

    private:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base, members, IsAlive, GetObject, AddRef, Release): stays behind when its object dies
    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        __forceinline bool IsAlive() const { return pObject != 0; }
        RefCountWeakSupportImpl* GetObject() const { return pObject; }

        __forceinline void AddRef() { RefCount++; }
        __forceinline void Release()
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

    // src: PDB 1.10.155 (member, assignment from an object, the conversion to a Ptr, GetObjectThroughProxy)
    template <class Element>
    class WeakPtr
    {
    public:
        __forceinline void operator=(Element* ptr)
        {
            if (ptr)
            {
                pProxy = *ptr->CreateWeakProxy();
            }
            else
            {
                pProxy.Clear();
            }
        }

        operator Ptr<Element>() const { return Ptr<Element>(GetObjectThroughProxy()); }

    private:
        // the object, or none once it has died (the proxy is then let go) or is dying
        __forceinline Element* GetObjectThroughProxy() const
        {
            Element* pobject = 0;

            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    pobject = (Element*)pProxy->GetObject();
                    if (pobject->GetRefCount() == 0)
                    {
                        pobject = 0;
                    }
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return pobject;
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

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (enumeration)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 1,
            GFx_FocusMovedByKeyboard = 2,
            GFx_FocusMovedByAS = 3
        };

        // src: PDB 1.10.155 (bases, member, GetParent)
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            InteractiveObject* GetParent() const { return pParent; }

        private:
            uint8_t unknown018[0x20];
            InteractiveObject* pParent;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base, the focus event enumeration, virtual slots 89 and 90 with their names); the
        // slots this function does not call are named by their vtable offsets
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FocusEventType
            {
                KillFocus = 0,
                SetFocus = 1
            };

            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual bool IsFocusEnabled(FocusMovedType fmt) const;
            virtual void OnFocus(FocusEventType event, InteractiveObject* oldOrNewFocusCh, unsigned int controllerIdx,
                                 FocusMovedType fmt);
        };

        // src: PDB 1.10.155 (member; size)
        struct FocusGroupDescr
        {
            uint8_t unknown000[0x28];
            WeakPtr<InteractiveObject> LastFocused;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (slot 0, virtual slot 21 with its name, member, GetAVMVersion); the slots this function
        // does not call are named by their vtable offsets
        class ASMovieRootBase
        {
        public:
            virtual ~ASMovieRootBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void NotifyTransferFocus(InteractiveObject* previousFocus, InteractiveObject* pNewFocus,
                                             unsigned int controllerIdx) = 0;

            void AddRef();
            void Release();

            int GetAVMVersion() const { return AVMVersion; }

        private:
            uint8_t unknown008[0x18];
            unsigned char AVMVersion;
        };

        // src: PDB 1.10.155 (member)
        class Movie
        {
        protected:
            uint8_t unknown000[0x18];
            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (base, members, GetFocusGroup, TransferFocus)
        class MovieImpl : public Movie
        {
        public:
            FocusGroupDescr& GetFocusGroup(unsigned int controllerIdx)
            {
                return FocusGroups[FocusGroupIndexes[controllerIdx]];
            }

            void TransferFocus(InteractiveObject* pNewFocus, unsigned int controllerIdx, FocusMovedType fmt);

        private:
            uint8_t unknown020[0x2930];
            FocusGroupDescr FocusGroups[16];
            unsigned int FocusGroupsCnt;
            unsigned char FocusGroupIndexes[16];
            bool FocusRectChanged;
        };

        // Moves the controller's focus to pNewFocus: the old focus is told it lost it and the new one that it got
        // it, then the movie root. ActionScript 3 movies record the new focus first (none if it may not take the
        // focus), ActionScript 1 and 2 movies after the old one was told.
        void MovieImpl::TransferFocus(InteractiveObject* pNewFocus, unsigned int controllerIdx, FocusMovedType fmt)
        {
            FocusGroupDescr& group = GetFocusGroup(controllerIdx);
            Ptr<InteractiveObject> previousFocus = group.LastFocused;

            if (previousFocus == pNewFocus)
            {
                return;
            }

            FocusRectChanged = true;

            int vmVersion = pASMovieRoot->GetAVMVersion();

            if (vmVersion == 2)
            {
                if (!pNewFocus || pNewFocus->IsFocusEnabled(fmt))
                {
                    group.LastFocused = pNewFocus;
                }
                else
                {
                    group.LastFocused = 0;
                    pNewFocus = 0;
                }
            }

            if (previousFocus && previousFocus->GetParent())
            {
                previousFocus->OnFocus(InteractiveObject::KillFocus, pNewFocus, controllerIdx, fmt);
            }

            if (vmVersion == 1)
            {
                group.LastFocused = pNewFocus;
            }

            if (pNewFocus)
            {
                pNewFocus->OnFocus(InteractiveObject::SetFocus, previousFocus, controllerIdx, fmt);
            }

            pASMovieRoot->NotifyTransferFocus(previousFocus, pNewFocus, controllerIdx);
        }
    }
}
}   // namespace f4m_14210abb0

// @f4 0x14210b790
// Scaleform::GFx::MovieImpl::UnregisterAccelerometer   gfx_playerimpl.cpp:5629
namespace f4m_14210b7a0 {
// RefCountImpl::Release.  src: traced callee 0x14210ec90
extern "C" void Scaleform_RefCountImpl_Release(void* apObject);

namespace Scaleform {

// The accelerometer state interface.  src: reasoned from the v-table slots
// (slot 0 = deleting dtor, +0x08 Register, +0x10 Unregister, +0x18 ?,
// +0x20 IsAccelerometerSupported)
class State {
public:
    virtual ~State();                                 // slot 0

    virtual bool RegisterAccelerometer(int aiId);     // v-table +0x08
    virtual bool UnregisterAccelerometer(int aiId);   // v-table +0x10
    virtual void Unk18();                             // v-table +0x18
    virtual bool IsAccelerometerSupported();          // v-table +0x20
};

// The intrusive smart pointer.  src: Scaleform::Ptr
template <class T>
class Ptr {
public:
    T* pObject;   // +0x00

    Ptr(T* apObject = 0) : pObject(apObject) {}
    ~Ptr()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }

    T* operator->() const { return pObject; }
};

// src: reasoned from the v-table slot used here
class StateBag {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual State* GetState(int aeState);   // v-table +0x18
};

// src: PC_PDB_2019 (Scaleform::GFX::Movie)
class Movie {
public:
    virtual void Unk00();
    uint8_t m_pad008[8];   // to +0x10
};

// src: PC_PDB_2019 0x14210b7a0 (Scaleform::GFX::MovieImpl)
class MovieImpl : public Movie, public StateBag {
public:
    bool UnregisterAccelerometer(int accelerometerId);
};

}

// Unregisters an accelerometer with the movie's accelerometer state (state
// type 10, the unregister slot at +0x10).  Sibling of 0x142106fe0.
// The Ptr destructor makes this an /EHsc-less build, and the positive guard
// keeps the false-return block after the epilogue.
bool Scaleform::MovieImpl::UnregisterAccelerometer(int accelerometerId)
{
    Ptr<State> pState = GetState(10);
    if (pState.pObject)
        return pState->UnregisterAccelerometer(accelerometerId);

    return false;
}
}   // namespace f4m_14210b7a0
