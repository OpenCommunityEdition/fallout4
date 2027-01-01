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

