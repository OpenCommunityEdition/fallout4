#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1421bb810
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::Socket,36,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::Func   as3_marshalling.h:2653
namespace f4m_1421bb820 {
namespace Scaleform
{
class MemoryHeap;

namespace GFx
{
class ASStringManager;

// src: PC_PDB_2019 for the type and ReleaseNode, reasoned names for the node fields.
struct ASStringNode
{
    void AddRef() { ++RefCount; }

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode(); // src: PC_PDB_2019 0x1421aca00

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t HashFlags;
};

// src: PC_PDB_2019 for the type, reasoned name for the node pointer.
class ASString
{
public:
    ASStringNode* pNode;
};

// src: PC_PDB_2019 for the type, reasoned names for the string manager layout.
class ASStringManager
{
public:
    virtual ~ASStringManager();

    MemoryHeap* pHeap;
    ASStringNode* pFreeStringNodes;
    void* pFreeTextBuffers;
    void* pStringNodePages;
    void* pTextBufferPages;
    void* pStringTable;
    size_t StringCount;
    ASStringNode EmptyStringNode;
};

namespace AS3
{
struct ThunkInfo;
class FlashUI;
class XMLSupport;
class Value;

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

// src: PC_PDB_2019 for the type, reasoned names for its built-in string cache.
class StringManager
{
public:
    ASStringNode* Builtins[65];
    ASStringManager* pStringManager;
};

// src: PC_PDB_2019 for the types, reasoned names for the storage fields.
class ValueStack
{
    Value* pCurrent;
    Value* pEnd;
    Value* pPage;
    void* pPages;
};

class ValueRegisterFile
{
    Value* pCurrent;
    Value* pEnd;
    Value* pPage;
    void* pPages;
    size_t Size;
};

// src: PC_PDB_2019 for the VM fields.
class VM
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    struct GCGuard
    {
        void* Collector;
    } GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    XMLSupport* XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    struct
    {
        Value* Data;
        size_t Size;
        size_t Capacity;
        MemoryHeap* Heap;
    } ScopeStack;
    bool HandleException;
};

// src: PC_PDB_2019 for Value layout, reasoned names for the object payload.
class Value
{
public:
    unsigned long Flags;
    union Extra
    {
        void* pTraits;
        size_t Index;
    } Bonus;
    union VU
    {
        Instances::fl_net::Socket* pObject;
        struct
        {
            void* pFunction;
            void* pReceiver;
        } Closure;
    } value;
};

// src: PC_PDB_2019 for the templates, reasoned names for the stored arguments.
template <class A1, class A2>
struct DefArgs2
{
    DefArgs2(A1 first, A2 second)
    {
        Arg2 = second;
        const bool releaseFirst = --first.pNode->RefCount == 0;
        Arg1 = first;
        if (releaseFirst)
            first.pNode->ReleaseNode();
        second.pNode->Release();
    }

    ASString Arg1;
    ASString Arg2;
};

template <class R, class A1, class A2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv,
              const DefArgs2<A1, A2>& defaults);

    VM& Vm;
    Value& Result;
    ASString Arg1;
    ASString Arg2;
};

template <class C, int Method, class R, class A1, class A2>
class ThunkFunc2
{
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result,
                     unsigned int argc, const Value* argv);
};

typedef void (Instances::fl_net::Socket::*SocketMethod)(const Value&, const ASString&, const ASString&);
extern "C" SocketMethod AS3_ThunkFunc2_Method;

// src: PC_PDB_2019 0x1421bb820
template <>
void ThunkFunc2<Instances::fl_net::Socket, 36, const Value, const ASString&, const ASString&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_net::Socket* socket = obj.value.pObject;
    const StringManager& strings = vm.GetStringManager();

    // Q14: Track the default references separately through argument conversion.
    ASString first;
    const ASString second = {&strings.pStringManager->EmptyStringNode};
    second.pNode->AddRef();
    first.pNode = &strings.pStringManager->EmptyStringNode;
    first.pNode->RefCount += 2;
    second.pNode->AddRef();

    UnboxArgV2<const Value, const ASString&, const ASString&> args(
        vm, result, argc, argv, DefArgs2<const ASString&, const ASString&>(first, second));
    if (!vm.IsException())
        (socket->*AS3_ThunkFunc2_Method)(args.Result, args.Arg1, args.Arg2);

    args.Arg2.pNode->Release();
    args.Arg1.pNode->Release();
    second.pNode->Release();
    first.pNode->Release();
}
}
}
}
}   // namespace f4m_1421bb820

// @f4 0x1421c1790
// Scaleform::GFx::AS3::DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long>::DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long>   as3_marshalling.h:1536
namespace f4m_1421c17a0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;

    void AddRef() { ++RefCount; }
};

class ASString {
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kThunkFunction,
        kString
    };
    enum {
        kKindMask = 0x1F,
        kWeakRefBit = 9
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value), value2(other.value2) {
        if (other.IsRefCounted()) {
            other.AddRef();
        }
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> kWeakRefBit) & 1) != 0; }

    void AddRef() const {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

public:
    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
struct ArgStorage {
    typedef T Type;
};
template <class T>
struct ArgStorage<const T&> {
    typedef T Type;
};

template <class T0, class T1, class T2, class T3>
class DefArgs4 {
public:
    DefArgs4(T0 a0, T1 a1, T2 a2, T3 a3) : A0(a0), A1(a1), A2(a2), A3(a3) {}

    typename ArgStorage<T0>::Type A0;
    typename ArgStorage<T1>::Type A1;
    typename ArgStorage<T2>::Type A2;
    __declspec(align(8)) typename ArgStorage<T3>::Type A3;
};

// src: PC_PDB_2019 0x1421c17a0
template DefArgs4<const ASString&, const Value&, bool, long>::DefArgs4(const ASString& a0, const Value& a1, bool a2, long a3);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c17a0

// @f4 0x1421c1810
// Scaleform::GFx::AS3::DefArgs5<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long,bool>::DefArgs5<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,lon   as3_marshalling.h:1550
namespace f4m_1421c1820 {
struct Source_1421c1620;

struct RefCounted_1421c1820 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Source_1421c1820 {
    uint32_t flags;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
};

struct Result_1421c1820 {
    RefCounted_1421c1820* ref;  
    uint32_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint8_t unk28;              
    uint8_t unk29[7];
    uint32_t unk30;             
    uint8_t unk34[4];
    uint8_t unk38;              
};
void AS3_Value_AddRefWeakRef(Source_1421c1620*);
void AS3_Value_AddRefInternal(Source_1421c1620*);

Result_1421c1820* AS3_DefArgs5_ctor(Result_1421c1820* result, RefCounted_1421c1820** refPtr, Source_1421c1820* source, uint8_t flag, uint32_t arg4, uint8_t arg5)
{
    RefCounted_1421c1820* ref = *refPtr;
    result->ref = ref;
    ++ref->refCount;

    result->unk08 = source->flags;
    result->unk10 = source->unk08;
    result->unk18 = source->unk10;
    result->unk20 = source->unk18;

    uint32_t flags = source->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            AS3_Value_AddRefWeakRef(reinterpret_cast<Source_1421c1620*>(source));
        else
            AS3_Value_AddRefInternal(reinterpret_cast<Source_1421c1620*>(source));
    }

    result->unk28 = flag;
    result->unk30 = arg4;
    result->unk38 = arg5;
    return result;
}
}   // namespace f4m_1421c1820

// @f4 0x1421c20a0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,long>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,long>   as3_marshalling.h:2342
namespace f4m_1421c20b0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void* AS3_Value_Convert2String(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        long lValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        AS3_Value_Convert2String(&arValue, &check, &arOut);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    A0 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    A1 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, const ASString&, long>;
}
}
}

// src: PC_PDB_2019 0x1421c20b0
}   // namespace f4m_1421c20b0

// @f4 0x1421c2180
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,bool>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,bool>   as3_marshalling.h:2342
namespace f4m_1421c2190 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" bool AS3_Value_Convert2Boolean(const void* apValue);
extern "C" void* AS3_Value_Convert2String(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        long lValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = AS3_Value_Convert2Boolean(&arValue);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        AS3_Value_Convert2String(&arValue, &check, &arOut);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    A0 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    A1 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, const ASString&, bool>;
}
}
}

// src: PC_PDB_2019 0x1421c2190
}   // namespace f4m_1421c2190

// @f4 0x1421c2330
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_net::NetConnection *,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform::GFx::AS3::Value const   as3_marshalling.h:2342
namespace f4m_1421c2340 {
struct AS3Value_1421c2340;
struct ASStringNode_1421c2340;
struct ASString_1421c2340;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_1421c2340* v);
void AS3_Value_ReleaseInternal(AS3Value_1421c2340* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_1421c2340* outVal, const AS3Value_1421c2340* srcVal);
void GFx_ASStringNode_ReleaseNode(ASStringNode_1421c2340* node);
struct CheckResult_1421c2340 { bool ok; };
CheckResult_1421c2340* AS3_Value_Convert2String(const AS3Value_1421c2340* self, CheckResult_1421c2340* out, ASString_1421c2340& res);
extern uint8_t AS3_fl_net_NetConnectionTI;
}

struct ASStringManager_1421c2340 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_1421c2340 {
    uint8_t unk00[0x08];
    ASStringManager_1421c2340* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_1421c2340 {
    ASStringNode_1421c2340* pNode;

    ASString_1421c2340(ASStringNode_1421c2340* n) : pNode(n) {}
    ASString_1421c2340(const ASString_1421c2340& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_1421c2340* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_1421c2340 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_1421c2340() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_1421c2340();
};

AS3Value_1421c2340::~AS3Value_1421c2340() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VM_1421c2340 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_1421c2340 {
    void* d1;
    ASString_1421c2340 d2;
};

struct UnboxArgV2_1421c2340 {
    VM_1421c2340* vm;
    AS3Value_1421c2340* result;
    void* v1;
    ASString_1421c2340 v2;

    UnboxArgV2_1421c2340() : v2(static_cast<ASStringNode_1421c2340*>(0)) {}
};

// src: PC_PDB_2019 0x1421c2340
UnboxArgV2_1421c2340* AS3_UnboxArgV2_ctor(UnboxArgV2_1421c2340* self, VM_1421c2340& vm_, AS3Value_1421c2340& r_, uint32_t argc, const AS3Value_1421c2340* argv, const DefPair_1421c2340& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_1421c2340 conv;
        AS3_Impl_CoerceInternal(&vm_, &AS3_fl_net_NetConnectionTI, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_1421c2340* nn = reinterpret_cast<ASStringNode_1421c2340*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_1421c2340 cr;
            AS3_Value_Convert2String(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_1421c2340

// @f4 0x1421c30f0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::URLRequest   as3_obj_net_urlrequest.cpp:94
namespace f4m_1421c3100 {
extern unsigned char DAT_142ec6b8c[];
extern unsigned char DAT_142ec73a0[];
__int64 AS3_VM_MakeArray(__int64, __int64);
void fl_Object_ctor_3();
__int64 GFx_ASStringManager_CreateStringNode(__int64, __int64);

__int64 fl_net_URLRequest_ctor_3(__int64 obj)
{
    __int64 value3;
    fl_Object_ctor_3();
    *(__int64*)obj = (__int64)DAT_142ec73a0;
    __int64 ptr = *(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80) + 0x10) + 0x208) + 64;
    *(__int64*)((char*)obj + 0x40) = ptr;
    *(int*)((char*)ptr + 0x18) += 1;
    *(int*)((char*)obj + 0x48) = 0;
    *(__int64*)((char*)obj + 0x50) = 0;
    __int64 value = *(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80) + 0x10) + 0x208);
    __int64 ptr2 = GFx_ASStringManager_CreateStringNode(value, (__int64)DAT_142ec6b8c);
    __int64 value2 = (__int64)&value3;
    *(__int64*)((char*)obj + 0x68) = ptr2;
    *(int*)((char*)ptr2 + 0x18) += 1;
    __int64 ptr3 = *(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80) + 0x10) + 0x208) + 64;
    *(__int64*)((char*)obj + 0x70) = ptr3;
    *(int*)((char*)ptr3 + 0x18) += 1;
    __int64 value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80);
    *(__int64*)((char*)obj + 0x78) = *(__int64*)AS3_VM_MakeArray(value4, value2);
    return obj;
}
}   // namespace f4m_1421c3100

// @f4 0x1421c3f10
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,bool>::~UnboxArgV3<Sca
namespace f4m_1421c3f20 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
} // namespace Instances

template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1();

private:
    unsigned char m_state[0x20];
};

template <class T, class A, class B>
class UnboxArgV2 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV2();

    ASString m_value;   // +0x20
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

typedef Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&>
    UnboxArgV2Shape;

typedef Scaleform::GFx::AS3::UnboxArgV1<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&>
    UnboxArgV1Base;

// src: PC_PDB_2019 0x1421c3f20
extern "C" void AS3_UnboxArgV3_dtor(UnboxArgV2Shape* self)
{
    self->m_value.~ASString();
    static_cast<UnboxArgV1Base*>(self)->~UnboxArgV1();
}
}   // namespace f4m_1421c3f20

// @f4 0x1421c3fc0
// `Scaleform::GFx::AS3::Instances::fl_net::SharedObject::FlushImpl'::`4'::DataWriter::~DataWriter
namespace f4m_1421c3fd0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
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
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void f_4_DataWriter_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c3fd0

// @f4 0x1421c4800
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::~URLRequest
namespace f4m_1421c4810 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x40];
    Object5* m40;
    uint32_t m48;
    uint8_t pad4c[0x1c];
    Object4* m68;
    Object3* m70;
    Object2* m78;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

void AS3_Instance_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void AS3_Value_ReleaseInternal(void*, unsigned int);
void AS3_Value_ReleaseWeakRef(void*, unsigned int);
void GFx_ASStringNode_ReleaseNode(void*);

void fl_net_URLRequest_dtor(Object* apArg1)
{
    if (apArg1->m78 != 0)
    {
        if ((((unsigned __int64)apArg1->m78) & 1) != 0)
        {
            apArg1->m78 = (Object2*)((uint8_t*)apArg1->m78 - 1);
        }
        else
        {
            if ((apArg1->m78->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m78;
                apArg1->m78->m20 = apArg1->m78->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    void* value4 = apArg1->m70;
    if (--apArg1->m70->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value4);
    }
    void* value6 = apArg1->m68;
    if (--apArg1->m68->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value6);
    }
    unsigned int value8 = apArg1->m48;
    if ((int)(value8 & 0x1f) > 9)
    {
        if (((value8 >> 9) & 1) != 0)
        {
            AS3_Value_ReleaseWeakRef(&apArg1->m48, value8 >> 9);
        }
        else
        {
            AS3_Value_ReleaseInternal(&apArg1->m48, value8 >> 9);
        }
    }
    void* value11 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value11);
    }
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_1421c4810

// @f4 0x1421c5af0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::`scalar deleting destructor'
namespace f4m_1421c5b00 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_net_URLRequest_dtor(void*, int);

void* fl_net_URLRequest_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    fl_net_URLRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5b00

// @f4 0x1421c5fb0
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::AS3Constructor   as3_obj_net_urlloader.cpp:97
namespace f4m_1421c5fc0 {
namespace Scaleform
{
class MemoryHeap;

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    ASStringNode* pLower;
    class ASStringManager* pManager;
    unsigned long RefCount;  // src: reference count used by ASString

    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* text, size_t length, unsigned long flags);
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { ++pNode->RefCount; }
    void Release()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
namespace Instances
{
namespace fl
{
class Namespace;
class XMLList;
}
}

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    typedef RefCountCollector<Stat> Collector;
    typedef void (*ChildVisitor)(Collector*, const RefCountBaseGC**);

    virtual ~RefCountBaseGC();
    virtual void ForEachChild_GC(Collector*, ChildVisitor) const;
    virtual void Finalize_GC();

    void Release() const
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    Collector* pCollector;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    mutable unsigned int RefCount;
    unsigned int CollectorFlags;
};

typedef RefCountBaseGC<328> GcObject;

// src: PC_PDB_2019 0x1421c5fc0
class Value
{
public:
    Value() : Flags(0) { Bonus.Raw = 0; }
    explicit Value(const ASString&);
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

    bool IsNullOrUndefined() const
    {
        return GetKind() == kUndefined || IsNull();
    }

private:
    enum Kind
    {
        kUndefined = 0,
        kLastPrimitive = 9,
        kObject = 10,
        kFirstNullableObject = 12,
        kLastNullableObject = 15
    };

    Kind GetKind() const { return static_cast<Kind>(Flags & 0x1f); }
    bool IsNull() const
    {
        const Kind kind = GetKind();
        return (kind >= kFirstNullableObject && kind <= kLastNullableObject || kind == kObject)
               && value.VS.pObject == 0;
    }
    bool IsRefCounted() const { return GetKind() > kLastPrimitive; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    union Extra
    {
        uintptr_t Raw;
    } Bonus;
    union VU
    {
        struct
        {
            GcObject* pObject;
            GcObject* pClosure;
        } VS;
        double Number;
    } value;
};

class Multiname
{
public:
    Multiname(Instances::fl::Namespace& ns, const Value& name);
    void Release()
    {
        Name.Release();
        Ns.Release();
    }

private:
    // src: namespace reference and tag observed in cleanup
    class NamespaceRef
    {
    public:
        void Release()
        {
            if (pObject)
            {
                if (reinterpret_cast<uintptr_t>(pObject) & 1)
                    pObject = reinterpret_cast<GcObject*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                else
                    pObject->Release();
            }
        }

    private:
        GcObject* pObject;
    };

    unsigned int Kind;
    NamespaceRef Ns;
    Value Name;
};

class CheckResult
{
public:
    explicit CheckResult(bool result);

private:
    bool Result;
};

class StringManager
{
public:
    ASStringManager& GetManager() const { return *pManager; }

private:
    ASStringNode* Builtins[65];  // src: built-in string manager specialization
    ASStringManager* pManager;
};

// src: VM accessors and the namespace used for public property lookup
class VM
{
public:
    virtual ~VM();

    MemoryHeap* pHeap;
    StringManager* pStringManager;
    class FlashUI* pUI;
    RefCountCollector<328>* pGC;
    class VMAppDomain* pSystemDomain;
    class VMAppDomain* pCurrentDomain;
    class VMFile* pCurrentFile;
    class CallFrame* pCurrentFrame;
    Value Exception;
    Value GlobalObject;
    Value DefaultXMLNamespace;
    class OpStack* pOpStack;
    class ScopeStack* pScopeStack;
    class RegisterFile* pRegisterFile;
    class VMAppDomain* pFrameDomain;
    class ClassesClass* pClassClass;
    class ClassesFunction* pClassFunction;
    class ClassesString* pClassString;
    class InstanceTraitsClass* pITraitsClass;
    class InstanceTraitsObject* pITraitsObject;
    class InstanceTraitsFunction* pITraitsFunction;
    class InstanceTraitsString* pITraitsString;
    class InstanceTraitsNamespace* pITraitsNamespace;
    class InstanceTraitsNumber* pITraitsNumber;
    class InstanceTraitsBoolean* pITraitsBoolean;
    class InstanceTraitsSInt* pITraitsSInt;
    class InstanceTraitsUInt* pITraitsUInt;
    class InstanceTraitsNull* pITraitsNull;
    class InstanceTraitsVoid* pITraitsVoid;
    class InstanceTraitsArray* pITraitsArray;
    class InstanceTraitsDomain* pITraitsDomain;
    class VectorTraits* pITraitsVectorSInt;
    class VectorTraits* pITraitsVectorNumber;
    class VectorTraits* pITraitsVectorString;
    class VectorTraits* pITraitsVectorUInt;
    class NamespaceSet* pNamespaces;
    class Class* pClassUInt;
    class Class* pClassVectorUInt;
    class VTable* pCurrentVTable;
    class NamespaceSet* pNamespacePool;
    class ExceptionTable* pExceptionTable;
    class GlobalObjectScript* pGlobalObject;
    Instances::fl::Namespace* pVectorNamespace;
    Instances::fl::Namespace* pPublicNamespace;
};

// src: Traits accessors and the VM link used by Object
class Traits : public GcObject
{
public:
    Traits* pParent;
    class VTable* pVTable;
    class Class* pConstructor;
    class Slots* pSlots;
    class VMAppDomain* pAppDomain;
    class VMAbcFile* pFile;
    class ScopeStack* pStoredScopeStack;
    size_t FirstOwnSlot;
    unsigned int MemSize;
    unsigned int TraitsFlags;
    const class TypeInfo* pTypeInfo;
    class GlobalObjectScript* pGlobalObject;
    VM* pVM;
};

class SlotInfo
{
public:
    enum Attribute : unsigned int;
};

class Object : public GcObject
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
    virtual void Call(const Value& receiver, Value& result, unsigned int argc, const Value* argv);
    virtual void AddDynamicSlotValuePair(const Value& name, const Value& value, SlotInfo::Attribute attrs);
    virtual bool HasProperty(const Multiname& name, bool inherited);
    virtual CheckResult GetProperty(const Multiname& name, Value& result);
    virtual CheckResult SetProperty(const Multiname& name, const Value& value);
    virtual CheckResult DeleteProperty(const Multiname& name);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& name, Value& result, unsigned int argc, const Value* argv);

protected:
    Traits* pTraits;
};

namespace Instances
{
namespace fl_events
{
class EventDispatcher : public Object {};
}

namespace fl_net
{
class URLLoader : public fl_events::EventDispatcher
{
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1421c5fc0
void URLLoader::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc < 1)
        return;

    if (argv[0].IsNullOrUndefined())
        return;

    VM& vm = *pTraits->pVM;
    Value result;
    ASString name(vm.pStringManager->GetManager().CreateConstStringNode("load", 4, 0));
    Value nameValue(name);
    Multiname prop_name(*vm.pPublicNamespace, nameValue);
    nameValue.Release();
    name.Release();
    ExecutePropertyUnsafe(prop_name, result, argc, argv);
    prop_name.Release();
    result.Release();
}
}
}
}
}
}
}   // namespace f4m_1421c5fc0

// @f4 0x1421c6790
// Scaleform::GFx::AS3::ASSharedObjectLoader::Begin   as3_obj_net_sharedobject.cpp:65
namespace f4m_1421c67a0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;     // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

struct Memory
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <int Stat>
struct AllocatorBaseGH
{
    static void Free(void* p) { Memory::Free(p); }
};

template <class T, int Stat>
struct AllocatorGH : AllocatorBaseGH<Stat> {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetMinCapacity() const { return 0; }
    bool NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    UPInt Size;             // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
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
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void PushBack(const T& val);
    void Clear() { this->ResizeNoConstruct(this, 0); }
};

namespace GFx {

class SharedObjectVisitor
{
public:
    virtual ~SharedObjectVisitor();
    virtual void Begin() = 0;
    char pad08[8];
};

namespace AS3 {

class VM;

namespace Instances { namespace fl { class Object; } }

class ASSharedObjectLoader : public SharedObjectVisitor
{
public:
    virtual void Begin();

    VM* pVM;                                                                                 // 0x10
    Instances::fl::Object* pData;                                                            // 0x18
    ArrayData<Instances::fl::Object*, AllocatorGH<Instances::fl::Object*, 2>, ArrayDefaultPolicy> ObjectStack;   // 0x20
    bool bArrayIsTop;                                                                        // 0x38
};

// src: PC_PDB_2019 0x1421c67a0
void ASSharedObjectLoader::Begin()
{
    ObjectStack.Clear();
    ObjectStack.PushBack(pData);
}

}
}
}
}   // namespace f4m_1421c67a0

// @f4 0x1421c6bf0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::ExecuteCloseEvent   as3_obj_net_socket.cpp:1061
namespace f4m_1421c6c00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct RefNode;
struct Event;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208;
};

struct RefNode
{
    uint8_t pad0[0x18];
    int refCount;
};

struct Event
{
    uint8_t pad0[0x20];
    int refCount;
    uint8_t pad24[0x2c];
    void* target;
};

void* AS3_RefCountBaseGC_ReleaseInternal(void*);
void* AS3_SPtr_SetPtr(void*, Object*);
RefNode* GFx_ASStringManager_CreateConstStringNode(void*, void*, int, int);
void* GFx_ASStringNode_ReleaseNode(void*);
void* fl_events_EventDispatcher_CreateEventObject(Object*, void*, void*, int, unsigned char);
void* fl_events_EventDispatcher_DispatchSingleEvent(Object*, void*, int);
unsigned char fl_events_EventDispatcher_HasEventHandler(Object*, void*, int);

static inline void ReleaseEventIfNeeded(Event* evt)
{
    if (((uintptr_t)evt & 1) != 0)
        return;
    int count = evt->refCount;
    if ((count & 0x3fffff) == 0)
        return;
    evt->refCount = count - 1;
    AS3_RefCountBaseGC_ReleaseInternal(evt);
}

static inline void ReleaseName(RefNode* node)
{
    if (--node->refCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
}

void fl_net_Socket_ExecuteCloseEvent(Object* apArg1)
{
    Object2* base;
    base = apArg1->m28;
    int flags;
    flags = 0;
    auto t2 = base->m80->m10->m208;
    RefNode* evtName = (RefNode*)GFx_ASStringManager_CreateConstStringNode(t2, "close", 5, flags);
    ++evtName->refCount;

    if (fl_events_EventDispatcher_HasEventHandler(apArg1, &evtName, 0) != 0)
    {
        Event* efe;
        fl_events_EventDispatcher_CreateEventObject(apArg1, &efe, &evtName, 0, 0);
        auto t1 = (uint8_t*)efe;
        AS3_SPtr_SetPtr(t1 + 0x50, apArg1);
        fl_events_EventDispatcher_DispatchSingleEvent(apArg1, efe, 0);
        if (efe != 0)
            ReleaseEventIfNeeded(efe);
    }

    ReleaseName(evtName);
}
}   // namespace f4m_1421c6c00

// @f4 0x1421c6cc0
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::ExecuteCompleteEvent   as3_obj_net_urlloader.cpp:153
namespace f4m_1421c6cd0 {
void AS3_RefCountBaseGC_ReleaseInternal(__int64);          // ReleaseInternal
void AS3_SPtr_SetPtr(__int64, __int64); // SPtr<Object>::SetPtr
void GFx_ASStringNode_ReleaseNode(__int64);          // ASStringNode::ReleaseNode
void fl_events_EventDispatcher_CreateEventObject(__int64, __int64, __int64, bool, bool);
void fl_events_EventDispatcher_DispatchSingleEvent(__int64, __int64, bool);
bool fl_events_EventDispatcher_HasEventHandler(__int64, __int64, bool);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
class ASStringNode  // src: PDB 1.10.155
{
public:
    char pad00[0x18];
    int RefCount;  // 0x18
};

class ASString  // src: PDB 1.10.155
{
public:
    ASStringNode* pNode;
};

template <class T>
class SPtr  // src: PDB 1.10.155
{
public:
    T* pObject;
};

class VM;  // src: PDB 1.10.155

class RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad00[0x20];
    unsigned int RefCount;  // 0x20
};

class VM  // src: PDB 1.10.155
{
public:
    char pad00[0x298];
    ASStringNode* pEventName;  // 0x298, vtable slot 83
};

namespace fl
{
class Object : public RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad24[0x2C];
    SPtr<Object> Target;  // 0x50
    char pad58[0x278];
    VM* pVM;  // 0x2d0
};
}  // namespace fl

namespace fl_events
{
class Event : public fl::Object  // src: PDB 1.10.155
{
};
}  // namespace fl_events

class VMPTraits  // src: PDB 1.10.155
{
public:
    char pad00[0x80];
    fl::Object* pObject;  // 0x80
};

namespace fl_net
{
class URLLoader  // src: PDB 1.10.155
{
public:
    char pad00[0x28];
    VMPTraits* pTraits;  // 0x28

    void ExecuteCompleteEvent();  // src: PC_PDB_2019 0x1421c6cd0
};

// Dispatches the complete event when the loader has a listener.
void URLLoader::ExecuteCompleteEvent()
{
    ASString evtName;
    evtName.pNode = this->pTraits->pObject->pVM->pEventName;
    ++evtName.pNode->RefCount;
    if (fl_events_EventDispatcher_HasEventHandler((__int64)this, (__int64)&evtName, false))
    {
        SPtr<fl_events::Event> efe;
        fl_events_EventDispatcher_CreateEventObject((__int64)this, (__int64)&efe, (__int64)&evtName, false, false);
        AS3_SPtr_SetPtr((__int64)&efe.pObject->Target, (__int64)this);
        fl_events_EventDispatcher_DispatchSingleEvent((__int64)this, (__int64)efe.pObject, false);
        fl_events::Event* pObject = efe.pObject;
        if (pObject != nullptr && ((__int64)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal((__int64)pObject);
            }
        }
    }
    ASStringNode* pNode = evtName.pNode;
    if (--evtName.pNode->RefCount == 0)
        GFx_ASStringNode_ReleaseNode((__int64)pNode);
}
}  // namespace fl_net
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1421c6cd0

// @f4 0x1421c6d70
// Scaleform::GFx::AS3::Instances::fl_net::Socket::ExecuteConnectEvent   as3_obj_net_socket.cpp:1073
namespace f4m_1421c6d80 {
// src: PC_PDB_2019 0x1421c6d80

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned long RefCount;        // +0x18
    unsigned long HashFlags;
    unsigned int Size;
    void ReleaseNode() throw();
};

class ASString {
public:
    ASStringNode* node_;
    ~ASString() throw() {
        ASStringNode* n = node_;
        if (--n->RefCount == 0)
            n->ReleaseNode();
    }
};

struct ASStringManager {
    char pad0[0x200];
    ASStringNode* pDummy;
    ASStringNode* CreateConstStringNode(const char* p, unsigned __int64 len, unsigned long flags) throw();
};

struct StrChain3 {
    char pad3[0x208];
    ASStringManager* pMgr; // +0x208
};
struct StrChain2 {
    char pad2[0x10];
    StrChain3* p3; // +0x10
};
struct StrChain1 {
    char pad1[0x80];
    StrChain2* p2; // +0x80
};

namespace AS3 {

namespace Instances {
namespace fl {
class Object {
public:
    char pad[0x28];
    StrChain1* pChain1; // +0x28
};
} // namespace fl
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr& SetPtr(T* p) throw();
    ~SPtr() throw();
};

namespace Instances {
namespace fl_events {

class Event;

class EventDispatcher : public Instances::fl::Object {
public:
    bool HasEventHandler(const ASString& name, bool b) const throw();
    SPtr<Event> CreateEventObject(const ASString& name, bool b1, bool b2) throw();
protected:
    bool DispatchSingleEvent(Event* pEvent, bool b) throw();
};

} // namespace fl_events
} // namespace Instances

template <unsigned int N>
class RefCountBaseGC {
private:
    void ReleaseInternal() const throw();
public:
    char pad[0x20];
    unsigned long RefCount; // +0x20
    template <class T> friend class SPtr;
};

namespace Instances {
namespace fl_events {
class Event : public RefCountBaseGC<328> {
};
} // namespace fl_events
} // namespace Instances

template <class T>
SPtr<T>::~SPtr() throw() {
    T* p = pObject;
    if (!p)
        return;
    if ((uintptr_t)p & 1)
        return;
    if (p->RefCount & 0x3fffff)
    {
        --p->RefCount;
        p->ReleaseInternal();
    }
}

namespace Instances {
namespace fl_net {

class Socket : public Instances::fl_events::EventDispatcher {
public:
    void ExecuteConnectEvent();
};

} // namespace fl_net
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

void Scaleform::GFx::AS3::Instances::fl_net::Socket::ExecuteConnectEvent()
{
    ASString evtName;
    StrChain1* c1 = pChain1;
    StrChain2* c2 = c1->p2;
    StrChain3* c3 = c2->p3;
    ASStringManager* mgr = c3->pMgr;
    evtName.node_ = mgr->CreateConstStringNode("connect", 7, 0);
    ++evtName.node_->RefCount;

    if (HasEventHandler(evtName, false))
    {
        SPtr<Instances::fl_events::Event> efe = CreateEventObject(evtName, false, false);
        ((SPtr<Instances::fl::Object>*)((char*)efe.pObject + 0x50))->SetPtr(this);
        DispatchSingleEvent(efe.pObject, false);
    }
}
}   // namespace f4m_1421c6d80

// @f4 0x1421c6e40
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::ExecuteErrorEvent   as3_obj_net_urlloader.cpp:165
namespace f4m_1421c6e50 {
struct Node_1421c6e50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;              
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

extern "C" void fl_events_EventDispatcher_CreateIOErrorEventObject(void* owner, Node_1421c6e50** out, void* arg);
extern "C" void AS3_SPtr_SetPtr(void* ptr, void* owner);
extern "C" void fl_events_EventDispatcher_DispatchSingleEvent(void* owner, void* node, uint32_t flags);
void AS3_RefCountBaseGC_ReleaseInternal();

void fl_net_URLLoader_ExecuteErrorEvent(void* owner, void* arg)
{
    Node_1421c6e50* node;
    fl_events_EventDispatcher_CreateIOErrorEventObject(owner, &node, arg);
    AS3_SPtr_SetPtr((char*)node + 0x50, owner);
    fl_events_EventDispatcher_DispatchSingleEvent(owner, node, 0);

    if (node != 0 && ((uint8_t)(uintptr_t)node & 1) == 0)
    {
        uint32_t flags = node->flags;
        if ((flags & 0x3fffff) != 0)
        {
            node->flags = flags - 1;
            AS3_RefCountBaseGC_ReleaseInternal();
        }
    }
}
}   // namespace f4m_1421c6e50

// @f4 0x1421c6ea0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::ExecuteIOErrorEvent   as3_obj_net_socket.cpp:1099
namespace f4m_1421c6eb0 {
struct Node_1421c6e50;

struct Node_1421c6eb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;              
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

extern "C" void fl_events_EventDispatcher_CreateIOErrorEventObject(void*, Node_1421c6e50**, void*);
extern "C" void AS3_SPtr_SetPtr(void* ptr, void* owner);
extern "C" void fl_events_EventDispatcher_DispatchSingleEvent(void* owner, void* node, uint32_t flags);
void AS3_RefCountBaseGC_ReleaseInternal();

void fl_net_Socket_ExecuteIOErrorEvent(void* owner, void* arg)
{
    Node_1421c6eb0* node;
    fl_events_EventDispatcher_CreateIOErrorEventObject(owner, reinterpret_cast<Node_1421c6e50**>(&node), arg);
    AS3_SPtr_SetPtr((char*)node + 0x50, owner);
    fl_events_EventDispatcher_DispatchSingleEvent(owner, node, 0);

    if (node != 0 && ((uint8_t)(uintptr_t)node & 1) == 0)
    {
        uint32_t flags = node->flags;
        if ((flags & 0x3fffff) != 0)
        {
            node->flags = flags - 1;
            AS3_RefCountBaseGC_ReleaseInternal();
        }
    }
}
}   // namespace f4m_1421c6eb0

// @f4 0x1421c6fb0
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::ExecuteProgressEvent   as3_obj_net_urlloader.cpp:125
namespace f4m_1421c6fc0 {
// A string node keeps a reference count at a fixed offset.  src: reasoned name
struct ASStringNode {
    char reserved[0x18];
    long refCount;                 // +0x18
};

// A string is a single pointer to its interned node.  src: reasoned name
struct ASString {
    ASStringNode* node;            // +0x00
};

struct Level1 {
    char reserved[0x80];
    void* field80;                 // +0x80
};

struct Level2 {
    char reserved[0x2d0];
    void* field2d0;                // +0x2d0
};

struct Level3 {
    char reserved[0x2a0];
    ASStringNode* field2a0;        // +0x2a0
};

struct Object {
    char opaque;
};

struct Event {
    char reserved0[0x20];
    long gcFlags;                  // +0x20
    char reserved1[0x3c];
    unsigned long long bytesLoaded; // +0x60
    unsigned long long bytesTotal;  // +0x68
};

struct URLLoader {
    char reserved0[0x28];
    Level1* context;               // +0x28
    char reserved1[0x28];
    unsigned long bytesLoaded;     // +0x58
    unsigned long bytesTotal;      // +0x5c
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(Event* event);
extern "C" void AS3_SPtr_SetPtr(void* slot, Object* value);
extern "C" void GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern "C" void fl_events_EventDispatcher_CreateProgressEventObject(URLLoader* self, Event** outEvent, const ASString& name);
extern "C" bool fl_events_EventDispatcher_DispatchSingleEvent(URLLoader* self, Event* event, bool bubble);
extern "C" bool fl_events_EventDispatcher_HasEventHandler(URLLoader* self, const ASString& name, bool checkHandlers);

// Fires a progress event when the loader has a handler for it.  src: PC_PDB_2019 0x1421c6fc0
extern "C" void fl_net_URLLoader_ExecuteProgressEvent(URLLoader* self, unsigned long bytesLoaded, unsigned long totalBytes)
{
    ASString evtName;
    evtName.node = ((Level3*)((Level2*)((Level1*)self->context)->field80)->field2d0)->field2a0;
    ++evtName.node->refCount;

    if (fl_events_EventDispatcher_HasEventHandler(self, evtName, false))
    {
        self->bytesLoaded = bytesLoaded;
        self->bytesTotal = totalBytes;

        Event* efe;
        fl_events_EventDispatcher_CreateProgressEventObject(self, &efe, evtName);
        AS3_SPtr_SetPtr((char*)efe + 0x50, (Object*)self);
        efe->bytesLoaded = bytesLoaded;
        efe->bytesTotal = totalBytes;
        fl_events_EventDispatcher_DispatchSingleEvent(self, efe, false);

        Event* released = efe;
        if (released)
        {
            if (!((uintptr_t)released & 1))
            {
                if (released->gcFlags & 0x3fffff)
                {
                    --released->gcFlags;
                    AS3_RefCountBaseGC_ReleaseInternal(released);
                }
            }
        }
    }

    ASStringNode* node = evtName.node;
    if (--node->refCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
}
}   // namespace f4m_1421c6fc0

// @f4 0x1421c7160
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::FlushImpl   as3_obj_net_sharedobject.cpp:502
namespace f4m_1421c7170 {
namespace Scaleform {
namespace GFx {
class SharedObjectVisitor;
namespace AS3 {
namespace Instances {
namespace fl_net {
class SharedObject;
}
}
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_net {
class SharedObject {
protected:
    bool FlushImpl(Scaleform::GFx::SharedObjectVisitor * writer);
};
}
}
}
}
}

extern int64_t * Scaleform_Memory_pGlobalHeap;
uint8_t f_4_DataWriter_VisitMembers(int64_t *, uint64_t);

// src: PC_PDB_2019 0x1421c7170
bool Scaleform::GFx::AS3::Instances::fl_net::SharedObject::FlushImpl(Scaleform::GFx::SharedObjectVisitor * writer)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)writer;
    uint64_t v1;
    int64_t v2;
    int64_t v3;
    struct { int64_t f0; uint64_t f1; uint8_t *f2; } m_s28;

    if (a1 == (uint8_t *)0x0) {
        return false;
    }
    v1 = *(uint64_t *)(self + 0x58);
    m_s28.f1 = *(uint64_t *)(*(int64_t *)(self + 0x28) + 0x80);
    m_s28.f0 = 0;
    v3 = 0;
    m_s28.f2 = a1;
    (*(void (**)(uint8_t *))(*(int64_t *)a1 + 8))(a1);
    f_4_DataWriter_VisitMembers(&m_s28.f0,v1);
    (*(void (**)(uint8_t *))(*(int64_t *)a1 + 0x38))(a1);
    if (m_s28.f0 != 0) {
        v2 = *(int64_t *)(m_s28.f0 + 8) + 1;
        do {
            if (*(int64_t *)(v3 + 0x10 + m_s28.f0) != -2) {
                *(uint64_t *)(v3 + 0x10 + m_s28.f0) = 0xfffffffffffffffe;
            }
            v3 = v3 + 0x18;
            v2 = v2 + -1;
        } while (v2 != 0);
        if (m_s28.f0 != 0) {
            (*(void (**)(int64_t *, int64_t))(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,m_s28.f0);
        }
    }
    return true;
}
}   // namespace f4m_1421c7170

// @f4 0x1421c7220
// Scaleform::GFx::AS3::Classes::fl_net::SharedObject::ForEachChild_GC   as3_obj_net_sharedobject.cpp:807
namespace f4m_1421c7230 {
// src: PC_PDB_2019 0x1421c7230

namespace Scaleform
{
    template <class T>
    class SPtr
    {
    public:
        const T* pObject;   // +0x00
    };

    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            class Class
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padClass[0x48];  // +0x08
            };

            // Keys are string objects; a free slot holds this marker instead.
            const void* const kEmptyKey = (const void*)-2;

            // A hash table of string keyed values, chained over one table of
            // nodes.
            template <class T>
            class ASStringHash
            {
            public:
                typedef unsigned long long UPInt;
                typedef long long          SPInt;

                struct Node
                {
                    const void* Key;    // +0x00
                    UPInt       Hash;   // +0x08
                    T           Value;  // +0x10
                };

                struct Table
                {
                    char  m_pad00[0x08];    // +0x00
                    UPInt Size;             // +0x08
                    Node  Nodes[1];         // +0x10
                };

                class ConstIterator
                {
                public:
                    ConstIterator() : pHash(0), Index(0) {}

                    ConstIterator(const ASStringHash* phash, UPInt index)
                        : pHash(phash), Index(index) {}

                    // The slot count is compared as a signed offset: a walk
                    // that has run past the table has a larger index than any
                    // table can hold.
                    bool IsEnd() const
                    {
                        return !pHash || !pHash->pTable ||
                               (SPInt)Index > (SPInt)pHash->pTable->Size;
                    }

                    const Node* operator->() const
                    {
                        return &pHash->pTable->Nodes[Index];
                    }

                    ConstIterator& operator++()
                    {
                        if ((SPInt)Index > (SPInt)pHash->pTable->Size)
                            return *this;

                        ++Index;

                        while (Index <= pHash->pTable->Size &&
                               pHash->pTable->Nodes[Index].Key == kEmptyKey)
                            ++Index;

                        return *this;
                    }

                private:
                    const ASStringHash* pHash;  // +0x00
                    UPInt               Index;  // +0x08
                };

                // The first occupied slot, or an iterator that is at its end
                // when the table has no slots at all.
                ConstIterator Begin() const
                {
                    if (!pTable)
                        return ConstIterator(0, 0);

                    UPInt index = 0;
                    while (index <= pTable->Size && pTable->Nodes[index].Key == kEmptyKey)
                        ++index;

                    return ConstIterator(this, index);
                }

            private:
                Table* pTable;  // +0x00
            };

            namespace Instances
            {
                namespace fl_net
                {
                    class SharedObject;
                }
            }

            namespace Classes
            {
                namespace fl_net
                {
                    class SharedObject : public Class
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        ASStringHash<SPtr<Instances::fl_net::SharedObject> > SharedObjects;  // +0x50
                    };
                }
            }
        }
    }
}

// Hands the shared objects this class keeps to the collector, after the
// references of the class itself.
void Scaleform::GFx::AS3::Classes::fl_net::SharedObject::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*pfnForEach)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    typedef Scaleform::GFx::AS3::ASStringHash<
        Scaleform::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> > HashType;

    Class::ForEachChild_GC(prcc, pfnForEach);

    HashType::ConstIterator it;
    it = SharedObjects.Begin();

    for (; !it.IsEnd(); ++it)
    {
        if (it->Value.pObject)
            pfnForEach(prcc,
                (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&it->Value);
    }
}
}   // namespace f4m_1421c7230

// @f4 0x1421c75a0
// Scaleform::GFx::StateBag::GetSharedObjectManager   gfx_sharedobject.h:102
namespace f4m_1421c75b0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* GFx_StateBag_GetSharedObjectManager(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x23);
    return apArg2;
}
}   // namespace f4m_1421c75b0

// @f4 0x1421c7650
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::IsLoadingBinary   as3_obj_net_urlloader.cpp:120
namespace f4m_1421c7660 {
struct StrNode { const char* pData; };
struct Obj {
    char pad[0x80];
    StrNode* pNode;
};

extern "C" int strcmp(const char*, const char*);

bool fl_net_URLLoader_IsLoadingBinary(Obj* self)
{
    return strcmp(self->pNode->pData, "binary") == 0;
}
}   // namespace f4m_1421c7660

// @f4 0x1421c76d0
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::IsLoadingVariables   as3_obj_net_urlloader.cpp:110
namespace f4m_1421c76e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
};

struct Object2
{
    void* m0; // +0x0
};

int strcmp_f(void*, const char*);

bool fl_net_URLLoader_IsLoadingVariables(Object* apArg1)
{
    return ((strcmp_f(apArg1->m80->m0, "variables")) == 0);
}
}   // namespace f4m_1421c76e0

// @f4 0x1421c7e00
// Scaleform::GFx::AS3::ASSharedObjectLoader::PopObject   as3_obj_net_sharedobject.cpp:201
namespace f4m_1421c7e10 {
namespace Scaleform {

typedef size_t UPInt;

template <class T, int SID>
struct AllocatorGH {
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    void PopBack() { Data.Resize(Data.Size - 1); }
    T& Back() { return Data.Data[Data.Size - 1]; }

    ArrayData<T, AllocatorGH<T, SID>, SizePolicy> Data;
};

namespace GFx {

    class SharedObjectVisitor {
    public:
        virtual ~SharedObjectVisitor();
        virtual void PopObject() = 0;

        int RefCount;
    };

    namespace AS3 {

        class VM;

        enum BuiltinTraitsType {
            Traits_Array = 7
        };

        class Traits {
        public:
            BuiltinTraitsType GetTraitsType() const { return TraitsType; }
            bool IsInstanceTraits() const { return (~(Flags >> 5) & 1) != 0; }

            void* vtable;
            uint64_t unk08[13];
            uint8_t Flags;
            uint8_t unk7x[7];
            BuiltinTraitsType TraitsType;
        };

        namespace Instances {
        namespace fl {
            class Object {
            public:
                const Traits& GetTraits() const { return *pTraits; }

                void* vtable;
                uint64_t unk08[4];
                Traits* pTraits;
            };
        }
        }

        class ASSharedObjectLoader : public SharedObjectVisitor {
        public:
            virtual void PopObject();

            VM* pVM;
            Instances::fl::Object* pData;
            Array<Instances::fl::Object*, 2, ArrayDefaultPolicy> ObjectStack;
            bool bArrayIsTop;
        };

        // src: PC_PDB_2019 0x1421c7e10
        void ASSharedObjectLoader::PopObject()
        {
            ObjectStack.PopBack();
            const Traits& tr = ObjectStack.Back()->GetTraits();
            bArrayIsTop = tr.GetTraitsType() == Traits_Array && tr.IsInstanceTraits();
        }

    }  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
}   // namespace f4m_1421c7e10

// @f4 0x1421c8840
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::SetNameAndLocalPath   as3_obj_net_sharedobject.cpp:468
namespace f4m_1421c8850 {
extern const uint16_t Scaleform_UnicodeSpaceBits[];

namespace Scaleform {

inline int SFiswspace(wchar_t ch)
{
    unsigned page = Scaleform_UnicodeSpaceBits[ch >> 8];
    if (!page)
        return 0;
    if (page == 1)
        return 1;
    unsigned bits = Scaleform_UnicodeSpaceBits[page + ((ch >> 4) & 15)];
    return (bits & (1u << (ch & 15))) != 0;
}

class String {
    uintptr_t heapTypeBits;
public:
    void operator=(const char*);
};

template<class T> class AutoPtr {
    T* object;
    bool ownsObject;
};

namespace GFx {
struct ASStringNode { const char* pData; };
class ASConstString {
public:
    ASStringNode* pNode;
    unsigned long GetFirstCharAt(size_t index, const char** pstr) const;
    unsigned long GetNextChar(const char** pstr) const;
};
class ASString : public ASConstString {};

namespace AS3 {
class VM;
class Traits;
template<class T> class SPtr { T* pObject; };
template<int Stat> class RefCountBaseGC {
protected:
    virtual ~RefCountBaseGC();
    uintptr_t collectorAndFlags;
    RefCountBaseGC* next;
    RefCountBaseGC* prev;
    unsigned refCount;
};
class GASRefCountBase : public RefCountBaseGC<328> {};
class Object : public GASRefCountBase {
    SPtr<Traits> pTraits;
    class UserDataHolder;
    void* DynAttrs; // Hash table storage.
    UserDataHolder* pUserDataHolder;
};
class Instance : public Object {};
namespace Instances {
namespace fl { class Object : public Instance {}; }
namespace fl_events {
class EventDispatcher : public fl::Object {
    VM* vm;
    struct EventDispatcherImpl;
    AutoPtr<EventDispatcherImpl> impl;
};
}
namespace fl_net {

class SharedObject : public fl_events::EventDispatcher {
    SPtr<fl::Object> DataObj;
    String Name;
    String LocalPath;
public:
    bool SetNameAndLocalPath(const ASString& name, const ASString& localPath);
};

// src: PC_PDB_2019 0x1421c8850
bool SharedObject::SetNameAndLocalPath(const ASString& name, const ASString& localPath)
{
    const char* pstr;
    for (unsigned long ch = name.GetFirstCharAt(0, &pstr); ch; ch = name.GetNextChar(&pstr)) {
        switch (ch) {
        case '"': case '#': case '%': case '&': case '\'':
        case ',': case ':': case ';': case '<': case '>':
        case '?': case '\\': case '~':
            return false;
        }
        if (SFiswspace(static_cast<wchar_t>(ch)))
            return false;
    }
    Name = name.pNode->pData;
    LocalPath = localPath.pNode->pData;
    return true;
}

} // namespace fl_net
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c8850

// @f4 0x1421c8a10
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::SetTextString   as3_obj_net_urlloader.cpp:193
namespace f4m_1421c8a20 {
struct RefObject_1421c8a20 {
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint32_t refCount;             
};

struct Level4_1421c8a20 {
    uint8_t unk00[0x208];          
    void* unk208;                  
};

struct Level3_1421c8a20 {
    uint8_t unk00[0x10];           
    Level4_1421c8a20* unk10;       
};

struct Level2_1421c8a20 {
    uint8_t unk00[0x80];           
    Level3_1421c8a20* unk80;       
};

struct Self_1421c8a20 {
    uint8_t unk00[0x28];           
    Level2_1421c8a20* unk28;       
    uint8_t unk30[0x30];           
    void* unk60;                   
};

struct Variant_1421c8a20 {
    int32_t bits;                  
    uint64_t value;                
    uint64_t extra;                

    inline void Release();
};

RefObject_1421c8a20* GFx_ASStringManager_CreateStringNode(void* source, void* tag);
void* AS3_Value_ctor_2(Variant_1421c8a20* variant, RefObject_1421c8a20** objectSlot);
void AS3_Value_Assign(void** target, void* value);
void AS3_Value_ReleaseWeakRef(Variant_1421c8a20* variant);
void AS3_Value_ReleaseInternal(Variant_1421c8a20* variant);
void GFx_ASStringNode_ReleaseNode(RefObject_1421c8a20* object);

inline void Variant_1421c8a20::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

void fl_net_URLLoader_SetTextString(Self_1421c8a20* self, void* tag)
{
    void* chainValue = self->unk28->unk80->unk10->unk208;
    RefObject_1421c8a20* object = GFx_ASStringManager_CreateStringNode(chainValue, tag);

    RefObject_1421c8a20* objectSlot = object;
    ++object->refCount;

    Variant_1421c8a20 variant;
    void* value = AS3_Value_ctor_2(&variant, &objectSlot);
    AS3_Value_Assign(&self->unk60, value);
    variant.Release();

    RefObject_1421c8a20* finalObject = objectSlot;
    if (--finalObject->refCount == 0)
        GFx_ASStringNode_ReleaseNode(finalObject);
}
}   // namespace f4m_1421c8a20

// @f4 0x1421c8c20
// Scaleform::GFx::AS3::Instances::fl_net::Socket::ThrowEOFError   as3_obj_net_socket.cpp:1043
namespace f4m_1421c8c30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

// src: Scaleform SDK (Value::ReleaseInternal)
void AS3_Value_ReleaseInternal(Value* value) throw();

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9, then the payload)
class Value
{
public:
    Value() : flags(0), pWeakProxy(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    bool IsWeakRef() const { return weakRef != 0; }
    bool IsUndefined() const { return kind == 0; }
    bool IsNull() const { return (kind - 12 <= 3 || kind == 10) && pObject == 0; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    void Assign(const Value& other) throw();

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned int flags;     // 00
        struct
        {
            unsigned int kind : 5;
            unsigned int unknown : 4;
            unsigned int weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    void* pObject;          // 10
    void* pExtra;           // 18
};

class VMAppDomain;
namespace Instances { namespace fl_utils { class ByteArray; } }

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced to the members used here)
class VM
{
public:
    bool IsException() const { return HandleException; }
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
    void Throw(const Value& v) { HandleException = true; ExceptionObj.Assign(v); }

private:
    friend class Instances::fl_utils::ByteArray;
    bool Construct(const char* gname, VMAppDomain& domain, Value& result, unsigned int argc, const Value* argv, bool extCall) throw();

public:

    char unk000[0xa8];
    bool HandleException;           // a8
    Value ExceptionObj;             // b0
    char unk0d0[0x1a0 - 0xd0];
    VMAppDomain* CurrentDomain;     // 1a0
};

// src: Scaleform SDK (Traits: the VM it belongs to)
class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk000[0x80];
    VM* pVM;                // 80
};

namespace Instances {

namespace fl {
// src: Scaleform SDK (Instances::fl::Object, reduced to its traits pointer)
class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char unk000[0x28];
    Traits* pTraits;        // 28
};
}

namespace fl_utils {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_utils::ByteArray)
class ByteArray : public fl::Object
{
protected:
    void ThrowEOFError_1421c8c30();
};

// src: PC_PDB_2019 0x1421c8c30
void ByteArray::ThrowEOFError_1421c8c30()
{
    Value v;
    VM& vm = GetVM();

    vm.Construct("flash.errors.EOFError", vm.GetCurrentAppDomain(), v, 0, 0, true);
    if (!vm.IsException() && !v.IsNullOrUndefined())
        GetVM().Throw(v);
}

}}   // Instances::fl_utils

}}}   // Scaleform::GFx::AS3
}   // namespace f4m_1421c8c30

// @f4 0x1421ca000
// Scaleform::GFx::AS3::Instances::fl_net::Socket::endianSet   as3_obj_net_socket.cpp:181
namespace f4m_1421ca010 {
struct RefCounted_1421cb470;

struct SubObject_1421ca010 {
    uint8_t unk00[0x80];                       
    void* worker;                              
};

struct Context_1421ca010 {
    uint8_t unk00[0x28];                       
    SubObject_1421ca010* subObject;            
    uint8_t unk30[0x28];                       
    uint32_t flags;                            
};

struct RefCounted_1421ca010 {
    uint8_t unk00[0x18];                       
    uint32_t refCount;                         
};

struct Local_1421ca010 {
    uint64_t unk00;                            
    RefCounted_1421ca010* refCounted;          
};

void* VM_Error_ctor(Local_1421ca010* local, uint32_t id, void* worker);
void AS3_VM_ThrowArgumentError(void* worker, void* result);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void fl_net_Socket_endianSet(Context_1421ca010* context, void* unused, const char*** nameHolder)
{
    const char* name = **nameHolder;

    if (strcmp(name, "bigEndian") == 0) {
        context->flags &= ~0x18u;
    } else if (strcmp(name, "littleEndian") == 0) {
        context->flags &= ~0x10u;
        context->flags |= 8u;
    } else {
        void* worker = context->subObject->worker;
        Local_1421ca010 local;
        void* result = VM_Error_ctor(&local, 0x5e4, worker);
        AS3_VM_ThrowArgumentError(worker, result);
        RefCounted_1421ca010* ref = local.refCounted;
        if (--ref->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)ref);
    }
}
}   // namespace f4m_1421ca010

// @f4 0x1421cad00
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::requestHeadersSet   as3_obj_net_urlrequest.cpp:215
namespace f4m_1421cad10 {
extern unsigned char DAT_142ec9080[];
unsigned char AS3_VM_IsOfType(__int64, __int64, __int64, __int64);
void AS3_RefCountBaseGC_ReleaseInternal(__int64);
__int64 Impl_SparseArray_At(__int64, __int64);

void fl_net_URLRequest_requestHeadersSet(__int64 obj, __int64 unused, __int64 obj2)
{
    __int64 index;
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 ptr2;
    unsigned int value5;
    if (obj2 != 0) {
        index = 0;
        if ((unsigned __int64)*(__int64*)((char*)obj2 + 0x40) > (unsigned __int64)index) {
            do {
                ptr = *(__int64*)((char*)obj + 0x28);
                value = index;
                value2 = *(__int64*)((char*)*(__int64*)((char*)ptr + 0x80) + 0x1a0);
                value3 = Impl_SparseArray_At(obj2 + 64, value);
                value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80);
                if (AS3_VM_IsOfType(value4, value3, (__int64)DAT_142ec9080, value2) == 0) goto done2;
                index = index + 1;
            } while ((unsigned __int64)index < (unsigned __int64)*(__int64*)((char*)obj2 + 0x40));
        }
    }
    if (obj2 != *(__int64*)((char*)obj + 0x78)) {
        if (obj2 != 0) {
            *(int*)((char*)obj2 + 0x20) = ((unsigned int)*(int*)((char*)obj2 + 0x20) + 1) & -1883242497;
        }
        ptr2 = *(__int64*)((char*)obj + 0x78);
        if (ptr2 != 0) {
            if (((unsigned char)ptr2 & 1) != 0) {
                *(__int64*)((char*)obj + 0x78) = ptr2 + -1;
                goto done;
            }
            value5 = *(int*)((char*)ptr2 + 0x20);
            if ((value5 & 4194303) != 0) {
                *(int*)((char*)ptr2 + 0x20) = value5 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(ptr2);
            }
        }
        done:
        *(__int64*)((char*)obj + 0x78) = obj2;
    }
    done2:
    return;
}
}   // namespace f4m_1421cad10

// @f4 0x142b19aa0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b19ab0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b19ab0
