#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <math.h>
#include <windows.h>

// @f4 0x142155fc0
// Scaleform::GFx::AS3::InstanceTraits::fl::int_::AS3toExponential   as3_obj_int.cpp:70
namespace f4m_142155fd0 {
struct CheckResult_142155fd0 {
    bool Result;
};

struct ASStringNode_142155fd0 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_142155fd0 {
    ASStringNode_142155fd0* pNode;
    __forceinline ASString_142155fd0(ASStringNode_142155fd0* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_142155fd0();
};

struct VMError_142155fd0 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_142155fd0* pMessageNode;
    __forceinline ~VMError_142155fd0();
};

struct StringDataPtr_142155fd0 {
    const char* pStr;
    size_t Size;
};

struct Value_142155fd0 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_142155fd0 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_142155fd0 {
    uint8_t pad00[0x10];
    StringManagerHolder_142155fd0* pStringManagerHolder;
};

struct DoubleFormatter_142155fd0 {
    void** vtable;
    uint8_t pad08[0x10];
    void* numericVtable;
    uint32_t Precision : 5;
    uint32_t padFlags : 27;
    uint8_t pad24[0x0c];
    uint32_t Type;
    uint32_t pad34;
    double Value;
    uint64_t pad40;
    char buf[0x15c];

    __forceinline DoubleFormatter_142155fd0(double v);
    __forceinline ~DoubleFormatter_142155fd0();
};

extern "C" {
extern void* DAT_142eaf310[];
CheckResult_142155fd0* __fastcall AS3_Value_Convert2UInt32(const Value_142155fd0* self, CheckResult_142155fd0* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(DoubleFormatter_142155fd0* self, double v);
StringDataPtr_142155fd0* __fastcall Scaleform_DoubleFormatter_GetResult(const DoubleFormatter_142155fd0* self, StringDataPtr_142155fd0* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const DoubleFormatter_142155fd0* self);
ASStringNode_142155fd0* __fastcall GFx_ASStringManager_CreateStringNode(void* mgr, const char* str, size_t len);
void __fastcall AS3_Value_Assign(Value_142155fd0* dst, const ASString_142155fd0* str);
void __fastcall GFx_ASStringNode_ReleaseNode(ASStringNode_142155fd0* node);
void __fastcall Scaleform_Formatter_dtor(DoubleFormatter_142155fd0* self);
VMError_142155fd0* __fastcall VM_Error_ctor(VMError_142155fd0* err, int32_t id, VM_142155fd0* vm);
void __fastcall AS3_VM_ThrowRangeError(VM_142155fd0* vm, const VMError_142155fd0* err);
}

__forceinline ASString_142155fd0::~ASString_142155fd0() {
    ASStringNode_142155fd0* n = pNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline VMError_142155fd0::~VMError_142155fd0() {
    ASStringNode_142155fd0* n = pMessageNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline DoubleFormatter_142155fd0::DoubleFormatter_142155fd0(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline DoubleFormatter_142155fd0::~DoubleFormatter_142155fd0() {
    numericVtable = DAT_142eaf310;
    Scaleform_Formatter_dtor(this);
}

// Formats a signed 32-bit integer AS3 value using DoubleFormatter for toExponential and assigns the resulting string.
// src: PC_PDB_2019 0x142155fd0
void AS3toExponential_int_142155fd0(const void* ti, VM_142155fd0* vm, const Value_142155fd0* _this, Value_142155fd0* result, uint32_t argc, const Value_142155fd0* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_142155fd0 cr;
        if (!AS3_Value_Convert2UInt32(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision <= 20) {
        DoubleFormatter_142155fd0 f((double)_this->VInt);
        f.Type = 1;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_142155fd0 res;
        StringDataPtr_142155fd0* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManagerHolder_142155fd0* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_142155fd0* node = GFx_ASStringManager_CreateStringNode(mgr, pStr, len);
        ASString_142155fd0 str(node);
        AS3_Value_Assign(result, &str);
    } else {
        VMError_142155fd0 err;
        AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&err, 0x3ea, vm));
    }
}
}   // namespace f4m_142155fd0

// @f4 0x142158ec0
// Scaleform::GFx::AS3::InstanceTraits::fl::uint::AS3toExponential   as3_obj_uint.cpp:70
namespace f4m_142158ed0 {
struct CheckResult_142158ed0 {
    bool Result;
};

struct ASStringNode_142158ed0 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_142158ed0 {
    ASStringNode_142158ed0* pNode;
    __forceinline ASString_142158ed0(ASStringNode_142158ed0* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_142158ed0();
};

struct VMError_142158ed0 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_142158ed0* pMessageNode;
    __forceinline ~VMError_142158ed0();
};

struct StringDataPtr_142158ed0 {
    const char* pStr;
    size_t Size;
};

struct Value_142158ed0 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_142158ed0 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_142158ed0 {
    uint8_t pad00[0x10];
    StringManagerHolder_142158ed0* pStringManagerHolder;
};

struct DoubleFormatter_142158ed0 {
    void** vtable;
    uint8_t pad08[0x10];
    void* numericVtable;
    uint32_t Precision : 5;
    uint32_t padFlags : 27;
    uint8_t pad24[0x0c];
    uint32_t Type;
    uint32_t pad34;
    double Value;
    uint64_t pad40;
    char buf[0x15c];

    __forceinline DoubleFormatter_142158ed0(double v);
    __forceinline ~DoubleFormatter_142158ed0();
};

extern "C" {
extern void* DAT_142eaf310[];
CheckResult_142158ed0* __fastcall AS3_Value_Convert2UInt32(const Value_142158ed0* self, CheckResult_142158ed0* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(DoubleFormatter_142158ed0* self, double v);
StringDataPtr_142158ed0* __fastcall Scaleform_DoubleFormatter_GetResult(const DoubleFormatter_142158ed0* self, StringDataPtr_142158ed0* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const DoubleFormatter_142158ed0* self);
ASStringNode_142158ed0* __fastcall GFx_ASStringManager_CreateStringNode(void* mgr, const char* str, size_t len);
void __fastcall AS3_Value_Assign(Value_142158ed0* dst, const ASString_142158ed0* str);
void __fastcall GFx_ASStringNode_ReleaseNode(ASStringNode_142158ed0* node);
void __fastcall Scaleform_Formatter_dtor(DoubleFormatter_142158ed0* self);
VMError_142158ed0* __fastcall VM_Error_ctor(VMError_142158ed0* err, int32_t id, VM_142158ed0* vm);
void __fastcall AS3_VM_ThrowRangeError(VM_142158ed0* vm, const VMError_142158ed0* err);
}

__forceinline ASString_142158ed0::~ASString_142158ed0() {
    ASStringNode_142158ed0* n = pNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline VMError_142158ed0::~VMError_142158ed0() {
    ASStringNode_142158ed0* n = pMessageNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline DoubleFormatter_142158ed0::DoubleFormatter_142158ed0(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline DoubleFormatter_142158ed0::~DoubleFormatter_142158ed0() {
    numericVtable = DAT_142eaf310;
    Scaleform_Formatter_dtor(this);
}

// Formats a unsigned 32-bit integer AS3 value using DoubleFormatter for toExponential and assigns the resulting string.
// src: PC_PDB_2019 0x142158ed0
void AS3toExponential_uint_142158ed0(const void* ti, VM_142158ed0* vm, const Value_142158ed0* _this, Value_142158ed0* result, uint32_t argc, const Value_142158ed0* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_142158ed0 cr;
        if (!AS3_Value_Convert2UInt32(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision <= 20) {
        DoubleFormatter_142158ed0 f((double)_this->VUint);
        f.Type = 1;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_142158ed0 res;
        StringDataPtr_142158ed0* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManagerHolder_142158ed0* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_142158ed0* node = GFx_ASStringManager_CreateStringNode(mgr, pStr, len);
        ASString_142158ed0 str(node);
        AS3_Value_Assign(result, &str);
    } else {
        VMError_142158ed0 err;
        AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&err, 0x3ea, vm));
    }
}
}   // namespace f4m_142158ed0

// @f4 0x142159020
// Scaleform::GFx::AS3::InstanceTraits::fl::Number::AS3toExponential   as3_obj_number.cpp:74
namespace f4m_142159030 {
struct CheckResult_142159030 {
    bool Result;
};

struct ASStringNode_142159030 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_142159030 {
    ASStringNode_142159030* pNode;
    __forceinline ASString_142159030(ASStringNode_142159030* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_142159030();
};

struct VMError_142159030 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_142159030* pMessageNode;
    __forceinline ~VMError_142159030();
};

struct StringDataPtr_142159030 {
    const char* pStr;
    size_t Size;
};

struct Value_142159030 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_142159030 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_142159030 {
    uint8_t pad00[0x10];
    StringManagerHolder_142159030* pStringManagerHolder;
};

struct DoubleFormatter_142159030 {
    void** vtable;
    uint8_t pad08[0x10];
    void* numericVtable;
    uint32_t Precision : 5;
    uint32_t padFlags : 27;
    uint8_t pad24[0x0c];
    uint32_t Type;
    uint32_t pad34;
    double Value;
    uint64_t pad40;
    char buf[0x15c];

    __forceinline DoubleFormatter_142159030(double v);
    __forceinline ~DoubleFormatter_142159030();
};

extern "C" {
extern void* DAT_142eaf310[];
CheckResult_142159030* __fastcall AS3_Value_Convert2UInt32(const Value_142159030* self, CheckResult_142159030* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(DoubleFormatter_142159030* self, double v);
StringDataPtr_142159030* __fastcall Scaleform_DoubleFormatter_GetResult(const DoubleFormatter_142159030* self, StringDataPtr_142159030* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const DoubleFormatter_142159030* self);
ASStringNode_142159030* __fastcall GFx_ASStringManager_CreateStringNode(void* mgr, const char* str, size_t len);
void __fastcall AS3_Value_Assign(Value_142159030* dst, const ASString_142159030* str);
void __fastcall GFx_ASStringNode_ReleaseNode(ASStringNode_142159030* node);
void __fastcall Scaleform_Formatter_dtor(DoubleFormatter_142159030* self);
VMError_142159030* __fastcall VM_Error_ctor(VMError_142159030* err, int32_t id, VM_142159030* vm);
void __fastcall AS3_VM_ThrowRangeError(VM_142159030* vm, const VMError_142159030* err);
}

__forceinline ASString_142159030::~ASString_142159030() {
    ASStringNode_142159030* n = pNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline VMError_142159030::~VMError_142159030() {
    ASStringNode_142159030* n = pMessageNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline DoubleFormatter_142159030::DoubleFormatter_142159030(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline DoubleFormatter_142159030::~DoubleFormatter_142159030() {
    numericVtable = DAT_142eaf310;
    Scaleform_Formatter_dtor(this);
}

// Formats a floating point number AS3 value using DoubleFormatter for toExponential and assigns the resulting string.
// src: PC_PDB_2019 0x142159030
void AS3toExponential_Number_142159030(const void* ti, VM_142159030* vm, const Value_142159030* _this, Value_142159030* result, uint32_t argc, const Value_142159030* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_142159030 cr;
        if (!AS3_Value_Convert2UInt32(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision <= 20) {
        DoubleFormatter_142159030 f(_this->VNumber);
        f.Type = 1;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_142159030 res;
        StringDataPtr_142159030* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManagerHolder_142159030* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_142159030* node = GFx_ASStringManager_CreateStringNode(mgr, pStr, len);
        ASString_142159030 str(node);
        AS3_Value_Assign(result, &str);
    } else {
        VMError_142159030 err;
        AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&err, 0x3ea, vm));
    }
}
}   // namespace f4m_142159030

// @f4 0x14215da10
// Scaleform::Format<int,int,int,char const *,int>   sf_msgformat.h:1401
namespace f4m_14215da20 {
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

template <typename T1, typename T2, typename T3, typename T4, typename T5>
UPInt Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1, const T2& v2, const T3& v3, const T4& v4, const T5& v5);

// src: PC_PDB_2019 0x14215da20
template <>
UPInt Format<int, int, int, const char*, int>(const MsgFormat::Sink& result, const char* fmt, int const& v1, int const& v2, int const& v3, const char* const& v4, int const& v5)
{
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FormatD1(v4);
    parsed_format.FormatD1(v5);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}
}
}   // namespace f4m_14215da20

// @f4 0x14215daf0
// Scaleform::Format<char const *,char const *,int>   sf_msgformat.h:1311
namespace f4m_14215db00 {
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

template <typename T1, typename T2, typename T3>
UPInt Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1, const T2& v2, const T3& v3);

// src: PC_PDB_2019 0x14215db00
template <>
UPInt Format<const char*, const char*, int>(const MsgFormat::Sink& result, const char* fmt, const char* const& v1, const char* const& v2, int const& v3)
{
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FinishFormatD();

    return parsed_format.GetStrSize();
}
}
}   // namespace f4m_14215db00

// @f4 0x142160740
// Scaleform::Alg::QuickSortSlicedSafe<Scaleform::ArrayDH<Scaleform::GFx::AS3::Impl::Triple<Scaleform::GFx::ASString,Scaleform::GFx::AS3::Value const *,unsigned long>,2,Scaleform::ArrayDefaultPolicy>,Sca   sf_alg.h:281
namespace f4m_142160750 {
// src: PC_PDB_2019 0x142160750 (function name, parameter names arr, start, end and less, local names stack and Threshold)
// src: PDB 1.10.155 (class, struct, member, method names, layouts and template arguments of the stand-in types)

namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
    private:
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (struct template, the allocator with the heap of the address)
    template <class Elem, int StatTag>
    struct AllocatorDH
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataBase
    {
        typedef Elem ElemType;

        Elem* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (struct template, base, member pHeap)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataDH : ArrayDataBase<Elem, Alloc, Growth>
    {
        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, member Data, operator[])
    template <class Store>
    class ArrayBase
    {
    public:
        typedef typename Store::ElemType ElemType;

        ElemType& operator[](unsigned __int64 position) { return Data.Data[position]; }

    protected:
        Store Data;
    };

    // src: PDB 1.10.155 (class template, base: the array with its own heap; the statistics id 2 is the default)
    template <class Elem, int StatTag = 2, class Growth = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<Elem, AllocatorDH<Elem, StatTag>, Growth> >
    {
    };

    // src: PDB 1.10.155 (struct template, members First and Second)
    template <class FirstT, class SecondT>
    struct Pair
    {
        FirstT First;
        SecondT Second;
    };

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

        // src: PDB 1.10.155 (struct, member pNode, the constructors from a node and from another holder)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}
            ASStringNodeHolder(const ASStringNodeHolder& from) : pNode(from.pNode) {}

            ASStringNode* pNode;
        };

        class ASString;

        // src: PDB 1.10.155 (class, base, the constructors from a node, from a string and from another constant string,
        // GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
            explicit ASConstString(const ASString& from);
            ASConstString(const ASConstString& from) : ASStringNodeHolder(from) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor,
        // operator=, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& from) : ASConstString(from) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& from) { AssignNode(from.pNode); }

            // the library forces this one inline
            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (the constructor from a string); defined after the string class, as the library's header does
        inline ASConstString::ASConstString(const ASString& from) : ASStringNodeHolder(from.GetNode()) {}

        namespace AS3
        {
            class Value;

            namespace Impl
            {
                // src: PDB 1.10.155 (struct template, base, member Third)
                template <class FirstT, class SecondT, class ThirdT>
                struct Triple : public Pair<FirstT, SecondT>
                {
                    ThirdT Third;
                };

                // src: PDB 1.10.155 (class, members Desc, CaseInsensitive and UseLocale, the constructor, operator(),
                // operator=, Compare)
                class CompareAsString
                {
                public:
                    CompareAsString(bool descending, bool caseless, bool localeAware)
                        : Desc(descending), CaseInsensitive(caseless), UseLocale(localeAware)
                    {
                    }

                    bool operator()(const Triple<ASString, const Value*, unsigned long>& left,
                                    const Triple<ASString, const Value*, unsigned long>& right) const
                    {
                        return Compare(left.First, right.First) < 0;
                    }

                private:
                    CompareAsString& operator=(const CompareAsString&);

                    int Compare(const ASString&, const ASString&) const;

                    const bool Desc;
                    const bool CaseInsensitive;
                    const bool UseLocale;
                };
            }
        }
    }

    namespace Alg
    {
        // src: PC_PDB_2019 0x142161530 (function name; kept copy of the string-key triple's instance)
        // the library forces this one inline: exchanges two values through a copy
        template <class Item>
        __forceinline void Swap(Item& one, Item& other)
        {
            Item held(one);
            one = other;
            other = held;
        }

        template <class Seq, class Before>
        bool QuickSortSlicedSafe(Seq& arr, unsigned __int64 start, unsigned __int64 end, Before less);

        // src: PC_PDB_2019 0x142160750
        // the safe sliced quick sort for the string keys of Array's sort: an explicit stack of sub-ranges, insertion
        // sort below the threshold, false when the comparison runs off either end
        template <>
        bool QuickSortSlicedSafe<ArrayDH<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long> >,
                                 GFx::AS3::Impl::CompareAsString>(
            ArrayDH<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long> >& arr,
            unsigned __int64 start, unsigned __int64 end, GFx::AS3::Impl::CompareAsString less)
        {
            enum
            {
                Threshold = 9
            };

            if (end - start < 2) return true;

            __int64 stack[80];
            __int64* next = stack;
            __int64 low = (__int64)start;
            __int64 high = (__int64)end;

            for (;;)
            {
                __int64 count = high - low;
                __int64 up, down, middle;

                if (count > Threshold)
                {
                    // pivot on the middle element, moved to the front
                    middle = low + count / 2;
                    Swap(arr[low], arr[middle]);

                    up = low + 1;
                    down = high - 1;

                    // sort the front, the next and the last element among themselves
                    if (less(arr[down], arr[up])) Swap(arr[down], arr[up]);
                    if (less(arr[low], arr[up])) Swap(arr[low], arr[up]);
                    if (less(arr[down], arr[low])) Swap(arr[down], arr[low]);

                    for (;;)
                    {
                        do
                        {
                            up++;
                            if (up >= high)
                                return false;
                        } while (less(arr[up], arr[low]));
                        do
                        {
                            down--;
                            if (down < 0)
                                return false;
                        } while (less(arr[low], arr[down]));

                        if (up > down)
                        {
                            break;
                        }

                        Swap(arr[up], arr[down]);
                    }

                    Swap(arr[low], arr[down]);

                    // keep the bigger side for later, go on with the smaller
                    if (down - low > high - up)
                    {
                        next[0] = low;
                        next[1] = down;
                        low = up;
                    }
                    else
                    {
                        next[0] = up;
                        next[1] = high;
                        high = down;
                    }
                    next += 2;
                }
                else
                {
                    // few elements left: sort them by insertion, then take the next saved range
                    down = low;
                    up = down + 1;

                    for (; up < high; down = up, up++)
                    {
                        for (; less(arr[down + 1], arr[down]); down--)
                        {
                            Swap(arr[down + 1], arr[down]);
                            if (down == low)
                            {
                                break;
                            }
                        }
                    }
                    if (next > stack)
                    {
                        next -= 2;
                        low = next[0];
                        high = next[1];
                    }
                    else
                    {
                        break;
                    }
                }
            }
            return true;
        }
    }
}
}   // namespace f4m_142160750

// @f4 0x142173cf0
// Scaleform::GFx::AS3::Instances::fl::Array::AS3every   as3_obj_array.cpp:1641
namespace f4m_142173d00 {
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_Array.cpp (Array::AS3every), with the declarations it needs from
//      Kernel/SF_Array.h, Kernel/SF_ArrayBase.h, Kernel/SF_Hash.h, GFx/AS3/AS3_Value.h, AS3_RefCountCollector.h,
//      AS3_Object.h, AS3_Traits.h, AS3_VM.h and Obj/AS3_Obj_Array.h
// src: PC_PDB_2019 0x142173d00
namespace Scaleform {
typedef size_t     UPInt;
typedef __int64    SPInt;
typedef long       SInt32;
typedef unsigned long UInt32;
typedef double     Double;

// src: Scaleform GFx 4.3.28 Kernel/SF_Stats.h (Stat_Default_Mem)
enum { Stat_Default_Mem = 2 };

// src: Scaleform GFx 4.3.28 Kernel/SF_Allocator.h (the allocator names the hash type is instantiated with)
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH : AllocatorBaseDH<SID>, ConstructorMov<T> {};

// src: Scaleform GFx 4.3.28 Kernel/SF_ArrayBase.h, Kernel/SF_Array.h (the members this function uses)
struct ArrayDefaultPolicy
{
private:
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T   ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    const void* pHeap;
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    UPInt GetSize() const
    {
        return Data.Size;
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData Data;
};

template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Hash.h (FixedSizeHash, HashSetBase, HashNode, HashsetCachedNodeEntry, Hash, HashDH)
template<class C>
class FixedSizeHash
{
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const;

    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType* pTable;
};

template<class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};

template<class C, class U, class HashF>
struct HashNode
{
    C First;
    U Second;

    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};

template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
};

template<class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    inline const U* Get(const C& key) const
    {
        const HashNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
    Container mHash;
};

template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C, U, HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                  HashSetDH<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, SID, Entry> >
{
};
}

namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Traits;
class VM;
class WeakProxy;

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Value.h (Value: the members this function uses)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure
    };

    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }
    Value() : Flags(kUndefined)
    {
    }
    explicit Value(UPInt v)
    : Flags(kUInt)
    , value(static_cast<UInt32>(v))
    {
    }
    ~Value()
    {
        Release();
    }

    bool AsBool() const
    {
        return value;
    }

    static const Value& GetNull();

    enum { kindMask = 0x1F, weakRefMask = 0x200 };
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }

    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsBool(const KindType k) { return k == kBoolean; }
    bool IsBool() const { return IsBool(GetKind()); }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsCallable() const;
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

private:
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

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

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool    VBool;
        UInt32  VUInt;
        Object* VObj;
    };
    union V2U
    {
        Object*       VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(UInt32 v) { VS._1.VUInt = v; }
        operator bool() const { return VS._1.VBool; }

        double  VNumber;
        VStruct VS;
    };

    UInt32 Flags;
    Extra  Bonus;
    VU     value;
};

// Value::Value(Object*) (defined in AS3_Value.cpp; the game calls it): constructs the returned Value from an object
Value AS3_Value_ctor(Object* v);

typedef ArrayDH<Value> ValueArrayDH;

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_RefCountCollector.h (RefCountBaseGC fields)
class GASRefCountBase
{
private:
    void*        pRCC;
    const void*  pNext;
    const void*  pPrev;
    mutable UInt32 RefCount;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Traits.h (Traits: the VM pointer at +0x80)
class Traits
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
private:
    char  BaseAndSlots[0x80];
    VM*   pVM;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_VM.h (VM: ExecuteUnsafe and the exception flag at +0xa8)
class VM
{
public:
    bool IsException() const
    {
        return HandleException;
    }
    void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }
private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);

    char  Members[0xa8];
    bool  HandleException;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Object.h (Object: traits pointer, dynamic attributes, user data)
class Object : public GASRefCountBase
{
public:
    virtual ~Object();

    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const
    {
        return GetTraits().GetVM();
    }
protected:
    bool IsException() const
    {
        return GetVM().IsException();
    }
private:
    Traits* pTraits;
    void*   DynAttrs;
    void*   pUserDataHolder;
};

class Instance : public Object
{
};

namespace Impl {
// src: Scaleform GFx 4.3.28 GFx/AS3/Obj/AS3_Obj_Array.h (SparseArray), AS3_Obj_Array.cpp (SparseArray::At)
class SparseArray
{
public:
    // Q14: defined out of line in AS3_Obj_Array.cpp; the game inlines it here, so it is written as an inline member
    const Value& At(UPInt ind) const
    {
        if (ind < ValueA.GetSize())
            return ValueA[ind];
        else if (ind < GetValueHLowInd() || ind > GetValueHHighInd())
            return DefaultValue;
        else
        {
            const Value* vp;
            if ((vp = ValueH.Get(ind)) != 0)
                return *vp;
            else
                return DefaultValue;
        }
    }
    UPInt GetSize() const { return Length; }
private:
    UPInt GetValueHLowInd() const
    {
        return ValueHLowInd;
    }
    UPInt GetValueHHighInd() const
    {
        return ValueHHighInd;
    }

    typedef HashDH<UPInt, Value> ValueHashDH;

    UPInt        Length;
    UPInt        ValueHLowInd;
    UPInt        ValueHHighInd;
    const Value  DefaultValue;
    ValueArrayDH ValueA;
    ValueHashDH  ValueH;
};
}

namespace Instances { namespace fl {
class Object : public Instance
{
};

// src: Scaleform GFx 4.3.28 GFx/AS3/Obj/AS3_Obj_Array.h (Array)
class Array : public Instances::fl::Object
{
public:
    const Value& At(UPInt ind) const { return SA.At(ind); }
    UPInt GetSize() const { return SA.GetSize(); }

    void AS3every(bool& result, const Value& callback, const Value& thisObject = Value::GetNull());
private:
    Impl::SparseArray SA;
};

void Array::AS3every(bool& result, const Value& callback, const Value& thisObject)
{
    if (!callback.IsNullOrUndefined())
    {
        Value _this(thisObject.IsNullOrUndefined() ? callback : thisObject);
        for (UPInt i = 0; i < GetSize(); ++i)
        {
            // Q14: the library writes Value(this); that constructor is reached by its address here
            const Value argv[3] = {At(i), Value(i), AS3_Value_ctor(this)};
            if (!callback.IsCallable())
                break;
            Value result;
            GetVM().ExecuteUnsafe(callback, _this, result, 3, argv);
            if (IsException())
                break;
            if (!result.IsBool() || result.AsBool() == false)
                break;
        }
    }
    result = false;
}
}}
}}}
}   // namespace f4m_142173d00

// @f4 0x1421740d0
// Scaleform::GFx::AS3::Instances::fl::RegExp::AS3exec   as3_obj_regexp.cpp:159
namespace f4m_1421740e0 {
// src: PC_PDB_2019 0x1421740e0 (function name, parameter names result and s, local names outputVector, match, nameTable, nameEntrySize, nameCount, name and value)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)

// the regular-expression engine's C interface (the PCRE library the build links; pcre_exec and pcre_fullinfo are the
// shared map's names): the compiled pattern is opaque, the extra study data is not used here
struct real_pcre;
struct pcre_extra;

extern "C" int pcre_exec(const real_pcre*, const pcre_extra*, const char*, int, int, int, int*, int);
extern "C" int pcre_fullinfo(const real_pcre*, const pcre_extra*, int, void*);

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

    // src: PDB 1.10.155 (class, Free)
    class Memory
    {
    public:
        static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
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

    template <class Operand>
    class AtomicOps
    {
    public:
        typedef AtomicOpsRaw<sizeof(Operand)> Raw;

        union ValueAndRaw
        {
            Operand asValue;
            long asRaw;
        };

        static Operand ExchangeAdd_NoSync(volatile Operand* target, Operand delta)
        {
            ValueAndRaw amount;

            amount.asValue = delta;
            amount.asRaw = Raw::ExchangeAdd_NoSync(target, amount.asRaw);
            return amount.asValue;
        }
    };

    // src: PDB 1.10.155 (class, the nested DataDesc with its members Size, RefCount and Data and its Release and GetSize,
    // the heap types, the data union, the constructor from a text and a length, the destructor, GetData, GetSize, ToCStr):
    // a counted string whose data pointer carries the heap type in its low two bits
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

            // the top bit of the size marks a length equal to the size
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

        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        String(const char*, unsigned __int64);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return word.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class template, the pointer handed out by the allocating calls, GetPtr, operator->)
    template <class Pointee>
    class Pickable
    {
    public:
        Pointee* GetPtr() const { return pV; }
        Pointee* operator->() const { return pV; }

    private:
        Pointee* pV;
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template, Construct with a source): copies an element into raw storage
    template <class Elem>
    class ConstructorMov
    {
    public:
        static void Construct(void* place, const Elem& from)
        {
            ::new (place) Elem(from);
        }
    };

    // src: PDB 1.10.155 (struct template, the allocator with the heap of the address: its constructing base)
    template <class Elem, int StatTag>
    struct AllocatorDH : ConstructorMov<Elem>
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy, ResizeNoConstruct)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataBase
    {
        typedef Elem ElemType;

        // resizes the storage; elements past the new size are destroyed, none are made
        void ResizeNoConstruct(const void*, unsigned __int64);

        Elem* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (struct template, base, member pHeap, PushBack)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataDH : ArrayDataBase<Elem, Alloc, Growth>
    {
        typedef ArrayDataBase<Elem, Alloc, Growth> Core;

        // one more element, copied in at the end
        void PushBack(const Elem& val)
        {
            Core::ResizeNoConstruct(pHeap, this->Size + 1);
            Alloc::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, PushBack)
    template <class Store>
    class ArrayBase
    {
    public:
        typedef typename Store::ElemType ElemType;

        unsigned __int64 GetSize() const { return Data.Size; }

        void PushBack(const ElemType& item) { Data.PushBack(item); }

        Store Data;
    };

    // src: PDB 1.10.155 (class template, base: the array with its own heap; the statistics id 2 is the default)
    template <class Elem, int StatTag = 2, class Growth = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<Elem, AllocatorDH<Elem, StatTag>, Growth> >
    {
    };

    // src: PDB 1.10.155 (class template)
    template <class Lookup>
    class FixedSizeHash
    {
    };

    // src: PDB 1.10.155 (struct template, members First and Second, the nested NodeRef with its members pFirst and
    // pSecond and its constructor, the nested NodeHashF and NodeAltHashF)
    template <class Lookup, class Mapped, class Hasher>
    struct HashNode
    {
        struct NodeHashF;
        struct NodeAltHashF;

        struct NodeRef
        {
            NodeRef(const Lookup& first, const Mapped& second) : pFirst(&first), pSecond(&second) {}

            const Lookup* pFirst;
            const Mapped* pSecond;
        };

        Lookup First;
        Mapped Second;
    };

    // src: PDB 1.10.155 (class template)
    template <class Bucket, class Hasher>
    class HashsetCachedNodeEntry
    {
    };

    // src: PDB 1.10.155 (class template, member pTable, TableType, Set)
    template <class Elem, class Hasher, class AltHasher, class Alloc, class Slot>
    class HashSetBase
    {
    public:
        struct TableType;

        template <class KeyRef>
        void Set(void*, const KeyRef&);

        TableType* pTable;
    };

    // src: PDB 1.10.155 (class template, base, member pHeap, Set)
    template <class Elem, class Hasher, class AltHasher, int StatTag, class Slot>
    class HashSetDH : public HashSetBase<Elem, Hasher, AltHasher, AllocatorDH<Elem, StatTag>, Slot>
    {
        void* pHeap;

    public:
        typedef HashSetBase<Elem, Hasher, AltHasher, AllocatorDH<Elem, StatTag>, Slot> Core;

        // the entry set in this hash's own heap
        template <class KeyRef>
        void Set(const KeyRef& entry)
        {
            Core::Set(pHeap, entry);
        }
    };

    // src: PDB 1.10.155 (class template, member mHash, Set)
    template <class Lookup, class Mapped, class Hasher, class Alloc, class Bucket, class Slot, class Holder>
    class Hash
    {
    public:
        // the item stored under the index, through a reference record
        void Set(const Lookup& index, const Mapped& item)
        {
            typename Bucket::NodeRef pair(index, item);
            mHash.Set(pair);
        }

        Holder mHash;
    };

    // src: PDB 1.10.155 (class template, base: the hash with its own heap; the statistics id 2 is the default)
    template <class Lookup, class Mapped, class Hasher = FixedSizeHash<Lookup>, int StatTag = 2,
              class Bucket = HashNode<Lookup, Mapped, Hasher>,
              class Slot = HashsetCachedNodeEntry<Bucket, typename Bucket::NodeHashF> >
    class HashDH : public Hash<Lookup, Mapped, Hasher, AllocatorDH<Lookup, StatTag>, Bucket, Slot,
                               HashSetDH<Bucket, typename Bucket::NodeHashF, typename Bucket::NodeAltHashF, StatTag, Slot> >
    {
    };

    // src: PDB 1.10.155 (function name)
    // the length of a terminated text
    inline unsigned __int64 SFstrlen(const char* text)
    {
        return strlen(text);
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

        // src: PDB 1.10.155 (class, base, ToCStr, GetSize)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, the three CreateString forms, both CreateStringNode forms); its members are left out
        class ASStringManager
        {
        public:
            // an interned string of a terminated text
            ASString CreateString(const char* text) { return ASString(CreateStringNode(text)); }
            // an interned string of a text and a length
            ASString CreateString(const char* text, unsigned __int64 length) { return ASString(CreateStringNode(text, length)); }
            // an interned string of a String's text
            ASString CreateString(const String& text) { return ASString(CreateStringNode(text.ToCStr(), text.GetSize())); }

            ASStringNode* CreateStringNode(const char*);
            ASStringNode* CreateStringNode(const char*, unsigned __int64);
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, the CreateString forms
        // taking a terminated text and a String)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }
            ASString CreateString(const String& text) const { return pStringManager->CreateString(text); }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class Traits;
            class WeakProxy;

            class VM;
            class Value;
            class ASRefCountCollector;
            class STPtr;

            // src: PDB 1.10.155 (class template, member RefCount, the state enumerators, the first three virtual slots,
            // AddRef, Release, IsRefCntZero, Increment, Decrement, SetState, ReleaseInternal); the reference count is the
            // low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the PDB lacks
            // the enumerators); the collector links before it are one gap; the strong pointer is a friend, as in the
            // library
            template <int Id>
            class RefCountBaseGC
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class Pointee>
                friend class SPtr;
                template <class Pointee>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name)
            // the library defines Release after the class (a private member, as in the library)
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pickable pointer, the destructor,
            // SetPtr, the assignment from a pointer, GetPtr, operator->, the conversion to a pointer, AddRef, Release); a
            // pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
                friend class Value;

            public:
                // taken over without a new reference
                SPtr(Pickable<Pointee> picked) : pObject(picked.GetPtr()) {}
                ~SPtr() { Release(); }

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
                Pointee* operator->() const { return pObject; }
                operator Pointee*() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, its first base, member pVM, GetVM); the second base and the members before pVM are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, the attribute enumeration with its enumerators); its members are left out
            class SlotInfo
            {
            public:
                enum Attribute
                {
                    aNone = 0,
                    aReadOnly = 1,
                    aDontEnum = 2,
                    aDontDelete = 4,
                    aInternal = 8,
                    aCppBinding = 0x10
                };
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, AddDynamicSlotValuePair with a string
            // name); the members after the traits pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const;

                void AddDynamicSlotValuePair(const ASString&, const Value&, SlotInfo::Attribute = SlotInfo::aNone);

            private:
                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base)
            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, the union Extra with its
            // constructor, the unions V1U, V2U and VU (VU with its constructors from nothing and from a whole number), the
            // struct VStruct, the constructors from nothing, from another value, from a string and from a whole number,
            // the destructor, GetKind, IsWeakRef, IsRefCounted, GetUndefined, AddRefInternal, ReleaseInternal,
            // AddRefWeakRef, ReleaseWeakRef, AddRef, Release)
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
                __forceinline Value() : Flags(kUndefined) {}

                // the library's own force-inline marker
                __forceinline Value(const Value& from)
                    : Flags(from.Flags)
                    , Bonus(from.Bonus)
                    , value(from.value)
                {
                    from.AddRef();
                }

                Value(const ASString&);

                // the library's own force-inline marker
                __forceinline explicit Value(long number)
                    : Flags(kInt)
                    , value(number)
                {
                }

                ~Value()
                {
                    Release();
                }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // the library declares GetKind force-inlined
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static const Value& GetUndefined();

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }

            private:

                void AddRefInternal() const;
                void ReleaseInternal();

                void AddRefWeakRef() const;
                void ReleaseWeakRef();

                // the library's own force-inline marker
                __forceinline void AddRef() const
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            AddRefWeakRef();
                        else
                            AddRefInternal();
                    }
                }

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

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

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
                    // left unset
                    VU() {}
                    VU(long number) { VS._1.VInt = number; }

                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (enumeration, enumerator AS3Builtin_empty_; 65 entries in all)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            typedef ArrayDH<Value> ValueArray;

            namespace Impl
            {
                // src: PDB 1.10.155 (class, members Length, ValueHLowInd, ValueHHighInd, DefaultValue, ValueA and ValueH,
                // PushBack): the elements up to the first gap in an array, the rest in a hash by index
                class SparseArray
                {
                public:
                    void PushBack(const Value& v);

                private:
                    typedef HashDH<unsigned __int64, Value> IndexHash;

                    unsigned __int64 Length;
                    unsigned __int64 ValueHLowInd;
                    unsigned __int64 ValueHHighInd;
                    const Value DefaultValue;
                    ValueArray ValueA;
                    IndexHash ValueH;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (class, base, members OUTPUT_VECTOR_SIZE, CompRegExp, MatchOffset, MatchLength,
                    // Pattern, IsGlobal, LastIndex, OptionFlags and HasNamedGroups, both globalGet forms, AS3exec)
                    class RegExp : public Instances::fl::Object
                    {
                    public:
                        void globalGet(bool&);
                        void AS3exec(SPtr<Instances::fl::Object>&, const ASString&);

                        // the call form returning its answer
                        bool globalGet()
                        {
                            bool flag;
                            globalGet(flag);
                            return flag;
                        }

                        // room for 32 matches and the whole match, three numbers each
                        static const unsigned long OUTPUT_VECTOR_SIZE = 99;

                        real_pcre* CompRegExp;
                        long MatchOffset;
                        long MatchLength;
                        Scaleform::String Pattern;
                        bool IsGlobal;
                        long LastIndex;
                        int OptionFlags;
                        bool HasNamedGroups;
                    };

                    // src: PDB 1.10.155 (class, base, member SA, PushBack)
                    class Array : public Instances::fl::Object
                    {
                    public:
                        // the library's own force-inline marker
                        __forceinline void PushBack(const Value& v) { SA.PushBack(v); }

                    private:
                        Impl::SparseArray SA;
                    };
                }
            }

            // src: PDB 1.10.155 (class, member StringManagerRef, GetStringManager, MakeArray); the members before it are
            // one gap, the members after it are left out
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                Pickable<Instances::fl::Array> MakeArray() const;

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (function name)
            // the header defines this after the classes it needs
            inline VM& Object::GetVM() const
            {
                return GetTraits().GetVM();
            }

            namespace Impl
            {
                // @f4-second-body 0x14219ad70
                // written after the Scaleform GFx 4.3 source (the array's source, which the unit includes before the
                // regular expression's): the value appended at the end, into the array part while there is no gap, else
                // into the hash
                void SparseArray::PushBack(const Value& v)
                {
                    if (Length == ValueA.GetSize())
                    {
                        ValueA.PushBack(v);
                    }
                    else
                    {
                        ValueHHighInd = Length;
                        ValueH.Set(ValueHHighInd, v);
                    }

                    ++Length;
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    // written after the Scaleform GFx 4.3 source: the global flag, through the result parameter
                    void RegExp::globalGet(bool& flag)
                    {
                        flag = IsGlobal;
                    }

                    // written after the Scaleform GFx 4.3 source: RegExp.prototype.exec; the pattern is matched against
                    // the text from the last index when the expression is global (else from the start); the result is an
                    // array of the whole match and each group (undefined for a group that took no part), with the
                    // properties index and input and one property per named group, or null when nothing matched
                    void RegExp::AS3exec(SPtr<Instances::fl::Object>& result, const ASString& s)
                    {
                        long previousLastIndex = LastIndex;
                        long from = (globalGet() ? LastIndex : 0);
                        MatchOffset = MatchLength = 0;

                        const char* text = s.ToCStr();
                        int textLength = s.GetSize();
                        int outputVector[OUTPUT_VECTOR_SIZE];
                        int found = 0;

                        // the pattern matched from the start offset
                        if (from < 0 || from > textLength || (
                            found = pcre_exec(CompRegExp, 0, text, textLength, from,
                                              0x2000 /* the text is not checked as UTF-8 */, outputVector, OUTPUT_VECTOR_SIZE)) < 0)
                        {
                            MatchOffset = found;
                            result = 0;
                            return;
                        }
                        MatchOffset = outputVector[0];
                        MatchLength = outputVector[1] - outputVector[0];

                        VM& machine = GetVM();
                        StringManager& strings = machine.GetStringManager();

                        // the whole match and every group
                        SPtr<Instances::fl::Array> groups = machine.MakeArray();
                        for (long group = 0; group < found; group++)
                        {
                            if (outputVector[group*2] > -1)
                            {
                                String match(text + outputVector[group*2], outputVector[group*2 + 1] - outputVector[group*2]);
                                groups->PushBack(Value(strings.CreateString(match)));
                            }
                            else
                                groups->PushBack(Value::GetUndefined());
                        }
                        groups->AddDynamicSlotValuePair(strings.CreateString("index"), Value(MatchOffset));
                        groups->AddDynamicSlotValuePair(strings.CreateString("input"), Value(strings.CreateString(text)));

                        // one property per named group
                        if (HasNamedGroups)
                        {
                            int nameCount, nameEntrySize;
                            char* nameTable;
                            pcre_fullinfo(CompRegExp, 0, 8 /* the number of named groups */, &nameCount);
                            pcre_fullinfo(CompRegExp, 0, 7 /* the size of one name-table entry */, &nameEntrySize);
                            pcre_fullinfo(CompRegExp, 0, 9 /* the name table */, &nameTable);

                            for (int entry = 0; entry < nameCount; entry++)
                            {
                                String name(nameTable + 2, SFstrlen(nameTable + 2));
                                int number = (nameTable[0] << 8) + nameTable[1];
                                String value(text + outputVector[number*2], outputVector[number*2 + 1] - outputVector[number*2]);
                                groups->AddDynamicSlotValuePair(strings.CreateString(name), strings.CreateString(value));
                                nameTable += nameEntrySize;
                            }
                        }

                        if (globalGet())
                            LastIndex = MatchOffset + MatchLength;
                        if (LastIndex == previousLastIndex)
                            LastIndex++;

                        result = groups;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421740e0

// @f4 0x1421746f0
// Scaleform::GFx::AS3::Instances::fl::Array::AS3filter   as3_obj_array.cpp:1669
namespace f4m_142174700 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on PushBack (GFx/AS3/Obj/AS3_Obj_Array.h:463).
// src: PC_PDB_2019 0x142174700
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    void PushBack(const ValueType& val);
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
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
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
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
    void Set(void* pmemAddr, const CRef& key);
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const;
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
    void* pHeap;
public:
    typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>     BaseType;
    template<class CRef>
    void Set(const CRef& key)
    {
        BaseType::Set(pHeap, key);
    }
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
    };
    struct NodeHashF
    {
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
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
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
    inline void    Set(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }
    inline const U* Get(const C& key) const
    {
        const HashNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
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
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
public:
    T* GetPtr() const { return pV; }
    T* operator->() const
    {
        return pV;
    }
private:
    T* pV;
};
template<class C>
class Ptr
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
namespace Scaleform { namespace GFx {
struct ASStringNode
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SelfType& Pick(Pickable<ObjType> v)
    {
        if (v.GetPtr() != pObject)
        {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    inline
    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }
    inline
    Value() : Flags(kUndefined)
    {
    }
    inline
    explicit Value(UPInt v)
    : Flags(kUInt)
    , value(static_cast<UInt32>(v))
    {
    }
    explicit Value(Object* v);
    ~Value()
    {
        Release();
    }
public:
    bool& AsBool()
    {
        return value;
    }
public:
    static const Value& GetNull();
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsBool(const KindType k) { return k == kBoolean; }
    bool IsBool() const { return IsBool(GetKind()); }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsCallable() const ;
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    inline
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
    inline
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
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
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
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value AS3_Value_ctor(Object* v);

template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
template <typename T>
struct BoxArgV1
{
};
template <typename T1, typename T2>
struct BoxArgV2 : public BoxArgV1<T1>
{
};
template <typename T1, typename T2, typename T3>
struct BoxArgV3 : public BoxArgV2<T1, T2>
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void ReleaseInternal() const;
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_int,
    Traits_Vector_uint,
    Traits_Vector_double,
    Traits_Vector_String,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    Traits& GetTraits()
    {
        return *pTraits;
    }
    VM& GetVM() const;
protected:
    bool IsException() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
public:
    void* Alloc() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
    template <typename TR>
    inline Pickable<typename TR::InstanceType> MakeInstance(TR& tr)
    {
        return Pickable<typename TR::InstanceType>(new(tr.Alloc()) typename TR::InstanceType(tr));
    }
}
class Instance : public AS3::Object
{
public:
     void operator delete (void *ptr, void *ptr2) ;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxAllocatedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    typedef ValueStack OpStackType;
public:
    bool IsException() const
    {
        return HandleException;
    }
private:
	void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
public:
    inline
    void ExecuteUnsafe(const Value& func, const Value& _this,
                       Value& result, unsigned argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }
private:
    class GCGuard
    {
    };
private:
    bool                Initialized;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    SPtr<XMLSupport>    XMLSupport_;
    OpStackType         OpStack;
    RegistersType       RegisterFile;
    ScopeStackType      ScopeStack;
    bool                HandleException;
};
inline
bool Object::IsException() const
{
    return GetVM().IsException();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    void PushBack(const Value& v);
    const Value& At(UPInt ind) const;
    UPInt GetSize() const { return Length; }
private:
    UPInt GetValueHLowInd() const
    {
        return ValueHLowInd;
    }
    UPInt GetValueHHighInd() const
    {
        return ValueHHighInd;
    }
private:
    typedef HashDH<UPInt, Value> ValueHashDH;
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;
    const Value     DefaultValue;
    ValueArrayDH    ValueA;
    ValueHashDH     ValueH;
};
}
namespace Instances { namespace fl
{
    class Array : public Instances::fl::Object
    {
        template <class TR> friend Pickable<typename TR::InstanceType> InstanceTraits::MakeInstance(TR& tr);
    protected:
        Array(InstanceTraits::Traits& t);
    public:
        __forceinline void PushBack(const Value& v) { SA.PushBack(v); }
        inline const Value& At(UPInt ind) const { return SA.At(ind); }
        inline UPInt GetSize() const { return SA.GetSize(); }
    public:
        void AS3filter(SPtr<Instances::fl::Array>& result, const Value& callback, const Value& thisObject = Value::GetNull());
    private:
        Impl::SparseArray SA;
    };
}}
namespace InstanceTraits { namespace fl
{
    class Array : public fl::Object
    {
    public:
        typedef Instances::fl::Array InstanceType;
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
void SparseArray::PushBack(const Value& v)
{
    if (Length == ValueA.GetSize())
    {
        ValueA.PushBack(v);
    } else
    {
        ValueHHighInd = Length;
        ValueH.Set(ValueHHighInd, v);
    }
    ++Length;
}
const Value& SparseArray::At(UPInt ind) const
{
    if (ind < ValueA.GetSize())
        return ValueA[ind];
    else if (ind < GetValueHLowInd() || ind > GetValueHHighInd())
        return DefaultValue;
    else
    {
        const Value* vp;
        if ((vp = ValueH.Get(ind)) != 0)
            return *vp;
        else
            return DefaultValue;
    }
}
}
namespace Instances { namespace fl
{
    void Array::AS3filter(SPtr<Instances::fl::Array>& result, const Value& callback, const Value& thisObject)
    {
        InstanceTraits::fl::Array& itr = static_cast<InstanceTraits::fl::Array&>(GetTraits());
        Pickable<Array> r = MakeInstance(itr);
        result.Pick(r);
        if (!callback.IsNullOrUndefined())
        {
            Value _this(thisObject.IsNullOrUndefined() ? callback : thisObject);
            for(UPInt i = 0; i < GetSize(); ++i)
            {
                const Value argv[3] = {At(i), Value(i), AS3_Value_ctor(this)};
                if (!callback.IsCallable())
                    break;
                Value result;
                GetVM().ExecuteUnsafe(callback, _this, result, 3, argv);
                if (IsException())
                    break;
                if (!result.IsBool() || result.AsBool() == false)
                    continue;
                r->PushBack(At(i));
            }
        }
    }
}}
}}}
}   // namespace f4m_142174700

// @f4 0x142174b70
// Scaleform::GFx::AS3::Instances::fl::Array::AS3forEach   as3_obj_array.cpp:1702
namespace f4m_142174b80 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142174b80
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const;
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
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
    C   First;
    U   Second;
    struct NodeHashF
    {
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
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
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
    inline const U* Get(const C& key) const
    {
        const HashNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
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
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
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
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    inline
    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }
    inline
    Value() : Flags(kUndefined)
    {
    }
    inline
    explicit Value(UPInt v)
    : Flags(kUInt)
    , value(static_cast<UInt32>(v))
    {
    }

    ~Value()
    {
        Release();
    }
public:
    static const Value& GetNull();
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsCallable() const ;
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    inline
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
    inline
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
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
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
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
protected:
    bool IsException() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value AS3_Value_ctor(Object* v);
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxReservedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
typedef ValueRegisterFile RegistersType;
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    typedef ValueStack OpStackType;
public:
    bool IsException() const
    {
        return HandleException;
    }
private:
	void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
public:
    inline
    void ExecuteUnsafe(const Value& func, const Value& _this,
                       Value& result, unsigned argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }
private:
    class GCGuard
    {
    };
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    SPtr<XMLSupport>    XMLSupport_;
    OpStackType         OpStack;
    RegistersType       RegisterFile;
    ScopeStackType      ScopeStack;
    bool                HandleException;
};
inline
bool Object::IsException() const
{
    return GetVM().IsException();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    const Value& At(UPInt ind) const;
    UPInt GetSize() const { return Length; }
private:
    UPInt GetValueHLowInd() const
    {
        return ValueHLowInd;
    }
    UPInt GetValueHHighInd() const
    {
        return ValueHHighInd;
    }
private:
    typedef HashDH<UPInt, Value> ValueHashDH;
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;
    const Value     DefaultValue;
    ValueArrayDH    ValueA;
    ValueHashDH     ValueH;
};
}
// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value AS3_Value_ctor(Object* v);
namespace Instances { namespace fl
{
    class Array : public Instances::fl::Object
    {
    public:
        inline const Value& At(UPInt ind) const { return SA.At(ind); }
        inline UPInt GetSize() const { return SA.GetSize(); }
    public:
        void AS3forEach(const Value& result, const Value& callback, const Value& thisObject = Value::GetNull());
    private:
        Impl::SparseArray SA;
    };
}}
}}}
namespace Scaleform {
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
inline const Value& SparseArray::At(UPInt ind) const
{
    if (ind < ValueA.GetSize())
        return ValueA[ind];
    else if (ind < GetValueHLowInd() || ind > GetValueHHighInd())
        return DefaultValue;
    else
    {
        const Value* vp;
        if ((vp = ValueH.Get(ind)) != 0)
            return *vp;
        else
            return DefaultValue;
    }
}
}
// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value AS3_Value_ctor(Object* v);
namespace Instances { namespace fl
{
    void Array::AS3forEach(const Value& result, const Value& callback, const Value& thisObject)
    {
        if (!callback.IsNullOrUndefined())
        {
            Value _this(thisObject.IsNullOrUndefined() ? callback : thisObject);
            for(UPInt i = 0; i < GetSize(); ++i)
            {
                const Value argv[3] = {At(i), Value(i), AS3_Value_ctor(this)};
                if (!callback.IsCallable())
                    break;
                Value result;
                GetVM().ExecuteUnsafe(callback, _this, result, 3, argv);
                if (IsException())
                    break;
            }
        }
    }
}}
}}}
}   // namespace f4m_142174b80

// @f4 0x142176b10
// Scaleform::GFx::AS3::Instances::fl::Array::AS3map   as3_obj_array.cpp:1726
namespace f4m_142176b20 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142176b20
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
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
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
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
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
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
    void Set(void* pmemAddr, const CRef& key);
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const;
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
    void* pHeap;
public:
    typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>     BaseType;
    template<class CRef>
    void Set(const CRef& key)
    {
        BaseType::Set(pHeap, key);
    }
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
    };
    struct NodeHashF
    {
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
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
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
    inline void    Set(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }
    inline const U* Get(const C& key) const
    {
        const HashNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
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
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
public:
    T* GetPtr() const { return pV; }
    T* operator->() const
    {
        return pV;
    }
private:
    T* pV;
};
template<class C>
class Ptr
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
namespace Scaleform { namespace GFx {
struct ASStringNode
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SelfType& Pick(Pickable<ObjType> v)
    {
        if (v.GetPtr() != pObject)
        {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    inline
    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }
    inline
    Value() : Flags(kUndefined)
    {
    }
    inline
    explicit Value(UPInt v)
    : Flags(kUInt)
    , value(static_cast<UInt32>(v))
    {
    }
    explicit Value(Object* v);
    ~Value()
    {
        Release();
    }
public:
    static const Value& GetNull();
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsCallable() const ;
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    inline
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
    inline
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
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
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
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value AS3_Value_ctor(Object* v);

template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
template <typename T>
struct BoxArgV1
{
};
template <typename T1, typename T2>
struct BoxArgV2 : public BoxArgV1<T1>
{
};
template <typename T1, typename T2, typename T3>
struct BoxArgV3 : public BoxArgV2<T1, T2>
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void ReleaseInternal() const;
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_int,
    Traits_Vector_uint,
    Traits_Vector_double,
    Traits_Vector_String,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    Traits& GetTraits()
    {
        return *pTraits;
    }
    VM& GetVM() const;
protected:
    bool IsException() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
public:
    void* Alloc() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
    template <typename TR>
    inline Pickable<typename TR::InstanceType> MakeInstance(TR& tr)
    {
        return Pickable<typename TR::InstanceType>(new(tr.Alloc()) typename TR::InstanceType(tr));
    }
}
class Instance : public AS3::Object
{
public:
     void operator delete (void *ptr, void *ptr2) ;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxAllocatedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    typedef ValueStack OpStackType;
public:
    bool IsException() const
    {
        return HandleException;
    }
private:
	void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
public:
    inline
    void ExecuteUnsafe(const Value& func, const Value& _this,
                       Value& result, unsigned argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }
private:
    class GCGuard
    {
    };
private:
    bool                Initialized;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    SPtr<XMLSupport>    XMLSupport_;
    OpStackType         OpStack;
    RegistersType       RegisterFile;
    ScopeStackType      ScopeStack;
    bool                HandleException;
};
inline
bool Object::IsException() const
{
    return GetVM().IsException();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    void PushBack(const Value& v);
    const Value& At(UPInt ind) const;
    UPInt GetSize() const { return Length; }
private:
    UPInt GetValueHLowInd() const
    {
        return ValueHLowInd;
    }
    UPInt GetValueHHighInd() const
    {
        return ValueHHighInd;
    }
private:
    typedef HashDH<UPInt, Value> ValueHashDH;
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;
    const Value     DefaultValue;
    ValueArrayDH    ValueA;
    ValueHashDH     ValueH;
};
}
namespace Instances { namespace fl
{
    class Array : public Instances::fl::Object
    {
        template <class TR> friend Pickable<typename TR::InstanceType> InstanceTraits::MakeInstance(TR& tr);
    protected:
        Array(InstanceTraits::Traits& t);
    public:
        inline void PushBack(const Value& v) { SA.PushBack(v); }
        inline const Value& At(UPInt ind) const { return SA.At(ind); }
        inline UPInt GetSize() const { return SA.GetSize(); }
    public:
        void AS3map(SPtr<Instances::fl::Array>& result, const Value& callback, const Value& thisObject = Value::GetNull());
    private:
        Impl::SparseArray SA;
    };
}}
namespace InstanceTraits { namespace fl
{
    class Array : public fl::Object
    {
    public:
        typedef Instances::fl::Array InstanceType;
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
void SparseArray::PushBack(const Value& v)
{
    if (Length == ValueA.GetSize())
    {
        ValueA.PushBack(v);
    } else
    {
        ValueHHighInd = Length;
        ValueH.Set(ValueHHighInd, v);
    }
    ++Length;
}
const Value& SparseArray::At(UPInt ind) const
{
    if (ind < ValueA.GetSize())
        return ValueA[ind];
    else if (ind < GetValueHLowInd() || ind > GetValueHHighInd())
        return DefaultValue;
    else
    {
        const Value* vp;
        if ((vp = ValueH.Get(ind)) != 0)
            return *vp;
        else
            return DefaultValue;
    }
}
}
namespace Instances { namespace fl
{
    void Array::AS3map(SPtr<Instances::fl::Array>& result, const Value& callback, const Value& thisObject)
    {
        InstanceTraits::fl::Array& itr = static_cast<InstanceTraits::fl::Array&>(GetTraits());
        Pickable<Array> r = MakeInstance(itr);
        result.Pick(r);
        if (!callback.IsNullOrUndefined())
        {
            Value _this(thisObject.IsNullOrUndefined() ? callback : thisObject);
            for(UPInt i = 0; i < GetSize(); ++i)
            {
                const Value argv[3] = {At(i), Value(i), AS3_Value_ctor(this)};
                if (!callback.IsCallable())
                    break;
                Value result;
                GetVM().ExecuteUnsafe(callback, _this, result, 3, argv);
                if (IsException())
                    break;
                r->PushBack(result);
            }
        }
    }
}}
}}}
}   // namespace f4m_142176b20

// @f4 0x14217ac90
// Scaleform::GFx::AS3::Instances::fl::Array::AS3some   as3_obj_array.cpp:1756
namespace f4m_14217aca0 {
// Scaleform::GFx::AS3::Instances::fl::Array::AS3some (0x14217aca0)
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_Array.cpp (Array::AS3some, Impl::SparseArray::At)
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.h, AS3_Object.h, AS3_Traits.h, AS3_VM.h, Kernel/SF_Hash.h, Kernel/SF_ArrayBase.h
// src: PC_PDB_2019 0x14217aca0 (params result, callback, thisObject; locals _this, r, argv)

typedef unsigned __int64 size_t;
typedef __int64 ptrdiff_t;

namespace Scaleform {

typedef size_t         UPInt;
typedef ptrdiff_t      SPInt;
typedef unsigned short UInt16;
typedef long           SInt32;
typedef unsigned long  UInt32;
typedef double         Double;

enum { Stat_Default_Mem = 2 };

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Allocator.h (names only; this function uses no allocator code)
template<class T, int SID> struct AllocatorDH;
template<class T> struct AllocatorGH;

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_ArrayBase.h, SF_Array.h
struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T> struct ArrayDataDH
{
    T*                 Data;
    UPInt              Size;
    ArrayDefaultPolicy Policy;
    const void*        pHeap;   // const MemoryHeap*
};

template<class T> class ArrayDH
{
public:
    UPInt GetSize() const { return Data.Size; }
    const T& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayDataDH<T> Data;
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Hash.h
template<class C> class FixedSizeHash;

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const;

    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType* pTable;
};

template<class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};

template<class C, class U, class HashF>
struct HashNode
{
    C First;
    U Second;

    struct NodeHashF;
    struct NodeAltHashF;
};

template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
};

template<class C, class U, class HashNodeT, class Container>
class Hash
{
public:
    const U* Get(const C& key) const
    {
        const HashNodeT* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
    Container mHash;
};

template<class C, class U, class HashF = FixedSizeHash<C>, int SID = Stat_Default_Mem>
class HashDH
    : public Hash<C, U, HashNode<C, U, HashF>,
                  HashSetDH<HashNode<C, U, HashF>,
                            typename HashNode<C, U, HashF>::NodeHashF,
                            typename HashNode<C, U, HashF>::NodeAltHashF, SID,
                            HashsetCachedNodeEntry<HashNode<C, U, HashF>,
                                                   typename HashNode<C, U, HashF>::NodeHashF> > >
{
};

namespace GFx { namespace AS3 {

class Object;
class Class;
class Traits;
class WeakProxy;
class VM;
struct ASStringNode;

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.h
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };

    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }
    Value() : Flags(kUndefined)
    {
    }
    explicit Value(UPInt v)
    : Flags(kUInt)
    , value(static_cast<UInt32>(v))
    {
    }
    ~Value()
    {
        Release();
    }

    bool AsBool() const
    {
        return value;
    }

    static const Value& GetNull();

    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsBool(const KindType k) { return k == kBoolean; }
    bool IsBool() const { return IsBool(GetKind()); }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsCallable() const;
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

private:
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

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

    // The library's own unions (AS3_Value.h); only the members this function reads are kept.
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool          VBool;
        UInt32        VUInt;
        ASStringNode* VStr;
        Object*       VObj;
    };
    union V2U
    {
        Object*       VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(UInt32 v) { VS._1.VUInt = v; }
        operator bool() const { return VS._1.VBool; }

        double  VNumber;
        VStruct VS;
    };

    UInt32 Flags;
    Extra  Bonus;
    VU     value;
};

// Q14: the library declares `explicit Value(Object* v)` (AS3_Value.h) and defines it in AS3_Value.cpp; the game
// calls it out of line at 0x142065d50, which the kit does not bind by name, so it is reached by its address here
// (the result is constructed in place, as the constructor does).
Value AS3_Value_ctor(Object* v);

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h
class Traits
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
private:
    // GASRefCountBase (vtable, _pRCC, pNext, pPrev, RefCount) and Slots (FirstOwnSlotNum, Parent, VArray, Set),
    // then FirstOwnSlotInd, FixedValueSlotNumber, MemSize, Flags, TraitsType
    char  BasesAndFields[0x80];
    VM*   pVM;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h
class VM
{
public:
    virtual ~VM();

    bool IsException() const
    {
        return HandleException;
    }
private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc,
                               const Value* argv, bool result_on_stack = false);
public:
    void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }
private:
    // InDestructor, StringManagerRef, GC, UI, InInitializer, MHeap, XMLSupport_, OpStack, RegisterFile, ScopeStack
    char Fields[0xa0];
    bool HandleException;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h
class Object
{
public:
    virtual ~Object();

    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const
    {
        return GetTraits().GetVM();
    }
protected:
    bool IsException() const
    {
        return GetVM().IsException();
    }
private:
    // RefCountBaseGC: _pRCC, pNext, pPrev, RefCount
    void*   pRCC;
    void*   pNext;
    void*   pPrev;
    UInt32  RefCount;
    Traits* pTraits;
    void*   DynAttrs;          // HashLH<DynAttrsKey, Value>: one table pointer
    void*   pUserDataHolder;
};

namespace Impl {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_Array.h
class SparseArray
{
public:
    const Value& At(UPInt ind) const;
    UPInt GetSize() const { return Length; }
private:
    UPInt GetValueHLowInd() const { return ValueHLowInd; }
    UPInt GetValueHHighInd() const { return ValueHHighInd; }

    typedef HashDH<UPInt, Value> ValueHashDH;

    UPInt        Length;
    UPInt        ValueHLowInd;
    UPInt        ValueHHighInd;
    const Value  DefaultValue;
    ArrayDH<Value> ValueA;
    ValueHashDH  ValueH;
};

// Q14: the library defines SparseArray::At out of line in AS3_Obj_Array.cpp; the game inlines it into AS3some
// (no call in the listing), so it is an inline member here.
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_Array.cpp (SparseArray::At)
inline const Value& SparseArray::At(UPInt ind) const
{
    if (ind < ValueA.GetSize())
        return ValueA[ind];
    else if (ind < GetValueHLowInd() || ind > GetValueHHighInd())
        return DefaultValue;
    else
    {
        const Value* vp;
        if ((vp = ValueH.Get(ind)) != 0)
            return *vp;
        else
            return DefaultValue;
    }
}

} // namespace Impl

namespace Instances { namespace fl {

class Object : public AS3::Object
{
};

class Array : public Instances::fl::Object
{
public:
    const Value& At(UPInt ind) const { return SA.At(ind); }
    UPInt GetSize() const { return SA.GetSize(); }

    void AS3some(bool& result, const Value& callback, const Value& thisObject = Value::GetNull());
private:
    Impl::SparseArray SA;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_Array.cpp (Array::AS3some)
void Array::AS3some(bool& result, const Value& callback, const Value& thisObject)
{
    if (!callback.IsNullOrUndefined())
    {
        Value _this(thisObject.IsNullOrUndefined() ? callback : thisObject);

        for (UPInt i = 0; i < GetSize(); ++i)
        {
            const Value argv[3] = {At(i), Value(i), AS3_Value_ctor(this)};

            if (!callback.IsCallable())
                break;

            Value r;
            GetVM().ExecuteUnsafe(callback, _this, r, 3, argv);
            if (IsException())
                break;

            if (!r.IsBool() || r.AsBool() == true)
            {
                result = true;
                return;
            }
        }
    }

    result = false;
}

}} // namespace Instances::fl
}} // namespace GFx::AS3
} // namespace Scaleform
}   // namespace f4m_14217aca0

// @f4 0x14217d810
// Scaleform::GFx::AS3::InstanceTraits::fl::Number::AS3toFixed   as3_obj_number.cpp:94
namespace f4m_14217d820 {
struct CheckResult_14217d820 {
    bool Result;
};

struct ASStringNode_14217d820 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_14217d820 {
    ASStringNode_14217d820* pNode;
    __forceinline ASString_14217d820(ASStringNode_14217d820* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_14217d820();
};

struct VMError_14217d820 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_14217d820* pMessageNode;
    __forceinline ~VMError_14217d820();
};

struct StringDataPtr_14217d820 {
    const char* pStr;
    size_t Size;
};

struct Value_14217d820 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_14217d820 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_14217d820 {
    uint8_t pad00[0x10];
    StringManagerHolder_14217d820* pStringManagerHolder;
};

struct DoubleFormatter_14217d820 {
    void** vtable;
    uint8_t pad08[0x10];
    void* numericVtable;
    uint32_t Precision : 5;
    uint32_t padFlags : 27;
    uint8_t pad24[0x0c];
    uint32_t Type;
    uint32_t pad34;
    double Value;
    uint64_t pad40;
    char buf[0x15c];

    __forceinline DoubleFormatter_14217d820(double v);
    __forceinline ~DoubleFormatter_14217d820();
};

extern "C" {
extern void* DAT_142eaf310[];
CheckResult_14217d820* __fastcall AS3_Value_Convert2UInt32(const Value_14217d820* self, CheckResult_14217d820* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(DoubleFormatter_14217d820* self, double v);
StringDataPtr_14217d820* __fastcall Scaleform_DoubleFormatter_GetResult(const DoubleFormatter_14217d820* self, StringDataPtr_14217d820* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const DoubleFormatter_14217d820* self);
ASStringNode_14217d820* __fastcall GFx_ASStringManager_CreateStringNode(void* mgr, const char* str, size_t len);
void __fastcall AS3_Value_Assign(Value_14217d820* dst, const ASString_14217d820* str);
void __fastcall GFx_ASStringNode_ReleaseNode(ASStringNode_14217d820* node);
void __fastcall Scaleform_Formatter_dtor(DoubleFormatter_14217d820* self);
VMError_14217d820* __fastcall VM_Error_ctor(VMError_14217d820* err, int32_t id, VM_14217d820* vm);
void __fastcall AS3_VM_ThrowRangeError(VM_14217d820* vm, const VMError_14217d820* err);
}

__forceinline ASString_14217d820::~ASString_14217d820() {
    ASStringNode_14217d820* n = pNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline VMError_14217d820::~VMError_14217d820() {
    ASStringNode_14217d820* n = pMessageNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline DoubleFormatter_14217d820::DoubleFormatter_14217d820(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline DoubleFormatter_14217d820::~DoubleFormatter_14217d820() {
    numericVtable = DAT_142eaf310;
    Scaleform_Formatter_dtor(this);
}

// Formats a floating point number AS3 value using DoubleFormatter for toFixed and assigns the resulting string.
// src: PC_PDB_2019 0x14217d820
void AS3toFixed_Number_14217d820(const void* ti, VM_14217d820* vm, const Value_14217d820* _this, Value_14217d820* result, uint32_t argc, const Value_14217d820* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_14217d820 cr;
        if (!AS3_Value_Convert2UInt32(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision <= 20) {
        DoubleFormatter_14217d820 f(_this->VNumber);
        f.Type = 0;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_14217d820 res;
        StringDataPtr_14217d820* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManagerHolder_14217d820* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_14217d820* node = GFx_ASStringManager_CreateStringNode(mgr, pStr, len);
        ASString_14217d820 str(node);
        AS3_Value_Assign(result, &str);
    } else {
        VMError_14217d820 err;
        AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&err, 0x3ea, vm));
    }
}
}   // namespace f4m_14217d820

// @f4 0x14217d970
// Scaleform::GFx::AS3::InstanceTraits::fl::int_::AS3toFixed   as3_obj_int.cpp:90
namespace f4m_14217d980 {
struct CheckResult_14217d980 {
    bool Result;
};

struct ASStringNode_14217d980 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_14217d980 {
    ASStringNode_14217d980* pNode;
    __forceinline ASString_14217d980(ASStringNode_14217d980* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_14217d980();
};

struct VMError_14217d980 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_14217d980* pMessageNode;
    __forceinline ~VMError_14217d980();
};

struct StringDataPtr_14217d980 {
    const char* pStr;
    size_t Size;
};

struct Value_14217d980 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_14217d980 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_14217d980 {
    uint8_t pad00[0x10];
    StringManagerHolder_14217d980* pStringManagerHolder;
};

struct DoubleFormatter_14217d980 {
    void** vtable;
    uint8_t pad08[0x10];
    void* numericVtable;
    uint32_t Precision : 5;
    uint32_t padFlags : 27;
    uint8_t pad24[0x0c];
    uint32_t Type;
    uint32_t pad34;
    double Value;
    uint64_t pad40;
    char buf[0x15c];

    __forceinline DoubleFormatter_14217d980(double v);
    __forceinline ~DoubleFormatter_14217d980();
};

extern "C" {
extern void* DAT_142eaf310[];
CheckResult_14217d980* __fastcall AS3_Value_Convert2UInt32(const Value_14217d980* self, CheckResult_14217d980* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(DoubleFormatter_14217d980* self, double v);
StringDataPtr_14217d980* __fastcall Scaleform_DoubleFormatter_GetResult(const DoubleFormatter_14217d980* self, StringDataPtr_14217d980* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const DoubleFormatter_14217d980* self);
ASStringNode_14217d980* __fastcall GFx_ASStringManager_CreateStringNode(void* mgr, const char* str, size_t len);
void __fastcall AS3_Value_Assign(Value_14217d980* dst, const ASString_14217d980* str);
void __fastcall GFx_ASStringNode_ReleaseNode(ASStringNode_14217d980* node);
void __fastcall Scaleform_Formatter_dtor(DoubleFormatter_14217d980* self);
VMError_14217d980* __fastcall VM_Error_ctor(VMError_14217d980* err, int32_t id, VM_14217d980* vm);
void __fastcall AS3_VM_ThrowRangeError(VM_14217d980* vm, const VMError_14217d980* err);
}

__forceinline ASString_14217d980::~ASString_14217d980() {
    ASStringNode_14217d980* n = pNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline VMError_14217d980::~VMError_14217d980() {
    ASStringNode_14217d980* n = pMessageNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline DoubleFormatter_14217d980::DoubleFormatter_14217d980(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline DoubleFormatter_14217d980::~DoubleFormatter_14217d980() {
    numericVtable = DAT_142eaf310;
    Scaleform_Formatter_dtor(this);
}

// Formats a signed 32-bit integer AS3 value using DoubleFormatter for toFixed and assigns the resulting string.
// src: PC_PDB_2019 0x14217d980
void AS3toFixed_int_14217d980(const void* ti, VM_14217d980* vm, const Value_14217d980* _this, Value_14217d980* result, uint32_t argc, const Value_14217d980* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_14217d980 cr;
        if (!AS3_Value_Convert2UInt32(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision <= 20) {
        DoubleFormatter_14217d980 f((double)_this->VInt);
        f.Type = 0;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_14217d980 res;
        StringDataPtr_14217d980* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManagerHolder_14217d980* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_14217d980* node = GFx_ASStringManager_CreateStringNode(mgr, pStr, len);
        ASString_14217d980 str(node);
        AS3_Value_Assign(result, &str);
    } else {
        VMError_14217d980 err;
        AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&err, 0x3ea, vm));
    }
}
}   // namespace f4m_14217d980

// @f4 0x14217dad0
// Scaleform::GFx::AS3::InstanceTraits::fl::uint::AS3toFixed   as3_obj_uint.cpp:90
namespace f4m_14217dae0 {
struct CheckResult_14217dae0 {
    bool Result;
};

struct ASStringNode_14217dae0 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_14217dae0 {
    ASStringNode_14217dae0* pNode;
    __forceinline ASString_14217dae0(ASStringNode_14217dae0* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_14217dae0();
};

struct VMError_14217dae0 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_14217dae0* pMessageNode;
    __forceinline ~VMError_14217dae0();
};

struct StringDataPtr_14217dae0 {
    const char* pStr;
    size_t Size;
};

struct Value_14217dae0 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_14217dae0 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_14217dae0 {
    uint8_t pad00[0x10];
    StringManagerHolder_14217dae0* pStringManagerHolder;
};

struct DoubleFormatter_14217dae0 {
    void** vtable;
    uint8_t pad08[0x10];
    void* numericVtable;
    uint32_t Precision : 5;
    uint32_t padFlags : 27;
    uint8_t pad24[0x0c];
    uint32_t Type;
    uint32_t pad34;
    double Value;
    uint64_t pad40;
    char buf[0x15c];

    __forceinline DoubleFormatter_14217dae0(double v);
    __forceinline ~DoubleFormatter_14217dae0();
};

extern "C" {
extern void* DAT_142eaf310[];
CheckResult_14217dae0* __fastcall AS3_Value_Convert2UInt32(const Value_14217dae0* self, CheckResult_14217dae0* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(DoubleFormatter_14217dae0* self, double v);
StringDataPtr_14217dae0* __fastcall Scaleform_DoubleFormatter_GetResult(const DoubleFormatter_14217dae0* self, StringDataPtr_14217dae0* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const DoubleFormatter_14217dae0* self);
ASStringNode_14217dae0* __fastcall GFx_ASStringManager_CreateStringNode(void* mgr, const char* str, size_t len);
void __fastcall AS3_Value_Assign(Value_14217dae0* dst, const ASString_14217dae0* str);
void __fastcall GFx_ASStringNode_ReleaseNode(ASStringNode_14217dae0* node);
void __fastcall Scaleform_Formatter_dtor(DoubleFormatter_14217dae0* self);
VMError_14217dae0* __fastcall VM_Error_ctor(VMError_14217dae0* err, int32_t id, VM_14217dae0* vm);
void __fastcall AS3_VM_ThrowRangeError(VM_14217dae0* vm, const VMError_14217dae0* err);
}

__forceinline ASString_14217dae0::~ASString_14217dae0() {
    ASStringNode_14217dae0* n = pNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline VMError_14217dae0::~VMError_14217dae0() {
    ASStringNode_14217dae0* n = pMessageNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline DoubleFormatter_14217dae0::DoubleFormatter_14217dae0(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline DoubleFormatter_14217dae0::~DoubleFormatter_14217dae0() {
    numericVtable = DAT_142eaf310;
    Scaleform_Formatter_dtor(this);
}

// Formats a unsigned 32-bit integer AS3 value using DoubleFormatter for toFixed and assigns the resulting string.
// src: PC_PDB_2019 0x14217dae0
void AS3toFixed_uint_14217dae0(const void* ti, VM_14217dae0* vm, const Value_14217dae0* _this, Value_14217dae0* result, uint32_t argc, const Value_14217dae0* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_14217dae0 cr;
        if (!AS3_Value_Convert2UInt32(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision <= 20) {
        DoubleFormatter_14217dae0 f((double)_this->VUint);
        f.Type = 0;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_14217dae0 res;
        StringDataPtr_14217dae0* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManagerHolder_14217dae0* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_14217dae0* node = GFx_ASStringManager_CreateStringNode(mgr, pStr, len);
        ASString_14217dae0 str(node);
        AS3_Value_Assign(result, &str);
    } else {
        VMError_14217dae0 err;
        AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&err, 0x3ea, vm));
    }
}
}   // namespace f4m_14217dae0

// @f4 0x14217ddf0
// Scaleform::GFx::AS3::InstanceTraits::fl::Number::AS3toPrecision   as3_obj_number.cpp:114
namespace f4m_14217de00 {
struct CheckResult_14217de00 {
    bool Result;
};

struct ASStringNode_14217de00 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_14217de00 {
    ASStringNode_14217de00* pNode;
    __forceinline ASString_14217de00(ASStringNode_14217de00* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_14217de00();
};

struct VMError_14217de00 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_14217de00* pMessageNode;
    __forceinline ~VMError_14217de00();
};

struct StringDataPtr_14217de00 {
    const char* pStr;
    size_t Size;
};

struct Value_14217de00 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_14217de00 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_14217de00 {
    uint8_t pad00[0x10];
    StringManagerHolder_14217de00* pStringManagerHolder;
};

struct DoubleFormatter_14217de00 {
    void** vtable;
    uint8_t pad08[0x10];
    void* numericVtable;
    uint32_t Precision : 5;
    uint32_t padFlags : 27;
    uint8_t pad24[0x0c];
    uint32_t Type;
    uint32_t pad34;
    double Value;
    uint64_t pad40;
    char buf[0x15c];

    __forceinline DoubleFormatter_14217de00(double v);
    __forceinline ~DoubleFormatter_14217de00();
};

extern "C" {
extern void* DAT_142eaf310[];
CheckResult_14217de00* __fastcall AS3_Value_Convert2UInt32(const Value_14217de00* self, CheckResult_14217de00* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(DoubleFormatter_14217de00* self, double v);
StringDataPtr_14217de00* __fastcall Scaleform_DoubleFormatter_GetResult(const DoubleFormatter_14217de00* self, StringDataPtr_14217de00* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const DoubleFormatter_14217de00* self);
ASStringNode_14217de00* __fastcall GFx_ASStringManager_CreateStringNode(void* mgr, const char* str, size_t len);
void __fastcall AS3_Value_Assign(Value_14217de00* dst, const ASString_14217de00* str);
void __fastcall GFx_ASStringNode_ReleaseNode(ASStringNode_14217de00* node);
void __fastcall Scaleform_Formatter_dtor(DoubleFormatter_14217de00* self);
VMError_14217de00* __fastcall VM_Error_ctor(VMError_14217de00* err, int32_t id, VM_14217de00* vm);
void __fastcall AS3_VM_ThrowRangeError(VM_14217de00* vm, const VMError_14217de00* err);
}

__forceinline ASString_14217de00::~ASString_14217de00() {
    ASStringNode_14217de00* n = pNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline VMError_14217de00::~VMError_14217de00() {
    ASStringNode_14217de00* n = pMessageNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline DoubleFormatter_14217de00::DoubleFormatter_14217de00(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline DoubleFormatter_14217de00::~DoubleFormatter_14217de00() {
    numericVtable = DAT_142eaf310;
    Scaleform_Formatter_dtor(this);
}

// Formats a floating point number AS3 value using DoubleFormatter for toPrecision and assigns the resulting string.
// src: PC_PDB_2019 0x14217de00
void AS3toPrecision_Number_14217de00(const void* ti, VM_14217de00* vm, const Value_14217de00* _this, Value_14217de00* result, uint32_t argc, const Value_14217de00* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_14217de00 cr;
        if (!AS3_Value_Convert2UInt32(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision >= 1 && precision <= 21) {
        DoubleFormatter_14217de00 f(_this->VNumber);
        f.Type = 2;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_14217de00 res;
        StringDataPtr_14217de00* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManagerHolder_14217de00* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_14217de00* node = GFx_ASStringManager_CreateStringNode(mgr, pStr, len);
        ASString_14217de00 str(node);
        AS3_Value_Assign(result, &str);
    } else {
        VMError_14217de00 err;
        AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&err, 0x3ea, vm));
    }
}
}   // namespace f4m_14217de00

// @f4 0x14217df50
// Scaleform::GFx::AS3::InstanceTraits::fl::int_::AS3toPrecision   as3_obj_int.cpp:110
namespace f4m_14217df60 {
struct CheckResult_14217df60 {
    bool Result;
};

struct ASStringNode_14217df60 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_14217df60 {
    ASStringNode_14217df60* pNode;
    __forceinline ASString_14217df60(ASStringNode_14217df60* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_14217df60();
};

struct VMError_14217df60 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_14217df60* pMessageNode;
    __forceinline ~VMError_14217df60();
};

struct StringDataPtr_14217df60 {
    const char* pStr;
    size_t Size;
};

struct Value_14217df60 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_14217df60 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_14217df60 {
    uint8_t pad00[0x10];
    StringManagerHolder_14217df60* pStringManagerHolder;
};

struct DoubleFormatter_14217df60 {
    void** vtable;
    uint8_t pad08[0x10];
    void* numericVtable;
    uint32_t Precision : 5;
    uint32_t padFlags : 27;
    uint8_t pad24[0x0c];
    uint32_t Type;
    uint32_t pad34;
    double Value;
    uint64_t pad40;
    char buf[0x15c];

    __forceinline DoubleFormatter_14217df60(double v);
    __forceinline ~DoubleFormatter_14217df60();
};

extern "C" {
extern void* DAT_142eaf310[];
CheckResult_14217df60* __fastcall AS3_Value_Convert2UInt32(const Value_14217df60* self, CheckResult_14217df60* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(DoubleFormatter_14217df60* self, double v);
StringDataPtr_14217df60* __fastcall Scaleform_DoubleFormatter_GetResult(const DoubleFormatter_14217df60* self, StringDataPtr_14217df60* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const DoubleFormatter_14217df60* self);
ASStringNode_14217df60* __fastcall GFx_ASStringManager_CreateStringNode(void* mgr, const char* str, size_t len);
void __fastcall AS3_Value_Assign(Value_14217df60* dst, const ASString_14217df60* str);
void __fastcall GFx_ASStringNode_ReleaseNode(ASStringNode_14217df60* node);
void __fastcall Scaleform_Formatter_dtor(DoubleFormatter_14217df60* self);
VMError_14217df60* __fastcall VM_Error_ctor(VMError_14217df60* err, int32_t id, VM_14217df60* vm);
void __fastcall AS3_VM_ThrowRangeError(VM_14217df60* vm, const VMError_14217df60* err);
}

__forceinline ASString_14217df60::~ASString_14217df60() {
    ASStringNode_14217df60* n = pNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline VMError_14217df60::~VMError_14217df60() {
    ASStringNode_14217df60* n = pMessageNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline DoubleFormatter_14217df60::DoubleFormatter_14217df60(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline DoubleFormatter_14217df60::~DoubleFormatter_14217df60() {
    numericVtable = DAT_142eaf310;
    Scaleform_Formatter_dtor(this);
}

// Formats a signed 32-bit integer AS3 value using DoubleFormatter for toPrecision and assigns the resulting string.
// src: PC_PDB_2019 0x14217df60
void AS3toPrecision_int_14217df60(const void* ti, VM_14217df60* vm, const Value_14217df60* _this, Value_14217df60* result, uint32_t argc, const Value_14217df60* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_14217df60 cr;
        if (!AS3_Value_Convert2UInt32(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision >= 1 && precision <= 21) {
        DoubleFormatter_14217df60 f((double)_this->VInt);
        f.Type = 2;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_14217df60 res;
        StringDataPtr_14217df60* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManagerHolder_14217df60* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_14217df60* node = GFx_ASStringManager_CreateStringNode(mgr, pStr, len);
        ASString_14217df60 str(node);
        AS3_Value_Assign(result, &str);
    } else {
        VMError_14217df60 err;
        AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&err, 0x3ea, vm));
    }
}
}   // namespace f4m_14217df60

// @f4 0x14217e0b0
// Scaleform::GFx::AS3::InstanceTraits::fl::uint::AS3toPrecision   as3_obj_uint.cpp:110
namespace f4m_14217e0c0 {
struct CheckResult_14217e0c0 {
    bool Result;
};

struct ASStringNode_14217e0c0 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_14217e0c0 {
    ASStringNode_14217e0c0* pNode;
    __forceinline ASString_14217e0c0(ASStringNode_14217e0c0* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_14217e0c0();
};

struct VMError_14217e0c0 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_14217e0c0* pMessageNode;
    __forceinline ~VMError_14217e0c0();
};

struct StringDataPtr_14217e0c0 {
    const char* pStr;
    size_t Size;
};

struct Value_14217e0c0 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_14217e0c0 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_14217e0c0 {
    uint8_t pad00[0x10];
    StringManagerHolder_14217e0c0* pStringManagerHolder;
};

struct DoubleFormatter_14217e0c0 {
    void** vtable;
    uint8_t pad08[0x10];
    void* numericVtable;
    uint32_t Precision : 5;
    uint32_t padFlags : 27;
    uint8_t pad24[0x0c];
    uint32_t Type;
    uint32_t pad34;
    double Value;
    uint64_t pad40;
    char buf[0x15c];

    __forceinline DoubleFormatter_14217e0c0(double v);
    __forceinline ~DoubleFormatter_14217e0c0();
};

extern "C" {
extern void* DAT_142eaf310[];
CheckResult_14217e0c0* __fastcall AS3_Value_Convert2UInt32(const Value_14217e0c0* self, CheckResult_14217e0c0* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(DoubleFormatter_14217e0c0* self, double v);
StringDataPtr_14217e0c0* __fastcall Scaleform_DoubleFormatter_GetResult(const DoubleFormatter_14217e0c0* self, StringDataPtr_14217e0c0* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const DoubleFormatter_14217e0c0* self);
ASStringNode_14217e0c0* __fastcall GFx_ASStringManager_CreateStringNode(void* mgr, const char* str, size_t len);
void __fastcall AS3_Value_Assign(Value_14217e0c0* dst, const ASString_14217e0c0* str);
void __fastcall GFx_ASStringNode_ReleaseNode(ASStringNode_14217e0c0* node);
void __fastcall Scaleform_Formatter_dtor(DoubleFormatter_14217e0c0* self);
VMError_14217e0c0* __fastcall VM_Error_ctor(VMError_14217e0c0* err, int32_t id, VM_14217e0c0* vm);
void __fastcall AS3_VM_ThrowRangeError(VM_14217e0c0* vm, const VMError_14217e0c0* err);
}

__forceinline ASString_14217e0c0::~ASString_14217e0c0() {
    ASStringNode_14217e0c0* n = pNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline VMError_14217e0c0::~VMError_14217e0c0() {
    ASStringNode_14217e0c0* n = pMessageNode;
    if (--n->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline DoubleFormatter_14217e0c0::DoubleFormatter_14217e0c0(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline DoubleFormatter_14217e0c0::~DoubleFormatter_14217e0c0() {
    numericVtable = DAT_142eaf310;
    Scaleform_Formatter_dtor(this);
}

// Formats a unsigned 32-bit integer AS3 value using DoubleFormatter for toPrecision and assigns the resulting string.
// src: PC_PDB_2019 0x14217e0c0
void AS3toPrecision_uint_14217e0c0(const void* ti, VM_14217e0c0* vm, const Value_14217e0c0* _this, Value_14217e0c0* result, uint32_t argc, const Value_14217e0c0* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_14217e0c0 cr;
        if (!AS3_Value_Convert2UInt32(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision >= 1 && precision <= 21) {
        DoubleFormatter_14217e0c0 f((double)_this->VUint);
        f.Type = 2;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_14217e0c0 res;
        StringDataPtr_14217e0c0* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManagerHolder_14217e0c0* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_14217e0c0* node = GFx_ASStringManager_CreateStringNode(mgr, pStr, len);
        ASString_14217e0c0 str(node);
        AS3_Value_Assign(result, &str);
    } else {
        VMError_14217e0c0 err;
        AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&err, 0x3ea, vm));
    }
}
}   // namespace f4m_14217e0c0

// @f4 0x14217e370
// Scaleform::GFx::AS3::InstanceTraits::fl::Number::AS3toString   as3_obj_number.cpp:134
namespace f4m_14217e380 {
// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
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
                    kNumber = 4
                };
                typedef double Number;

                void Assign(const ASString& v);
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                } value;
            };

            UPInt SF_ECMA_dtostr(char* buffer, int bufSize, double val);

            namespace NumberUtil
            {
                inline bool IsNaNOrInf(double v)
                {
                    const unsigned __int64 bits = *reinterpret_cast<const unsigned __int64*>(&v);
                    return (bits & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL;
                }
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Number
                    {
                    public:
                        static void AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
                    };

                    // src: PC_PDB_2019 0x14217e380
                    void Number::AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
                    {
                        unsigned long radix = 10;
                        if (!_this.IsNumber())
                        {
                            vm.ThrowUninitializedError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
                            return;
                        }
                        if (argc > 0 && !argv[0].IsUndefined())
                        {
                            if (!argv[0].Convert2UInt32(radix))
                                return;
                            if (radix < 2 || radix > 36)
                            {
                                vm.ThrowSecurityError(VM::Error(VM::eInvalidRadixError, vm));
                                return;
                            }
                        }
                        const Value::Number v = _this.AsNumber();
                        if (radix == 10 || NumberUtil::IsNaNOrInf(v))
                        {
                            char buffer[40];
                            const UPInt len = SF_ECMA_dtostr(buffer, sizeof(buffer), v);
                            result.Assign(vm.GetStringManager().CreateString(buffer, len));
                        }
                        else
                        {
                            long iv;
                            if (!_this.Convert2Int32(iv))
                                return;
                            LongFormatter f(iv);
                            f.SetBase(radix);
                            f.SetBigLetters(false);
                            static_cast<Formatter&>(f).Convert();
                            const StringDataPtr r = f.Scaleform_LongFormatter_GetResult();
                            result.Assign(vm.GetStringManager().CreateString(r.ToCStr(), r.GetSize()));
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14217e380

// @f4 0x142193430
// Scaleform::GFx::AS3::Instances::fl::XMLList::GetNextPropertyName   as3_obj_xmllist.cpp:1761
namespace f4m_142193440 {
// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MsgFormat;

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

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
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

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Value
            {
            public:
                void Assign(const ASString& v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                } value;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned ind) : Index(ind) {}
                unsigned Get() const { return Index; }

            private:
                unsigned Index;
            };

            class Traits
            {
            public:
                char unk00[0x80];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the fields reached here
                    class XMLList
                    {
                    public:
                        virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

                        VM& GetVM() const { return *pTraits->pVM; }

                        void* unk08[4];
                        Traits* pTraits;
                        void* unk30[5];
                        void* ListData;
                        UPInt ListSize;
                    };

                    // src: PC_PDB_2019 0x142193440
                    void XMLList::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
                    {
                        StringManager& sm = GetVM().GetStringManager();
                        if (ind.Get() <= (unsigned)ListSize)
                        {
                            LongFormatter f(ind.Get() - 1);
                            f.Convert();
                            const char* s = f.ToCStr();
                            name.Assign(sm.CreateString(s, f.Scaleform_LongFormatter_GetSize()));
                        }
                        else
                            name.Assign(sm.GetBuiltin(2));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142193440

// @f4 0x1421a4e90
// Scaleform::GFx::AS3::Instances::fl::Date::formatDateTimeString   as3_obj_date.cpp:1014
namespace f4m_1421a4ea0 {
extern const char *fl_Date_DayNames[];
extern const char *fl_Date_MonthNames[];
namespace Scaleform {
class MsgFormat {
public:
  class Sink {
  public:
    int Type;
    char *Buf;
    size_t Size;
    Sink(char *b, size_t n) {
      Type = 2;
      Buf = b;
      Size = n;
    }
    struct Buffer {
      char *ptr;
      size_t len;
      Buffer(char *p, size_t l) : ptr(p), len(l) {}
    };
    Sink(const Buffer &str) {
      Type = 2;
      Buf = str.ptr;
      Size = str.len;
    }
  };
  virtual ~MsgFormat();
  unsigned char EscapeChar, FirstArgNum;
  unsigned short NonPosParamNum, UnboundFmtrInd;
  size_t StrSize;
  __int64 DataInd;
  void *pLocaleProvider;
  Sink Result;
  char Data[416];
  char MemPool[536];
  MsgFormat(const Sink &);
  void Parse(const char *);
  template <class T> void FormatD1(const T &);
  void FinishFormatD();
};
template <class A0>
inline size_t Format(const MsgFormat::Sink &sink, const char *fmt,
                     const A0 &a0) {
  MsgFormat msg(sink);
  msg.Parse(fmt);
  msg.FormatD1(a0);
  msg.FinishFormatD();
  return msg.StrSize;
}
template <class A0, class A1, class A2, class A3, class A4>
inline size_t Format(const MsgFormat::Sink &sink, const char *fmt, const A0 &a0,
                     const A1 &a1, const A2 &a2, const A3 &a3, const A4 &a4) {
  MsgFormat msg(sink);
  msg.Parse(fmt);
  msg.FormatD1(a0);
  msg.FormatD1(a1);
  msg.FormatD1(a2);
  msg.FormatD1(a3);
  msg.FormatD1(a4);
  msg.FinishFormatD();
  return msg.StrSize;
}
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Date {
public:
  struct DateHolder {
    double Entries[3], TimeInDay, Day;
    DateHolder(double, double);
  };
  struct TimeHolder {
    double Entries[4], Day, TimeInDay;
    TimeHolder(double, double);
  };
  static size_t formatDateTimeString(char *, size_t, double, int, bool, bool,
                                     bool);
};
// src: PC_PDB_2019 0x1421a4ea0
size_t Date::formatDateTimeString(char *buffer, size_t bufferSize, double t,
                                  int tza, bool needDate, bool needTime,
                                  bool utc) {
  union {
    double Number;
    unsigned __int64 Bits;
  } n;
  n.Number = t;
  if ((n.Bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL &&
      (n.Bits & 0xfffffffffffffULL)) {
    strcpy(buffer, "Invalid Date");
    return 12;
  }
  if (!utc)
    t += tza;
  size_t length = 0;
  DateHolder dh(t, 0);
  if (needDate) {
    int day = int(fmod(floor(t / 86400000.) + 4., 7.));
    if (day < 0)
      day += 7;
    int date = int(dh.Entries[2]);
    MsgFormat fmt(MsgFormat::Sink(buffer, bufferSize));
    fmt.Parse("{0} {1} {2} ");
    fmt.FormatD1(fl_Date_DayNames[day]);
    fmt.FormatD1(fl_Date_MonthNames[int(dh.Entries[1])]);
    fmt.FormatD1(date);
    fmt.FinishFormatD();
    length = fmt.StrSize;
  }
  if (needTime) {
    int hour, min, sec, tzaDelta;
    const char *gmtString;
    const char *format;
    {
      TimeHolder th(t, 0);
      int mins = tza / 60000;
      tzaDelta = mins + 40 * (mins / 60);
      gmtString = "GMT+";
      format = "{0:02}:{1:02}:{2:02}";
      if (!utc) {
        format = "{0:02}:{1:02}:{2:02} {3}{4:04}";
        if (tzaDelta < 0) {
          gmtString = "GMT-";
          tzaDelta = -tzaDelta;
        }
      }
      sec = int(th.Entries[2]);
      min = int(th.Entries[1]);
      hour = int(th.Entries[0]);
    }
    length +=
        Format(MsgFormat::Sink::Buffer(buffer + length, bufferSize - length),
               format, hour, min, sec, gmtString, tzaDelta);
  }
  if (needDate) {
    length += Format(MsgFormat::Sink(buffer + length, bufferSize - length),
                     needTime ? " {0}" : "{0}", int(dh.Entries[0]));
  }
  if (needTime && utc) {
    strcpy(buffer + length, " UTC");
    length += 4;
  }
  return length;
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a4ea0

// @f4 0x1421a81f0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::trace   as3_obj_global.cpp:769
namespace f4m_1421a8200 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421a8200
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
{
};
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
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return Scaleform_Memory_pGlobalHeap; }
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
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
public:
    String(const char* data, UPInt buflen);
    ~String()
    {
        GetData()->Release();
    }
    operator const char*() const        { return GetData()->Data; }
};
class StringBuffer
{
    char*           pData;
    UPInt           Size;
    UPInt           BufferSize;
    UPInt           GrowSize;
    mutable bool    LengthIsSize;
    MemoryHeap*    pHeap;
public:
    StringBuffer(MemoryHeap* pheap = Memory::GetGlobalHeap());
    ~StringBuffer();
    const char* ToCStr() const          { return (pData) ? pData : ""; }
    UPInt       GetSize() const         { return Size ; }
    void        AppendChar(UInt32 ch);
    void        AppendString(const char* putf8str, SPInt utf8StrSz = -1);
};
}
namespace Scaleform {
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
    struct ConstIterator
    {
    };
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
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
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
};
template<class C>
class Ptr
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
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;
    void    AddRef()
    {
        RefCount++;
    }
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
public:
    const char* ToCStr() const          { return pNode->pData; }
    unsigned    GetSize() const         { return pNode->Size; }
};
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
};
template<class C>
class ASStringNodeHashFunc
{
};
typedef HashSetUncachedLH<ASStringNode*,
                           ASStringNodeHashFunc<ASStringNode*>,
                           ASStringNodeHashFunc<ASStringNode*>,
                           StatMV_ASString_Mem> ASStringNodeHash;
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem>
{
    ASStringNodeHash StringSet;
    MemoryHeap*      pHeap;
    struct StringNodePage
    {
    };
    struct TextPage
    {
        struct Entry
        {
        };
    };
    ASStringNode*   pFreeStringNodes;
    StringNodePage* pStringNodePages;
    TextPage::Entry* pFreeTextBuffers;
    TextPage*       pTextBufferPages;
    ASStringNode    EmptyStringNode;
public:
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode;  }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder  Builtins[Builtin_Count];
    ASStringManager*    pStringManager;
public:
    ASString        CreateEmptyString() const                       { return ASString(pStringManager->GetEmptyStringNode()); }
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class GlobalObject;
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    CheckResult Convert2String(ASString& result) const;
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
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
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
class ASRefCountCollector : public RefCountCollector<Mem_Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String
};
class Object : public GASRefCountBase
{
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
public:
    StringManager& GetStringManager() const;
private:
    SPtr<Traits>    pTraits;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
namespace ClassTraits { namespace fl
{
    class Object : public Traits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances
{
    class FunctionBase : public Instances::fl::Object
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
public:
    virtual ~FlashUI() ;
public:
    enum OutputMessageType
    {
        Output_Message,
        Output_Error,
        Output_Warning,
        Output_Action
    };
    virtual void Output(OutputMessageType type, const char* msg) = 0;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
class ValueStack : public VSBase
{
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace ClassTraits {
    namespace fl
    {
        class Array;
    }
}
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
public:
    FlashUI& GetUI() const
    {
        return UI;
    }
private:
    class GCGuard
    {
    };
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
};
inline
StringManager& Object::GetStringManager() const
{
    return GetVM().GetStringManager();
}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
class FileConstants
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class GlobalObject : public Instances::fl::Object
    {
    };
    struct ConstStringKey
    {
    };
    class ConstStringHashFn
    {
    };
    class GlobalObjectCPP : public GlobalObject
    {
    public:
        void trace(Value& result, unsigned argc, const Value* const argv);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void GlobalObjectCPP::trace(Value& result, unsigned argc, const Value* const argv)
    {
        (result);
        StringBuffer r;
        VM& vm = GetVM();
        for(unsigned i = 0; i < argc; ++i)
        {
            if (i > 0)
                r.AppendChar(' ');
            ASString tmp(GetStringManager().CreateEmptyString());
            if (!argv[i].Convert2String(tmp))
                return;
            r.AppendString(String(tmp.ToCStr(), tmp.GetSize()));
        }
        r.AppendString("\n");
        {
            enum {MaxMsgSize = 2000};
            char tmp[MaxMsgSize];
            UPInt done = 0;
            UPInt left = r.GetSize();
            UPInt chunk_size;
            while (left)
            {
                chunk_size = Alg::Min(left, static_cast<UPInt>(MaxMsgSize) - 1);
                memcpy(tmp, r.ToCStr() + done, chunk_size);
                tmp[chunk_size] = 0;
                vm.GetUI().Output(FlashUI::Output_Message, tmp);
                done += chunk_size;
                left -= chunk_size;
            }
        }
    }
}}
}}}
}   // namespace f4m_1421a8200
