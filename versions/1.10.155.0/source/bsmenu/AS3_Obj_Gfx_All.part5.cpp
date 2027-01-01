#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <type_traits>

// @f4 0x14240d370
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,unsigned long>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,unsigne   as3_marshalling.h:2342
namespace f4m_14240d380 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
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
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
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

template class UnboxArgV2<const Value, const ASString&, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x14240d380
}   // namespace f4m_14240d380

// @f4 0x14240d450
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform::GFx::AS3::Value c   as3_marshalling.h:2342
namespace f4m_14240d460 {
struct AS3Value_14240d460;
struct ASStringNode_14240d460;
struct ASString_14240d460;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_14240d460* v);
void AS3_Value_ReleaseInternal(AS3Value_14240d460* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_14240d460* outVal, const AS3Value_14240d460* srcVal);
void GFx_ASStringNode_ReleaseNode(ASStringNode_14240d460* node);
struct CheckResult_14240d460 { bool ok; };
CheckResult_14240d460* AS3_Value_Convert2String(const AS3Value_14240d460* self, CheckResult_14240d460* out, ASString_14240d460& res);
extern uint8_t AS3_fl_display_DisplayObjectTI;
}

struct ASStringManager_14240d460 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_14240d460 {
    uint8_t unk00[0x08];
    ASStringManager_14240d460* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_14240d460 {
    ASStringNode_14240d460* pNode;

    ASString_14240d460(ASStringNode_14240d460* n) : pNode(n) {}
    ASString_14240d460(const ASString_14240d460& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_14240d460* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_14240d460 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_14240d460() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_14240d460();
};

AS3Value_14240d460::~AS3Value_14240d460() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VM_14240d460 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_14240d460 {
    void* d1;
    ASString_14240d460 d2;
};

struct UnboxArgV2_14240d460 {
    VM_14240d460* vm;
    AS3Value_14240d460* result;
    void* v1;
    ASString_14240d460 v2;

    UnboxArgV2_14240d460() : v2(static_cast<ASStringNode_14240d460*>(0)) {}
};

// src: PC_PDB_2019 0x14240d460
UnboxArgV2_14240d460* AS3_UnboxArgV2_ctor_2(UnboxArgV2_14240d460* self, VM_14240d460& vm_, AS3Value_14240d460& r_, uint32_t argc, const AS3Value_14240d460* argv, const DefPair_14240d460& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_14240d460 conv;
        AS3_Impl_CoerceInternal(&vm_, &AS3_fl_display_DisplayObjectTI, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_14240d460* nn = reinterpret_cast<ASStringNode_14240d460*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_14240d460 cr;
            AS3_Value_Convert2String(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_14240d460

// @f4 0x14240d9a0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,S   as3_marshalling.h:2342
namespace f4m_14240d9b0 {
struct AS3Value_14240d9b0;
struct ASStringNode_14240d9b0;
struct ASString_14240d9b0;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_14240d9b0* v);
void AS3_Value_ReleaseInternal(AS3Value_14240d9b0* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_14240d9b0* outVal, const AS3Value_14240d9b0* srcVal);
void GFx_ASStringNode_ReleaseNode(ASStringNode_14240d9b0* node);
struct CheckResult_14240d9b0 { bool ok; };
CheckResult_14240d9b0* AS3_Value_Convert2String(const AS3Value_14240d9b0* self, CheckResult_14240d9b0* out, ASString_14240d9b0& res);
extern uint8_t AS3_fl_display_SpriteTI;
}

struct ASStringManager_14240d9b0 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_14240d9b0 {
    uint8_t unk00[0x08];
    ASStringManager_14240d9b0* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_14240d9b0 {
    ASStringNode_14240d9b0* pNode;

    ASString_14240d9b0(ASStringNode_14240d9b0* n) : pNode(n) {}
    ASString_14240d9b0(const ASString_14240d9b0& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_14240d9b0* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_14240d9b0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_14240d9b0() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_14240d9b0();
};

AS3Value_14240d9b0::~AS3Value_14240d9b0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VM_14240d9b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_14240d9b0 {
    void* d1;
    ASString_14240d9b0 d2;
};

struct UnboxArgV2_14240d9b0 {
    VM_14240d9b0* vm;
    AS3Value_14240d9b0* result;
    void* v1;
    ASString_14240d9b0 v2;

    UnboxArgV2_14240d9b0() : v2(static_cast<ASStringNode_14240d9b0*>(0)) {}
};

// src: PC_PDB_2019 0x14240d9b0
UnboxArgV2_14240d9b0* AS3_UnboxArgV2_ctor_3(UnboxArgV2_14240d9b0* self, VM_14240d9b0& vm_, AS3Value_14240d9b0& r_, uint32_t argc, const AS3Value_14240d9b0* argv, const DefPair_14240d9b0& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_14240d9b0 conv;
        AS3_Impl_CoerceInternal(&vm_, &AS3_fl_display_SpriteTI, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_14240d9b0* nn = reinterpret_cast<ASStringNode_14240d9b0*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_14240d9b0 cr;
            AS3_Value_Convert2String(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_14240d9b0

// @f4 0x14240dc50
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,S   as3_marshalling.h:2342
namespace f4m_14240dc60 {
struct AS3Value_14240dc60;
struct ASStringNode_14240dc60;
struct ASString_14240dc60;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_14240dc60* v);
void AS3_Value_ReleaseInternal(AS3Value_14240dc60* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_14240dc60* outVal, const AS3Value_14240dc60* srcVal);
void GFx_ASStringNode_ReleaseNode(ASStringNode_14240dc60* node);
struct CheckResult_14240dc60 { bool ok; };
CheckResult_14240dc60* AS3_Value_Convert2String(const AS3Value_14240dc60* self, CheckResult_14240dc60* out, ASString_14240dc60& res);
extern uint8_t AS3_fl_text_TextFieldTI;
}

struct ASStringManager_14240dc60 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_14240dc60 {
    uint8_t unk00[0x08];
    ASStringManager_14240dc60* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_14240dc60 {
    ASStringNode_14240dc60* pNode;

    ASString_14240dc60(ASStringNode_14240dc60* n) : pNode(n) {}
    ASString_14240dc60(const ASString_14240dc60& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_14240dc60* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_14240dc60 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_14240dc60() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_14240dc60();
};

AS3Value_14240dc60::~AS3Value_14240dc60() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VM_14240dc60 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_14240dc60 {
    void* d1;
    ASString_14240dc60 d2;
};

struct UnboxArgV2_14240dc60 {
    VM_14240dc60* vm;
    AS3Value_14240dc60* result;
    void* v1;
    ASString_14240dc60 v2;

    UnboxArgV2_14240dc60() : v2(static_cast<ASStringNode_14240dc60*>(0)) {}
};

// src: PC_PDB_2019 0x14240dc60
UnboxArgV2_14240dc60* AS3_UnboxArgV2_ctor(UnboxArgV2_14240dc60* self, VM_14240dc60& vm_, AS3Value_14240dc60& r_, uint32_t argc, const AS3Value_14240dc60* argv, const DefPair_14240dc60& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_14240dc60 conv;
        AS3_Impl_CoerceInternal(&vm_, &AS3_fl_text_TextFieldTI, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_14240dc60* nn = reinterpret_cast<ASStringNode_14240dc60*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_14240dc60 cr;
            AS3_Value_Convert2String(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_14240dc60

// @f4 0x14240ec40
// Scaleform::GFx::AS3::Classes::fl_gfx::GamePad::GamePad   as3_obj_gfx_gamepad.cpp:35
namespace f4m_14240ec50 {
struct ScriptValue;
void AS3_Value_ReleaseWeakRef(ScriptValue*);
void AS3_Value_ReleaseInternal(ScriptValue*);
union ValuePayload {
    unsigned integer;
    double number;
    void* closure[2];
    ValuePayload() {}
    explicit ValuePayload(unsigned value) : integer(value) {}
};
struct ScriptValue {
    unsigned flags;
    void* weakReference;
    ValuePayload data;
    void Initialize() { flags = 0; weakReference = 0; }
    void SetUnsigned(unsigned value) {
        unsigned state = flags;
        if (static_cast<int>(state & 31) > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) AS3_Value_ReleaseWeakRef(this);
            else AS3_Value_ReleaseInternal(this);
        }
        flags = (flags & ~31u) | 3;
        data = ValuePayload(value);
    }
};
struct KeyConstants {
    void** dispatch;
    ScriptValue& Key(unsigned index) {
        return *reinterpret_cast<ScriptValue*>(reinterpret_cast<char*>(this) + 0x50 + index * sizeof(ScriptValue));
    }
};
extern void* DAT_142f17d50[];
void AS3_Class_ctor(KeyConstants*, void*);
KeyConstants* fl_gfx_GamePad_ctor(KeyConstants* object, void* traits)
{
    AS3_Class_ctor(object, traits);
    object->dispatch = DAT_142f17d50;
    object->Key(0).Initialize();
    object->Key(1).Initialize();
    object->Key(2).Initialize();
    object->Key(3).Initialize();
    object->Key(4).Initialize();
    object->Key(5).Initialize();
    object->Key(6).Initialize();
    object->Key(7).Initialize();
    object->Key(8).Initialize();
    object->Key(9).Initialize();
    object->Key(10).Initialize();
    object->Key(11).Initialize();
    object->Key(12).Initialize();
    object->Key(13).Initialize();
    object->Key(14).Initialize();
    object->Key(15).Initialize();
    object->Key(16).Initialize();
    object->Key(17).Initialize();
    object->Key(18).Initialize();
    object->Key(19).Initialize();
    object->Key(20).Initialize();
    object->Key(21).Initialize();
    object->Key(22).Initialize();
    object->Key(23).Initialize();
    object->Key(24).Initialize();
    object->Key(25).Initialize();
    object->Key(26).Initialize();
    object->Key(27).Initialize();
    object->Key(28).Initialize();
    object->Key(0).SetUnsigned(0);
    object->Key(1).SetUnsigned(0xff00);
    object->Key(3).SetUnsigned(0xff02);
    object->Key(4).SetUnsigned(0xff03);
    object->Key(5).SetUnsigned(0xff04);
    object->Key(6).SetUnsigned(0xff05);
    object->Key(7).SetUnsigned(0xff06);
    object->Key(8).SetUnsigned(0xff07);
    object->Key(9).SetUnsigned(0xff08);
    object->Key(10).SetUnsigned(0xff09);
    object->Key(11).SetUnsigned(0xff0a);
    object->Key(12).SetUnsigned(0xff0b);
    object->Key(13).SetUnsigned(0xff0c);
    object->Key(14).SetUnsigned(0xff0d);
    object->Key(15).SetUnsigned(0xff0e);
    object->Key(16).SetUnsigned(0xff0f);
    object->Key(17).SetUnsigned(0xff10);
    object->Key(18).SetUnsigned(0xff11);
    object->Key(19).SetUnsigned(0xff12);
    object->Key(20).SetUnsigned(0xff13);
    object->Key(21).SetUnsigned(0xff14);
    object->Key(22).SetUnsigned(0xff15);
    object->Key(23).SetUnsigned(0xff16);
    object->Key(24).SetUnsigned(0xff17);
    object->Key(25).SetUnsigned(0xff18);
    object->Key(26).SetUnsigned(0xff19);
    object->Key(27).SetUnsigned(0xff1a);
    object->Key(28).SetUnsigned(0xff1b);
    return object;
}
}   // namespace f4m_14240ec50

// @f4 0x142410160
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,double>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_d
namespace f4m_142410170 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
extern void AS3_RefCountBaseGC_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void AS3_UnboxArgV1_dtor(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(held);
        }
    }
}
}   // namespace f4m_142410170

// @f4 0x142410200
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,bool>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_dis
namespace f4m_142410210 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
extern void AS3_RefCountBaseGC_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void AS3_UnboxArgV1_dtor_2(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(held);
        }
    }
}
}   // namespace f4m_142410210

// @f4 0x1424102a0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,Scaleform::GFx::ASString const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scalef
namespace f4m_1424102b0 {
struct RefCounted {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

struct SharedCounter {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t count;
};

struct VtableObject {
    uint8_t leadingBytes[0xa8];
    uint8_t flag_a8;
};

struct TargetObject {
    VtableObject* vtableObject;
    uint64_t field_08;
    RefCounted* refObject;
    SharedCounter* counter;
};

void GFx_ASStringNode_ReleaseNode(SharedCounter* counter);
void AS3_Value_AssignUnsafe_2(uint64_t arg1, RefCounted* refObject);
void AS3_RefCountBaseGC_ReleaseInternal(RefCounted* refObject);

void AS3_UnboxArgV1_dtor_3(TargetObject* target) {
    SharedCounter* counter = target->counter;
    counter->count -= 1;
    if (counter->count == 0) {
        GFx_ASStringNode_ReleaseNode(counter);
    }

    VtableObject* vtableObject = target->vtableObject;
    if (vtableObject->flag_a8 == 0) {
        uint64_t arg1 = target->field_08;
        RefCounted* refObject = target->refObject;
        if (refObject) {
            refObject->refCountAndFlags = (refObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(arg1, refObject);
        if (refObject) {
            if (!(reinterpret_cast<uintptr_t>(refObject) & 1)) {
                uint32_t count = refObject->refCountAndFlags;
                if (count & 0x3fffff) {
                    refObject->refCountAndFlags = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(refObject);
                }
            }
        }
    }

    RefCounted* refObject = target->refObject;
    if (refObject) {
        if (reinterpret_cast<uintptr_t>(refObject) & 1) {
            target->refObject = reinterpret_cast<RefCounted*>(reinterpret_cast<uintptr_t>(refObject) - 1);
        } else {
            uint32_t count = refObject->refCountAndFlags;
            if (count & 0x3fffff) {
                refObject->refCountAndFlags = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(refObject);
            }
        }
    }
}
}   // namespace f4m_1424102b0

// @f4 0x142410350
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,unsigned long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Inst
namespace f4m_142410360 {
struct Resource_142410360
{
    uint8_t  unk00[0x20];
    uint32_t refCount; // 0x20, low 22 bits count references
};

void AS3_RefCountBaseGC_ReleaseInternal(Resource_142410360* resource) throw(); // notifies a released reference

// A counted reference held for the duration of a call.
struct ResourceRef_142410360
{
    ResourceRef_142410360(Resource_142410360* resource) : resource(resource)
    {
        if (resource)
        {
            resource->refCount = (resource->refCount + 1) & 0x8FBFFFFF;
        }
    }
    ~ResourceRef_142410360()
    {
        if (resource && !(reinterpret_cast<uintptr_t>(resource) & 1))
        {
            uint32_t count = resource->refCount;
            if (count & 0x3FFFFF)
            {
                resource->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(resource);
            }
        }
    }

    Resource_142410360* resource;
};

struct Target_142410360;

void AS3_Value_AssignUnsafe_2(Target_142410360* target, Resource_142410360* resource) throw(); // hands the resource over

struct Settings_142410360
{
    uint8_t unk00[0xA8];
    bool    disabled; // 0xA8
};

struct Binding_142410360
{
    void AS3_UnboxArgV1_dtor_4();

    Settings_142410360* settings; // 0x00
    Target_142410360*   target;   // 0x08
    // 0x10: a resource pointer, or a tagged value when the low bit is set
    Resource_142410360* resource;
};

// Hands the resource to the target unless disabled, then lets go of it.
void Binding_142410360::AS3_UnboxArgV1_dtor_4()
{
    if (!settings->disabled)
    {
        Target_142410360* t = target;
        ResourceRef_142410360 held(resource);
        AS3_Value_AssignUnsafe_2(t, held.resource);
    }
    Resource_142410360* r = resource;
    if (r)
    {
        if (reinterpret_cast<uintptr_t>(r) & 1)
        {
            resource = reinterpret_cast<Resource_142410360*>(reinterpret_cast<uintptr_t>(r) - 1);
        }
        else
        {
            uint32_t count = r->refCount;
            if (count & 0x3FFFFF)
            {
                r->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(r);
            }
        }
    }
}
}   // namespace f4m_142410360

// @f4 0x1424103f0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite>,unsigned long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_d
namespace f4m_142410400 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
extern void AS3_RefCountBaseGC_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void AS3_UnboxArgV1_dtor_5(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(held);
        }
    }
}
}   // namespace f4m_142410400

// @f4 0x142410a60
// Scaleform::GFx::AS3::Classes::fl_gfx::GamePad::~GamePad
namespace f4m_142410a70 {
struct ScriptValue {
    uint32_t flags;
    void* weakReference;
    uint64_t payload;
    uint64_t extra;
};

struct ScriptObject;
extern void AS3_Class_dtor(ScriptObject*);
extern void AS3_Value_ReleaseWeakRef(ScriptValue*);
extern void AS3_Value_ReleaseInternal(ScriptValue*);

inline void ReleaseValue(ScriptValue& value)
{
    const uint32_t flags = value.flags;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if ((static_cast<uint8_t>(flags >> 9) & 1) ? true : false)
            AS3_Value_ReleaseWeakRef(&value);
        else
            AS3_Value_ReleaseInternal(&value);
    }
}

static inline ScriptValue& Property(ScriptObject* object, size_t index)
{
    return *reinterpret_cast<ScriptValue*>(reinterpret_cast<char*>(object) + 0x50 + index * sizeof(ScriptValue));
}
void fl_gfx_GamePad_dtor_2(ScriptObject* object)
{

    ReleaseValue(Property(object, 28));
    ReleaseValue(Property(object, 27));
    ReleaseValue(Property(object, 26));
    ReleaseValue(Property(object, 25));
    ReleaseValue(Property(object, 24));
    ReleaseValue(Property(object, 23));
    ReleaseValue(Property(object, 22));
    ReleaseValue(Property(object, 21));
    ReleaseValue(Property(object, 20));
    ReleaseValue(Property(object, 19));
    ReleaseValue(Property(object, 18));
    ReleaseValue(Property(object, 17));
    ReleaseValue(Property(object, 16));
    ReleaseValue(Property(object, 15));
    ReleaseValue(Property(object, 14));
    ReleaseValue(Property(object, 13));
    ReleaseValue(Property(object, 12));
    ReleaseValue(Property(object, 11));
    ReleaseValue(Property(object, 10));
    ReleaseValue(Property(object, 9));
    ReleaseValue(Property(object, 8));
    ReleaseValue(Property(object, 7));
    ReleaseValue(Property(object, 6));
    ReleaseValue(Property(object, 5));
    ReleaseValue(Property(object, 4));
    ReleaseValue(Property(object, 3));
    ReleaseValue(Property(object, 2));
    ReleaseValue(Property(object, 1));
    ReleaseValue(Property(object, 0));
    AS3_Class_dtor(object);
}
}   // namespace f4m_142410a70

// @f4 0x142411930
// Scaleform::GFx::AS3::Classes::fl_gfx::GamePad::`scalar deleting destructor'
namespace f4m_142411940 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void fl_gfx_GamePad_dtor_2(void* apThis);

void* fl_gfx_GamePad_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	fl_gfx_GamePad_dtor_2(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411940

// @f4 0x142412460
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::AS3Constructor   as3_obj_gfx_gamepadanalogevent.cpp:175
namespace f4m_142412470 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct GamePadAnalogEvent;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x1f];
    unsigned char mc0; // +0xc0
};

struct GamePadAnalogEvent
{
    void AS3Constructor(int argc, Object* argv);
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    double m68; // +0x68
    double m70; // +0x70
};

void* AS3_Value_Convert2Number(void*, void*, void*);
void* AS3_Value_Convert2UInt32(void*, void*, void*);
void* fl_events_Event_AS3Constructor(void*, int, void*);

// src: PC_PDB_2019 0x142412470
void GamePadAnalogEvent::AS3Constructor(int argc, Object* argv)
{
    int tmp;
    int tmp2;
    fl_events_Event_AS3Constructor(this, argc, argv);
    if ((unsigned int)argc >= 4)
    {
        AS3_Value_Convert2UInt32(&argv->m60, &tmp2, &tmp);
        this->m60 = tmp;
    }
    if ((unsigned int)argc >= 5)
    {
        AS3_Value_Convert2UInt32(&argv->m80, &tmp2, &tmp);
        this->m64 = tmp;
    }
    if ((unsigned int)argc >= 6)
    {
        AS3_Value_Convert2Number(&argv->ma0, &tmp2, &tmp);
        this->m68 = (*(double*)&tmp);
    }
    if ((unsigned int)argc >= 7)
    {
        AS3_Value_Convert2Number(&argv->mc0, &tmp2, &tmp);
        this->m70 = (*(double*)&tmp);
    }
}
}   // namespace f4m_142412470

// @f4 0x1424125c0
// Scaleform::GFx::AS3::Instances::fl_gfx::FocusEventEx::Clone   as3_obj_gfx_focuseventex.cpp:52
namespace f4m_1424125d0 {
void AS3_RefCountBaseGC_ReleaseInternal(void);
void fl_events_Event_Clone(uint64_t, uint64_t);

int64_t * fl_gfx_FocusEventEx_Clone(int64_t arg1,int64_t *arg2)
{
  uint64_t *value1;
  uint64_t *value2;
  int64_t value3;
  uint64_t value4;
  
  fl_events_Event_Clone((uint64_t)(arg1), (uint64_t)(arg2));
  value3 = *arg2;
  value1 = (uint64_t *)(arg1 + 0x68);
  value2 = (uint64_t *)(value3 + 0x68);
  if (value1 != value2) {
    value4 = *value1;
    if (value4 != 0) {
      *(uint32_t *)(value4 + 0x20) = *(int *)(value4 + 0x20) + 1U & 0x8fbfffff;
    }
    value4 = *value2;
    if (value4 != 0) {
      if (value4 & 1) {
        *value2 = value4 - 1;
      }
      else {
        if ((*(uint32_t *)(value4 + 0x20) & 0x3fffff) != 0) {
          *(uint32_t *)(value4 + 0x20) = *(uint32_t *)(value4 + 0x20) - 1;
          AS3_RefCountBaseGC_ReleaseInternal();
        }
      }
    }
    *value2 = *value1;
  }
  *(uint8_t *)(value3 + 0x60) = *(uint8_t *)(arg1 + 0x60);
  *(uint32_t *)(value3 + 100) = *(uint32_t *)(arg1 + 100);
  *(uint32_t *)(value3 + 0x70) = *(uint32_t *)(arg1 + 0x70);
  return arg2;
}
}   // namespace f4m_1424125d0

// @f4 0x142412670
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::Clone   as3_obj_gfx_gamepadanalogevent.cpp:212
namespace f4m_142412680 {
uint64_t fl_events_Event_Clone();

uint64_t fl_gfx_GamePadAnalogEvent_Clone(uint64_t arg1, uint64_t arg2)
{
    fl_events_Event_Clone();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x64);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint32_t*>(value3 + 0x64) = value2;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    *reinterpret_cast<uint64_t*>(value3 + 0x68) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    *reinterpret_cast<uint64_t*>(value3 + 0x70) = value7;
    return arg2;
}
}   // namespace f4m_142412680

// @f4 0x1424126b0
// Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx::Clone   as3_obj_gfx_keyboardeventex.cpp:52
namespace f4m_1424126c0 {
uint64_t fl_events_Event_Clone();

uint64_t fl_gfx_KeyboardEventEx_Clone(uint64_t arg1, uint64_t arg2)
{
    fl_events_Event_Clone();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x60);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint32_t*>(value3 + 0x60) = value2;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x64);
    *reinterpret_cast<uint32_t*>(value3 + 0x64) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x68);
    *reinterpret_cast<uint32_t*>(value3 + 0x68) = value7;
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(arg1 + 0x6c);
    *reinterpret_cast<uint8_t*>(value3 + 0x6c) = static_cast<uint8_t>(static_cast<uint32_t>(value9));
    const uint8_t value11 = *reinterpret_cast<const uint8_t*>(arg1 + 0x70);
    *reinterpret_cast<uint8_t*>(value3 + 0x70) = static_cast<uint8_t>(static_cast<uint32_t>(value11));
    const uint8_t value13 = *reinterpret_cast<const uint8_t*>(arg1 + 0x71);
    *reinterpret_cast<uint8_t*>(value3 + 0x71) = static_cast<uint8_t>(static_cast<uint32_t>(value13));
    const uint8_t value15 = *reinterpret_cast<const uint8_t*>(arg1 + 0x72);
    *reinterpret_cast<uint8_t*>(value3 + 0x72) = static_cast<uint8_t>(static_cast<uint32_t>(value15));
    const uint8_t value17 = *reinterpret_cast<const uint8_t*>(arg1 + 0x73);
    *reinterpret_cast<uint8_t*>(value3 + 0x73) = static_cast<uint8_t>(static_cast<uint32_t>(value17));
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg1 + 0x74);
    *reinterpret_cast<uint32_t*>(value3 + 0x74) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg1 + 0x78);
    *reinterpret_cast<uint32_t*>(value3 + 0x78) = value21;
    return arg2;
}
}   // namespace f4m_1424126c0

// @f4 0x142412730
// Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx::Clone   as3_obj_gfx_mouseeventex.cpp:54
namespace f4m_142412740 {
struct RefObject_142412740
{
    char pad00[0x20];
    uint32_t refBits;       // 0x20: low 22 bits count
};

void AS3_RefCountBaseGC_ReleaseInternal(RefObject_142412740* object);

struct Node_142412740;
void fl_events_Event_Clone(Node_142412740* self, Node_142412740** out);

struct Node_142412740
{
    char pad00[0x60];
    uint32_t field60;                   // 0x60
    char pad64[4];
    RefObject_142412740* ref;           // 0x68
    uint64_t field70;                   // 0x70
    uint64_t field78;                   // 0x78
    uint32_t field80;                   // 0x80
    uint8_t byte84;                     // 0x84
    uint8_t byte85;                     // 0x85
    uint8_t byte86;                     // 0x86
    char pad87;
    uint32_t field88;                   // 0x88

    Node_142412740** fl_gfx_MouseEventEx_Clone(Node_142412740** out);
};

Node_142412740** Node_142412740::fl_gfx_MouseEventEx_Clone(Node_142412740** out)
{
    fl_events_Event_Clone(this, out);
    Node_142412740* dst = *out;
    dst->byte84 = byte84;
    dst->byte85 = byte85;
    dst->byte86 = byte86;
    dst->field60 = field60;
    RefObject_142412740** srcRef = &ref;
    RefObject_142412740** dstRef = &dst->ref;
    if (srcRef != dstRef)
    {
        RefObject_142412740* n = *srcRef;
        if (n)
        {
            n->refBits++;
            n->refBits &= 0x8fbfffff;
        }
        RefObject_142412740* old = *dstRef;
        if (old)
        {
            if ((uintptr_t)old & 1)
                *dstRef = (RefObject_142412740*)((uintptr_t)old - 1);
            else
            {
                uint32_t bits = old->refBits;
                if (bits & 0x3fffff)
                {
                    old->refBits = bits - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(old);
                }
            }
        }
        *dstRef = *srcRef;
    }
    dst->field70 = field70;
    dst->field78 = field78;
    dst->field80 = field80;
    dst->field88 = field88;
    return out;
}
}   // namespace f4m_142412740

// @f4 0x142412820
// Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx::Clone   as3_obj_gfx_texteventex.cpp:53
namespace f4m_142412830 {
struct Shared_142412830 {
    char pad[0x18];
    int refs;
};

struct Dst_142412830 {
    char pad[0x60];
    Shared_142412830* shared;
    uint32_t a;
    uint32_t b;
};

struct Src_142412830 {
    char pad[0x60];
    Shared_142412830* shared;
    uint32_t a;
    uint32_t b;
};

void GFx_ASStringNode_ReleaseNode(Shared_142412830* s);
void fl_events_Event_Clone(Src_142412830* src, Dst_142412830** dst);

Dst_142412830** fl_gfx_TextEventEx_Clone(Src_142412830* src, Dst_142412830** out)
{
    fl_events_Event_Clone(src, out);
    Dst_142412830* dst = *out;
    Shared_142412830* s = src->shared;
    ++s->refs;
    Shared_142412830* old = dst->shared;
    if (--old->refs == 0)
        GFx_ASStringNode_ReleaseNode(old);
    dst->shared = s;
    dst->a = src->a;
    dst->b = src->b;
    return out;
}
}   // namespace f4m_142412830

// @f4 0x142413720
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx::SendLangBarMessage   as3_obj_gfx_imeex.cpp:185
namespace f4m_142413730 {
namespace Scaleform {
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Scaleform_RefCountImpl_Release();       // RefCountVImpl::Release
    int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr(C* p) : pObject(p) {}
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    operator C*() const { return pObject; }
    C* pObject;
};
}

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class ASString;

class Item : public RefCountVImpl {
public:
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void SendMessage(void* target, const void* command, const void* message);   // slot 20
};

class Provider {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual Item* GetItem(unsigned int id);   // slot 3
};

struct Holder {
    char pad00[0x10];
    Provider provider;        // 0x10
};

struct Registry {
    char pad00[0x10];
    Holder* pHolder;          // 0x10
};

struct Owner {
    char pad00[0x2d0];
    Registry* pRegistry;      // 0x2d0
};

struct VM {
    char pad00[0x80];
    Owner* pOwner;            // 0x80
};

class Class {
public:
    char pad00[0x28];
    VM* pVM;                  // 0x28
};

namespace Instances { namespace fl_display {
class Sprite {
public:
    char pad00[0x60];
    void* pTarget;            // 0x60
};
}}

namespace Classes { namespace fl_gfx {

class IMEEx : public Class {
public:
    void SendLangBarMessage(const Value& result, Instances::fl_display::Sprite* mc, const ASString& command, const ASString& message);
};

// src: PC_PDB_2019 0x142413730
void IMEEx::SendLangBarMessage(const Value& result, Instances::fl_display::Sprite* mc, const ASString& command, const ASString& message)
{
    Holder* holder = pVM->pOwner->pRegistry->pHolder;
    if (!holder)
        return;
    Item* item = Ptr<Item>(holder->provider.GetItem(0x1b));
    if (item)
        item->SendMessage(mc->pTarget, &command, &message);
}

}}
}}}
}   // namespace f4m_142413730

// @f4 0x1424139c0
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::actionVerboseGet   as3_obj_gfx_systemex.cpp:57
namespace f4m_1424139d0 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Flag_VerboseAction = 0x04 };
    bool IsVerboseAction() const { return (flags & Flag_VerboseAction) != 0; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class SystemEx
{
public:
    void actionVerboseGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "actionVerbose" (property getter of the ActionScript class SystemEx)
void SystemEx::actionVerboseGet(bool& result)
{
    result = traits->GetVM().GetMovieRoot().GetMovieImpl()->IsVerboseAction();
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_1424139d0

// @f4 0x1424139f0
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::actionVerboseSet   as3_obj_gfx_systemex.cpp:46
namespace f4m_142413a00 {
struct E
{
    uint8_t unknown000[0xc];
    uint8_t unknown00c;
};

struct D
{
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
    virtual void unknown220(uint8_t value);
};

struct C
{
    uint8_t unknown000[0x10];
    D* unknown010;
};

struct B
{
    uint8_t unknown000[0x20];
    E* unknown020;
    uint8_t unknown028[0x2a8];
    C* unknown2d0;
};

struct A
{
    uint8_t unknown000[0x80];
    B* unknown080;
};

struct Object
{
    uint8_t unknown000[0x28];
    A* unknown028;
};

void fl_gfx_SystemEx_actionVerboseSet(Object* object, uint32_t index, uint8_t value)
{
    object->unknown028->unknown080->unknown2d0->unknown010->unknown220(value);
    object->unknown028->unknown080->unknown020->unknown00c = value;
}
}   // namespace f4m_142413a00

// @f4 0x142413a50
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::alwaysEnableArrowKeysGet   as3_obj_gfx_focusmanager.cpp:52
namespace f4m_142413a60 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Shift_AlwaysEnableArrowKeys = 24, Mask_AlwaysEnableArrowKeys = 3 };   // two bits: 0 not set, 1 on, 3 stands for -1
    int GetAlwaysEnableArrowKeys() const
    {
        unsigned state = (flags >> Shift_AlwaysEnableArrowKeys) & Mask_AlwaysEnableArrowKeys;
        return state == 3 ? -1 : static_cast<int>(state);
    }
    void SetAlwaysEnableArrowKeys(int state)
    {
        flags = (flags & ~(static_cast<unsigned>(Mask_AlwaysEnableArrowKeys) << Shift_AlwaysEnableArrowKeys)) | ((state & Mask_AlwaysEnableArrowKeys) << Shift_AlwaysEnableArrowKeys);
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void alwaysEnableArrowKeysGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "alwaysEnableArrowKeys" (property getter of the ActionScript class FocusManager)
void FocusManager::alwaysEnableArrowKeysGet(bool& result)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        const MovieImpl* movie = vm.GetMovieRoot().GetMovieImpl();
        if (movie->GetAlwaysEnableArrowKeys() != 0)
            result = movie->GetAlwaysEnableArrowKeys() == 1;
        else
            result = false;
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413a60

// @f4 0x142413af0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::appendHtml   as3_obj_gfx_textfieldex.cpp:55
namespace f4m_142413b00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x3c0];
    unsigned char m3c0;
};

struct Object5
{
    uint8_t pad0[0x60];
    Object9* m60;
};

struct Object6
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
    virtual void* vf12(void*);
    virtual void vf13();
    virtual void vf14();
    virtual void* vf15(void*);
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    void* m0;
};

struct Object9
{
    uint8_t pad0[0xe0];
    void* me0;
    uint8_t pade8[0x14];
    int mfc;
};

struct StackObj30
{
    void* m0;
    Object3* m8;
    void* m10;
    void* m18;
};

extern "C" Object6* Scaleform_Memory_pGlobalHeap;
extern "C" void* VM_Error_ctor(void*, int, void*);
extern "C" void* AS3_VM_ThrowArgumentError(void*, void*);
extern "C" void GFx_ASStringNode_ReleaseNode(void*);
extern "C" void Text_DocView_AppendHtml(void*, void*, __int64, int, void*);
extern "C" void Scaleform_ConstructorMov_DestructArray(void*, unsigned __int64);
extern "C" unsigned char GFx_TextField_HasStyleSheet(void*);
extern "C" void GFx_TextField_ProcessImageTags(void*, void*);
extern "C" void GFx_TextField_SetDirtyFlag(void*);

void fl_gfx_TextFieldEx_appendHtml(Object* apArg1, void* apArg2, Object5* apArg3, Object7* apArg4)
{
    StackObj30 tmp;
    if (apArg3 == 0)
    {
        void* value = apArg1->m28->m80;
        void* result = VM_Error_ctor(&tmp, 0x5e3, apArg1->m28->m80);
        AS3_VM_ThrowArgumentError(value, result);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    if (apArg1->m28->m80->m3c0 != 0)
    {
        Object9* value5 = apArg3->m60;
        unsigned char result4 = GFx_TextField_HasStyleSheet(value5);
        if (result4 == 0)
        {
            void* result5 = Scaleform_Memory_pGlobalHeap->vf15(value5);
            Object8* value8 = apArg4->m0;
            void* zero = 0;
            tmp.m0 = zero;
            tmp.m18 = result5;
            tmp.m8 = (Object3 *)(zero);
            tmp.m10 = zero;
            Text_DocView_AppendHtml(value5->me0, value8->m0, -1, 0, &tmp);
            value5->mfc |= 0x10000;
            if (tmp.m8 > 0)
            {
                GFx_TextField_ProcessImageTags(value5, &tmp);
            }
            GFx_TextField_SetDirtyFlag(value5);
            Scaleform_ConstructorMov_DestructArray(tmp.m0, (unsigned __int64)(tmp.m8));
            Scaleform_Memory_pGlobalHeap->vf12(tmp.m0);
        }
    }
}
}   // namespace f4m_142413b00

// @f4 0x142413d00
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::describeType   as3_obj_gfx_systemex.cpp:110
namespace f4m_142413d10 {
// A reference-counted object whose count sits at +0x18.  src: reasoned name
struct RefObject {
    char pad00[0x18];
    uint32_t refCount;  // +0x18
};

// The table the object is looked up in.  src: reasoned name
struct ObjectTable {
    char pad00[0x80];
    void* head;         // +0x80
};

// The owner of the table.  src: reasoned name
struct ObjectOwner {
    char pad00[0x28];
    ObjectTable* table;  // +0x28
};

RefObject** AS3_VM_describeTypeEx(void* table, RefObject** out);
void GFx_ASStringNode_ReleaseNode(RefObject* object);

// Drops one reference and frees the object on the last one.  src: reasoned name
static inline void Release(RefObject* object)
{
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode(object);
}

// Points the destination at the first object of the owner's table.  src: reasoned name
void fl_gfx_SystemEx_describeType(ObjectOwner* self, RefObject** dest)
{
    RefObject* temp;
    void* head = self->table->head;
    RefObject** slot = AS3_VM_describeTypeEx(head, &temp);
    RefObject* value = *slot;
    ++value->refCount;

    Release(*dest);
    *dest = value;
    Release(temp);
}
}   // namespace f4m_142413d10

// @f4 0x142413d80
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::disableFocusKeysGet   as3_obj_gfx_focusmanager.cpp:77
namespace f4m_142413d90 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Shift_DisableFocusKeys = 30, Mask_DisableFocusKeys = 3 };   // two bits: 0 not set, 1 on, 3 stands for -1
    int GetDisableFocusKeys() const
    {
        unsigned state = (flags >> Shift_DisableFocusKeys) & Mask_DisableFocusKeys;
        return state == 3 ? -1 : static_cast<int>(state);
    }
    void SetDisableFocusKeys(int state)
    {
        flags = (flags & ~(static_cast<unsigned>(Mask_DisableFocusKeys) << Shift_DisableFocusKeys)) | ((state & Mask_DisableFocusKeys) << Shift_DisableFocusKeys);
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void disableFocusKeysGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "disableFocusKeys" (property getter of the ActionScript class FocusManager)
void FocusManager::disableFocusKeysGet(bool& result)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        const MovieImpl* movie = vm.GetMovieRoot().GetMovieImpl();
        if (movie->GetDisableFocusKeys() != 0)
            result = movie->GetDisableFocusKeys() == 1;
        else
            result = false;
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413d90

// @f4 0x142413de0
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::disableFocusKeysSet   as3_obj_gfx_focusmanager.cpp:66
namespace f4m_142413df0 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Shift_DisableFocusKeys = 30, Mask_DisableFocusKeys = 3 };   // two bits: 0 not set, 1 on, 3 stands for -1
    int GetDisableFocusKeys() const
    {
        unsigned state = (flags >> Shift_DisableFocusKeys) & Mask_DisableFocusKeys;
        return state == 3 ? -1 : static_cast<int>(state);
    }
    void SetDisableFocusKeys(int state)
    {
        flags = (flags & ~(static_cast<unsigned>(Mask_DisableFocusKeys) << Shift_DisableFocusKeys)) | ((state & Mask_DisableFocusKeys) << Shift_DisableFocusKeys);
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
};

namespace AS3 {

class Value;
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void disableFocusKeysSet(const Value& result, bool enable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "disableFocusKeys" (property setter of the ActionScript class FocusManager)
void FocusManager::disableFocusKeysSet(const Value& result, bool enable)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        vm.GetMovieRoot().GetMovieImpl()->SetDisableFocusKeys(enable);
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413df0

// @f4 0x142413e20
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::enabledGet   as3_obj_gfx_extensions.cpp:56
namespace f4m_142413e30 {
namespace Scaleform { namespace GFx {

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class Extensions
{
public:
    void enabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "enabled" (property getter of the ActionScript class Extensions)
void Extensions::enabledGet(bool& result)
{
    result = traits->GetVM().extensionsEnabled;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413e30

// @f4 0x142413e40
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::enabledSet   as3_obj_gfx_extensions.cpp:46
namespace f4m_142413e50 {
namespace Scaleform { namespace GFx {

namespace AS3 {

class Value;
class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class Extensions
{
public:
    void enabledSet(const Value& result, bool enable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "enabled" (property setter of the ActionScript class Extensions)
void Extensions::enabledSet(const Value& result, bool enable)
{
    traits->GetVM().extensionsEnabled = enable;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413e50

// @f4 0x142414560
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getBidirectionalTextEnabled   as3_obj_gfx_textfieldex.cpp:415
namespace f4m_142414570 {
struct StringNode;
void GFx_ASStringNode_ReleaseNode(StringNode* node) throw();

// A reference-counted string node of the script VM.
struct StringNode {
    void Release()
    {
        if (--refCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct VM;

// A script error: its id and message.  src: reasoned name (built from an error id and the VM, then thrown)
struct Error {
    ~Error() { message->Release(); }

    int32_t id;
    StringNode* message;
};

Error* VM_Error_ctor(Error* error, int32_t id, VM* vm) throw();
void AS3_VM_ThrowArgumentError(VM* vm, const Error& error) throw();

struct Traits {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    VM* vm;
};

struct RenderState {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t flags;
};

struct DisplayData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RenderState* state;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint16_t unk148;
    uint8_t flags;
};

struct DisplayNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    DisplayData* data;
};

struct DisplayInstance {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    DisplayNode* node;
};

struct ScriptObject {
    void fl_gfx_TextFieldEx_getBidirectionalTextEnabled(bool& result, DisplayInstance* instance);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* traits;
};

// Script method: reports whether the given display object has both of its state bits set; a null argument throws
// error 1507 (null argument).
void ScriptObject::fl_gfx_TextFieldEx_getBidirectionalTextEnabled(bool& result, DisplayInstance* instance)
{
    if (!instance) {
        VM* vm = traits->vm;
        Error error;
        AS3_VM_ThrowArgumentError(vm, *VM_Error_ctor(&error, 1507, vm));
        return;
    }

    DisplayData* data = instance->node->data;
    result = (data->flags & 4) && data->state && (data->state->flags & 0x10);
}
}   // namespace f4m_142414570

// @f4 0x142414820
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getControllerFocusGroup   as3_obj_gfx_focusmanager.cpp:386
namespace f4m_142414830 {
struct Object;
struct Type1_28;
struct Type2_80;
struct Type3_2d0;
class Type4_10;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x2d0];
	Type3_2d0* p2d0;
	char pad2d8[0xe8];
	unsigned char u3c0;
};

struct Type3_2d0
{
	char pad00[0x10];
	Type4_10* p10;
};

class Type4_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual unsigned int V57(unsigned int);
};

struct Arg1
{
	unsigned int u0;
};



void fl_gfx_FocusManager_getControllerFocusGroup(Object* apThis, Arg1* apArg1, unsigned int auiArg2)
{
	Type2_80* v0 = apThis->p28->p80;
	if (v0->u3c0)
	{
	unsigned int r0 = v0->p2d0->p10->V57((unsigned int)auiArg2);
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned int)v1;
	return;
	}
	apArg1->u0 = 0;
}
}   // namespace f4m_142414830

// @f4 0x142414870
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getControllerMaskByFocusGroup   as3_obj_gfx_focusmanager.cpp:401
namespace f4m_142414880 {
uint64_t GFx_MovieImpl_GetControllerMaskByFocusGroup(uint64_t, uint32_t);

uint64_t fl_gfx_FocusManager_getControllerMaskByFocusGroup(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x80);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x3c0);
    if (!(value3 == 0)) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x2d0);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x10);
        const uint64_t callResult1 = GFx_MovieImpl_GetControllerMaskByFocusGroup(value5, static_cast<uint32_t>(arg3));
        *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(callResult1);
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return value2;
}
}   // namespace f4m_142414880

// @f4 0x142414b10
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getFocusGroupMask   as3_obj_gfx_focusmanager.cpp:359
namespace f4m_142414b20 {
struct Object;
struct Type1_28;
struct Type2_80;
struct Arg2;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x3c0];
	unsigned char u3c0;
};

struct Arg2
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Arg1
{
	unsigned int u0;
};

unsigned short GFx_InteractiveObject_GetFocusGroupMask(unsigned __int64);

void fl_gfx_FocusManager_getFocusGroupMask(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	if (apThis->p28->p80->u3c0)
	{
	Type1_28* v0 = apThis->p28;
	unsigned short r0 = GFx_InteractiveObject_GetFocusGroupMask(apArg2->u60);
	unsigned int v1 = (unsigned short)r0;
	apArg1->u0 = v1;
	}
}
}   // namespace f4m_142414b20

// @f4 0x142414b50
// Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx::getHitTestDisable   as3_obj_gfx_interactiveobjectex.cpp:51
namespace f4m_142414b60 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void getHitTestDisable(bool& result, Instances::fl_display::InteractiveObject* object);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "getHitTestDisable" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::getHitTestDisable(bool& result, Instances::fl_display::InteractiveObject* object)
{
    if (object && object->pDispObj && object->pDispObj->IsInteractiveObject())
        result = static_cast<GFx::InteractiveObject*>(object->pDispObj)->IsHitTestDisabled();
    else
        result = false;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142414b60

// @f4 0x142414b80
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx::getIMECandidateListStyle   as3_obj_gfx_imeex.cpp:43
namespace f4m_142414b90 {
// Scaleform IME candidate list style (layout from the Scaleform GFx SDK).
class IMECandidateListStyle {
public:
    IMECandidateListStyle() : flags(0) {}
    bool HasTextColor() const { return (flags >> 0) & 1; }
    bool HasBackgroundColor() const { return (flags >> 1) & 1; }
    bool HasIndexBackgroundColor() const { return (flags >> 2) & 1; }
    bool HasSelectedTextColor() const { return (flags >> 3) & 1; }
    bool HasSelectedTextBackgroundColor() const { return (flags >> 4) & 1; }
    bool HasSelectedIndexBackgroundColor() const { return (flags >> 5) & 1; }
    bool HasFontSize() const { return (flags >> 6) & 1; }
    bool HasReadingWindowTextColor() const { return (flags >> 7) & 1; }
    bool HasReadingWindowBackgroundColor() const { return (flags >> 8) & 1; }
    bool HasReadingWindowFontSize() const { return (flags >> 9) & 1; }

    uint32_t textColor;
    uint32_t backgroundColor;
    uint32_t indexBackgroundColor;
    uint32_t selectedTextColor;
    uint32_t selectedTextBackgroundColor;
    uint32_t selectedIndexBackgroundColor;
    uint32_t readingWindowTextColor;
    uint32_t readingWindowBackgroundColor;
    uint32_t fontSize;
    uint32_t readingWindowFontSize;
    uint16_t flags;
};

struct StringDataPtr {
    StringDataPtr(const char* str, size_t size) : pStr(str), size(size) {}
    const char* pStr;
    size_t size;
};

// AS3 instance of scaleform.gfx.IMECandidateListStyle
struct IMECandidateListStyleObject {
    char pad00[0x40];
    uint32_t textColor;                     // 0x40
    uint32_t selectedTextColor;             // 0x44
    uint32_t fontSize;                      // 0x48
    uint32_t backgroundColor;               // 0x4c
    uint32_t selectedTextBackgroundColor;   // 0x50
    uint32_t indexBackgroundColor;          // 0x54
    uint32_t selectedIndexBackgroundColor;  // 0x58
    uint32_t readingWindowTextColor;        // 0x5c
    uint32_t readingWindowBackgroundColor;  // 0x60
    uint32_t readingWindowFontSize;         // 0x64
};

struct MovieImpl;
struct ClassTraits;
struct Value;

struct MovieRoot {
    char pad00[0x10];
    MovieImpl* movieImpl;                   // 0x10
};

struct VM {
    char pad000[0x1a0];
    void* appDomain;                        // 0x1a0
    char pad1a8[0x2d0 - 0x1a8];
    MovieRoot* movieRoot;                   // 0x2d0
};

struct Traits {
    char pad00[0x80];
    VM* vm;                                 // 0x80
};

void GFx_MovieImpl_GetIMECandidateListStyle(MovieImpl* movie, IMECandidateListStyle* style);
ClassTraits* AS3_VM_GetClass(VM* vm, const StringDataPtr* name, void* appDomain);
bool AS3_ASVM_constructInstance(VM* vm, IMECandidateListStyleObject** result, ClassTraits* traits, uint32_t argc, const Value* argv);

class IMEEx_142414b90 {
public:
    void fl_gfx_IMEEx_getIMECandidateListStyle(IMECandidateListStyleObject** result);

    char pad00[0x28];
    Traits* traits;                         // 0x28
};

void IMEEx_142414b90::fl_gfx_IMEEx_getIMECandidateListStyle(IMECandidateListStyleObject** result) {
    IMECandidateListStyle st;
    VM* vm = traits->vm;
    MovieImpl* movie = vm->movieRoot->movieImpl;
    if (!movie)
        return;
    GFx_MovieImpl_GetIMECandidateListStyle(movie, &st);
    StringDataPtr name("scaleform.gfx.IMECandidateListStyle", 0x23);
    ClassTraits* ctraits = AS3_VM_GetClass(traits->vm, &name, traits->vm->appDomain);
    if (!AS3_ASVM_constructInstance(vm, result, ctraits, 0, 0))
        return;
    if (st.HasTextColor())
        (*result)->textColor = st.textColor & 0xffffff;
    if (st.HasBackgroundColor())
        (*result)->backgroundColor = st.backgroundColor & 0xffffff;
    if (st.HasIndexBackgroundColor())
        (*result)->indexBackgroundColor = st.indexBackgroundColor & 0xffffff;
    if (st.HasSelectedTextColor())
        (*result)->selectedTextColor = st.selectedTextColor & 0xffffff;
    if (st.HasSelectedTextBackgroundColor())
        (*result)->selectedTextBackgroundColor = st.selectedTextBackgroundColor & 0xffffff;
    if (st.HasSelectedIndexBackgroundColor())
        (*result)->selectedIndexBackgroundColor = st.selectedIndexBackgroundColor & 0xffffff;
    if (st.HasFontSize())
        (*result)->fontSize = st.fontSize;
    if (st.HasReadingWindowTextColor())
        (*result)->readingWindowTextColor = st.readingWindowTextColor;
    if (st.HasReadingWindowBackgroundColor())
        (*result)->readingWindowBackgroundColor = st.readingWindowBackgroundColor;
    if (st.HasReadingWindowFontSize())
        (*result)->readingWindowFontSize = st.readingWindowFontSize;
}
}   // namespace f4m_142414b90

// @f4 0x142414d40
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getInactiveSelectionBkgColor   as3_obj_gfx_textfieldex.cpp:559
namespace f4m_142414d50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x3c0];
    unsigned char m3c0;
};

struct Object5
{
    uint8_t pad0[0x60];
    Object6* m60;
};

struct Object6
{
    uint8_t pad0[0xe0];
    Object7* me0;
};

struct Object7
{
    uint8_t pad0[0xd8];
    Object8* md8;
};

struct Object8
{
    uint8_t pad0[0x98];
    int m98;
};

struct Object9
{
    unsigned int m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* VM_Error_ctor(void*, int, void*);
void* AS3_VM_ThrowArgumentError(void*, void*);
void GFx_ASStringNode_ReleaseNode(Object3*);

void fl_gfx_TextFieldEx_getInactiveSelectionBkgColor(Object* apArg1, Object9* apArg2, Object5* apArg3)
{
    StackObj20 tmp;
    if (apArg3 == 0)
    {
        Object4* vm = apArg1->m28->m80;
        AS3_VM_ThrowArgumentError(vm, VM_Error_ctor(&tmp, 0x5e3, vm));
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    if (apArg1->m28->m80->m3c0 && apArg3->m60->me0->md8)
    {
        apArg2->m0 = apArg3->m60->me0->md8->m98;
    }
}
}   // namespace f4m_142414d50

// @f4 0x142414e60
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getModalClip   as3_obj_gfx_focusmanager.cpp:417
namespace f4m_142414e70 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_display {
class Sprite
{
public:
    uint8_t pad0[0x20];
    unsigned int RefCount;
    uint8_t pad24[0x48];
    unsigned int Type;
};
}
}

template <class T>
class SPtr
{
public:
    void SetPtr(T* p);
    T* pObject;
};

namespace Classes {
namespace fl_gfx {

class FocusManager
{
public:
    void getModalClip(SPtr<Instances::fl_display::Sprite>& result, unsigned long controllerIdx);
    uint8_t pad0[0x28];
    void* pMovieView;
};

}
}
}

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void*);
extern "C" void* GFx_MovieImpl_GetModalClip(void*, unsigned long);
extern "C" void AS3_SPtr_SetPtr_2(void*, void*);

// src: PC_PDB_2019 0x142414e70
struct MovieRoot_142414e70 { uint8_t pad0[0x10]; void* pMovieImpl; void* GetMovieImpl() const { return pMovieImpl; } };
struct VM_142414e70 { uint8_t pad0[0x2d0]; MovieRoot_142414e70* pMovieRoot; uint8_t pad2d8[0x3c0 - 0x2d8]; bool ExtensionsEnabled;
    MovieRoot_142414e70* GetMovieRoot() const { return pMovieRoot; } void* GetMovieImpl() const { return GetMovieRoot()->GetMovieImpl(); } };
struct Traits_142414e70 { uint8_t pad0[0x80]; VM_142414e70* pVM; VM_142414e70& GetVM() const { return *pVM; } };
static inline Traits_142414e70& GetTraits_142414e70(void* p) { return *(Traits_142414e70*)p; }
void Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getModalClip(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite>& result, unsigned long controllerIdx)
{
    VM_142414e70& vm = GetTraits_142414e70(pMovieView).GetVM();
    if (!vm.ExtensionsEnabled)
        return;
    Instances::fl_display::Sprite* modal = (Instances::fl_display::Sprite*)GFx_MovieImpl_GetModalClip(vm.GetMovieImpl(), controllerIdx);
    if (modal == 0)
        return;

    uintptr_t index = *(uint8_t*)((uint8_t*)modal + 0x6d);
    uintptr_t sprite = *(uintptr_t*)((uint8_t*)modal + index * 4 + 0x10);
    if (sprite == 0)
        sprite = *(uintptr_t*)((uint8_t*)modal + index * 4 + 8);
    if ((sprite & 1) != 0)
        --sprite;

    if (sprite != 0)
    {
        void* desc = *(void**)((uint8_t*)sprite + 0x28);
        unsigned int type = *(unsigned int*)((uint8_t*)desc + 0x78);
        if (type == 25 || type == 26)
        {
            AS3_SPtr_SetPtr_2(&result, (void*)sprite);
            return;
        }
    }

    Instances::fl_display::Sprite* old = result.pObject;
    if (old != 0)
    {
        if (((uintptr_t)old & 1) != 0)
        {
            result.pObject = (Instances::fl_display::Sprite*)((uintptr_t)old - 1);
        }
        else
        {
            unsigned int refCount = old->RefCount;
            if ((refCount & 0x3fffff) != 0)
            {
                old->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        result.pObject = 0;
    }
}

}
}
}   // namespace f4m_142414e70

// @f4 0x142414f20
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::getMouseCursorType   as3_obj_gfx_extensions.cpp:161
namespace f4m_142414f30 {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class MovieRoot
{
public:
    void GetMouseCursorType(ASString& cursorType, unsigned long mouseIndex);
};


class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class Extensions
{
public:
    void getMouseCursorType(ASString& result, unsigned long mouseIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "getMouseCursorType" (method of the ActionScript class Extensions)
void Extensions::getMouseCursorType(ASString& result, unsigned long mouseIndex)
{
    traits->GetVM().GetMovieRoot().GetMouseCursorType(result, mouseIndex);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142414f30

// @f4 0x142414f40
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::getMouseTopMostEntity   as3_obj_gfx_extensions.cpp:129
namespace f4m_142414f50 {
// src: PC_PDB_2019 0x142414f50
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::getMouseTopMostEntity

namespace Scaleform
{
namespace Render
{
struct PointF
{
    float x;
    float y;

    PointF(float ax, float ay) : x(ax), y(ay) {}
    PointF(const PointF& p) : x(p.x), y(p.y) {}
};
}

namespace GFx
{
class InteractiveObject;

namespace AS3
{
namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
    uint8_t objectData[0x20];
    uint32_t RefCount; // +0x20, low 22 bits are the count

    void AS3_RefCountBaseGC_ReleaseInternal() const; // RefCountBaseGC<328>::ReleaseInternal

    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        AS3_RefCountBaseGC_ReleaseInternal();
    }
};
}
}

typedef Instances::fl_display::DisplayObject DisplayObject;

class SPtrDisplayObject
{
public:
    DisplayObject* pObject;

    SPtrDisplayObject& AS3_SPtr_SetPtr_3(DisplayObject* p); // SPtr::SetPtr

    // A set low bit marks a pointer that holds no reference.
    void SetNull()
    {
        if (pObject)
        {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }
};

class AvmDisplayObj
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void CreateASInstance(bool execute); // +0x70

    DisplayObject* AS3RawPtr;      // +0x08
    DisplayObject* AS3Obj;         // +0x10, tagged like SPtr
    uint8_t avmData[0x20];
    // +0x38: the AvmDisplayObjBase interface

    DisplayObject* GetAS3Obj() const
    {
        DisplayObject* object = AS3Obj ? AS3Obj : AS3RawPtr;
        if (reinterpret_cast<uintptr_t>(object) & 1)
            object = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(object) - 1);
        return object;
    }
};

class AvmInteractiveObjBase
{
public:
    virtual void v0();
    virtual void* ToAvmDisplayObjBase(); // +0x08, returns the interface 0x38 into an AvmDisplayObj
};

inline AvmDisplayObj* ToAvmDisplayObj(void* interfacePointer)
{
    return interfacePointer ? reinterpret_cast<AvmDisplayObj*>(static_cast<char*>(interfacePointer) - 0x38) : 0;
}
}

class InteractiveObject
{
public:
    uint8_t objectData[0x6d];
    uint8_t AvmObjOffset; // +0x6d, in 4-byte units

    AS3::AvmInteractiveObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AS3::AvmInteractiveObjBase*>(reinterpret_cast<char*>(this) +
                                                             (static_cast<size_t>(AvmObjOffset) << 2));
    }
};

class MouseState
{
public:
    uint8_t stateData[0x38];
    Render::PointF LastPosition; // +0x38
    uint8_t buttonData[0x10];

    Render::PointF GetLastPosition() const { return Render::PointF(LastPosition.x, LastPosition.y); }
};

class MovieImpl
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual unsigned GetMouseCursorCount() const; // +0x160

    uint8_t movieData[0x21c8];
    MouseState mMouseState[1]; // +0x21d0

    const MouseState* GetMouseState(unsigned mouseIndex) const
    {
        if (mouseIndex >= 1)
            return 0;
        return &mMouseState[mouseIndex];
    }

    InteractiveObject* GFx_MovieImpl_GetTopMostEntity(const Render::PointF& mousePos, unsigned controllerIdx, bool testAll,
                                     const InteractiveObject* ignoreMC); // GetTopMostEntity
};

struct MovieRoot
{
    void* vtable;
    void* refCount;
    MovieImpl* pMovieImpl; // +0x10
};

namespace AS3
{
struct ASVM
{
    uint8_t vmData[0x2d0];
    MovieRoot* pMovieRoot; // +0x2d0
};

struct Traits
{
    uint8_t traitsData[0x80];
    ASVM* pVM; // +0x80
};

class Extensions
{
public:
    uint8_t classData[0x28];
    Traits* pTraits; // +0x28

    void fl_gfx_Extensions_getMouseTopMostEntity(SPtrDisplayObject& result, bool testAll, unsigned long mouseIndex);
};

void Extensions::fl_gfx_Extensions_getMouseTopMostEntity(SPtrDisplayObject& result, bool testAll, unsigned long mouseIndex)
{
    MovieImpl* proot = pTraits->pVM->pMovieRoot->pMovieImpl;
    if (mouseIndex >= proot->GetMouseCursorCount())
        return;
    const MouseState* ms = proot->GetMouseState(mouseIndex);
    Render::PointF mousePos = ms->GetLastPosition();
    InteractiveObject* ptopMost = proot->GFx_MovieImpl_GetTopMostEntity(mousePos, mouseIndex, testAll, 0);
    if (ptopMost)
    {
        AvmDisplayObj* avm = ToAvmDisplayObj(ptopMost->GetAvmObjImpl()->ToAvmDisplayObjBase());
        avm->CreateASInstance(true);
        result.AS3_SPtr_SetPtr_3(avm->GetAS3Obj());
    }
    else
        result.SetNull();
}
}
}
}
}   // namespace f4m_142414f50

// @f4 0x142415060
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getNoTranslate   as3_obj_gfx_textfieldex.cpp:387
namespace f4m_142415070 {
struct Shared_142415070 {
    char pad[0x18];
    int refCount;
};

// Temporary holding a shared block (released after use).
struct Temp_142415070 {
    void* pad0;
    Shared_142415070* shared;
};

struct Info_142415070 {
    char pad[0xfc];
    uint32_t flags;
};

struct Source_142415070 {
    char pad[0x60];
    Info_142415070* info;
};

struct Services_142415070 {
    char pad[0x80];
    void* settings;
};

struct Owner_142415070 {
    char pad[0x28];
    Services_142415070* services;
};

Temp_142415070* VM_Error_ctor(Temp_142415070* out, int id, void* arg);
void AS3_VM_ThrowArgumentError(void* arg, Temp_142415070* text);
void GFx_ASStringNode_ReleaseNode(Shared_142415070* shared);

void fl_gfx_TextFieldEx_getNoTranslate(Owner_142415070* self, uint8_t* out, Source_142415070* source)
{
    if (!source) {
        void* settings = self->services->settings;
        Temp_142415070 temp;
        AS3_VM_ThrowArgumentError(settings, VM_Error_ctor(&temp, 0x5e3, settings));
        Shared_142415070* shared = temp.shared;
        if (--shared->refCount == 0)
            GFx_ASStringNode_ReleaseNode(shared);
        return;
    }
    *out = (source->info->flags >> 3) & 1;
}
}   // namespace f4m_142415070

// @f4 0x142415100
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::getRendererString   as3_obj_gfx_displayobjectex.cpp:73
namespace f4m_142415110 {
// One reference-counted string-pool entry; the count sits at +0x18.
// src: reasoned name
struct StringEntry
{
    unsigned char unknown00[0x18];
    long refCount;  // +0x18
};

extern "C" void GFx_ASStringNode_ReleaseNode(StringEntry* apEntry);

// An 8-byte handle to a string-pool entry.  src: reasoned name
struct StringHandle
{
    StringEntry* m_pEntry;  // +0x00

    StringHandle(StringEntry* apEntry)
        : m_pEntry(apEntry)
    {
        ++m_pEntry->refCount;
    }

    StringHandle(const StringHandle& aOther)
        : m_pEntry(aOther.m_pEntry)
    {
        ++m_pEntry->refCount;
    }

    ~StringHandle()
    {
        StringEntry* pEntry = m_pEntry;
        if (--pEntry->refCount == 0)
            GFx_ASStringNode_ReleaseNode(pEntry);
    }

    StringHandle& operator=(const StringHandle& aOther)
    {
        ++aOther.m_pEntry->refCount;
        StringEntry* pOld = m_pEntry;
        if (--pOld->refCount == 0)
            GFx_ASStringNode_ReleaseNode(pOld);
        m_pEntry = aOther.m_pEntry;
        return *this;
    }
};

// The block that carries the shared empty-string entry at +0x40.
// src: reasoned name
struct StringBlock
{
    unsigned char unknown00[0x40];
    StringEntry entry;  // +0x40
};

// The manager chain that reaches the block.  src: reasoned name
struct StringBlockTable
{
    unsigned char unknown00[0x208];
    StringBlock* m_pBlock;  // +0x208
};

struct StringManager10
{
    unsigned char unknown00[0x10];
    StringBlockTable* m_pTable;  // +0x10
};

struct StringManager80
{
    unsigned char unknown00[0x80];
    StringManager10* m_pManager;  // +0x80
};

// The object the string is taken from.  src: reasoned name
struct StringSource
{
    unsigned char unknown00[0x60];
    void* m_pField60;  // +0x60
};

// The object owning the manager.  src: reasoned name
struct StringOwner
{
    unsigned char unknown00[0x28];
    StringManager80* m_pManager;  // +0x28
};

extern "C" void* GFx_DisplayObjectBase_GetRendererString(void* apField);
extern "C" void* GFx_ASString_op_assign(StringHandle* apDest, const char* apFound);

// Assigns the source object's string, or the shared empty string when the
// source has none.  src: reasoned name
void StringOwner_Assign(StringOwner* self, StringHandle* apDest, StringSource* apSource)
{
    if (!apSource)
        return;

    const char* found = (const char*)GFx_DisplayObjectBase_GetRendererString(apSource->m_pField60);
    if (found)
    {
        GFx_ASString_op_assign(apDest, found);
        return;
    }

    StringEntry* pEntry = (StringEntry*)((char*)self->m_pManager->m_pManager->m_pTable->m_pBlock + 0x40);
    StringHandle temp(pEntry);
    *apDest = temp;
}
}   // namespace f4m_142415110

// @f4 0x142415180
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getSelectionBkgColor   as3_obj_gfx_textfieldex.cpp:485
namespace f4m_142415190 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    void fl_gfx_TextFieldEx_getSelectionBkgColor(Object9* apArg2, Object5* apArg3);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x3c0];
    unsigned char m3c0;
};

struct Object5
{
    uint8_t pad0[0x60];
    Object6* m60;
};

struct Object6
{
    uint8_t pad0[0xe0];
    Object7* me0;
};

struct Object7
{
    uint8_t pad0[0xd8];
    Object8* md8;
};

struct Object8
{
    uint8_t pad0[0x90];
    int m90;
};

struct Object9
{
    int m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* VM_Error_ctor(void*, int32_t, void*);
void* AS3_VM_ThrowArgumentError(void*, void*);
void GFx_ASStringNode_ReleaseNode(Object3*);

void Object::fl_gfx_TextFieldEx_getSelectionBkgColor(Object9* apArg2, Object5* apArg3)
{
    StackObj20 tmp;
    if (!apArg3)
    {
        auto t1 = (&this->m28->m80)[0];
        void* value = this->m28->m80;
        void* result = VM_Error_ctor(&tmp, 0x5e3, t1);
        AS3_VM_ThrowArgumentError(value, result);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    if (this->m28->m80->m3c0 != 0 && apArg3->m60->me0->md8)
    {
        (&apArg2->m0)[0] = apArg3->m60->me0->md8->m90;
    }
}
}   // namespace f4m_142415190

// @f4 0x142415210
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getSelectionTextColor   as3_obj_gfx_textfieldex.cpp:448
namespace f4m_142415220 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    uint32_t m18;
};

struct Object4
{
    bool pad0[0x3c0];
    uint8_t m3c0;
};

struct Object5
{
    bool pad0[0x60];
    Object6* m60;
};

struct Object6
{
    uint8_t pad0[0xe0];
    Object7* me0;
};

struct Object7
{
    uint8_t pad0[0xd8];
    Object8* md8;
};

struct Object8
{
    uint8_t pad0[0x94];
    uint32_t m94;
};

struct Object9
{
    int m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* VM_Error_ctor(void*, int, void*);
void* AS3_VM_ThrowArgumentError(void*, void*);
void GFx_ASStringNode_ReleaseNode(void*);

void fl_gfx_TextFieldEx_getSelectionTextColor(Object* apArg1, Object9* apArg2, Object5* apArg3)
{
    StackObj20 tmp;
    if (apArg3 == nullptr)
    {
        Object4* t2 = apArg1->m28->m80;
        AS3_VM_ThrowArgumentError(t2, VM_Error_ctor(&tmp, 0x5e3, t2));
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    if (apArg1->m28->m80->m3c0 && apArg3->m60->me0->md8)
    {
        apArg2->m0 = apArg3->m60->me0->md8->m94;
    }
}
}   // namespace f4m_142415220

// @f4 0x142415570
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getVerticalAlign   as3_obj_gfx_textfieldex.cpp:114
namespace f4m_142415580 {
struct StringNode_142415580
{
    char pad00[0x18];
    int refCount;                   // 0x18
};

void GFx_ASStringNode_ReleaseNode(StringNode_142415580* node);

struct StringHolder_142415580
{
    void* unknown00;
    StringNode_142415580* node;     // 0x08

};

struct Format_142415580
{
    char pad00[0x149];
    uint8_t flags;                  // 0x149
};

struct Style_142415580
{
    char pad00[0xe0];
    Format_142415580* format;       // 0xe0
};

struct Source_142415580
{
    char pad00[0x60];
    Style_142415580* style;         // 0x60
};

struct Vm_142415580
{
    char pad00[0x80];
    void* handler;                  // 0x80
};

struct Env_142415580
{
    char pad00[0x28];
    Vm_142415580* vm;               // 0x28
};

StringHolder_142415580* VM_Error_ctor(StringHolder_142415580* out, uint32_t code, void* handler);
void AS3_VM_ThrowArgumentError(void* handler, StringHolder_142415580* message);
void GFx_ASStringNode_ReleaseNode(StringNode_142415580* node);
void GFx_ASString_op_assign(void* result, const char* name);

extern const char DAT_142d19ca4[];
extern const char DAT_142c9c200[];
extern const char DAT_142d149a8[];
extern const char DAT_142dda3cc[];

void fl_gfx_TextFieldEx_getVerticalAlign(Env_142415580* env, void* result, Source_142415580* source)
{
    if (!source)
    {
        void* handler = env->vm->handler;
        StringHolder_142415580 text;
        StringHolder_142415580* t = VM_Error_ctor(&text, 0x5e3, handler);
        AS3_VM_ThrowArgumentError(handler, t);
        StringNode_142415580* node = text.node;
        if (--node->refCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
        return;
    }
    switch ((source->style->format->flags >> 2) & 3)
    {
    case 1:
        GFx_ASString_op_assign(result, DAT_142d19ca4);
        break;
    case 2:
        GFx_ASString_op_assign(result, DAT_142dda3cc);
        break;
    case 3:
        GFx_ASString_op_assign(result, DAT_142d149a8);
        break;
    default:
        GFx_ASString_op_assign(result, DAT_142c9c200);
        break;
    }
}
}   // namespace f4m_142415580

// @f4 0x142415640
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getVerticalAutoSize   as3_obj_gfx_textfieldex.cpp:168
namespace f4m_142415650 {
struct StringNode_142415650
{
    char pad00[0x18];
    int refCount;                   // 0x18
};

void GFx_ASStringNode_ReleaseNode(StringNode_142415650* node);

struct StringHolder_142415650
{
    void* unknown00;
    StringNode_142415650* node;     // 0x08

};

struct Format_142415650
{
    char pad00[0x148];
    uint8_t flags148;               // 0x148
    uint8_t flags;                  // 0x149
};

struct Style_142415650
{
    char pad00[0xe0];
    Format_142415650* format;       // 0xe0
};

struct Source_142415650
{
    char pad00[0x60];
    Style_142415650* style;         // 0x60
};

struct Vm_142415650
{
    char pad00[0x80];
    void* handler;                  // 0x80
};

struct Env_142415650
{
    char pad00[0x28];
    Vm_142415650* vm;               // 0x28
};

StringHolder_142415650* VM_Error_ctor(StringHolder_142415650* out, uint32_t code, void* handler);
void AS3_VM_ThrowArgumentError(void* handler, StringHolder_142415650* message);
void GFx_ASStringNode_ReleaseNode(StringNode_142415650* node);
void GFx_ASString_op_assign(void* result, const char* name);

extern const char DAT_142d19ca4[];

void fl_gfx_TextFieldEx_getVerticalAutoSize(Env_142415650* env, void* result, Source_142415650* source)
{
    if (!source)
    {
        void* handler = env->vm->handler;
        StringHolder_142415650 text;
        StringHolder_142415650* t = VM_Error_ctor(&text, 0x5e3, handler);
        AS3_VM_ThrowArgumentError(handler, t);
        StringNode_142415650* node = text.node;
        if (--node->refCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
        return;
    }
    Format_142415650* format = source->style->format;
    if (!(format->flags148 & 2))
    {
        GFx_ASString_op_assign(result, "none");
        return;
    }
    switch ((format->flags >> 2) & 3)
    {
    case 1:
        GFx_ASString_op_assign(result, DAT_142d19ca4);
        break;
    case 2:
        GFx_ASString_op_assign(result, "bottom");
        break;
    case 3:
        GFx_ASString_op_assign(result, "center");
        break;
    default:
        GFx_ASString_op_assign(result, "none");
        break;
    }
}
}   // namespace f4m_142415650

// @f4 0x142415ab0
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::noInvisibleAdvanceGet   as3_obj_gfx_extensions.cpp:79
namespace f4m_142415ac0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142415ac0;
struct Object2_142415ac0;
struct Object3_142415ac0;
struct Object4_142415ac0;
struct Object5_142415ac0;
struct Object6_142415ac0;

struct Object_142415ac0
{
    uint8_t pad0[0x28];
    Object2_142415ac0* m28; // +0x28
};

struct Object2_142415ac0
{
    uint8_t pad0[0x80];
    Object3_142415ac0* m80; // +0x80
};

struct Object3_142415ac0
{
    uint8_t pad0[0x2d0];
    Object4_142415ac0* m2d0; // +0x2d0
    uint8_t pad2d8[0xe8];
    unsigned char m3c0; // +0x3c0
};

struct Object4_142415ac0
{
    uint8_t pad0[0x10];
    Object5_142415ac0* m10; // +0x10
};

struct Object5_142415ac0
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};

struct Object6_142415ac0
{
    unsigned char m0; // +0x0
};


void fl_gfx_Extensions_noInvisibleAdvanceGet(Object_142415ac0* apArg1, Object6_142415ac0* apArg2)
{
    if (apArg1->m28->m80->m3c0 != 0)
    {
        apArg2->m0 = ((unsigned int)apArg1->m28->m80->m2d0->m10->m2f80 >> 0xb) & 1;
    }
}
}   // namespace f4m_142415ac0

// @f4 0x142415b20
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::numControllersGet   as3_obj_gfx_extensions.cpp:204
namespace f4m_142415b30 {
struct Object;
struct Type1_28;
struct Type2_80;
struct Type3_2d0;
class Type4_10;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x2d0];
	Type3_2d0* p2d0;
	char pad2d8[0xe8];
	unsigned char u3c0;
};

struct Type3_2d0
{
	char pad00[0x10];
	Type4_10* p10;
};

class Type4_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual unsigned int V46();
};

struct Arg1
{
	unsigned int u0;
};



void fl_gfx_Extensions_numControllersGet(Object* apThis, Arg1* apArg1)
{
	Type2_80* v0 = apThis->p28->p80;
	if (v0->u3c0)
	{
	unsigned int r0 = v0->p2d0->p10->V46();
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned int)v1;
	}
}
}   // namespace f4m_142415b30

// @f4 0x142415b60
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::numFocusGroupsGet   as3_obj_gfx_focusmanager.cpp:335
namespace f4m_142415b70 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    unsigned GetFocusGroupCount() const { return focusGroupCount; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48;
    unsigned focusGroupCount;   // +0x2F50
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void numFocusGroupsGet(unsigned long& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "numFocusGroups" (property getter of the ActionScript class FocusManager)
void FocusManager::numFocusGroupsGet(unsigned long& result)
{
    result = traits->GetVM().GetMovieRoot().GetMovieImpl()->GetFocusGroupCount();
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142415b70

// @f4 0x142415b80
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::printObjectsReport   as3_obj_gfx_systemex.cpp:116
namespace f4m_142415b90 {
class Target_142415b90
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void Call188(uint32_t mode);
    virtual void v50();
    virtual void v51();
    virtual void Call1a0(uint32_t a, uint32_t b, void* c, void* d, void* e);
};

struct Level3_142415b90 { char pad[0x10]; Target_142415b90* target; };
struct Level2_142415b90 { char pad[0x2d0]; Level3_142415b90* next; };
struct Level1_142415b90 { char pad[0x80]; Level2_142415b90* next; };

struct Owner_142415b90
{
    char pad[0x28];
    Level1_142415b90* level;
};

void fl_gfx_SystemEx_printObjectsReport(Owner_142415b90* self, uint32_t unused, bool flag, uint32_t value, void*** ptr)
{
    Target_142415b90* target = self->level->next->next->target;
    if (flag)
        target->Call188(2);
    target->Call1a0(value, 0, **ptr, 0, 0);
}
}   // namespace f4m_142415b90

// @f4 0x142415c20
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setBidirectionalTextEnabled   as3_obj_gfx_textfieldex.cpp:401
namespace f4m_142415c30 {
struct RefCounted_142415c30 {
    uint8_t pad00[0x18];
    int32_t refCount; // 0x18
};

struct ErrorOut_142415c30 {
    int32_t code;                 // 0x00
    uint32_t pad04;               // 0x04
    RefCounted_142415c30* object; // 0x08
};

struct Inner_142415c30 {
    uint8_t pad00[0x80];
    void* field80; // 0x80
};

struct Outer_142415c30 {
    uint8_t pad00[0x28];
    Inner_142415c30* field28; // 0x28
};

struct FlagsTarget_142415c30 {
    uint8_t pad00[0x14a];
    uint8_t flags14a; // 0x14a
};

struct Middle_142415c30 {
    uint8_t pad00[0xe0];
    FlagsTarget_142415c30* fieldE0; // 0xe0
};

struct Arg3_142415c30 {
    uint8_t pad00[0x60];
    Middle_142415c30* field60; // 0x60
};

extern "C" ErrorOut_142415c30* VM_Error_ctor(ErrorOut_142415c30* out, uint32_t code, void* owner);
extern "C" void AS3_VM_ThrowArgumentError(void* owner, ErrorOut_142415c30* err);
extern "C" void GFx_ASStringNode_ReleaseNode(RefCounted_142415c30* object);

void fl_gfx_TextFieldEx_setBidirectionalTextEnabled(Outer_142415c30* arg1, void* arg2, Arg3_142415c30* arg3, uint8_t arg4)
{
    if (arg3 == 0) {
        void* owner = arg1->field28->field80;
        ErrorOut_142415c30 err;
        AS3_VM_ThrowArgumentError(owner, VM_Error_ctor(&err, 0x5e3, owner));
        RefCounted_142415c30* object = err.object;
        if (--object->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(object);
        }
        return;
    }

    Middle_142415c30* mid = arg3->field60;
    if (arg4) {
        mid->fieldE0->flags14a |= 4;
    } else {
        mid->fieldE0->flags14a &= 0xfb;
    }
}
}   // namespace f4m_142415c30

// @f4 0x142415ca0
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::setControllerFocusGroup   as3_obj_gfx_focusmanager.cpp:371
namespace f4m_142415cb0 {
struct Object;
struct Type1_28;
struct Type2_80;
struct Type3_2d0;
class Type4_10;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x2d0];
	Type3_2d0* p2d0;
	char pad2d8[0xe8];
	unsigned char u3c0;
};

struct Type3_2d0
{
	char pad00[0x10];
	Type4_10* p10;
};

class Type4_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual unsigned char V56(unsigned int, unsigned int);
};

struct Arg1
{
	unsigned char u0;
};



void fl_gfx_FocusManager_setControllerFocusGroup(Object* apThis, Arg1* apArg1, unsigned int auiArg2, unsigned int auiArg3)
{
	Type2_80* v0 = apThis->p28->p80;
	if (v0->u3c0)
	{
	unsigned char r0 = v0->p2d0->p10->V56((unsigned int)auiArg2, (unsigned int)auiArg3);
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned char)v1;
	return;
	}
	apArg1->u0 = 0;
}
}   // namespace f4m_142415cb0

// @f4 0x142415e40
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::setFocusGroupMask   as3_obj_gfx_focusmanager.cpp:345
namespace f4m_142415e50 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    virtual void unk00(); virtual void unk01(); virtual void unk02(); virtual void unk03();
    virtual void unk04(); virtual void unk05(); virtual void unk06(); virtual void unk07();
    virtual void unk08(); virtual void unk09(); virtual void unk0A(); virtual void unk0B();
    virtual void unk0C(); virtual void unk0D(); virtual void unk0E(); virtual void unk0F();
    virtual void unk10(); virtual void unk11(); virtual void unk12(); virtual void unk13();
    virtual void unk14(); virtual void unk15(); virtual void unk16(); virtual void unk17();
    virtual void unk18(); virtual void unk19(); virtual void unk1A(); virtual void unk1B();
    virtual void unk1C(); virtual void unk1D(); virtual void unk1E(); virtual void unk1F();
    virtual void unk20(); virtual void unk21(); virtual void unk22(); virtual void unk23();
    virtual void unk24(); virtual void unk25(); virtual void unk26(); virtual void unk27();
    virtual void unk28(); virtual void unk29(); virtual void unk2A(); virtual void unk2B();
    virtual void unk2C(); virtual void unk2D(); virtual void unk2E(); virtual void unk2F();
    virtual void unk30(); virtual void unk31(); virtual void unk32(); virtual void unk33();
    virtual void unk34(); virtual void unk35(); virtual void unk36(); virtual void unk37();
    virtual void unk38(); virtual void unk39(); virtual void unk3A(); virtual void unk3B();
    virtual void unk3C(); virtual void unk3D(); virtual void unk3E(); virtual void unk3F();
    virtual void unk40(); virtual void unk41(); virtual void unk42(); virtual void unk43();
    virtual void unk44(); virtual void unk45(); virtual void unk46(); virtual void unk47();
    virtual void unk48(); virtual void unk49(); virtual void unk4A(); virtual void unk4B();
    virtual void unk4C(); virtual void unk4D(); virtual void unk4E(); virtual void unk4F();
    virtual void unk50(); virtual void unk51(); virtual void unk52(); virtual void unk53();
    virtual void unk54(); virtual void unk55(); virtual void unk56(); virtual void unk57();
    virtual void unk58(); virtual void unk59(); virtual void unk5A(); virtual void unk5B();
    virtual void unk5C(); virtual void unk5D(); virtual void unk5E(); virtual void unk5F();
    virtual void unk60(); virtual void unk61(); virtual void unk62(); virtual void unk63();
    virtual void unk64(); virtual void unk65(); virtual void unk66(); virtual void unk67();
    virtual void unk68(); virtual void unk69();
    virtual void SetFocusGroupMask(unsigned focusGroupMask);   // vtable +0x350
};

class MovieImpl;

namespace AS3 {

class Value;
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void setFocusGroupMask(const Value& result, Instances::fl_display::InteractiveObject* object, unsigned long focusGroupMask);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "setFocusGroupMask" (method of the ActionScript class FocusManager)
void FocusManager::setFocusGroupMask(const Value& result, Instances::fl_display::InteractiveObject* object, unsigned long focusGroupMask)
{
    if (traits->GetVM().AreExtensionsEnabled() && object)
        object->pDispObj->SetFocusGroupMask(focusGroupMask);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142415e50

// @f4 0x142415e70
// Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx::setHitTestDisable   as3_obj_gfx_interactiveobjectex.cpp:41
namespace f4m_142415e80 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void setHitTestDisable(const Value& result, Instances::fl_display::InteractiveObject* object, bool disable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "setHitTestDisable" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::setHitTestDisable(const Value& result, Instances::fl_display::InteractiveObject* object, bool disable)
{
    if (object && object->pDispObj && object->pDispObj->IsInteractiveObject())
        static_cast<GFx::InteractiveObject*>(object->pDispObj)->SetHitTestDisable(disable);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142415e80

// @f4 0x142415eb0
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx::setIMECandidateListStyle   as3_obj_gfx_imeex.cpp:121
namespace f4m_142415ec0 {
// src: PC_PDB_2019 0x142415ec0

namespace Scaleform {
namespace GFx {

class IMECandidateListStyle {
public:
    int32_t TextColor;
    int32_t BackgroundColor;
    int32_t IndexBackgroundColor;
    int32_t SelectedTextColor;
    int32_t SelectedBackgroundColor;
    int32_t SelectedIndexBackgroundColor;
    int32_t ReadingWindowTextColor;
    int32_t ReadingWindowBackgroundColor;
    int32_t FontSize;
    int32_t ReadingWindowFontSize;
    uint16_t Flags;

    IMECandidateListStyle() : Flags(0) {}
};

class MovieImpl {
public:
    void SetIMECandidateListStyle(const IMECandidateListStyle& style);
};

namespace AS3 {

class Value {
public:
    uint64_t unk00[4];
};

namespace Instances {
namespace fl_gfx {

class IMECandidateListStyle {
public:
    uint64_t unk00[8];
    int32_t textColor;
    int32_t backgroundColor;
    int32_t indexBackgroundColor;
    int32_t selectedTextColor;
    int32_t selectedBackgroundColor;
    int32_t selectedIndexBackgroundColor;
    int32_t readingWindowTextColor;
    int32_t readingWindowBackgroundColor;
    int32_t fontSize;
    int32_t readingWindowFontSize;
};

} // namespace fl_gfx
} // namespace Instances

namespace Classes {
namespace fl_gfx {

struct IMEManagerHolder {
    uint64_t unk00[2];
    MovieImpl* pMovie;
};

struct AS3MovieRoot {
    uint64_t unk00[90];
    IMEManagerHolder* pIMEManager;
};

struct AS3VM {
    uint64_t unk00[16];
    AS3MovieRoot* pMovieRoot;
};

class IMEEx {
public:
    uint64_t unk00[5];
    AS3VM* pVM;

    void setIMECandidateListStyle(const Value& result, Instances::fl_gfx::IMECandidateListStyle* pstyle);
};

void IMEEx::setIMECandidateListStyle(const Value& result, Instances::fl_gfx::IMECandidateListStyle* pstyle) {
    IMECandidateListStyle style;
    MovieImpl* pmovie = pVM->pMovieRoot->pIMEManager->pMovie;
    if (!pmovie) {
        return;
    }
    if (pstyle->textColor != -1) {
        style.Flags |= 1;
        style.TextColor = pstyle->textColor;
    }
    if (pstyle->backgroundColor != -1) {
        style.Flags |= 8;
        style.SelectedTextColor = pstyle->backgroundColor;
    }
    if (pstyle->backgroundColor != -1) {
        style.Flags |= 8;
        style.SelectedTextColor = pstyle->backgroundColor;
    }
    if (pstyle->indexBackgroundColor != -1) {
        style.Flags |= 0x40;
        style.FontSize = pstyle->indexBackgroundColor;
    }
    if (pstyle->selectedTextColor != -1) {
        style.Flags |= 2;
        style.BackgroundColor = pstyle->selectedTextColor;
    }
    if (pstyle->selectedBackgroundColor != -1) {
        style.Flags |= 0x10;
        style.SelectedBackgroundColor = pstyle->selectedBackgroundColor;
    }
    if (pstyle->selectedIndexBackgroundColor != -1) {
        style.Flags |= 4;
        style.IndexBackgroundColor = pstyle->selectedIndexBackgroundColor;
    }
    if (pstyle->readingWindowTextColor != -1) {
        style.Flags |= 0x20;
        style.SelectedIndexBackgroundColor = pstyle->readingWindowTextColor;
    }
    if (pstyle->readingWindowBackgroundColor != -1) {
        style.Flags |= 0x80;
        style.ReadingWindowTextColor = pstyle->readingWindowBackgroundColor;
    }
    if (pstyle->fontSize != -1) {
        style.Flags |= 0x100;
        style.ReadingWindowBackgroundColor = pstyle->fontSize;
    }
    if (pstyle->readingWindowFontSize != -1) {
        style.Flags |= 0x200;
        style.ReadingWindowFontSize = pstyle->readingWindowFontSize;
    }
    pmovie->SetIMECandidateListStyle(style);
}

} // namespace fl_gfx
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142415ec0

// @f4 0x142415fe0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setIMEEnabled   as3_obj_gfx_textfieldex.cpp:241
namespace f4m_142415ff0 {
// src: PC_PDB_2019 0x142415ff0

struct ASStringNode
{
    char pad[0x18];
    int32_t refCount;
};

struct VMError
{
    int32_t id;
    ASStringNode* message;
};

struct VMHandle
{
    char pad[0x80];
    void* vm;
};

struct AS3Object
{
    char pad[0x28];
    VMHandle* handle;
};

VMError* VM_Error_ctor(VMError* error, int32_t id, void* vm);
void AS3_VM_ThrowArgumentError(void* vm, const VMError* error);
void GFx_ASStringNode_ReleaseNode(ASStringNode* node);

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    uint32_t Flags;
    char pad1[4];
    char Bonus[8];
    char value[16];
};

class Class : public AS3Object
{
};

namespace Instances { namespace fl_text {

struct TextFieldImpl
{
    char pad[0xfc];
    uint32_t flags;
};

class TextField : public Class
{
public:
    char pad[0x30];
    TextFieldImpl* pImpl;  // 0x60
};

}}

namespace Classes { namespace fl_gfx {

class TextFieldEx : public Class
{
public:
    void setIMEEnabled(const AS3::Value& result, AS3::Instances::fl_text::TextField* textField, bool isEnabled);
};

}}

}}}

void Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setIMEEnabled(
    const Scaleform::GFx::AS3::Value& result,
    Scaleform::GFx::AS3::Instances::fl_text::TextField* textField,
    bool isEnabled)
{
    if (!textField)
    {
        void* vm = handle->vm;
        VMError error;
        AS3_VM_ThrowArgumentError(vm, VM_Error_ctor(&error, 0x5e3, vm));
        ASStringNode* node = error.message;
        if (--node->refCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
        return;
    }

    if (!isEnabled)
        textField->pImpl->flags |= 0x800;
    else
        textField->pImpl->flags &= ~0x800;
}
}   // namespace f4m_142415ff0

// @f4 0x142416280
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setInactiveSelectionBkgColor   as3_obj_gfx_textfieldex.cpp:540
namespace f4m_142416290 {
struct Counted_142416290
{
	char pad[0x18];
	int refCount;
};

struct Handle_142416290
{
	char pad[8];
	Counted_142416290* obj;
};

struct Ctx_142416290
{
	char pad[0x3c0];
	char flag;
};

struct Inner_142416290
{
	char pad[0x80];
	Ctx_142416290* ctx;
};

struct Node_142416290
{
	char pad[0x28];
	Inner_142416290* inner;
};

struct Target_142416290
{
	char pad[0x98];
	int value;
};

struct Sub_142416290
{
	char pad[0xd8];
	Target_142416290* target;
};

struct Mid_142416290
{
	char pad[0xe0];
	Sub_142416290* sub;
};

struct Other_142416290
{
	char pad[0x60];
	Mid_142416290* mid;
};

Handle_142416290* VM_Error_ctor(Handle_142416290* out, int id, void* ctx);
void AS3_VM_ThrowArgumentError(void* ctx, Handle_142416290* h);
void GFx_ASStringNode_ReleaseNode(Counted_142416290* obj);
void Text_EditorKit_InvalidateSelectionColors(Target_142416290* t, void* a, Other_142416290* b, int value);

void fl_gfx_TextFieldEx_setInactiveSelectionBkgColor(Node_142416290* self, void* a, Other_142416290* other, int value)
{
	if (!other) {
		Ctx_142416290* ctx = self->inner->ctx;
		Handle_142416290 tmp;
		AS3_VM_ThrowArgumentError(ctx, VM_Error_ctor(&tmp, 0x5e3, ctx));
		Counted_142416290* c = tmp.obj;
		if (--c->refCount == 0)
			GFx_ASStringNode_ReleaseNode(c);
		return;
	}
	if (self->inner->ctx->flag) {
		Target_142416290* t = other->mid->sub->target;
		if (t) {
			t->value = value;
			Text_EditorKit_InvalidateSelectionColors(t, a, other, value);
		}
	}
}
}   // namespace f4m_142416290

// @f4 0x1424163a0
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::setModalClip   as3_obj_gfx_focusmanager.cpp:439
namespace f4m_1424163b0 {
namespace Scaleform { namespace GFx {

class Sprite;

class MovieImpl
{
public:
    void GFx_MovieImpl_SetModalClip(Sprite* clip, unsigned controllerIdx);   // sets the modal clip of the focus group of a controller
};

namespace AS3 {

class Value;
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Instances { namespace fl_display {
class Sprite
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    GFx::Sprite* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void setModalClip(const Value& result, Instances::fl_display::Sprite* clip, unsigned long controllerIdx);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "setModalClip" (method of the ActionScript class FocusManager)
void FocusManager::setModalClip(const Value& result, Instances::fl_display::Sprite* clip, unsigned long controllerIdx)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        MovieImpl* movie = vm.GetMovieRoot().GetMovieImpl();
        if (clip)
            movie->GFx_MovieImpl_SetModalClip(clip->pDispObj, controllerIdx);
        else
            movie->GFx_MovieImpl_SetModalClip(NULL, controllerIdx);
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_1424163b0

// @f4 0x142416400
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setNoTranslate   as3_obj_gfx_textfieldex.cpp:371
namespace f4m_142416410 {
struct Shared_142416410 {
    char pad[0x18];
    int refCount;
};

struct Temp_142416410 {
    void* pad0;
    Shared_142416410* shared;
};

struct Services_142416410 {
    char pad[0x80];
    void* settings;
};

struct Owner_142416410 {
    char pad[0x28];
    Services_142416410* services;
};

struct Flags_142416410 {
    char pad[0xfc];
    uint32_t flags;
};

struct Target_142416410 {
    char pad[0x60];
    Flags_142416410* state;
};

Temp_142416410* VM_Error_ctor(Temp_142416410* out, int id, void* arg);
void AS3_VM_ThrowArgumentError(void* arg, Temp_142416410* text);
void GFx_ASStringNode_ReleaseNode(Shared_142416410* shared);

void fl_gfx_TextFieldEx_setNoTranslate(Owner_142416410* self, void* unused, Target_142416410* target, bool set)
{
    if (!target) {
        void* settings = self->services->settings;
        Temp_142416410 temp;
        AS3_VM_ThrowArgumentError(settings, VM_Error_ctor(&temp, 0x5e3, settings));
        Shared_142416410* shared = temp.shared;
        if (--shared->refCount == 0)
            GFx_ASStringNode_ReleaseNode(shared);
        return;
    }
    Flags_142416410* state = target->state;
    if (set)
        state->flags |= 8;
    else
        state->flags &= ~8u;
}
}   // namespace f4m_142416410

// @f4 0x1424164b0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setSelectionBkgColor   as3_obj_gfx_textfieldex.cpp:466
namespace f4m_1424164c0 {
struct Shared_1424164c0 {
    char pad[0x18];
    int refCount;
};

struct Temp_1424164c0 {
    void* pad0;
    Shared_1424164c0* shared;
};

struct EditorKit_1424164c0 {
    char pad[0x90];
    uint32_t selectionBkgColor;
    void Text_EditorKit_InvalidateSelectionColors() throw();
};

struct Obj3_1424164c0 { char pad[0xd8]; EditorKit_1424164c0* kit; };
struct Obj2_1424164c0 { char pad[0xe0]; Obj3_1424164c0* inner; };
struct Source_1424164c0 { char pad[0x60]; Obj2_1424164c0* info; };

struct VM_1424164c0 {
    char pad[0x3c0];
    char isAvailable;
};

struct Services_1424164c0 {
    char pad[0x80];
    VM_1424164c0* vm;
};

struct Owner_1424164c0 {
    char pad[0x28];
    Services_1424164c0* services;
    void fl_gfx_TextFieldEx_setSelectionBkgColor(void* result, Source_1424164c0* textField, uint32_t selColor);
};

Temp_1424164c0* VM_Error_ctor(Temp_1424164c0* out, int id, void* arg);
void AS3_VM_ThrowArgumentError(void* arg, Temp_1424164c0* text);
void GFx_ASStringNode_ReleaseNode(Shared_1424164c0* shared);

void Owner_1424164c0::fl_gfx_TextFieldEx_setSelectionBkgColor(void* result, Source_1424164c0* textField, uint32_t selColor)
{
    if (!textField) {
        VM_1424164c0* vm = services->vm;
        Temp_1424164c0 temp;
        AS3_VM_ThrowArgumentError(vm, VM_Error_ctor(&temp, 0x5e3, vm));
        Shared_1424164c0* shared = temp.shared;
        if (--shared->refCount == 0)
            GFx_ASStringNode_ReleaseNode(shared);
        return;
    }
    if (services->vm->isAvailable) {
        EditorKit_1424164c0* kit = textField->info->inner->kit;
        if (kit) {
            kit->selectionBkgColor = selColor;
            kit->Text_EditorKit_InvalidateSelectionColors();
        }
    }
}
}   // namespace f4m_1424164c0

// @f4 0x142416540
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setSelectionTextColor   as3_obj_gfx_textfieldex.cpp:429
namespace f4m_142416550 {
struct RefObj_142416550
{
    uint8_t unk00[0x18];               
    uint32_t refCount;                 
};

struct LocalHandle_142416550
{
    void* unk00;                       
    RefObj_142416550* refObj;          
};

struct Service_142416550
{
    uint8_t unk00[0x3c0];              
    uint8_t flag;                      
};

struct OuterObject_142416550
{
    uint8_t unk00[0x80];               
    Service_142416550* service;        
};

struct Context_142416550
{
    uint8_t unk00[0x28];               
    OuterObject_142416550* outer;      
};

struct Target_142416550
{
    uint8_t unk00[0x94];               
    uint32_t field94;                  
};

struct Holder_142416550
{
    uint8_t unk00[0xd8];               
    Target_142416550* target;          
};

struct MidObject_142416550
{
    uint8_t unk00[0xe0];               
    Holder_142416550* holder;          
};

struct Arg3Object_142416550
{
    uint8_t unk00[0x60];               
    MidObject_142416550* mid;          
};

void* VM_Error_ctor(LocalHandle_142416550* local, uint32_t id, Service_142416550* service);
void AS3_VM_ThrowArgumentError(Service_142416550* service, void* result);
void GFx_ASStringNode_ReleaseNode(RefObj_142416550* obj);
void Text_EditorKit_InvalidateSelectionColors(Target_142416550* target, void* arg2, Arg3Object_142416550* arg3, uint32_t value);

void fl_gfx_TextFieldEx_setSelectionTextColor(Context_142416550* context, void* arg2, Arg3Object_142416550* arg3, uint32_t value)
{
    if (arg3 == 0)
    {
        Service_142416550* service = context->outer->service;
        LocalHandle_142416550 local;
        void* result = VM_Error_ctor(&local, 0x5e3, service);
        AS3_VM_ThrowArgumentError(service, result);
        RefObj_142416550* refObj = local.refObj;
        if (--refObj->refCount == 0)
            GFx_ASStringNode_ReleaseNode(refObj);
    }
    else
    {
        if (context->outer->service->flag == 0)
            return;
        Target_142416550* target = arg3->mid->holder->target;
        if (target == 0)
            return;
        target->field94 = value;
        return Text_EditorKit_InvalidateSelectionColors(target, arg2, arg3, value);
    }
}
}   // namespace f4m_142416550

// @f4 0x142416730
// Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx::setTopmostLevel   as3_obj_gfx_interactiveobjectex.cpp:63
namespace f4m_142416740 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

class MovieImpl
{
public:
    void AddTopmostLevelCharacter(InteractiveObject* character);
    void RemoveTopmostLevelCharacter(DisplayObjectBase* character);
};

namespace AS3 {

class Value;
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void setTopmostLevel(const Value& result, Instances::fl_display::InteractiveObject* object, bool topmost);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "setTopmostLevel" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::setTopmostLevel(const Value& result, Instances::fl_display::InteractiveObject* object, bool topmost)
{
    if (object && object->pDispObj && object->pDispObj->IsInteractiveObject()) {
        GFx::InteractiveObject* character = static_cast<GFx::InteractiveObject*>(object->pDispObj);
        character->SetTopmostLevelFlag(topmost);
        if (character->IsTopmostLevelFlagSet())
            traits->GetVM().GetMovieRoot().GetMovieImpl()->AddTopmostLevelCharacter(character);
        else
            traits->GetVM().GetMovieRoot().GetMovieImpl()->RemoveTopmostLevelCharacter(character);
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142416740

// @f4 0x142b36c70
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b36c80 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b36c80()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b36c80
