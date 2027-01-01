#include "f4_common.h"


// @f4 0x1421b2d80
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:426
namespace f4m_1421b2d90 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_Read.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421b2d90
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info); }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
       void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) { void *p = Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(Stat,"c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Memory.h",228)); return p; }       void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }       void operator delete(void *p, Scaleform::MemAddressPtr) ;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};
template<class T>
class ConstructorPOD
{
public:
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
template<class T>
class ConstructorMov
{
public:
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetCapacity()    const      { return Capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Reserve(UPInt newCapacity)
    {
        BaseType::Reserve(this, newCapacity);
    }
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    Reserve(UPInt newCapacity)
    {
        if (newCapacity > Data.GetCapacity())
            Data.Reserve(newCapacity);
    }
    ValueType& At(UPInt index)
    {
        return Data.Data[index];
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
    void    PopBack(UPInt count = 1)
    {
        Data.Resize(Data.Size - count);
    }
          ValueType&    Back()          { return At(Data.Size - 1); }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Abc
{
    typedef SInt32 SInd;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
template <typename T>
inline
int ReadU30(const T*& cp);
class ValueDetail
{
};
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    MethodInfo()
    : RetTypeInd(-1)
    , MethodBodyInfoInd(-1)
    {
    }
public:
    UInt8                   Flags;
    SInd                    RetTypeInd;
    SInd                    MethodBodyInfoInd;
    ArrayLH_POD<unsigned, StatMV_VM_AbcFile_Mem>   ParamTypes;
    ArrayLH<ValueDetail, StatMV_VM_AbcFile_Mem>    OptionalParams;
    ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem>       ParamNames;
};
class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
    friend class Reader;
private:
    ArrayLH_POD<MethodInfo*, StatMV_VM_AbcFile_Mem> Info;
};
inline
bool Read(const UInt8*& ptr, SInt32& v)
{
    v = ReadU30(ptr);
    return true;
}
bool Read(const UInt8*& ptr, MethodInfo& obj);
class Reader : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    bool Read(SInt32& v) { return Abc::Read(CP, v); }
    bool Read(MethodInfo& obj) { return Abc::Read(CP, obj); }
    bool Read(MethodTable& obj);
private:
    const UPInt     Size;
    const UInt8*    CP;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
bool Reader::Read(MethodTable& obj)
{
    bool result = true;
    SInt32 count = 0;
    result = result && Read(count);
    obj.Info.Reserve(count);
    for (int i = 0; result && (i < count); ++i)
    {
        obj.Info.PushBack(new((Scaleform::MemAddressPtr)((void*)this)) MethodInfo());
        result = result && Read(*obj.Info.Back());
        if (!result)
        {
            delete obj.Info.Back();
            obj.Info.PopBack();
            break;
        }
    }
    return result;
}
}}}}
}   // namespace f4m_1421b2d90

// @f4 0x1421b3100
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:739
namespace f4m_1421b3110 {
// src: PC_PDB_2019 0x1421b3110 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    typedef size_t UPInt;

    // src: PDB 1.10.155 (struct, member StatId, the constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its slots up to AllocAutoHeap)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (struct: a heap address given by an address inside it)
    struct MemAddressPtr
    {
        MemAddressPtr(const void* p) : Ptr(p) {}

        const void* Ptr;
    };

    // src: PDB 1.10.155 (Free, AllocAutoHeap)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }

        static void* AllocAutoHeap(const void* addr, UPInt size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, size, &info);
        }
    };

    // src: PDB 1.10.155 (class template; the new operators that take a heap address, and the delete operators)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(UPInt sz, MemAddressPtr adr)
        {
            return Memory::AllocAutoHeap(adr.Ptr, sz, AllocInfo(Id, 0, 0));
        }

        static void operator delete(void* p) { Memory::Free(p); }
        static void operator delete(void* p, MemAddressPtr) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (struct, member Capacity, GetCapacity, SetCapacity)
    struct ArrayDefaultPolicy
    {
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

        UPInt Capacity;
    };

    // src: PDB 1.10.155 (class template; the allocator of the global heap for plain data)
    template <class T, int Id>
    struct AllocatorLH_POD
    {
        static void Free(void* p) { Memory::Free(p); }

        // a plain value is stored by assignment
        static void Construct(void* p, const T& source) { *static_cast<T*>(p) = source; }
    };

    // src: PDB 1.10.155 (class template, members, Reserve, ResizeNoConstruct)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }

            Size = newSize;
        }

        void PushBack(const T& val)
        {
            ResizeNoConstruct(this, Size + 1);
            AllocT::Construct(Data + Size - 1, val);
        }

        T* Data;
        UPInt Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (class template, the array of plain data in the global heap: the constructor, the destructor, GetSize,
    // Reserve, PushBack, PopBack, Back, operator[])
    template <class T, int Id, class PolicyT>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD()
        {
            Data.Data = 0;
            Data.Size = 0;
            Data.Policy.Capacity = 0;
        }

        ~ArrayLH_POD() { AllocatorLH_POD<T, Id>::Free(Data.Data); }

        UPInt GetSize() const { return Data.Size; }

        void Reserve(UPInt newCapacity)
        {
            if (newCapacity > Data.Policy.GetCapacity())
                Data.Reserve(this, newCapacity);
        }

        void PushBack(const T& val) { Data.PushBack(val); }

        void PopBack(UPInt count = 1) { Data.ResizeNoConstruct(this, Data.Size - count); }

        T& Back() { return Data.Data[Data.Size - 1]; }

        T& operator[](UPInt index) { return Data.Data[index]; }

        ArrayDataBase<T, AllocatorLH_POD<T, Id>, PolicyT> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                class TraitTable;

                // src: PDB 1.10.155 (the 30-bit variable-length read of the byte stream)
                template <class T>
                int ReadU30(const T*& cp);

                // src: PDB 1.10.155 (the read of a signed value out of the byte stream)
                inline bool Read(const unsigned char*& ptr, long& v)
                {
                    v = ReadU30(ptr);
                    return true;
                }

                // src: PDB 1.10.155 (class, member obj_traits)
                class HasTraits : public NewOverrideBase<338>
                {
                public:
                    typedef ArrayLH_POD<long, 338, ArrayDefaultPolicy> ObjectTraits;

                    ObjectTraits& GetObjectTraits() { return obj_traits; }

                private:
                    friend class Reader;

                    ObjectTraits obj_traits;
                };

                // src: PDB 1.10.155 (class, member method_info_ind, the constructor)
                class HasCode : public HasTraits
                {
                public:
                    HasCode() : method_info_ind(-1) {}

                private:
                    friend class Reader;

                    long method_info_ind;
                };

                // src: PDB 1.10.155 (class, base)
                class StaticInfo : public HasCode
                {
                };

                // src: PDB 1.10.155 (class, members flags, name_ind, super_name_ind, protected_namespace_ind and
                // implemented_interfaces, the constructor)
                class Instance : public HasCode
                {
                public:
                    typedef ArrayLH_POD<long, 338, ArrayDefaultPolicy> Interfaces;

                    Instance() : name_ind(-1), super_name_ind(-1), protected_namespace_ind(-1) {}

                private:
                    friend class Reader;

                    unsigned char flags;
                    long name_ind;
                    long super_name_ind;
                    long protected_namespace_ind;
                    Interfaces implemented_interfaces;
                };

                // src: PDB 1.10.155 (class, members inst_info and stat_info, GetInstanceInfo, GetStaticInfo)
                class ClassInfo : public NewOverrideBase<338>
                {
                public:
                    Instance& GetInstanceInfo() { return inst_info; }
                    StaticInfo& GetStaticInfo() { return stat_info; }

                private:
                    friend class Reader;

                    Instance inst_info;
                    StaticInfo stat_info;
                };

                // src: PDB 1.10.155 (class, member Info)
                class ClassTable : public NewOverrideBase<338>
                {
                private:
                    friend class Reader;

                    ArrayLH_POD<ClassInfo*, 338, ArrayDefaultPolicy> Info;
                };

                // src: PDB 1.10.155 (class, member CP, the reads, ReadTraits)
                class Reader : public NewOverrideBase<338>
                {
                public:
                    bool Read(TraitTable& t, ClassTable& obj);

                    bool Read(TraitTable& t, Instance& obj);

                    bool ReadTraits(TraitTable& t, HasTraits::ObjectTraits& traits);

                private:
                    unsigned char unknown008[0x8];
                    const unsigned char* CP;

                    bool Read(long& v) { return Abc::Read(CP, v); }

                    bool Read(TraitTable& t, HasTraits& obj) { return ReadTraits(t, obj.GetObjectTraits()); }

                    bool Read(TraitTable& t, HasCode& obj)
                    {
                        bool result = true;

                        result = result
                            && Read(obj.method_info_ind)
                            && Read(t, static_cast<HasTraits&>(obj));

                        result = result && (obj.method_info_ind >= 0);

                        return result;
                    }

                    bool Read(TraitTable& t, StaticInfo& obj)
                    {
                        bool result = true;

                        result = Read(t, static_cast<HasCode&>(obj));

                        return result;
                    }
                };

                // src: PC_PDB_2019 0x1421b3110 (function name, parameter names)
                // written after the Scaleform GFx 4.3 source
                bool Reader::Read(TraitTable& t, ClassTable& obj)
                {
                    bool result = true;

                    long count = 0;
                    int i;

                    result = result && Read(count);

                    obj.Info.Reserve(count);
                    for (i = 0; result && (i < count); ++i)
                    {
                        obj.Info.PushBack(new (MemAddressPtr(static_cast<void*>(this))) ClassInfo());

                        Instance& inst_info = obj.Info.Back()->GetInstanceInfo();

                        result = result && Read(t, inst_info);
                        if (!result)
                        {
                            delete obj.Info.Back();
                            obj.Info.PopBack();
                            break;
                        }
                    }

                    for (i = 0; result && (i < count); ++i)
                    {
                        StaticInfo& stat_info = obj.Info[i]->GetStaticInfo();

                        result = result && Read(t, stat_info);
                    }

                    return result;
                }
            }
        }
    }
}
}   // namespace f4m_1421b3110
