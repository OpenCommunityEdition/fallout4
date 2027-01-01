#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <string.h>
#include <math.h>
#include <new>
#include <stdlib.h>

// @f4 0x1420516b0
// Scaleform::AsString<long>   sf_msgformat.h:1768
namespace f4m_1420516c0 {
extern const char DAT_142eb4314[];
namespace Scaleform {
class String {
    void* data;
public:
    String();
    String(const String&);
    ~String();
};
class MsgFormat {
public:
    class Sink {
        int type;
        String* output;
        size_t capacity;
    public:
        Sink(String& string) : type(0), output(&string) {}
    };
    MsgFormat(const Sink&);
    virtual ~MsgFormat();
    void Parse(const char*);
    template<class T> void FormatD1(const T&);
    void FinishFormatD();
    void* output;
    size_t resultSize;
    char formatStorage[0x3e8];
};
// src: PC_PDB_2019 0x1420516c0
template<class T> String AsString(const T& value) {
    String result;
    MsgFormat format(result);
    format.Parse(DAT_142eb4314);
    format.FormatD1(value);
    format.FinishFormatD();
    return result;
}
template String AsString<long>(const long&);
}
}   // namespace f4m_1420516c0

// @f4 0x1420517f0
// Scaleform::AsString<double>   sf_msgformat.h:1768
namespace f4m_142051800 {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

class String
{
public:
    String();

    UPInt HeapTypeBits;
};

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

        Sink(String& str) : Type(tStr) { SinkData.pStr = &str; }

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


// "{0}"
extern const char DAT_142eb4314[];

template <typename T> String AsString(const T& v);

// src: PC_PDB_2019 0x142051800
template <> String AsString<double>(const double& v)
{
    String result;
    MsgFormat parsed(result);
    parsed.Parse(DAT_142eb4314);
    parsed.FormatD1(v);
    parsed.FinishFormatD();
    return result;
}

}  // namespace Scaleform
}   // namespace f4m_142051800

// @f4 0x14205fb70
// Scaleform::GFx::AS3::VM::Error::Error   as3_vm.cpp:6038
namespace f4m_14205fb80 {
// src: PC_PDB_2019 0x14205fb80 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, union, member, method and enumerator names, layouts, virtual slots, template
// arguments)
namespace Scaleform
{
    class MemoryHeap
    {
    public:
        // src: PDB 1.10.155 (Free, slot 12); the slots before it are named by their vtable offsets
        virtual ~MemoryHeap();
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
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    class StringBuffer;

    // src: PDB 1.10.155 (members, the nested DataDesc with its members, GetSize and Release, constructor, destructor,
    // GetData, ToCStr, GetSize): the descriptor's address with two flag bits below it, and the size's top bit a flag
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 GetSize() const { return Size & 0x7fffffffffffffffull; }

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Memory::Free(this);
            }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (members, the nested Sink with its DataType, SinkDataType and StrDataType, constructor,
    // destructor in slot 0, Parse, FormatD1, FinishFormatD, GetStrSize); the ranges this function does not touch are
    // gaps
    class MsgFormat
    {
    public:
        class Sink
        {
        public:
            enum DataType
            {
                tStr = 0
            };

            struct StrDataType
            {
                const char* pStr;
                unsigned __int64 Size;
            };

            union SinkDataType
            {
                SinkDataType(String& target) : pStr(&target) {}

                String* pStr;
                StringBuffer* pStrBuffer;
                StrDataType DataPtr;
            };

            Sink(String& target) : Type(tStr), SinkData(target) {}

        private:
            DataType Type;
            SinkDataType SinkData;
        };

        MsgFormat(const Sink& output);
        virtual ~MsgFormat();

        void Parse(const char* pattern);
        template <typename Argument>
        void FormatD1(const Argument& value);
        void FinishFormatD();

        unsigned __int64 GetStrSize() const { return StrSize; }

    private:
        uint8_t unknown008[0x8];
        unsigned __int64 StrSize;
        uint8_t unknown018[0x3e0];
    };

    // src: PDB 1.10.155 (Format<int> and its parameters): one value formatted into the sink's string
    template <typename First>
    inline unsigned __int64 Format(const MsgFormat::Sink& output, const char* pattern, const First& first)
    {
        MsgFormat parsed(output);

        parsed.Parse(pattern);
        parsed.FormatD1(first);
        parsed.FinishFormatD();
        return parsed.GetStrSize();
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
            uint8_t unknown01c[0xc];
        };

        // src: PDB 1.10.155 (member, constructors, destructor, the assignment, AssignNode)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ASString(const ASString& source) : pNode(source.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& source) { AssignNode(source.pNode); }

            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }

        private:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode, CreateStringNode, CreateString); the range this function
        // does not touch is a gap
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            ASStringNode* CreateStringNode(const char* text, unsigned __int64 length);

            ASString CreateString(const String& text) { return ASString(CreateStringNode(text.ToCStr(), text.GetSize())); }

        private:
            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (member, CreateString, CreateEmptyString); the builtin strings' range is a gap here
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const String& text) const { return pStringManager->CreateString(text); }
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

        private:
            uint8_t unknown000[0x208];
            ASStringManager* pStringManager;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, GetStringManager, ErrorID, the nested Error with its members and constructor);
            // the range this function does not touch is a gap
            class VM
            {
            public:
                enum ErrorID
                {
                    eNotImplementedError = 1001
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                private:
                    ErrorID ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }

            private:
                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // An error of the given number, its message the number alone ("Error #<n>").
            VM::Error::Error(VM::ErrorID id, VM& vm) : ID(id), Message(vm.GetStringManager().CreateEmptyString())
            {
                String fullMsg;
                const int ind = (int)id;

                Format(fullMsg, "Error #{0}", ind);

                Message = vm.GetStringManager().CreateString(fullMsg);
            }
        }
    }
}
}   // namespace f4m_14205fb80

// @f4 0x142072360
// Scaleform::operator<<   as3_aotc2.cpp:95
namespace f4m_142072370 {
// src: PC_PDB_2019 0x142072370 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, member, method, enumeration, enumerator and parameter names, layouts, base
// classes, template arguments, the formatter's local parsed_format)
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

    // src: PDB 1.10.155 (struct, T, ExchangeAdd_NoSync)
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef long T;

        static T ExchangeAdd_NoSync(volatile T* target, T amount) { return _InterlockedExchangeAdd(target, amount); }
    };

    // src: PDB 1.10.155 (class, C2T_union with its members, ExchangeAdd_NoSync): the value passes through a union of
    // the class and the raw type
    template <class Counted>
    class AtomicOps
    {
        union C2T_union
        {
            Counted c;
            AtomicOpsRaw_4ByteImpl::T t;
        };

    public:
        static Counted ExchangeAdd_NoSync(volatile Counted* target, Counted amount)
        {
            C2T_union u;
            u.c = amount;
            u.t = AtomicOpsRaw_4ByteImpl::ExchangeAdd_NoSync(target, u.t);
            return u.c;
        }
    };

    class StringBuffer;

    // src: PDB 1.10.155 (members with their union, DataDesc with its members, Release, GetLengthFlagBit and GetSize,
    // HeapType with its enumerators, InitStruct with its slots, the constructor, the destructor, GetData, ToCStr,
    // GetSize): a counted UTF-8 string; the low bits of the data pointer hold the heap type
    class String
    {
    public:
        struct DataDesc
        {
            // the last user frees the data
            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                {
                    Memory::Free(this);
                }
            }

            // the top bit of Size says whether the length equals the size
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct InitStruct
        {
            virtual ~InitStruct();
            virtual void InitString(char*, unsigned __int64) const = 0;
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask)); }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (AppendString)
    class StringBuffer
    {
    public:
        void AppendString(const char*, __int64 = -1);
    };

    // src: PDB 1.10.155 (base, members, Sink with its DataType, StrDataType, SinkDataType and constructor, the
    // constructor, the destructor, Parse, FormatD1, FinishFormatD, GetStrSize): a formatter writing to a sink
    class MsgFormat : private String::InitStruct
    {
    public:
        class Sink
        {
        public:
            Sink(String& text) : Type(tStr), SinkData(text) {}

        private:
            enum DataType
            {
                tStr,
                tStrBuffer,
                tDataPtr
            };

            struct StrDataType
            {
                const char* pStr;
                unsigned __int64 Size;
            };

            union SinkDataType
            {
                SinkDataType(String& text) : pStr(&text) {}

                String* pStr;
                StringBuffer* pStrBuffer;
                StrDataType DataPtr;
            };

            DataType Type;
            SinkDataType SinkData;
        };

        MsgFormat(const Sink&);
        virtual ~MsgFormat();

        void Parse(const char*);
        template <typename T> void FormatD1(const T&);
        void FinishFormatD();
        unsigned __int64 GetStrSize() const { return StrSize; }

    private:
        void InitString(char*, unsigned __int64) const;

        uint8_t unknown008[0x8];
        unsigned __int64 StrSize;
        uint8_t unknown018[0x3e0];
    };

    // src: PDB 1.10.155 (function name, parameters, the local parsed_format)
    template <typename Argument>
    inline unsigned __int64 Format(const MsgFormat::Sink& result, const char* fmt, const Argument& v1)
    {
        MsgFormat parsed_format(result);
        parsed_format.Parse(fmt);
        parsed_format.FormatD1(v1);
        parsed_format.FinishFormatD();
        return parsed_format.GetStrSize();
    }

    // src: PDB 1.10.155 (function name, parameter)
    template <typename T>
    String AsString(const T& v)
    {
        String text;
        Format(text, "{0}", v);
        return text;
    }

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            uint8_t unknown010[0x8];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member, ToCStr, GetSize)
        class ASConstString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned __int64 GetSize() const { return pNode->Size; }

        protected:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, the constructor from a node, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                node->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (class, members, the kinds and the kind mask, Extra with its member, V1U with the members
            // used here, V2U, VStruct and VU with their members, GetKind, AsBool, AsInt, AsUInt, AsNumber, AsString): an
            // ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kString = 10
                };

                enum
                {
                    kindMask = 0x1F
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }

                bool AsBool() const { return value.VS._1.VBool; }
                long AsInt() const { return value.VS._1.VInt; }
                unsigned long AsUInt() const { return value.VS._1.VUInt; }
                double AsNumber() const { return value.VNumber; }
                ASString AsString() const { return ASString(value.VS._1.VStr); }

            private:
                unsigned long Flags;
                Extra Bonus;
                VU value;
            };
        }
    }

    inline StringBuffer& operator<<(StringBuffer& buffer, const char* text)
    {
        buffer.AppendString(text);
        return buffer;
    }

    inline StringBuffer& operator<<(StringBuffer& buffer, const String& text)
    {
        buffer.AppendString(text.ToCStr(), text.GetSize());
        return buffer;
    }

    inline StringBuffer& operator<<(StringBuffer& buffer, const GFx::ASString& text)
    {
        buffer.AppendString(text.ToCStr(), text.GetSize());
        return buffer;
    }

    // Appends v to sb as text: booleans as true or false, numbers formatted, strings as they are; other kinds add
    // nothing.
    StringBuffer& operator<<(StringBuffer& sb, const GFx::AS3::Value& v)
    {
        using GFx::AS3::Value;

        switch (v.GetKind())
        {
        case Value::kBoolean:
            sb << (v.AsBool() ? "true" : "false");
            break;
        case Value::kInt:
            sb << AsString(v.AsInt());
            break;
        case Value::kUInt:
            sb << AsString(v.AsUInt());
            break;
        case Value::kNumber:
            sb << AsString(v.AsNumber());
            break;
        case Value::kString:
            sb << v.AsString();
            break;
        default:
            break;
        }

        return sb;
    }
}
}   // namespace f4m_142072370

// @f4 0x142072620
// Scaleform::operator<<   as3_aotc2.cpp:25
namespace f4m_142072630 {
namespace Scaleform
{

class String
{
public:
    const char* pData;
    int64_t     length;
};

class StringBuffer
{
public:
    void AppendString(const char* pstr, int64_t length);
};

extern void* DAT_142eaf310;

class Formatter
{
public:
    virtual ~Formatter();
    virtual void Convert();

private:
    void* reserved0;
    void* reserved8;
};

class LongFormatter : public Formatter
{
public:
    LongFormatter(int value);
    virtual void Convert();

    void* vtable;
    char  text[0x40];

    void Scaleform_LongFormatter_GetResult(String* result);
};

} // namespace Scaleform

void* Scaleform_op_shift_left(Scaleform::StringBuffer* buffer, int value)
{
    Scaleform::LongFormatter formatter(value);
    formatter.Convert();

    Scaleform::String result;
    formatter.Scaleform_LongFormatter_GetResult(&result);

    buffer->AppendString(result.pData, result.length);
    formatter.vtable = &Scaleform::DAT_142eaf310;
    return buffer;
}
}   // namespace f4m_142072630

// @f4 0x142080850
// Scaleform::GFx::AS3::AsString   as3_asstring.cpp:105
namespace f4m_142080860 {
// src: PC_PDB_2019 0x142080860 (function name, parameter names, the locals r and result)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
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
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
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

    // src: PDB 1.10.155 (structs AtomicOpsRawBase, AtomicOpsRaw_4ByteImpl, AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>,
    // AtomicOpsRaw<4> and the class template AtomicOps with its ExchangeAdd_NoSync); the raw layers are the library's
    // atomic back ends, written with the intrinsic at the lowest level
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        static long ExchangeAdd_NoSync(volatile long* target, long delta) { return _InterlockedExchangeAdd(target, delta); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class T>
    class AtomicOps
    {
    public:
        typedef AtomicOpsRaw<sizeof(T)> Raw;

        union ValueAndRaw
        {
            T asValue;
            long asRaw;
        };

        static T ExchangeAdd_NoSync(volatile T* target, T delta)
        {
            ValueAndRaw amount;

            amount.asValue = delta;
            amount.asRaw = Raw::ExchangeAdd_NoSync(target, amount.asRaw);
            return amount.asValue;
        }
    };

    // src: PDB 1.10.155 (function name): the C string length through the runtime's strlen
    inline unsigned __int64 SFstrlen(const char* text)
    {
        return strlen(text);
    }

    // src: PDB 1.10.155 (class, struct DataDesc with Release, GetLengthFlagBit and GetSize, the member union, the
    // constructors, the destructor, GetData, the conversion to a C string, ToCStr, GetSize, the struct InitStruct, the
    // heap type enumeration)
    class String
    {
    protected:
        struct DataDesc
        {
            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }

            // the length flag is the top bit of the size (a literal shift, the PDB lacks the enumerator)
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };

        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        // the descriptor with the heap type bits cleared
        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return word.pData;
        }

    public:
        struct InitStruct
        {
            virtual ~InitStruct();
            virtual void InitString(char*, unsigned __int64) const = 0;
        };

        String();
        String(const char* first, const char* second, const char* third = 0);
        ~String() { GetData()->Release(); }

        operator const char*() const { return GetData()->Data; }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }
    };

    class StringBuffer;

    // src: PDB 1.10.155 (class, base InitStruct, the nested Sink with its DataType and SinkDataType, the constructor from a
    // sink, the destructor, InitString, Parse, FormatD1, FinishFormatD, GetStrSize, the member StrSize); the members between
    // are gaps
    class MsgFormat : private String::InitStruct
    {
    public:
        class Sink
        {
        public:
            enum DataType
            {
                tStr = 0,
                tStrBuffer = 1,
                tDataPtr = 2
            };

            union SinkDataType
            {
                SinkDataType(String& text) : pStr(&text) {}

                String* pStr;
                StringBuffer* pStrBuffer;
                unsigned char unknown000[0x10];
            };

            Sink(String& text) : Type(tStr), SinkData(text) {}

            DataType Type;
            SinkDataType SinkData;
        };

        MsgFormat(const Sink& out);
        virtual ~MsgFormat();
        virtual void InitString(char*, unsigned __int64) const;

        void Parse(const char* pattern);

        template <class Datum>
        void FormatD1(const Datum& arg);

        void FinishFormatD();

        unsigned __int64 GetStrSize() const { return StrSize; }

    private:
        unsigned char unknown008[0x8];
        unsigned __int64 StrSize;
        unsigned char unknown018[0x3e0];
    };

    // The formatter's one-argument Format and the AsString of a value, as the library's formatter header defines them
    // (templates outside the class): the value is formatted by the pattern "{0}" into a new String
    // src: PC_PDB_2019 0x142052150 and 0x1420521e0 (function name; the kept copies of the long and unsigned long instances)
    template <typename Datum>
    inline unsigned __int64 Format(const MsgFormat::Sink& out, const char* pattern, const Datum& arg)
    {
        MsgFormat formatter(out);

        formatter.Parse(pattern);
        formatter.FormatD1(arg);
        formatter.FinishFormatD();
        return formatter.GetStrSize();
    }

    // src: PC_PDB_2019 0x1420516c0 and 0x142051760 (function name; the kept copies of the long and unsigned long instances)
    template <typename Number>
    String AsString(const Number& number)
    {
        String text;

        Format(text, "{0}", number);
        return text;
    }

    // src: PDB 1.10.155 (function name): a C string followed by a String's text, as the library's header defines it
    inline String operator+(const char* head, const String& tail)
    {
        return String(head, tail);
    }

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            bool IsEmpty() const { return pNode->Size == 0; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the three
        // Append overloads, the two += and the two + operators)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& source) : ASConstString(source.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void Append(const char* text, unsigned __int64 length);
            void Append(const char* text) { Append(text, strlen(text)); }
            void Append(const ASString& tail);

            void operator+=(const char* text) { Append(text); }
            void operator+=(const ASString& tail) { Append(tail); }
            ASString operator+(const char* text) const;
            ASString operator+(const ASString& tail) const;
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, CreateEmptyString, CreateString,
        // CreateConstString, CreateStringNode, CreateConstStringNode, GetEmptyStringNode)
        class ASStringManager
        {
            friend class ASString;

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];

        public:
            // the shared empty string
            ASString CreateEmptyString() { return ASString(GetEmptyStringNode()); }

            // an interned string of a String's text
            ASString CreateString(const String& text) { return ASString(CreateStringNode(text.ToCStr(), text.GetSize())); }

            // an interned string over constant text the manager does not copy
            ASString CreateConstString(const char* text) { return ASString(CreateConstStringNode(text, SFstrlen(text), 0)); }

            ASStringNode* CreateStringNode(const char* text, unsigned __int64 length);
            ASStringNode* CreateConstStringNode(const char* text, unsigned __int64 length, unsigned long stringFlags);

            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin, CreateConstString, CreateString, CreateEmptyString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;

        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin kind) const { return Builtins[kind]; }

            // a builtin's holder read as the string it holds
            const ASString& GetBuiltin(Builtin kind) const { return (const ASString&)GetBuiltinNodeHolder(kind); }

            ASString CreateConstString(const char* text) const { return pStringManager->CreateConstString(text); }
            ASString CreateString(const String& text) const { return pStringManager->CreateString(text); }
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            class WeakProxy;

            namespace Abc
            {
                // src: PDB 1.10.155 (enumeration and its enumerators)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public = 0,
                    NS_Protected = 1,
                    NS_StaticProtected = 2,
                    NS_Private = 3,
                    NS_Explicit = 4,
                    NS_PackageInternal = 5
                };
            }

            // src: PDB 1.10.155 (enumeration and the enumerators used here)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0,
                AS3Builtin_undefined = 1,
                AS3Builtin_null = 2
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, the first three virtual slots); the members after the virtual table pointer
            // are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x20];
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class, base, the virtual slots IsGlobal and GetName); its members are one gap
            class Traits : public GASRefCountBase
            {
            public:
                virtual bool IsGlobal() const;
                virtual ASString GetName() const = 0;

            private:
                unsigned char unknown028[0xa0];
            };

            // src: PDB 1.10.155 (class template, member pObject, operator*)
            template <class Pointee>
            class SPtr
            {
            public:
                Pointee& operator*() const { return *pObject; }

                Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits); the members after pTraits are one gap
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, the members Kind, IsInterface, VMRef and Uri, GetUri, GetKind); the
                    // members after Uri are one gap
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;

                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown040[0x28];
                    };
                }
            }

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, GetKind, GetObjectA,
            // AsNamespace, GetVTableInd, Convert2String, the unions Extra, V1U, V2U and VU with VU's conversion operators,
            // the struct VStruct)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // (the library's own force-inline marker)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                const Instances::fl::Namespace& AsNamespace() const { return *static_cast<const Instances::fl::Namespace*>(value); }
                long GetVTableInd() const { return value; }

                // Can throw exceptions: false when a script method of the object threw
                CheckResult Convert2String(ASString& result) const;

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its conversion operators)
                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    operator long() const { return VS._1.VInt; }
                    operator Instances::fl::Namespace*() const { return VS._1.VNs; }

                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (AS3::AsString of a namespace kind: the kind's name; no shared-map name)
            const char* GFx_AS3_AsString(const Abc::NamespaceKind kind);

            // src: PC_PDB_2019 0x142080860 (function name, parameter names, the locals r and result)
            // The text of a value for messages: the primitive kinds through the value's own string conversion, the
            // internal kinds as fixed words, an object or a class as its traits' name in brackets (a null one as "null"),
            // a namespace as its kind's name followed by its URI
            ASString AsString(const Value& value, StringManager& sm)
            {
                switch (value.GetKind())
                {
                case Value::kUndefined:
                case Value::kBoolean:
                case Value::kInt:
                case Value::kUInt:
                case Value::kNumber:
                case Value::kString:
                    {
                        ASString r = sm.CreateEmptyString();
                        value.Convert2String(r).DoNotCheck();
                        return r;
                    }
                case Value::kThunk:
                    return sm.CreateConstString("thunk");
                case Value::kThunkFunction:
                    return sm.CreateConstString("thunk function");
                case Value::kVTableInd:
                    return sm.CreateString("VTable ind: " + Scaleform::AsString(value.GetVTableInd()));
                case Value::kVTableIndClosure:
                    return sm.CreateConstString("VTableIndClosure");
                case Value::kFunction:
                    return sm.CreateConstString("function Function() {}");
                case Value::kObject:
                    if (value.GetObjectA())
                        return sm.CreateConstString("[object ") + value.GetObjectA()->GetTraits().GetName() + "]";
                    else
                        return sm.GetBuiltin(AS3Builtin_null);
                case Value::kClass:
                    if (value.GetObjectA())
                        return sm.CreateConstString("[class ") + value.GetObjectA()->GetTraits().GetName() + "]";
                    else
                        return sm.GetBuiltin(AS3Builtin_null);
                case Value::kNamespace:
                    {
                        const Instances::fl::Namespace& space = value.AsNamespace();
                        ASString result = sm.CreateConstString(GFx_AS3_AsString(space.GetKind()));

                        if (!space.GetUri().IsEmpty())
                        {
                            result += " ";
                            result += space.GetUri();
                        }
                        return result;
                    }
                case Value::kThunkClosure:
                    return sm.CreateConstString("ThunkClosure");
                default:
                    break;
                }

                return sm.CreateEmptyString();
            }
        }
    }
}
}   // namespace f4m_142080860

// @f4 0x142087910
// Scaleform::GFx::AS3::Value::Convert2String   as3_value.cpp:963
namespace f4m_142087920 {
// src: PC_PDB_2019 0x142087920 (function name, parameter names, the locals buffer and v)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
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
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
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

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (structs AtomicOpsRawBase, AtomicOpsRaw_4ByteImpl, AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>,
    // AtomicOpsRaw<4> and the class template AtomicOps with its ExchangeAdd_NoSync); the raw layers are the library's
    // atomic back ends, written with the intrinsic at the lowest level
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        static long ExchangeAdd_NoSync(volatile long* target, long delta) { return _InterlockedExchangeAdd(target, delta); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class T>
    class AtomicOps
    {
    public:
        typedef AtomicOpsRaw<sizeof(T)> Raw;

        union ValueAndRaw
        {
            T asValue;
            long asRaw;
        };

        static T ExchangeAdd_NoSync(volatile T* target, T delta)
        {
            ValueAndRaw amount;

            amount.asValue = delta;
            amount.asRaw = Raw::ExchangeAdd_NoSync(target, amount.asRaw);
            return amount.asValue;
        }
    };

    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1 == 0)
                    Memory::Free(this);
            }

            unsigned __int64 GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFULL; }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        String(const String& other);
        ~String() { GetData()->Release(); }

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
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return word.pData;
        }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }
        const char* ToCStr() const { return GetData()->Data; }

        struct InitStruct
        {
            virtual ~InitStruct();
            virtual void InitString(char*, unsigned __int64) const = 0;
        };

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    class StringBuffer;

    // src: PDB 1.10.155 (class, base InitStruct, the nested Sink with its DataType and SinkDataType, the constructor from a
    // sink, the destructor, InitString, Parse, FormatD1, FinishFormatD, GetStrSize, the member StrSize); the members between
    // are gaps
    class MsgFormat : private String::InitStruct
    {
    public:
        class Sink
        {
        public:
            enum DataType
            {
                tStr = 0,
                tStrBuffer = 1,
                tDataPtr = 2
            };

            union SinkDataType
            {
                SinkDataType(String& text) : pStr(&text) {}

                String* pStr;
                StringBuffer* pStrBuffer;
                unsigned char unknown000[0x10];
            };

            Sink(String& text) : Type(tStr), SinkData(text) {}

            DataType Type;
            SinkDataType SinkData;
        };

        MsgFormat(const Sink& r);
        virtual ~MsgFormat();
        virtual void InitString(char*, unsigned __int64) const;

        void Parse(const char* fmt);

        template <class T>
        void FormatD1(const T& arg);

        void FinishFormatD();

        unsigned __int64 GetStrSize() const { return StrSize; }

    private:
        unsigned char unknown008[0x8];
        unsigned __int64 StrSize;
        unsigned char unknown018[0x3e0];
    };

    // The formatter's one-argument Format and the AsString of a value, as the library's formatter header defines them
    // (templates outside the class): the value is formatted by the pattern "{0}" into a new String
    // src: PC_PDB_2019 0x142052150 and 0x1420521e0 (function name; the kept copies of the long and unsigned long instances)
    template <typename T>
    inline unsigned __int64 Format(const MsgFormat::Sink& out, const char* pattern, const T& arg)
    {
        MsgFormat formatter(out);

        formatter.Parse(pattern);
        formatter.FormatD1(arg);
        formatter.FinishFormatD();
        return formatter.GetStrSize();
    }

    // src: PC_PDB_2019 0x1420516c0 and 0x142051760 (function name; the kept copies of the long and unsigned long instances)
    template <typename T>
    String AsString(const T& number)
    {
        String text;

        Format(text, "{0}", number);
        return text;
    }

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode, GetManager)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            ASStringManager* GetManager() const { return pManager; }

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        class ASString;

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, ToCStr, GetManager, IsNull, GetSize)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            const char* ToCStr() const { return pNode->pData; }
            ASStringManager* GetManager() const { return pNode->GetManager(); }
            bool IsNull() const;
            unsigned int GetSize() const { return pNode->Size; }

        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the
        // assignment from another string, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& src) { AssignNode(src.pNode); }

            // the new node held, the old one let go (the library's own force-inline marker)
            __forceinline void AssignNode(ASStringNode* pnode)
            {
                pnode->AddRef();
                pNode->Release();
                pNode = pnode;
            }
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, CreateString, CreateStringNode,
        // CreateConstStringNode, GetEmptyStringNode, GetNullStringNode)
        class ASStringManager
        {
        public:
            // an interned string of a String's text
            ASString CreateString(const String& str) { return ASString(CreateStringNode(str.ToCStr(), str.GetSize())); }

            ASStringNode* CreateStringNode(const char* pstr, unsigned __int64 length);
            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);

            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PC_PDB_2019 0x1420b4550 (function name; kept copy)
        // The null string is the manager's null node (the library defines it after the manager)
        inline bool ASConstString::IsNull() const
        {
            return pNode == GetManager()->GetNullStringNode();
        }

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, the first three virtual slots); the members after the virtual table
            // pointer are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x20];
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, member Uri, GetUri); the members before it are gaps
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }

                        unsigned char unknown028[0x10];
                        ASString Uri;
                        unsigned char unknown040[0x28];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, operator bool, operator!)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the default constructor, the destructor, the kind
            // enumerators, the Hint enumeration, GetKind, IsString, IsObject, GetObjectA, AsNamespace, IsNull, IsPrimitive,
            // the operators =, Assign, SetNumberUnsafe, SetNumber, Convert2PrimitiveValueUnsafe, Convert2String, AsInt,
            // AsUInt, AssignUnsafe, the unions Extra, V1U, V2U and VU with VU's constructors and conversion operators, the
            // struct VStruct, IsRefCounted, IsWeakRef, SetKind, SetWeakRef, AddRefString, ReleaseInternal, ReleaseWeakRef,
            // Release)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                // the library's own force-inline marker
                __forceinline Value() : Flags(kUndefined), Bonus() {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // (the library's own force-inline marker)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                const Instances::fl::Namespace& AsNamespace() const { return *value.VS._1.VNs; }

                // null for an object or a string value that holds no pointer
                bool IsNull() const
                {
                    const KindType valueKind = GetKind();

                    return (IsObject(valueKind) || IsString(valueKind)) && value.VS._1.VObj == 0;
                }

                enum Hint
                {
                    hintNone = 0,
                    hintNumber = 1,
                    hintString = 2
                };

                static bool IsPrimitive(const KindType k) { return k < kThunk || k == kString; }
                bool IsPrimitive() const { return IsPrimitive(GetKind()); }

                Value& operator=(const ASString& text)
                {
                    Assign(text);
                    return *this;
                }

                Value& operator=(const Value& source)
                {
                    Assign(source);
                    return *this;
                }

                void Assign(const ASString& v);
                void Assign(const Value& other);

                // a number over a value that holds no reference (the library's own force-inline marker)
                __forceinline void SetNumberUnsafe(double v)
                {
                    SetKind(kNumber);
                    value = VU(v);
                }

                // a number over any value, the held reference let go
                void SetNumber(double v)
                {
                    Release();
                    SetKind(kNumber);
                    value = VU(v);
                }

                // Can throw exceptions: false when a script method of the object threw
                CheckResult Convert2PrimitiveValueUnsafe(ASStringManager& sm, Value& result, Hint hint) const;

                // Can throw exceptions: false when a script method of the object threw
                CheckResult Convert2String(ASString& result) const;

                long AsInt() const { return value; }
                unsigned long AsUInt() const { return value.operator unsigned long(); }

                // a string node over a value that holds no reference; a null node or the null string gives a null object
                void AssignUnsafe(ASStringNode* node);

                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                // the library's own force-inline marker
                __forceinline void SetWeakRef(bool weak) { Flags = (Flags & ~0x200) | (-static_cast<long>(weak) & 0x200); }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors and conversion operators)
                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(ASStringNode* node) { VS._1.VStr = node; }
                    VU(double number) : VNumber(number) {}

                    operator long() const { return VS._1.VInt; }
                    operator unsigned long() const { return VS._1.VUInt; }
                    operator double() const { return VNumber; }
                    operator ASStringNode*() const { return VS._1.VStr; }

                    double VNumber;
                    VStruct VS;
                };

                // the library's own force-inline marker
                __forceinline void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }

                // the library's own force-inline marker
                __forceinline void AddRefString() const { value.VS._1.VStr->AddRef(); }
                void ReleaseInternal();
                void ReleaseWeakRef();

                // the library's own force-inline marker
                __forceinline void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before and after it are gaps
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                unsigned char unknown028[0x58];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, GetDefaultValueUnsafe); the members after
            // pTraits are one gap
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (struct)
            struct TypeInfo;

            extern const TypeInfo AS3_fl_TypeErrorTI;   // fl::TypeErrorTI (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class, the ErrorID enumeration and its enumerator, the nested class Error with ID, Message
            // and its constructor, ThrowTypeError, ThrowErrorInternal); its members are one gap
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertToPrimitiveError = 1050
                };

                class Error
                {
                public:
                    Error(VM::ErrorID id, VM& vm);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                void ThrowTypeError(const Error& e);

                unsigned char unknown000[0x2d0];

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
            };

            // src: PDB 1.10.155 (function name)
            // @f4-second-body 0x1420d8800
            // The type error is thrown with the type record of the type error
            void VM::ThrowTypeError(const Error& e)
            {
                ThrowErrorInternal(e, AS3_fl_TypeErrorTI);
            }

            // src: PC_PDB_2019 0x1420cd380 (function name, parameter types)
            // the number written in its shortest ECMA form into the buffer; the length written
            unsigned __int64 SF_ECMA_dtostr(char* buffer, int bufflen, double val);

            // src: PC_PDB_2019 0x1420814e0 (function name)
            // @f4-second-body 0x1420814e0
            // A string node assigned over a value that holds no reference: the null string node becomes a null object
            void Value::AssignUnsafe(ASStringNode* node)
            {
                value = node;

                if (node)
                {
                    if (ASConstString(node).IsNull())
                    {
                        value = static_cast<ASStringNode*>(0);
                        SetKind(kObject);
                    }
                    else
                    {
                        SetKind(kString);
                        AddRefString();
                    }
                }
                else
                    SetKind(kObject);
            }

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PC_PDB_2019 0x1420876e0 (function name, parameter names)
            // @f4-second-body 0x1420876e0
            // The primitive value of a value (ECMA-262 9.1): a primitive is copied, a namespace gives its URI, the thunk kinds
            // give 0, an object is asked for its default value with the hint, and a null one gives 0 for a number hint and
            // the string "null" for the string hint
            CheckResult Value::Convert2PrimitiveValueUnsafe(ASStringManager& sm, Value& result, Hint hint) const
            {
                if (IsPrimitive())
                    result = *this;
                else
                {
                    switch (GetKind())
                    {
                    case kNamespace:
                        result = AsNamespace().GetUri();
                        return true;

                    case kThunk:
                    case kThunkClosure:
                    case kVTableInd:
                    case kVTableIndClosure:
                        result.SetNumber(0.0);
                        return true;

                    default:
                        break;
                    }

                    Object* target = GetObjectA();

                    if (target)
                    {
                        if (!target->GetDefaultValueUnsafe(result, hint))
                            return false;
                    }
                    else
                    {
                        switch (hint)
                        {
                        case hintNone:
                        case hintNumber:
                            result.SetNumberUnsafe(0.0);
                            break;

                        case hintString:
                            result.AssignUnsafe(sm.CreateConstStringNode("null", 4, 0));
                            break;

                        default:
                            break;
                        }
                    }
                }

                return true;
            }

            // src: PC_PDB_2019 0x142087920 (function name, parameter names, the locals buffer and v)
            // The value written as an interned string (ECMA-262 9.8): the cheap kinds as constant strings, integers through
            // the number formatter, numbers through their shortest form, a string as it is, null as "null", any other value
            // through its primitive form with the string hint. False when a conversion threw
            CheckResult Value::Convert2String(ASString& result) const
            {
                ASStringManager* stringManager = result.GetManager();

                switch (GetKind())
                {
                case kUndefined:
                    result.AssignNode(stringManager->CreateConstStringNode("undefined", 9, 0));
                    break;
                case kThunk:
                case kThunkClosure:
                case kVTableInd:
                case kVTableIndClosure:
                    result.AssignNode(stringManager->CreateConstStringNode("function Function() {}", 22, 0));
                    break;
                case kBoolean:
                    {
                        const bool isTrue = value.VS._1.VBool;

                        result.AssignNode(stringManager->CreateConstStringNode(isTrue ? "true" : "false", isTrue ? 4 : 5, 0));
                    }
                    break;
                case kInt:
                    result = stringManager->CreateString(Scaleform::AsString(AsInt()));
                    break;
                case kUInt:
                    result = stringManager->CreateString(Scaleform::AsString(AsUInt()));
                    break;
                case kNumber:
                    {
                        char buffer[40];

                        result.AssignNode(stringManager->CreateStringNode(buffer, SF_ECMA_dtostr(buffer, sizeof(buffer), value)));
                    }
                    break;
                case kNamespace:
                    result = AsNamespace().GetUri();
                    break;
                case kFunction:
                case kClass:
                case kObject:
                case kThunkFunction:
                    if (IsNull())
                        result.AssignNode(stringManager->CreateConstStringNode("null", 4, 0));
                    else
                    {
                        Value v;

                        if (!Convert2PrimitiveValueUnsafe(*stringManager, v, hintString))
                            return false;

                        if (!v.IsPrimitive())
                        {
                            VM& objectVM = GetObjectA()->GetVM();

                            objectVM.ThrowTypeError(VM::Error(VM::eConvertToPrimitiveError, objectVM));
                            return false;
                        }

                        if (!v.Convert2String(result))
                            return false;
                    }
                    break;
                case kInstanceTraits:
                case kClassTraits:
                    result.AssignNode(stringManager->GetEmptyStringNode());
                    break;
                case kString:
                    if (value.VS._1.VStr)
                        result.AssignNode(value.VS._1.VStr);
                    else
                        result.AssignNode(stringManager->CreateConstStringNode("null", 4, 0));
                    break;
                case kMethodInd:
                    break;
                }

                return true;
            }
        }
    }
}
}   // namespace f4m_142087920

// @f4 0x14208be70
// Scaleform::GFx::AS3::XMLSupportImpl::DescribeTraits   as3_xmlsupport.cpp:336
namespace f4m_14208be80 {
// src: PC_PDB_2019 0x14208be80 (function name, parameter names, local names, the traits, machine and element layouts)
namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;
typedef long SInt32;
typedef unsigned char UByte;

struct AllocInfo
{
  AllocInfo(unsigned int statId) : StatId(statId) {}
  unsigned int StatId;
};

class MemoryHeap
{
public:
  virtual ~MemoryHeap();
  virtual void CreateArena(UPInt, void*) = 0;
  virtual void DestroyArena(UPInt) = 0;
  virtual bool ArenaIsEmpty(UPInt) = 0;
  virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
  virtual void SetLimitHandler(void*) = 0;
  virtual void SetLimit(UPInt) = 0;
  virtual void AddRef() = 0;
  virtual void Release() = 0;
  virtual void* AllocAligned(UPInt, UPInt, const AllocInfo*) = 0;
  virtual void* Alloc(UPInt, const AllocInfo*) = 0;
  virtual void* Realloc(void*, UPInt) = 0;
  virtual void Free(void*) = 0;
};

class Memory
{
public:
  static MemoryHeap* pGlobalHeap;
  static void Free(void* memory) { pGlobalHeap->Free(memory); }
};

template <int Tag>
class NewOverrideBase
{
public:
  static void operator delete(void* ptr) { Memory::Free(ptr); }
};

class String
{
public:
  struct InitStruct
  {
    virtual ~InitStruct() {}
    virtual void InitString(char* dest, UPInt size) const = 0;
  };
  String();
  ~String();
  const char* ToCStr() const;
  UPInt GetSize() const;
private:
  UPInt HeapTypeBits;
};

class StringDataPtr;

class MsgFormat;

// Q14: the library's formatting template, named here for the string conversion below
template <class T>
UPInt Format(String& result, const char* fmt, const T& v);

class Formatter
{
public:
  virtual ~Formatter();
  virtual void Parse(const StringDataPtr& str);
  virtual void Convert() = 0;
private:
  MsgFormat* pParentFmt;
  bool IsConverted;
};

class LongFormatter : public Formatter, public String::InitStruct
{
public:
  LongFormatter(unsigned int v);
  LongFormatter(UPInt v);
  virtual void Parse(const StringDataPtr& str);
  virtual void Convert();
  virtual void InitString(char* dest, UPInt size) const;
  const char* ToCStr() const { return ValueStr; }
  // the size of the converted text
  UPInt Scaleform_LongFormatter_GetSize() const;
private:
  unsigned __int64 SignedValue : 1;
  unsigned __int64 PrefixAndPrecision : 63;
  const char* ValueStr;
  char Buff[44];
};

struct ArrayDefaultPolicy
{
  UPInt Capacity;
};

template <class T, int Tag, class Policy>
class ArrayLH
{
public:
  UPInt GetSize() const { return Size; }
  T& operator[](UPInt index) { return Data[index]; }
  const T& operator[](UPInt index) const { return Data[index]; }
private:
  T* Data;
  UPInt Size;
  Policy Growth;
};

template <class T>
class Ptr
{
public:
  T* GetPtr() const { return pObject; }
  T& operator*() const { return *pObject; }
  T* operator->() const { return pObject; }
private:
  T* pObject;
};

template <class Held>
class Pickable
{
public:
  Pickable() : pV(0) {}
  explicit Pickable(Held* ptr) : pV(ptr) {}
  Held* GetPtr() const { return pV; }
  Held& operator*() const { return *pV; }
  Held* operator->() const { return pV; }
private:
  Held* pV;
};

namespace Alg
{
UByte UpperBit(UPInt val);
}

template <class T, int Tag = 2>
struct AllocatorDH
{
  static void* Alloc(const void* pheapAddr, UPInt size)
  {
    AllocInfo info(Tag);
    return static_cast<MemoryHeap*>(const_cast<void*>(pheapAddr))->Alloc(size, &info);
  }
  static void Free(void* p) { Memory::Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
  static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
  {
    const UByte* data = static_cast<const UByte*>(data_in);
    UPInt h = seed;
    while (size > 0)
    {
      size--;
      h = (h * 65599) + static_cast<UPInt>(data[size]);
    }
    return h;
  }
  UPInt operator()(const C& data) const { return SDBM_Hash(&data, sizeof(C)); }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
  HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
  HashsetCachedEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
  void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
  bool IsEmpty() const { return NextInChain == -2; }
  UPInt GetCachedHash(UPInt) const { return HashValue; }
  void Clear()
  {
    Value.~C();
    NextInChain = -2;
  }
  SPInt NextInChain;
  UPInt HashValue;
  C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
  HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
  HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
  HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, SPInt next) : NextInChain(next), Value(keyRef) {}
  UPInt GetCachedHash(UPInt) const { return HashValue; }
  void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
  bool IsEmpty() const { return NextInChain == -2; }
  void Clear()
  {
    Value.~C();
    NextInChain = -2;
  }
  SPInt NextInChain;
  UPInt HashValue;
  C Value;
};

// Written after the library source; the copies kept by the game for the multiname sets are equal to these bodies
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
  HashSetBase() : pTable(0) {}
  ~HashSetBase()
  {
    if (pTable)
    {
      for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
      {
        Entry* e = &E(i);
        if (!e->IsEmpty())
          e->Clear();
      }
      Allocator::Free(pTable);
      pTable = 0;
    }
  }
  void Clear()
  {
    if (pTable)
    {
      for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
      {
        Entry* e = &E(i);
        if (!e->IsEmpty())
          e->Clear();
      }
      Allocator::Free(pTable);
      pTable = 0;
    }
  }
  template <class CRef>
  void Add(void* pmemAddr, const CRef& key)
  {
    UPInt hashValue = HashF()(key);
    add(pmemAddr, key, hashValue);
  }
  template <class K>
  const C* GetAlt(const K& key) const
  {
    SPInt index = findIndexAlt(key);
    return index >= 0 ? &E(index).Value : 0;
  }
  const C* Get(const C& key) const
  {
    SPInt index = findIndex(key);
    return index >= 0 ? &E(index).Value : 0;
  }
private:
  struct TableType
  {
    UPInt EntryCount;
    UPInt SizeMask;
  };
  enum { HashMinSize = 8 };
  template <class CRef>
  void add(void* pmemAddr, const CRef& key, UPInt hashValue)
  {
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    SPInt index = hashValue;
    Entry* naturalEntry = &(E(index));
    if (naturalEntry->IsEmpty())
      new (naturalEntry) Entry(key, -1);
    else
    {
      SPInt blankIndex = index;
      do
      {
        blankIndex = (blankIndex + 1) & pTable->SizeMask;
      } while (!E(blankIndex).IsEmpty());
      Entry* blankEntry = &E(blankIndex);
      if (naturalEntry->GetCachedHash(pTable->SizeMask) == static_cast<UPInt>(index))
      {
        new (blankEntry) Entry(*naturalEntry);
        naturalEntry->Value = key;
        naturalEntry->NextInChain = blankIndex;
      }
      else
      {
        SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
        for (;;)
        {
          Entry* e = &E(collidedIndex);
          if (e->NextInChain == index)
          {
            new (blankEntry) Entry(*naturalEntry);
            e->NextInChain = blankIndex;
            break;
          }
          collidedIndex = e->NextInChain;
        }
        naturalEntry->Value = key;
        naturalEntry->NextInChain = -1;
      }
    }
    naturalEntry->SetCachedHash(hashValue);
  }
  void CheckExpand(void* pmemAddr)
  {
    if (pTable == 0)
      setRawCapacity(pmemAddr, HashMinSize);
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
      setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
  }
  // Q14: equal to the copies for the multiname sets, not verified for the string set
  void setRawCapacity(void* pheapAddr, UPInt newSize)
  {
    if (newSize == 0)
    {
      Clear();
      return;
    }
    if (newSize < HashMinSize)
      newSize = HashMinSize;
    else
    {
      int bits = Alg::UpperBit(newSize - 1) + 1;
      newSize = UPInt(1) << bits;
    }
    HashSetBase newHash;
    newHash.pTable = static_cast<TableType*>(Allocator::Alloc(pheapAddr, sizeof(TableType) + sizeof(Entry) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    UPInt i, n;
    for (i = 0; i < newSize; i++)
      newHash.E(i).NextInChain = -2;
    if (pTable)
    {
      for (i = 0, n = pTable->SizeMask; i <= n; i++)
      {
        Entry* e = &E(i);
        if (e->IsEmpty() == false)
        {
          newHash.Add(pheapAddr, e->Value);
          e->Clear();
        }
      }
      Allocator::Free(pTable);
    }
    pTable = newHash.pTable;
    newHash.pTable = 0;
  }
  SPInt findIndex(const C& key) const
  {
    if (pTable == 0)
      return -1;
    UPInt hashValue = HashF()(key);
    SPInt index = findIndexCore(key, hashValue & pTable->SizeMask);
    return index;
  }
  template <class K>
  SPInt findIndexAlt(const K& key) const
  {
    if (pTable == 0)
      return -1;
    UPInt hashValue = AltHashF()(key);
    SPInt index = findIndexCore(key, hashValue & pTable->SizeMask);
    return index;
  }
  template <class K>
  SPInt findIndexCore(const K& key, UPInt hashValue) const
  {
    UPInt index = hashValue;
    const Entry* e = &E(index);
    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
      return -1;
    while (1)
    {
      if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
        return index;
      index = e->NextInChain;
      if (index == static_cast<UPInt>(-1))
        break;
      e = &E(index);
    }
    return -1;
  }
  Entry& E(UPInt index) { return *(reinterpret_cast<Entry*>(pTable + 1) + index); }
  const Entry& E(UPInt index) const { return *(reinterpret_cast<const Entry*>(pTable + 1) + index); }
  TableType* pTable;
};

template <class C, class HashF, class AltHashF, int Tag, class Entry>
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, Tag>, Entry>
{
public:
  typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, Tag>, Entry> BaseType;
  HashSetDH(void* pheap) : pHeap(pheap) {}
  template <class CRef>
  void Add(const CRef& key) { BaseType::Add(pHeap, key); }
private:
  void* pHeap;
};

template <class C, class U, class HashF>
struct HashNode
{
  struct NodeRef
  {
    const C* pFirst;
    const U* pSecond;
    NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
    UPInt GetHash() const { return HashF()(*pFirst); }
  };
  struct NodeHashF
  {
    template <class K>
    UPInt operator()(const K& data) const { return data.GetHash(); }
  };
  struct NodeAltHashF
  {
    template <class K>
    UPInt operator()(const K& data) const { return HashF()(data); }
  };
  HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
  HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
  void operator=(const NodeRef& src)
  {
    First = *src.pFirst;
    Second = *src.pSecond;
  }
  void operator=(const HashNode& src)
  {
    First = src.First;
    Second = src.Second;
  }
  UPInt GetHash() const { return HashF()(First); }
  template <class K>
  bool operator==(const K& key) const { return First == key; }
  C First;
  U Second;
};

namespace GFx
{
class ASStringManager;

struct ASStringNode
{
  void AddRef() { ++RefCount; }
  void Release()
  {
    if (--RefCount == 0)
      ReleaseNode();
  }
  void ReleaseNode();
  const char* pData;
  ASStringManager* pManager;
  ASStringNode* pLower;
  UInt32 RefCount;
  UInt32 HashFlags;
  unsigned int Size;
};

struct ASStringNodeHolder
{
  ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}
  ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
  explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
  ASStringNode* GetNode() const { return pNode; }
  unsigned int GetSize() const { return pNode->Size; }
  bool IsEmpty() const { return GetSize() == 0; }
  UInt32 GetHash() const { return pNode->HashFlags & 0xFFFFFF; }
  bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }
  bool operator==(const ASConstString& str) const { return pNode == str.pNode; }
  inline bool IsNull() const;
  ASStringManager* GetManager() const { return pNode->pManager; }
  char operator[](unsigned int index) const { return pNode->pData[index]; }

protected:
  ASStringNode* SubstringNode(int start, int end) const;
};

class ASString : public ASConstString
{
public:
  explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
  ASString(const ASStringNodeHolder& node) : ASConstString(node.pNode) { pNode->AddRef(); }
  ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
  ~ASString() { pNode->Release(); }
  void operator=(const ASString& src) { AssignNode(src.pNode); }
  void AssignNode(ASStringNode* pnode)
  {
    pnode->AddRef();
    pNode->Release();
    pNode = pnode;
  }
  ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
  ASString operator+(const char* pstr) const;
  ASString operator+(const ASString& str) const;
};

class ASStringManager
{
public:
  ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
  ASStringNode* CreateStringNode(const char* pstr, UPInt length);
  ASStringNode* GetNullStringNode() { return &NullStringNode; }
  ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
  ASString CreateConstString(const char* pstr) { return ASString(CreateConstStringNode(pstr, strlen(pstr), 0)); }
  ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
private:
  UPInt unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
  ASStringNode EmptyStringNode;
  ASStringNode NullStringNode;
};

inline bool ASConstString::IsNull() const
{
  return pNode == GetManager()->GetNullStringNode();
}

template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
public:
  ASString GetBuiltin(Builtin type) const { return ASString(Builtins[type]); }
  ASString CreateEmptyString() const { return pStringManager->CreateEmptyString(); }
  ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
  ASString CreateString(const char* pstr, UPInt length) const { return pStringManager->CreateString(pstr, length); }
private:
  ASStringNodeHolder Builtins[Count];
  ASStringManager* pStringManager;
  const char** pStaticStrings;
};

namespace AS3
{
class VM;
class VMAbcFile;
class VMAppDomain;
class Traits;
class VTable;
class Object;
class Value;
struct ThunkInfo;
struct TypeInfo;

UPInt SF_ECMA_dtostr(char* buffer, UPInt size, double value);

template <int Id>
class RefCountCollector;

template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
  enum States
  {
    State_InUse = 0
  };
  virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
  virtual ~RefCountBaseGC();
  virtual void Finalize_GC();
  void AddRef() const
  {
    Increment();
    SetState(State_InUse);
    RefCount &= ~0x400000u;
  }
  void Release() const
  {
    if (IsRefCntZero())
      return;
    Decrement();
    ReleaseInternal();
  }
private:
  bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
  void Increment() const { ++RefCount; }
  void Decrement() const { --RefCount; }
  void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<UInt32>(state) & 7u) << 28); }
  void ReleaseInternal() const;
  RefCountCollector<Id>* pRCC;
  const RefCountBaseGC<Id>* pNext;
  const RefCountBaseGC<Id>* pPrev;
  mutable UInt32 RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

template <class Pointee>
class SPtr
{
public:
  SPtr(Pointee* object = 0) : pObject(object) { AddRef(); }
  SPtr(const SPtr& source) : pObject(source.pObject) { AddRef(); }
  ~SPtr() { Release(); }
  SPtr& operator=(const SPtr& from)
  {
    if (&from != this)
    {
      from.AddRef();
      Release();
      pObject = from.pObject;
    }
    return *this;
  }
  SPtr& operator=(Pointee* object) { return SetPtr(object); }
  SPtr& SetPtr(Pointee* object)
  {
    if (object != pObject)
    {
      if (object)
        object->AddRef();
      Release();
      pObject = object;
    }
    return *this;
  }
  Pointee* GetPtr() const { return pObject; }
  Pointee& operator*() const { return *pObject; }
  Pointee* operator->() const { return pObject; }
  operator Pointee*() const { return pObject; }
private:
  void AddRef() const
  {
    if (pObject)
      pObject->AddRef();
  }
  void Release()
  {
    if (pObject)
    {
      if (reinterpret_cast<UPInt>(pObject) & 1)
        pObject = reinterpret_cast<Pointee*>(reinterpret_cast<UPInt>(pObject) - 1);
      else
        pObject->Release();
    }
  }
  Pointee* pObject;
};

class WeakProxy : public NewOverrideBase<328>
{
public:
  void AddRef() const { ++RefCount; }
  void Release() const
  {
    if (--RefCount == 0)
      delete this;
  }
  mutable int RefCount;
  GASRefCountBase* pObject;
};

class CheckResult
{
public:
  CheckResult(bool result) : Result(result) {}
  operator bool() const { return Result; }
  bool operator!() const { return !Result; }
private:
  bool Result;
};

class AbsoluteIndex
{
public:
  explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
  bool operator<(UPInt other) const { return Index < 0 ? true : static_cast<UPInt>(Index) < other; }
  bool operator>(const AbsoluteIndex& other) const { return Index > other.Index; }
  AbsoluteIndex& operator--()
  {
    --Index;
    return *this;
  }
  AbsoluteIndex operator+(UPInt step) const { return AbsoluteIndex(Index + step); }
  UInt32 Get() const { return static_cast<UInt32>(Index); }
  SPInt GetRaw() const { return Index; }
  bool IsValid() const { return Index >= 0; }

protected:
  SPInt Index;
};

namespace Abc
{
enum NamespaceKind
{
  NS_Undefined = -1,
  NS_Public = 0
};

enum MultinameKind
{
  MN_QName = 0,
  MN_RTQName = 1,
  MN_Multiname = 2,
  MN_Attr = 8
};

class Multiname
{
public:
  MultinameKind GetKind() const { return Kind; }
  SInt32 GetNameInd() const { return NameIndex; }
  SInt32 GetNamespaceInd() const { return Ind; }
  SInt32 GetNamespaceSetInd() const { return Ind; }
  bool IsQName() const
  {
    const MultinameKind kind = static_cast<MultinameKind>(Kind & 3);
    return kind == MN_QName || kind == MN_RTQName;
  }
  bool IsRunTime() const { return (Kind & 3) == MN_RTQName; }
  bool IsMultiname() const { return (Kind & 3) == MN_Multiname; }
  bool IsAnyType() const { return Kind == MN_QName && NameIndex == 0 && Ind == 0; }
private:
  SInt32 Ind;
  SInt32 NextIndex;
  SInt32 NameIndex;
  MultinameKind Kind;
};

class TraitInfo
{
public:
  enum Type
  {
    tSlot = 0,
    tMethod = 1,
    tGetter = 2,
    tSetter = 3,
    tClass = 4,
    tFunction = 5,
    tConst = 6
  };
  Type GetType() const { return static_cast<Type>(kind & 0xF); }
private:
  UByte kind;
};

class ValueDetail;

class MethodInfo
{
public:
  UPInt GetParamCount() const { return ParamTypes.GetSize(); }
  UPInt GetOptionalParamCount() const { return OptionalParams.GetSize(); }
  SInt32 GetRetTypeInd() const { return RetTypeInd; }
  UInt32 GetParamTypeInd(UPInt ind) const { return ParamTypes[ind]; }
private:
  UInt32 Flags;
  SInt32 RetTypeInd;
  SInt32 NameInd;
  ArrayLH<UInt32, 338, ArrayDefaultPolicy> ParamTypes;
  ArrayLH<ValueDetail*, 338, ArrayDefaultPolicy> OptionalParams;
};

class Interfaces
{
public:
  UPInt GetSize() const { return Info.GetSize(); }
  SInt32 Get(UInt32 ind) const { return Info[ind]; }
private:
  ArrayLH<SInt32, 338, ArrayDefaultPolicy> Info;
};

class Instance
{
public:
  SInt32 GetMethodInfoInd() const { return InitMethod; }
  const Interfaces& GetInterfaces() const { return ImplInterfaces; }
private:
  ArrayLH<SInt32, 338, ArrayDefaultPolicy> ObjTraits;
  SInt32 InitMethod;
  UByte Flags;
  SInt32 NameInd;
  SInt32 SuperNameInd;
  SInt32 ProtectedNamespaceInd;
  Interfaces ImplInterfaces;
};

class ClassInfo
{
public:
  const Instance& GetInstanceInfo() const { return InstInfo; }
private:
  Instance InstInfo;
};

class ConstPool
{
public:
  const Multiname& GetMultiname(UPInt ind) const { return ConstMultiname[ind]; }
private:
  UInt32 DoubleCount;
  const UByte* Doubles;
  ArrayLH<SInt32, 339, ArrayDefaultPolicy> ConstInt;
  ArrayLH<UInt32, 339, ArrayDefaultPolicy> ConstUInt;
  ArrayLH<UPInt, 339, ArrayDefaultPolicy> ConstStr;
  ArrayLH<UPInt, 339, ArrayDefaultPolicy> ConstNamespace;
  ArrayLH<UPInt, 339, ArrayDefaultPolicy> ConstNsSet;
  ArrayLH<Multiname, 339, ArrayDefaultPolicy> ConstMultiname;
  UPInt AnyNs00, AnyNs08, AnyNs10;
};

class MethodTable
{
public:
  const MethodInfo& Get(SInt32 ind) const { return *Info[ind]; }
private:
  ArrayLH<MethodInfo*, 338, ArrayDefaultPolicy> Info;
};

class File
{
public:
  const ConstPool& GetConstPool() const { return Const_Pool; }
  const MethodTable& GetMethods() const { return Methods; }
private:
  UPInt unk00, unk08;
  UInt32 DataSize;
  UPInt Source;
  unsigned short MinorVersion;
  unsigned short MajorVersion;
  ConstPool Const_Pool;
  MethodTable Methods;
};
}

namespace ClassTraits
{
class Traits;
}

namespace InstanceTraits
{
class Traits;
}

namespace Instances
{
namespace fl
{
class Namespace : public GASRefCountBase
{
public:
  Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
  const ASString& GetUri() const { return Uri; }
  bool operator==(const Namespace& other) const { return Uri == other.Uri && Kind == other.Kind; }
private:
  SPInt Kind : 4;
  UPInt IsInterface : 1;
  VM& VMRef;
  ASString Uri;
};
}
}

class Value
{
public:
  enum KindType
  {
    kUndefined = 0,
    kBoolean = 1,
    kInt = 2,
    kUInt = 3,
    kNumber = 4,
    kThunk = 5,
    kMethodInd = 6,
    kVTableInd = 7,
    kInstanceTraits = 8,
    kClassTraits = 9,
    kString = 10,
    kNamespace = 11,
    kObject = 12,
    kClass = 13,
    kFunction = 14,
    kThunkFunction = 15,
    kThunkClosure = 16,
    kVTableIndClosure = 17
  };
  template <class Pointee>
  Value(Pickable<Pointee> v) : Flags(0), Bonus()
  {
    PickUnsafe(v);
  }
  Value() : Flags(0), Bonus() {}
  Value(SInt32 v, const Traits* traits, KindType kind) : Flags(kind), Bonus(), value(v, traits) {}
  Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) { other.AddRef(); }
  ~Value() { Release(); }
  Value& operator=(const ASString& v)
  {
    Assign(v);
    return *this;
  }
  void Assign(const ASString& v);
  static bool IsString(const KindType kind) { return kind == kString; }
  bool IsString() const { return IsString(GetKind()); }
  bool IsObject() const { return IsObject(GetKind()); }
  static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
  static bool IsUndefined(const KindType kind) { return kind == kUndefined; }
  bool IsNull() const
  {
    const KindType kind = GetKind();
    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
  }
  bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
  bool IsMethodInd() const { return GetKind() == kMethodInd; }
  KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
  ASString AsString() const { return ASString(static_cast<ASStringNode*>(value)); }
  const ThunkInfo& AsThunk() const { return value; }
  SInt32 AsInt() const { return value.VS._1.VInt; }
  const Traits& GetTraits() const { return *value.VS._2.pTraits; }
  CheckResult Convert2String(ASString& result) const;
  enum Hint
  {
    hintString = 2
  };
private:
  union Extra
  {
    Extra() : pWeakProxy(0) {}
    WeakProxy* pWeakProxy;
  };
  union V1U
  {
    bool VBool;
    SInt32 VInt;
    UInt32 VUInt;
    ASStringNode* VStr;
    Object* VObj;
    const ThunkInfo* VThunk;
    Instances::fl::Namespace* VNs;
  };
  union V2U
  {
    Object* VObj;
    const Traits* pTraits;
  };
  struct VStruct
  {
    V1U _1;
    V2U _2;
  };
  union VU
  {
    VU() {}
    VU(Object* object) { VS._1.VObj = object; }
    VU(ASStringNode* v) { VS._1.VStr = v; }
    VU(SInt32 v, const Traits* traits)
    {
      VS._1.VInt = v;
      VS._2.pTraits = traits;
    }
    operator ASStringNode*() const { return VS._1.VStr; }
    operator const ThunkInfo&() const { return *VS._1.VThunk; }
    double VNumber;
    VStruct VS;
  };
  static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
  bool IsRefCounted() const { return IsRefCounted(GetKind()); }
  bool IsWeakRef() const { return (Flags & 0x200) != 0; }
  void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<UInt32>(kind); }
  void SetWeakRef(bool on) { Flags = (Flags & ~0x200) | (-static_cast<SInt32>(on) & 0x200); }
  template <class Pointee>
  void PickUnsafe(Pickable<Pointee> v)
  {
    SetKind(kObject);
    value = v.GetPtr();
  }
  void AddRefString() const { value.VS._1.VStr->AddRef(); }
  void AddRefObject() const;
  void AddRefClosure() const;
  void AddRefInternal() const
  {
    switch (GetKind())
    {
    case kString:
      AddRefString();
      break;
    case kNamespace:
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction:
      AddRefObject();
      break;
    case kThunkClosure:
    case kVTableIndClosure:
      AddRefClosure();
      break;
    default:
      break;
    }
  }
  void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
  void AddRef() const
  {
    if (IsRefCounted())
    {
      if (IsWeakRef())
        AddRefWeakRef();
      else
        AddRefInternal();
    }
  }
  void ReleaseInternal();
  void ReleaseWeakRef()
  {
    Bonus.pWeakProxy->Release();
    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;
    SetWeakRef(false);
    SetKind(kUndefined);
  }
  void Release()
  {
    if (IsRefCounted())
    {
      if (IsWeakRef())
        ReleaseWeakRef();
      else
        ReleaseInternal();
    }
  }
  UInt32 Flags;
  Extra Bonus;
  VU value;
};

class Object : public GASRefCountBase
{
public:
  virtual CheckResult SetProperty();
  virtual CheckResult GetProperty();
  virtual void GetDynamicProperty();
  virtual bool HasProperty();
  virtual void GetDescendants();
  virtual CheckResult DeleteProperty();
  virtual void Call();
  virtual CheckResult ExecutePropertyUnsafe();
  CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);
  inline VM& GetVM() const;
private:
  SPtr<Traits> pTraits;
  UPInt unk30, unk38;
};

inline void Value::AddRefObject() const
{
  if (value.VS._1.VObj)
    value.VS._1.VObj->AddRef();
}

inline void Value::AddRefClosure() const
{
  if (value.VS._2.VObj)
    value.VS._2.VObj->AddRef();
}

// src: PC_PDB_2019 0x1420810c0 (function name)
// @f4-second-body 0x1420810c0
void Value::Assign(const ASString& v)
{
  Release();
  if (v.IsNull())
  {
    value = static_cast<ASStringNode*>(0);
    SetKind(kObject);
  }
  else
  {
    SetKind(kString);
    value = v.GetNode();
    AddRefString();
  }
}

// src: PC_PDB_2019 0x1420c6890 (function name)
// @f4-second-body 0x1420c6890
// The reference the value holds let go (a pointer with its low bit set holds none: only the bit is cleared)
void Value::ReleaseInternal()
{
  switch (GetKind())
  {
  case kString:
    value.VS._1.VStr->Release();
    break;
  case kNamespace:
    {
      Instances::fl::Namespace* held = value.VS._1.VNs;
      if (reinterpret_cast<UPInt>(held) & 1)
        value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<UPInt>(held) - 1);
      else if (held)
        held->Release();
    }
    break;
  case kObject:
  case kClass:
  case kFunction:
  case kThunkFunction:
    {
      Object* held = value.VS._1.VObj;
      if (reinterpret_cast<UPInt>(held) & 1)
        value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<UPInt>(held) - 1);
      else if (held)
        held->Release();
    }
    break;
  case kThunkClosure:
  case kVTableIndClosure:
    {
      Object* held = value.VS._2.VObj;
      if (reinterpret_cast<UPInt>(held) & 1)
        value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<UPInt>(held) - 1);
      else if (held)
        held->Release();
    }
    break;
  default:
    break;
  }
}

struct ThunkInfo
{
  void (*Method)(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
  const void** ArgType;
  const char* Name;
  const char* NamespaceName;
  UPInt NsKind : 4;
  UPInt CodeType_ : 2;
  UPInt MinArgNum_ : 3;
  UPInt MaxArgNum_ : 12;
  UPInt Ellipsis_ : 1;
  UPInt DefArgNum_ : 10;
  UPInt GetMinArgNum() const { return MinArgNum_; }
  UPInt GetMaxArgNum() const { return MaxArgNum_; }
};

namespace Instances
{
namespace fl
{
class XML : public Object
{
public:
  virtual void GetKind();
  virtual void ToString();
  virtual void ToXMLString();
  virtual void GetText();
  virtual void Matches();
  virtual void DeepCopy();
  virtual void GetChild();
  virtual void GetChildren();
  virtual void GetNumChildren();
  virtual void EnableElementCaching();
  virtual void AddInScopeNamespace();
  virtual CheckResult AppendChild(const Value& child);
private:
  ASString Text;
  SPtr<XML> Parent;
};

class XMLElement : public XML
{
public:
  void AddAttr(Namespace& ns, const ASString& n, const ASString& v);
};

class GlobalObjectCPP
{
public:
  ClassTraits::Traits* GetClassTraits(const ASString& name, const Namespace& ns);
};
}
}

class NamespaceSet : public GASRefCountBase
{
public:
  UPInt GetSize() const { return Namespaces.GetSize(); }
  const Instances::fl::Namespace& Get(UPInt ind) const { return *Namespaces[ind]; }
private:
  ArrayLH<SPtr<Instances::fl::Namespace>, 2, ArrayDefaultPolicy> Namespaces;
};

class VMFile : public GASRefCountBase
{
public:
  VMAppDomain& GetAppDomain() const { return *AppDomain; }
  ASString GetInternedString(UPInt ind);
  Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
  NamespaceSet& GetInternedNamespaceSet(UPInt ind);
private:
  VM& VMRef;
  SPtr<VMAppDomain> AppDomain;
  UPInt unk38, unk40, unk48, unk50, unk58, unk60;
  UPInt unk68, unk70, unk78, unk80, unk88, unk90;
};

class VMAbcFile : public VMFile
{
public:
  const Abc::File& GetAbcFile() const { return *File; }
private:
  Ptr<Abc::File> File;
};

class Multiname
{
public:
  Multiname(VMFile& file, const Abc::Multiname& mn);
  Abc::MultinameKind GetKind() const { return static_cast<Abc::MultinameKind>(Kind & 3); }
  bool IsQName() const
  {
    const Abc::MultinameKind kind = GetKind();
    return kind == Abc::MN_QName || kind == Abc::MN_RTQName;
  }
  bool IsAnyType() const;
  Instances::fl::Namespace& GetNamespace() const { return static_cast<Instances::fl::Namespace&>(*Obj); }
  const NamespaceSet& GetNamespaceSet() const { return static_cast<const NamespaceSet&>(*Obj); }
  const Value& GetName() const { return Name; }
private:
  SInt32 Kind;
  SPtr<GASRefCountBase> Obj;
  Value Name;
};

// src: PC_PDB_2019 0x1420614a0 (function name)
// Q14: equal to the library function at its own address but for the condition of one jump
Multiname::Multiname(VMFile& file, const Abc::Multiname& mn) : Kind(mn.GetKind())
{
  if (!mn.IsAnyType())
  {
    Name = file.GetInternedString(mn.GetNameInd());
    if (Name.IsString())
    {
      const ASString str = Name.AsString();
      if (str.GetSize() > 0 && str[0] == '@')
      {
        Kind |= Abc::MN_Attr;
        Name = str.Substring(1, str.GetSize());
      }
    }
  }
  if (mn.IsQName() && !mn.IsRunTime())
  {
    if (mn.GetNamespaceInd() != 0)
      Obj = &file.GetInternedNamespace(mn.GetNamespaceInd());
  }
  else if (mn.IsMultiname())
    Obj = &file.GetInternedNamespaceSet(mn.GetNamespaceSetInd());
}

// src: PC_PDB_2019 0x1420b2d30 (function name)
// Q14: same work as the library function, not equal at its own address (register choice of the count)
bool Multiname::IsAnyType() const
{
  if (Name.IsNullOrUndefined())
    return true;
  if (Name.IsString())
  {
    const ASString name = Name.AsString();
    return name.IsEmpty() || name == "*";
  }
  return false;
}

template <class T, int Tag>
class MultinameHash
{
public:
  struct Key
  {
    ASString Name;
    SPtr<const Instances::fl::Namespace> pNs;
    Key(const ASString& name, const Instances::fl::Namespace& ns) : Name(name), pNs(&ns) {}
    bool operator==(const Key& other) const { return Name == other.Name && *pNs == *other.pNs; }
    struct HashFunctor
    {
      UPInt operator()(const Key& data) const
      {
        return static_cast<UInt32>(data.pNs->GetKind()) ^ (data.pNs->GetUri().GetHash() << 2) ^ data.Name.GetHash();
      }
    };
  };
  MultinameHash(MemoryHeap* heap) : Entries(heap) {}
  ~MultinameHash() { Entries.Clear(); }
  T* Get(const ASString& name, const Instances::fl::Namespace& ns)
  {
    const Key key(name, ns);
    const NodeType* node = Entries.GetAlt(key);
    if (node)
      return const_cast<T*>(&node->Second);
    return 0;
  }
  void Add(const ASString& name, const Instances::fl::Namespace& ns, const T& v)
  {
    Key key(name, ns);
    Entries.Add(typename NodeType::NodeRef(key, v));
  }
private:
  typedef HashNode<Key, T, typename Key::HashFunctor> NodeType;
  typedef HashSetDH<NodeType, typename NodeType::NodeHashF, typename NodeType::NodeAltHashF, Tag,
           HashsetCachedNodeEntry<NodeType, typename NodeType::NodeHashF> > HashType;
  HashType Entries;
};

class VMAppDomain : public GASRefCountBase
{
public:
  ClassTraits::Traits** GetClassTrait(const ASString& name, const Instances::fl::Namespace& ns)
  {
    ClassTraits::Traits** result = 0;
    if (ParentDomain)
      result = ParentDomain->GetClassTrait(name, ns);
    if (!result)
      result = ClassTraitsSet.Get(name, ns);
    return result;
  }
  void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* ctr)
  {
    ClassTraitsSet.Add(name, ns, ctr);
  }
private:
  VMAppDomain* ParentDomain;
  MultinameHash<ClassTraits::Traits*, 329> ClassTraitsSet;
};

enum BuiltinType
{
  // Q14: the two enumerators are named after the built-in strings they select
  AS3Builtin_true = 4,
  AS3Builtin_false = 5
};

class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};

class SlotInfo
{
public:
  enum BindingType
  {
    BT_Unknown = 0,
    BT_ValueArray,
    BT_Value,
    BT_ObjectAS,
    BT_ObjectCpp,
    BT_Boolean,
    BT_Int,
    BT_UInt,
    BT_Number,
    BT_String,
    BT_ConstChar,
    BT_Code,
    BT_Get,
    BT_Set,
    BT_GetSet
  };
  BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
  AbsoluteIndex GetAValueInd() const { return AbsoluteIndex(GetValueInd()); }
  SInt32 GetValueInd() const { return ValueInd; }
  const Instances::fl::Namespace& GetNamespace() const { return *pNs; }
  const VMAbcFile& GetFile() const { return *File; }
  const Abc::TraitInfo* GetTraitInfo() const { return TI; }
  const ClassTraits::Traits* GetDataType(VM& vm) const;
  bool IsMethod() const { return GetBindingType() == BT_Code; }
  bool IsCode() const { return GetBindingType() > BT_ConstChar; }
  bool IsReadOnly() const { return ReadOnly != 0; }
  bool IsConst() const { return IsReadOnly() || (TI != 0 && TI->GetType() == Abc::TraitInfo::tConst); }
private:
  SInt32 ReadOnly : 2;
  SInt32 DontEnum : 2;
  SInt32 DontDelete : 2;
  SInt32 Internal : 2;
  SInt32 CppBinding : 2;
  SInt32 BindType : 5;
  SInt32 ValueInd : 17;
  SInt32 Padding01;
  SPtr<const Instances::fl::Namespace> pNs;
  SPtr<const ClassTraits::Traits> CTraits;
  SPtr<VMAbcFile> File;
  const Abc::TraitInfo* TI;
};

class Slots
{
public:
  UPInt GetSlotNum() const { return FirstOwnSlotNum + VArray.GetSize(); }
  const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
  {
    if (ind < FirstOwnSlotNum)
      return Parent->GetSlotInfo(ind);
    return VArray[ind.Get() - FirstOwnSlotNum].Value;
  }
  ASStringNode* GetSlotNameNode(AbsoluteIndex ind) const
  {
    if (ind < FirstOwnSlotNum)
      return Parent->GetSlotNameNode(ind);
    return VArray[ind.Get() - FirstOwnSlotNum].Key;
  }
  class CIterator
  {
  public:
    CIterator(const Slots& slots, AbsoluteIndex index) : Index(index), pSlots(&slots) {}
    bool operator>(const CIterator& other) const { return pSlots == other.pSlots && Index > other.Index; }
    CIterator& operator--()
    {
      if (Index.IsValid())
        --Index;
      return *this;
    }
    const SlotInfo& GetSlotInfo() const { return pSlots->GetSlotInfo(Index); }
    ASString GetName() const { return ASString(pSlots->GetSlotNameNode(Index)); }
  private:
    AbsoluteIndex Index;
    const Slots* pSlots;
  };
  CIterator RBegin() const { return CIterator(*this, AbsoluteIndex(GetSlotNum() - 1)); }
  CIterator REnd() const { return CIterator(*this, AbsoluteIndex(-1)); }
private:
  struct Pair
  {
    SPtr<ASStringNode> Key;
    SPInt Prev;
    SlotInfo Value;
  };
  UPInt FirstOwnSlotNum;
  const Slots* Parent;
  ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
  void* Set;
};

class VTable : public NewOverrideBase<331>
{
public:
  const Value& GetRaw(AbsoluteIndex ind) const { return VTMethods[ind.Get()]; }
  Value GetValue(AbsoluteIndex ind) const;
private:
  Traits* pTraits;
  ArrayLH<Value, 331, ArrayDefaultPolicy> VTMethods;
};

// src: PC_PDB_2019 0x1420ae590 (function name)
// Q14: same work as the library function, not verified at its own address
Value VTable::GetValue(AbsoluteIndex ind) const
{
  const Value& v = GetRaw(ind);
  return v.IsMethodInd() ? Value(ind.Get(), pTraits, Value::kVTableInd) : v;
}

class Traits : public GASRefCountBase, public Slots
{
public:
  enum QNameFormat
  {
    qnfWithColons = 0,
    qnfWithDot = 1
  };
  virtual void MakeObject();
  virtual void SetupSlotValues();
  virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const;
  virtual void GetName();
  virtual VMAbcFile* GetFilePtr() const;
  VM& GetVM() const { return *pVM; }
  VTable& GetVT() const;
  const Traits* GetParent() const { return pParent; }
  VMAppDomain& GetAppDomain() const;
  bool IsUserDefined() const { return ((static_cast<UPInt>(Flags) >> 4) & 1) != 0; }
  bool IsClassTraits() const { return ((static_cast<UPInt>(Flags) >> 5) & 1) != 0; }
  bool IsInstanceTraits() const { return !IsClassTraits(); }
private:
  AbsoluteIndex FirstOwnSlotInd;
  UPInt FixedValueSlotNumber;
  unsigned int MemSize;
  SPInt Flags;
  int TraitsType;
  VM* pVM;
  SPtr<Object> pConstructor;
  SPtr<const Traits> pParent;
  VTable* pVTable;
  UPInt unkA0, unkA8, unkB0, unkB8, unkC0;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{
public:
  UPInt GetInterfaceNum() const { return ImplInterfaces.GetSize(); }
  const Multiname& GetInterface(UPInt ind) const { return ImplInterfaces[ind]; }
  bool IsOfType(const Traits& other) const;
private:
  UPInt unkC8, unkD0;
  ArrayLH<Multiname, 2, ArrayDefaultPolicy> ImplInterfaces;
};

class UserDefined : public AS3::Traits
{
public:
  VMAbcFile& GetFile() const;
  const Abc::Instance& GetInstanceInfo() const { return pClassInfo->GetInstanceInfo(); }
private:
  UPInt unkC8, unkD0, unkD8;
  const Abc::ClassInfo* pClassInfo;
};

namespace fl
{
class XML : public InstanceTraits::Traits
{
public:
  Pickable<Instances::fl::XMLElement> MakeInstanceElement(InstanceTraits::Traits& t, Instances::fl::Namespace& ns,
                              const ASString& n, Instances::fl::XML* p = 0);
};
}
}

namespace ClassTraits
{
class Traits : public AS3::Traits
{
public:
  InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
private:
  SPtr<InstanceTraits::Traits> ITraits;
};

class ClassClass : public Traits
{
};
}

extern const TypeInfo AS3_fl_TypeErrorTI;

// Q14: the value containers of the machine, members named by offset where the debug information gives no name here
struct ValueStack
{
  Value* pCurrent;
  void* pCurrentPage;
  void* pReservedPage;
  MemoryHeap* pHeap;
};

struct ValueRegisterFile
{
  void* pPage;
  Value* pRF;
  UPInt ReservedNum;
  UPInt MaxReservedPageSize;
  MemoryHeap* pHeap;
};

struct ValueArrayDH
{
  ArrayLH<Value, 2, ArrayDefaultPolicy> Values;
  MemoryHeap* pHeap;
};

struct CallFrameArray
{
  UPInt unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
  UPInt unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
  UPInt unk80, unk88, unk90, unk98, unkA0, unkA8;
};

class VM
{
public:
  virtual ~VM();
  enum ErrorID
  {
    eConvertToPrimitiveError = 1050
  };
  class Error
  {
  public:
    Error(ErrorID id, VM& vm);
  private:
    ErrorID ID;
    ASString Message;
  };
  void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, AS3_fl_TypeErrorTI); }
  StringManager& GetStringManager() const { return StringManagerRef; }
  MemoryHeap* GetMemoryHeap() const { return MHeap; }
  VMAppDomain& GetSystemDomain() const { return *SystemDomain; }
  Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
  ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass; }
  const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain)
  {
    ClassTraits::Traits* ctr = GetClassTraits(name, ns, appDomain);
    if (ctr == 0)
    {
      ctr = GlobalObject->GetClassTraits(name, ns);
      if (ctr)
        SystemDomain->AddClassTrait(name, ns, ctr);
    }
    return ctr;
  }
private:
  friend class XMLSupportImpl;
  ClassTraits::Traits* GetClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain)
  {
    ClassTraits::Traits** ctr = appDomain.GetClassTrait(name, ns);
    if (ctr == 0)
      return 0;
    return *ctr;
  }
  InstanceTraits::Traits& GetFunctReturnType(const Value& v, VMAppDomain& appDomain);
  void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
  InstanceTraits::Traits& GetFunctReturnType(const ThunkInfo& func, VMAppDomain& appDomain);
  const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
  bool Initialized;
  bool InDestructor;
  bool LoadingAbcFile;
  StringManager& StringManagerRef;
  void* GC;
  void* UI;
  int InInitializer;
  MemoryHeap* MHeap;
  void* XMLSupport_;
  ValueStack OpStack;
  ValueRegisterFile RegisterFile;
  ValueArrayDH ScopeStack;
  bool HandleException;
  Value ExceptionObj;
  ArrayLH<Object*, 2, ArrayDefaultPolicy> GlobalObjects;
  CallFrameArray CallStack;
  SPtr<VMAppDomain> SystemDomain;
  SPtr<VMAppDomain> CurrentDomain;
  SPtr<Instances::fl::Namespace> PublicNamespace;
  SPtr<Instances::fl::Namespace> AS3Namespace, VectorNamespace, ProxyNamespace, XMLNamespace;
  SPtr<ClassTraits::ClassClass> TraitsClassClass;
  SPtr<ClassTraits::Traits> TraitsObject;
  SPtr<ClassTraits::Traits> TraitsNamespace, TraitsFunction, TraitsBoolean, TraitsNumber, TraitsInt;
  SPtr<ClassTraits::Traits> TraitsUint, TraitsString, TraitsArray, TraitsQName, TraitsCatch;
  SPtr<ClassTraits::Traits> TraitsVector, TraitsVector_int, TraitsVector_uint, TraitsVector_Number, TraitsVector_String;
  SPtr<ClassTraits::Traits> TraitsApplicationDomain, TraitsDomain;
  SPtr<InstanceTraits::Traits> TraitsNull, TraitsVoid, NoFunctionTraits;
  SPtr<Instances::fl::Namespace> DefXMLNamespace;
  SPtr<InstanceTraits::Traits> TraitaGlobalObject;
  Instances::fl::GlobalObjectCPP* GlobalObject;
};

inline VM& Object::GetVM() const
{
  return pTraits->GetVM();
}

inline VMAppDomain& Traits::GetAppDomain() const
{
  const VMAbcFile* file = GetFilePtr();
  if (file)
    return file->GetAppDomain();
  return GetVM().GetSystemDomain();
}

// src: PC_PDB_2019 0x1420a6700 (function name)
// Q14: a shortened stand-in body, not verified at its own address: function objects, thunk functions and plain method
// indices are left out; it shows that the value is only read
InstanceTraits::Traits& VM::GetFunctReturnType(const Value& v, VMAppDomain& appDomain)
{
  const Value::KindType kind = v.GetKind();
  switch (kind)
  {
  case Value::kThunk:
  case Value::kThunkClosure:
    return GetFunctReturnType(v.AsThunk(), appDomain);
  case Value::kVTableInd:
  case Value::kVTableIndClosure:
    {
      const Value& f = v.GetTraits().GetVT().GetRaw(AbsoluteIndex(v.AsInt()));
      if (f.IsMethodInd())
      {
        VMAbcFile& file = *f.GetTraits().GetFilePtr();
        const ClassTraits::Traits* ctr = Resolve2ClassTraits(file, file.GetAbcFile().GetConstPool().GetMultiname(file.GetAbcFile().GetMethods().Get(f.AsInt()).GetRetTypeInd()));
        if (ctr)
          return ctr->GetInstanceTraits();
      }
      else
        return GetFunctReturnType(f.AsThunk(), appDomain);
    }
    break;
  default:
    break;
  }
  return TraitsObject->GetInstanceTraits();
}

// src: PC_PDB_2019 0x142087920 (function name)
// Q14: the body is a stand-in written from the function's behaviour, not verified at its own address; it shows that the
// value is only read
CheckResult Value::Convert2String(ASString& result) const
{
  ASStringManager& mng = *result.GetManager();
  switch (GetKind())
  {
  case kUndefined:
    result = mng.CreateConstString("undefined");
    break;
  case kBoolean:
    result = mng.CreateConstString(value.VS._1.VBool ? "true" : "false");
    break;
  case kInt:
    {
      const SInt32 number = value.VS._1.VInt;
      String str;
      Format(str, "{0}", number);
      result = mng.CreateString(str.ToCStr(), str.GetSize());
    }
    break;
  case kUInt:
    {
      const UInt32 number = value.VS._1.VUInt;
      String str;
      Format(str, "{0}", number);
      result = mng.CreateString(str.ToCStr(), str.GetSize());
    }
    break;
  case kNumber:
    {
      char buffer[40];
      const UPInt size = SF_ECMA_dtostr(buffer, sizeof(buffer), value.VNumber);
      result = mng.CreateString(buffer, size);
    }
    break;
  case kThunk:
  case kVTableInd:
  case kThunkClosure:
  case kVTableIndClosure:
    result = mng.CreateConstString("function Function() {}");
    break;
  case kInstanceTraits:
  case kClassTraits:
    result = mng.CreateEmptyString();
    break;
  case kString:
    if (IsNull())
      result = mng.CreateConstString("null");
    else
      result = AsString();
    break;
  case kNamespace:
    result = value.VS._1.VNs->GetUri();
    break;
  case kObject:
  case kClass:
  case kFunction:
  case kThunkFunction:
    if (IsNull())
      result = mng.CreateConstString("null");
    else
    {
      Value v;
      if (!value.VS._1.VObj->GetDefaultValueUnsafe(v, hintString))
        return false;
      if (v.IsObject())
      {
        VM& vm = value.VS._1.VObj->GetVM();
        vm.ThrowTypeError(VM::Error(VM::eConvertToPrimitiveError, vm));
        return false;
      }
      return v.Convert2String(result);
    }
    break;
  default:
    break;
  }
  return true;
}

class XMLSupport : public GASRefCountBase
{
public:
  virtual void Reserved18();
  virtual void Reserved20();
  virtual void Reserved28();
  virtual void Reserved30();
  virtual void Reserved38();
  virtual void Reserved40();
  virtual void Reserved48();
  virtual void Reserved50();
  virtual InstanceTraits::fl::XML& GetITraitsXML() const;
private:
  bool Enabled;
};

class XMLSupportImpl : public XMLSupport
{
private:
  static ASString GetQualifiedName(const Instances::fl::Namespace& ns, const ASString& name, Traits::QNameFormat f = Traits::qnfWithColons);
  void DescribeMetaData(VM& vm, Instances::fl::XMLElement& xml, const VMAbcFile& file, const Abc::TraitInfo& ti) const;
  void DescribeTraits(VM& vm, Instances::fl::XMLElement& xml, const Traits& tr) const;
  VM& VMRef;
  SPtr<ClassTraits::Traits> TraitsXML;
  SPtr<ClassTraits::Traits> TraitsXMLList;
};

// src: PC_PDB_2019 0x1420ab1d0 (function name)
// @f4-second-body 0x1420ab1d0
ASString XMLSupportImpl::GetQualifiedName(const Instances::fl::Namespace& ns, const ASString& name, Traits::QNameFormat f)
{
  if (ns.GetUri().IsEmpty())
    return name;

  if (f == Traits::qnfWithColons)
    return ns.GetUri() + "::" + name;
  return ns.GetUri() + "." + name;
}

// src: PC_PDB_2019 0x14208be80
void XMLSupportImpl::DescribeTraits(VM& vm, Instances::fl::XMLElement& xml, const Traits& tr) const
{
  StringManager& sm = vm.GetStringManager();
  Instances::fl::Namespace& ns = vm.GetPublicNamespace();
  const ASString _true = sm.GetBuiltin(AS3Builtin_true);
  const ASString _false = sm.GetBuiltin(AS3Builtin_false);
  const ASString _type = sm.CreateConstString("type");
  const ASString _optional = sm.CreateConstString("optional");
  const ASString _parameter = sm.CreateConstString("parameter");
  const ASString _index = sm.CreateConstString("index");

  const Traits* parent = tr.IsClassTraits() ? &vm.GetClassTraitsClassClass() : tr.GetParent();
  InstanceTraits::fl::XML& itr_xml = GetITraitsXML();

  if (parent)
  {
    const ASString _ec = sm.CreateConstString("extendsClass");
    do
    {
      Pickable<Instances::fl::XMLElement> extends = itr_xml.MakeInstanceElement(itr_xml, ns, _ec);
      if (!xml.AppendChild(Value(extends)))
        return;
      extends->AddAttr(ns, _type, parent->GetQualifiedName());
      parent = parent->GetParent();
    } while (parent);
  }

  if (tr.IsInstanceTraits())
  {
    const ASString _ii = sm.CreateConstString("implementsInterface");
    HashSetDH<ASString, FixedSizeHash<ASString>, FixedSizeHash<ASString>, 2,
              HashsetCachedEntry<ASString, FixedSizeHash<ASString> > > hii(vm.GetMemoryHeap());
    const Traits* itr = &tr;
    ASString name = sm.CreateEmptyString();
    do
    {
      if (itr->IsUserDefined())
      {
        const InstanceTraits::UserDefined& ud = static_cast<const InstanceTraits::UserDefined&>(*itr);
        const Abc::Interfaces& ii = ud.GetInstanceInfo().GetInterfaces();
        const Abc::ConstPool& cp = ud.GetFile().GetAbcFile().GetConstPool();
        const UPInt isize = ii.GetSize();
        for (UPInt i = 0; i < isize; ++i)
        {
          const Multiname mn(ud.GetFile(), cp.GetMultiname(ii.Get(static_cast<UInt32>(i))));
          if (mn.GetName().Convert2String(name) && hii.Get(name) == 0)
          {
            hii.Add(name);
            Pickable<Instances::fl::XMLElement> implements = itr_xml.MakeInstanceElement(itr_xml, ns, _ii);
            if (!xml.AppendChild(Value(implements)))
              return;
            const Instances::fl::Namespace* pns = 0;
            if (mn.IsQName())
              pns = &mn.GetNamespace();
            else
            {
              const NamespaceSet& nss = mn.GetNamespaceSet();
              const UPInt nss_size = nss.GetSize();
              for (UPInt j = 0; j < nss_size; ++j)
              {
                const Instances::fl::Namespace& cur_ns = nss.Get(j);
                if (vm.Resolve2ClassTraits(name, cur_ns, ud.GetFile().GetAppDomain()))
                {
                  pns = &cur_ns;
                  break;
                }
              }
            }
            if (pns == 0)
              pns = &ns;
            implements->AddAttr(ns, _type, GetQualifiedName(*pns, name));
          }
        }
      }
      else
      {
        const InstanceTraits::Traits& bitr = static_cast<const InstanceTraits::Traits&>(*itr);
        const UPInt isize = bitr.GetInterfaceNum();
        for (UPInt i = 0; i < isize; ++i)
        {
          if (bitr.GetInterface(i).GetName().Convert2String(name) && hii.Get(name) == 0)
          {
            hii.Add(name);
            Pickable<Instances::fl::XMLElement> implements = itr_xml.MakeInstanceElement(itr_xml, ns, _ii);
            if (!xml.AppendChild(Value(implements)))
              return;
            implements->AddAttr(ns, _type, GetQualifiedName(bitr.GetInterface(i).GetNamespace(), name));
          }
        }
      }
      itr = itr->GetParent();
    } while (itr);
  }

  if (tr.IsUserDefined() && tr.IsInstanceTraits())
  {
    const InstanceTraits::UserDefined& ud = static_cast<const InstanceTraits::UserDefined&>(tr);
    VMAbcFile& file = ud.GetFile();
    const Abc::MethodInfo& mi = file.GetAbcFile().GetMethods().Get(ud.GetInstanceInfo().GetMethodInfoInd());
    const UPInt param_num = mi.GetParamCount();
    if (param_num > 0)
    {
      const UPInt req_param_num = param_num - mi.GetOptionalParamCount();
      const ASString _constructor = sm.CreateConstString("constructor");
      Pickable<Instances::fl::XMLElement> constructor = itr_xml.MakeInstanceElement(itr_xml, ns, _constructor);
      if (!xml.AppendChild(Value(constructor)))
        return;
      for (UPInt i = 0; i < param_num; ++i)
      {
        const Multiname mn(file, file.GetAbcFile().GetConstPool().GetMultiname(mi.GetParamTypeInd(i)));
        const ASString type = mn.IsAnyType()
          ? sm.CreateConstString("*")
          : GetQualifiedName(mn.GetNamespace(), mn.GetName().AsString());
        LongFormatter f(i + 1);
        Pickable<Instances::fl::XMLElement> param = itr_xml.MakeInstanceElement(itr_xml, ns, _parameter);
        if (!constructor->AppendChild(Value(param)))
          return;
        f.Convert();
        param->AddAttr(ns, _index, vm.GetStringManager().CreateString(f.ToCStr(), f.Scaleform_LongFormatter_GetSize()));
        param->AddAttr(ns, _type, type);
        param->AddAttr(ns, _optional, i >= req_param_num ? _true : _false);
      }
    }
  }

  {
    const ASString _access = sm.CreateConstString("access");
    const ASString _accessor = sm.CreateConstString("accessor");
    const ASString _method = sm.CreateConstString("method");
    const ASString _declaredBy = sm.CreateConstString("declaredBy");
    const ASString _const = sm.CreateConstString("constant");
    const ASString _var = sm.CreateConstString("variable");
    const ASString _returnType = sm.CreateConstString("returnType");
    const ASString _uri = sm.CreateConstString("uri");
    const ASString _name = sm.CreateConstString("name");

    MultinameHash<bool, 2> handled(vm.GetMemoryHeap());
    for (Slots::CIterator it = tr.RBegin(); it > tr.REnd(); --it)
    {
      const SlotInfo& si = it.GetSlotInfo();
      if (si.GetNamespace() == ns)
      {
        const ASString name = it.GetName();
        if (handled.Get(name, si.GetNamespace()) != 0)
          continue;

        handled.Add(name, si.GetNamespace(), true);
        const SlotInfo::BindingType bt = si.GetBindingType();
        Pickable<Instances::fl::XMLElement> elem;
        if (si.IsCode())
        {
          elem = itr_xml.MakeInstanceElement(itr_xml, ns, si.IsMethod() ? _method : _accessor);
          if (!xml.AppendChild(Value(elem)))
            return;
          elem->AddAttr(ns, _name, name);
          if (!si.IsMethod())
          {
            const char* access = 0;
            switch (bt)
            {
            case SlotInfo::BT_Get:
              access = "readonly";
              break;
            case SlotInfo::BT_Set:
              access = "writeonly";
              break;
            case SlotInfo::BT_GetSet:
              access = "readwrite";
              break;
            default:
              break;
            }
            const ASString _access_name = sm.CreateConstString(access);
            elem->AddAttr(ns, _access, _access_name);
          }
          if (!si.GetNamespace().GetUri().IsEmpty())
            elem->AddAttr(ns, _uri, si.GetNamespace().GetUri());
          // Q14: the method value and what is read through it live in their own block
          {
            const Value func = tr.GetVT().GetValue(si.GetAValueInd() + (bt == SlotInfo::BT_Set ? 1 : 0));
            const Value::KindType kind = func.GetKind();
            const InstanceTraits::Traits& rtr = vm.GetFunctReturnType(func, tr.GetAppDomain());
            ASString type = rtr.IsOfType(vm.GetClassTraitsClassClass().GetInstanceTraits())
              ? sm.CreateConstString("*")
              : rtr.GetQualifiedName();
            if (kind == Value::kVTableInd)
            {
              const Value& method = func.GetTraits().GetVT().GetRaw(AbsoluteIndex(func.AsInt()));
              const SInt32 method_ind = method.AsInt();
              const Traits& method_tr = method.GetTraits();
              VMAbcFile& file = *method_tr.GetFilePtr();
              if (bt == SlotInfo::BT_Set)
              {
                const Abc::MethodInfo& mi = file.GetAbcFile().GetMethods().Get(method_ind);
                const Multiname mn(file, file.GetAbcFile().GetConstPool().GetMultiname(mi.GetParamTypeInd(0)));
                type = mn.IsAnyType()
                  ? sm.CreateConstString("*")
                  : GetQualifiedName(mn.GetNamespace(), mn.GetName().AsString());
              }
              elem->AddAttr(ns, si.IsMethod() ? _returnType : _type, type);
              elem->AddAttr(ns, _declaredBy, method_tr.GetQualifiedName());
              if (si.IsMethod())
              {
                const SInt32 ind = method.AsInt();
                VMAbcFile& mfile = *method_tr.GetFilePtr();
                const Abc::File& abc_file = mfile.GetAbcFile();
                const Abc::MethodInfo& mi = abc_file.GetMethods().Get(ind);
                const UPInt param_num = mi.GetParamCount();
                const UPInt req_param_num = param_num - mi.GetOptionalParamCount();
                for (UPInt i = 0; i < param_num; ++i)
                {
                  LongFormatter f(i + 1);
                  Pickable<Instances::fl::XMLElement> param = itr_xml.MakeInstanceElement(itr_xml, ns, _parameter);
                  if (!elem->AppendChild(Value(param)))
                    return;
                  f.Convert();
                  param->AddAttr(ns, _index, vm.GetStringManager().CreateString(f.ToCStr(), f.Scaleform_LongFormatter_GetSize()));
                  const Multiname mn(mfile, abc_file.GetConstPool().GetMultiname(mi.GetParamTypeInd(i)));
                  if (mn.IsAnyType())
                    param->AddAttr(ns, _type, sm.CreateConstString("*"));
                  else
                    param->AddAttr(ns, _type, GetQualifiedName(mn.GetNamespace(), mn.GetName().AsString()));
                  param->AddAttr(ns, _optional, i >= req_param_num ? _true : _false);
                }
              }
              if (si.GetTraitInfo())
                DescribeMetaData(vm, *elem, file, *si.GetTraitInfo());
            }
            else
            {
              elem->AddAttr(ns, si.IsMethod() ? _returnType : _type, type);
              if (si.IsMethod())
              {
                const ThunkInfo& thunk = func.AsThunk();
                if (thunk.GetMinArgNum() != 0 || thunk.GetMaxArgNum() != 0xFFF)
                {
                  const unsigned int arg_num = static_cast<unsigned int>(thunk.GetMaxArgNum() == 0xFFF ? thunk.GetMinArgNum() : thunk.GetMaxArgNum());
                  for (unsigned int i = 0; i < arg_num; ++i)
                  {
                    LongFormatter f(i + 1);
                    Pickable<Instances::fl::XMLElement> param = itr_xml.MakeInstanceElement(itr_xml, ns, _parameter);
                    if (!elem->AppendChild(Value(param)))
                      return;
                    f.Convert();
                    param->AddAttr(ns, _index, vm.GetStringManager().CreateString(f.ToCStr(), f.Scaleform_LongFormatter_GetSize()));
                    param->AddAttr(ns, _optional, i >= func.AsThunk().GetMinArgNum() ? _true : _false);
                  }
                }
              }
            }
          }
        }
        else
        {
          elem = itr_xml.MakeInstanceElement(itr_xml, ns, si.IsConst() ? _const : _var);
          if (!xml.AppendChild(Value(elem)))
            return;
          elem->AddAttr(ns, _name, name);
          const ClassTraits::Traits* ctr = si.GetDataType(vm);
          if (ctr)
            elem->AddAttr(ns, _type, ctr->GetQualifiedName());
          if (!si.GetNamespace().GetUri().IsEmpty())
            elem->AddAttr(ns, _uri, si.GetNamespace().GetUri());
          if (si.GetTraitInfo())
            DescribeMetaData(vm, *elem, si.GetFile(), *si.GetTraitInfo());
        }
      }
    }
  }

  if (tr.IsClassTraits())
  {
    const ASString _factory = sm.CreateConstString("factory");
    Pickable<Instances::fl::XMLElement> factory = itr_xml.MakeInstanceElement(itr_xml, ns, _factory, &xml);
    if (!xml.AppendChild(Value(factory)))
      return;
    factory->AddAttr(ns, _type, tr.GetQualifiedName());
    DescribeTraits(vm, *factory, static_cast<const ClassTraits::Traits&>(tr).GetInstanceTraits());
  }
}
}
}
}
}   // namespace f4m_14208be80

// @f4 0x1420dcfe0
// Scaleform::GFx::AS3::VM::exec_applytype   as3_vm.cpp:4135
namespace f4m_1420dcff0 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            struct TypeInfo;
        }
    }
}

// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_TypeErrorTI;

// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        T& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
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
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct ThunkInfo;
            struct TypeInfo;
            class Value;
            class VMFile;

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    bool IsLate() const { return ((Kind >> 2) & 1) != 0; }
                    bool IsRunTime() const { return (Kind & 3) == 1 && !IsLate(); }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    unsigned Kind;
                };
            }

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pCurrent;
            };

            class XMLSupport
            {
            public:
                bool IsEnabled() const { return Enabled; }

                char unk00[0x28];
                bool Enabled;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eNotImplementedError = 1001,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eTypeAppOfNonParamType = 1127,
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
                void exec_applytype(UInt32 arg_count);
                bool IsException() const { return HandleException; }
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, AS3_fl_TypeErrorTI); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* XMLSupport_;
                ValueStack OpStack;
                void* unk48[12];
                bool HandleException;
            };

            class Object;
            class Class;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kThunkFunction = 15
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}

                static const Value& GetUndefined();
                void Assign(const ASString& v);
                void Assign(const Value& other);
                void SetNull();
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VPtr == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObject() const { return (Object*)value.VPtr; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);
                void Assign(Class* v);
                bool IsClass() const { return GetKind() == kClass; }
                Class& AsClass() const { return *(Class*)value.VPtr; }

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                } value;
            };

            // stand-in: only the Call slot is reached here
            class Object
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
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* argv);
            };

            // stand-in: only the ApplyTypeArgs slot is reached here
            class Class : public Object
            {
            public:
                virtual void vf50();
                virtual void vf58();
                virtual void vf60();
                virtual void vf68();
                virtual void vf70();
                virtual void vf78();
                virtual void vf80();
                virtual void vf88();
                virtual void vf90();
                virtual void vf98();
                virtual void vfa0();
                virtual void vfa8();
                virtual Class& ApplyTypeArgs(unsigned argc, const Value* argv);
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_f;
extern unsigned int DAT_146577d28;
void __cdecl GetUndefined_2_destroy_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&v_f) Value();
                    atexit(GetUndefined_2_destroy_v);
                }
                return v_f;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
            struct ArrayDH
            {
                T* Data;
                UPInt Size;
                SizePolicy Policy;
                MemoryHeap* pHeap;
            };

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack.Top0())
                {
                    CheckObject(ArgObject);
                }

                Value& ArgObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            // src: PC_PDB_2019 0x1420dcff0
            void VM::exec_applytype(UInt32 arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;

                if (!args.ArgObject.IsClass())
                    return ThrowTypeError(Error(eTypeAppOfNonParamType, *this));

                args.ArgObject.Assign(&args.ArgObject.AsClass().ApplyTypeArgs(args.ArgNum, args.GetCallArgs()));
            }
        }
    }
}
}   // namespace f4m_1420dcff0

// @f4 0x1420ddaa0
// Scaleform::GFx::AS3::VM::exec_call   as3_vm.cpp:3017
namespace f4m_1420ddab0 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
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
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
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
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            struct ThunkInfo;
            struct TypeInfo;
            class Value;

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }
                void PopBack();

                Value* pCurrent;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                void exec_call(UInt32 arg_count);
                bool IsException() const { return HandleException; }
                void ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv);

            private:
                void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack);

            public:
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e);

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                InstanceTraits::Traits& GetITraitsNumber() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[5];
                ValueStack OpStack;
                void* unk48[8];
                ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                bool HandleException;
            };

            class Object;
            class Value;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                        Release();
                }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            Scaleform_Memory_pGlobalHeap->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.VObj1 = 0;
                        value.VS.VObj2 = 0;
                    }
                    else
                        ReleaseInternal();
                }

                Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
                enum PopPickType { PopPick };
                SF_INLINE Value(ValueStack& s, PopPickType) : Flags(s.Top0().Flags), Bonus(s.Top0().Bonus), value(s.Top0().value) { --s.pCurrent; }
                Value(InstanceTraits::Traits& tr) { Bonus.pWeakProxy = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                static const Value& GetUndefined();
                void AssignUnsafe(const Value& other);
                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++(Bonus.pWeakProxy)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = Bonus.pWeakProxy;
                    if (--p->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS.VObj1 == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                void PickUnsafe(Value& other)
                {
                    _mm_prefetch((const char*)&other, _MM_HINT_T1);
                    memcpy(this, &other, sizeof(Value));
                    other.Flags = 0;
                }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                union BonusU
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_f;
extern unsigned int DAT_146577d28;
// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_TypeErrorTI;
void __cdecl GetUndefined_2_destroy_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            SF_INLINE void ValueStack::PopBack()
            {
                pCurrent->~Value();
                --pCurrent;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            inline void VM::ThrowTypeError(const Error& e) { ThrowErrorInternal(e, AS3_fl_TypeErrorTI); }

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack, Value::PopPick)
                {
                    CheckObject(ArgObject);
                }

                Value ArgObject;
            };

            struct ReadArgsObjectValue : public ReadArgsObject
            {
                ReadArgsObjectValue(VM& vm, UInt32 arg_count) : ReadArgsObject(vm, arg_count), ArgValue(OpStack, Value::PopPick) {}

                Value ArgValue;
            };

            SF_INLINE void VM::ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv)
            {
                Value result(Value::GetUndefined());
                ExecuteInternalUnsafe(func, _this, result, argc, argv, true);
            }

            // src: PC_PDB_2019 0x1420ddab0
            void VM::exec_call(UInt32 arg_count)
            {
                ReadArgsObjectValue args(*this, arg_count);
                if (IsException())
                    return;
                ExecuteUnsafe(args.ArgValue, args.ArgObject, arg_count, args.GetCallArgs());
            }

            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&v_f) Value();
                    atexit(GetUndefined_2_destroy_v);
                }
                return v_f;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
                    void exec_1OpNumber();

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };


            }
        }
    }
}
}   // namespace f4m_1420ddab0

// @f4 0x1420de170
// Scaleform::GFx::AS3::VM::exec_callmethod   as3_vm.cpp:2806
#pragma push_macro("SF_INLINE")
namespace f4m_1420de180 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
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
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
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
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            struct ThunkInfo;
            class Traits;
            struct TypeInfo;
            class Value;

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }
                void PopBack();

                Value* pCurrent;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                void exec_callmethod(UInt32 method_index, UInt32 arg_count);
                Traits& GetValueTraits(const Value& v) const;
                bool IsException() const { return HandleException; }
                void ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv);

            private:
                void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack);
                void ExecuteVTableIndUnsafe(UInt32 ind, const Traits& tr, Value& _this, unsigned argc, const Value* argv);

            public:
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e);

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                InstanceTraits::Traits& GetITraitsNumber() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[5];
                ValueStack OpStack;
                void* unk48[8];
                ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                bool HandleException;
            };

            class Object;
            class Value;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                        Release();
                }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            Scaleform_Memory_pGlobalHeap->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.VObj1 = 0;
                        value.VS.VObj2 = 0;
                    }
                    else
                        ReleaseInternal();
                }

                Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
                enum PopPickType { PopPick };
                SF_INLINE Value(ValueStack& s, PopPickType) : Flags(s.Top0().Flags), Bonus(s.Top0().Bonus), value(s.Top0().value) { --s.pCurrent; }
                Value(InstanceTraits::Traits& tr) { Bonus.pWeakProxy = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                static const Value& GetUndefined();
                void AssignUnsafe(const Value& other);
                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++(Bonus.pWeakProxy)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = Bonus.pWeakProxy;
                    if (--p->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS.VObj1 == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                void PickUnsafe(Value& other)
                {
                    _mm_prefetch((const char*)&other, _MM_HINT_T1);
                    memcpy(this, &other, sizeof(Value));
                    other.Flags = 0;
                }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                union BonusU
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_f;
extern unsigned int DAT_146577d28;
// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_TypeErrorTI;
void __cdecl GetUndefined_2_destroy_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            SF_INLINE void ValueStack::PopBack()
            {
                pCurrent->~Value();
                --pCurrent;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            inline void VM::ThrowTypeError(const Error& e) { ThrowErrorInternal(e, AS3_fl_TypeErrorTI); }

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack, Value::PopPick)
                {
                    CheckObject(ArgObject);
                }

                Value ArgObject;
            };

            struct ReadArgsObjectValue : public ReadArgsObject
            {
                ReadArgsObjectValue(VM& vm, UInt32 arg_count) : ReadArgsObject(vm, arg_count), ArgValue(OpStack, Value::PopPick) {}

                Value ArgValue;
            };

            SF_INLINE void VM::ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv)
            {
                Value result(Value::GetUndefined());
                ExecuteInternalUnsafe(func, _this, result, argc, argv, true);
            }

            // src: PC_PDB_2019 0x1420de180
            void VM::exec_callmethod(UInt32 method_index, UInt32 arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                const Traits& tr = GetValueTraits(args.ArgObject);
                ExecuteVTableIndUnsafe(method_index, tr, args.ArgObject, arg_count, args.GetCallArgs());
            }

            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&v_f) Value();
                    atexit(GetUndefined_2_destroy_v);
                }
                return v_f;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
                    void exec_1OpNumber();

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };


            }
        }
    }
}
}   // namespace f4m_1420de180
#pragma pop_macro("SF_INLINE")

// @f4 0x1420de350
// Scaleform::GFx::AS3::VM::exec_callobject   as3_vm.cpp:3034
#pragma push_macro("SF_INLINE")
namespace f4m_1420de360 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            struct TypeInfo;
        }
    }
}

// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_TypeErrorTI;

// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        T& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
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
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct ThunkInfo;
            struct TypeInfo;
            class Value;
            class VMFile;

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    bool IsLate() const { return ((Kind >> 2) & 1) != 0; }
                    bool IsRunTime() const { return (Kind & 3) == 1 && !IsLate(); }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    unsigned Kind;
                };
            }

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pCurrent;
            };

            class XMLSupport
            {
            public:
                bool IsEnabled() const { return Enabled; }

                char unk00[0x28];
                bool Enabled;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eNotImplementedError = 1001,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
                void exec_callobject(UInt32 arg_count);
                bool IsException() const { return HandleException; }
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, AS3_fl_TypeErrorTI); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* XMLSupport_;
                ValueStack OpStack;
                void* unk48[12];
                bool HandleException;
            };

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kString = 10,
                    kObject = 12,
                    kThunkFunction = 15
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}

                static const Value& GetUndefined();
                void Assign(const ASString& v);
                void Assign(const Value& other);
                void SetNull();
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VPtr == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObject() const { return (Object*)value.VPtr; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                } value;
            };

            // stand-in: only the Call slot is reached here
            class Object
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
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_f;
extern unsigned int DAT_146577d28;
void __cdecl GetUndefined_2_destroy_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&v_f) Value();
                    atexit(GetUndefined_2_destroy_v);
                }
                return v_f;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
            struct ArrayDH
            {
                T* Data;
                UPInt Size;
                SizePolicy Policy;
                MemoryHeap* pHeap;
            };

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack.Top0())
                {
                    CheckObject(ArgObject);
                }

                Value& ArgObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            // src: PC_PDB_2019 0x1420de360
            void VM::exec_callobject(UInt32 arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                args.ArgObject.GetObject()->Call(Value::GetUndefined(), args.ArgObject, arg_count, args.GetCallArgs());
            }
        }
    }
}
}   // namespace f4m_1420de360
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e0570
// Scaleform::GFx::AS3::VM::exec_callsupermethod   as3_vm.cpp:2834
namespace f4m_1420e0580 {
// src: Reasoned layout from the virtual heap operations.
namespace Scaleform {
struct AllocInfo;
class MemoryHeap {
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t, size_t, const AllocInfo*);
    virtual void* Alloc(size_t, const AllocInfo*);
    virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*);
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*);
    virtual void* Realloc(void*, size_t);
    virtual MemoryHeap* GetAllocHeap(const void*);
    virtual void Free(void*);
};

// src: Reasoned from the heap-backed arrays in the VM and argument reader.
struct ArrayDefaultPolicy {
    size_t Capacity;
};

template<class T, unsigned Stat, class Policy>
class ArrayDH {
public:
    T* Data;
    size_t Size;
    Policy CapacityPolicy;
    MemoryHeap* Heap;
};

namespace GFx {
class ASStringManager;

// src: Reasoned from the string release operation.
struct ASStringNode {
    const char* Data;
    ASStringManager* Manager;
    ASStringNode* Next;
    int RefCount;

    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

namespace AS3 {
class VM;
class Value;
class FlashUI;
class StringManager;
class RefCountCollector;
class XMLSupport;
class Class;
class VTable;
struct TypeInfo;

extern const TypeInfo AS3_fl_TypeErrorTI;
extern const TypeInfo AS3_fl_ReferenceErrorTI;
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: Reasoned from the weak-reference release operation.
class WeakProxy {
public:
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }

private:
    unsigned RefCount;
};

// src: Reasoned from the operand stack and value register layouts.
class ValueStack {
public:
    Value* Top;

private:
    struct Page;
    Value* Reserved;
    Page* CurrentPage;
    Page* FreePages;
};

class ValueRegisterFile {
    struct Page;
    Value* Registers;
    Page* CurrentPage;
    Page* FreePages;
    Value* Reserved;
    MemoryHeap* Heap;
};

// src: Reasoned from the value kind tests and the value moved from the stack.
class Value {
public:
    explicit Value(ValueStack& stack)
    {
        Flags = stack.Top->Flags;
        Storage.Aux = stack.Top->Storage.Aux;
        Storage.Data = stack.Top->Storage.Data;
        --stack.Top;
    }

    unsigned GetFlags() const { return Flags; }

    void Release(unsigned flags)
    {
        if (GetKind(flags) > LastUnmanagedKind) {
            if (static_cast<unsigned char>(flags >> WeakRefShift) & 1) {
                Storage.Aux.Proxy->Release();
                Flags &= ~(KindMask | WeakRefMask);
                Storage.Data.Extra = 0;
                Storage.Aux.Proxy = 0;
                Storage.Data.Object = 0;
            } else {
                ReleaseInternal();
            }
        }
    }

    bool IsNull(unsigned flags) const
    {
        Kind kind = GetKind(flags);
        return ((kind >= FirstObjectKind && kind <= LastObjectKind) || kind == NullableKind) &&
               Storage.Data.Object == 0;
    }

    bool IsNullOrUndefined(unsigned flags) const { return GetKind(flags) == Undefined || IsNull(flags); }

private:
    enum Kind {
        Undefined = 0,
        LastUnmanagedKind = 9,
        NullableKind = 10,
        FirstObjectKind = 12,
        LastObjectKind = 15
    };

    enum FlagMask { KindMask = 0x1f, WeakRefShift = 9, WeakRefMask = 1 << WeakRefShift };

    static Kind GetKind(unsigned flags) { return static_cast<Kind>(flags & KindMask); }
    void ReleaseInternal();

    unsigned Flags;
    union Auxiliary {
        WeakProxy* Proxy;
        void* Namespace;
    };
    struct Payload {
        void* Object;
        uintptr_t Extra;
    };
    struct ReferenceStorage {
        Auxiliary Aux;
        Payload Data;
    } Storage;
};

// src: Reasoned from the local argument buffer and its heap allocation.
class ReadArgs {
public:
    ReadArgs(VM& vm, unsigned long arg_count);
    ~ReadArgs();

    VM& GetVM() const { return Vm; }
    ValueStack& GetStack() const { return Stack; }
    const Value* GetArgs() const { return Count > LocalCapacity ? HeapArgs.Data : LocalArgs; }

private:
    enum { LocalCapacity = 8 };

    VM& Vm;
    ValueStack& Stack;
    unsigned Count;
    Value LocalArgs[LocalCapacity];
    ArrayDH<Value, 2, ArrayDefaultPolicy> HeapArgs;
};

// src: Reasoned from the base-class sizes and the slot lookup symbols.
class GASRefCountBase {
protected:
    virtual ~GASRefCountBase();
    uintptr_t RefCountAndFlags;
    RefCountCollector* Collector;
    GASRefCountBase* Next;
    GASRefCountBase* Prev;
};

class Slots {
    struct Pair;
    Pair* SlotData;
    size_t SlotCount;
    size_t SlotCapacity;
    void* SlotIndex;
    size_t FirstFreeSlot;
    size_t NextSlot;
};

// src: PC_PDB_2019 0x1420e0580
class Traits : public GASRefCountBase, public Slots {
public:
    const Traits* GetParent() const { return pParent; }

private:
    intptr_t FirstOwnSlotInd;
    size_t FixedValueSlotNumber;
    unsigned MemSize;
    int64_t Flags;
    int TraitsType;
    VM* pVM;
    Class* pConstructor;
    const Traits* pParent;
};

// src: PC_PDB_2019 0x1420e0580
class VM {
public:
    virtual ~VM();
    void exec_callsupermethod(const Traits& ot, unsigned long method_index, unsigned long arg_count);

    enum ErrorID {
        NullPointerError = 1009,
        UndefinedPointerError = 1010,
        IllegalSuperCallError = 1035
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error()
        {
            Message->Release();
        }

    private:
        ErrorID Id;
        ASStringNode* Message;
    };

    void ThrowTypeError(const Error& error) { ThrowErrorInternal(error, AS3_fl_TypeErrorTI); }
    void ThrowVerifyError(const Error& error) { ThrowErrorInternal(error, AS3_fl_ReferenceErrorTI); }

private:
    void ThrowErrorInternal(const Error&, const TypeInfo&);
    void ExecuteVTableIndUnsafe(unsigned long, const Traits&, Value&, unsigned, const Value*);

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    struct GCGuard {
        RefCountCollector* Collector;
    } GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    XMLSupport* XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
};

// src: Reasoned from the argument reader that also pops the receiver.
class ReadArgsObject : public ReadArgs {
public:
    ReadArgsObject(VM& vm, unsigned long arg_count)
        : ReadArgs(vm, arg_count), Object(GetStack())
    {}

    Value& GetObject() { return Object; }

private:
    Value Object;
};

// src: PC_PDB_2019 0x1420e0580
void VM::exec_callsupermethod(const Traits& ot, unsigned long method_index, unsigned long arg_count)
{
    ReadArgsObject args(*this, arg_count);
    Value& receiver = args.GetObject();

    unsigned flags = receiver.GetFlags();
    if (receiver.IsNullOrUndefined(flags)) {
        args.GetVM().ThrowTypeError(Error(receiver.IsNull(flags) ? NullPointerError : UndefinedPointerError,
                                         args.GetVM()));
        flags = receiver.GetFlags();
    }

    if (HandleException) {
        receiver.Release(flags);
        return;
    }

    const Traits* parent = ot.GetParent();
    if (!parent)
        ThrowVerifyError(Error(IllegalSuperCallError, *this));
    else
        ExecuteVTableIndUnsafe(method_index, *parent, receiver, arg_count, args.GetArgs());

    receiver.Release(receiver.GetFlags());
}
}
}
}
}   // namespace f4m_1420e0580

// @f4 0x1420e1100
// Scaleform::GFx::AS3::VM::exec_construct   as3_vm.cpp:3107
#pragma push_macro("SF_INLINE")
namespace f4m_1420e1110 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            struct TypeInfo;
        }
    }
}

// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_TypeErrorTI;

// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        T& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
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
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct ThunkInfo;
            struct TypeInfo;
            class Value;
            class VMFile;

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    bool IsLate() const { return ((Kind >> 2) & 1) != 0; }
                    bool IsRunTime() const { return (Kind & 3) == 1 && !IsLate(); }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    unsigned Kind;
                };
            }

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pCurrent;
            };

            class XMLSupport
            {
            public:
                bool IsEnabled() const { return Enabled; }

                char unk00[0x28];
                bool Enabled;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eNotImplementedError = 1001,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eCannotCallMethodAsConstructor = 1064,
                    eNotConstructorError = 1115,
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
                void exec_construct(UInt32 arg_count);
                bool IsException() const { return HandleException; }
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, AS3_fl_TypeErrorTI); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* XMLSupport_;
                ValueStack OpStack;
                void* unk48[12];
                bool HandleException;
            };

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kVTableInd = 7,
                    kString = 10,
                    kObject = 12,
                    kThunkFunction = 15,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}

                static const Value& GetUndefined();
                void Assign(const ASString& v);
                void Assign(const Value& other);
                void SetNull();
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VPtr == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObject() const { return (Object*)value.VPtr; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                } value;
            };

            // stand-in: only the Call slot is reached here
            class Object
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
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* argv);
                virtual void vf50();
                virtual void vf58();
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false);
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_f;
extern unsigned int DAT_146577d28;
void __cdecl GetUndefined_2_destroy_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&v_f) Value();
                    atexit(GetUndefined_2_destroy_v);
                }
                return v_f;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
            struct ArrayDH
            {
                T* Data;
                UPInt Size;
                SizePolicy Policy;
                MemoryHeap* pHeap;
            };

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack.Top0())
                {
                    CheckObject(ArgObject);
                }

                Value& ArgObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            // src: PC_PDB_2019 0x1420e1110
            void VM::exec_construct(UInt32 arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                Value& _this = args.ArgObject;
                if (_this.IsNullOrUndefined())
                    ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, *this));
                else if (_this.GetKind() == Value::kVTableInd || _this.GetKind() == Value::kVTableIndClosure)
                    ThrowTypeError(VM::Error(VM::eCannotCallMethodAsConstructor, *this));
                else if (!_this.IsObject())
                    ThrowTypeError(VM::Error(VM::eNotConstructorError, *this));
                else
                    _this.GetObject()->Construct(_this, arg_count, args.GetCallArgs(), false);
            }
        }
    }
}
}   // namespace f4m_1420e1110
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e17f0
// Scaleform::GFx::AS3::TR::State::exec_constructsuper   as3_tracer.cpp:266
namespace f4m_1420e1800 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (class name).  Free is vtable slot 12.
class MemoryHeap {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void Free(void* p);  // 60
};

}  // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count)
    {
        T* pdata = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i, ++pdata)
            ::new (pdata) T();
    }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;

    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    T& Back() { return this->Data[this->Size - 1]; }

    __forceinline void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    __forceinline void PopBack() { Resize(this->Size - 1); }

    const void* pHeap;  // 18
};

template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    ValueType Pop();

    ArrayData Data;
};

namespace GFx {
namespace AS3 {

    struct WeakProxy {
        int RefCount;
    };

    class Value {
    public:
        enum KindType { kThunkClosure = 9 };
        enum { kKindMask = 0x1f, kWeakRefBit = 9 };

        __forceinline ~Value() { Release(); }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > kThunkClosure; }
        bool IsWeakRef() const { return ((Flags >> kWeakRefBit) & 1) != 0; }

        __forceinline void Release()
        {
            const unsigned int flags = Flags;
            if (IsRefCounted()) {
                if (IsWeakRef()) {
                    WeakProxy* pProxy = Bonus.pWeakProxy;
                    if (--pProxy->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(pProxy);
                    Flags = flags & ~(kKindMask | (1u << kWeakRefBit));
                    Bonus.pWeakProxy = nullptr;
                    p0 = nullptr;
                    p1 = nullptr;
                } else {
                    AS3_Value_ReleaseInternal();
                }
            }
        }

        void AS3_Value_ReleaseInternal();  // Value::ReleaseInternal

        // src: Scaleform SDK (shape): drop the proxy reference, then the value is undefined.
        void ReleaseWeakRef()
        {
            if (--Bonus.pWeakProxy->RefCount == 0)
                Scaleform_Memory_pGlobalHeap->Free(Bonus.pWeakProxy);
            Flags &= ~(kKindMask | (1u << kWeakRefBit));
            Bonus.pWeakProxy = nullptr;
            p0 = nullptr;
            p1 = nullptr;
        }

        unsigned int Flags;  // 00
        union {
            WeakProxy* pWeakProxy;
        } Bonus;             // 08
        void* p0;            // 10
        void* p1;            // 18
    };

    namespace Instances {
        namespace fl {
            class Namespace;
        }
    }


    // src: PC_PDB_2019 (class and member names)
    class VM;

    class VMFile {
    public:
        char pad00[0x28];
        VM* pVM;  // 28
    };

    class CallFrame {
    public:
        char pad00[0x28];
        VMFile* pFile;  // 28
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_constructsuper = 0x49 };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op, UPInt arg);

        VM& GetVM() const { return *pCallFrame->pFile->pVM; }

        char pad00[0x20];
        CallFrame* pCallFrame;  // 20
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_constructsuper(unsigned long arg_count);

            Value PopOpValue() { return reinterpret_cast<ArrayBase<ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> >&>(OpStack).Pop(); }

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;     // 38
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> ScopeStack;  // 58
        };

        // src: PC_PDB_2019 (struct names).  The arguments an instruction reads off the stack.
        struct ReadArgs {
            ReadArgs(VM& vm, State& s, unsigned long arg_count);
            ~ReadArgs();

            VM& rVM;          // 00
            State& rState;    // 08
            unsigned ArgNum;  // 10
            char pad14[0x140 - 0x14];
        };

        struct ReadArgsObject : public ReadArgs {
            ReadArgsObject(VM& vm, State& s, unsigned long arg_count) : ReadArgs(vm, s, arg_count), ArgObject(s.PopOpValue()) { ++ArgNum; }

            Value ArgObject;  // 140
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420e1800
void TR::State::exec_constructsuper(unsigned long arg_count)
{
    pTracer->PushNewOpCode(Abc::Code::op_constructsuper, arg_count);
    ReadArgsObject args(pTracer->GetVM(), *this, arg_count);
}
}   // namespace f4m_1420e1800

// @f4 0x1420e18f0
// Scaleform::GFx::AS3::VM::exec_constructsuper   as3_vm.cpp:3145
#pragma push_macro("SF_INLINE")
namespace f4m_1420e1900 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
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
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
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
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            struct ThunkInfo;
            class Value;

            // stand-in: only the parent link and the Super slot are reached here
            class Traits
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
                virtual void Super(const Traits& ot, Value& _this, unsigned argc, const Value* argv) const;

                const Traits* GetParent() const { return pParent; }

                char unk08[0x88];
                const Traits* pParent;
            };
            struct TypeInfo;
            class Value;

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }
                void PopBack();

                Value* pCurrent;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                void exec_constructsuper(const Traits& ot, UInt32 arg_count);
                Traits& GetValueTraits(const Value& v) const;
                bool IsException() const { return HandleException; }
                void ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv);

            private:
                void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack);
                void ExecuteVTableIndUnsafe(UInt32 ind, const Traits& tr, Value& _this, unsigned argc, const Value* argv);

            public:
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e);

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                InstanceTraits::Traits& GetITraitsNumber() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[5];
                ValueStack OpStack;
                void* unk48[8];
                ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                bool HandleException;
            };

            class Object;
            class Value;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                        Release();
                }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            Scaleform_Memory_pGlobalHeap->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.VObj1 = 0;
                        value.VS.VObj2 = 0;
                    }
                    else
                        ReleaseInternal();
                }

                Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
                enum PopPickType { PopPick };
                SF_INLINE Value(ValueStack& s, PopPickType) : Flags(s.Top0().Flags), Bonus(s.Top0().Bonus), value(s.Top0().value) { --s.pCurrent; }
                Value(InstanceTraits::Traits& tr) { Bonus.pWeakProxy = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                static const Value& GetUndefined();
                void AssignUnsafe(const Value& other);
                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++(Bonus.pWeakProxy)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = Bonus.pWeakProxy;
                    if (--p->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS.VObj1 == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                void PickUnsafe(Value& other)
                {
                    _mm_prefetch((const char*)&other, _MM_HINT_T1);
                    memcpy(this, &other, sizeof(Value));
                    other.Flags = 0;
                }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                union BonusU
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_f;
extern unsigned int DAT_146577d28;
// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_TypeErrorTI;
void __cdecl GetUndefined_2_destroy_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            SF_INLINE void ValueStack::PopBack()
            {
                pCurrent->~Value();
                --pCurrent;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            inline void VM::ThrowTypeError(const Error& e) { ThrowErrorInternal(e, AS3_fl_TypeErrorTI); }

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack, Value::PopPick)
                {
                    CheckObject(ArgObject);
                }

                Value ArgObject;
            };

            struct ReadArgsObjectValue : public ReadArgsObject
            {
                ReadArgsObjectValue(VM& vm, UInt32 arg_count) : ReadArgsObject(vm, arg_count), ArgValue(OpStack, Value::PopPick) {}

                Value ArgValue;
            };

            SF_INLINE void VM::ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv)
            {
                Value result(Value::GetUndefined());
                ExecuteInternalUnsafe(func, _this, result, argc, argv, true);
            }

            // src: PC_PDB_2019 0x1420e1900
            void VM::exec_constructsuper(const Traits& ot, UInt32 arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                const Traits* parent = ot.GetParent();
                if (parent)
                    parent->Super(ot, args.ArgObject, arg_count, args.GetCallArgs());
            }

            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&v_f) Value();
                    atexit(GetUndefined_2_destroy_v);
                }
                return v_f;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
                    void exec_1OpNumber();

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };


            }
        }
    }
}
}   // namespace f4m_1420e1900
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e8fb0
// Scaleform::GFx::AS3::TR::State::exec_newarray   as3_tracer.cpp:497
namespace f4m_1420e8fc0 {
namespace Scaleform {
template <class T, int Stat> struct AllocatorDH;
struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, class Allocator, class Policy>
class ArrayDataBase {
public:
    T* Data;
    size_t Size;
    Policy PolicyData;

    void ResizeNoConstruct(const void* heap, size_t newSize);
};

template <class T, int Stat, class Policy>
class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, Stat>, Policy> {
    const void* Heap;

public:
    void PushBack(const T& item)
    {
        this->ResizeNoConstruct(Heap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(item);
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {
namespace Code {
enum OpCode { op_newarray = 0x56 };
}
}

namespace InstanceTraits {
class Traits;
}

class Value {
    enum Kind { kInstanceTraits = 8 };

    unsigned long Flags;
    void* Bonus;
    union VU {
        InstanceTraits::Traits* pTraits;
        struct ClosurePayload {
            InstanceTraits::Traits* first;
            uintptr_t second;
        } pair;
    } value;

public:
    explicit Value(InstanceTraits::Traits* traits) : Flags(kInstanceTraits), Bonus(nullptr) { value.pTraits = traits; }
    Value(const Value& source)
    {
        value.pTraits = source.value.pTraits;
        Flags = source.Flags;
        memcpy(&value.pair.second, &source.value.pair.second, sizeof(value.pair.second));
        Bonus = source.Bonus;
    }
};

typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ValueArray;

namespace ClassTraits {
namespace fl {
class Array {
public:
    InstanceTraits::Traits* GetInstanceTraits() const
    {
        return *reinterpret_cast<InstanceTraits::Traits* const*>(reinterpret_cast<const char*>(this) + 0xC8);
    }
};
}
}

class VM {
public:
    const ClassTraits::fl::Array& GetArrayTraits() const
    {
        return **reinterpret_cast<const ClassTraits::fl::Array* const*>(reinterpret_cast<const char*>(this) + 0x218);
    }
};

class VMAbcFile {
public:
    VM& GetVM() const { return **reinterpret_cast<VM* const*>(reinterpret_cast<const char*>(this) + 0x28); }
};

class CallFrame {
public:
    const VMAbcFile& GetFile() const
    {
        return **reinterpret_cast<const VMAbcFile* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
};

namespace TR {
class State;
}

class Tracer {
    void PushNewOpCode(Abc::Code::OpCode opcode, uint64_t operand);
    friend class TR::State;

public:
    VM& GetVM() const
    {
        const CallFrame& CF = **reinterpret_cast<const CallFrame* const*>(reinterpret_cast<const char*>(this) + 0x20);
        return CF.GetFile().GetVM();
    }
};

namespace TR {
class State {
    Tracer* pTracer;
    uint64_t BCP;
    uint64_t OpcodeCP;
    ValueArray Registers;
    ValueArray OpStack;

public:
    void exec_newarray(unsigned long arr_size);
};

class ReadArgs {
    VM& Vm;
    State& TraceState;
    unsigned ArgNum;
    uint64_t SavedStackSize;
    ValueArray CallArgs;
    Value FixedArr[8];

public:
    ReadArgs(VM& vm, State& state, unsigned long count);
    ~ReadArgs();
};

// src: PC_PDB_2019 0x1420e8fc0
void State::exec_newarray(unsigned long arr_size)
{
    pTracer->PushNewOpCode(Abc::Code::op_newarray, arr_size);
    ReadArgs args(pTracer->GetVM(), *this, arr_size);
    OpStack.PushBack(Value(pTracer->GetVM().GetArrayTraits().GetInstanceTraits()));
}
}
}
}
}
}   // namespace f4m_1420e8fc0
