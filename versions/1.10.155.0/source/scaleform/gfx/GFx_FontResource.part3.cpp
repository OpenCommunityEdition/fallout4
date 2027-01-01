#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x142303940
// Scaleform::Format<unsigned short>   sf_msgformat.h:1237
namespace f4m_142303950 {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (Scaleform::MsgFormat; layout from its constructor 0x1421b5ae0, only StrSize is read here)
class MsgFormat
{
public:
    // src: PC_PDB_2019 (Scaleform::MsgFormat::Sink, 24 bytes)
    class Sink
    {
    public:
        enum DataType
        {
            tStr,
            tStrDataPtr,
            tDataPtr
        };
        union SinkDataType
        {
            void* pStr;
            struct
            {
                char* pStr;
                UPInt Size;
            } DataPtr;
        };

        DataType Type;          // 00
        SinkDataType SinkData;  // 08
    };

    MsgFormat(const Sink& result);
    virtual ~MsgFormat();

    void Parse(const char* fmt);
    template <typename T> void FormatD1(const T& v);
    void FinishFormatD();

    UPInt GetStrSize() const { return StrSize; }

    unsigned short EscapeChar;      // 08 '%'
    unsigned short Flags;           // 0a
    unsigned int ArgRange;          // 0c
    UPInt StrSize;                  // 10
    UPInt FirstArgNum;              // 18
    UPInt NonPosParamNum;           // 20
    Sink Result;                    // 28
    UPInt Records[0x34];            // 40 parsed format records
    char Buffer[0x208];             // 1e0 inline string storage
    char* pBuffer;                  // 3e8
    UPInt BufferSize;               // 3f0
};

template <typename T1>
UPInt Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1);

// src: PC_PDB_2019 0x142303950
template <>
UPInt Format<unsigned short>(const MsgFormat::Sink& result, const char* fmt, unsigned short const& v1)
{
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}
}
}   // namespace f4m_142303950

// @f4 0x1423039d0
// Scaleform::Format<unsigned short,unsigned short>   sf_msgformat.h:1272
namespace f4m_1423039e0 {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (Scaleform::MsgFormat; layout from its constructor 0x1421b5ae0, only StrSize is read here)
class MsgFormat
{
public:
    // src: PC_PDB_2019 (Scaleform::MsgFormat::Sink, 24 bytes)
    class Sink
    {
    public:
        enum DataType
        {
            tStr,
            tStrDataPtr,
            tDataPtr
        };
        union SinkDataType
        {
            void* pStr;
            struct
            {
                char* pStr;
                UPInt Size;
            } DataPtr;
        };

        DataType Type;          // 00
        SinkDataType SinkData;  // 08
    };

    MsgFormat(const Sink& result);
    virtual ~MsgFormat();

    void Parse(const char* fmt);
    template <typename T> void FormatD1(const T& v);
    void FinishFormatD();

    UPInt GetStrSize() const { return StrSize; }

    unsigned short EscapeChar;      // 08 '%'
    unsigned short Flags;           // 0a
    unsigned int ArgRange;          // 0c
    UPInt StrSize;                  // 10
    UPInt FirstArgNum;              // 18
    UPInt NonPosParamNum;           // 20
    Sink Result;                    // 28
    UPInt Records[0x34];            // 40 parsed format records
    char Buffer[0x208];             // 1e0 inline string storage
    char* pBuffer;                  // 3e8
    UPInt BufferSize;               // 3f0
};

template <typename T1, typename T2>
UPInt Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1, const T2& v2);

// src: PC_PDB_2019 0x1423039e0
template <>
UPInt Format<unsigned short, unsigned short>(const MsgFormat::Sink& result, const char* fmt, unsigned short const& v1, unsigned short const& v2)
{
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}
}
}   // namespace f4m_1423039e0

// @f4 0x1423092b0
// Scaleform::GFx::BuildStringFromRanges   gfx_fontresource.cpp:840
namespace f4m_1423092c0 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void* Alloc(size_t size, size_t align, void* pinfo) = 0;
};

class String
{
public:
    void* pData;
    String();
    void AppendString(const char* putf8str, __int64 utf8StrSz = -1);
    String& operator+=(const char* putf8str) { AppendString(putf8str); return *this; }
};

template <class T>
class Array
{
public:
    T* Data;
    size_t Size;
    size_t Policy;
};

class Formatter
{
public:
    virtual ~Formatter() {}
};

class MsgFormat
{
public:
    class Sink
    {
    public:
        int Type;
        char* pStr;
        size_t Size;

        Sink(char* p, size_t sz) : Type(2), pStr(p), Size(sz) {}
    };

    struct MemoryPool
    {
        MemoryHeap* pHeap;
        uint8_t Buffer[0x200];
        uint8_t* pCur;
        size_t Avail;

        void* Alloc(size_t size, size_t align)
        {
            if (Avail >= size)
            {
                void* p = pCur;
                pCur = reinterpret_cast<uint8_t*>(
                    ((reinterpret_cast<uintptr_t>(pCur) + size - 1) & ~(align - 1)) + align);
                size_t used = static_cast<size_t>(pCur - Buffer);
                Avail = (used < sizeof(Buffer)) ? (sizeof(Buffer) - used) : 0;
                return p;
            }
            if (pHeap)
                return pHeap->Alloc(size, align, 0);
            return reinterpret_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Alloc(size, align, 0);
        }
    };

    uint8_t pad08[1];
    uint8_t DataInd;
    uint8_t pad0A[0x1D6];
    MemoryPool Pool;
    uint8_t pad3F8[0x8];

    MsgFormat(const Sink& s);
    virtual ~MsgFormat();
    void Parse(const char* fmt);
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);
    void FinishFormatD();

    template <typename T>
    void FormatD1(const T& v);

    template <typename T1>
    void FormatD(const T1& v1)
    {
        FormatD1(v1);
        FinishFormatD();
    }

    template <typename T1, typename T2>
    void FormatD(const T1& v1, const T2& v2)
    {
        FormatD1(v1);
        FormatD1(v2);
        FinishFormatD();
    }
};

class LongFormatter : public Formatter
{
public:
    uint8_t pad08[0x58];
    LongFormatter(MsgFormat& f, int v);
};

template <typename T>
struct FmtData
{
    static Formatter* MakeFormatter(MsgFormat& f, const T& v)
    {
        void* p = f.Pool.Alloc(sizeof(LongFormatter), 8);
        return p ? new (p) LongFormatter(f, v) : 0;
    }
};

template <typename T>
void MsgFormat::FormatD1(const T& v)
{
    while (NextFormatter())
        Bind(FmtData<T>::MakeFormatter(*this, v), true);
    ++DataInd;
}

template <typename T1>
void Format(const MsgFormat::Sink& s, const char* fmt, const T1& v1)
{
    MsgFormat f(s);
    f.Parse(fmt);
    f.FormatD(v1);
}

template <typename T1, typename T2>
void Format(const MsgFormat::Sink& s, const char* fmt, const T1& v1, const T2& v2)
{
    MsgFormat f(s);
    f.Parse(fmt);
    f.FormatD(v1, v2);
}

namespace GFx
{
struct GlyphRange
{
    uint16_t start;
    uint16_t end;
};

// src: PC_PDB_2019 0x1423092c0
String BuildStringFromRanges(const Array<GlyphRange>& ranges)
{
    String ret;
    uint16_t start = 0;
    int count = 0;
    bool first = true;
    size_t i = 0;
    char buff[512];

    for (; i < ranges.Size; ++i)
    {
        if (i == 0)
        {
            start = ranges.Data[0].start;
            first = false;
        }
        else
        {
            if (ranges.Data[i].start > ranges.Data[i - 1].end + 1)
            {
                if (start == ranges.Data[i - 1].end)
                    Format(MsgFormat::Sink(buff, 512), "0x{0:x}", start);
                else
                    Format(MsgFormat::Sink(buff, 512), "0x{0:x}-0x{1:x}", start, ranges.Data[i - 1].end);

                if (count != 0)
                    ret += ", ";
                ret += buff;

                if (++count > 4)
                {
                    first = true;
                    break;
                }

                start = ranges.Data[i].start;
                first = false;
            }
        }
    }

    if (!first)
    {
        Format(MsgFormat::Sink(buff, 512), "0x{0:x}-0x{1:x}", start, ranges.Data[ranges.Size - 1].end);
        if (count != 0)
            ret.AppendString(", ");
        ret.AppendString(buff);
    }

    if (i < ranges.Size)
        ret.AppendString(" (truncated)");

    return ret;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423092c0

// @f4 0x14230c660
// Scaleform::GFx::FontData::Read   gfx_fontresource.cpp:228
namespace f4m_14230c670 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on ReadU16 (GFx/GFx_Stream.h:93), ReadU32 (GFx/GFx_Stream.h:95).
// src: PC_PDB_2019 0x14230c670
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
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
class SysAlloc : public SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
template<class A, class B>
class SysAllocBase_SingletonSupport : public B
{
};
}
namespace Scaleform {
struct AllocInfo
{
    AllocInfo(unsigned statId, const char*, unsigned) ;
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
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall Alloc(UPInt size, const AllocInfo& info)                ;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
      void* operator new(UPInt sz, Scaleform::MemoryHeap* heap, int blocktype) { (blocktype); void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*, int) ;
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    template<class R>
    inline const Ptr<C>& operator = (const Ptr<R> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    static void*   Alloc(const void* pheapAddr, UPInt size, const char*, unsigned);
    static void*   Realloc(void* p, UPInt newSize, const char*, unsigned);
    static void Free(void *p);
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
    enum { StatId = SID };
    static void*   Alloc(const void*, UPInt size, const char*, unsigned)
    {
        return Memory::Alloc(size, AllocInfo(StatId, 0, 0));
    }
    static void*   Realloc(void *p, UPInt newSize, const char*, unsigned);
    static void Free(void *p)
    {
        if (p)
            Memory::Free(p);
    }
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T>
class ConstructorCPP
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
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
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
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
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ext\\scaleform_gfx_4328\\Src\\Kernel/SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ext\\scaleform_gfx_4328\\Src\\Kernel/SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ext\\scaleform_gfx_4328\\Src\\Kernel/SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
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
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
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
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    const char* ToCStr() const          { return GetData()->Data; }
    struct NoCaseHashFunctor
    {
    };
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
template<class C>
class IdentityHash
{
};
template<class C>
class FixedSizeHash
{
public:
    static inline UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const UByte* data = (const UByte*) data_in;
        UPInt        h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }
    UPInt operator()(const C& data) const
    {
        unsigned char*  p = (unsigned char*) &data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
private:
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
        inline UPInt GetHash() const            { return HashF()(*pFirst); }
    };
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Add(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Add(e);
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
template<class C, class U, int SID = Stat_Default_Mem, class HashF = IdentityHash<C> >
class HashIdentityLH
    : public HashUncachedLH<C, U, HashF, SID>
{
};
}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline bool IsNormal() const   { return (x2 >= x1) && (y2 >= y1); }
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
};
template <class T>
class RectRef : public Rect<T>, public RefCountBase<Rect<T>, Stat_Default_Mem>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
class Color
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    template <typename T>
    class Matrix3x4Ref: public Matrix3x4<T>, public RefCountBase<Matrix3x4<T>, Stat_Default_Mem>
    {
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
typedef void* ThreadId;
}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
template<class C, int ItemsPerPage>
class PagedItemBuffer
{
};
template<class C, int InternalSize = 2>
class ArrayReserveLH_Mov
{
};
}}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
class FileConstants
{
};
class File : public RefCountBase<File, Stat_Default_Mem>, public FileConstants
{
};
}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
class Palette
{
};
class MappedTextureBase : public NewOverrideBase<StatRender_TextureManager_Mem>
{
};
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
struct ImageFillMode
{
};
}}
namespace Scaleform { namespace Render {
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template<class C> struct NonlocalCloneArg;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class EntryChange;
class EntryChange
{
};
}}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
struct FillStyleType
{
};
struct StrokeStyleType
{
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
    virtual void Rewind() const ;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class MeshCacheItem;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
enum PrimitiveFillType
{
    PrimFill_None,
    PrimFill_Mask,
    PrimFill_SolidColor,
    PrimFill_VColor,
    PrimFill_VColor_EAlpha,
    PrimFill_Texture,
    PrimFill_Texture_EAlpha,
    PrimFill_Texture_VColor,
    PrimFill_Texture_VColor_EAlpha,
    PrimFill_2Texture,
    PrimFill_2Texture_EAlpha,
    PrimFill_UVTexture,
    PrimFill_UVTextureAlpha_VColor,
    PrimFill_UVTextureDFAlpha_VColor,
    PrimFill_Type_Count
};
}}
namespace Scaleform {
template<class U, class Allocator = AllocatorGH<U> >
class StringHash : public Hash<String, U, String::NoCaseHashFunctor, Allocator>
{
};
}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
struct TextureGlyph;
class FontCacheHandleRef
{
    friend class FontCacheHandleManager;
    friend class FontCacheHandle;
    AtomicPtr<FontCacheHandleManager> pManager;
    FontCacheHandle* pFontHandle;
};
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
public:
    enum FontFlags
    {
        FF_Italic               = 0x0001,
        FF_Bold                 = 0x0002,
        FF_BoldItalic           = FF_Bold | FF_Italic,
        FF_Style_Mask           = FF_BoldItalic,
        FF_DeviceFont           = 0x0010,
        FF_NativeHinting        = 0x0020,
        FF_NotResolved          = 0x0040,
        FF_RasterOnly           = 0x0080,
        FF_CodePage_Mask        = 0x0300,
        FF_CodePage_Unicode     = 0x0000,
        FF_CodePage_Ansi        = 0x0100,
        FF_CodePage_ShiftJis    = 0x0200,
        FF_CreateFont_Mask     = FF_Style_Mask | FF_CodePage_Mask,
        FF_GlyphShapesStripped  = 0x1000,
        FF_HasLayout            = 0x2000,
        FF_WideCodes            = 0x4000,
        FF_PixelAligned         = 0x8000,
        FF_DistanceFieldAlpha   = 0x10000
    };
    bool        IsItalic() const            { return (Flags & FF_Italic) != 0; }
    bool        IsBold() const              { return (Flags & FF_Bold) != 0; }
    FontFlags   GetCodePage() const         { return (FontFlags)(Flags & FF_CodePage_Mask); }
    bool        AreWideCodes() const        { return (Flags & FF_WideCodes) != 0; }
protected:
    void    SetItalic(bool v = true)        { (v) ? Flags |= FF_Italic : Flags &= ~FF_Italic; }
    void    SetBold(bool v = true)          { (v) ? Flags |= FF_Bold : Flags &= ~FF_Bold; }
    void    SetCodePage(FontFlags codePage) { Flags = (Flags & ~FF_CodePage_Mask) | (codePage & FF_CodePage_Mask); }
    void    SetGlyphShapesStripped()        { Flags |= FF_GlyphShapesStripped; }
    void    SetHasLayout(bool v = true)     { (v) ? Flags |= FF_HasLayout : Flags &= ~FF_HasLayout; }
    void    SetWideCodes(bool v = true)     { (v) ? Flags |= FF_WideCodes : Flags &= ~FF_WideCodes; }
    void    SetPixelAligned(bool v = true)  { (v) ? Flags |= FF_PixelAligned : Flags &= ~FF_PixelAligned; }
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
    SInt16   LowerCaseTop, UpperCaseTop;
    FontCacheHandleRef  hRef;
};
}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
namespace Text
{
    using Render::Text::WordWrapHelper;
}
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class URLBuilder : public State
{
public:
    friend class LoadStates;
};
class ParseControl : public State
{
};
class FontPackParams : public State
{
};
class ImagePackParamsBase : public State
{
};
class Stream;
class StateBag : public FileTypeConstants
{
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
class Loader : public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ShapeDataBase;
using Render::Font;
class TextureGlyphData : public RefCountBaseNTS<TextureGlyphData, StatMD_Fonts_Mem>
{
};
class FontData : public Font
{
public:
    void            Read(LoadProcess* p, const TagInfo& tagInfo);
private:
    void    ReadCodeTable(Stream* in);
    char*                   Name;
    Ptr<TextureGlyphData>   pTGData;
    ArrayLH<Ptr<ShapeDataBase>, StatMD_Fonts_Mem> Glyphs;
    typedef HashIdentityLH<UInt16, UInt16, StatMD_Fonts_Mem> CodeTableType;
    CodeTableType CodeTable;
    struct AdvanceEntry
    {
        float       Advance;
        SInt16      Left;
        SInt16      Top;
        UInt16      Width;
        UInt16      Height;
    };
    ArrayLH<AdvanceEntry, StatMD_Fonts_Mem>          AdvanceTable;
    struct KerningPair
    {
        UInt16  Char0, Char1;
    };
    HashLH<KerningPair, float, FixedSizeHash<KerningPair>, StatMD_Fonts_Mem>  KerningPairs;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
public:
    inline void LogError(const char* pfmt, ...) const ;
    inline void LogParse(const char* pfmt, ...) const ;
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
    GFx::TagType TagType;
    int     TagOffset;
    int     TagLength;
    int     TagDataOffset;
};
class Stream : public LogBase<Stream>
{
public:
    void            Align()  { UnusedBits = 0; }
    unsigned        ReadUInt(unsigned bitcount);
    inline UByte   ReadU8();
    __forceinline UInt16  ReadU16();
    inline SInt16  ReadS16();
    __forceinline UInt32  ReadU32();
    inline int   Tell();
    int             GetTagEndPosition();
    void            SetPosition(int pos);
    char*           ReadStringWithLength(MemoryHeap* pheap);
    String& GetFileName() {return FileName;}
    void            ReadRect(RectF *pr);
    bool            IsVerboseParse() const;
private:
    Log*            pLog;
    ParseControl*   pParseControl;
    unsigned        ParseFlags;
    Ptr<File>       pInput;
    UByte           CurrentByte;
    UByte           UnusedBits;
    StringDH        FileName;
    enum {
        Stream_TagStackSize = 2,
        Stream_BufferSize   = 512,
    };
    int             TagStack[Stream_TagStackSize];
    unsigned        TagStackEntryCount;
    unsigned        Pos;
    unsigned        DataSize;
    unsigned        FilePos;
    bool            ResyncFile;
    UByte*          pBuffer;
    unsigned        BufferSize;
    UByte           BuiltinBuffer[Stream_BufferSize];
    inline bool  EnsureBufferSize1();
    inline bool  EnsureBufferSize(int size);
    bool            PopulateBuffer(int size);
    bool            PopulateBuffer1();
};
bool    Stream::EnsureBufferSize1()
{
    Align();
    if (((int)DataSize-(int)Pos) < 1)
        return PopulateBuffer1();
    return true;
}
bool    Stream::EnsureBufferSize(int size)
{
    Align();
    if (((int)DataSize-(int)Pos) < size)
        return PopulateBuffer(size);
    return true;
}
UByte       Stream::ReadU8()
{
    EnsureBufferSize1();
    return pBuffer[Pos++];
}
UInt16      Stream::ReadU16()
{
    EnsureBufferSize(sizeof(UInt16));
    UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos+1]<<8));
    Pos += sizeof(UInt16);
    return val;
}
UInt32      Stream::ReadU32()
{
    EnsureBufferSize(sizeof(UInt32));
    UInt32 val = (UInt32(pBuffer[Pos])) | (UInt32(pBuffer[Pos+1])<<8) |
                 (UInt32(pBuffer[Pos+2])<<16) | (UInt32(pBuffer[Pos+3])<<24);
    Pos += sizeof(UInt32);
    return val;
}
SInt16      Stream::ReadS16()
{
    return (SInt16) ReadU16();
}
int         Stream::Tell()
{
    return FilePos - DataSize + Pos;
}
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class ShapeDataBase : public ShapeDataInterface
{
public:
    ShapeDataBase() : Paths(0), Flags(0) {}
    enum EmptyShape { Empty_Shape };
    virtual RectF   GetBoundsLocal() const          ;
    virtual void    SetBoundsLocal(const RectF&)    ;
    virtual RectF   GetRectBoundsLocal() const ;
    virtual void    SetRectBoundsLocal(const RectF&) ;
    void    ComputeBound(RectF* r) const;
    virtual unsigned GetStartingPos() const ;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;
private:
    const UByte*    Paths;
    UByte           Flags;
};
class ConstShapeNoStyles : public ShapeDataBase
{
public:
    virtual unsigned GetFillStyleCount()   const ;
    virtual unsigned GetStrokeStyleCount() const ;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const;
    virtual bool Read(LoadProcess* p, TagType tagType, unsigned lenInBytes, bool withStyle);
};
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
public:
    enum TaskType
    {
        Type_Computation    = 0x00010000,
        Type_IO             = 0x00020000,
        Type_Mask           = 0x00FF0000,
    };
    enum TaskId
    {
        Id_Unknown          = Type_Computation | 1,
        Id_MovieDecoding    = Type_Computation | 2,
        Id_MovieDataLoad    = Type_IO | 1,
        Id_MovieImageLoad   = Type_IO | 2,
        Id_MovieBind        = Type_IO | 3,
    };
protected:
    TaskId               ThisTaskId;
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    UInt32              FileLength;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
struct SWFProcessInfo
{
    GFx::Stream      Stream;
    UInt32           FileEndPos;
    MovieHeaderData  Header;
    UInt16           FileAttributes;
};
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates>         pLoadStates;
};
}}
namespace Scaleform { namespace Render {
namespace JPEG {
struct ExtraData : public RefCountBase<ExtraData, Stat_Default_Mem>
{
};
struct TablesHeader : public ExtraData
{
};
}}}
namespace Scaleform {
namespace GFx {
struct TempBindData;
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        MemoryHeap*         pHeap;
    public:
        MemoryHeap*         GetHeap() const             { return pHeap; }
    };
};
class MovieBindProcess : public LoaderTask
{
};
class ExecuteTag
{
};
}}
namespace Scaleform {
namespace GFx {
class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    typedef MovieDataDef::LoadTaskData LoadTaskData;
private:
    unsigned                ParseFlags;
    Ptr<MovieBindProcess>   pBindProcess;
    Ptr<LoadTaskData>       pLoadData;
    MovieDataDef*           pDataDef_Unsafe;
    SWFProcessInfo          ProcessInfo;
    Ptr<Render::JPEG::TablesHeader> pJpegTables;
    unsigned                LoadFlags;
    TempBindData*           pTempBindData;
    unsigned                ImportDataCount;
    unsigned                ResourceDataCount;
    unsigned                FontDataCount;
    ImportData*          pImportDataLast;
    ImportData*          pImportData;
    ResourceDataNode*    pResourceData;
    ResourceDataNode*    pResourceDataLast;
    FontDataUseNode*     pFontData;
    FontDataUseNode*     pFontDataLast;
    enum LoadStateType
    {
        LS_LoadingRoot      = 0,
        LS_LoadingSprite    = 1,
        LS_LoadState_Count
    };
    LoadStateType           LoadState;
    TimelineIODef*           pTimelineDef;
    typedef ArrayConstPolicy<32, 16, false> SizePolicyType;
    typedef Array<ExecuteTag*, Stat_Default_Mem, SizePolicyType> ExecuteTagArrayType;
    ExecuteTagArrayType     FrameTags[LS_LoadState_Count];
    ExecuteTagArrayType     InitActionTags;
    unsigned                ASInitActionTagsNum;
    Stream*                 pAltStream;
public:
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    inline bool     IsLoadingFontShapes() const         { return 1; }
    MemoryHeap*     GetLoadHeap() const             { return pLoadData->GetHeap(); }
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
void    FontData::Read(LoadProcess* p, const TagInfo& tagInfo)
{
    Stream *    pin = p->GetStream();
    bool        isLoadingFontShapes = p->IsLoadingFontShapes();
    MemoryHeap* pheap = p->GetLoadHeap();
    if (tagInfo.TagType == Tag_DefineFont)
    {
        pin->LogParse("reading DefineFont\n");
        int tableBase = pin->Tell();
        Array<int>    offsets;
        offsets.PushBack(pin->ReadU16());
        pin->LogParse("offset[0] = %d\n", offsets[0]);
        int count = offsets[0] >> 1;
        for (int i = 1; i < count; i++)
        {
            UInt16 off = pin->ReadU16();
            if (off == 0)
            {
                isLoadingFontShapes = false;
                break;
            }
            offsets.PushBack(off);
            pin->LogParse("offset[%d] = %d\n", i, offsets[i]);
        }
        Glyphs.Resize(count);
        if (isLoadingFontShapes)
        {
            for (int i = 0; i < count; i++)
            {
                int newPos = tableBase + offsets[i];
                pin->SetPosition(newPos);
                SPInt shapeDataLen;
                if (i + 1 < count)
                    shapeDataLen = offsets[i + 1] - offsets[i];
                else
                    shapeDataLen = tagInfo.TagDataOffset + tagInfo.TagLength - newPos;
                Ptr<ConstShapeNoStyles> s = *new(pheap,StatMD_ShapeData_Mem) ConstShapeNoStyles;
                s->Read(p, Tag_DefineShape, (unsigned)shapeDataLen, false);
                Glyphs[i] = s;
            }
        }
        else
            SetGlyphShapesStripped();
    }
    else if ((tagInfo.TagType == Tag_DefineFont2) || (tagInfo.TagType == Tag_DefineFont3))
    {
        if (tagInfo.TagType == Tag_DefineFont2)
            pin->LogParse("reading DefineFont2: ");
        else
            pin->LogParse("reading DefineFont3: ");
        bool    hasLayout = (pin->ReadUInt(1) != 0);
        SetHasLayout(hasLayout);
        bool shiftJisFlag        = (pin->ReadUInt(1) != 0);
        bool pixelAlignedChars   = (pin->ReadUInt(1) != 0);
        bool ansiFlag            = (pin->ReadUInt(1) != 0);
        if (shiftJisFlag)  SetCodePage(FF_CodePage_ShiftJis);
        else if (ansiFlag) SetCodePage(FF_CodePage_Ansi);
        else               SetCodePage(FF_CodePage_Unicode);
        SetPixelAligned(pixelAlignedChars);
        bool    wideOffsets = (pin->ReadUInt(1) != 0);
        SetWideCodes(pin->ReadUInt(1) != 0);
        SetItalic(pin->ReadUInt(1) != 0);
        SetBold(pin->ReadUInt(1) != 0);
        UByte   langCode = pin->ReadU8();
        (langCode);
        Name = pin->ReadStringWithLength(p->GetLoadHeap());
        int glyphCount = pin->ReadU16();
        if (pin->IsVerboseParse())
        {
            pin->LogParse("  Name = %s, %d glyphs\n", Name ? Name : "(none)", glyphCount);
            const char* pcodePage = "Unicode";
            if (GetCodePage() == FF_CodePage_ShiftJis)
                pcodePage = "ShiftJIS";
            else if (GetCodePage() == FF_CodePage_Ansi)
                pcodePage = "ANSI";
            pin->LogParse("  HasLayout = %d, CodePage = %s, Italic = %d, Bold = %d\n",
                (int)hasLayout, pcodePage, IsItalic(), IsBold());
            pin->LogParse("  LangCode = %d\n", langCode);
        }
        int tableBase = pin->Tell();
        Array<int>    offsets;
        int fontCodeOffset;
        int offsetsCount = glyphCount;
        if (glyphCount > 0)
        {
            unsigned off0 = (wideOffsets) ? (unsigned)pin->ReadU32() : (unsigned)pin->ReadU16();
            if (off0 == 0)
            {
                isLoadingFontShapes = false;
                offsetsCount = 0;
            }
            else
            {
                offsets.PushBack(off0);
            }
        }
        if (wideOffsets)
        {
            for (int i = 1; i < offsetsCount; i++)
            {
                offsets.PushBack(pin->ReadU32());
            }
            fontCodeOffset = pin->ReadU32();
        }
        else
        {
            for (int i = 1; i < offsetsCount; i++)
            {
                offsets.PushBack(pin->ReadU16());
            }
            fontCodeOffset = pin->ReadU16();
        }
        Glyphs.Resize(glyphCount);
        if (isLoadingFontShapes)
        {
            TagType fontGlyphShapeTag = (tagInfo.TagType == Tag_DefineFont2) ?
                                           Tag_DefineShape2 : tagInfo.TagType;
            if (hasLayout)
            {
                AdvanceTable.Resize(glyphCount);
            }
            for (int i = 0; i < glyphCount; i++)
            {
                int newPos = tableBase + offsets[i];
                pin->SetPosition(newPos);
                SPInt shapeDataLen;
                if (i + 1 < glyphCount)
                    shapeDataLen = offsets[i + 1] - offsets[i];
                else
                    shapeDataLen = fontCodeOffset - offsets[i];
                Ptr<ConstShapeNoStyles> s = *new(pheap,StatMD_Fonts_Mem) ConstShapeNoStyles;
                if (!s->Read(p, fontGlyphShapeTag, (unsigned)shapeDataLen, false))
                {
                    glyphCount = i;
                    AdvanceTable.Resize(i);
                    Glyphs.Resize(i);
                    return;
                }
                Glyphs[i] = s;
                if (hasLayout)
                {
                    RectF bounds;
                    s->ComputeBound(&bounds);
                    AdvanceEntry& ge = AdvanceTable[i];
                    if (bounds.IsNormal())
                    {
                        float left = bounds.x1;
                        float top  = bounds.y1;
                        float w = bounds.Width();
                        float h = bounds.Height();
                        ge.Left    = (SInt16)(left * 20.f);
                        ge.Top     = (SInt16)(top * 20.f);
                        ge.Width   = (UInt16)(w * 20.f);
                        ge.Height  = (UInt16)(h * 20.f);
                    }
                    else
                    {
                        ge.Left  = ge.Top = 0;
                        ge.Width = ge.Height = 0;
                    }
                }
            }
            int currentPosition = pin->Tell();
            if (fontCodeOffset + tableBase != currentPosition)
            {
                return;
            }
        }
        else
        {
            int newPos = tableBase + fontCodeOffset;
            if (newPos >= pin->GetTagEndPosition())
            {
                return;
            }
            pin->SetPosition(newPos);
            SetGlyphShapesStripped();
        }
        ReadCodeTable(pin);
        if (hasLayout)
        {
            float sfactor = (tagInfo.TagType == Tag_DefineFont3)  ? 1.0f / 20.0f : 1.0f;
            Ascent = (float) pin->ReadS16() * sfactor;
            Descent = (float) pin->ReadS16() * sfactor;
            Leading = (float) pin->ReadS16() * sfactor;
            if (pin->IsVerboseParse())
            {
                pin->LogParse("  Ascent = %d, Descent = %d, Leading = %d\n",
                    (int)Ascent, (int)Descent, (int)Leading);
            }
            if (AdvanceTable.GetSize() != Glyphs.GetSize())
                AdvanceTable.Resize(Glyphs.GetSize());
            for (UPInt i = 0, n = AdvanceTable.GetSize(); i < n; i++)
            {
                AdvanceEntry& ge = AdvanceTable[i];
                ge.Advance = (float) pin->ReadU16() * sfactor;
            }
            RectF  dummyRect;
            {for (UPInt i = 0, n = Glyphs.GetSize(); i < n; i++)
            {
                pin->ReadRect(&dummyRect);
            }}
            int kerningCount = pin->ReadU16();
            if (pin->IsVerboseParse())
            {
                pin->LogParse("  KerningCount = %d\n", (int)kerningCount);
            }
            for (int i = 0; i < kerningCount; i++)
            {
                int off = pin->Tell();
                if (off >= tagInfo.TagDataOffset + tagInfo.TagLength)
                {
                    pin->LogError("Corrupted file %s, kerning table of the font '%s' is longer than tagLength.",
                                  pin->GetFileName().ToCStr(), (Name) ? Name : "<noname>");
                    break;
                }
                UInt16  char0, char1;
                if (AreWideCodes())
                {
                    char0 = pin->ReadU16();
                    char1 = pin->ReadU16();
                }
                else
                {
                    char0 = pin->ReadU8();
                    char1 = pin->ReadU8();
                }
                float   adjustment = (float) pin->ReadS16() * sfactor;
                KerningPair k;
                k.Char0 = char0;
                k.Char1 = char1;
                if (pin->IsVerboseParse())
                    pin->LogParse("     Pair: %d - %d,\tadj = %d\n", (int)char0, (int)char1, (int)adjustment);
                KerningPairs.Add(k, adjustment);
            }
        }
        if (!isLoadingFontShapes && AdvanceTable.GetSize() > 0)
        {
            for (UPInt i = 0, n = AdvanceTable.GetSize(); i < n; i++)
            {
                AdvanceEntry& ge = AdvanceTable[i];
                ge.Left = ge.Top = ge.Height = ge.Width = 0;
            }
        }
    }
}
}}
}   // namespace f4m_14230c670

// @f4 0x14230d9a0
// Scaleform::GFx::FontDataCompactedSwf::Read   gfx_fontresource.cpp:1079
namespace f4m_14230d9b0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.cpp, FontDataCompactedSwf::Read (line 1078) and Normalizer (line 925)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// Library templates and inline helpers copied (not #included) from:
//   Src/GFx/GFx_Stream.h (Stream::ReadU8/ReadU16/ReadU32/ReadS16/Tell/EnsureBufferSize/EnsureBufferSize1)
//   Src/Kernel/SF_Array.h (ArrayDefaultPolicy, ArrayDataBase incl. the real Reserve body, ArrayData, ArrayBase, Array)
//   Src/Kernel/SF_Allocator.h (AllocatorBaseGH, ConstructorMov, AllocatorGH), Src/Kernel/SF_Memory.h (Memory)
//   Src/Kernel/SF_String.h (String, DataDesc, the anonymous union and DataDescUnion member for member)
//   Src/Kernel/SF_RefCount.h (RefCountImplCore), Src/Render/Render_Types2D.h (RectData, Rect)
//   Src/GFx/GFx_ShapeSwf.h (ConstShapeNoStyles), Src/Render/Render_ShapeDataDefs.h (ShapePosInfo)
// src: PC_PDB_2019 0x14230d9b0
inline void* operator new(unsigned long long, void* p) { return p; }
inline void operator delete(void*, void*) {}


namespace Scaleform {

typedef unsigned long long UPInt;
typedef long long SPInt;
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned int UInt32;

class MemoryHeap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void* Alloc(UPInt size, const struct AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* memory);
    virtual void v0d();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const void* info);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

// Kernel/SF_String.h:60-184 (union and DataDescUnion copied member for member, SF_String.h:120-127)
class String
{
public:
    struct DataDesc
    {
        UPInt   Size;
        long    RefCount;
        char    Data[1];

        void    Release()
        {
            if ((_InterlockedExchangeAdd(&RefCount, -1) - 1) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };

    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

    String();
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const          { return GetData()->Data; }
};

struct AllocInfo
{
    unsigned StatId;
    inline AllocInfo() : StatId(2) {}
    inline AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
};

// Kernel/SF_Memory.h
class Memory
{
public:
    static inline void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static inline void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static inline void  Free(void* p) { return Scaleform_Memory_pGlobalHeap->Free(p); }
};

// Kernel/SF_Array.h
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }

    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Kernel/SF_Allocator.h
template<int SID>
class AllocatorBaseGH
{
public:
    enum { StatId = SID };
    static void*   Alloc(const void*, UPInt size, const char*, unsigned)
    {
        return Memory::Alloc(size, AllocInfo(StatId, 0, 0));
    }
    static void*   Realloc(void *p, UPInt newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }
    static void Free(void *p)
    {
        if (p)
            Memory::Free(p);
    }
};

template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void Destruct(T* p)
    {
        p->~T();
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() { return true; }
};

template<class T, int SID = 2> struct AllocatorGH : AllocatorBaseGH<SID>, ConstructorMov<T> {};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;
    typedef ArrayDataBase<T, Allocator, SizePolicy>     SelfType;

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

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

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
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, 0, 0);
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, 0, 0);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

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

    T*         Data;
    UPInt      Size;
    SizePolicy Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    typedef ArrayData    <T, Allocator, SizePolicy>     SelfType;

    ArrayData()
        : BaseType() { }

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

    ArrayBase()
        : Data() {}

    UPInt   GetSize()       const       { return Data.Size;  }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};

template<class T, int SID=2, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >       BaseType;
    Array() : BaseType() {}
};

template<class T, int PageShift, int PtrsPerPage, int StatId> class ArrayPagedLH_POD
{
    char data[40];
};

template<class T> class Ptr;

// Kernel/SF_RefCount.h:67-80 (RefCount is volatile in the library, SF_RefCount.h:70)
class RefCountImplCore
{
protected:
    volatile int RefCount;
public:
    inline RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};

namespace Render {

// Render/Render_Types2D.h:335-341, 829-836 (SF_SIMD_ALIGN is __declspec(align(16)), SF_SIMD_SSE.h:27)
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};

template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    Rect() { SetRect(0, 0, 0, 0); }
    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
};
typedef Rect<float> RectF;

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;

    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};

enum ShapePathType
{
    Shape_EndShape = 0,
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_MaxCoord = 6
};

enum PathEdgeType
{
    Edge_EndPath = 0,
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_MaxCoord = 6
};

class Font
{
public:
    virtual ~Font();
    int      RefCount;
    int      pad4;
    float    Ascent, Descent, Leading;
    unsigned Flags;
    char     pad[0x38 - 0x20];

    enum FontFlags
    {
        FF_Italic = 0x0001, FF_Bold = 0x0002,
        FF_CodePage_Mask = 0x0300, FF_CodePage_Unicode = 0x0000, FF_CodePage_Ansi = 0x0100, FF_CodePage_ShiftJis = 0x0200,
        FF_GlyphShapesStripped = 0x1000, FF_HasLayout = 0x2000, FF_WideCodes = 0x4000
    };
    inline bool IsItalic() const { return (Flags & FF_Italic) != 0; }
    inline bool IsBold() const { return (Flags & FF_Bold) != 0; }
    inline FontFlags GetCodePage() const { return (FontFlags)(Flags & FF_CodePage_Mask); }
    inline bool AreWideCodes() const { return (Flags & FF_WideCodes) != 0; }
    inline void SetItalic(bool v = true) { (v) ? Flags |= FF_Italic : Flags &= ~FF_Italic; }
    inline void SetBold(bool v = true) { (v) ? Flags |= FF_Bold : Flags &= ~FF_Bold; }
    inline void SetCodePage(FontFlags codePage) { Flags = (Flags & ~FF_CodePage_Mask) | (codePage & FF_CodePage_Mask); }
    inline void SetGlyphShapesStripped() { Flags |= FF_GlyphShapesStripped; }
    inline void SetHasLayout(bool v = true) { (v) ? Flags |= FF_HasLayout : Flags &= ~FF_HasLayout; }
    inline void SetWideCodes(bool v = true) { (v) ? Flags |= FF_WideCodes : Flags &= ~FF_WideCodes; }
};

class ShapeDataInterface : public RefCountImplCore
{
public:
    virtual unsigned GetFillStyleCount() const = 0;
};

}

namespace GFx {

enum TagType { Tag_DefineShape2 = 22, Tag_DefineFont2 = 48, Tag_DefineFont3 = 75 };

struct TagInfo
{
    TagType TagType;
    int     TagOffset;
    int     TagLength;
    int     TagDataOffset;
};

class Stream;

template<class T> class LogBase
{
public:
    void LogParse(const char* pfmt, ...) const;
};

class Stream : public LogBase<Stream>
{
public:
    char     pad0[0x29];
    UByte    UnusedBits;
    char     pad1[0x4c - 0x2a];
    unsigned Pos;
    unsigned DataSize;
    unsigned FilePos;
    bool     ResyncFile;
    UByte*   pBuffer;
    unsigned BufferSize;

    unsigned ReadUInt(unsigned bitcount);
    bool ReadStringWithLength(String* pstr);
    bool IsVerboseParse() const;
    int  GetTagEndPosition();
    void SetPosition(int pos);
    void ReadRect(Render::RectF* prect);
private:
    bool PopulateBuffer(int size);     // private in the library (GFx_Stream.h)
    bool PopulateBuffer1();
public:

    inline void Align() { UnusedBits = 0; }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:221 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline bool EnsureBufferSize1()
    {
        Align();
        if (((int)DataSize-(int)Pos) < 1)
            return PopulateBuffer1();
        return true;
    }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:223 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline bool EnsureBufferSize(int size)
    {
        Align();
        if (((int)DataSize-(int)Pos) < size)
            return PopulateBuffer(size);
        return true;
    }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:91 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline UByte ReadU8()
    {
        EnsureBufferSize1();
        return pBuffer[Pos++];
    }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:93 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline UInt16 ReadU16()
    {
        EnsureBufferSize(sizeof(UInt16));
        UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos+1]<<8));
        Pos += sizeof(UInt16);
        return val;
    }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:95 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline UInt32 ReadU32()
    {
        EnsureBufferSize(sizeof(UInt32));
        UInt32 val = (UInt32(pBuffer[Pos])) | (UInt32(pBuffer[Pos+1])<<8) |
                     (UInt32(pBuffer[Pos+2])<<16) | (UInt32(pBuffer[Pos+3])<<24);
        Pos += sizeof(UInt32);
        return val;
    }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:94 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline SInt16 ReadS16() { return (SInt16) ReadU16(); }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:107 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline int Tell() { return FilePos - DataSize + Pos; }
};

class LoadProcess;

class PathAllocator
{
public:
    char pad[0x18];
    PathAllocator(unsigned pageSize = 8192);
    ~PathAllocator();
    void Clear();
};

class ShapeDataBase : public Render::ShapeDataInterface
{
public:
    const UByte* Paths;
    UByte        Flags;
    inline ShapeDataBase() : Paths(0), Flags(0) {}
    virtual unsigned GetStartingPos() const { return 0; }
    virtual Render::ShapePathType ReadPathInfo(Render::ShapePosInfo* pos, float* coord, unsigned* styles) const;
    virtual Render::PathEdgeType ReadEdge(Render::ShapePosInfo* pos, float* coord) const;
    virtual bool Read(LoadProcess* p, TagType tagType, unsigned lenInBytes, bool withStyle) = 0;
};

class ConstShapeNoStyles : public ShapeDataBase
{
public:
    inline ConstShapeNoStyles() {}
    virtual unsigned GetFillStyleCount() const { return 0; }
    virtual bool Read(LoadProcess* p, TagType tagType, unsigned lenInBytes, bool withStyle);
};

class FontCompactorParams
{
public:
    char     pad[0x18];
    unsigned NominalSize;
    bool     MergeContours;
    inline unsigned GetNominalSize() const { return NominalSize; }
    inline bool NeedMergeContours() const { return MergeContours; }
};

struct LoadStatesInner { char pad[0x40]; FontCompactorParams* pFontCompactorParams; };
struct LoadStates { char pad[0x10]; LoadStatesInner* pInner; };

class LoadProcess
{
public:
    char        pad0[0x18];
    LoadStates* pLoadStates;
    char        pad1[0x50 - 0x20];
    char        ProcessInfoStream[0x418 - 0x50];
    Stream*     pAltStream;

    inline Stream* GetStream() { return pAltStream ? pAltStream : (Stream*)ProcessInfoStream; }
    inline bool IsLoadingFontShapes() const { return true; }
    inline LoadStates* GetLoadStates() const { return pLoadStates; }
};

class FontCompactor
{
public:
    void* body[33];   // 0x108 bytes after the vtable pointer; pointer-typed so the object is not a /GS buffer
    typedef ArrayPagedLH_POD<UByte, 12, 256, 261> ContainerType;
    FontCompactor(ContainerType& data);
    virtual ~FontCompactor();
    void StartFont(const char* name, unsigned flags, unsigned nominalSize, int ascent, int descent, int leading);
    void StartGlyph();
    void MoveTo(SInt16 x, SInt16 y);
    void LineTo(SInt16 x, SInt16 y);
    void QuadTo(SInt16 cx, SInt16 cy, SInt16 ax, SInt16 ay);
    void EndGlyph(bool mergeContours);
    void AssignGlyphCode(unsigned glyphIndex, unsigned glyphCode);
    void AssignGlyphAdvance(unsigned glyphIndex, int advanceX);
    void AddKerningPair(unsigned char1, unsigned char2, int adjustment);
    void UpdateMetrics(int ascent, int descent, int leading);
    void EndFont();
};

template<class ContainerType> class CompactedFont
{
public:
    char data[88];
    unsigned AcquireFont(unsigned startPos);
};

struct Normalizer
{
    enum { FontHeight = 1024 };
    inline Normalizer(unsigned nominalSize) : NominalSize(nominalSize) {}
    template<typename T>
    inline T denorm(T v) const { return v * T(NominalSize) / FontHeight; }
    unsigned NominalSize;
};

class FontDataCompactedSwf : public Render::Font
{
public:
    typedef ArrayPagedLH_POD<UByte, 12, 256, 261> ContainerType;
    ContainerType Container;
    CompactedFont<ContainerType> CompactedFontValue;
    unsigned NumGlyphs;

    void Read(LoadProcess* p, const TagInfo& tagInfo);
};

void FontDataCompactedSwf::Read(LoadProcess* p, const TagInfo& tagInfo)
{
    Stream * pin = p->GetStream();
    bool        isLoadingFontShapes = p->IsLoadingFontShapes();

    if ((tagInfo.TagType == Tag_DefineFont2) || (tagInfo.TagType == Tag_DefineFont3))
    {
        unsigned nominalSize = p->GetLoadStates()->pInner->pFontCompactorParams->GetNominalSize();
        bool mergeContours = p->GetLoadStates()->pInner->pFontCompactorParams->NeedMergeContours();
        FontCompactor compactor(Container);

        if (tagInfo.TagType == Tag_DefineFont2)
            pin->LogParse("reading DefineFont2: ");
        else
            pin->LogParse("reading DefineFont3: ");

        bool    hasLayout = (pin->ReadUInt(1) != 0);
        SetHasLayout(hasLayout);

        bool shiftJisFlag        = (pin->ReadUInt(1) != 0);
        bool pixelAlignedChars   = (pin->ReadUInt(1) != 0);
        bool ansiFlag            = (pin->ReadUInt(1) != 0);

        if (shiftJisFlag)  SetCodePage(FF_CodePage_ShiftJis);
        else if (ansiFlag) SetCodePage(FF_CodePage_Ansi);
        else               SetCodePage(FF_CodePage_Unicode);

        (void)pixelAlignedChars;

        bool    wideOffsets = (pin->ReadUInt(1) != 0);
        SetWideCodes(pin->ReadUInt(1) != 0);
        SetItalic(pin->ReadUInt(1) != 0);
        SetBold(pin->ReadUInt(1) != 0);
        UByte   langCode = pin->ReadU8();

        String name;
        pin->ReadStringWithLength(&name);

        NumGlyphs = pin->ReadU16();

        if (pin->IsVerboseParse())
        {
            pin->LogParse("  Name = %s, %d glyphs\n", name.ToCStr() ? name.ToCStr() : "(none)", NumGlyphs);

            const char* pcodePage = "Unicode";
            if (GetCodePage() == FF_CodePage_ShiftJis)
                pcodePage = "ShiftJIS";
            else if (GetCodePage() == FF_CodePage_Ansi)
                pcodePage = "ANSI";

            pin->LogParse("  HasLayout = %d, CodePage = %s, Italic = %d, Bold = %d\n",
                (int)hasLayout, pcodePage, IsItalic(), IsBold());
            pin->LogParse("  LangCode = %d\n", langCode);
        }

        int tableBase = pin->Tell();

        Array<int>    offsets;
        int fontCodeOffset;

        int offsetsCount = NumGlyphs;
        if (NumGlyphs > 0)
        {
            unsigned off0 = (wideOffsets) ? (unsigned)pin->ReadU32() : (unsigned)pin->ReadU16();
            if (off0 == 0)
            {
                isLoadingFontShapes = false;
                offsetsCount = 0;
            }
            else
                offsets.PushBack(off0);
        }
        if (wideOffsets)
        {
            for (int i = 1; i < offsetsCount; i++)
            {
                offsets.PushBack(pin->ReadU32());
            }
            fontCodeOffset = pin->ReadU32();
        }
        else
        {
            for (int i = 1; i < offsetsCount; i++)
            {
                offsets.PushBack(pin->ReadU16());
            }
            fontCodeOffset = pin->ReadU16();
        }

        compactor.StartFont(name.ToCStr(), Flags, nominalSize, 0, 0, 0);
        Normalizer n(nominalSize);

        if (isLoadingFontShapes)
        {
            TagType fontGlyphShapeTag = (tagInfo.TagType == Tag_DefineFont2) ?
                                            Tag_DefineShape2 : tagInfo.TagType;

            AllocInfo allocInfo(0x102, 0, 0);
            void* pmem = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(PathAllocator), &allocInfo);
            PathAllocator* ppathAllocator = pmem ? new (pmem) PathAllocator : 0;

            for (unsigned i = 0; i < NumGlyphs; i++)
            {
                int newPos = tableBase + offsets[i];
                pin->SetPosition(newPos);

                SPInt shapeDataLen;
                if (i + 1 < NumGlyphs)
                    shapeDataLen = offsets[i + 1] - offsets[i];
                else
                    shapeDataLen = fontCodeOffset - offsets[i];

                compactor.StartGlyph();
                ConstShapeNoStyles s;

                s.Read((LoadProcess*)p, fontGlyphShapeTag, (unsigned)shapeDataLen, false);

                Render::ShapePosInfo pos(s.GetStartingPos());
                Render::ShapePathType pathType;
                float coord[Render::Edge_MaxCoord];
                unsigned styles[3];

                while((pathType = s.ReadPathInfo(&pos, coord, styles)) != Render::Shape_EndShape)
                {
                    if (pathType == Render::Shape_NewLayer)
                        continue;

                    compactor.MoveTo((SInt16)n.denorm(coord[0]),(SInt16)n.denorm(coord[1]));

                    Render::PathEdgeType edgeType;
                    while((edgeType = s.ReadEdge(&pos, coord)) != Render::Edge_EndPath)
                    {
                        if(edgeType == Render::Edge_LineTo)
                        {
                            compactor.LineTo((SInt16)n.denorm(coord[0]),(SInt16)n.denorm(coord[1]));
                        }
                        else if(edgeType == Render::Edge_QuadTo)
                        {
                            compactor.QuadTo((SInt16)n.denorm(coord[0]),(SInt16)n.denorm(coord[1]),
                                (SInt16)n.denorm(coord[2]),(SInt16)n.denorm(coord[3]));
                        }
                    }
                }

                compactor.EndGlyph(mergeContours);

                ppathAllocator->Clear();
            }

            if (ppathAllocator)
            {
                ppathAllocator->~PathAllocator();
                Scaleform_Memory_pGlobalHeap->Free(ppathAllocator);
            }

            int currentPosition = pin->Tell();
            if (fontCodeOffset + tableBase != currentPosition)
            {
                return;
            }
        }
        else
        {
            int newPos = tableBase + fontCodeOffset;
            if (newPos >= pin->GetTagEndPosition())
            {
                return;
            }

            pin->SetPosition(newPos);
            SetGlyphShapesStripped();
        }

        pin->LogParse("reading code table at offset %d\n", pin->Tell());

        if (AreWideCodes())
        {
            for (UPInt i = 0, n = NumGlyphs; i < n; i++)
                compactor.AssignGlyphCode((unsigned)i, pin->ReadU16());
        }
        else
        {
            for (UPInt i = 0, n = NumGlyphs; i < n; i++)
                compactor.AssignGlyphCode((unsigned)i, pin->ReadU8());
        }

        if (hasLayout)
        {
            float sfactor = (tagInfo.TagType == Tag_DefineFont3) ? 1.0f / 20.0f : 1.0f;

            Ascent = (float) pin->ReadS16() * sfactor;
            Descent = (float) pin->ReadS16() * sfactor;
            Leading = (float) pin->ReadS16() * sfactor;

            compactor.UpdateMetrics(n.denorm((int)Ascent),n.denorm((int)Descent),n.denorm((int)Leading));

            if (pin->IsVerboseParse())
            {
                pin->LogParse("  Ascent = %d, Descent = %d, Leading = %d\n",
                    (int)Ascent, (int)Descent, (int)Leading);
            }

            for (UPInt i = 0, k = NumGlyphs; i < k; i++)
                compactor.AssignGlyphAdvance((unsigned)i,n.denorm((int)(pin->ReadU16() * sfactor)));

            Render::RectF  dummyRect;
            {for (UPInt i = 0, k = NumGlyphs; i < k; i++)
            {
                pin->ReadRect(&dummyRect);
            }}

            int kerningCount = pin->ReadU16();
            if (pin->IsVerboseParse())
            {
                pin->LogParse("  KerningCount = %d\n", (int)kerningCount);
            }
            {for (int i = 0; i < kerningCount; i++)
            {
                UInt16  char0, char1;
                if (AreWideCodes())
                {
                    char0 = pin->ReadU16();
                    char1 = pin->ReadU16();
                }
                else
                {
                    char0 = pin->ReadU8();
                    char1 = pin->ReadU8();
                }
                float   adjustment = (float) pin->ReadS16() * sfactor;

                if (pin->IsVerboseParse())
                    pin->LogParse("     Pair: %d - %d,\tadj = %d\n", (int)char0, (int)char1, (int)adjustment);

                compactor.AddKerningPair(char0, char1, n.denorm((int)adjustment));
            }}
        }
        compactor.EndFont();
        CompactedFontValue.AcquireFont(0);
    }
}

}}
}   // namespace f4m_14230d9b0

// @f4 0x142311430
// Scaleform::GFx::TextureGlyphData::WipeTextureGlyphs   gfx_fontresource.cpp:84
namespace f4m_142311440 {
// Scaleform::Render::TextureGlyph vftable (no symbol-map name)
extern const void* const DAT_142eba348[];

#define SF_NOVTABLE __declspec(novtable)

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        void operator=(const RefCountImplCore&) {}

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        const Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        C* pObject;
    };

    template <class T, int SID>
    class AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        T& operator[](UPInt index) { return Data.Data[index]; }

        ArrayData<T, Allocator, SizePolicy> Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<T, AllocatorLH<T, SID>, SizePolicy>
    {
    };

    namespace Render
    {
        class Image
        {
        public:
            virtual void vf00();
            virtual void AddRef();
            virtual void Release();
        };

        template <class T>
        class __declspec(align(16)) RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T v) { SetRect(v, v, v, v); }
            void SetRect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
            const Rect& operator=(const Rect& r) { this->SetRect(r.x1, r.y1, r.x2, r.y2); return *this; }
        };

        template <class T>
        class Point
        {
        public:
            Point() {}
            const Point& operator=(const Point& p) { SetPoint(p.x, p.y); return *this; }
            void SetPoint(T x0, T y0) { x = x0; y = y0; }

            T x, y;
        };

        // The game's TextureGlyph vftable (DAT_142eba348) has no symbol-map name, so the ctor stores it by hand.
        class SF_NOVTABLE TextureGlyph : public RefCountBase<TextureGlyph, 2>
        {
        public:
            TextureGlyph() : UvBounds(0.0f), BindIndex(~0u) { *reinterpret_cast<const void* const**>(this) = DAT_142eba348; }

            Ptr<Image> pImage;
            Rect<float> UvBounds;
            Point<float> UvOrigin;
            unsigned BindIndex;
        };
    }

    namespace GFx
    {
        class TextureGlyphData
        {
        public:
            void WipeTextureGlyphs();

            void* vptr00;
            int RefCount;
            int unk0C;
            void* PackTextureConfig[2];
            ArrayLH<Render::TextureGlyph, 261> TextureGlyphs;
        };

        // src: PC_PDB_2019 0x142311440
        void TextureGlyphData::WipeTextureGlyphs()
        {
            Render::TextureGlyph defaultTg;
            for (UPInt i = 0, n = TextureGlyphs.GetSize(); i < n; i++)
            {
                TextureGlyphs[i] = defaultTg;
            }
        }
    }
}
}   // namespace f4m_142311440
