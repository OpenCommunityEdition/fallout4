#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include <intrin.h>
#include <stdarg.h>
#include <atomic>
#include <windows.h>
#include <cmath>
#include <stdint.h>

// @f4 0x142157b10
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::toStringProto   as3_obj_xml.cpp:4727
namespace f4m_142157b20 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    uint8_t pad00[0x18];
    int32_t refCount;
};

struct ASString
{
    ASStringNode* pNode;
};

namespace AS3 {

struct Object;
struct Class;

struct Value
{
    unsigned long flags;
    uint8_t pad08[8];
    Object* object;
    uint8_t pad18[0x10];
};

struct StringManager
{
    ASString builtins[1];
};

struct XMLSupportVTable
{
    uint8_t pad00[0x58];
    void* (*getITraits)(void*);
};

struct XMLSupport
{
    XMLSupportVTable* vtable;
};

struct Error
{
    uint8_t pad00[8];
    ASString message;
};

struct VM
{
    uint8_t pad00[0x10];
    StringManager* stringManager;
    uint8_t pad18[0x20];
    XMLSupport* xmlSupport;
};

struct ThunkInfo;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

void* AS3_Traits_GetConstructor(void* traits);
Object* AS3_Class_GetPrototype(Class* cls);
bool GFx_AS3_IsXMLObject(Object* obj);
void fl_XML_AS3toString(Object* obj, ASString* str);
void AS3_Value_Assign(Value* result, const ASString& str);
Error* VM_Error_ctor(Error* err, int code, VM* vm);
void AS3_VM_ThrowTypeError(VM* vm, const Error* err);
void GFx_ASStringNode_ReleaseNode(ASStringNode* node);

// src: PC_PDB_2019 0x142157b20
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::toStringProto
void fl_XML_toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    unsigned int type = _this.flags & 0x1f;
    if (type >= 12 && type <= 15)
    {
        XMLSupport* support = vm.xmlSupport;
        void* traits = support->vtable->getITraits(support);
        Class* cls = (Class*)AS3_Traits_GetConstructor(traits);
        Object* object = _this.object;
        if (object == AS3_Class_GetPrototype(cls))
        {
            AS3_Value_Assign(&result, vm.stringManager->builtins[0]);
            return;
        }
    }

    {
        type = _this.flags & 0x1f;
        ASString str;
        ASStringNode* node;
        if (type >= 12 && type <= 15 && GFx_AS3_IsXMLObject(_this.object))
        {
            Object* xmlObj = _this.object;
            str.pNode = vm.stringManager->builtins[0].pNode;
            ++str.pNode->refCount;
            fl_XML_AS3toString(xmlObj, &str);
            AS3_Value_Assign(&result, str);
            node = str.pNode;
        }
        else
        {
            Error err;
            Error* e = VM_Error_ctor(&err, 1004, &vm);
            AS3_VM_ThrowTypeError(&vm, e);
            node = err.message.pNode;
        }
        if (--node->refCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
    }
}
}   // namespace f4m_142157b20

// @f4 0x142157dc0
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::PropertyIsEnumerableProto   as3_obj_xml.cpp:4750
namespace f4m_142157dd0 {
struct Object;
struct Object2;
struct Node;
struct Vtbl;

struct Object
{
    uint32_t m0;
    uint8_t pad4[0xc];
    void* m10;

    bool IsObject() const
    {
        uint32_t t = m0 & 0x1f;
        return t == 12 || t == 13 || t == 14 || t == 15;
    }
};

struct Object2
{
    uint8_t pad0[0x38];
    Vtbl* m38;
};

struct Node
{
    uint8_t pad0[0x18];
    int m18;
};

struct ErrorLocal
{
    uint8_t pad0[0x8];
    Node* node;
};

struct Vtbl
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
    virtual void* vf11();
};

extern "C" void GFx_ASStringNode_ReleaseNode(void*);
extern "C" void* AS3_Traits_GetConstructor(void*);
extern "C" void* AS3_Class_GetPrototype(void*);
extern "C" bool GFx_AS3_IsXMLObject(void*);
extern "C" void* VM_Error_ctor(void*, int, void*);
extern "C" void AS3_VM_ThrowTypeError(void*, void*);
extern "C" void fl_Object_AS3propertyIsEnumerable(void*, void*, void*, void*, int, void*);
extern "C" void fl_XML_AS3propertyIsEnumerable(void*, void*, int, void*);

static inline void ReleaseNode(Node* node)
{
    if (--node->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(node);
    }
}

void fl_XML_PropertyIsEnumerableProto(void* apArg1, Object2* apArg2, Object* apArg3, void* apArg4, int apArg5, void* apArg6)
{
    if (apArg3->IsObject())
    {
        void* r1 = apArg2->m38->vf11();
        void* r2 = AS3_Traits_GetConstructor(r1);
        void* t10 = apArg3->m10;
        void* proto = AS3_Class_GetPrototype(r2);
        if (t10 == proto)
        {
            fl_Object_AS3propertyIsEnumerable(apArg1, apArg2, apArg3, apArg4, apArg5, apArg6);
            return;
        }
    }
    if (apArg3->IsObject())
    {
        if (GFx_AS3_IsXMLObject(apArg3->m10))
        {
            fl_XML_AS3propertyIsEnumerable(apArg3->m10, apArg4, apArg5, apArg6);
            return;
        }
    }
    ErrorLocal tmp;
    void* err = VM_Error_ctor(&tmp, 0x3ec, apArg2);
    AS3_VM_ThrowTypeError(apArg2, err);
    ReleaseNode(tmp.node);
}
}   // namespace f4m_142157dd0

// @f4 0x142159590
// Scaleform::GFx::AS3::Instances::fl::Object::AS3isPrototypeOf   as3_obj_object.cpp:64
namespace f4m_1421595a0 {
// src: PC_PDB_2019 0x1421595a0

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned long m_pad[6];
    unsigned long m_refcount;
    void ReleaseNode();
    void Release() { if (--m_refcount == 0) ReleaseNode(); }
};

namespace AS3 {

struct ThunkInfo { char pad[48]; };

class Value {
public:
    enum { kindMask = 0x1f };
    unsigned int Flags;
    unsigned char pad04[4];
    unsigned long long Bonus;
    union { unsigned long long q[2]; } value;

    unsigned int GetKind() const { return Flags & kindMask; }
    bool IsNullish() const {
        unsigned int k = GetKind();
        return k == 0 || (((k - 12) <= 3 || k == 10) && value.q[0] == 0);
    }
    void SetBool(bool b);
};

class Object {};
class Traits;
class Class {
public:
    Object& GetPrototype();
};
class Traits {
public:
    Class& GetConstructor();
    Traits* GetParent() const { return pParent; }
    char pad0[0x90];
    Traits* pParent;
};

class VM {
public:
    enum ErrorID {
        eConvertNullToObjectError = 1009,
        eWrongArgumentCountError = 1063
    };
    class Error {
    public:
        int ID;
        ASStringNode* m_node;
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { m_node->Release(); }
    };
    Traits& GetValueTraits(Value const& v) const throw();
    void ThrowUninitializedError(Error const& e) throw();
};

extern "C" Class* AS3_Traits_GetConstructor_2(Traits* tr) throw();
extern "C" void AS3_VM_ThrowArgumentError(VM* vm, VM::Error const& e) throw();

namespace Instances {
namespace fl {

class Object {
public:
    static void AS3isPrototypeOf(ThunkInfo const& ti, VM& vm, Value const& _this,
                                 Value& result, unsigned int argc, Value const* argv);
};

void Object::AS3isPrototypeOf(ThunkInfo const& ti, VM& vm, Value const& _this,
                              Value& result, unsigned int argc, Value const* argv)
{
    (void)ti;
    if (_this.IsNullish()) {
        vm.ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, vm));
        return;
    }
    if (argc < 1) {
        AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eWrongArgumentCountError, vm));
        return;
    }
    Value const& arg = argv[0];
    if (arg.IsNullish()) {
        result.SetBool(false);
        return;
    }
    void* proto = (void*)_this.value.q[0];
    Traits* tr = &vm.GetValueTraits(arg);
    for (;;) {
        if (!tr) {
            result.SetBool(false);
            return;
        }
        Class* cls = AS3_Traits_GetConstructor_2(tr);
        if ((void*)&cls->GetPrototype() == proto) {
            result.SetBool(true);
            return;
        }
        tr = tr->GetParent();
    }
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421595a0

// @f4 0x14215b460
// Scaleform::GFx::AS3::InstanceTraits::fl::XMLList::toStringProto   as3_obj_xmllist.cpp:1917
namespace f4m_14215b470 {
struct Object_14215b470
{
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct VirtualThing_14215b470
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
};

struct RefSlot_14215b470
{
    Object_14215b470* object;
};

struct Context_14215b470
{
    uint8_t unk00[0x10];
    RefSlot_14215b470* field10;
    uint8_t unk18[0x20];
    VirtualThing_14215b470* field38;
};

struct Value_14215b470
{
    uint32_t flags;
    uint8_t unk04[0x0c];
    void* field10;

    bool IsObject() const
    {
        uint32_t t = flags & 0x1f;
        return t == 12 || t == 13 || t == 14 || t == 15;
    }
};

struct Scratch_14215b470
{
    void* unk00;
    void* object;
};

struct ASString
{
    Object_14215b470* node;
    ASString(const RefSlot_14215b470& s)
    {
        node = s.object;
        ++node->refCount;
    }
};

extern "C" void* AS3_Traits_GetConstructor(void*);
extern "C" void* AS3_Class_GetPrototype(void*);
extern "C" bool GFx_AS3_IsXMLListObject(void*);
extern "C" void fl_XMLList_AS3toString(void*, ASString*);
extern "C" void AS3_Value_Assign(void*, const void*);
extern "C" void* VM_Error_ctor(Scratch_14215b470*, uint32_t, Context_14215b470*);
extern "C" void AS3_VM_ThrowTypeError(Context_14215b470*, void*);
extern "C" void GFx_ASStringNode_ReleaseNode(Object_14215b470*);

void fl_XMLList_toStringProto(void* unused, Context_14215b470* context, Value_14215b470* value, void* sink)
{
    if (value->IsObject())
    {
        void* p = context->field38->unk68();
        void* q = AS3_Traits_GetConstructor(p);
        void* held = value->field10;
        void* r = AS3_Class_GetPrototype(q);
        if (held == r)
        {
            AS3_Value_Assign(sink, context->field10);
            return;
        }
    }

    Object_14215b470* object;
    if (value->IsObject() && GFx_AS3_IsXMLListObject(value->field10))
    {
        RefSlot_14215b470* slot = context->field10;
        void* arg = (&value->field10)[0];
        ASString str(*slot);
        fl_XMLList_AS3toString(arg, &str);
        AS3_Value_Assign(sink, &str);
        object = str.node;
    }
    else
    {
        Scratch_14215b470 scratch;
        void* result = VM_Error_ctor(&scratch, 0x3ec, context);
        AS3_VM_ThrowTypeError(context, result);
        object = (Object_14215b470*)scratch.object;
    }

    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode(object);
}
}   // namespace f4m_14215b470

// @f4 0x14215cb70
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::FunctionBase>   as3_value.h:712
namespace f4m_14215cb80 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* pV;                                  // +0x00
};

namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};
}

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
        int iValue;
        char m_bytes[16];
    };

    template <class T>
    Value& operator=(Scaleform::Pickable<T> v);

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x14215cb80
template <class T>
Scaleform::GFx::AS3::Value& Scaleform::GFx::AS3::Value::operator=(Scaleform::Pickable<T> v)
{
    T* pValue = v.pV;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
    Flags &= 0xffffffee;
    Flags |= 0xe;
    VU temp;
    temp.pObject = pValue;
    value = temp;
    return *this;
}

template Scaleform::GFx::AS3::Value& Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::FunctionBase>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::FunctionBase>);
}   // namespace f4m_14215cb80

// @f4 0x14215cbd0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl::Namespace>   as3_value.h:712
namespace f4m_14215cbe0 {
namespace Scaleform {
template <class T> struct Pickable { T* pV; };
namespace GFx {
namespace AS3 {
namespace Instances { namespace fl { class Namespace; } }

class Value
{
public:
    struct VU { void* p; void* q; VU() {} template <class T> VU(T* v) { p = v; } };
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;

    bool IsWeakRef() const throw() { return (Flags >> 9) & 1; }
    void AS3_Value_ReleaseInternal() throw();
    template <class T> Value& operator=(Pickable<T> v);
private:
    void ReleaseWeakRef() throw();
};

// src: PC_PDB_2019 0x14215cbe0
template <>
Value& Value::operator=<Instances::fl::Namespace>(Pickable<Instances::fl::Namespace> v)
{
    Instances::fl::Namespace* pNew = v.pV;
    if ((int)(Flags & 0x1f) > 9)
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    Flags = (Flags & ~0x14u) | 0xb;
    value = VU(pNew);
    return *this;
}
}
}
}
}   // namespace f4m_14215cbe0

// @f4 0x14215dc10
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::ConstStringKey,Scaleform::GFx::AS3::ClassInfo const *,Scaleform::GFx::AS3::Instances::fl::ConstStringHashFn>,Scaleform::H   sf_hash.h:374
namespace f4m_14215dc20 {
// src: PC_PDB_2019 0x14215dc20
// Scaleform HashSetBase<HashNode<ConstStringKey, const ClassInfo*>>::GetAlt (const): hashes the key string
// (Bernstein hash) and returns the matching class-info node, or null when the table is empty or the key is absent.

namespace Scaleform
{
class String
{
public:
    static unsigned __int64 BernsteinHashFunction(const void* pdataIn, unsigned __int64 size,
                                                  unsigned __int64 seed = 5381);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;

namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    const char* pStr;
};

class ConstStringHashFn
{
public:
    unsigned __int64 operator()(const ConstStringKey& key) const
    {
        return String::BernsteinHashFunction(key.pStr, strlen(key.pStr));
    }
};
}
}
}
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const;

private:
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

typedef GFx::AS3::Instances::fl::ConstStringKey ClassKey;
typedef HashNode<ClassKey, const GFx::AS3::ClassInfo*, GFx::AS3::Instances::fl::ConstStringHashFn> ClassNode;
typedef HashsetCachedNodeEntry<ClassNode, ClassNode::NodeHashF> ClassEntry;

template <>
template <>
const ClassNode* HashSetBase<ClassNode, ClassNode::NodeHashF, ClassNode::NodeAltHashF, AllocatorGH<ClassKey, 328>,
                             ClassEntry>::GetAlt<ClassKey>(const ClassKey& key) const
{
    if (pTable)
    {
        const unsigned __int64 hashValue = ClassNode::NodeAltHashF()(key);
        const TableType* ptable = pTable;
        __int64 index = findIndexCore(key, hashValue & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const ClassEntry*>(ptable + 1)[index].Value;
    }
    return 0;
}
}
}   // namespace f4m_14215dc20

// @f4 0x14215f7f0
// Scaleform::GFx::AS3::InstanceTraits::MakeInstance<Scaleform::GFx::AS3::InstanceTraits::fl::Array>   as3_instance.h:266
namespace f4m_14215f800 {
void *AS3_Traits_Alloc(void *key);
void *fl_Array_ctor(void *parent, void *key);

void **AS3_InstanceTraits_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_Array_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_14215f800

// @f4 0x14215f930
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::FunctionBase>   as3_value.h:675
namespace f4m_14215f940 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* pV;                                  // +0x00
};

namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};
}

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
        int iValue;
        char m_bytes[16];
    };

    template <class T>
    void Pick(Scaleform::Pickable<T> v);

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x14215f940
template <class T>
void Scaleform::GFx::AS3::Value::Pick(Scaleform::Pickable<T> v)
{
    T* pValue = v.pV;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
    Flags &= 0xffffffee;
    Flags |= 0xe;
    VU temp;
    temp.pObject = pValue;
    value = temp;
}

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::FunctionBase>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::FunctionBase>);
}   // namespace f4m_14215f940

// @f4 0x14215f9f0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::ThunkFunction>   as3_value.h:675
namespace f4m_14215fa00 {
// The AS3 value is a tagged union: a flags word, an auxiliary pointer and a
// two-word payload.  src: PDB 1.10.155
struct ValueExtra
{
    void* pWeakProxy;
};

union Value1
{
    void* VPtr;
};

union Value2
{
    void* VObj;
};

struct ValueStruct
{
    Value1 _1;
    Value2 _2;
};

union ValueUnion
{
    long double VNumber;
    ValueStruct VS;
};

struct Value
{
    unsigned int Flags;
    ValueExtra Bonus;
    ValueUnion value;
};

extern "C" void AS3_Value_ReleaseInternal(Value* pValue);   // ReleaseInternal
extern "C" void AS3_Value_ReleaseWeakRef(Value* pValue);   // ReleaseWeakRef

void AS3_Value_Pick_8(Value* thisPtr, void* pObject)
{
    unsigned int flags = thisPtr->Flags;
    if (static_cast<int>(flags & 0x1F) > 9)
    {
        unsigned char weakRef = static_cast<unsigned char>(flags >> 9);
        if ((weakRef & 1) != 0)
            AS3_Value_ReleaseWeakRef(thisPtr);
        else
            AS3_Value_ReleaseInternal(thisPtr);
    }

    ValueUnion scratch;
    ValueUnion* pScratch = &scratch;
    ValueStruct payload;
    payload._1.VPtr = pObject;
    payload._2 = pScratch->VS._2;
    thisPtr->Flags &= ~0x10u;
    thisPtr->Flags |= 0xFu;
    thisPtr->value.VS = payload;
}
}   // namespace f4m_14215fa00

// @f4 0x142161020
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::ASString>   as3_marshalling.h:2617
namespace f4m_142161030 {
namespace Scaleform { namespace GFx {
class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union { ASStringNode* pLower; ASStringNode* pNextAlloc; };
    unsigned long RefCount, HashFlags;
    unsigned Size;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASStringManager {
    unsigned char allocationState[64];
public:
    ASStringNode EmptyStringNode, NullStringNode;
};

class ASConstString {
protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    void SetNull() {
        ASStringNode* node = &pNode->pManager->NullStringNode;
        node->AddRef();
        pNode->Release();
        pNode = node;
    }
};

namespace AS3 {
class VM;

class CheckResult {
    bool Result;
public:
    explicit CheckResult(bool result) : Result(result) {}
};

class Value {
    enum KindType { kString = 10, kObject = 12, kLastObject = 15 };
    unsigned long Flags;
    unsigned __int64 Bonus;
    union VU { void* VObject; unsigned __int64 raw[2]; } value;
public:
    bool IsNull() const {
        const unsigned long kind = Flags & 0x1f;
        return ((kind >= kObject && kind <= kLastObject) || kind == kString) && !value.VObject;
    }
    CheckResult Convert2String(ASString&) const;
};

template<class T> void ReadArg(VM&, unsigned, T&, unsigned, const Value*);

// src: PC_PDB_2019 0x142161030
template<>
void ReadArg<ASString>(VM&, unsigned n, ASString& result, unsigned argc, const Value* argv) {
    if (argc > n) {
        // Q14: Index directly in both branches instead of binding a local reference.
        if (argv[n].IsNull())
            result.SetNull();
        else
            argv[n].Convert2String(result);
    }
}
}}}
}   // namespace f4m_142161030

// @f4 0x142161f20
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::ConstStringKey,Scaleform::GFx::AS3::ClassInfo const *,Scaleform::GFx::AS3::Instances::fl::ConstStringHashFn>,Scaleform::H   sf_hash.h:690
namespace f4m_142161f30 {
namespace Scaleform {
class String { public: static size_t BernsteinHashFunction(const void* pdataIn, size_t size, size_t seed = 5381); };
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {};
    struct NodeAltHashF {
        template <class K> size_t operator()(const K& key) const { return HashF()(key); }
    };
};
template <class C, int SID> struct AllocatorGH {};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
private:
    template <class K> intptr_t findIndexAlt(const K& key) const;
    template <class K> intptr_t findIndexCore(const K& key, size_t hashValue) const;
    TableType* pTable;
};
namespace GFx { namespace AS3 {
struct ClassInfo;
namespace Instances { namespace fl {
struct ConstStringKey { const char* pStr; };
class ConstStringHashFn {
public:
    size_t operator()(const ConstStringKey& key) const { return String::BernsteinHashFunction(key.pStr, strlen(key.pStr)); }
};
}}
}}
}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;
typedef Instances::fl::ConstStringKey CSKey;
typedef HashNode<CSKey, const ClassInfo*, Instances::fl::ConstStringHashFn> CSNode;
typedef HashSetBase<CSNode, CSNode::NodeHashF, CSNode::NodeAltHashF, AllocatorGH<CSKey, 328>, HashsetCachedNodeEntry<CSNode, CSNode::NodeHashF> > CSHash;

// src: PC_PDB_2019 0x142161f30
template <>
template <>
intptr_t CSHash::findIndexAlt<CSKey>(const CSKey& key) const {
    if (pTable == 0)
        return -1;
    size_t hashValue = CSNode::NodeAltHashF()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}   // namespace f4m_142161f30

// @f4 0x1421620e0
// Scaleform::HashSetBase<Scaleform::GFx::AS3::Instances::fl::Namespace *,Scaleform::GFx::AS3::NamespaceInstanceFactory::NamespaceHashFunc,Scaleform::GFx::AS3::NamespaceInstanceFactory::NamespaceHashFunc   sf_hash.h:700
namespace f4m_1421620f0 {
// src: PDB 1.10.155 - Scaleform string intern node
struct ASStringNode
{
    char pad[0x18];
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Instances::fl::Namespace
struct NamespaceObject
{
    char pad0[0x28];
    __int64 Kind : 4;
    unsigned __int64 IsInterface : 1;
    void* VMRef;
    ASStringNode* UriNode;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::NamespaceKey
struct NamespaceKey
{
    unsigned int Kind;
    char pad4[4];
    ASStringNode* UriNode;
};

// Hash of a namespace object: its kind mixed with the URI string's hash flags.
static __forceinline unsigned __int64 NamespaceHash(const NamespaceObject* ns, unsigned __int64 sizeMask)
{
    return (((unsigned __int64)(unsigned int)ns->Kind) ^
            ((unsigned __int64)((ns->UriNode->HashFlags & 0xFFFFFFu) << 2))) & sizeMask;
}

struct TableEntry
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct TableHeader
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
    TableEntry Entries[1];
};

struct NamespaceSet
{
    TableHeader* pTable;
};

// Scaleform_HashSetBase_findIndexCore_2: find the index of the namespace matching the key.
unsigned __int64 Scaleform_HashSetBase_findIndexCore_2(NamespaceSet* pSet, const NamespaceKey* key, unsigned __int64 hashValue)
{
    TableHeader* pTable = pSet->pTable;
    unsigned __int64 entryCount = hashValue;
    TableEntry* entry = &pTable->Entries[hashValue];

    if (entry->EntryCount == (unsigned __int64)-2 ||
        NamespaceHash((NamespaceObject*)entry->SizeMask, pTable->SizeMask) != hashValue)
        return (unsigned __int64)-1;

    while (NamespaceHash((NamespaceObject*)entry->SizeMask, pTable->SizeMask) != hashValue ||
           (int)((NamespaceObject*)entry->SizeMask)->Kind != (int)key->Kind ||
           ((NamespaceObject*)entry->SizeMask)->UriNode != key->UriNode)
    {
        entryCount = entry->EntryCount;
        if (entryCount == (unsigned __int64)-1)
            return (unsigned __int64)-1;
        entry = &pTable->Entries[entryCount];
    }

    return entryCount;
}
}   // namespace f4m_1421620f0

// @f4 0x142164900
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_net::URLRequest *,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,S   as3_marshalling.h:2342
namespace f4m_142164910 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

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
extern uint8_t AS3_fl_net_URLRequestTI;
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
        AS3_Impl_CoerceInternal(&vm_, &AS3_fl_net_URLRequestTI, &conv, &argv[0]);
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
}   // namespace f4m_142164910

// @f4 0x1421650f0
// Scaleform::GFx::AS3::InstanceTraits::fl::Catch::Catch   as3_obj_catch.cpp:53
namespace f4m_142165100 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ebfbe0[];
void InstanceTraits_CTraits_ctor(void*);

void* fl_Catch_ctor_3(Object* apArg1)
{
    InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = DAT_142ebfbe0;
    apArg1->m78 = 0x10;
    return apArg1;
}
}   // namespace f4m_142165100

// @f4 0x142165380
// Scaleform::GFx::AS3::ClassTraits::ClassClass::ClassClass   as3_obj_classclass.cpp:46
namespace f4m_142165390 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x80];
    unsigned char m88; // +0x88
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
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
    virtual Object4* vf10(int, int);
};

struct Object4
{
    void* m0; // +0x0
};

extern unsigned char AS3_fl_ClassCI[];
extern unsigned char DAT_142ebf6f0[];
extern unsigned char DAT_142ebf770[];
extern unsigned char DAT_142ebf840[];
void* InstanceTraits_CTraits_ctor(Object4*, void*, void*);
void* AS3_Class_ctor(Object4*, void*);
void* ClassTraits_Traits_ctor_2(void*, void*);
void* ClassTraits_Traits_SetInstanceTraits(void*, Object4*);
void* AS3_SPtr_SetPtr(void*, Object4*);

void* ClassTraits_ClassClass_ctor(Object* apArg1, Object2* apArg2)
{
    ClassTraits_Traits_ctor_2(apArg1, apArg2);
    apArg1->m0 = DAT_142ebf840;
    Object3* value2 = apArg2->m30;
    Object4* result2 = (Object4*)(apArg2->m30->vf10(0xf0, 0));
    Object4* value6;
    if (result2 != 0)
    {
        InstanceTraits_CTraits_ctor(result2, apArg2, AS3_fl_ClassCI);
        result2->m0 = DAT_142ebf6f0;
        value6 = result2;
    }
    else
    {
        value6 = 0;
    }
    ClassTraits_Traits_SetInstanceTraits(apArg1, value6);
    Object4* result5 = (Object4*)(value2->vf10(0 + 0x50, 0));
    Object4* value11;
    if (result5 != 0)
    {
        AS3_Class_ctor(result5, apArg1);
        result5->m0 = DAT_142ebf770;
        value11 = result5;
    }
    else
    {
        value11 = 0;
    }
    AS3_SPtr_SetPtr(&apArg1->m88, value11);
    return apArg1;
}
}   // namespace f4m_142165390

// @f4 0x1421655d0
// Scaleform::GFx::AS3::Instances::fl::Date::DateHolder::DateHolder   as3_obj_date.cpp:934
namespace f4m_1421655e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Date;
}
}
}
}
}
uint8_t * Date_DateHolder_ctor(uint8_t *self,double a1,double a2);
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Date {
public:
    static int DateFromTime(double);
    static int MonthFromYearDay(int, int);
    static double YearFromTime(double);
};
}
}
}
}
}

uint8_t * Date_DateHolder_ctor(uint8_t *self,double a1,double a2)
{
    int v1;
    double v2;
    double v3;
    double v4;
    double v5;
    double v6;
    double v7;

    *(double *)(self + 0x20) = a2;
    v7 = a1 + a2;
    v2 = Scaleform::GFx::AS3::Instances::fl::Date::YearFromTime(v7);
    *(double *)self = v2;
    v3 = floor(v7 / 86400000.0);
    v4 = floor((v2 - 1969.0) * 0.25);
    v5 = floor((v2 - 1901.0) / 100.0);
    v6 = floor((v2 - 1601.0) / 400.0);
    v1 = Scaleform::GFx::AS3::Instances::fl::Date::MonthFromYearDay((int)v2, (int)(v3 - (((v4 + (v2 - 1970.0) * 365.0) - v5) + v6)));
    *(double *)(self + 8) = (double)v1;
    v1 = Scaleform::GFx::AS3::Instances::fl::Date::DateFromTime(v7);
    *(double *)(self + 0x10) = (double)v1;
    v7 = fmod(v7,86400000.0);
    if (0.0 > v7) {
        v7 = v7 + 86400000.0;
    }
    *(double *)(self + 0x18) = v7;
    return self;
}
}   // namespace f4m_1421655e0

// @f4 0x142165990
// Scaleform::GFx::AS3::Instances::fl::Error::Error   as3_obj_error.cpp:109
namespace f4m_1421659a0 {
extern uint8_t DAT_142ec0b70[];

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
}
}
}

struct ASStringNode_1421659a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManagerOwner_1421659a0 {
    uint8_t unk00[0x40];
    ASStringNode_1421659a0 node;
};

struct TraitsContext_1421659a0 {
    uint8_t unk00[0x208];
    ASStringManagerOwner_1421659a0* owner;
};

struct VMData_1421659a0 {
    uint8_t unk00[0x10];
    TraitsContext_1421659a0* context;
};

struct InstanceExtra_1421659a0 {
    uint8_t unk00[0x80];
    VMData_1421659a0* data;
};

struct ErrorBase_1421659a0 {
    void* vtable;
    uint8_t unk08[0x20];
    InstanceExtra_1421659a0* field28;
    uint8_t unk30[0x10];
    ASStringNode_1421659a0* message;
    ASStringNode_1421659a0* name;
    int ID;
};

extern "C" void AS3_Instance_ctor(ErrorBase_1421659a0* obj, Scaleform::GFx::AS3::InstanceTraits::Traits& t);
extern "C" ASStringNode_1421659a0* GFx_ASStringManager_CreateConstStringNode(ASStringManagerOwner_1421659a0* owner, const char* name, uint64_t length, uint64_t flags);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Error : public ErrorBase_1421659a0 {
public:
    // src: PC_PDB_2019 0x1421659a0
    Error(InstanceTraits::Traits& t, int id);
};

Error::Error(InstanceTraits::Traits& t, int id)
{
    AS3_Instance_ctor(this, t);
    this->vtable = DAT_142ec0b70;

    InstanceExtra_1421659a0* extra = this->field28;
    VMData_1421659a0* data = extra->data;
    TraitsContext_1421659a0* context = data->context;
    ASStringManagerOwner_1421659a0* owner = context->owner;

    ASStringNode_1421659a0* node = (ASStringNode_1421659a0*)((uint8_t*)owner + 0x40);
    this->message = node;
    ++node->refCount;

    extra = this->field28;
    data = extra->data;
    context = data->context;
    owner = context->owner;

    this->name = GFx_ASStringManager_CreateConstStringNode(owner, "Error", 5, 0);
    ++this->name->refCount;
    this->ID = id;
}

}
}
}
}
}
}   // namespace f4m_1421659a0

// @f4 0x142165a50
// Scaleform::GFx::AS3::ClassTraits::Function::Function   as3_obj_function.cpp:969
namespace f4m_142165a60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;

struct Object
{
    void* m0;
    uint8_t pad8[0x70];
    int m78;
    uint8_t pad7c[0x54];
    Object5* md0;
    Object7* md8;
    Object9* me0;
    Object11* me8;
};

struct Object2
{
    bool pad0[0x30];
    Object3* m30;
};

struct Object3
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf9();
    virtual void vf8();
    virtual Object4* vf10(int, int);
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x18];
    int m20;
    uint8_t pad24[0x54];
    int m78;
    uint8_t pad7c[0x74];
    int mf0;
    uint8_t padf4[0x4];
    void* mf8;
    void* m100;
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x64];
    Object6* m88;
};

struct Object6
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object7
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x64];
    Object8* m88;
};

struct Object8
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object9
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x64];
    Object10* m88;
};

struct Object10
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object11
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x64];
    Object12* m88;
};

struct Object12
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char InstanceTraits_ThunkFunction_f[];
extern unsigned char AS3_fl_FunctionCI[];
extern unsigned char AS3_fl_FunctionCIThunk[];
extern unsigned char DAT_142ebf270[];
extern unsigned char DAT_142ebf2f0[];
extern unsigned char DAT_142ebf370[];
extern unsigned char DAT_142ebf3d0[];
void* InstanceTraits_CTraits_ctor(Object4*, void*, void*);
void* AS3_Class_ctor(Object4*, void*);
void* ClassTraits_Traits_ctor(void*, void*, void*);
void* AS3_Traits_Add2VT(Object4*, void*, void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);
void* ClassTraits_Traits_SetInstanceTraits(void*, Object4*);
void* InstanceTraits_MethodInd_ctor(Object4*, void*);
void* InstanceTraits_Thunk_ctor(Object4*, void*);
void* InstanceTraits_VTableInd_ctor(Object4*, void*);
void* InstanceTraits_Function_RegisterSlots(Object4*);

void* ClassTraits_Function_ctor(Object* apArg1, Object2* apArg2, void* apArg3)
{
    ClassTraits_Traits_ctor(apArg1, apArg2, apArg3);
    apArg1->m0 = DAT_142ebf370;
    (&apArg1->md0)[0] = 0;
    apArg1->md8 = 0;
    apArg1->me0 = 0;
    apArg1->me8 = 0;
    Object3* value2;
    apArg1->m78 = 9;
    value2 = apArg2->m30;
    Object4* result2 = (Object4*)(apArg2->m30->vf10(0x108, 0));
    Object4* value7;
    if (result2 != 0)
    {
        InstanceTraits_CTraits_ctor(result2, apArg2, apArg3);
        result2->m0 = DAT_142ebf2f0;
        (&result2->mf0)[0] = 0;
        result2->mf8 = 0;
        result2->m100 = 0;
        result2->m78 = 9;
        InstanceTraits_Function_RegisterSlots(result2);
        value7 = result2;
    }
    else
    {
        value7 = 0;
    }
    ClassTraits_Traits_SetInstanceTraits(apArg1, value7);
    Object4* result6 = (Object4*)(value2->vf10(0 + 0x50, 0));
    Object4* value12;
    if (result6)
    {
        AS3_Class_ctor(result6, apArg1);
        result6->m0 = DAT_142ebf3d0;
        value12 = result6;
    }
    else
    {
        value12 = 0;
    }
    Object4* result8 = (Object4*)(apArg2->m30->vf10(0xf0, 0));
    void* value16;
    if (result8 != 0)
    {
        void* result9 = InstanceTraits_Thunk_ctor(result8, apArg2);
        value16 = result9;
    }
    else
    {
        value16 = 0;
    }
    if ((void*)value16 != (void*)apArg1->md0)
    {
        if (apArg1->md0 != 0)
        {
            if ((((unsigned __int64)apArg1->md0) & 1) != 0)
            {
                apArg1->md0 = (Object5*)((uint8_t*)apArg1->md0 - 1);
            }
            else
            {
                if ((apArg1->md0->m20 & 0x3fffff) != 0)
                {
                    void* value18 = apArg1->md0;
                    apArg1->md0->m20 = apArg1->md0->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value18);
                }
            }
        }
        apArg1->md0 = (Object5*)value16;
    }
    if (value12 != 0)
    {
        value12->m20 = (value12->m20 + 1) & 0x8fbfffff;
    }
    void* value28 = apArg1->md0;
    if ((void*)value12 != (void*)apArg1->md0->m88)
    {
        Object5* value27 = apArg1->md0;
        if (apArg1->md0->m88 != 0)
        {
            void* value26;
            if (0 != (((unsigned __int64)apArg1->md0->m88) & 1))
            {
                void* value20 = apArg1->md0;
                apArg1->md0->m88 = (Object6*)((uint8_t*)apArg1->md0->m88 - 1);
                value26 = value20;
            }
            else
            {
                void* value25 = apArg1->md0;
                if ((0x3fffff & apArg1->md0->m88->m20) != 0)
                {
                    void* value22 = apArg1->md0;
                    void* value23 = apArg1->md0->m88;
                    apArg1->md0->m88->m20 = apArg1->md0->m88->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value23);
                    value25 = value22;
                }
                value26 = value25;
            }
            value27 = (Object5*)value26;
        }
        value27->m88 = (Object6*)value12;
        value28 = value27;
    }
    Object4* result12 = (Object4*)(apArg2->m30->vf10(0xf0, 0));
    Object4* value33;
    if (result12 != 0)
    {
        InstanceTraits_CTraits_ctor(result12, apArg2, AS3_fl_FunctionCIThunk);
        result12->m0 = DAT_142ebf270;
        result12->m78 = 9;
        AS3_Traits_Add2VT(result12, AS3_fl_FunctionCI, InstanceTraits_ThunkFunction_f);
        value33 = result12;
    }
    else
    {
        value33 = 0;
    }
    if ((void*)value33 != (void*)apArg1->md8)
    {
        if (apArg1->md8 != 0)
        {
            if ((((unsigned __int64)apArg1->md8) & 1) != 0)
            {
                apArg1->md8 = (Object7*)((uint8_t*)apArg1->md8 - 1);
            }
            else
            {
                if ((apArg1->md8->m20 & 0x3fffff) != 0)
                {
                    void* value35 = apArg1->md8;
                    auto t1 = apArg1->md8->m20;
                    apArg1->md8->m20 = t1 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value35);
                }
            }
        }
        apArg1->md8 = (Object7*)value33;
    }
    if (value12 != 0)
    {
        value12->m20 = (value12->m20 + 1) & 0x8fbfffff;
    }
    void* value45 = apArg1->md8;
    if ((void*)value12 != (void*)apArg1->md8->m88)
    {
        Object7* value44 = apArg1->md8;
        if (apArg1->md8->m88 != 0)
        {
            void* value43;
            if ((((unsigned __int64)apArg1->md8->m88) & 1) != 0)
            {
                void* value37 = apArg1->md8;
                apArg1->md8->m88 = (Object8*)((uint8_t*)apArg1->md8->m88 - 1);
                value43 = value37;
            }
            else
            {
                void* value42 = apArg1->md8;
                if ((apArg1->md8->m88->m20 & 0x3fffff) != 0)
                {
                    void* value40 = apArg1->md8->m88;
                    void* value39 = apArg1->md8;
                    apArg1->md8->m88->m20 = apArg1->md8->m88->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value40);
                    value42 = value39;
                }
                value43 = value42;
            }
            value44 = (Object7*)value43;
        }
        value44->m88 = (Object8*)value12;
        value45 = value44;
    }
    Object4* __restrict result17 = (Object4*)(apArg2->m30->vf10(0xf0, 0));
    void* value49;
    if (result17 != 0)
    {
        value49 = (InstanceTraits_MethodInd_ctor(result17, apArg2));
    }
    else
    {
        value49 = 0;
    }
    if ((void*)value49 != (void*)apArg1->me0)
    {
        if (apArg1->me0 != 0)
        {
            if ((((unsigned __int64)apArg1->me0) & 1) != 0)
            {
                apArg1->me0 = (Object9*)((uint8_t*)apArg1->me0 - 1);
            }
            else
            {
                if ((apArg1->me0->m20 & 0x3fffff) != 0)
                {
                    void* value51 = apArg1->me0;
                    apArg1->me0->m20 = apArg1->me0->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value51);
                }
            }
        }
        apArg1->me0 = (Object9*)value49;
    }
    if (value12 != 0)
    {
        value12->m20 = (value12->m20 + 1) & 0x8fbfffff;
    }
    void* value61 = apArg1->me0;
    if ((void*)value12 != (void*)apArg1->me0->m88)
    {
        Object9* __restrict value60 = apArg1->me0;
        if (apArg1->me0->m88 != 0)
        {
            void* value59;
            if ((((unsigned __int64)apArg1->me0->m88) & 1) != 0)
            {
                void* value53 = apArg1->me0;
                apArg1->me0->m88 = (Object10*)((uint8_t*)apArg1->me0->m88 - 1);
                value59 = value53;
            }
            else
            {
                void* value58 = apArg1->me0;
                if ((apArg1->me0->m88->m20 & 0x3fffff) != 0)
                {
                    void* value55 = apArg1->me0;
                    void* value56 = apArg1->me0->m88;
                    apArg1->me0->m88->m20 = apArg1->me0->m88->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value56);
                    value58 = value55;
                }
                value59 = value58;
            }
            value60 = (Object9*)value59;
        }
        value60->m88 = (Object10*)value12;
        value61 = value60;
    }
    Object4* result21 = (Object4*)(apArg2->m30->vf10(0xf0, 0));
    void* value64;
    if (result21 != 0)
    {
        value64 = InstanceTraits_VTableInd_ctor(result21, apArg2);
    }
    else
    {
        value64 = 0;
    }
    if ((void*)value64 != (void*)apArg1->me8)
    {
        if (apArg1->me8 != 0)
        {
            if ((((unsigned __int64)apArg1->me8) & 1) != 0)
            {
                apArg1->me8 = (Object11*)((uint8_t*)apArg1->me8 - 1);
            }
            else
            {
                if ((apArg1->me8->m20 & 0x3fffff) != 0)
                {
                    void* value66 = apArg1->me8;
                    apArg1->me8->m20 = apArg1->me8->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value66);
                }
            }
        }
        apArg1->me8 = (Object11*)value64;
    }
    if (value12 != 0)
    {
        value12->m20 = (value12->m20 + 1) & 0x8fbfffff;
    }
    void* value76 = apArg1->me8;
    if ((void*)value12 != (void*)apArg1->me8->m88)
    {
        Object11* value75 = apArg1->me8;
        if (apArg1->me8->m88 != 0)
        {
            void* value74;
            if ((((unsigned __int64)apArg1->me8->m88) & 1) != 0)
            {
                void* value68 = apArg1->me8;
                apArg1->me8->m88 = (Object12*)((uint8_t*)apArg1->me8->m88 - 1);
                value74 = value68;
            }
            else
            {
                void* value73 = apArg1->me8;
                if ((apArg1->me8->m88->m20 & 0x3fffff) != 0)
                {
                    void* value70 = apArg1->me8;
                    void* value71 = apArg1->me8->m88;
                    apArg1->me8->m88->m20 = apArg1->me8->m88->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value71);
                    value73 = value70;
                }
                value74 = value73;
            }
            value75 = (Object11*)value74;
        }
        value75->m88 = (Object12*)value12;
        value76 = value75;
    }
    return apArg1;
}
}   // namespace f4m_142165a60

// @f4 0x142165eb0
// Scaleform::GFx::AS3::InstanceTraits::Function::Function   as3_obj_function.cpp:767
namespace f4m_142165ec0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
    uint8_t pad7c[0x74];
    int mf0; // +0xf0
    uint8_t padf4[0x4];
    void* mf8; // +0xf8
    void* m100; // +0x100
};

extern unsigned char DAT_142ebf2f0[];
void InstanceTraits_CTraits_ctor(void*);
void InstanceTraits_Function_RegisterSlots(void*);

void* InstanceTraits_Function_ctor(Object* apArg1)
{
    InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = DAT_142ebf2f0;
    apArg1->mf0 = 0;
    apArg1->mf8 = 0;
    apArg1->m100 = 0;
    apArg1->m78 = 9;
    InstanceTraits_Function_RegisterSlots(apArg1);
    return apArg1;
}
}   // namespace f4m_142165ec0

// @f4 0x142165f00
// Scaleform::GFx::AS3::InstanceTraits::Function::Function   as3_obj_function.cpp:747
namespace f4m_142165f10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    int m20; // +0x20
    uint8_t pad24[0x4];
    Object4* m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
    uint8_t pad7c[0xc];
    unsigned char m88; // +0x88
    uint8_t pad89[0x67];
    int mf0; // +0xf0
    uint8_t padf4[0x4];
    void* mf8; // +0xf8
    void* m100; // +0x100
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x1e8];
    Object5* m1e8; // +0x1e8
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

extern unsigned char DAT_142ebf2f0[];
void InstanceTraits_CTraits_ctor(void*, void*, void*, int);
void* AS3_Traits_GetConstructor(void*);
void AS3_SPtr_SetPtr(void*, void*);
void InstanceTraits_Function_RegisterSlots(void*);

void* InstanceTraits_Function_ctor_2(Object2* apArg1, Object* apArg2, void* apArg3, int apArg4, Object3* apArg5)
{
    InstanceTraits_CTraits_ctor(apArg1, apArg2->m28, apArg3, apArg4);
    apArg1->m0 = DAT_142ebf2f0;
    (&apArg1->mf0)[0] = apArg4;
    apArg1->mf8 = apArg2;
    apArg2->m20 = (apArg2->m20 + 1) & 0x8fbfffff;
    apArg1->m100 = apArg5;
    if (apArg5 != 0)
    {
        apArg5->m20 = (apArg5->m20 + 1) & 0x8fbfffff;
    }
    void* result2 = AS3_Traits_GetConstructor(apArg2->m28->m1e8->mc8);
    AS3_SPtr_SetPtr(&apArg1->m88, result2);
    apArg1->m78 = 9;
    InstanceTraits_Function_RegisterSlots(apArg1);
    return apArg1;
}
}   // namespace f4m_142165f10

// @f4 0x142165fb0
// Scaleform::GFx::AS3::Instances::Function::Function   as3_obj_function.cpp:372
namespace f4m_142165fc0 {
struct Value
{
    uint32_t Flags;
    uint8_t pad4[0x4];
    uint64_t Bonus;
    uint64_t Val1;
    uint64_t Val2;
    __forceinline Value& operator=(const Value& rhs_)
    {
        Flags = rhs_.Flags;
        Bonus = rhs_.Bonus;
        Val1 = rhs_.Val1;
        Val2 = rhs_.Val2;
        memcpy(pad4, rhs_.pad4, sizeof(pad4));
        return *this;
    }
};

struct PageEntry
{
    uint64_t pad0;
    uint64_t m8;
    bool pad10[0x78];
};

struct ArrayPaged
{
    uint64_t NumPages;
    uint64_t Size;
    uint64_t MaxPages;
    void* m18;
    PageEntry** Pages;

    uint64_t GetSize() const { return Size; }
    const PageEntry& Back() const { return Pages[(Size - 1) >> 6][(Size - 1) & 0x3f]; }
};

struct VMAbcFile
{
    uint8_t pad0[0x88];
    Value* m88;
    uint64_t m90;
    uint8_t pad98[0x50];
    ArrayPaged Methods;
};

struct Traits
{
    uint8_t pad0[0x80];
    VMAbcFile* vm;
};

struct ValueArrayDH
{
    Value* Data;
    uint64_t Size;
    uint64_t Capacity;
    void* Heap;
};

struct Function
{
    void* vtable;
    char pad8[0x20];
    Traits* traits;
    uint8_t pad30[0x18];
    ValueArrayDH StoredScopeStack;

    Function* Instances_Function_ctor(Traits& tr, const ValueArrayDH& ss);
};

extern char DAT_142ebeeb0[];
void* Instances_FunctionBase_ctor(void*, void*);
void Scaleform_ArrayDataDH_ctor(void*, const void*);
void Scaleform_ArrayDataBase_ResizeNoConstruct(int64_t*, uint64_t, uint64_t);
extern "C" void AS3_Value_AddRefWeakRef(void*);
extern "C" void AS3_Value_AddRefInternal(void*);

static inline void PushBack(ValueArrayDH& arr, Value* src)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct((int64_t*)&arr, (uint64_t)arr.Heap, arr.Size + 1);
    Value* dst = (&arr.Data)[0] + arr.Size - 0x1;
    if (dst != nullptr)
    {
        (&dst->Flags)[0] = src->Flags;
        dst->Bonus = src->Bonus;
        (&dst->Val1)[0] = (&src->Val1)[0];
        dst->Val2 = src->Val2;
        uint32_t flags = src->Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            if (((uint8_t)(flags >> 9) & 1) != 0)
            {
                AS3_Value_AddRefWeakRef(src);
            }
            else
            {
                AS3_Value_AddRefInternal(src);
            }
        }
    }
}

template<class T> inline T QLoad(const T& v) { return v; }

Function* Function::Instances_Function_ctor(Traits& tr, const ValueArrayDH& ss)
{
    Instances_FunctionBase_ctor(this, &tr);
    ((void**)this)[0] = (void*)&DAT_142ebeeb0;
    Scaleform_ArrayDataDH_ctor(&this->StoredScopeStack, &ss);

    union { VMAbcFile* file; unsigned char pad_1[12]; };
    file = QLoad(this->traits->vm);
    uint64_t n = (&file->m90)[0];
    for (uint64_t i = (file->Methods.GetSize() == 0) ? 0 : file->Methods.Back().m8; i < n; ++i)
    {
        PushBack(this->StoredScopeStack, &file->m88[i]);
    }
    return (Function*)(this);
}
}   // namespace f4m_142165fc0

// @f4 0x1421660f0
// Scaleform::GFx::AS3::Instances::FunctionAOT::FunctionAOT   as3_obj_function.cpp:344
namespace f4m_142166100 {
// An ActionScript 3 value: its kind and flags, then the value itself (Scaleform::GFx::AS3::Value).
struct Value
{
    uint32_t Flags;
    uint8_t pad4[0x4];
    uint64_t Bonus;
    uint64_t Val1;
    uint64_t Val2;
};

// A method body of an ABC file; only the index of its first default value is read here.
struct MethodBodyInfo
{
    uint64_t pad0;
    uint64_t DefaultValueStart;
    uint8_t pad10[0x78];
};

// A paged array of method bodies (64 per page).
struct MethodBodyArray
{
    uint64_t NumPages;
    uint64_t Size;
    uint64_t MaxPages;
    void* pad18;
    MethodBodyInfo** Pages;

    uint64_t GetSize() const { return Size; }
    const MethodBodyInfo& Back() const { return Pages[(Size - 1) >> 6][(Size - 1) & 0x3f]; }
};

struct VMAbcFile
{
    uint8_t pad0[0x88];
    Value* DefaultValues;
    uint64_t NumDefaultValues;
    uint8_t pad98[0x50];
    MethodBodyArray MethodBodies;
};

struct Traits
{
    uint8_t pad0[0x80];
    VMAbcFile* File;
};

// ArrayDH<Value, 2>: data, size, capacity and the heap the data lives in.
struct ValueArrayDH
{
    Value* Data;
    uint64_t Size;
    uint64_t Capacity;
    void* Heap;
};

struct GlobalObject;

struct FunctionAOT
{
    void* vtable;
    char pad8[0x20];
    Traits* pTraits;
    uint8_t pad30[0x18];
    GlobalObject* GO;
    ValueArrayDH StoredScopeStack;

    FunctionAOT* Instances_FunctionAOT_ctor(Traits& t, const ValueArrayDH& ss, GlobalObject& go);
};

// FunctionAOT's vftable
extern char DAT_142ebedf0[];
// FunctionBase::FunctionBase(InstanceTraits::Traits&)
void* Instances_FunctionBase_ctor(void* apThis, Traits* apTraits);
// ArrayDataDH<Value, AllocatorDH<Value, 2>>::ArrayDataDH (copy)
void Scaleform_ArrayDataDH_ctor(void* apThis, const void* apOther);
// ArrayDataBase<Value, AllocatorDH<Value, 2>>::ResizeNoConstruct
void Scaleform_ArrayDataBase_ResizeNoConstruct(ValueArrayDH* apThis, const void* apHeapAddr, uint64_t auiNewSize);
// Value::AddRefWeakRef and Value::AddRefInternal
void AS3_Value_AddRefWeakRef(const Value* apValue);
void AS3_Value_AddRefInternal(const Value* apValue);

// Appends a copy of the value, taking a reference to its object (a weak one when the value is weak).
static inline void PushBack(ValueArrayDH& arArray, const Value* apSrc)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct(&arArray, arArray.Heap, arArray.Size + 1);
    Value* pDst = arArray.Data + arArray.Size - 1;
    if (pDst)
    {
        pDst->Flags = apSrc->Flags;
        pDst->Bonus = apSrc->Bonus;
        pDst->Val1 = apSrc->Val1;
        pDst->Val2 = apSrc->Val2;
        uint32_t uiFlags = apSrc->Flags;
        if ((int)(uiFlags & 0x1f) > 9)
        {
            if (((uint8_t)(uiFlags >> 9) & 1) != 0)
                AS3_Value_AddRefWeakRef(apSrc);
            else
                AS3_Value_AddRefInternal(apSrc);
        }
    }
}

// src: PC_PDB_2019 0x142166100 (Scaleform::GFx::AS3::Instances::FunctionAOT::FunctionAOT)
// Builds the function on its traits, keeps the global object and the scope stack, then appends the file's default
// values from the last method body's first one onwards to the stored scope stack.
FunctionAOT* FunctionAOT::Instances_FunctionAOT_ctor(Traits& t, const ValueArrayDH& ss, GlobalObject& go)
{
    Instances_FunctionBase_ctor(this, &t);
    vtable = DAT_142ebedf0;
    GO = &go;
    Scaleform_ArrayDataDH_ctor(&StoredScopeStack, &ss);

    VMAbcFile* pFile = pTraits->File;
    uint64_t uiNum = pFile->NumDefaultValues;
    for (uint64_t i = (pFile->MethodBodies.GetSize() == 0) ? 0 : pFile->MethodBodies.Back().DefaultValueStart; i < uiNum; ++i)
        PushBack(StoredScopeStack, &pFile->DefaultValues[i]);
    return this;
}
}   // namespace f4m_142166100

// @f4 0x142166230
// Scaleform::GFx::AS3::Instances::FunctionBase::FunctionBase   as3_obj_function.cpp:132
namespace f4m_142166240 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void** vtable;
    uint8_t pad8[0x20];
    Object5* m28;
    uint8_t pad30[0x10];
    Object4* m40;
};

struct Object5
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

extern "C" void* DAT_142ebed30[];

extern "C" void AS3_Instance_ctor(void*);
Object3* AS3_VM_MakeObject(void*, void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*);

Object* Instances_FunctionBase_ctor(Object* apArg1)
{
    __int64 tmp;
    AS3_Instance_ctor(apArg1);
    {
        Object*& apArg1_in1 = apArg1;
        (&apArg1_in1->vtable)[0] = DAT_142ebed30;
        (&apArg1_in1->m40)[0] = 0;
    }
    Object5* t = (&apArg1->m28)[0];
    void* vm = (&t->m80)[0];
    Object3* result = AS3_VM_MakeObject(vm, &tmp);
    void* value10 = result->m0;
    if ((void*)result->m0 != (void*)apArg1->m40)
    {
        void* value9 = result->m0;
        if (apArg1->m40 != 0)
        {
            void* value8;
            if ((((unsigned __int64)apArg1->m40) & 1) != 0)
            {
                void* value3 = result->m0;
                (&apArg1->m40)[0] = (Object4*)((uint8_t*)apArg1->m40 - 1);
                value8 = value3;
            }
            else
            {
                void* value7 = (&result->m0)[0];
                if (((&apArg1->m40->m20)[0] & 0x3fffff) != 0)
                {
                    void* value5 = (&result->m0)[0];
                    void* value4 = (&apArg1->m40)[0];
                    value7 = value5;
                    (&apArg1->m40->m20)[0] = (&apArg1->m40->m20)[0] - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value4);
                }
                value8 = value7;
            }
            value9 = value8;
        }
        (&apArg1->m40)[0] = (Object4*)value9;
        value10 = value9;
    }
    return apArg1;
}
}   // namespace f4m_142166240

// @f4 0x1421662c0
// Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObject::GlobalObject   as3_obj_global.cpp:1119
namespace f4m_1421662d0 {
extern uint8_t fl_GlobalObject_CInfo;
extern uint8_t DAT_142ec2ef0;

void InstanceTraits_CTraits_ctor(void* self, void* arg, void* vtable);
void* AS3_Traits_GetConstructor(void* arg);
void AS3_SPtr_SetPtr(void* self, void* arg);
void Scaleform_ArrayDataBase_ResizeNoConstruct(void* self, void* arg, int flag);

struct Source_1421662d0
{
    uint8_t pad[0x1d8];
    void* unk1d8;
};

struct Sub_1421662d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct Target_1421662d0
{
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
    Sub_1421662d0 unk88;
    Sub_1421662d0 unka8;
};

Target_1421662d0* fl_GlobalObject_ctor(Target_1421662d0* self, Source_1421662d0* source)
{
    InstanceTraits_CTraits_ctor(self, source, &fl_GlobalObject_CInfo);
    *(void**)self = &DAT_142ec2ef0;
    void* inner = *(void**)((uint8_t*)source->unk1d8 + 0xc8);
    void* result = AS3_Traits_GetConstructor(inner);
    AS3_SPtr_SetPtr(&self->unk88, result);
    Sub_1421662d0* sub = &self->unka8;
    void* field = sub->unk18;
    Scaleform_ArrayDataBase_ResizeNoConstruct(sub, field, 0);
    return self;
}
}   // namespace f4m_1421662d0

// @f4 0x142166360
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::GlobalObjectCPP   as3_obj_global.cpp:334
#pragma push_macro("NUMBER_OF")
namespace f4m_142166370 {
#define NUMBER_OF(a) (sizeof(a) / sizeof((a)[0]))

namespace Scaleform
{
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

// The growth policy of Scaleform's arrays: it holds the capacity.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

    UPInt Capacity;
};

// An array allocated in the local heap of its owner.
template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH
{
public:
    ArrayLH() : Data(0), Size(0) {}

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace GFx
{
// Number constants of the ActionScript runtime.
class NumberUtil
{
public:
    static double POSITIVE_INFINITY();
    static double GFx_NumberUtil_NEGATIVE_INFINITY();   // NEGATIVE_INFINITY
    static double GFx_NumberUtil_NaN();   // NaN
};

namespace AS3
{
class Class;
class Traits;
class VM;

namespace InstanceTraits
{
class Traits;
}

namespace Instances
{
namespace fl
{
class GlobalObjectCPP;
class Namespace;
}
}

// A strong pointer to a garbage-collected object.
template <class T>
class SPtr
{
public:
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

// A value of the ActionScript virtual machine (undefined when default-constructed).
class Value
{
public:
    Value() : Flags(0) { Bonus.pWeakProxy = 0; }

    UInt32 Flags;
    union
    {
        void* pWeakProxy;
    } Bonus;
    union
    {
        double VNumber;
        void* VObj;
        struct
        {
            void* p1;
            void* p2;
        } VS;
    } value;
};

// The static description of a built-in type.
struct TypeInfo
{
    enum
    {
        CompileTime = 0x01
    };

    UInt32 Flags;
    UInt16 InstanceSize;
    UInt16 ClassMethodNum;
    UInt16 ClassMemberNum;
    UInt16 InstanceMethodNum;
    UInt16 InstanceMemberNum;
    const char* Name;
    const char* PkgName;
    const TypeInfo* Parent;
    const TypeInfo** Implements;
};

// A native method: its thunk, result type, name and namespace.
struct ThunkInfo
{
    void* Method;
    const TypeInfo** ResultType;
    const char* Name;
    const char* NamespaceName;
    UPInt ArgInfo;
    UPInt Reserved;
};

// A native data member: its name, namespace and its offset and kind.
struct MemberInfo
{
    const char* Name;
    const char* NamespaceName;
    UInt32 OffsetAndKind;
};

// The registration record of a built-in class.
struct ClassInfo
{
    const TypeInfo* Type;
    void* Factory;
    const ThunkInfo* ClassMethod;
    const MemberInfo* ClassMember;
    const ThunkInfo* InstanceMethod;
    const MemberInfo* InstanceMember;
};

// The slots and virtual table of a type.
class Traits
{
    friend class Instances::fl::GlobalObjectCPP;

public:
    virtual ~Traits();

    void AddSlot(const MemberInfo& mi);
    Class& AS3_Traits_GetConstructor() const;   // GetConstructor

protected:
    void Add2VT(const ClassInfo& ci, const ThunkInfo& func);

    char cData08[0x80];
    SPtr<Class> pConstructor;
    char cData90[0x38];
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{
public:
    SPtr<Instances::fl::Namespace> Ns;
};
}

namespace ClassTraits
{
class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

    SPtr<InstanceTraits::Traits> ITraits;
};
}

// An ActionScript object.
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

protected:
    const void* pVTable;   // its virtual functions are not declared here (see GlobalObject)
    char cGCData08[0x20];
    SPtr<Traits> pTraits;
    char cDynAttrs30[0x10];
};

class Instance : public Object
{
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object
{
};

namespace Classes
{
namespace fl
{
class uint : public Class
{
};

class String : public Class
{
};
}
}

// E4X support: XML and XMLList exist only when it is enabled.
class XMLSupport
{
public:
    bool IsEnabled() const { return Enabled; }

    virtual ~XMLSupport();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual InstanceTraits::Traits* GetITraitsXML() const;
    virtual void Unk0C();
    virtual InstanceTraits::Traits* GetITraitsXMLList() const;

    char cData08[0x20];
    bool Enabled;
};

// The ActionScript 3 virtual machine: its built-in class traits.
class VM
{
public:
    virtual ~VM();

    XMLSupport& GetXMLSupport() const { return *XMLSupport_; }

    Class& GetClassClass() const { return TraitsClassClass->GetInstanceTraits().AS3_Traits_GetConstructor(); }
    Class& GetClassObject() const { return TraitsObject->GetInstanceTraits().AS3_Traits_GetConstructor(); }
    Class& GetClassNamespace() const { return TraitsNamespace->GetInstanceTraits().AS3_Traits_GetConstructor(); }
    Class& GetClassFunction() const { return TraitsFunction->GetInstanceTraits().AS3_Traits_GetConstructor(); }
    Class& AS3_VM_GetClassBoolean() const;   // GetClassBoolean
    Class& AS3_VM_GetClassNumber() const;   // GetClassNumber
    Class& AS3_VM_GetClassSInt() const;   // GetClassSInt
    Classes::fl::uint& GetClassUInt() const;
    Classes::fl::String& GetClassString() const;
    Class& AS3_VM_GetClassArray() const;   // GetClassArray
    Class& AS3_VM_GetClassQName() const;   // GetClassQName

    char cData08[0x30];
    SPtr<XMLSupport> XMLSupport_;
    char cData40[0x190];
    SPtr<ClassTraits::Traits> TraitsClassClass;
    SPtr<ClassTraits::Traits> TraitsObject;
    SPtr<ClassTraits::Traits> TraitsNamespace;
    SPtr<ClassTraits::Traits> TraitsFunction;
};

namespace Instances
{
namespace fl
{
// A hash of class registrations keyed by constant strings.
template <class T>
class ConstStringHash
{
public:
    ConstStringHash() : pTable(0) {}

    void* pTable;
};

// The base of the global objects (the C++ one below and those of loaded scripts).
class GlobalObject : public Instance
{
public:
    // Q14: the shared symbol map has no name for the virtual table of GlobalObjectCPP, so the derived constructor
    // passes it by address and it is stored here, where the compiler would store it.
    GlobalObject(InstanceTraits::Traits& t, const void* apVTable) : Instance(t) { pVTable = apVTable; }
};

// The global object of the ActionScript 3 runtime: the top-level classes, functions and constants.
class GlobalObjectCPP : public GlobalObject
{
public:
    GlobalObjectCPP(VM& vm, InstanceTraits::Traits& t);

    void AddFixedSlot(Class& c);
    void RegisterClassInfoTable(const ClassInfo* table[]);

    ConstStringHash<const ClassInfo*> CIRegistrationHash;
    const double PositiveInfinity;
    const double NegativeInfinity;
    const double NaN;
    const Value Undefined;   // "undefined" in the original source
    const unsigned long HIDE_NSURI_METHODS;
    const unsigned long INCLUDE_BASES;
    const unsigned long INCLUDE_INTERFACES;
    const unsigned long INCLUDE_VARIABLES;
    const unsigned long INCLUDE_ACCESSORS;
    const unsigned long INCLUDE_METHODS;
    const unsigned long INCLUDE_METADATA;
    const unsigned long INCLUDE_CONSTRUCTOR;
    const unsigned long INCLUDE_TRAITS;
    const unsigned long USE_ITRAITS;
    const unsigned long HIDE_OBJECT;
    const unsigned long FLASH10_FLAGS;
    ArrayLH<Value> Values;
    ArrayLH<SPtr<ClassTraits::Traits> > CTraits;
};
}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern const void* const DAT_142ec2e40[];  // the virtual table of GlobalObjectCPP
extern const ClassInfo* AS3_Classes_ClassRegistrationTable[];   // the built-in class registrations
extern const ThunkInfo f_f[13];  // the top-level functions
extern const ThunkInfo f_2[3];   // flash.net
extern const ThunkInfo f_3[1];   // flash.system
extern const ThunkInfo f_4[11];  // flash.utils
extern const MemberInfo fl_GlobalObjectCPP_mi[16]; // the global constants
extern const ThunkInfo f_5[3];   // avmplus

// src: PC_PDB_2019 0x142166370
Instances::fl::GlobalObjectCPP::GlobalObjectCPP(VM& vm, InstanceTraits::Traits& t)
    : GlobalObject(t, DAT_142ec2e40),
      PositiveInfinity(NumberUtil::POSITIVE_INFINITY()),
      NegativeInfinity(NumberUtil::GFx_NumberUtil_NEGATIVE_INFINITY()),
      NaN(NumberUtil::GFx_NumberUtil_NaN()),
      HIDE_NSURI_METHODS(0x0001),
      INCLUDE_BASES(0x0002),
      INCLUDE_INTERFACES(0x0004),
      INCLUDE_VARIABLES(0x0008),
      INCLUDE_ACCESSORS(0x0010),
      INCLUDE_METHODS(0x0020),
      INCLUDE_METADATA(0x0040),
      INCLUDE_CONSTRUCTOR(0x0080),
      INCLUDE_TRAITS(0x0100),
      USE_ITRAITS(0x0200),
      HIDE_OBJECT(0x0400),
      FLASH10_FLAGS(0x05FF)
{
    RegisterClassInfoTable(AS3_Classes_ClassRegistrationTable);

    // The top-level classes, in slot order.
    AddFixedSlot(vm.GetClassObject());
    AddFixedSlot(vm.GetClassClass());
    AddFixedSlot(vm.GetClassNamespace());
    AddFixedSlot(vm.GetClassFunction());
    AddFixedSlot(vm.AS3_VM_GetClassBoolean());
    AddFixedSlot(vm.AS3_VM_GetClassNumber());
    AddFixedSlot(vm.AS3_VM_GetClassSInt());
    AddFixedSlot(vm.GetClassUInt());
    AddFixedSlot(vm.GetClassString());
    AddFixedSlot(vm.AS3_VM_GetClassArray());
    AddFixedSlot(vm.AS3_VM_GetClassQName());

    XMLSupport& xmls = vm.GetXMLSupport();
    if (xmls.IsEnabled())
    {
        AddFixedSlot(xmls.GetITraitsXML()->AS3_Traits_GetConstructor());
        AddFixedSlot(xmls.GetITraitsXMLList()->AS3_Traits_GetConstructor());
    }

    // The top-level functions and those of the flash.net, flash.system, flash.utils and avmplus packages; the
    // constants are slots of the global object's traits.
    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(f_f); ++i)
            GetTraits().Add2VT(CInfo, f_f[i]);
    }
    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "flash.net", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(f_2); ++i)
            GetTraits().Add2VT(CInfo, f_2[i]);
    }
    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "flash.system", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(f_3); ++i)
            GetTraits().Add2VT(CInfo, f_3[i]);
    }
    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "flash.utils", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(f_4); ++i)
            GetTraits().Add2VT(CInfo, f_4[i]);
    }

    for (UPInt i = 0; i < NUMBER_OF(fl_GlobalObjectCPP_mi); ++i)
        t.AddSlot(fl_GlobalObjectCPP_mi[i]);

    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "avmplus", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(f_5); ++i)
            GetTraits().Add2VT(CInfo, f_5[i]);
    }
}
}   // namespace f4m_142166370
#pragma pop_macro("NUMBER_OF")

// @f4 0x142166820
// Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObjectScript::GlobalObjectScript   as3_obj_global.cpp:1156
namespace f4m_142166830 {
extern char fl_GlobalObject_CInfo[];
extern char DAT_142ec2ef0[];
extern char DAT_142ec2f70[];

struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x80];
    uint8_t m88;
    uint8_t pad89[0x1f];
    uint8_t ma8;
    uint8_t pada9[0x47];
    void* mf0;
    void* mf8;
};

struct Object2
{
    uint8_t pad0[0x1d8];
    Object3* m1d8;
};

struct Object3
{
    uint8_t pad0[0xc8];
    void* mc8;
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20;
};

void* InstanceTraits_CTraits_ctor(void*, void*, void*, void*);
void* AS3_Traits_AddSlots(void*, void*, void*, void*, int);
void* AS3_Traits_GetConstructor(void*);
void* Scaleform_ArrayDataBase_ResizeNoConstruct(Object4*, void*, int);
void* AS3_SPtr_SetPtr(void*, void*);

extern "C" void* fl_GlobalObjectScript_ctor(Object* apArg1, Object5* apArg2, Object2* apArg3, void* apArg4)
{
    __int64 tmp;
    InstanceTraits_CTraits_ctor(apArg1, apArg3, fl_GlobalObject_CInfo, apArg4);
    apArg1->m0 = DAT_142ec2ef0;
    uintptr_t traitsAddr = (uintptr_t)apArg3->m1d8;
    void* classPtr = *(void**)((uint8_t*)traitsAddr + 0xc8);
    void* result2 = AS3_Traits_GetConstructor(classPtr);
    AS3_SPtr_SetPtr(&apArg1->m88, result2);
    Object4* sub = (Object4*)&apArg1->ma8;
    Scaleform_ArrayDataBase_ResizeNoConstruct(sub, sub->m18, 0);
    apArg1->m0 = DAT_142ec2f70;
    (&apArg1->mf0)[0] = apArg2;
    if (apArg2 != 0)
        apArg2->m20 = (apArg2->m20 + 1) & 0x8fbfffff;
    apArg1->mf8 = apArg4;
    AS3_Traits_AddSlots(apArg1, &tmp, apArg4, apArg2, 0x48);
    return apArg1;
}
}   // namespace f4m_142166830

// @f4 0x142166a80
// Scaleform::GFx::AS3::InstanceTraits::MethodInd::MethodInd   as3_obj_function.cpp:597
namespace f4m_142166a90 {
extern uint8_t AS3_fl_FunctionCI[];
extern uint8_t AS3_fl_FunctionCICpp[];
extern uint8_t DAT_142ebf170[];
extern uint8_t InstanceTraits_MethodInd_f[];
extern void InstanceTraits_CTraits_ctor(uint64_t, uint64_t, uint64_t);
extern void AS3_Traits_Add2VT(uint64_t, uint64_t, uint64_t);

uint64_t * InstanceTraits_MethodInd_ctor(uint64_t *argument1,uint64_t argument2)
{
  uint8_t **value1;
  int64_t value2;

  InstanceTraits_CTraits_ctor((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(AS3_fl_FunctionCICpp));
  *(uint32_t *)(argument1 + 0xf) = 9;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebf170);
  value1 = (uint8_t **)InstanceTraits_MethodInd_f;
  value2 = 3;
  do {
    AS3_Traits_Add2VT((uint64_t)(argument1), (uint64_t)(AS3_fl_FunctionCI), (uint64_t)(value1));
    value1 = value1 + 6;
    value2 = value2 + -1;
  } while (value2 != 0);
  return argument1;
}
}   // namespace f4m_142166a90

// @f4 0x142166f60
// Scaleform::GFx::AS3::Instances::fl::Date::Parser::Parser   as3_obj_date.cpp:1117
namespace f4m_142166f70 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{
class Date
{
  public:
    // src: PC_PDB_2019 Scaleform::GFx::AS3::Instances::fl::Date::Parser
    struct Parser
    {
        Parser(const char *str);
        bool Valid, HasYear, HasMonth, HasDay, HasTime, HasTZA;
        int Month, Day, Year, DayOfWeek, TZA, Hour, Minute, Sec;

      private:
        // Token values follow the date keyword interpreter.
        enum StringType
        {
            Unknown,
            MonthName,
            WeekdayName,
            GMT,
            UTC,
            AM,
            PM
        };
        static StringType interpretDateString(const char *, __int64, int *);
        static bool isDigit(char character)
        {
            return character >= '0' && character <= '9';
        }
        static const char *skipDelimiters(const char *str)
        {
            char character = *str;
            while (character && (character <= ' ' || character == ',' || (character == '-' && !isDigit(str[1]))))
                character = *++str;
            return str;
        }
        static const char *parseInteger(const char *str, int &value)
        {
            value = 0;
            while (*str >= '0' && *str <= '9')
            {
                value = value * 10 + *str - '0';
                ++str;
            }
            return str;
        }
    };
};

static_assert(sizeof(Date::Parser) == 40, "date parser");
static_assert(offsetof(Date::Parser, Valid) == 0, "Valid");
static_assert(offsetof(Date::Parser, HasYear) == 1, "HasYear");
static_assert(offsetof(Date::Parser, HasMonth) == 2, "HasMonth");
static_assert(offsetof(Date::Parser, HasDay) == 3, "HasDay");
static_assert(offsetof(Date::Parser, HasTime) == 4, "HasTime");
static_assert(offsetof(Date::Parser, HasTZA) == 5, "HasTZA");
static_assert(offsetof(Date::Parser, Month) == 8, "Month");
static_assert(offsetof(Date::Parser, Day) == 12, "Day");
static_assert(offsetof(Date::Parser, Year) == 16, "Year");
static_assert(offsetof(Date::Parser, DayOfWeek) == 20, "DayOfWeek");
static_assert(offsetof(Date::Parser, TZA) == 24, "TZA");
static_assert(offsetof(Date::Parser, Hour) == 28, "Hour");
static_assert(offsetof(Date::Parser, Minute) == 32, "Minute");
static_assert(offsetof(Date::Parser, Sec) == 36, "Sec");

// src: PC_PDB_2019 0x142166f70
Date::Parser::Parser(const char *str)
    : Valid(true), HasYear(false), HasMonth(false), HasDay(false), HasTime(false), HasTZA(false), Month(-1), Day(-1),
      Year(-1), DayOfWeek(-1), TZA(0), Hour(0), Minute(0), Sec(0)
{
    int val;
    while (*str)
    {
        str = skipDelimiters(str);
        if (!*str)
            break;
        if (*str == '-')
        {
            if (HasYear)
            {
                Valid = false;
                return;
            }
            str = parseInteger(str, Year);
            Year = -Year;
            HasYear = true;
            ++str;
        }
        else if (isDigit(*str))
        {
            str = parseInteger(str, val);
            str = skipDelimiters(str);
            if (*str == ':')
            {
                if (HasTime)
                {
                    Valid = false;
                    return;
                }
                HasTime = true;
                Hour = val;
                ++str;
                str = skipDelimiters(str);
                if (isDigit(*str))
                {
                    str = parseInteger(str, Minute);
                    if (*str == ':')
                    {
                        ++str;
                        str = skipDelimiters(str);
                        if (isDigit(*str))
                            str = parseInteger(str, Sec);
                    }
                }
            }
            else if (*str == '/')
            {
                if (HasYear)
                {
                    Valid = false;
                    return;
                }
                Month = val - 1;
                ++str;
                str = skipDelimiters(str);
                if (!isDigit(*str))
                {
                    Valid = false;
                    return;
                }
                str = parseInteger(str, Day);
                str = skipDelimiters(str);
                if (*str != '/')
                {
                    Valid = false;
                    return;
                }
                ++str;
                str = skipDelimiters(str);
                if (!isDigit(*str))
                {
                    Valid = false;
                    return;
                }
                str = parseInteger(str, Year);
                HasYear = HasMonth = HasDay = true;
            }
            else
            {
                if (!HasDay)
                {
                    if (val > 31)
                    {
                        if (!HasYear)
                        {
                            HasYear = true;
                            Year = val;
                        }
                        else
                        {
                            Valid = false;
                            return;
                        }
                    }
                    else
                    {
                        HasDay = true;
                        Day = val;
                    }
                }
                else
                {
                    if (!HasYear)
                    {
                        HasYear = true;
                        Year = val;
                    }
                    else
                    {
                        Valid = false;
                        return;
                    }
                }
            }
        }
        else
        {
            const char *end = str;
            while (*end > ' ' && *end != ',' && *end != '-')
                ++end;
            StringType type = interpretDateString(str, end - str, &val);
            int sign = 1;
            str = end;
            switch (type)
            {
            case Unknown:
                Valid = false;
                return;
            case MonthName:
                if (HasMonth)
                {
                    Valid = false;
                    return;
                }
                HasMonth = true;
                Month = val;
                break;
            case WeekdayName:
                if (DayOfWeek != -1)
                {
                    Valid = false;
                    return;
                }
                DayOfWeek = val;
                break;
            case GMT: {
                if (HasTZA)
                {
                    Valid = false;
                    return;
                }
                if (*str != '+' && *str != '-')
                {
                    Valid = false;
                    return;
                }
                if (*str == '-')
                    sign = -1;
                ++str;
                if (*str < '0' || *str > '9')
                {
                    Valid = false;
                    return;
                }
                str = parseInteger(str, val);
                HasTZA = true;
                TZA = (val / 100 * 60 + val % 100) * sign * 60000;
                break;
            }
            case UTC:
                if (HasTZA)
                {
                    Valid = false;
                    return;
                }
                HasTZA = true;
                break;
            case PM:
                if (!HasTime || Hour > 12)
                {
                    Valid = false;
                    return;
                }
                if (Hour != 12)
                    Hour += 12;
                break;
            case AM:
                if (!HasTime || Hour > 12)
                {
                    Valid = false;
                    return;
                }
                if (Hour == 12)
                    Hour = 0;
                break;
            }
        }
    }
    if (!HasYear || !HasMonth || !HasDay)
        Valid = false;
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142166f70

// @f4 0x1421678e0
// Scaleform::GFx::AS3::InstanceTraits::Thunk::Thunk   as3_obj_function.cpp:545
namespace f4m_1421678f0 {
extern uint8_t AS3_fl_FunctionCI[];
extern uint8_t AS3_fl_FunctionCICpp[];
extern uint8_t DAT_142ebf0f0[];
extern uint8_t InstanceTraits_Thunk_f[];
extern void InstanceTraits_CTraits_ctor(uint64_t, uint64_t, uint64_t);
extern void AS3_Traits_Add2VT(uint64_t, uint64_t, uint64_t);

uint64_t * InstanceTraits_Thunk_ctor(uint64_t *argument1,uint64_t argument2)
{
  uint8_t **value1;
  int64_t value2;

  InstanceTraits_CTraits_ctor((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(AS3_fl_FunctionCICpp));
  *(uint32_t *)(argument1 + 0xf) = 9;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebf0f0);
  value1 = (uint8_t **)InstanceTraits_Thunk_f;
  value2 = 3;
  do {
    AS3_Traits_Add2VT((uint64_t)(argument1), (uint64_t)(AS3_fl_FunctionCI), (uint64_t)(value1));
    value1 = value1 + 6;
    value2 = value2 + -1;
  } while (value2 != 0);
  return argument1;
}
}   // namespace f4m_1421678f0

// @f4 0x142167950
// Scaleform::GFx::AS3::InstanceTraits::ThunkFunction::ThunkFunction   as3_obj_function.cpp:702
namespace f4m_142167960 {
extern uint8_t InstanceTraits_ThunkFunction_f[];
extern uint8_t AS3_fl_FunctionCI[];
extern uint8_t AS3_fl_FunctionCIThunk[];
extern uint8_t DAT_142ebf270[];
extern void InstanceTraits_CTraits_ctor(uint64_t, uint64_t, uint64_t);
extern void AS3_Traits_Add2VT(uint64_t, uint64_t, uint64_t);

uint64_t * InstanceTraits_ThunkFunction_ctor(uint64_t *argument1,uint64_t argument2)
{
  InstanceTraits_CTraits_ctor((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(AS3_fl_FunctionCIThunk));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebf270);
  *(uint32_t *)(argument1 + 0xf) = 9;
  AS3_Traits_Add2VT((uint64_t)(argument1), (uint64_t)(AS3_fl_FunctionCI), (uint64_t)(InstanceTraits_ThunkFunction_f));
  return argument1;
}
}   // namespace f4m_142167960

// @f4 0x1421679e0
// Scaleform::GFx::AS3::Instances::fl::Date::TimeHolder::TimeHolder   as3_obj_date.cpp:916
namespace f4m_1421679f0 {
uint8_t * Date_TimeHolder_ctor(uint8_t *self,double a1,double a2)
{
    double v1;
    double v2;
    double v3;

    v3 = a1 + a2;
    *(double *)(self + 0x28) = a2;
    v1 = floor(v3 / 3600000.0);
    v1 = fmod(v1,24.0);
    if (0.0 > v1) {
        v1 = v1 + 24.0;
    }
    *(double *)self = v1;
    v1 = floor(v3 / 60000.0);
    v1 = fmod(v1,60.0);
    if (0.0 > v1) {
        v1 = v1 + 60.0;
    }
    *(double *)(self + 8) = v1;
    v1 = floor(v3 / 1000.0);
    v2 = fmod(v1,60.0);
    v1 = v2;
    if (0.0 > v2) {
        v1 = v2 + 60.0;
    }
    *(double *)(self + 0x10) = v1;
    if (0.0 > v2) {
        v2 = v2 + 60.0;
    }
    *(double *)(self + 0x18) = v2;
    v3 = floor(v3 / 86400000.0);
    *(double *)(self + 0x20) = v3;
    return self;
}
}   // namespace f4m_1421679f0

// @f4 0x142167b70
// Scaleform::GFx::AS3::ClassTraits::UserDefined::UserDefined   as3_obj_userdefined.cpp:123
namespace f4m_142167b80 {
extern uint8_t DAT_142ec3070[];
extern void ClassTraits_Traits_ctor_3(uint64_t, uint64_t, uint64_t);

uint64_t * ClassTraits_UserDefined_ctor(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4)
{
  ClassTraits_Traits_ctor_3((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(0));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec3070);
  argument1[0x1a] = argument2;
  if (argument2 != 0) {
    *(uint32_t *)(argument2 + 0x20) = *(int *)(argument2 + 0x20) + 1U & 0x8fbfffff;
  }
  argument1[0xe] = argument1[0xe] | 0x10;
  argument1[0x1b] = argument4;
  return argument1;
}
}   // namespace f4m_142167b80

// @f4 0x142167be0
// Scaleform::GFx::AS3::Classes::UserDefined::UserDefined   as3_obj_userdefined.cpp:30
namespace f4m_142167bf0 {
namespace Scaleform
{
	struct ArrayDefaultPolicy;

	// src: symbol map
	template <class T, int SID, class Policy>
	class ArrayDH
	{
	public:
		char pad00[0x20];
	};

	namespace GFx
	{
		namespace AS3
		{
			class Value;
			class Object_142167bf0;

			typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ValueArrayDH;

			namespace Classes
			{
				// src: PC_PDB_2019 Scaleform::GFx::AS3::Classes::UserDefined
				class UserDefined;
			}

			struct CheckResult_142167bf0
			{
				bool result;
			};

			struct CallFrame_142167bf0
			{
				char             pad00[8];
				unsigned __int64 scopeStackBase;
				char             pad10[0x78];
			};

			template <class T, int PageShift>
			class Object2_142167bf0
			{
			public:
				unsigned __int64 GetSize() const { return size; }

				T& At(unsigned __int64 aIndex)
				{
					return pages[aIndex >> PageShift][aIndex & ((1 << PageShift) - 1)];
				}

				T& Back() { return At(GetSize() - 1); }

				unsigned __int64 size;
				unsigned __int64 pageCount;
				unsigned __int64 maxPages;
				T**              pages;
			};

			class VM_142167bf0
			{
			public:
				CallFrame_142167bf0& GetCurrentCallFrame() { return callStack.Back(); }

				char                                         pad00[0x88];
				ValueArrayDH                                 scopeStack;
				char                                         padA8[0x48];
				Object2_142167bf0<CallFrame_142167bf0, 6> callStack;
			};

			// src: PC_PDB_2019 Scaleform::GFx::AS3::Traits
			class Traits
			{
				friend class Classes::UserDefined;

			public:
				VM_142167bf0& GetVM() const { return *pVM; }

				char pad00[0x80];
				VM_142167bf0*  pVM;

			private:
				// src: PC_PDB_2019 0x1420d61f0
				void StoreScopeStack(unsigned __int64 aBaseIndex, const ValueArrayDH& arScopeStack);
			};

			namespace ClassTraits
			{
				// src: PC_PDB_2019 Scaleform::GFx::AS3::ClassTraits::Traits
				class Traits
				{
				public:
					virtual void unk00();
					virtual void unk08();
					virtual void unk10();
					virtual void unk18();
					virtual void unk20();
					virtual void unk28();
					virtual void unk30();
					virtual void unk38();
					virtual CheckResult_142167bf0 unk40(Object_142167bf0& arObject);
				};

				// src: PC_PDB_2019 Scaleform::GFx::AS3::ClassTraits::UserDefined
				class UserDefined : public Traits
				{
				};
			}

			class Object_142167bf0
			{
			public:
				AS3::Traits& GetTraits() const { return *traits; }

				void**       vtable;
				char         pad08[0x20];
				AS3::Traits* traits;
				char         pad30[0x20];
			};

			namespace Classes
			{
				// src: PC_PDB_2019 Scaleform::GFx::AS3::Classes::UDBase
				class UDBase : public Object_142167bf0
				{
				public:
					// src: PC_PDB_2019 0x1420647b0
					UDBase(ClassTraits::Traits& t);
				};

				// src: PC_PDB_2019 Scaleform::GFx::AS3::Classes::UserDefined
				class UserDefined : public UDBase
				{
				public:
					UserDefined(ClassTraits::UserDefined& t);
				};
			}
		}
	}
}

extern void* DAT_142ec30d0;

// src: PC_PDB_2019 0x142167bf0
Scaleform::GFx::AS3::Classes::UserDefined::UserDefined(Scaleform::GFx::AS3::ClassTraits::UserDefined& t) : UDBase(t)
{
	vtable = &DAT_142ec30d0;
	if (t.unk40(*this).result) {
		GetTraits().StoreScopeStack(
			GetTraits().GetVM().callStack.GetSize() == 0 ? 0 : GetTraits().GetVM().GetCurrentCallFrame().scopeStackBase,
			GetTraits().GetVM().scopeStack);
	}
}
}   // namespace f4m_142167bf0

// @f4 0x142167df0
// Scaleform::GFx::AS3::InstanceTraits::VTableInd::VTableInd   as3_obj_function.cpp:654
namespace f4m_142167e00 {
extern uint8_t AS3_fl_FunctionCI[];
extern uint8_t AS3_fl_FunctionCICpp[];
extern uint8_t DAT_142ebf1f0[];
extern uint8_t InstanceTraits_VTableInd_f[];
extern void InstanceTraits_CTraits_ctor(uint64_t, uint64_t, uint64_t);
extern void AS3_Traits_Add2VT(uint64_t, uint64_t, uint64_t);

uint64_t * InstanceTraits_VTableInd_ctor(uint64_t *argument1,uint64_t argument2)
{
  uint8_t **value1;
  int64_t value2;

  InstanceTraits_CTraits_ctor((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(AS3_fl_FunctionCICpp));
  *(uint32_t *)(argument1 + 0xf) = 9;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebf1f0);
  value1 = (uint8_t **)InstanceTraits_VTableInd_f;
  value2 = 3;
  do {
    AS3_Traits_Add2VT((uint64_t)(argument1), (uint64_t)(AS3_fl_FunctionCI), (uint64_t)(value1));
    value1 = value1 + 6;
    value2 = value2 + -1;
  } while (value2 != 0);
  return argument1;
}
}   // namespace f4m_142167e00

// @f4 0x142167f30
// Scaleform::GFx::AS3::Value::Value   as3_obj_function.cpp:877
namespace f4m_142167f40 {
uint32_t * AS3_Value_ctor_9(uint32_t *argument1,int64_t argument2)
{
  *argument1 = 0xf;
  *(uint64_t *)(argument1 + 2) = 0;
  *(int64_t *)(argument1 + 4) = argument2;
  if (argument2 != 0) {
    *(uint32_t *)(argument2 + 0x20) = *(int *)(argument2 + 0x20) + 1U & 0x8fbfffff;
  }
  return argument1;
}
}   // namespace f4m_142167f40

// @f4 0x142168060
// Scaleform::GFx::AS3::Instances::fl::XML::XML   as3_obj_xml.cpp:3472
namespace f4m_142168070 {
struct SourceContext_142168070
{
    uint8_t unk00[0x80];
    void* holder;
};

struct Holder_142168070
{
    uint8_t unk00[0x10];
    void* table;
};

struct Table_142168070
{
    uint8_t unk00[0x208];
    void* data;
};

struct Data_142168070
{
    uint8_t unk00[0x18];
    long refCount;
};

struct Result_142168070
{
    void* vtable;
    uint8_t unk08[0x38];
    Data_142168070* data;
    void* unk48;
};

extern "C" char DAT_142ec1950;

extern "C" void AS3_Instance_ctor(Result_142168070* self);

Result_142168070* fl_XML_ctor_4(Result_142168070* self, SourceContext_142168070* source)
{
    AS3_Instance_ctor(self);
    self->vtable = &DAT_142ec1950;

    Holder_142168070* holder = (Holder_142168070*)source->holder;
    Table_142168070* table = (Table_142168070*)holder->table;
    Data_142168070* data = (Data_142168070*)((char*)table->data + 0x40);

    self->data = data;
    ++data->refCount;
    self->unk48 = 0;
    return self;
}
}   // namespace f4m_142168070

// @f4 0x1421680c0
// Scaleform::GFx::AS3::Instances::fl::XML::XML   as3_obj_xml.cpp:4147
namespace f4m_1421680d0 {
extern uint8_t DAT_142ec1950[];
extern void AS3_Instance_ctor(void);

uint64_t * fl_XML_ctor_5(uint64_t *argument1,uint64_t argument2,int64_t *argument3,int64_t argument4)
{
  int *value1;
  int64_t value2;

  AS3_Instance_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec1950);
  value2 = *argument3;
  argument1[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  argument1[9] = argument4;
  if (argument4 != 0) {
    *(uint32_t *)(argument4 + 0x20) = *(int *)(argument4 + 0x20) + 1U & 0x8fbfffff;
  }
  return argument1;
}
}   // namespace f4m_1421680d0

// @f4 0x142168120
// Scaleform::GFx::AS3::Instances::fl::XMLAttr::XMLAttr   as3_obj_xml.cpp:2930
namespace f4m_142168130 {
extern uint64_t DAT_142ec1950;
extern uint64_t DAT_142ec1cc0;

struct RefObj_142168130
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount18;
    uint32_t unk1c;
    uint32_t flags20;
    uint64_t unk28;
};

struct Source_142168130
{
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
};

struct Holder_142168130
{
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
    void* callback80;
};

struct Object_142168130
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Holder_142168130* holder;
    uint64_t unk30;
    uint64_t unk38;
    RefObj_142168130* field40;
    RefObj_142168130* field48;
    RefObj_142168130* field50;
    RefObj_142168130* field58;
};

void AS3_Instance_ctor(void*, void*, void*, void*);
RefObj_142168130** AS3_VM_MakeNamespace(void*, RefObj_142168130**, int, uint64_t*, uint64_t*);
void AS3_RefCountBaseGC_ReleaseInternal(RefObj_142168130*);

Object_142168130* fl_XMLAttr_ctor(Object_142168130* object, void* arg2, Source_142168130* arg3, RefObj_142168130** arg4, RefObj_142168130** arg5, RefObj_142168130* arg6)
{
    Source_142168130* src = arg3;
    RefObj_142168130** ref4 = arg4;

    AS3_Instance_ctor(object, arg2, src, ref4);

    RefObj_142168130* sixth = arg6;
    object->vtable = &DAT_142ec1950;
    RefObj_142168130* held = *ref4;
    object->field40 = held;
    ++held->refCount18;
    object->field48 = sixth;
    if (sixth != 0)
        sixth->flags20 = (sixth->flags20 + 1) & 0x8fbfffff;

    (&object->vtable)[0] = &DAT_142ec1cc0;

    RefObj_142168130** ref5 = arg5;
    object->field50 = 0;
    RefObj_142168130* other = *ref5;
    object->field58 = other;
    ++other->refCount18;

    Holder_142168130* holder = object->holder;
    void* callback = holder->callback80;
    uint64_t* lastArg = &src->unk48;
    RefObj_142168130** result = AS3_VM_MakeNamespace(callback, &arg6, 0, &src->unk38, lastArg);
    RefObj_142168130* previous = object->field50;
    RefObj_142168130* next = *result;
    if (next != previous)
    {
        if (previous != 0)
        {
            if (((uintptr_t)previous & 1) != 0)
                object->field50 = (RefObj_142168130*)((char*)previous - 1);
            else if ((previous->flags20 & 0x3fffff) != 0)
            {
                --previous->flags20;
                AS3_RefCountBaseGC_ReleaseInternal(previous);
            }
        }
        object->field50 = next;
    }
    return object;
}
}   // namespace f4m_142168130

// @f4 0x142168200
// Scaleform::GFx::AS3::Instances::fl::XMLComment::XMLComment   as3_obj_xml.cpp:3101
namespace f4m_142168210 {
extern uint8_t DAT_142ec1950[];
extern uint8_t DAT_142ec23d0[];
extern void AS3_Instance_ctor(void);

uint64_t * fl_XMLComment_ctor(uint64_t *argument1,uint64_t argument2,int64_t *argument3,int64_t argument4)
{
  int *value1;
  int64_t value2;

  AS3_Instance_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec1950);
  value2 = *argument3;
  argument1[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  argument1[9] = argument4;
  if (argument4 != 0) {
    *(uint32_t *)(argument4 + 0x20) = *(int *)(argument4 + 0x20) + 1U & 0x8fbfffff;
  }
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec23d0);
  return argument1;
}
}   // namespace f4m_142168210

// @f4 0x142168270
// Scaleform::GFx::AS3::Instances::fl::XMLElement::XMLElement   as3_obj_xml.cpp:910
namespace f4m_142168280 {
extern "C" void AS3_Instance_ctor(void* self, void* t, void* ns, const void* n);
extern "C" void* AS3_VM_MakeNamespace(void* self, void* ret, int kind, const void* uri, const void* prefix);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* self);
extern "C" void* DAT_142ec1950;
extern "C" void* DAT_142ec1e90;

namespace Scaleform {
namespace GFx {

struct ASString {
    void* p;
};

namespace AS3 {
namespace InstanceTraits {
struct Traits {};
}

namespace Instances {
namespace fl {

struct Namespace {
    void* vptr;
    char gap08[0x30];
    ASString Uri;
    void* pFactory;
    void* Prefix;
};

struct XML {
    void* vptr;
    char gap08[0x38];
    void* Text;
    void* Parent;
};

struct Array3 {
    void* p0;
    void* p1;
    void* p2;
};

struct XMLElement : XML {
    void* Ns;
    Array3 Namespaces;
    Array3 Attrs;
    Array3 Children;

    XMLElement(InstanceTraits::Traits& t, Namespace& ns, ASString const& n, XML* p);
};

// src: PC_PDB_2019 0x142168280
XMLElement::XMLElement(InstanceTraits::Traits& t, Namespace& ns, ASString const& n, XML* p)
{
    AS3_Instance_ctor(this, &t, &ns, &n);

    void* parentPtr = p;
    vptr = &DAT_142ec1950;
    void* namePtr = n.p;
    Text = namePtr;
    ++*(uint32_t*)((char*)namePtr + 0x18);
    Parent = parentPtr;
    if (parentPtr) {
        uint32_t count = *(uint32_t*)((char*)parentPtr + 0x20);
        ++count;
        count &= 0x8fbfffff;
        *(uint32_t*)((char*)parentPtr + 0x20) = count;
    }

    const void* uri = &ns.Uri;
    void* retbuf = (void*)&p;
    int kind = 0;
    vptr = &DAT_142ec1e90;
    Ns = 0;
    Namespaces.p0 = 0;
    Namespaces.p1 = 0;
    Namespaces.p2 = 0;
    Attrs.p0 = 0;
    Attrs.p1 = 0;
    Attrs.p2 = 0;
    Children.p0 = 0;
    Children.p1 = 0;
    Children.p2 = 0;

    void* holder = *(void**)((char*)this + 0x28);
    void* vm = *(void**)((char*)holder + 0x80);
    void* retptr = AS3_VM_MakeNamespace(vm, retbuf, kind, uri, &ns.Prefix);

    void* old = Ns;
    void* fresh = *(void**)retptr;
    if (fresh != old) {
        if (old) {
            if ((uintptr_t)old & 1) {
                Ns = (void*)((char*)old - 1);
            } else {
                uint32_t count = *(uint32_t*)((char*)old + 0x20);
                if (count & 0x3fffff) {
                    --count;
                    *(uint32_t*)((char*)old + 0x20) = count;
                    AS3_RefCountBaseGC_ReleaseInternal(old);
                }
            }
        }
        Ns = fresh;
    }
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142168280

// @f4 0x142168440
// Scaleform::GFx::AS3::XMLParser::XMLParser   as3_obj_xml.cpp:124
namespace f4m_142168450 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    unsigned char m0;
    uint8_t pad1[0x3];
    int m4;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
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
    uint8_t pad18[0x18];
    void* m30;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object7
{
    uint8_t pad0[0x50];
    unsigned char m50;
    unsigned char m51;
};

extern char AS3_XMLParser_DeclExpatCallback[];
extern char AS3_XMLParser_DefaultExpatCallback[];
extern char AS3_XMLParser_EndDoctypeDeclExpatCallback[];

void AS3_XMLParser_CharacterDataExpatCallback(void*, const char*);
void AS3_XMLParser_CommentExpatCallback(void*, const char*);
void AS3_XMLParser_EndElementExpatCallback(void*, const char*);
void AS3_XMLParser_ProcessingInstructionExpatCallback(void*, const char*, const char*);
void AS3_XMLParser_StartDoctypeDeclExpatCallback(void*, const char*, const char*, const char*, int);
void AS3_XMLParser_StartElementExpatCallback(void*, const char*, const char**);
Object7* AS3_Traits_GetConstructor(void*);
void* XML_SetUserData(void*, void*);
void* XML_SetElementHandler(void*, void*, void*);
void* XML_SetCharacterDataHandler(void*, void*);
void* XML_SetProcessingInstructionHandler(void*, void*);
void* XML_SetCommentHandler(void*, void*);
void* XML_SetDefaultHandler(void*, void*);
void* XML_SetDoctypeDeclHandler(void*, void*, void*);
void* XML_SetXmlDeclHandler(void*, void*);
void* XML_ParserCreate(int, void*);

Object* AS3_XMLParser_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0x3a;
    apArg1->m8 = apArg2;
    apArg1->m4 = 0;
    void* result = XML_ParserCreate(0, apArg2);
    void* self = apArg1;
    apArg1->m10 = result;
    (&apArg1->m18)[0] = 0;
    void* value3 = apArg2->m80->m30;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    (&apArg1->m38)[0] = value3;
    Object5* ref = (Object5*)(&apArg2->m80->m10->m208->m40);
    apArg1->m40 = ref;
    ++((Object6*)ref)->m18;
    void* value4 = apArg2->m80->m30;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = value4;
    XML_SetUserData(apArg1->m10, self);
    XML_SetElementHandler(apArg1->m10, AS3_XMLParser_StartElementExpatCallback, AS3_XMLParser_EndElementExpatCallback);
    XML_SetCharacterDataHandler(apArg1->m10, AS3_XMLParser_CharacterDataExpatCallback);
    XML_SetXmlDeclHandler(apArg1->m10, AS3_XMLParser_DeclExpatCallback);
    XML_SetDoctypeDeclHandler(apArg1->m10, AS3_XMLParser_StartDoctypeDeclExpatCallback, AS3_XMLParser_EndDoctypeDeclExpatCallback);
    XML_SetDefaultHandler(apArg1->m10, AS3_XMLParser_DefaultExpatCallback);
    Object7* result8 = AS3_Traits_GetConstructor(apArg1->m8);
    if (result8->m50 == 0)
    {
        XML_SetCommentHandler(apArg1->m10, AS3_XMLParser_CommentExpatCallback);
    }
    if (result8->m51 == 0)
    {
        XML_SetProcessingInstructionHandler(apArg1->m10, AS3_XMLParser_ProcessingInstructionExpatCallback);
    }
    return apArg1;
}
}   // namespace f4m_142168450

// @f4 0x142168580
// Scaleform::GFx::AS3::Instances::fl::XMLProcInstr::XMLProcInstr   as3_obj_xml.cpp:3043
namespace f4m_142168590 {
extern uint8_t DAT_142ec1950[];
extern uint8_t DAT_142ec2210[];
extern void AS3_Instance_ctor(void);

uint64_t * fl_XMLProcInstr_ctor(uint64_t *argument1,uint64_t argument2,int64_t *argument3,int64_t *argument4, int64_t argument5)
{
  int *value1;
  int64_t value2;

  AS3_Instance_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec1950);
  value2 = *argument3;
  argument1[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  argument1[9] = argument5;
  if (argument5 != 0) {
    *(uint32_t *)(argument5 + 0x20) = *(int *)(argument5 + 0x20) + 1U & 0x8fbfffff;
  }
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec2210);
  value2 = *argument4;
  argument1[10] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  return argument1;
}
}   // namespace f4m_142168590

// @f4 0x142168600
// Scaleform::GFx::AS3::Instances::fl::XMLText::XMLText   as3_obj_xml.cpp:2880
namespace f4m_142168610 {
extern uint8_t DAT_142ec1950[];
extern uint8_t DAT_142ec2050[];
extern void AS3_Instance_ctor(void);

uint64_t * fl_XMLText_ctor(uint64_t *argument1,uint64_t argument2,int64_t *argument3,int64_t argument4)
{
  int *value1;
  int64_t value2;

  AS3_Instance_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec1950);
  value2 = *argument3;
  argument1[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  argument1[9] = argument4;
  if (argument4 != 0) {
    *(uint32_t *)(argument4 + 0x20) = *(int *)(argument4 + 0x20) + 1U & 0x8fbfffff;
  }
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec2050);
  return argument1;
}
}   // namespace f4m_142168610

// @f4 0x142169cd0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Ins
namespace f4m_142169ce0 {
struct Object_169ce0;
struct Object2_169ce0;
struct Object3_169ce0;

struct Object_169ce0
{
    Object2_169ce0* m0;
    void* m8;
    Object3_169ce0* m10;
};

struct Object2_169ce0
{
    uint8_t pad0[0xa8];
    unsigned char ma8;
};

struct Object3_169ce0
{
    uint8_t pad0[0x20];
    int m20;
};

extern "C" void* AS3_Value_AssignUnsafe(void*, void*);
extern "C" void* AS3_RefCountBaseGC_ReleaseInternal(void*);

// src: PC_PDB_2019 0x142169ce0
void AS3_UnboxArgV1_dtor(Object_169ce0* apArg1)
{
    if (apArg1->m0->ma8 == 0)
    {
        void* value4 = apArg1->m8;
        Object3_169ce0* value3 = apArg1->m10;
        if (value3 != 0)
        {
            value3->m20 = (value3->m20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(value4, value3);
        if (value3 != 0)
        {
            if ((((unsigned __int64)value3) & 1) == 0)
            {
                if ((value3->m20 & 0x3fffff) != 0)
                {
                    value3->m20 = value3->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value3);
                }
            }
        }
    }
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object3_169ce0*)((uint8_t*)apArg1->m10 - 1);
            return;
        }
        if ((apArg1->m10->m20 & 0x3fffff) != 0)
        {
            void* value8 = apArg1->m10;
            apArg1->m10->m20 = apArg1->m10->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value8);
            return;
        }
    }
}
}   // namespace f4m_142169ce0

// @f4 0x142169d70
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,long>
namespace f4m_142169d80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* AS3_Value_AssignUnsafe(void*, void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);

void AS3_UnboxArgV1_dtor_2(Object* apArg1)
{
    if (apArg1->m0->ma8 == 0)
    {
        void* value4 = apArg1->m8;
        Object3* value3 = apArg1->m10;
        if ((&apArg1->m10)[0] != 0)
        {
            void* value = apArg1->m8;
            void* value2 = apArg1->m10;
            apArg1->m10->m20 = (apArg1->m10->m20 + 1) & 0x8fbfffff;
            value3 = (Object3*)value2;
            value4 = value;
        }
        AS3_Value_AssignUnsafe(value4, value3);
        if ((value3 != 0 && (((unsigned __int64)value3) & 1) == 0) && (value3->m20 & 0x3fffff) != 0)
        {
            value3->m20 = value3->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value3);
        }
    }
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object3*)((uint8_t*)apArg1->m10 - 1);
            return;
        }
        if ((apArg1->m10->m20 & 0x3fffff) != 0)
        {
            void* value8 = (&apArg1->m10)[0];
            apArg1->m10->m20 = apArg1->m10->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value8);
            return;
        }
    }
}
}   // namespace f4m_142169d80

// @f4 0x142169e10
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class>,Scaleform::GFx::ASString const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class>,Scaleform::GF
namespace f4m_142169e20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0; // +0x0
    void* m8; // +0x8
    Object4* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void AS3_Value_AssignUnsafe_2(void*, void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void GFx_ASStringNode_ReleaseNode(void*);

void AS3_UnboxArgV1_dtor_3(Object* apArg1)
{
    void* value = apArg1->m18;
    if (--apArg1->m18->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value);
    }
    if (apArg1->m0->ma8 == 0)
    {
        Object4* value5 = apArg1->m10;
        void* value6 = apArg1->m8;
        if (apArg1->m10 != 0)
        {
            void* value3 = apArg1->m8;
            void* value4 = apArg1->m10;
            apArg1->m10->m20 = (apArg1->m10->m20 + 1) & 0x8fbfffff;
            value5 = (Object4*)value4;
            value6 = value3;
        }
        AS3_Value_AssignUnsafe_2(value6, value5);
        if ((value5 != 0 && (((unsigned __int64)value5) & 1) == 0) && (value5->m20 & 0x3fffff) != 0)
        {
            value5->m20 = value5->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value5);
        }
    }
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object4*)((uint8_t*)apArg1->m10 - 1);
            return;
        }
        if ((apArg1->m10->m20 & 0x3fffff) != 0)
        {
            void* value10 = apArg1->m10;
            apArg1->m10->m20 = apArg1->m10->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value10);
            return;
        }
    }
}
}   // namespace f4m_142169e20

// @f4 0x142169f70
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Insta
namespace f4m_142169f80 {
extern "C" void AS3_Value_AssignUnsafe(void* value, void* object);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* object);

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl {
class XML
{
public:
    uint8_t pad0[0x20];
    uint32_t RefCount;
};
}}

class VM
{
public:
    uint8_t pad0[0xa8];
    uint8_t HandleException;
};

template <class T>
class SPtr_169f80
{
public:
    T* pObject;
};

class Value;

class UnboxArgV1_169f80
{
public:
    ~UnboxArgV1_169f80();
    VM* vm;
    Value* result;
    SPtr_169f80<Instances::fl::XML> value;
    const Value* source;
};

// src: PC_PDB_2019 0x142169f80
UnboxArgV1_169f80::~UnboxArgV1_169f80()
{
    if (vm->HandleException == 0)
    {
        Value* resultValue = result;
        Instances::fl::XML* object = value.pObject;
        if (object != 0)
        {
            object->RefCount = (object->RefCount + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(resultValue, object);
        if (object != 0)
        {
            if ((((uintptr_t)object) & 1) == 0)
            {
                if ((object->RefCount & 0x3fffff) != 0)
                {
                    object->RefCount = object->RefCount - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(object);
                }
            }
        }
    }
    Instances::fl::XML* old = value.pObject;
    if (old != 0)
    {
        if ((((uintptr_t)old) & 1) != 0)
        {
            value.pObject = (Instances::fl::XML*)((uint8_t*)old - 1);
            return;
        }
        if ((old->RefCount & 0x3fffff) != 0)
        {
            old->RefCount = old->RefCount - 1;
            AS3_RefCountBaseGC_ReleaseInternal(old);
        }
    }
}

}}}
}   // namespace f4m_142169f80

// @f4 0x14216a6b0
// Scaleform::GFx::AS3::Instances::CheckTypeTF::~CheckTypeTF
namespace f4m_14216a6c0 {
struct Owner_14216b560;

extern void* DAT_142ebed30;
void AS3_Instance_dtor(Owner_14216b560*);
void AS3_RefCountBaseGC_ReleaseInternal(void* object);

struct RefCounted_14216a6c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;      
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct Object_14216a6c0
{
    void* vtable;                   
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;                 
};

void Instances_CheckTypeTF_dtor(Object_14216a6c0* object)
{
    object->vtable = &DAT_142ebed30;

    uint64_t handle = object->unk40;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk40 = handle - 1;
            AS3_Instance_dtor((Owner_14216b560*)object);
            return;
        }

        RefCounted_14216a6c0* ref = (RefCounted_14216a6c0*)handle;
        uint32_t count = ref->refCount;
        if ((count & 0x3fffff) != 0)
        {
            ref->refCount = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(ref);
        }
    }

    AS3_Instance_dtor((Owner_14216b560*)object);
}
}   // namespace f4m_14216a6c0

// @f4 0x14216ada0
// Scaleform::GFx::AS3::Instances::FunctionAOT::~FunctionAOT
namespace f4m_14216adb0 {
extern uint8_t DAT_142ebed30[];
extern void Scaleform_ArrayDataBase_dtor_2(uint64_t);
extern void AS3_Instance_dtor(uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(void);

void Instances_FunctionAOT_dtor(uint64_t *argument1)
{
  uint64_t value1;

  Scaleform_ArrayDataBase_dtor_2((uint64_t)(argument1 + 10));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebed30);
  value1 = argument1[8];
  if (value1 != 0) {
    if ((value1 & 1) != 0) {
      argument1[8] = value1 - 1;
      AS3_Instance_dtor((uint64_t)(argument1));
      return;
    }
    if ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) != 0) {
      *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
      AS3_RefCountBaseGC_ReleaseInternal();
    }
  }
  AS3_Instance_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14216adb0

// @f4 0x14216b550
// Scaleform::GFx::AS3::Instances::fl::RegExp::~RegExp   as3_obj_regexp.cpp:329
namespace f4m_14216b560 {
struct Handler_14216b560 {
    virtual void unk00();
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
    virtual void unk60();
};

struct Owner_14216b560 {
    void* vtable;                        
    uint8_t unk08[0x38];                 
    Handler_14216b560* handler;          
    uint8_t unk48[0x08];                 
    uint64_t refObject;                  
};

struct RefCounted_14216b560 {
    uint64_t unk00;                      
    long refCount;                       
};

struct Manager_14216b560 {
    virtual void unk00();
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
    virtual void unk60();
};

extern void* DAT_142ec0860;
extern void (*pcre_free)(Handler_14216b560* handler);
extern Manager_14216b560* Scaleform_Memory_pGlobalHeap;

void AS3_Instance_dtor(Owner_14216b560* owner);

void fl_RegExp_dtor(Owner_14216b560* owner)
{
    owner->vtable = &DAT_142ec0860;
    pcre_free(owner->handler);
    owner->handler = 0;

    RefCounted_14216b560* ref = (RefCounted_14216b560*)(owner->refObject & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&ref->refCount) == 0) {
        Manager_14216b560* manager = Scaleform_Memory_pGlobalHeap;
        manager->unk60();
    }

    AS3_Instance_dtor(owner);
}
}   // namespace f4m_14216b560

// @f4 0x14216b730
// Scaleform::SysFile::~SysFile
namespace f4m_14216b740 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_SysFile_dtor(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_14216b740

// @f4 0x14216b780
// Scaleform::GFx::AS3::Instances::ThunkFunction::~ThunkFunction
namespace f4m_14216b790 {
struct Owner_14216b560;

extern void* DAT_142ebed30;
void AS3_Instance_dtor(Owner_14216b560*);
void AS3_RefCountBaseGC_ReleaseInternal(void* object);

struct RefCounted_14216b790
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;      
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct Object_14216b790
{
    void* vtable;                   
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;                 
};

void Instances_ThunkFunction_dtor(Object_14216b790* object)
{
    object->vtable = &DAT_142ebed30;

    uint64_t handle = object->unk40;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk40 = handle - 1;
            AS3_Instance_dtor((Owner_14216b560*)object);
            return;
        }

        RefCounted_14216b790* ref = (RefCounted_14216b790*)handle;
        uint32_t count = ref->refCount;
        if ((count & 0x3fffff) != 0)
        {
            ref->refCount = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(ref);
        }
    }

    AS3_Instance_dtor((Owner_14216b560*)object);
}
}   // namespace f4m_14216b790

// @f4 0x14216bc20
// Scaleform::GFx::AS3::Instances::fl::XMLComment::~XMLComment
namespace f4m_14216bc30 {
// src: PC_PDB_2019 0x14216bc30
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};
		}
	}
}

namespace Scaleform
{
	namespace GFx
	{
		class ASStringNode
		{
		public:
			char m_pad[0x18];
			int m_uiRefCount;

			void ReleaseNode() throw();
		};
	}
}

void AS3_Instance_dtor(void* apObject);

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl
				{
					extern char DAT_142ec1950;

					class __declspec(novtable) XMLComment
					{
					public:
						~XMLComment();

						void* m_pad0[8];
						GFx::ASStringNode* m_pNode;
						RefCountBaseGC<328>* m_pObject;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216bc30
Scaleform::GFx::AS3::Instances::fl::XMLComment::~XMLComment()
{
	*(const void**)this = &Scaleform::GFx::AS3::Instances::fl::DAT_142ec1950;

	if (m_pObject != 0)
	{
		if (reinterpret_cast<uintptr_t>(m_pObject) & 1)
			m_pObject = reinterpret_cast<Scaleform::GFx::AS3::RefCountBaseGC<328>*>(
				reinterpret_cast<uintptr_t>(m_pObject) - 1);
		else
			m_pObject->Release();
	}

	Scaleform::GFx::ASStringNode* pNode = m_pNode;
	if (--pNode->m_uiRefCount == 0)
		pNode->ReleaseNode();

	AS3_Instance_dtor(this);
}
}   // namespace f4m_14216bc30

// @f4 0x14216bdc0
// Scaleform::GFx::AS3::Instances::fl::XMLList::~XMLList   as3_obj_xmllist.cpp:748
namespace f4m_14216bdd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object4* m40; // +0x40
    Object2* m48; // +0x48
    Object3* m50; // +0x50
    unsigned char m58; // +0x58
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char DAT_142ec25a0[];
void AS3_Instance_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void Scaleform_ArrayDataBase_dtor_5(void*);
void GFx_ASStringNode_ReleaseNode(void*);

void fl_XMLList_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ec25a0;
    if (apArg1->m48 != 0)
    {
        void* value = apArg1->m48;
        if (--apArg1->m48->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(value);
        }
    }
    Scaleform_ArrayDataBase_dtor_5(&apArg1->m58);
    if (apArg1->m50 != 0)
    {
        if ((((unsigned __int64)apArg1->m50) & 1) != 0)
        {
            apArg1->m50 = (Object3*)((uint8_t*)apArg1->m50 - 1);
        }
        else
        {
            if ((apArg1->m50->m20 & 0x3fffff) != 0)
            {
                void* value5 = apArg1->m50;
                apArg1->m50->m20 = apArg1->m50->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value5);
            }
        }
    }
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object4*)((uint8_t*)apArg1->m40 - 1);
            AS3_Instance_dtor(apArg1);
            return;
        }
        if ((apArg1->m40->m20 & 0x3fffff) != 0)
        {
            void* value7 = apArg1->m40;
            apArg1->m40->m20 = apArg1->m40->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value7);
        }
    }
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_14216bdd0

// @f4 0x14216be60
// Scaleform::GFx::AS3::XMLParser::~XMLParser   as3_obj_xml.cpp:147
namespace f4m_14216be70 {
// src: PC_PDB_2019 0x14216be70
//
// Scaleform::GFx::AS3::XMLParser::~XMLParser destroys the expat parser the
// object opened and the containers it filled while it walked a document: the
// node kind stack, the text of the current node, the root elements and the
// element the parser stopped on.

typedef unsigned __int64 UPInt;

namespace Scaleform
{
    // The interface of the process-wide heap the engine's containers hand their
    // blocks back to. Its twelfth entry is Free.
    struct HeapInterface
    {
        void* (*Entries[12])(void);
        void  (*Free)(void* self, void* p);   // +0x60
    };

    class Heap
    {
    public:
        HeapInterface* pVtbl;   // +0x00

        void Free(void* p)
        {
            pVtbl->Free(this, p);
        }
    };

    extern Heap* Scaleform_Memory_pGlobalHeap;

    inline void MemFree(void* p)
    {
        Scaleform_Memory_pGlobalHeap->Free(p);
    }

    // How an array grows: the block size it last reserved.
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;   // +0x00
    };

    // The allocator an ActionScript array uses: the memory context the elements
    // of the container are handed out of. Its elements are objects that give a
    // reference back when the block goes away.
    template <class T, int SID = 2>
    struct AllocatorDH
    {
        void* pContext;   // +0x00

        void DestroyElements(T* p, UPInt count)
        {
            for (UPInt i = count; i > 0; --i)
                p[i - 1].~T();
        }
    };

    // The allocator of an array whose elements need no construction, so
    // dropping the block is all there is to do.
    template <class T, int SID = 2>
    struct AllocatorDH_POD
    {
        void* pContext;   // +0x00

        void DestroyElements(T*, UPInt)
        {
        }
    };

    // A dynamic array: its block, its element count, its growth policy and the
    // allocator its elements were created with.
    template <class T, class Allocator, class P = ArrayDefaultPolicy>
    class ArrayDataBase
    {
    public:
        T*        Data;    // +0x00
        UPInt     Size;    // +0x08
        P         Policy;  // +0x10
        Allocator Alloc;   // +0x18

        ~ArrayDataBase()
        {
            Alloc.DestroyElements(Data, Size);
            MemFree(Data);
        }
    };

    template <class T, class Allocator, class P>
    class ArrayDataDH : public ArrayDataBase<T, Allocator, P>
    {
    };

    template <class T, int SID, class P>
    class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, SID>, P>
    {
    };

    template <class T, int SID, class P>
    class ArrayDH_POD : public ArrayDataDH<T, AllocatorDH_POD<T, SID>, P>
    {
    };
}

namespace Scaleform { namespace GFx {

    // The heap block behind a Scaleform string: the text and the number of
    // strings that still point at it.
    class ASStringNode
    {
    public:
        void*  pHeap;      // +0x00
        char*  pData;      // +0x08
        UPInt  Size;       // +0x10
        unsigned RefCount; // +0x18

        void ReleaseNode();
    };

    // A string: one reference to a shared node.
    class ASString
    {
    public:
        ASStringNode* pNode;   // +0x00

        ~ASString()
        {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0)
                p->ReleaseNode();
        }
    };

}}

namespace Scaleform { namespace GFx { namespace AS3 {

    template <class T> class SPtr;

    // Reference-counted base of every garbage-collected ActionScript object.
    // The low bits of the count carry the collector's flags.
    template <unsigned Stat>
    class RefCountBaseGC
    {
    public:
        const void* vfptr;    // +0x00
        void*       unk08;    // +0x08
        void*       unk10;    // +0x10
        void*       unk18;    // +0x18
        unsigned    RefCount; // +0x20
        unsigned    unk24;    // +0x24

    private:
        void ReleaseInternal() const;
        template <class T> friend class SPtr;
    };

    namespace InstanceTraits { namespace fl { class XML; } }

    namespace Instances { namespace fl
    {
        // The XML instance an XMLParser builds while it parses.
        class XML : public Scaleform::GFx::AS3::RefCountBaseGC<328>
        {
        public:
            void* pTraits;    // +0x28
        };
    }}

    // A counted reference to a garbage-collected object. A tagged pointer (low
    // bit set) names a static object and is only untagged; other objects lose a
    // reference and release themselves when they held the last one.
    template <class T>
    class SPtr
    {
    public:
        T* pObject;   // +0x00

        ~SPtr()
        {
            T* p = pObject;
            if (p)
            {
                if ((uintptr_t)p & 1)
                    pObject = (T*)((uintptr_t)p - 1);
                else if (p->RefCount & 0x3fffff)
                {
                    p->RefCount = p->RefCount - 1;
                    p->ReleaseInternal();
                }
            }
        }
    };

    // libexpat's parser state.
    struct XML_ParserStruct;

    // XML_ParserFree: close the parser and free its state.
    void XML_ParserFree_f(XML_ParserStruct* p);

    // Turns the text of one XML document into the instance tree of the
    // ActionScript XML class.
    class XMLParser
    {
    public:
        enum Kind
        {
            Kind_Document = 0,
            Kind_Element,
            Kind_Text,
            Kind_CData,
            Kind_Comment,
            Kind_ProcessingInstruction
        };

        ~XMLParser() throw();

    private:
        const char        NsSep;        // +0x00 the namespace separator, ':'
        Kind              NodeKind;     // +0x04 the kind of the current node
        InstanceTraits::fl::XML& ITr;   // +0x08 the traits of the XML instance
        XML_ParserStruct* Parser;       // +0x10 the expat parser
        SPtr<Instances::fl::XML> pCurrElem;  // +0x18 the element being built

        // the elements the document opened at the top level
        Scaleform::ArrayDH<SPtr<Instances::fl::XML>, 2, Scaleform::ArrayDefaultPolicy> RootElements;

        Scaleform::GFx::ASString Text;  // +0x40 the text collected for the node
        Scaleform::ArrayDH_POD<Kind, 2, Scaleform::ArrayDefaultPolicy> KindStack;  // +0x48
    };

    XMLParser::~XMLParser() throw()
    {
        XML_ParserFree_f(Parser);
    }

}}}
}   // namespace f4m_14216be70

// @f4 0x14216bee0
// Scaleform::GFx::AS3::Instances::fl::XMLProcInstr::~XMLProcInstr
namespace f4m_14216bef0 {
struct Owner_14216b560;
struct RefCounted_142161530;

struct RefCounted_14216bef0
{
    uint8_t unk00[0x18];    
    int32_t refCount;       
};

struct Handle_14216bef0
{
    uint32_t unk00;    
    uint32_t unk04;    
    uint32_t unk08;    
    uint32_t unk0c;    
    uint32_t unk10;    
    uint32_t unk14;    
    uint32_t unk18;    
    uint32_t unk1c;    
    uint32_t unk20;    
};

struct Object_14216bef0
{
    void* vtable;                        
    uint8_t unk08[0x38];                 
    RefCounted_14216bef0* field40;       
    uint64_t field48;                    
    RefCounted_14216bef0* field50;       
};

extern uint8_t DAT_142ec1950;
void GFx_ASStringNode_ReleaseNode(RefCounted_142161530*);
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void AS3_Instance_dtor(Owner_14216b560*);

void fl_XMLProcInstr_dtor(Object_14216bef0* object)
{
    RefCounted_14216bef0* first = object->field50;
    if (--first->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_142161530*)first);

    uint64_t* field48Slot = &object->field48;
    object->vtable = &DAT_142ec1950;
    uint64_t handle = *field48Slot;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->field48 = handle - 1;
        }
        else
        {
            Handle_14216bef0* h = (Handle_14216bef0*)handle;
            uint32_t flags = h->unk20;
            if ((flags & 0x3fffff) != 0)
            {
                h->unk20 = flags - 1;
                AS3_RefCountBaseGC_ReleaseInternal((void*)h);
            }
        }
    }

    RefCounted_14216bef0* second = object->field40;
    if (--second->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_142161530*)second);

    AS3_Instance_dtor((Owner_14216b560*)object);
}
}   // namespace f4m_14216bef0

// @f4 0x14216bf50
// Scaleform::GFx::AS3::Instances::fl::XMLText::~XMLText
namespace f4m_14216bf60 {
// src: PC_PDB_2019 0x14216bf60
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};
		}
	}
}

namespace Scaleform
{
	namespace GFx
	{
		class ASStringNode
		{
		public:
			char m_pad[0x18];
			int m_uiRefCount;

			void ReleaseNode() throw();
		};
	}
}

void AS3_Instance_dtor(void* apObject);

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl
				{
					extern char DAT_142ec1950;

					class __declspec(novtable) XMLText
					{
					public:
						~XMLText();

						void* m_pad0[8];
						GFx::ASStringNode* m_pNode;
						RefCountBaseGC<328>* m_pObject;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216bf60
Scaleform::GFx::AS3::Instances::fl::XMLText::~XMLText()
{
	*(const void**)this = &Scaleform::GFx::AS3::Instances::fl::DAT_142ec1950;

	if (m_pObject != 0)
	{
		if (reinterpret_cast<uintptr_t>(m_pObject) & 1)
			m_pObject = reinterpret_cast<Scaleform::GFx::AS3::RefCountBaseGC<328>*>(
				reinterpret_cast<uintptr_t>(m_pObject) - 1);
		else
			m_pObject->Release();
	}

	Scaleform::GFx::ASStringNode* pNode = m_pNode;
	if (--pNode->m_uiRefCount == 0)
		pNode->ReleaseNode();

	AS3_Instance_dtor(this);
}
}   // namespace f4m_14216bf60

// @f4 0x14216cc30
// Scaleform::GFx::AS3::Value::operator=   as3_value.h:653
namespace f4m_14216cc40 {
extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class GASRefCountBase {
public:
    char pad[0x20];
    mutable uint32_t RefCount;
    char pad2[4];
};

namespace Instances {
namespace fl {
class Namespace : public GASRefCountBase {
public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
};
} // namespace fl
} // namespace Instances

class Value {
public:
    enum KindType {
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

    enum {
        kindMask = 0x1F,
        weakRefMask = 0x200
    };

    union V1U {
        Instances::fl::Namespace* VNs;
        uint64_t dummy;
    };
    union V2U {
        void* p;
        uint64_t dummy;
    };
    struct VStruct {
        V1U _1;
        V2U _2;
    };
    union VU {
        VStruct VS;
        uint64_t dummy[2];

        VU() {}
        VU(Instances::fl::Namespace* v) {
            VS._1.VNs = v;
        }
    };

    uint32_t Flags;
    uint32_t pad04;
    uint64_t Bonus;
    VU value;

private:
    void ReleaseWeakRef();

public:
    KindType GetKind() const {
        return static_cast<KindType>(Flags & kindMask);
    }
    bool IsRefCounted() const {
        return GetKind() > kClassTraits;
    }
    bool IsWeakRef() const {
        return (Flags & weakRefMask) != 0;
    }

    void SetKind(KindType v) {
        Flags = (Flags & ~kindMask) | static_cast<uint32_t>(v);
    }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    void Assign(Instances::fl::Namespace* v) {
        Release();
        SetKind(kNamespace);
        value = v;
        if (v)
            v->AddRef();
    }

    // src: PC_PDB_2019 0x14216cc40
    Value& operator=(Instances::fl::Namespace* v);
};

Value& Value::operator=(Instances::fl::Namespace* v) {
    Assign(v);
    return *this;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14216cc40

// @f4 0x14216d9b0
// Scaleform::GFx::AS3::Instances::fl::AttrGet::`scalar deleting destructor'
namespace f4m_14216d9c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec1e78[];
void op_delete(Object*, unsigned char);

void* fl_AttrGet_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec1e78;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14216d9c0

// @f4 0x14216d9e0
// Scaleform::GFx::AS3::Instances::fl::AttrGetFirst::`scalar deleting destructor'
namespace f4m_14216d9f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char DAT_142ec1e78[];
extern unsigned char DAT_142ec27f8[];
void op_delete(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);

void* fl_AttrGetFirst_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec27f8;
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object2*)((uint8_t*)apArg1->m10 - 1);
        }
        else
        {
            if ((apArg1->m10->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m10;
                apArg1->m10->m20 = apArg1->m10->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    apArg1->m0 = DAT_142ec1e78;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216d9f0

// @f4 0x14216dcd0
// Scaleform::GFx::AS3::Instances::CheckTypeTF::`scalar deleting destructor'
namespace f4m_14216dce0 {
class CheckTypeTF;
void* Instances_CheckTypeTF_scalar_deleting_destructor(CheckTypeTF* object, unsigned int flags);

extern void* DAT_142ebed30;
extern void AS3_Instance_dtor(void* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <unsigned Stat>
class RefCountBaseGC
{
public:
    uint8_t unknown00[0x20];   // +0x00
    unsigned int refCount;     // +0x20
private:
    void ReleaseInternal() const;
    friend void* f4m_14216dce0::Instances_CheckTypeTF_scalar_deleting_destructor(CheckTypeTF*, unsigned int);
};

}
}
}

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void GetName();
    virtual void GetType();
    virtual void GetFlags();
    virtual void GetLimit();
    virtual void SetLimit();
    virtual void GetUsedSpace();
    virtual void GetTotalSpace();
    virtual void GetPeakUsedSpace();
    virtual void GetAllocCount();
    virtual void GetPeakAllocCount();
    virtual void GetHeapInfo();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class Instance
{
public:
    void* vtable;              // +0x00
    uint8_t unknown08[0x38];   // +0x08
};

class CheckTypeTF : public Instance
{
public:
    Scaleform::GFx::AS3::RefCountBaseGC<328>* pObject;   // +0x40
};

void* Instances_CheckTypeTF_scalar_deleting_destructor(CheckTypeTF* object, unsigned int flags)
{
    object->vtable = &DAT_142ebed30;
    Scaleform::GFx::AS3::RefCountBaseGC<328>* p = object->pObject;
    if (p)
    {
        if ((uintptr_t)p & 1)
        {
            object->pObject = (Scaleform::GFx::AS3::RefCountBaseGC<328>*)((uintptr_t)p - 1);
        }
        else if (p->refCount & 0x3fffff)
        {
            --p->refCount;
            p->ReleaseInternal();
        }
    }
    AS3_Instance_dtor(object);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(object);
    }
    return object;
}
}   // namespace f4m_14216dce0

// @f4 0x14216dd50
// Scaleform::GFx::AS3::Instances::fl::ChildGet::`scalar deleting destructor'
namespace f4m_14216dd60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec1e78[];
void op_delete(Object*, unsigned char);

void* fl_ChildGet_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec1e78;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14216dd60

// @f4 0x14216dd80
// Scaleform::GFx::AS3::Instances::fl::ChildGetFirst::`scalar deleting destructor'
namespace f4m_14216dd90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char DAT_142ec1e78[];
extern unsigned char DAT_142ec2808[];
void op_delete(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);

void* fl_ChildGetFirst_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec2808;
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object2*)((uint8_t*)apArg1->m10 - 1);
        }
        else
        {
            if ((apArg1->m10->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m10;
                apArg1->m10->m20 = apArg1->m10->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    apArg1->m0 = DAT_142ec1e78;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216dd90

// @f4 0x14216e200
// Scaleform::GFx::AS3::Instances::fl::EmptyCallBack::`scalar deleting destructor'
namespace f4m_14216e210 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec1e78[];
void op_delete(Object*, unsigned char);

void* fl_EmptyCallBack_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec1e78;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14216e210

// @f4 0x14216e3f0
// Scaleform::GFx::AS3::ClassTraits::Function::`scalar deleting destructor'
namespace f4m_14216e400 {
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
void ClassTraits_Function_dtor(void*, int);

void* ClassTraits_Function_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ClassTraits_Function_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e400

// @f4 0x14216e470
// Scaleform::GFx::AS3::InstanceTraits::Function::`scalar deleting destructor'
namespace f4m_14216e480 {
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
void InstanceTraits_Function_dtor(void*, int);

void* InstanceTraits_Function_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_Function_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e480

// @f4 0x14216e4f0
// Scaleform::GFx::AS3::Instances::FunctionAOT::`scalar deleting destructor'
namespace f4m_14216e500 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object2* m40; // +0x40
    uint8_t pad48[0x8];
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf9();
    virtual void vf8();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ebed30[];
void* Scaleform_ArrayDataBase_dtor_2(void*, int);
void* AS3_Instance_dtor(void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);

void* Instances_FunctionAOT_scalar_deleting_destructor(Object* apArg1, unsigned int apArg2)
{
    Scaleform_ArrayDataBase_dtor_2(&apArg1->m50, apArg2);
    apArg1->m0 = DAT_142ebed30;
    if ((&apArg1->m40)[0])
    {
        if (0 != (((unsigned __int64)apArg1->m40) & 1))
        {
            apArg1->m40 = (Object2*)(((uint8_t*)apArg1->m40) - 1);
        }
        else
        {
            if ((apArg1->m40->m20 & 0x3fffff) != 0)
            {
                void* value3 = apArg1->m40;
                apArg1->m40->m20 = (&apArg1->m40->m20)[0] - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value3);
            }
        }
    }
    AS3_Instance_dtor(apArg1);
    if ((1 & apArg2) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e500

// @f4 0x14216e5f0
// Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObject::`scalar deleting destructor'
namespace f4m_14216e600 {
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
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_GlobalObject_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e600

// @f4 0x14216e6c0
// Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObjectScript::`scalar deleting destructor'
namespace f4m_14216e6d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xf0];
    Object2* mf0; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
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

extern Object3* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);

void* fl_GlobalObjectScript_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->mf0 != 0)
    {
        if ((((unsigned __int64)apArg1->mf0) & 1) != 0)
        {
            apArg1->mf0 = (Object2*)((uint8_t*)apArg1->mf0 - 1);
        }
        else
        {
            if ((apArg1->mf0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mf0;
                apArg1->mf0->m20 = apArg1->mf0->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    InstanceTraits_CTraits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e6d0

// @f4 0x14216e7c0
// Scaleform::GFx::AS3::Instances::fl::ListGet::`scalar deleting destructor'
namespace f4m_14216e7d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2588[];
void op_delete(Object*, unsigned char);

void* fl_ListGet_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec2588;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14216e7d0

// @f4 0x14216e8a0
// Scaleform::GFx::AS3::InstanceTraits::MethodInd::`scalar deleting destructor'
namespace f4m_14216e8b0 {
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
void InstanceTraits_CTraits_dtor(void*, int);

void* InstanceTraits_MethodInd_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e8b0

// @f4 0x14216efe0
// Scaleform::GFx::AS3::Instances::fl::RegExp::`scalar deleting destructor'
namespace f4m_14216eff0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    uint8_t pad48[0x8];
    void* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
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
};


extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ec0860[];
extern void* (*pcre_free)(void*, int);
void* AS3_Instance_dtor(void*);

void* fl_RegExp_scalar_deleting_destructor_4(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec0860;
    pcre_free(apArg1->m40, apArg2);
    void* value2 = apArg1->m50;
    apArg1->m40 = 0;
    Object2* sub = (Object2*)(((unsigned __int64)value2) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216eff0

// @f4 0x14216f230
// Scaleform::GFx::AS3::InstanceTraits::Thunk::`scalar deleting destructor'
namespace f4m_14216f240 {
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
void InstanceTraits_CTraits_dtor(void*, int);

void* InstanceTraits_Thunk_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f240

// @f4 0x14216f270
// Scaleform::GFx::AS3::InstanceTraits::ThunkFunction::`scalar deleting destructor'
namespace f4m_14216f280 {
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
void InstanceTraits_CTraits_dtor(void*, int);

void* InstanceTraits_ThunkFunction_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f280

// @f4 0x14216f2b0
// Scaleform::GFx::AS3::Instances::ThunkFunction::`scalar deleting destructor'
namespace f4m_14216f2c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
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

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ebed30[];
void AS3_Instance_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);

void* Instances_ThunkFunction_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebed30;
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object2*)((uint8_t*)apArg1->m40 - 1);
        }
        else
        {
            if ((apArg1->m40->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m40;
                apArg1->m40->m20 = apArg1->m40->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f2c0

// @f4 0x14216f510
// Scaleform::GFx::AS3::InstanceTraits::UserDefined::`scalar deleting destructor'
namespace f4m_14216f520 {
struct Manager_14216b560;
struct Object_14216b9b0;

struct RefCounted_14216f520
{
    uint8_t unk00[0x20];
    uint32_t flags;              
};

struct Object_14216f520
{
    uint8_t unk00[0xd8];
    uintptr_t unkD8;             
};

struct Manager_14216f520
{
    virtual void unk00();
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
    virtual void unk60(Object_14216f520* object);
};

extern Manager_14216b560* Scaleform_Memory_pGlobalHeap;
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void InstanceTraits_RTraits_dtor(Object_14216b9b0*);

Object_14216f520* InstanceTraits_UserDefined_scalar_deleting_destructor(Object_14216f520* object, int destroy)
{
    uintptr_t ref = object->unkD8;
    if (ref != 0)
    {
        if (ref & 1)
        {
            object->unkD8 = ref - 1;
        }
        else
        {
            RefCounted_14216f520* counted = (RefCounted_14216f520*)ref;
            uint32_t flags = counted->flags;
            if ((flags & 0x3fffff) != 0)
            {
                counted->flags = flags - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }

    InstanceTraits_RTraits_dtor(reinterpret_cast<Object_14216b9b0*>(object));

    if (destroy & 1)
    {
        Manager_14216f520* manager = (*reinterpret_cast<Manager_14216f520**>(&Scaleform_Memory_pGlobalHeap));
        manager->unk60(object);
    }

    return object;
}
}   // namespace f4m_14216f520

// @f4 0x14216f580
// Scaleform::GFx::AS3::InstanceTraits::VTableInd::`scalar deleting destructor'
namespace f4m_14216f590 {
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
void InstanceTraits_CTraits_dtor(void*, int);

void* InstanceTraits_VTableInd_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f590

// @f4 0x14216f870
// Scaleform::GFx::AS3::Instances::fl::XMLComment::`scalar deleting destructor'
namespace f4m_14216f880 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object3* m40; // +0x40
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4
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

extern Object4* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ec1950[];
void AS3_Instance_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);
void GFx_ASStringNode_ReleaseNode(void*);

void* fl_XMLComment_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec1950;
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object2*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    void* value4 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value4);
    }
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f880

// @f4 0x14216fa60
// Scaleform::GFx::AS3::Instances::fl::XMLProcInstr::`scalar deleting destructor'
namespace f4m_14216fa70 {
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
void fl_XMLProcInstr_dtor(void*, int);

void* fl_XMLProcInstr_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    fl_XMLProcInstr_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216fa70

// @f4 0x14216faa0
// Scaleform::GFx::AS3::Instances::fl::XMLText::`scalar deleting destructor'
namespace f4m_14216fab0 {
// Refcounted base of every AS3 object; only the reference count is used here.
// src: PDB 1.10.155 RefCountBaseGC<328>
struct RefCountBaseGC {
    const void* __vftable;    // 0x00
    unsigned char pad0[0x18]; // 0x08
    unsigned int RefCount;    // 0x20
    unsigned char pad1[0x1C]; // 0x24
};

// src: PDB 1.10.155 Scaleform::GFx::ASStringNode
struct ASStringNode {
    const char* pData;      // 0x00
    void* pManager;         // 0x08
    ASStringNode* pLower;   // 0x10
    unsigned int RefCount;  // 0x18
    unsigned int HashFlags; // 0x1C
    unsigned int Size;      // 0x20
};

// src: PDB 1.10.155 Scaleform::GFx::ASString
struct ASString {
    ASStringNode* pNode;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::SPtr
template <class T>
struct SPtr {
    T* pObject;
};

struct XML;

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XML
struct XML : RefCountBaseGC {
    ASString Text;    // 0x40
    SPtr<XML> Parent; // 0x48
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XMLText
struct XMLText : XML {};

// src: PDB 1.10.155 Scaleform::MemoryHeap; Free() is vtable slot 12 (offset 0x60)
class MemoryHeap {
public:
    virtual void Destructor();
    virtual void CreateArena(unsigned __int64 arena, void* sysAlloc);
    virtual void DestroyArena(unsigned __int64 arena);
    virtual bool ArenaIsEmpty(unsigned __int64 arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(unsigned __int64 limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
    virtual void* Alloc_2(unsigned __int64 size, const void* info);
    virtual void* Realloc(void* ptr, unsigned __int64 size);
    virtual void Free(void* ptr);
};

extern const unsigned char DAT_142ec1950[]; // Scaleform::GFx::AS3::Instances::fl::XML vftable
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;           // src: PDB 1.10.155 Scaleform::Memory::pGlobalHeap

extern void AS3_RefCountBaseGC_ReleaseInternal(void* pObject); // src: PDB 1.10.155 RefCountBaseGC<328>::ReleaseInternal
extern void GFx_ASStringNode_ReleaseNode(ASStringNode* pNode); // src: PDB 1.10.155 ASStringNode::ReleaseNode
extern void AS3_Instance_dtor(void* pInstance);     // src: PDB 1.10.155 Instance::~Instance

// Scaleform::GFx::AS3::Instances::fl::XMLText::`scalar deleting destructor'
// src: PC_PDB_2019 0x14216fab0
void* fl_XMLText_scalar_deleting_destructor(XMLText* self, int a2)
{
    self->__vftable = DAT_142ec1950;

    XML* pParent = self->Parent.pObject;
    if (pParent != nullptr) {
        if ((reinterpret_cast<unsigned __int64>(pParent) & 1) != 0) {
            self->Parent.pObject = reinterpret_cast<XML*>(reinterpret_cast<char*>(pParent) - 1);
        } else {
            unsigned int refCount = pParent->RefCount;
            if ((refCount & 0x3FFFFF) != 0) {
                pParent->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(pParent);
            }
        }
    }

    ASStringNode* pNode = self->Text.pNode;
    if (--pNode->RefCount == 0)
        GFx_ASStringNode_ReleaseNode(pNode);

    AS3_Instance_dtor(self);

    if ((a2 & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(self);

    return self;
}
}   // namespace f4m_14216fab0

// @f4 0x142171530
// Scaleform::GFx::AS3::Instances::fl::XML::AS3addNamespace   as3_obj_xml.cpp:3525
namespace f4m_142171540 {
struct Variant_142171540 {
    int32_t bits;              
    uint64_t value;            
    uint64_t extra;            

    inline void Release();
};

struct Resolver_142171540 {
    virtual void unk00();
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
    virtual void resolve(Variant_142171540* out, int32_t flag, Variant_142171540* input, bool extraFlag);
};

struct Mid_142171540 {
    uint8_t unk00[0xc8];       
    void* unkc8;               

    inline void* GetUnkc8() const;
};

struct SubObject_142171540 {
    uint8_t unk00[0xa8];       
    uint8_t flagA8;            
    uint8_t unkA9[0x137];      
    Mid_142171540* unk1e0;     
};

struct Outer_142171540 {
    uint8_t unk00[0x80];       
    SubObject_142171540* unk80; 
};

struct Self_142171540 {
    void** vtbl;               
    uint8_t unk08[0x20];       
    Outer_142171540* unk28;    
};

typedef void (*ProcessFn_142171540)(Self_142171540* self, uint64_t value);

Resolver_142171540* AS3_Traits_GetConstructor(void* arg);
void AS3_SPtr_SetPtr_2(void* context, Self_142171540* self);
void AS3_Value_ReleaseWeakRef(Variant_142171540* variant);
void AS3_Value_ReleaseInternal(Variant_142171540* variant);

inline void* Mid_142171540::GetUnkc8() const
{
    return unkc8;
}

inline void Variant_142171540::Release()
{
    int32_t type = bits;
    if ((type & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)type >> 9) & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

void fl_XML_AS3addNamespace(Self_142171540* self, void* context, Variant_142171540* variant)
{
    uint32_t type = (uint32_t)variant->bits & 0x1f;
    if (type != 0) {
        if (!(((type - 0xc) <= 3 || type == 0xa) && variant->extra == 0)) {
            Outer_142171540* outer = self->unk28;
            SubObject_142171540* sub = outer->unk80;
            Variant_142171540 local;
            local.bits = 0;
            local.value = 0;
            Mid_142171540* mid = sub->unk1e0;
            Resolver_142171540* resolver = AS3_Traits_GetConstructor(mid->GetUnkc8());
            resolver->resolve(&local, 1, variant, true);
            if (sub->flagA8 != 0) {
                local.Release();
                return;
            }
            ((ProcessFn_142171540)self->vtbl[0x15])(self, local.extra);
            local.Release();
        }
    }
    AS3_SPtr_SetPtr_2(context, self);
}
}   // namespace f4m_142171540

// @f4 0x142171b70
// Scaleform::GFx::AS3::Instances::fl::XML::AS3attributes   as3_obj_xml.cpp:3572
namespace f4m_142171b80 {
extern const void* const DAT_142ec25a0[];

void* AS3_Traits_Alloc(void* arg);
void AS3_Instance_ctor(void* object, void* arg);
void AS3_RefCountBaseGC_ReleaseInternal(void* object);

struct RefCounted_142171b80
{
    uint8_t unk00[0x20];
    uint32_t refAndFlags;   
};

struct Holder_142171b80
{
    void* ptr;   
};

struct Inner_142171b80
{
    uint8_t unk00[0x38];
    void* unk38;   
};

struct Outer_142171b80
{
    uint8_t unk00[0x80];
    Inner_142171b80* unk80;   
};

struct Owner_142171b80
{
    uint8_t unk00[0x28];
    Outer_142171b80* unk28;   
};

struct Self_142171b80
{
    virtual void unk00();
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160(void* arg);
};

void fl_XML_AS3attributes(Self_142171b80* self, Holder_142171b80* holder)
{
    Owner_142171b80* owner = (Owner_142171b80*)self;
    Outer_142171b80* outer = owner->unk28;
    Inner_142171b80* inner = outer->unk80;
    void* unk38 = inner->unk38;
    void* vtable = *(void**)unk38;
    void* result = ((void* (*)(void*))(*((void***)vtable + 12)))(unk38);
    void* arg = *(void**)((uint8_t*)result + 0xc8);

    void* object = AS3_Traits_Alloc(arg);
    void* created;
    if (object)
    {
        AS3_Instance_ctor(object, arg);
        *(const void* const**)object = DAT_142ec25a0;
        *(void**)((uint8_t*)object + 0x40) = 0;
        *(void**)((uint8_t*)object + 0x48) = 0;
        *(void**)((uint8_t*)object + 0x50) = 0;
        *(void**)((uint8_t*)object + 0x58) = 0;
        *(void**)((uint8_t*)object + 0x60) = 0;
        *(void**)((uint8_t*)object + 0x68) = 0;
        created = object;
    }
    else
    {
        created = object;
    }

    void* old = holder->ptr;
    if (created != old)
    {
        if (old)
        {
            if ((uintptr_t)old & 1)
            {
                holder->ptr = (void*)((uintptr_t)old - 1);
            }
            else
            {
                RefCounted_142171b80* rc = (RefCounted_142171b80*)old;
                uint32_t count = rc->refAndFlags;
                if ((count & 0x3fffff) != 0)
                {
                    rc->refAndFlags = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(rc);
                }
            }
        }
        holder->ptr = created;
    }

    void* selfVtable = *(void**)self;
    ((void (*)(void*, void*))(*((void***)selfVtable + 44)))(self, created);
}
}   // namespace f4m_142171b80

// @f4 0x142172530
// Scaleform::GFx::AS3::Instances::fl::XML::AS3children   as3_obj_xml.cpp:3613
namespace f4m_142172540 {
// src: PC_PDB_2019 0x142172540

namespace Scaleform { namespace GFx { namespace AS3 {

class Global;

// The XMLList instance vtable.
extern "C" const char DAT_142ec25a0[];

// Base of the class-traits and instance-traits objects.
class Traits
{
public:
    void* Alloc() const;

    void*     unk00;
    void*     unk08;
    void*     unk10;
    void*     unk18;
    void*     unk20;
    void*     unk28;
    void*     unk30;
    void*     unk38;
    void*     unk40;
    void*     unk48;
    void*     unk50;
    void*     unk58;
    void*     unk60;
    unsigned  unk68;
    unsigned  unk6C;
    void*     unk70;
    void*     unk78;
    Global*   pGlobal;      // 0x80
};

namespace InstanceTraits
{
class Traits : public Scaleform::GFx::AS3::Traits
{
};
}

namespace ClassTraits { namespace fl
{
class XMLList
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    Scaleform::GFx::AS3::InstanceTraits::Traits* pInstanceTraits;   // 0xC8
};
}}

// The XML object that backs the ActionScript XML support.
class XMLSupport
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual ClassTraits::fl::XMLList* GetXMLListClass();   // 0x60
};

class Global
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    XMLSupport* pXMLSupport;    // 0x38
};

template <class T> class SPtr;

// Reference-counted base of every ActionScript instance.
template <unsigned Size>
class RefCountBaseGC
{
public:
    const void* vfptr;                     // 0x00
    void* unk08;                           // 0x08
    void* unk10;                           // 0x10
    void* unk18;                           // 0x18
    unsigned RefCount;                     // 0x20
    unsigned unk24;                        // 0x24

private:
    void ReleaseInternal() const;
    template <class T> friend class SPtr;
};

// ActionScript object base of every instance.
class Instance : public RefCountBaseGC<328>
{
public:
    InstanceTraits::Traits* pTraits;       // 0x28
    void* unk30;                           // 0x30
    void* unk38;                           // 0x38

    explicit Instance(InstanceTraits::Traits& t) throw();
};

template <class T>
class SPtr
{
public:
    T* pObject;

    SPtr& operator=(T* pobj)
    {
        if (pobj != pObject)
        {
            T* pold = pObject;
            if (pold)
            {
                if ((uintptr_t)pold & 1)
                    pObject = (T*)((uintptr_t)pold - 1);
                else if (pold->RefCount & 0x3fffff)
                {
                    pold->RefCount = pold->RefCount - 1;
                    pold->ReleaseInternal();
                }
            }
            pObject = pobj;
        }
        return *this;
    }
};

namespace Instances { namespace fl
{

class XMLList : public Scaleform::GFx::AS3::Instance
{
public:
    void* unk40;    // 0x40
    void* unk48;    // 0x48
    void* unk50;    // 0x50
    void* unk58;    // 0x58
    void* unk60;    // 0x60
    void* unk68;    // 0x68

    explicit XMLList(Scaleform::GFx::AS3::InstanceTraits::Traits& t)
        : Scaleform::GFx::AS3::Instance(t)
    {
        vfptr = DAT_142ec25a0;
        unk40 = 0;
        unk48 = 0;
        unk50 = 0;
        unk58 = 0;
        unk60 = 0;
        unk68 = 0;
    }
};

class XML
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void vA0();
    virtual void vA8();
    virtual void vB0();
    virtual void vB8();
    virtual void vC0();
    virtual void vC8();
    virtual void vD0();
    virtual void vD8();
    virtual void vE0();
    virtual void vE8();
    virtual void vF0();
    virtual void vF8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void BuildChildren(XMLList* plist, bool bFirst, bool bDeep);   // 0x120

private:
    void* unk08;                           // 0x08
    void* unk10;                           // 0x10
    void* unk18;                           // 0x18
    unsigned RefCount;                     // 0x20
    unsigned unk24;                        // 0x24

public:
    InstanceTraits::Traits* pTraits;       // 0x28

    void AS3children(Scaleform::GFx::AS3::SPtr<XMLList>& result);
};

void XML::AS3children(Scaleform::GFx::AS3::SPtr<XMLList>& result)
{
    InstanceTraits::Traits* listTraits =
        pTraits->pGlobal->pXMLSupport->GetXMLListClass()->pInstanceTraits;

    XMLList* plist = (XMLList*)listTraits->Alloc();
    plist = plist ? new (plist) XMLList(*listTraits) : NULL;

    result = plist;

    BuildChildren(plist, false, false);
}

}}

} } }
}   // namespace f4m_142172540

// @f4 0x142172890
// Scaleform::GFx::AS3::Instances::fl::XML::AS3comments   as3_obj_xml.cpp:3621
namespace f4m_1421728a0 {
extern const unsigned char DAT_142ec25a0[];

extern "C" {
void AS3_Instance_ctor(__int64, __int64);   // Instance::Instance
__int64 AS3_Traits_Alloc(__int64);         // Traits::Alloc
void AS3_RefCountBaseGC_ReleaseInternal(__int64);            // RefCountBaseGC<328>::ReleaseInternal
void AS3_SPtr_SetPtr_3(__int64, __int64);   // SPtr<Namespace>::SetPtr
void AS3_SPtr_SetPtr_4(__int64, __int64);   // SPtr<Object>::SetPtr
void GFx_ASStringNode_ReleaseNode(__int64);            // ASStringNode::ReleaseNode
}

// src: PDB 1.10.155 Scaleform::GFx::ASStringNode
struct ASStringNode {
    const char* pData;          // 0x00
    void* pManager;             // 0x08
    ASStringNode* pLower;       // 0x10
    unsigned int RefCount;      // 0x18
    unsigned int HashFlags;     // 0x1C
    unsigned int Size;          // 0x20
};

struct ASString {
    ASStringNode* pNode;        // 0x00
};

template <class T>
struct SPtr {
    T* pObject;                 // 0x00
};

struct Namespace;
struct Object;
struct XMLList;

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XML
// The vtable pointer occupies offset 0; 36 virtual slots precede GetChildren (slot 0x120).
struct XMLBase {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    unsigned char pad0[0x18];   // 0x08
    unsigned int RefCount;      // 0x20
    SPtr<void> pTraits;         // 0x28
};

struct XML : XMLBase {
    virtual void GetChildren(XMLList* list, int kind, const ASString* name); // slot 0x120
};

struct Namespace {};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::Object
struct Object : XMLBase {
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Traits
struct Traits {
    unsigned char pad0[0x80];   // 0x00
    void* pVM;                  // 0x80
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::XMLSupport
struct ClassTraitsResult {
    unsigned char pad0[0xc8];   // 0x00
    SPtr<Traits> ITraits;       // 0xc8
};
struct XMLSupport {
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual ClassTraitsResult* GetClassTraitsXMLList(); // slot 0x60
};

// src: PDB 1.10.155 Scaleform::GFx::ASStringManager
struct StringManagerRefObj {
    unsigned char pad0[0x208];  // 0x00
    void* pStringManager;       // 0x208
};
struct StringManager {
    unsigned char pad0[0x68];      // 0x00
    ASStringNode NullStringNode;   // 0x68
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::VM
struct VM {
    unsigned char pad0[0x10];                 // 0x00
    StringManagerRefObj* StringManagerRef;    // 0x10
    unsigned char pad1[0x20];                 // 0x18
    void* XMLSupport_;                        // 0x38
    unsigned char pad2[0x168];                // 0x40
    SPtr<Namespace> PublicNamespace;          // 0x1a8
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XMLList
struct XMLList {
    void** __vftable;                     // 0x00
    unsigned char pad0[0x18];             // 0x08
    unsigned int RefCount;                // 0x20
    unsigned char pad1[0x1c];             // 0x24
    SPtr<Object> TargetObject;            // 0x40
    ASStringNode* TargetProperty;         // 0x48
    SPtr<Namespace> TargetNamespace;      // 0x50
    void* ListData;                       // 0x58
    size_t ListSize;                      // 0x60
    size_t ListCapacity;                  // 0x68
};

__forceinline ASString CreateNullString(VM* pVM)
{
    ASString s;
    s.pNode = &((StringManager*)pVM->StringManagerRef->pStringManager)->NullStringNode;
    ++s.pNode->RefCount;
    return s;
}

// Scaleform::GFx::AS3::Instances::fl::XML::AS3comments  // src: PC_PDB_2019 0x1421728a0
void fl_XML_AS3comments(XML* thisPtr, SPtr<XMLList>& result)
{
    Traits* ownTraits = (Traits*)thisPtr->pTraits.pObject;
    VM* pVM = (VM*)ownTraits->pVM;
    Namespace* pObject = pVM->PublicNamespace.pObject;
    ASString nullString = CreateNullString(pVM);
    ASStringNode* pNullStringNode = nullString.pNode;

    XMLSupport* xmlSupport = (XMLSupport*)((VM*)((Traits*)thisPtr->pTraits.pObject)->pVM)->XMLSupport_;
    Traits* traits = xmlSupport->GetClassTraitsXMLList()->ITraits.pObject;
    XMLList* list = (XMLList*)AS3_Traits_Alloc((__int64)traits);
    if (list != nullptr)
    {
        AS3_Instance_ctor((__int64)list, (__int64)traits);
        list->__vftable = (void**)DAT_142ec25a0;
        list->TargetObject.pObject = nullptr;
        list->TargetProperty = nullptr;
        list->TargetNamespace.pObject = nullptr;
        list->ListData = nullptr;
        list->ListSize = 0;
        list->ListCapacity = 0;
    }
    else
    {
        list = nullptr;
    }

    AS3_SPtr_SetPtr_4((__int64)&list->TargetObject, (__int64)thisPtr);

    ASStringNode* oldProperty = list->TargetProperty;
    if (oldProperty != nullptr)
    {
        if (--oldProperty->RefCount == 0)
            GFx_ASStringNode_ReleaseNode((__int64)oldProperty);
    }

    list->TargetProperty = pNullStringNode;
    ++pNullStringNode->RefCount;
    AS3_SPtr_SetPtr_3((__int64)&list->TargetNamespace, (__int64)pObject);
    if (--pNullStringNode->RefCount == 0)
        GFx_ASStringNode_ReleaseNode((__int64)pNullStringNode);

    XMLList* oldResult = result.pObject;
    if (list != oldResult)
    {
        if (oldResult != nullptr)
        {
            if (((unsigned char)(__int64)oldResult & 1) != 0)
            {
                result.pObject = (XMLList*)((char*)oldResult - 1);
            }
            else
            {
                unsigned int refCount = oldResult->RefCount;
                if ((refCount & 0x3fffff) != 0)
                {
                    oldResult->RefCount = refCount - 1;
                    AS3_RefCountBaseGC_ReleaseInternal((__int64)oldResult);
                }
            }
        }
        result.pObject = list;
    }

    thisPtr->GetChildren(list, 3, nullptr);
}
}   // namespace f4m_1421728a0

// @f4 0x142172d50
// Scaleform::GFx::AS3::Instances::fl::XML::AS3contains   as3_obj_xml.cpp:3629
namespace f4m_142172d60 {
struct Data_142172d60
{
    uint32_t kind;                    
    uint32_t unk04;                   
    uint64_t unk08;                   
    void* target;                     
};

struct Obj_142172d60
{
    virtual void unk00() = 0;         
    virtual void unk08() = 0;         
    virtual void unk10() = 0;         
    virtual void unk18() = 0;         
    virtual void unk20() = 0;         
    virtual void unk28() = 0;         
    virtual void unk30() = 0;         
    virtual void unk38() = 0;         
    virtual void unk40() = 0;         
    virtual void unk48() = 0;         
    virtual void unk50() = 0;         
    virtual void unk58() = 0;         
    virtual void unk60() = 0;         
    virtual void unk68() = 0;         
    virtual void unk70() = 0;         
    virtual void unk78() = 0;         
    virtual void unk80() = 0;         
    virtual void unk88() = 0;         
    virtual void unk90() = 0;         
    virtual void unk98() = 0;         
    virtual void unka0() = 0;         
    virtual void unka8() = 0;         
    virtual void unkb0() = 0;         
    virtual void unkb8() = 0;         
    virtual void unkc0() = 0;         
    virtual void unkc8() = 0;         
    virtual void unkd0() = 0;         
    virtual int unkd8(void* arg) = 0; 
};

bool GFx_AS3_IsXMLObject(void* arg);

void fl_XML_AS3contains(Obj_142172d60* obj, bool* out, Data_142172d60* data)
{
    *out = false;
    switch (data->kind & 0x1f)
    {
    case 12:
    case 13:
    case 14:
    case 15:
        if (GFx_AS3_IsXMLObject(data->target))
            *out = obj->unkd8(data->target) == 1;
        break;
    }
}
}   // namespace f4m_142172d60

// @f4 0x142172e50
// Scaleform::GFx::AS3::Instances::fl::XML::AS3copy   as3_obj_xml.cpp:3641
namespace f4m_142172e60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf8();
    virtual void vf7() throw();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13() throw();
    virtual void vf14();
    virtual void vf15();
    virtual void vf17();
    virtual void vf16();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf22();
    virtual void vf21();
    virtual void vf23();
    virtual void vf24();
    virtual void vf26();
    virtual void vf25();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual Object3* vf35(void*, uint32_t);
    void fl_XML_AS3copy(Object2* __restrict apArg2);
};

struct Object2
{
    union
    {
        Object4* __restrict m0; // +0x0
        Object4* volatile vm0; // +0x0
    };
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    int8_t pad0[0x20];
    int32_t m20; // +0x20
};

void* AS3_RefCountBaseGC_ReleaseInternal(void*);

void Object::fl_XML_AS3copy(Object2* apArg2)
{
    __int64 tmp;
    Object3* result;
    result = (Object3*)(this->vf35(&tmp, 0));
    void* value10;
    value10 = (&result->m0)[0];
    if ((void*)result->m0 != (void*)apArg2->m0)
    {
        void* value9 = (&result->m0)[0];
        if (apArg2->m0)
        {
            if (0 != (((unsigned __int64)apArg2->m0) & 1))
            {
                auto t1 = (int8_t*)apArg2->m0;
                apArg2->vm0 = (Object4*)(t1 - 0x1);
                apArg2->m0 = (Object4*)value9;
                return;
            }
            void* value8 = result->m0;
            if ((apArg2->m0->m20 & 0x3fffff) != 0)
            {
                void* __restrict value5 = apArg2->m0;
                void* value6 = result->m0;
                (&apArg2->m0->m20)[0] = ((&apArg2->m0->m20)[0]) - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value5);
                value8 = value6;
            }
            value9 = value8;
        }
        apArg2->m0 = (Object4*)value9;
        value10 = value9;
    }
}
}   // namespace f4m_142172e60

// @f4 0x142176280
// Scaleform::GFx::AS3::Instances::fl::XML::AS3insertChildAfter   as3_obj_xml.cpp:3716
namespace f4m_142176290 {
namespace Scaleform
{
namespace GFx
{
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
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class XMLBase
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
};

namespace Instances
{
namespace fl
{
class XML : public XMLBase
{
public:
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);

    void AS3insertChildAfter(Value& result, const Value& child1, const Value& child2);
};
}
}
}
}
}

extern "C" void AS3_Value_Assign_3(void* apValue, void* apObject);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142176290
void Scaleform::GFx::AS3::Instances::fl::XML::AS3insertChildAfter(
    Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::AS3::Value& child1,
    const Scaleform::GFx::AS3::Value& child2)
{
    if (InsertChildAfter(child1, child2).Result)
    {
        AS3_Value_Assign_3(&result, this);
        return;
    }
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&result);
        else
            AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= 0xffffffe0;
}
}   // namespace f4m_142176290

// @f4 0x142176370
// Scaleform::GFx::AS3::Instances::fl::XML::AS3insertChildBefore   as3_obj_xml.cpp:3725
namespace f4m_142176380 {
namespace Scaleform
{
namespace GFx
{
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
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class XMLBase
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
};

namespace Instances
{
namespace fl
{
class XML : public XMLBase
{
public:
    virtual void Unused40();
    virtual CheckResult InsertChildBefore(const Value& child1, const Value& child2);

    void AS3insertChildBefore(Value& result, const Value& child1, const Value& child2);
};
}
}
}
}
}

extern "C" void AS3_Value_Assign_3(void* apValue, void* apObject);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142176380
void Scaleform::GFx::AS3::Instances::fl::XML::AS3insertChildBefore(
    Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::AS3::Value& child1,
    const Scaleform::GFx::AS3::Value& child2)
{
    if (InsertChildBefore(child1, child2).Result)
    {
        AS3_Value_Assign_3(&result, this);
        return;
    }
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&result);
        else
            AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= 0xffffffe0;
}
}   // namespace f4m_142176380

// @f4 0x1421768a0
// Scaleform::GFx::AS3::Instances::fl::XML::AS3localName   as3_obj_xml.cpp:3740
namespace f4m_1421768b0 {
struct RefCounted_1421768b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_1421768b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted_1421768b0* target;   
};

void GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0* object);

void fl_XML_AS3localName(Owner_1421768b0* owner, RefCounted_1421768b0** slot)
{
    RefCounted_1421768b0* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_1421768b0* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode(previous);

    *slot = incoming;
}
}   // namespace f4m_1421768b0

// @f4 0x142177df0
// Scaleform::GFx::AS3::Instances::fl::XML::AS3parent   as3_obj_xml.cpp:3870
namespace f4m_142177e00 {
struct DelegateState_142177e00
{
    uint8_t unk00[0x48];
    void* unk48;
};

void AS3_Value_Assign_3(uint32_t* value, void* delegate);
void AS3_Value_ReleaseWeakRef(uint32_t* value);
void AS3_Value_ReleaseInternal(uint32_t* value);

void fl_XML_AS3parent(DelegateState_142177e00* state, uint32_t* value)
{
    void* delegate = state->unk48;
    if (delegate == 0)
    {
        uint32_t flags = *value;
        if ((int32_t)(flags & 0x1f) > 9)
        {
            if (((uint8_t)(flags >> 9) & 1) != 0)
                AS3_Value_ReleaseWeakRef(value);
            else
                AS3_Value_ReleaseInternal(value);
        }
        *value &= 0xffffffe0;
        return;
    }
    AS3_Value_Assign_3(value, delegate);
}
}   // namespace f4m_142177e00

// @f4 0x142178750
// Scaleform::GFx::AS3::Instances::fl::XML::AS3propertyIsEnumerable   as3_obj_xml.cpp:3508
namespace f4m_142178760 {
namespace Scaleform { namespace GFx { namespace AS3 {

// src: PDB 1.10.155 Scaleform::GFx::AS3::Value
struct ValueExtra
{
    void* pWeakProxy;
};

union Value1
{
    void* VPtr;
    void* VStr;
    bool VBool;
};

union Value2
{
    void* VObj;
};

struct ValueStruct
{
    Value1 _1;
    Value2 _2;
};

union ValueUnion
{
    long double VNumber;
    ValueStruct VS;
};

struct Value
{
    unsigned int Flags;
    ValueExtra Bonus;
    ValueUnion value;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::CheckResult
struct CheckResult
{
    bool Result;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::GASRefCountBase
struct GASRefCountBase
{
    void* vftable;
    unsigned char pad0[0x18];
    unsigned int RefCount;
};

template <class T>
struct SPtr
{
    T* pObject;
};

struct Namespace;

// src: PDB 1.10.155 Scaleform::GFx::AS3::Traits
struct Traits
{
    unsigned char pad0[0x80];
    void* pVM;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::VM
struct VM
{
    unsigned char pad0[0x1a8];
    SPtr<Namespace> PublicNamespace;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Multiname
struct Multiname
{
    unsigned int Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

namespace Instances { namespace fl {

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XML
struct XML
{
    void* vftable;
    unsigned char pad0[0x18];
    unsigned int RefCount;
    SPtr<Traits> pTraits;

    void AS3propertyIsEnumerable(Value& result, unsigned int argc, const Value* const argv);
};

}} }}}

extern "C" Scaleform::GFx::AS3::Multiname* AS3_Multiname_ctor(Scaleform::GFx::AS3::Multiname* pName, Scaleform::GFx::AS3::Namespace* pNamespace, const Scaleform::GFx::AS3::Value* value);
extern "C" Scaleform::GFx::AS3::CheckResult* GFx_AS3_GetVectorInd(Scaleform::GFx::AS3::CheckResult* result, const Scaleform::GFx::AS3::Multiname* name, unsigned int* index);
extern "C" void AS3_Value_SetBool(Scaleform::GFx::AS3::Value* result, bool value);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(Scaleform::GFx::AS3::GASRefCountBase* pObject);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* value);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* value);

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl;

// Scaleform::GFx::AS3::Instances::fl::XML::AS3propertyIsEnumerable
// src: PC_PDB_2019 0x142178760
void XML::AS3propertyIsEnumerable(Value& result, unsigned int argc, const Value* const argv)
{
    unsigned int check = 0;

    if (argc != 0)
    {
        unsigned int valueType = argv->Flags & 0x1Fu;
        if (valueType != 0 &&
            (valueType - 12 > 3 && valueType != 10 || argv->value.VS._1.VStr != nullptr))
        {
            Multiname propName;
            Traits* ownTraits = (Traits*)this->pTraits.pObject;
            Namespace* publicNamespace = (Namespace*)((VM*)ownTraits->pVM)->PublicNamespace.pObject;
            AS3_Multiname_ctor(&propName, publicNamespace, argv);

            unsigned int index;
            if (GFx_AS3_GetVectorInd((CheckResult*)&check, &propName, &index)->Result && index == 0)
            {
                AS3_Value_SetBool(&result, true);

                unsigned int nameFlags = propName.Name.Flags;
                if (static_cast<int>(nameFlags & 0x1F) > 9)
                {
                    unsigned char weakRef = static_cast<unsigned char>(nameFlags >> 9);
                    if ((weakRef & 1) != 0)
                        AS3_Value_ReleaseWeakRef(&propName.Name);
                    else
                        AS3_Value_ReleaseInternal(&propName.Name);
                }

                GASRefCountBase* pObject = propName.Obj.pObject;
                if (pObject != nullptr && ((unsigned char)(__int64)pObject & 1) == 0)
                {
                    unsigned int refCount = pObject->RefCount;
                    if ((refCount & 0x3FFFFF) != 0)
                    {
                        pObject->RefCount = refCount - 1;
                        AS3_RefCountBaseGC_ReleaseInternal(pObject);
                    }
                }
                return;
            }

            unsigned int nameFlags = propName.Name.Flags;
            if (static_cast<int>(nameFlags & 0x1F) > 9)
            {
                unsigned char weakRef = static_cast<unsigned char>(nameFlags >> 9);
                if ((weakRef & 1) != 0)
                    AS3_Value_ReleaseWeakRef(&propName.Name);
                else
                    AS3_Value_ReleaseInternal(&propName.Name);
            }

            GASRefCountBase* pObject = propName.Obj.pObject;
            if (pObject != nullptr && ((unsigned char)(__int64)pObject & 1) == 0)
            {
                unsigned int refCount = pObject->RefCount;
                if ((refCount & 0x3FFFFF) != 0)
                {
                    pObject->RefCount = refCount - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(pObject);
                }
            }
        }
    }

    unsigned int resultFlags = result.Flags;
    if (static_cast<int>(resultFlags & 0x1F) > 9)
    {
        unsigned char weakRef = static_cast<unsigned char>(resultFlags >> 9);
        if ((weakRef & 1) != 0)
            AS3_Value_ReleaseWeakRef(&result);
        else
            AS3_Value_ReleaseInternal(&result);
    }

    result.Flags &= ~0x1Fu;
    result.Flags |= 1u;

    ValueStruct payload;
    payload._1.VBool = false;
    result.value.VS._1 = payload._1;
    Value2* pSecond = &payload._2;
    result.value.VS._2 = *pSecond;
}
}   // namespace f4m_142178760

// @f4 0x1421798c0
// Scaleform::GFx::AS3::Instances::fl::XML::AS3setLocalName   as3_obj_xml.cpp:3948
namespace f4m_1421798d0 {
struct RefCounted_1421768b0;

struct Counted_1421798d0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint32_t refCount;                  
};

struct Holder_1421798d0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
    Counted_1421798d0* counted;         
};

struct Source_1421798d0 {
    uint8_t flags;                      
    uint8_t unk01;                      
    uint16_t unk02;                     
    uint32_t unk04;                     
    uint64_t unk08;                     
    Holder_1421798d0* holder;           
};

struct Outer_1421798d0 {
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
    void* inner;                        
};

struct Local_1421798d0 {
    uint64_t unk00;                     
};

struct TempResult_1421798d0 {
    uint64_t unk00;                     
    Counted_1421798d0* counted;         
};

struct FlagResult_1421798d0 {
    uint8_t flag;                       
};

class Context_1421798d0 {
public:
    virtual void virt00();
    virtual void virt01();
    virtual void virt02();
    virtual void virt03();
    virtual void virt04();
    virtual void virt05();
    virtual void virt06();
    virtual void virt07();
    virtual void virt08();
    virtual void virt09();
    virtual void virt0a();
    virtual void virt0b();
    virtual void virt0c();
    virtual void virt0d();
    virtual void virt0e();
    virtual void virt0f();
    virtual void virt10();
    virtual void virt11();
    virtual void virt12();
    virtual void virt13();
    virtual void virt14();
    virtual void virt15();
    virtual void virt16();
    virtual void virt17();
    virtual void virt18();
    virtual void virt19();
    virtual uint32_t getType();

    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    Outer_1421798d0* outer;             
    uint64_t unk30;                     
    uint64_t unk38;                     
    Counted_1421798d0* counted;         
};

bool GFx_AS3_IsQNameObject(Source_1421798d0* source);
void AS3_Value_Convert2String(Source_1421798d0* source, Local_1421798d0* local, Counted_1421798d0** slot);
FlagResult_1421798d0* GFx_AS3_IsValidName(Local_1421798d0* local, Counted_1421798d0** slot);
void* VM_Error_ctor(void*, uint32_t, void*);
void AS3_VM_ThrowTypeError(void* inner, void* value);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);

void fl_XML_AS3setLocalName(Context_1421798d0* context, void* unused, Source_1421798d0* source)
{
    Local_1421798d0 local;

    uint32_t kind = context->getType();
    if (kind == 2 || kind == 3)
        return;

    void* inner = context->outer->inner;

    if (GFx_AS3_IsQNameObject(source)) {
        Counted_1421798d0* newCounted = source->holder->counted;
        ++newCounted->refCount;
        Counted_1421798d0* oldCounted = context->counted;
        if (--oldCounted->refCount == 0)
            GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1421768b0*>(oldCounted));
        context->counted = newCounted;
    } else {
        if (source->flags & 0x1f)
            AS3_Value_Convert2String(source, &local, &context->counted);
    }

    if (GFx_AS3_IsValidName(&local, &context->counted)->flag == 0) {
        TempResult_1421798d0 temp;
        void* value = VM_Error_ctor(&temp, 0x45d, inner);
        AS3_VM_ThrowTypeError(inner, value);
        Counted_1421798d0* counted = temp.counted;
        if (--counted->refCount == 0)
            GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1421768b0*>(counted));
    }
}
}   // namespace f4m_1421798d0

// @f4 0x14217d450
// Scaleform::GFx::AS3::Instances::fl::RegExp::AS3test   as3_obj_regexp.cpp:233
namespace f4m_14217d460 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

void __declspec(noalias) AS3_RefCountBaseGC_ReleaseInternal(void*);
void __declspec(noalias) fl_RegExp_AS3exec(void*, void*);

void fl_RegExp_AS3test(void* apArg1, Object* apArg2)
{
    Object2* pobj = 0;
    fl_RegExp_AS3exec(apArg1, &pobj);
    apArg2->m0 = (pobj != 0);
    if (pobj == 0)
        return;
    if ((((unsigned __int64)pobj) & 1) != 0)
        return;
    if ((pobj->m20 & 0x3fffff) == 0)
        return;
    pobj->m20 = pobj->m20 - 1;
    return AS3_RefCountBaseGC_ReleaseInternal(pobj);
}
}   // namespace f4m_14217d460

// @f4 0x14217d4d0
// Scaleform::GFx::AS3::Instances::fl::XML::AS3text   as3_obj_xml.cpp:4056
namespace f4m_14217d4e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36(Object6*, int, int);
    uint8_t pad8[0x20];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x38];
    Object4* m38;
};

struct Object4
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
    virtual Object5* vf12(void*, void*);
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8;
};

struct Object6
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char DAT_142ec25a0[];
void AS3_Instance_ctor(void*, void*);
void* AS3_Traits_Alloc(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*);

void fl_XML_AS3text(Object* apArg1, Object7* apArg2)
{
    Object5* result = (Object5*)(apArg1->m28->m80->m38->vf12(apArg2, apArg1->m28->m80));
    void* value2 = result->mc8;
    Object6* result2;
    Object6* created = (Object6*)AS3_Traits_Alloc(value2);
    if (created != 0)
    {
        AS3_Instance_ctor(created, value2);
        created->m0 = DAT_142ec25a0;
        created->m40 = 0;
        created->m48 = 0;
        created->m50 = 0;
        created->m58 = 0;
        created->m60 = 0;
        created->m68 = 0;
        result2 = created;
    }
    else
    {
        result2 = created;
    }
    if ((void*)result2 != (void*)apArg2->m0)
    {
        if (apArg2->m0 != 0)
        {
            if ((((unsigned __int64)apArg2->m0) & 1) != 0)
            {
                apArg2->m0 = (Object8*)((uint8_t*)apArg2->m0 - 1);
            }
            else
            {
                if ((apArg2->m0->m20 & 0x3fffff) != 0)
                {
                    void* value7 = apArg2->m0;
                    apArg2->m0->m20 = apArg2->m0->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value7);
                }
            }
        }
        apArg2->m0 = (Object8*)result2;
    }
    apArg1->vf36(result2, 0 + 2, 0);
}
}   // namespace f4m_14217d4e0

// @f4 0x14217dd70
// Scaleform::GFx::AS3::InstanceTraits::fl::String::AS3toLowerCase   as3_obj_string.cpp:862
namespace f4m_14217dd80 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {

    unsigned char reserved[0x18];
    unsigned int RefCount;
    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString {
public:
    ASStringNode* pNode;
};

class ASConstString : public ASString {
public:
    ASStringNode* ToLowerNode() const;
};

class ASStringManager {
public:
    unsigned char reserved[0x40];
    ASStringNode EmptyNode;
};

class StringManager {
public:
    unsigned char reserved[0x208];
    ASStringManager* pManager;
};

namespace AS3 {

class CheckResult {
public:
    unsigned char flag;
    operator bool() const { return flag != 0; }
};

class Value {
public:
    unsigned long Flags;
    unsigned char Bonus[8];
    union {
        void* pObject;
        unsigned char bytes[16];
    } value;
    CheckResult Convert2String(ASString&) const;
    void Assign(const ASString&);
};

class VM {
public:
    unsigned char reserved0[0x10];
    StringManager& StringManagerRef;
    unsigned char reserved1[0x1f0];
};

class ThunkInfo {
public:
    unsigned char reserved[48];
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14217dd80
void fl_String_AS3toLowerCase(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                   unsigned int argc, const Value* argv)
{
    ASConstString thisStr;
    thisStr.pNode = &vm.StringManagerRef.pManager->EmptyNode;
    ++thisStr.pNode->RefCount;

    if (_this.Convert2String(thisStr)) {
        ASString lowered;
        lowered.pNode = thisStr.ToLowerNode();
        ++lowered.pNode->RefCount;
        result.Assign(lowered);
        lowered.pNode->Release();
    }
    thisStr.pNode->Release();
    (void)ti;
    (void)argc;
    (void)argv;
}
}   // namespace f4m_14217dd80

// @f4 0x14217e730
// Scaleform::GFx::AS3::Instances::fl::XML::AS3toString   as3_obj_xml.cpp:3490
namespace f4m_14217e740 {
struct RefCounted_1421768b0;

struct LocalData_14217e740 {
    char* first;
    void* second;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct RefObject_14217e740 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Holder_14217e740 {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020;
    uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048;
    uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068; uint64_t unk070;
    uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8; uint64_t unk0c0;
    uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8; uint64_t unk0e0; uint64_t unk0e8;
    uint64_t unk0f0; uint64_t unk0f8; uint64_t unk100; uint64_t unk108; uint64_t unk110;
    uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160;
    uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188;
    uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0;
    uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8;
    uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200;
    void* unk208;
};

struct SubObject_14217e740 {
    uint64_t unk00;
    uint64_t unk08;
    Holder_14217e740* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

struct Intermediate_14217e740 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    SubObject_14217e740* unk80;
};

class Context_14217e740 {
public:
    virtual void unk00();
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0(LocalData_14217e740* data, int mode);

    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    Intermediate_14217e740* field28;
};

extern char DAT_142c4bb83[];

void Scaleform_StringBuffer_ctor(LocalData_14217e740* data, void* source);
void Scaleform_StringBuffer_dtor(LocalData_14217e740* data);
RefObject_14217e740* GFx_ASStringManager_CreateStringNode(void* factory, char* name, void* tag);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);

static inline void ReleaseRef14217e740_14217e740(RefObject_14217e740* object)
{
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421768b0*)object);
}

void fl_XML_AS3toString(Context_14217e740* context, RefObject_14217e740** outSlot)
{
    Intermediate_14217e740* intermediate = context->field28;
    SubObject_14217e740* sub = intermediate->unk80;

    LocalData_14217e740 local;
    Scaleform_StringBuffer_ctor(&local, sub->unk30);
    context->unkc0(&local, 0);

    char* name = local.first ? local.first : DAT_142c4bb83;
    void* tag = local.second;
    void* factory = sub->unk10->unk208;

    RefObject_14217e740* result = GFx_ASStringManager_CreateStringNode(factory, name, tag);
    result->refCount += 2;

    ReleaseRef14217e740_14217e740(*outSlot);
    *outSlot = result;
    ReleaseRef14217e740_14217e740(result);

    Scaleform_StringBuffer_dtor(&local);
}
}   // namespace f4m_14217e740

// @f4 0x14217eda0
// Scaleform::GFx::AS3::InstanceTraits::fl::String::AS3toUpperCase   as3_obj_string.cpp:882
namespace f4m_14217edb0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ASStringNode
{
    char  pad[0x18];
    int   RefCount;
    char  tail[0x28];
    void  GFx_ASStringNode_ReleaseNode();
};

struct ASString
{
    ASStringNode* pNode;
};

struct CheckResult
{
    char Status;
};

struct Value
{
    char data[0x20];
};

struct StringManager
{
    char  pad[0x208];
    char* strBase;
};

struct VM
{
    char           pad[0x10];
    StringManager* sm;
    char           tail[0x2d0];
};

union TempSlot
{
    CheckResult   check;
    ASStringNode* node;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;

extern "C" {
CheckResult*  AS3_Value_Convert2String(const Value* self, CheckResult* out, ASString* str);
ASStringNode* GFx_ASConstString_ToUpperNode(ASString* str);
void          AS3_Value_Assign(Value* self, ASStringNode** str);
}

void fl_String_AS3toUpperCase(void* ti, VM& vm, const Value& self, Value& result,
                    unsigned int argc, const Value* argv)
{
    TempSlot slot;
    ASString thisStr;

    thisStr.pNode = reinterpret_cast<ASStringNode*>(vm.sm->strBase + 0x40);
    ++thisStr.pNode->RefCount;

    CheckResult* cr = AS3_Value_Convert2String(&self, &slot.check, &thisStr);
    if (cr->Status != 0)
    {
        slot.node = GFx_ASConstString_ToUpperNode(&thisStr);
        ++slot.node->RefCount;
        AS3_Value_Assign(&result, &slot.node);
        ASStringNode* upperNode = slot.node;
        if (--upperNode->RefCount == 0)
            upperNode->GFx_ASStringNode_ReleaseNode();
    }
    ASStringNode* lastNode = thisStr.pNode;
    if (--lastNode->RefCount == 0)
        lastNode->GFx_ASStringNode_ReleaseNode();
}
}   // namespace f4m_14217edb0

// @f4 0x14217f480
// Scaleform::GFx::AS3::InstanceTraits::fl::String::AS3valueOf   as3_obj_string.cpp:924
namespace f4m_14217f490 {
struct RefCounted_1421768b0;

struct ScrapItem_14217f490
{
    uint32_t flags;              
    uint8_t unk04[28];           
};

struct RefCounted_14217f490
{
    uint8_t unk00[0x18];         
    int32_t refCount;            
};

struct Local_14217f490
{
    uint64_t unk00;              
    RefCounted_14217f490* item;  
};

void AS3_VM_ThrowTypeError(void* collection, void* value);
void* VM_Error_ctor(void*,uint32_t,void*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421768b0*);
void AS3_Value_Assign_2(void*,void*);

void fl_String_AS3valueOf(void* unused, void* collection, ScrapItem_14217f490* item, void* owner)
{
    if ((item->flags & 0x1F) != 0x0A)
    {
        Local_14217f490 local;
        void* value = VM_Error_ctor((void*)&local, 0x422, collection);
        AS3_VM_ThrowTypeError(collection, value);

        RefCounted_14217f490* ref = local.item;
        if (--ref->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_1421768b0*)ref);
        return;
    }
    return AS3_Value_Assign_2(owner, (void*)item);
}
}   // namespace f4m_14217f490

// @f4 0x14217f670
// Scaleform::Hash<Scaleform::GFx::AS3::Instances::fl::ConstStringKey,Scaleform::GFx::AS3::ClassInfo const *,Scaleform::GFx::AS3::Instances::fl::ConstStringHashFn,Scaleform::AllocatorGH<Scaleform::GFx::A   sf_hash.h:1300
namespace f4m_14217f680 {
namespace Scaleform
{
class String
{
public:
    static unsigned __int64 BernsteinHashFunction(const void* pdataIn, unsigned __int64 size,
                                                  unsigned __int64 seed = 5381);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;

namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    const char* pChar;
};

class ConstStringHashFn;
}
}
}
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF;
    struct NodeAltHashF;

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key, size_t hashValue)
    {
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template <class CRef>
    void Add(const CRef& key, size_t hashValue)
    {
        BaseType::Add(this, key, hashValue);
    }
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    void Add(const C& key, const U& value);

    Container mHash;
};

typedef GFx::AS3::Instances::fl::ConstStringKey AddKey;
typedef const GFx::AS3::ClassInfo* AddValue;
typedef GFx::AS3::Instances::fl::ConstStringHashFn AddHashF;
typedef AllocatorGH<AddKey, 328> AddAllocator;
typedef HashNode<AddKey, AddValue, AddHashF> AddNode;
typedef HashsetCachedNodeEntry<AddNode, AddNode::NodeHashF> AddEntry;
typedef HashSet<AddNode, AddNode::NodeHashF, AddNode::NodeAltHashF, AddAllocator, AddEntry> AddSet;

// src: PC_PDB_2019 0x14217f680
template <>
void Hash<AddKey, AddValue, AddHashF, AddAllocator, AddNode, AddEntry, AddSet>::Add(
    const AddKey& key, const AddValue& value)
{
    const char* chars = key.pChar;
    AddNode::NodeRef e;
    e.pFirst = &key;
    e.pSecond = &value;
    const size_t length = strlen(chars);
    mHash.Add(e, String::BernsteinHashFunction(chars, length));
}
}
}   // namespace f4m_14217f680

// @f4 0x14217f6c0
// Scaleform::GFx::AS3::NamespaceArray::Add   as3_obj_xml.cpp:93
namespace f4m_14217f6d0 {
// src: PC_PDB_2019 0x14217f6d0
namespace Scaleform {

class ASStringNode_14217f6d0;

namespace GFx {

class ASString
{
public:
    bool operator==(const ASString& rhs) const { return pNode == rhs.pNode; }
    ASStringNode_14217f6d0* pNode;
};

namespace AS3 {

class GASRefCountBase
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        AS3_RefCountBaseGC_ReleaseInternal();
    }
    void AS3_RefCountBaseGC_ReleaseInternal() const throw(); // RefCountBaseGC<328>::ReleaseInternal
    char pad00[0x20];
    unsigned int RefCount;       // +0x20
    unsigned int pad24;
};

template <class T> class SPtr
{
public:
    SPtr(T* p) : pObject(p) { if (p) p->AddRef(); }
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr()
    {
        if (pObject && ((unsigned __int64)pObject & 1) == 0)
            pObject->Release();
    }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
};

namespace Instances { namespace fl {
class Namespace : public GASRefCountBase
{
public:
    __int64 Kind : 4;            // +0x28
    unsigned __int64 IsInterface : 1;
    void* VMRef;                 // +0x30
    ASString Uri;                // +0x38
};
} }

template <class T> class ArrayDH_14217f6d0
{
public:
    void Scaleform_ArrayDataBase_ResizeNoConstruct_3(const void* pheapAddr, unsigned __int64 newSize) throw(); // ArrayDataBase<...>::ResizeNoConstruct
    unsigned __int64 GetSize() const { return Size; }
    T& operator[](unsigned __int64 i) { return Data[i]; }
    void PushBack(const T& val)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_3(pHeap, Size + 1);
        T* p = Data + Size - 1;
        if (p)
            new (p) T(val);
    }
    T* Data;                     // +0x00
    unsigned __int64 Size;       // +0x08
    unsigned __int64 Capacity;   // +0x10
    const void* pHeap;           // +0x18
};

class NamespaceArray
{
public:
    void Add(Instances::fl::Namespace& other, bool checkUnique);
    ArrayDH_14217f6d0<SPtr<Instances::fl::Namespace> > Namespaces;
};

void NamespaceArray::Add(Instances::fl::Namespace& other, bool checkUnique)
{
    if (checkUnique)
    {
        for (unsigned __int64 i = 0; i < Namespaces.GetSize(); ++i)
        {
            const Instances::fl::Namespace& ns = *Namespaces[i];
            if (ns.Uri == other.Uri && ns.Kind == other.Kind)
                return;
        }
    }
    Namespaces.PushBack(SPtr<Instances::fl::Namespace>(&other));
}

} } }
}   // namespace f4m_14217f6d0

// @f4 0x14217f780
// Scaleform::GFx::AS3::Instances::fl::XMLElement::AddAttr   as3_obj_xml.cpp:1518
namespace f4m_14217f790 {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };
template<class T, int N> struct AllocatorLH {};

class MemoryHeap
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Alloc(size_t size, const void* pAllocInfo);
};

namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    long RefCount;
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    char pad00[0x30];
    MemoryHeap* pMemHeap;           // 0x30
};

namespace Instances { namespace fl { class Namespace; class XML; class XMLAttr; } }
namespace InstanceTraits {
class Traits
{
public:
    char pad00[0x80];
    VM* pVM;                        // 0x80
};
}

namespace Instances { namespace fl { class XMLAttr; } }

template <int N>
class RefCountBaseGC
{
public:
    uint32_t RefCount;
private:
    friend class Instances::fl::XMLAttr;
    void ReleaseInternal() const throw();
};

namespace Instances { namespace fl {

class XMLAttr : public RefCountBaseGC<328>
{
public:
    XMLAttr(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, const ASString& v, XML* parent) throw();
    char pad[0x20 - 4];
    uint32_t refCountFlags;         // 0x20

    void AddRef()
    {
        refCountFlags = (refCountFlags + 1) & 0x8fbfffff;
    }
    void Release()
    {
        uint32_t c = refCountFlags;
        if (c & 0x3FFFFF)
        {
            refCountFlags = c - 1;
            ReleaseInternal();
        }
    }
};

} }

template <class T>
class SPtr
{
public:
    explicit SPtr(T* p) throw() : pObject(p) {}
    SPtr(const SPtr& o) throw() : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() throw()
    {
        if (pObject && !((uintptr_t)pObject & 1))
            pObject->Release();
    }
    T* pObject;
};

}}

template<class T, class A, class P>
class ArrayDataBase : public A
{
public:
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) throw();
    T* Data;
    unsigned __int64 Size;
    P Policy;

    void PushBack(const T& val) throw()
    {
        ResizeNoConstruct(this, Size + 1);
        ::new (Data + Size - 1) T(val);
    }
};

namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class XML
{
public:
    char pad00[0x28];
    InstanceTraits::Traits* pTraits;        // 0x28
    char pad30[0x40];
    ArrayDataBase<SPtr<XMLAttr>, AllocatorLH<SPtr<XMLAttr>, 2>, ArrayDefaultPolicy> Attrs;   // 0x70
};

class XMLElement : public XML
{
public:
    void AddAttr(Namespace& ns, const ASString& n, const ASString& v);
};

// src: PC_PDB_2019 0x14217f790
void XMLElement::AddAttr(Namespace& ns, const ASString& n, const ASString& v)
{
    InstanceTraits::Traits& traits = *pTraits;
    void* mem = traits.pVM->pMemHeap->Alloc(0x60, 0);
    XMLAttr* raw = mem ? new (mem) XMLAttr(traits, ns, n, v, this) : 0;
    SPtr<XMLAttr> attr(raw);
    Attrs.PushBack(attr);
}

}}}}}
}   // namespace f4m_14217f790

// @f4 0x142180210
// Scaleform::GFx::AS3::NamespaceArray::AddUnique   as3_obj_xml.cpp:38
namespace f4m_142180220 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int N>
struct AllocatorDH {
    void* Heap;
};

template <class T, class Allocator, class Policy>
class ArrayDataBase {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void ResizeNoConstruct(const void* heap, unsigned __int64 newCount);
};

template <class T, int N, class Policy>
class ArrayDH {
public:
    ArrayDataBase<T, AllocatorDH<T, N>, Policy> Data;
    AllocatorDH<T, N> Alloc;
};

namespace GFx { namespace AS3 {

class NamespaceArray;

template <unsigned HeapId>
class RefCountBaseGC {
    char Reserved[0x20];
    unsigned int RefCount;

    void ReleaseInternal() const;

public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8fbfffffu;
    }
    void Release()
    {
        if (!((unsigned __int64)this & 1) && (RefCount & 0x3fffffu)) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
public:
    T* Ptr;
};

namespace Instances { namespace fl {

class Namespace : public RefCountBaseGC<328> {
public:
    char Pad0[4];
    unsigned char Flags;
    char Pad1[0xf];
    void* URI;
};

}}

class NamespaceArray {
public:
    ArrayDH<SPtr<Instances::fl::Namespace>, 2, ArrayDefaultPolicy> Namespaces;

    // src: PC_PDB_2019 0x142180220
    void AddUnique(const NamespaceArray& other);
};

void NamespaceArray::AddUnique(const NamespaceArray& other)
{
    typedef Instances::fl::Namespace Namespace;
    unsigned __int64 count = other.Namespaces.Data.Size;
    for (unsigned __int64 i = 0; i < count; ++i) {
        Namespace* ns = other.Namespaces.Data.Data[i].Ptr;
        bool duplicate = false;
        for (unsigned __int64 j = 0; j < Namespaces.Data.Size; ++j) {
            Namespace* existing = Namespaces.Data.Data[j].Ptr;
            if (existing->URI == ns->URI && ((existing->Flags ^ ns->Flags) & 0xf) == 0) {
                duplicate = true;
                break;
            }
        }
        if (duplicate)
            continue;

        if (ns)
            ns->AddRef();
        Namespaces.Data.ResizeNoConstruct(Namespaces.Alloc.Heap, Namespaces.Data.Size + 1);
        SPtr<Namespace>* slot = &Namespaces.Data.Data[Namespaces.Data.Size - 1];
        if (slot) {
            slot->Ptr = ns;
            if (ns)
                ns->AddRef();
        }
        if (ns)
            ns->Release();
    }
}

}} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142180220

// @f4 0x142180320
// Scaleform::GFx::AS3::Impl::SparseArray::AdjustValueHLowInd   as3_obj_array.cpp:671
namespace f4m_142180330 {
struct Variant_142180330 {
    int32_t bits;                
    uint64_t value;              
    uint64_t extra;              
};

void AS3_Value_ReleaseWeakRef(uint32_t* flags, uint32_t value);
void AS3_Value_ReleaseInternal(uint32_t* flags, uint32_t value);

struct Element_142180330 {
    uint64_t unk00;              
    Variant_142180330 variant;   
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;
};

struct Object_142180330 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    Element_142180330 elements[1]; 
};

struct Owner_142180330 {
    uint64_t unk00;                   
    uint64_t index;                   
    uint64_t limit;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    uint64_t unk30;                   
    uint64_t unk38;                   
    uint64_t unk40;                   
    uint64_t unk48;                   
    uint64_t unk50;                   
    Object_142180330* collection; 
};

int64_t Scaleform_HashSetBase_findIndexAlt(Object_142180330** collection, uint64_t* index);
void Scaleform_HashSetBase_RemoveAlt_2(Object_142180330** collection, uint64_t* index);
void AS3_Value_Assign_2(Variant_142180330* out, Variant_142180330* in);

void Impl_SparseArray_AdjustValueHLowInd(Owner_142180330* owner)
{
    int bits = 0;
    Variant_142180330 variant;
    variant.bits = bits;
    variant.value = 0;

    while (owner->index <= owner->limit) {
        int64_t pos = Scaleform_HashSetBase_findIndexAlt(&owner->collection, &owner->index);
        if (pos >= 0) {
            Element_142180330* element = &owner->collection->elements[pos];
            if (element) {
                AS3_Value_Assign_2(&variant, &element->variant);
                bits = variant.bits;
                if (((uint8_t)bits & 0x1f) != 0)
                    break;
                Scaleform_HashSetBase_RemoveAlt_2(&owner->collection, &owner->index);
                bits = variant.bits;
            }
        }
        ++owner->index;
    }

    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            reinterpret_cast<void (*)(Variant_142180330*)>(AS3_Value_ReleaseWeakRef)(&variant);
        else
            reinterpret_cast<void (*)(Variant_142180330*)>(AS3_Value_ReleaseInternal)(&variant);
    }
}
}   // namespace f4m_142180330

// @f4 0x142180aa0
// Scaleform::GFx::AS3::Instances::fl::XMLElement::AppendChild   as3_obj_xml.cpp:1008
namespace f4m_142180ab0 {
void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void* array, void* arrayBase, uint64_t count);

struct RefCounted_142180ab0
{
    char pad00[0x20];
    uint32_t flags;     
};

struct ArrayHolder_142180ab0
{
    RefCounted_142180ab0** data;    
    uint64_t size;                  
    uint64_t capacity;              
};

struct Owner_142180ab0
{
    char pad00[0x88];
    ArrayHolder_142180ab0 array;    
};

void fl_XMLElement_AppendChild_2(Owner_142180ab0* self, RefCounted_142180ab0** source)
{
    ArrayHolder_142180ab0* array = &self->array;

    uint64_t count = array->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(array, array, count + 1);

    uint64_t index = array->size;
    RefCounted_142180ab0** slot = &array->data[index - 1];
    if (slot != 0)
    {
        RefCounted_142180ab0* value = *source;
        *slot = value;
        if (value != 0)
        {
            uint32_t flags = value->flags;
            flags = (flags + 1) & 0x8fbfffff;
            value->flags = flags;
        }
    }
}
}   // namespace f4m_142180ab0

// @f4 0x142180b80
// Scaleform::GFx::AS3::Instances::fl::XMLList::Apppend   as3_obj_xmllist.cpp:989
namespace f4m_142180b90 {
struct Object_142180b90
{
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint32_t flags;    
};

struct RefArray_142180b90
{
    Object_142180b90** data;    
    uint64_t count;                        
};

struct Target_142180b90
{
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
    RefArray_142180b90 array;       
};

struct Source_142180b90
{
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
    Object_142180b90** data;    
    uint64_t count;                       
};
void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void*,void*,uint64_t);

void fl_XMLList_Apppend(Target_142180b90* target, Source_142180b90* source)
{
    uint64_t count = source->count;
    for (uint64_t i = 0; i < count; ++i)
    {
        RefArray_142180b90* array = &target->array;
        Object_142180b90** slot = &source->data[i];
        Scaleform_ArrayDataBase_ResizeNoConstruct_2((void*)array, (void*)array, array->count + 1);
        Object_142180b90** dest = &array->data[array->count - 1];
        if (dest != 0)
        {
            Object_142180b90* value = *slot;
            *dest = value;
            if (value != 0)
                value->flags = (value->flags + 1) & 0x8fbfffffU;
        }
    }
}
}   // namespace f4m_142180b90

// @f4 0x142180e40
// Scaleform::GFx::AS3::Value::Assign   as3_obj_function.cpp:883
namespace f4m_142180e50 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { class Function { public: char pad[0x20]; unsigned long RefCount; void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; } }; }

class Value
{
public:
    enum KindType { kNamespace = 9, kFunction = 14 };
    enum { kKindMask = 0x1f };

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    KindType GetKind() const { return KindType(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal() throw();
    void Assign(Instances::Function* v);

    unsigned long Flags;
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw();
};

// src: PC_PDB_2019 0x142180e50
void Value::Assign(Instances::Function* v)
{
    if (IsRefCounted())
        Release();
    Flags = (Flags & ~kKindMask) | kFunction;
    VU t;
    t.VObj[0] = v;
    value = t;
    if (v)
        v->AddRef();
}

}}}
}   // namespace f4m_142180e50

// @f4 0x142180f20
// Scaleform::GFx::AS3::Value::Assign   as3_obj_function.cpp:901
namespace f4m_142180f30 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void AS3_Value_ReleaseInternal(Value* value);

class GASRefCountBase
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

private:
    char padding[32];
    unsigned int RefCount;
};

namespace Instances
{
class FunctionBase : public Scaleform::GFx::AS3::GASRefCountBase
{
    char padding[44];
};

class ThunkFunction : public FunctionBase
{
};
}

class Value
{
public:
    void Assign(Instances::ThunkFunction* v);

private:
    enum Kind
    {
        kThunkFunction = 0xf,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(void* p) : pValue(p) {}
        void* pValue;
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x142180f30
void Value::Assign(Instances::ThunkFunction* v)
{
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal(this);
    }
    Flags = (Flags & ~kKindMask) | kThunkFunction;
    const VU number(v);
    value = number;
    if (v)
        v->AddRef();
}
}
}
}
}   // namespace f4m_142180f30

// @f4 0x142180f90
// Scaleform::GFx::AS3::Value::AssignUnsafe   as3_obj_function.cpp:892
namespace f4m_142180fa0 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t RefCount;   // 20
};
namespace Instances { namespace fl { class Namespace : public RefCountBaseGC<328> {}; } }
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject, kClass, kThunk, kThunkFunction, kNamespace };
    union VU {
        VU() {}
        VU(Instances::fl::Namespace* v) : VNs(v) {}
        Instances::fl::Namespace* VNs;
        struct { void* _1; void* _2; } VS;
    };
    void AssignUnsafe(Instances::fl::Namespace* v);
    void SetKind(KindType k) { Flags = (Flags & ~0x1fu) | k; }
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142180fa0
void Value::AssignUnsafe(Instances::fl::Namespace* v) {
    SetKind(kNamespace);
    value = VU(v);
    if (v)
        v->AddRef();
}
}   // namespace f4m_142180fa0

// @f4 0x142180ff0
// Scaleform::GFx::AS3::Value::AssignUnsafe   as3_obj_function.cpp:910
namespace f4m_142181000 {
// src: PC_PDB_2019 0x142181000

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

namespace Instances
{

// The thunk function object; only its reference count field is touched here.
class ThunkFunction
{
public:
    unsigned char m_unk000[0x20];  // 0x00
    unsigned int m_refCount;       // 0x20
};

}  // namespace Instances

class Value
{
public:
    void AssignUnsafe(Instances::ThunkFunction* v);

    unsigned long Flags;          // 0x00
    unsigned char m_unk008[0x08];  // 0x08

    union VU
    {
        Instances::ThunkFunction* m_pThunkFunction;
        unsigned __int64 m_words[2];
    };

    VU value;  // 0x10
};

void Value::AssignUnsafe(Instances::ThunkFunction* v)
{
    Flags = (Flags & ~0x10ul) | 0xful;

    VU payload;
    payload.m_pThunkFunction = v;
    value = payload;

    if (v)
        v->m_refCount = (v->m_refCount + 1) & 0x8fbfffff;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142181000

// @f4 0x142181240
// Scaleform::GFx::AS3::Instances::fl::AttrGetFirst::Call   as3_obj_xml.cpp:824
namespace f4m_142181250 {
struct Inner_142181250 {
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
    void** unk70;
};

struct Outer_142181250 {
    uint64_t unk00;
    Inner_142181250* inner;
    void* slot;
};

void AS3_SPtr_SetPtr_2(void** slot, void* item);

bool fl_AttrGetFirst_Call(Outer_142181250* outer, uint64_t index)
{
    if (outer->slot == 0)
    {
        Inner_142181250* inner = outer->inner;
        void** slot = &outer->slot;
        void* item = inner->unk70[index];
        AS3_SPtr_SetPtr_2(slot, item);
    }
    return true;
}
}   // namespace f4m_142181250

// @f4 0x142181290
// Scaleform::GFx::AS3::Instances::fl::ChildGet::Call   as3_obj_xml.cpp:877
namespace f4m_1421812a0 {
namespace Scaleform {
template<class T, int Stat> struct AllocatorLH;
struct ArrayDefaultPolicy {
    size_t Capacity;
};

template<class T, class Allocator, class Policy> class ArrayDataBase {
public:
    T* Data;
    size_t Size;
    Policy CapacityPolicy;
    void ResizeNoConstruct(const void* heapAddress, size_t newSize);
};

template<class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
    typedef T ValueType;
    void PushBack(const T& value) {
        this->ResizeNoConstruct(this, this->Size + 1);
        new (this->Data + (this->Size - 1)) T(value);
    }
};
template<class DataType> class ArrayBase {
    DataType Data;
public:
    typedef typename DataType::ValueType ValueType;
    const ValueType& operator[](size_t index) const { return Data.Data[index]; }
    void PushBack(const ValueType& value) { Data.PushBack(value); }
};
template<class T, int Stat = 2, class Policy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, Policy> > {};

namespace GFx {
struct ASStringNode;
class ASString { ASStringNode* pNode; };
namespace AS3 {
template<int Stat> class RefCountCollector;
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    mutable unsigned countFlags;
public:
    typedef void (*VisitChild)(RefCountCollector<Stat>*, const RefCountBaseGC**);
    virtual void ForEachChild_GC(RefCountCollector<Stat>*, VisitChild) const;
    virtual ~RefCountBaseGC();
    void AddRef_Unsafe() const { countFlags = (countFlags + 1) & 0x8fbfffffu; }
};
class GASRefCountBase : public RefCountBaseGC<328> {};

template<class T> class SPtr {
    T* pObject;
public:
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject)
            pObject->AddRef_Unsafe();
    }
    ~SPtr();
};
class Traits;
class Value;
class Object : public GASRefCountBase {
    struct DynAttrsKey;
    struct UserDataHolder;
    struct DynamicPropertyTable;
    SPtr<Traits> pTraits;
    DynamicPropertyTable* dynamicProperties;
    UserDataHolder* pUserData;
};
class Instance : public Object {};
namespace Instances { namespace fl {
class Object : public Instance {};
class Namespace;
class XMLAttr;
class XML : public Object {
    ASString name;
    SPtr<XML> parent;
};
class ChildGet;
class XMLElement : public XML {
    friend class ChildGet;
    SPtr<Namespace> elementNamespace;
    ArrayLH<SPtr<Namespace> > namespaces;
    ArrayLH<SPtr<XMLAttr> > attributes;
    ArrayLH<SPtr<XML> > children;
public:
    class CallBack {
    public:
        virtual ~CallBack();
        virtual bool Call(size_t index) = 0;
    };
};
class XMLList : public Object {
    friend class ChildGet;
    SPtr<Object> targetObject;
    ASStringNode* targetProperty;
    SPtr<Namespace> targetNamespace;
    ArrayLH<SPtr<XML> > list;
};
class ChildGet : public XMLElement::CallBack {
    XMLElement& element;
    XMLList& result;
public:
    virtual bool Call(size_t index);
};

// src: PC_PDB_2019 0x1421812a0
bool ChildGet::Call(size_t index)
{
    result.list.PushBack(element.children[index]);
    return true;
}
}}}}}
}   // namespace f4m_1421812a0

// @f4 0x142181440
// Scaleform::GFx::AS3::Classes::fl::Error::Call   as3_obj_error.cpp:208
namespace f4m_142181450 {
class Value;

class CallTarget
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Forward(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

void fl_Error_Call(void* pThis, const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    ((CallTarget*)pThis)->Forward(result, argc, argv, false);
}
}   // namespace f4m_142181450

// @f4 0x142181460
// Scaleform::GFx::AS3::Classes::Function::Call   as3_obj_function.cpp:98
namespace f4m_142181470 {
class Value;

class CallTarget
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Forward(Value& result, unsigned int argc, const Value* const argv, bool flag);
};

void Classes_Function_Call(void* pThis, const Value& thisVal, Value& result, unsigned int argc, const Value* const argv)
{
    ((CallTarget*)pThis)->Forward(result, argc, argv, false);
}
}   // namespace f4m_142181470

// @f4 0x142181560
// Scaleform::GFx::AS3::Instances::fl::GlobalObject::Call   as3_obj_global.cpp:124
namespace f4m_142181570 {
struct RefObj_142181570 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint32_t refCount; 
    uint32_t unk1c; 
};

struct Local_142181570 {
    uint64_t unk00; 
    RefObj_142181570* object; 
};

struct Mid_142181570 {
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
    void* unk80; 
};

struct Outer_142181570 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    Mid_142181570* unk28; 
};

void* VM_Error_ctor(Local_142181570* out, int id, void* obj);
void AS3_VM_ThrowTypeError(void* obj, void* result);
void GFx_ASStringNode_ReleaseNode(RefObj_142181570* obj);

void fl_GlobalObject_Call(Outer_142181570* self)
{
    Mid_142181570* mid = self->unk28;
    void* obj = mid->unk80;

    Local_142181570 local;
    void* result = VM_Error_ctor(&local, 0x3ee, obj);
    AS3_VM_ThrowTypeError(obj, result);

    RefObj_142181570* refObj = local.object;
    if (--refObj->refCount == 0)
        GFx_ASStringNode_ReleaseNode(refObj);
}
}   // namespace f4m_142181570

// @f4 0x142181770
// Scaleform::GFx::AS3::Classes::fl::String::Call   as3_obj_string.cpp:1161
namespace f4m_142181780 {
// src: PC_PDB_2019 0x142181780
// Scaleform::GFx::AS3::Classes::fl::String::Call
// Forwards the call to the class-object base implementation.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
};

// The shared base of the AS3 class objects; the forwarded call sits after the
// inherited virtuals.
class Class
{
public:
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual void s3();
	virtual void s4();
	virtual void s5();
	virtual void s6();
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual void s10();
	virtual void s11();
	virtual void CallInternal(Value& result, unsigned int argc, Value const* const argv, bool abFlag = false);   // 0x60
};

namespace Classes
{
namespace fl
{

class String : public Class
{
private:
	virtual void Call(Value const& value, Value& result, unsigned int argc, Value const* const argv);
};

}   // namespace fl
}   // namespace Classes

void Classes::fl::String::Call(Value const& value, Value& result, unsigned int argc, Value const* const argv)
{
	CallInternal(result, argc, argv);
}

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_142181780

// @f4 0x142181790
// Scaleform::GFx::AS3::Classes::fl::XML::Call   as3_obj_xml.cpp:5016
namespace f4m_1421817a0 {
struct Variant_142180330;

struct Intermediate_1421817a0
{
    uint8_t unk00[0x80];              
    void* source;                     
};

struct Result_1421817a0
{
    uint8_t unk00[0x70];              
    uint8_t flags;                    
    uint8_t unk71[7];                 
    uint32_t type;                    
};

struct Object_1421817a0
{
    virtual void unk00();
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
    virtual void unk60(void* arg, uint32_t count, void* context, bool extra);

    uint8_t unk08data[0x20];          
    Intermediate_1421817a0* link;     
};

Result_1421817a0* AS3_VM_GetValueTraits(void* source, void* context);
void AS3_Value_Assign_2(Variant_142180330*,Variant_142180330*);

// src: PC_PDB_2019 0x1421817a0
void fl_XML_Call(Object_1421817a0* object, void* unused, void* arg, uint32_t count, void* context)
{
    Intermediate_1421817a0* intermediate = object->link;
    void* source = intermediate->source;

    if (count != 0)
    {
        Result_1421817a0* result = AS3_VM_GetValueTraits(source, context);
        uint8_t bits = (uint8_t)(result->flags >> 5);
        bits = (uint8_t)~bits;
        if ((bits & 1) != 0 && result->type == 13)
            return AS3_Value_Assign_2((Variant_142180330*)arg, (Variant_142180330*)context);
    }

    object->unk60(arg, count, context, false);
}
}   // namespace f4m_1421817a0

// @f4 0x142181820
// Scaleform::GFx::AS3::Classes::fl::XMLList::Call   as3_obj_xmllist.cpp:1970
namespace f4m_142181830 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

class Class {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void Call(const Value& __formal, Value& result, unsigned argc, const Value* const argv);
    virtual void CallImpl(Value& result, unsigned argc, const Value* const argv, bool isConstruct);
};

namespace Classes {
namespace fl {

class int_ : public Class {
public:
    virtual void Call(const Value& __formal, Value& result, unsigned argc, const Value* const argv);
};

} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142181830
void Scaleform::GFx::AS3::Classes::fl::int_::Call(const Scaleform::GFx::AS3::Value& __formal,
                                                  Scaleform::GFx::AS3::Value& result, unsigned argc,
                                                  const Scaleform::GFx::AS3::Value* const argv)
{
    CallImpl(result, argc, argv, false);
}
}   // namespace f4m_142181830

// @f4 0x142181bb0
// Scaleform::GFx::AS3::XMLParser::CharacterDataExpatCallback   as3_obj_xml.cpp:654
namespace f4m_142181bc0 {
extern void AS3_XMLParser_SetNodeKind(uint64_t, uint64_t);
extern void GFx_ASString_Append(uint64_t, uint64_t, uint64_t);

void AS3_XMLParser_CharacterDataExpatCallback(int64_t argument1,uint64_t argument2,int argument3)
{
  AS3_XMLParser_SetNodeKind((uint64_t)(argument1), (uint64_t)(2));
  GFx_ASString_Append((uint64_t)(argument1 + 0x40), (uint64_t)(argument2), (uint64_t)((int64_t)argument3));
  return;
}
}   // namespace f4m_142181bc0

// @f4 0x142182150
// Scaleform::GFx::AS3::ClassTraits::Function::Coerce   as3_obj_function.cpp:1015
namespace f4m_142182160 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Traits
			{
			public:
				enum TraitsType
				{
					Traits_Function = 9
				};

				// Bit 5 of the flag byte marks traits that are not instance traits.
				bool IsInstanceTraits() const { return ((Flags >> 5) & 1) == 0; }
				TraitsType GetTraitsType() const { return TraitsKind; }

				char pad00[0x70];
				unsigned char Flags;
				char pad71[0x78 - 0x71];
				TraitsType TraitsKind;
			};

			class Object
			{
			public:
				const Traits& GetTraits() const { return *pTraits; }

				char pad00[0x28];
				Traits* pTraits;
			};

			class Value
			{
			public:
				// Kind values from the executable; the names are reasoned from Scaleform 4's AS3 value kinds.
				enum KindType
				{
					kThunk = 5,
					kVTableInd = 7,
					kObject = 12,
					kFunction = 14,
					kThunkFunction = 15,
					kThunkClosure = 16,
					kVTableIndClosure = 17
				};

				KindType GetKind() const { return (KindType)(Flags & 0x1f); }
				Object* GetObject() const { return pObject; }
				void Assign(const Value& other);

				unsigned long Flags;
				void* Bonus;
				Object* pObject;
				void* pExtra;
			};

			namespace ClassTraits
			{
				class Traits
				{
				public:
					virtual ~Traits();
					virtual bool Coerce(const Value& value, Value& result) const;

					bool CoerceValue(const Value& value, Value& result) const;
				};

				class Function : public Traits
				{
				public:
					virtual bool Coerce(const Value& value, Value& result) const;
				};

				// src: PC_PDB_2019 0x142182160
				bool Function::Coerce(const Value& value, Value& result) const
				{
					switch (value.GetKind())
					{
					case Value::kThunk:
					case Value::kVTableInd:
					case Value::kFunction:
					case Value::kThunkFunction:
					case Value::kThunkClosure:
					case Value::kVTableIndClosure:
						result.Assign(value);
						return true;
					case Value::kObject:
						if (value.GetObject())
						{
							const AS3::Traits& tr = value.GetObject()->GetTraits();
							if (tr.GetTraitsType() == AS3::Traits::Traits_Function && tr.IsInstanceTraits())
							{
								result.Assign(value);
								return true;
							}
						}
						break;
					default:
						break;
					}
					return CoerceValue(value, result);
				}
			}
		}
	}
}
}   // namespace f4m_142182160

// @f4 0x142183020
// Scaleform::GFx::AS3::InstanceTraits::fl::String::Compare   as3_obj_string.cpp:1089
namespace f4m_142183030 {
namespace Scaleform {

namespace UTF8Util {

// Returns the next UTF-8 character and advances the buffer past it.
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);

// Same as DecodeNextChar_Advance0, but leaves the buffer on the terminating
// zero character instead of stepping over it.
inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
    if (ch == 0)
        (*putf8Buffer)--;
    return ch;
}

}  // namespace UTF8Util

namespace GFx {

class ASStringNode
{
public:
    const char* pData;
    unsigned    Size;
    unsigned    HashFlags;
    int         RefCount;
};

class ASString;

class ASConstString
{
protected:
    ASStringNode* pNode;

public:
    explicit ASConstString(ASStringNode* pnode) : pNode(pnode) {}

    const char* ToCStr() const { return pNode->pData; }

    bool operator == (const ASConstString& str) const { return pNode == str.pNode; }
    bool operator != (const ASConstString& str) const { return pNode != str.pNode; }
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) {}

    bool operator == (const ASString& str) const { return pNode == str.pNode; }
    bool operator != (const ASString& str) const { return pNode != str.pNode; }
};

namespace AS3 {
namespace InstanceTraits {
namespace fl {

class String
{
public:
    static long Compare(Scaleform::GFx::ASString& l, Scaleform::GFx::ASString& r);
};

// src: PC_PDB_2019 0x142183030
long String::Compare(Scaleform::GFx::ASString& l, Scaleform::GFx::ASString& r)
{
    long result = 0;

    if (l == r)
        return 0;

    const char* l_str = l.ToCStr();
    const char* r_str = r.ToCStr();

    // Character by character, since the difference in character values is
    // part of the result.
    unsigned long l_char = Scaleform::UTF8Util::DecodeNextChar(&l_str);
    unsigned long r_char = Scaleform::UTF8Util::DecodeNextChar(&r_str);

    while (!result && l_char && r_char)
    {
        result = r_char - l_char;

        if (!result)
        {
            l_char = Scaleform::UTF8Util::DecodeNextChar(&l_str);
            r_char = Scaleform::UTF8Util::DecodeNextChar(&r_str);
        }
    }

    if (!result && l_char != r_char)
    {
        // Equal so far, but one of the strings ended here.
        if (r_char == 0)
            result = -1;
        else
            result = 1;
    }

    return result;
}

}  // namespace fl
}  // namespace InstanceTraits
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142183030

// @f4 0x142183210
// Scaleform::GFx::AS3::Classes::Function::Construct   as3_obj_function.cpp:104
namespace f4m_142183220 {
namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 0x1421aca00; reference count layout inferred from its callers.
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    int RefCount;

    void ReleaseNode();
};

// src: reasoned name for the string handle owned by VM::Error.
class ASString
{
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0) {
            node->ReleaseNode();
        }
    }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Value;

// src: PC_PDB_2019 0x14205fb80
class VM
{
public:
    // src: reasoned name for rejecting arguments to the Function constructor.
    enum ErrorID {
        FunctionConstructorArgumentsError = 0x42a
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID Id;
        ASString Message;
    };
};

extern "C" void AS3_VM_ThrowEvalError(VM* vm, const VM::Error& error);

// src: reasoned partial layout through the owning virtual machine.
class Traits
{
public:
    virtual ~Traits();

    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    VM* pVM;
};

// src: PC_PDB_2019 0x1420863e0; traits member inferred from the access to the virtual machine.
class Class
{
public:
    virtual void Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall);

protected:
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    Traits* pTraits;
};

namespace Classes {

class Function : public Class
{
public:
    virtual void Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall);
};

// src: PC_PDB_2019 0x142183220
void Function::Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall)
{
    if (argc > 0) {
        VM& vm = *pTraits->pVM;
        AS3_VM_ThrowEvalError(&vm, VM::Error(VM::FunctionConstructorArgumentsError, vm));
        return;
    }
    Class::Construct(_this, argc, argv, extCall);
}

}
}
}
}
}   // namespace f4m_142183220

// @f4 0x142183280
// Scaleform::GFx::AS3::Instances::FunctionBase::Construct   as3_obj_function.cpp:277
namespace f4m_142183290 {
namespace Scaleform {
template <class T> class Pickable
{
public:
    T* pV;
    Pickable(T* v) : pV(v) {}
    Pickable(const Pickable& s) : pV(s.pV) {}
};
namespace GFx {
namespace AS3 {

class Object;
class Value
{
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* value[2];
    void Pick(Object* v);
};

class VM;
class Traits_1
{
public:
    char pad[0x80];
    VM* pVM;
};

class Object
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
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);
    virtual void v21(Value& result, unsigned int argc, const Value* argv, bool);
    char pad[0x20];
    Traits_1* pTraits;
};

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
}

class VM
{
public:
    Pickable<Instances::fl::Object> MakeObject() const;
};

namespace Instances {
class FunctionBase : public fl::Object
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool);
};

// src: PC_PDB_2019 0x142183290
void FunctionBase::Construct(Value& result, unsigned int argc, const Value* argv, bool)
{
    Traits_1* t = pTraits;
    VM& vm = *t->pVM;
    result.Pick(vm.MakeObject().pV);
    v21(result, argc, argv, true);
}
}
}
}
}
}   // namespace f4m_142183290

// @f4 0x142183300
// Scaleform::GFx::AS3::Instances::fl::GlobalObject::Construct   as3_obj_global.cpp:118
namespace f4m_142183310 {
struct Local_142181570;
struct RefObj_142181570;

struct RefCounted_142183310
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint32_t refCount;   
};

struct TempResult_142183310
{
    void* unk00;                     
    RefCounted_142183310* unk08;     
};

struct Holder_142183310
{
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
    void* unk80;     
};

struct Owner_142183310
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    Holder_142183310* unk28;     
};
void* VM_Error_ctor(Local_142181570*,int,void*);
void AS3_VM_ThrowTypeError(void* obj, void* result);
void GFx_ASStringNode_ReleaseNode(RefObj_142181570*);

void fl_GlobalObject_Construct(Owner_142183310* self)
{
    Holder_142183310* holder = self->unk28;
    void* obj = holder->unk80;
    TempResult_142183310 temp;
    void* result = VM_Error_ctor((Local_142181570*)&temp, 0x3ef, obj);
    AS3_VM_ThrowTypeError(obj, result);
    RefCounted_142183310* ref = temp.unk08;
    if (--ref->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObj_142181570*)ref);
}
}   // namespace f4m_142183310

// @f4 0x142183d20
// Scaleform::GFx::AS3::Classes::fl::XMLList::Construct   as3_obj_xmllist.cpp:1952
namespace f4m_142183d30 {
void AS3_Value_Assign_2(__int64, __int64);
void AS3_Class_Construct(__int64, __int64, int, __int64, unsigned char);
__int64 AS3_VM_GetValueTraits(__int64, __int64);

void fl_XMLList_Construct(__int64 obj, __int64 value, int value2, __int64 value3, unsigned char flag)
{
    __int64 value4;
    __int64 ptr;
    if (value2 == (unsigned int)1) {
        value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80);
        ptr = AS3_VM_GetValueTraits(value4, value3);
        if (*(int*)((char*)ptr + 0x78) == 14) {
            if (((unsigned char)(unsigned int)value2 & (unsigned char)~(unsigned char)((unsigned char)(unsigned int)*(unsigned char*)((char*)ptr + 0x70) >> 5)) != 0) {
                AS3_Value_Assign_2(value, value3);
                goto done;
            }
        }
    }
    AS3_Class_Construct(obj, value, (unsigned int)value2, value3, (unsigned char)(unsigned int)flag);
    done:
    return;
}
}   // namespace f4m_142183d30

// @f4 0x142184030
// Scaleform::GFx::AS3::InstanceTraits::fl::CreateStringFromCStr   as3_obj_string.cpp:965
namespace f4m_142184040 {
struct RefCounted_142184040 {
    uint8_t pad[0x18];
    long refCount;
};

struct Owner_142184040 {
    uint8_t pad[0x208];
    RefCounted_142184040* table;
};

RefCounted_142184040* GFx_ASStringManager_CreateStringNode(RefCounted_142184040* table, const char* str, intptr_t length);

RefCounted_142184040** InstanceTraits_fl_CreateStringFromCStr(RefCounted_142184040** out, Owner_142184040* owner, const char* str, const char* end)
{
    int length;
    if (end == 0)
        length = (int)strlen(str);
    else
        length = (int)(end - str);
    if (length >= 1)
    {
        RefCounted_142184040* result = GFx_ASStringManager_CreateStringNode(owner->table, str, length);
        *out = result;
        ++result->refCount;
        return out;
    }
    RefCounted_142184040* empty = reinterpret_cast<RefCounted_142184040*>(reinterpret_cast<uint8_t*>(owner->table) + 0x40);
    *out = empty;
    ++empty->refCount;
    return out;
}
}   // namespace f4m_142184040

// @f4 0x1421846c0
// Scaleform::GFx::AS3::Instances::fl::XML::DeepCopy   as3_obj_xml.cpp:4270
namespace f4m_1421846d0 {
extern void fl_XML_MakeInstance(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t fl_XML_DeepCopy(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  fl_XML_MakeInstance((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument1 + 0x40), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_1421846d0

// @f4 0x1421846f0
// Scaleform::GFx::AS3::Instances::fl::XMLAttr::DeepCopy   as3_obj_xml.cpp:3029
namespace f4m_142184700 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    void* m50; // +0x50
    unsigned char m58; // +0x58
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30; // +0x30
};

struct Object4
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
    virtual void* vf10(int, int);
};

struct Object5
{
    void* m0; // +0x0
};

void* fl_XMLAttr_ctor(void*, void*, void*, void*, void*, void*);

void* fl_XMLAttr_DeepCopy(Object* apArg1, Object5* apArg2, void* apArg3)
{
    void* value = apArg1->m28;
    void* value2 = apArg1->m50;
    void* result = apArg1->m28->m80->m30->vf10(0 + 0x60, 0);
    if (result != 0)
    {
        void* result2 = fl_XMLAttr_ctor(result, value, value2, &apArg1->m40, &apArg1->m58, apArg3);
        apArg2->m0 = result2;
    }
    else
    {
        apArg2->m0 = 0;
    }
    return apArg2;
}
}   // namespace f4m_142184700

// @f4 0x142184790
// Scaleform::GFx::AS3::Instances::fl::XMLComment::DeepCopy   as3_obj_xml.cpp:3110
namespace f4m_1421847a0 {
// src: PC_PDB_2019 type names and XML layout, with inferred fields for the allocator and reference counts.
namespace Scaleform
{
struct AllocInfo;
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;
    struct RootStats;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void getUserDebugStats(RootStats* stats) const;
    virtual void releaseCachedMem();
    virtual void ultimateCheck();
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
};

class ASString
{
public:
    ASString(const ASString& text) : pNode(text.pNode)
    {
        ++pNode->RefCount;
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class VM
{
    uintptr_t VMFlags;
    void* File;
    void* Movie;
    void* UI;
    void* StringManager;
    void* Collector;

public:
    MemoryHeap* pHeap;
};

namespace InstanceTraits
{
class Traits
{
    void* VirtualMethods;
    void* GCNext;
    void* GCPrev;
    void* Collector;
    uintptr_t RefCount;
    void* Parent;
    void* Name;
    void* Namespace;
    void* Constructor;
    void* Slots;
    void* VTable;
    void* Interfaces;
    void* TypeInfo;
    uintptr_t Flags;
    uintptr_t FixedMemSize;
    void* Class;

public:
    VM* pVM;
};
}

class Instance
{
public:
    Instance(InstanceTraits::Traits& traits) throw();
    virtual ~Instance();

    void AddRef() const
    {
        const unsigned refCountMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & refCountMask;
    }

protected:
    void* GCNext;
    void* GCPrev;
    void* Collector;
    mutable unsigned RefCount;
    InstanceTraits::Traits* pTraits;
    void* Prototype;
    void* DynamicSlots;
};

template <class T>
class SPtr
{
public:
    explicit SPtr(T* value) : pObject(value)
    {
        if (pObject)
            pObject->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: XML and XMLComment dispatch tables.
extern const void* const DAT_142ec1950[];
extern const void* const DAT_142ec23d0[];

class Object : public Instance
{
protected:
    Object(InstanceTraits::Traits& traits) : Instance(traits) {}
};

class XML : public Object
{
public:
    virtual Pickable<XML> DeepCopy(XML* parent);

protected:
    XML(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : Object(traits), Text(InitializeText(text)), Parent(parent)
    {
    }

    const ASString& InitializeText(const ASString& text)
    {
        const void* table = DAT_142ec1950;
        memcpy(static_cast<void*>(this), &table, sizeof(table));
        return text;
    }

    ASString Text;
    SPtr<XML> Parent;
};

class XMLComment : public XML
{
public:
    XMLComment(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : XML(traits, text, parent)
    {
        const void* table = DAT_142ec23d0;
        memcpy(static_cast<void*>(this), &table, sizeof(table));
    }

    virtual Pickable<XML> DeepCopy(XML* parent);

    static void operator delete(void* memory, MemoryHeap* heap);

    static void* operator new(size_t size, MemoryHeap* heap) throw()
    {
        return heap->Alloc(size, nullptr);
    }
};

// src: PC_PDB_2019 0x1421847a0
Pickable<XML> XMLComment::DeepCopy(XML* parent)
{
    InstanceTraits::Traits& traits = *pTraits;
    return Pickable<XML>(new (traits.pVM->pHeap) XMLComment(traits, Text, parent));
}
}
}
}
}
}
}   // namespace f4m_1421847a0

// @f4 0x142184850
// Scaleform::GFx::AS3::Instances::fl::XMLElement::DeepCopy   as3_obj_xml.cpp:1724
namespace f4m_142184860 {
namespace Scaleform {

// src: PC_PDB_2019 0x142184860
template <class T>
class Pickable {
public:
    Pickable(T* pointer) : pV(pointer) {}
    T* GetPtr() const { return pV; }

private:
    T* pV;
};

// src: PC_PDB_2019 0x14210ebf0
class RefCountVImpl {
public:
    void AddRef();
    void Release();
};

struct AllocInfo;
struct HeapDesc;
class MemoryHeap {
public:
    // src: reasoned names for heap services and unconfirmed virtual slots
    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimit(size_t);
    virtual void SetLimitHandler(void*);
    virtual void AddRef();
    virtual void Release();
    virtual void HeapService6();
    virtual void HeapService7();
    virtual void HeapService8();
    virtual void HeapService9();
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    size_t Capacity; // src: size policy follows the array's data and size
};

// src: PC_PDB_2019 0x1420cbbf0
template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    void ResizeNoConstruct(const void* heapAddress, size_t size);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

template <class T, int Stat, class SizePolicy>
class ArrayLH {
public:
    size_t GetSize() const { return Storage.Size; }
    const T& operator[](size_t index) const { return Storage.Data[index]; }
    void PushBack(const T& item)
    {
        Storage.ResizeNoConstruct(this, Storage.Size + 1);
        new (&Storage.Data[Storage.Size - 1]) T(item);
    }

private:
    ArrayDataBase<T, AllocatorLH<T, Stat>, SizePolicy> Storage;
};

namespace GFx {

class ASStringManager;

// src: PC_PDB_2019 0x1421aca00, layout inferred from string reference operations
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode();

private:
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    void Release() { pNode->Release(); }

    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        node->AddRef();
        pNode->Release();
        pNode = node;
        return *this;
    }

private:
    ASStringNode* pNode;
};

// src: reasoned names for the string manager and its embedded empty node
class ASStringManager {
public:
    ASString CreateEmptyString() { return ASString(&EmptyStringNode); }

private:
    MemoryHeap* pHeap;
    void* pStringSet;
    void* pNodePages;
    void* pTextPages;
    void* pFreeNodes;
    void* pFreeText;
    uintptr_t ReservedManagerState;
    uintptr_t ReservedPageState;
    ASStringNode EmptyStringNode;
};

namespace AS3 {

class VM;
class Class;
namespace Instances {
namespace fl {
class XML;
class XMLAttr;
class Namespace;
}
}

namespace Abc {
enum NamespaceKind { NS_Public };
}

// src: PC_PDB_2019 0x142063980, built-in string count from the constructor specialization
class StringManager {
public:
    ASString CreateEmptyString() const { return pManager->CreateEmptyString(); }

private:
    ASStringNode* Builtins[65];
    ASStringManager* pManager;
};

// src: PC_PDB_2019 0x142080fd0
class Value {
public:
    static const Value& GetUndefined();
    void Assign(const Value& other);

private:
    uint64_t Flags;
    uint64_t Payload;
};

// src: PC_PDB_2019 0x1420b77d0, other member names inferred from use
class VM {
public:
    Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix) const;
    StringManager& GetStringManager() const { return *pStringManager; }
    MemoryHeap* GetHeap() const { return pHeap; }

private:
    uintptr_t ReservedVMState;
    uintptr_t ReservedExecutionState;
    StringManager* pStringManager;
    void* pUI;
    void* pCollector;
    void* pFileLoader;
    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x1420c6790, count and tag meanings inferred from reference operations
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() const
    {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }
    void Release() const
    {
        if ((reinterpret_cast<uintptr_t>(this) & 1) == 0 && (RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

protected:
    virtual ~RefCountBaseGC();
    virtual void ForEachChild_GC() const;
    virtual void Finalize_GC();

private:
    void ReleaseInternal() const;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    void* pCollector;
    mutable unsigned RefCount;
    unsigned RootIndex;
};

template <class T>
class SPtr {
public:
    template <class U>
    SPtr(const Pickable<U>& pointer) : pObject(static_cast<T*>(pointer.GetPtr())) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

private:
    T* pObject;
};

namespace InstanceTraits {

// src: PC_PDB_2019 0x142168280, VM member inferred from heap access
class Traits {
public:
    VM& GetVM() const { return *pVM; }

private:
    uintptr_t ReservedLifetimeState;
    uintptr_t ReservedCollectorLink;
    uintptr_t ReservedCollectorOwner;
    uintptr_t ReservedRootState;
    uintptr_t ReservedClassState;
    uintptr_t ReservedSlotState;
    uintptr_t ReservedSlotStorage;
    uintptr_t ReservedSlotCapacity;
    uintptr_t ReservedPropertyState;
    uintptr_t ReservedPropertyStorage;
    uintptr_t ReservedPropertyCapacity;
    uintptr_t ReservedNamespaceState;
    uintptr_t ReservedParentState;
    uintptr_t ReservedTypeState;
    uintptr_t ReservedMemberState;
    uintptr_t ReservedTraitState;
    VM* pVM;
};
}

namespace Classes {
namespace fl {

// src: reasoned names based on the XML settings used to filter copied children
class XML {
public:
    uintptr_t ReservedLifetimeState;
    uintptr_t ReservedCollectorLink;
    uintptr_t ReservedCollectorOwner;
    uintptr_t ReservedRootState;
    uintptr_t ReservedClassState;
    uintptr_t ReservedTraitState;
    uintptr_t ReservedSlotState;
    uintptr_t ReservedPrototypeState;
    uintptr_t ReservedConstructorState;
    uintptr_t ReservedMemberState;
    bool IgnoreComments;
    bool IgnoreProcessingInstructions;
};
}
}

namespace Instances {
namespace fl {

// src: PC_PDB_2019 0x14216cb90, names inferred from namespace assignment
class Namespace : public RefCountBaseGC<328> {
public:
    Namespace& operator=(const Namespace& other)
    {
        if (this != &other) {
            Prefix.Assign(other.Prefix);
            Uri = other.Uri;
            Kind = other.Kind;
            if (other.pOwner)
                other.pOwner->AddRef();
            if (pOwner)
                pOwner->Release();
            pOwner = other.pOwner;
        }
        return *this;
    }

private:
    uint64_t Kind : 4;
    uint64_t NamespaceFlags : 60;
    void* pFactory;
    ASString Uri;
    RefCountVImpl* pOwner;
    Value Prefix;
};

// src: PC_PDB_2019 XML hierarchy. Names of unused virtual slots are provisional.
class Object : public RefCountBaseGC<328> {
protected:
    virtual void AS3Constructor();
    virtual void Call();
    virtual void GetNextDynPropIndex();
    virtual void GetNextPropertyName();
    virtual void GetNextPropertyValue();
    virtual void GetDynamicProperty();
    virtual void FindDynamicSlot();
    virtual void AddDynamicSlotValuePair();
    virtual void InitializeOnDemand();
    virtual void HasProperty();
    virtual void GetProperty();
    virtual void SetProperty();
    virtual void DeleteProperty();
    virtual void ExecutePropertyUnsafe();
    virtual void GetDescendants();
    virtual void ObjectService18();
    virtual void ObjectService19();
    virtual void ObjectService20();
    virtual void ObjectService21();
    virtual void ObjectService22();
    virtual void ObjectService23();
    virtual void ObjectService24();
    virtual void ObjectService25();

    InstanceTraits::Traits* pTraits;
    void* pSlots;
    void* pVTable;
};

class XML : public Object {
public:
    enum Kind { kComment = 3, kProcessingInstruction = 4 };

    virtual Kind GetKind() const;
    virtual void GetName();
    virtual void GetNamespace();
    virtual void GetInScopeNamespaces();
    virtual void FindNamespaceByPrefix();
    virtual void FindNamespaceByURI();
    virtual void GetChildIndex();
    virtual void GetAttributes();
    virtual void ToXMLString();
    virtual Pickable<XML> DeepCopy(XML* parent);

protected:
    ASString Text;
    SPtr<XML> Parent;
};

class XMLAttr : public XML {};

class XMLElement : public XML {
public:
    XMLElement(InstanceTraits::Traits& traits, Namespace& ns, const ASString& text, XML* parent);
    virtual Pickable<XML> DeepCopy(XML* parent);

    void* operator new(size_t size, MemoryHeap* heap)
    {
        return heap->Alloc(size, 0);
    }
    void operator delete(void* memory, MemoryHeap* heap);
    void operator delete(void* memory);

private:
    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
    ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
};

}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

extern Classes::fl::XML& AS3_Traits_GetConstructor(const InstanceTraits::Traits* traits);

namespace Instances {
namespace fl {

extern XMLElement* fl_XMLElement_ctor(void* memory, InstanceTraits::Traits& traits, Namespace& ns, const ASString& text,
                                 XML* parent);

// src: PC_PDB_2019 0x142184860
Pickable<XML> XMLElement::DeepCopy(XML* parent)
{
    Namespace& ns = *Ns;
    InstanceTraits::Traits& traits = *pTraits;
    void* memory = traits.GetVM().GetHeap()->Alloc(sizeof(XMLElement), 0);
    XMLElement* copy = memory ? fl_XMLElement_ctor(memory, traits, ns, Text, parent) : 0;

    const size_t attrCount = Attrs.GetSize();
    for (size_t i = 0; i < attrCount; ++i) {
        SPtr<XMLAttr> attr = Attrs[i]->DeepCopy(copy);
        copy->Attrs.PushBack(attr);
        attr.Release();
    }

    const size_t childCount = Children.GetSize();
    for (size_t i = 0; i < childCount; ++i) {
        const Classes::fl::XML& settings = AS3_Traits_GetConstructor(&traits);
        if (Children[i]->GetKind() == kComment && settings.IgnoreComments)
            continue;
        if (Children[i]->GetKind() == kProcessingInstruction && settings.IgnoreProcessingInstructions)
            continue;

        SPtr<XML> child = Children[i]->DeepCopy(copy);
        copy->Children.PushBack(child);
        child.Release();
    }

    for (size_t i = 0; i < Namespaces.GetSize(); ++i) {
        VM& vm = pTraits->GetVM();
        ASString uri = vm.GetStringManager().CreateEmptyString();
        Pickable<Namespace> ns = vm.MakeNamespace(Abc::NS_Public, uri, Value::GetUndefined());
        uri.Release();
        SPtr<Namespace> entry = ns;
        *entry = *Namespaces[i];
        copy->Namespaces.PushBack(entry);
        entry.Release();
    }

    return Pickable<XML>(copy);
}

}
}
}
}
}
}   // namespace f4m_142184860

// @f4 0x142184cb0
// Scaleform::GFx::AS3::Instances::fl::XMLProcInstr::DeepCopy   as3_obj_xml.cpp:3052
namespace f4m_142184cc0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30; // +0x30
};

struct Object4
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
    virtual void* vf10(int, int);
};

struct Object5
{
    void* m0; // +0x0
};

void* fl_XMLProcInstr_ctor(void*, void*, void*, void*, void*);

void* fl_XMLProcInstr_DeepCopy(Object* apArg1, Object5* apArg2, void* apArg3)
{
    void* value = apArg1->m28;
    void* result = apArg1->m28->m80->m30->vf10(0 + 0x58, 0);
    if (result != 0)
    {
        void* result2 = fl_XMLProcInstr_ctor(result, value, &apArg1->m40, &apArg1->m50, apArg3);
        apArg2->m0 = result2;
    }
    else
    {
        apArg2->m0 = 0;
    }
    return apArg2;
}
}   // namespace f4m_142184cc0

// @f4 0x142184d30
// Scaleform::GFx::AS3::Instances::fl::XMLText::DeepCopy   as3_obj_xml.cpp:2920
namespace f4m_142184d40 {
// src: PC_PDB_2019 type names and XML layout, with inferred fields for the allocator and reference counts.
namespace Scaleform
{
struct AllocInfo;
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;
    struct RootStats;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void getUserDebugStats(RootStats* stats) const;
    virtual void releaseCachedMem();
    virtual void ultimateCheck();
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
};

class ASString
{
public:
    ASString(const ASString& text) : pNode(text.pNode)
    {
        ++pNode->RefCount;
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class VM
{
    uintptr_t VMFlags;
    void* File;
    void* Movie;
    void* UI;
    void* StringManager;
    void* Collector;

public:
    MemoryHeap* pHeap;
};

namespace InstanceTraits
{
class Traits
{
    void* VirtualMethods;
    void* GCNext;
    void* GCPrev;
    void* Collector;
    uintptr_t RefCount;
    void* Parent;
    void* Name;
    void* Namespace;
    void* Constructor;
    void* Slots;
    void* VTable;
    void* Interfaces;
    void* TypeInfo;
    uintptr_t Flags;
    uintptr_t FixedMemSize;
    void* Class;

public:
    VM* pVM;
};
}

class Instance
{
public:
    Instance(InstanceTraits::Traits& traits) throw();
    virtual ~Instance();

    void AddRef() const
    {
        const unsigned refCountMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & refCountMask;
    }

protected:
    void* GCNext;
    void* GCPrev;
    void* Collector;
    mutable unsigned RefCount;
    InstanceTraits::Traits* pTraits;
    void* Prototype;
    void* DynamicSlots;
};

template <class T>
class SPtr
{
public:
    explicit SPtr(T* value) : pObject(value)
    {
        if (pObject)
            pObject->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: XML and XMLText dispatch tables.
extern const void* const DAT_142ec1950[];
extern const void* const DAT_142ec2050[];

class Object : public Instance
{
protected:
    Object(InstanceTraits::Traits& traits) : Instance(traits) {}
};

class XML : public Object
{
public:
    virtual Pickable<XML> DeepCopy(XML* parent);

protected:
    XML(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : Object(traits), Text(InitializeText(text)), Parent(parent)
    {
    }

    const ASString& InitializeText(const ASString& text)
    {
        const void* table = DAT_142ec1950;
        memcpy(static_cast<void*>(this), &table, sizeof(table));
        return text;
    }

    ASString Text;
    SPtr<XML> Parent;
};

class XMLText : public XML
{
public:
    XMLText(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : XML(traits, text, parent)
    {
        const void* table = DAT_142ec2050;
        memcpy(static_cast<void*>(this), &table, sizeof(table));
    }

    virtual Pickable<XML> DeepCopy(XML* parent);

    static void operator delete(void* memory, MemoryHeap* heap);

    static void* operator new(size_t size, MemoryHeap* heap) throw()
    {
        return heap->Alloc(size, nullptr);
    }
};

// src: PC_PDB_2019 0x142184d40
Pickable<XML> XMLText::DeepCopy(XML* parent)
{
    InstanceTraits::Traits& traits = *pTraits;
    return Pickable<XML>(new (traits.pVM->pHeap) XMLText(traits, Text, parent));
}
}
}
}
}
}
}   // namespace f4m_142184d40

// @f4 0x142184e10
// Scaleform::GFx::AS3::Instances::fl::XMLElement::DeleteByIndex   as3_obj_xml.cpp:2548
namespace f4m_142184e20 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(UPInt index) throw();
};

template <class T, int Stat, class SizePolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, SizePolicy> >
{
public:
    UPInt GetSize() const { return this->Size; }
    T& operator[](UPInt index) { return this->Data[index]; }
};

namespace GFx { namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x18];
public:
    virtual ~RefCountBaseGC() throw();
    uint32_t RefCount;
};

template <class T>
class SPtr
{
public:
    ~SPtr() throw()
    {
        if (pObject)
            Release();
    }
    void SetNull() throw()
    {
        T* old = pObject;
        if (old)
        {
            if ((uintptr_t)old & 1)
                pObject = (T*)((uintptr_t)old - 1);
            else if (old->RefCount & 0x3FFFFF)
            {
                old->RefCount = old->RefCount - 1;
                old->ReleaseInternal();
            }
            pObject = 0;
        }
    }
    void Release() throw()
    {
        T* p = pObject;
        if ((uintptr_t)p & 1)
            pObject = (T*)((uintptr_t)p - 1);
        else if (p->RefCount & 0x3FFFFF)
        {
            p->RefCount = p->RefCount - 1;
            p->ReleaseInternal();
        }
    }
    T* pObject;
};

namespace Instances { namespace fl {

class XML : public RefCountBaseGC<328>
{
public:
    char pad24[0x48 - 0x28];
    SPtr<XML> pParent;          // 0x48
};

class XMLElement : public XML
{
public:
    virtual void DeleteByIndex(UPInt ind);

    char pad50[0x88 - 0x50];
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;     // 0x88
};

// src: PC_PDB_2019 0x142184e20
void XMLElement::DeleteByIndex(UPInt ind)
{
    if (ind < Children.GetSize())
    {
        XML* pChild = Children[ind].pObject;
        if (pChild)
            pChild->pParent.SetNull();
        Children.RemoveAt(ind);
    }
}

} } } } }
}   // namespace f4m_142184e20

// @f4 0x142185090
// Scaleform::GFx::AS3::Instances::fl::XMLElement::DeleteProperty   as3_obj_xml.cpp:2073
namespace f4m_1421850a0 {
// src: PC_PDB_2019 0x1421850a0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values, template arguments)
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
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        void RemoveAt(unsigned __int64 index);

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum value)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (member, constructor, destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                bool Result;
            };

            // src: PDB 1.10.155 (member, GetKind, IsAttr)
            class Multiname
            {
            public:
                Abc::MultinameKind GetKind() const { return Kind; }
                // 8: the attribute flag of the kind
                bool IsAttr() const { return (static_cast<unsigned int>(GetKind()) & 0x8) != 0; }

                Abc::MultinameKind Kind;
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, operator=, SetPtr, Release, conversion)
            template <class T>
            class SPtr
            {
            public:
                SPtr& operator=(T* p) { return SetPtr(p); }

                SPtr& SetPtr(T* p)
                {
                    if (p != pObject)
                    {
                        if (p)
                        {
                            p->AddRef();
                        }
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                operator T*() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (base, slots, layout)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknownVirtual028();
                virtual void unknown030();
                virtual void unknown038();

            protected:
                virtual CheckResult DeleteProperty(const Multiname& prop_name);

            public:
                uint8_t unknown028[0x18];
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (base, members, SetParent, Matches)
                    class XML : public Object
                    {
                    public:
                        void SetParent(XML* parent) { Parent = parent; }
                        bool Matches(const Multiname& prop_name) const;

                        uint8_t unknown040[0x8];
                        SPtr<XML> Parent;
                    };

                    class XMLAttr : public XML
                    {
                    };

                    // src: PDB 1.10.155 (base, members, GetAttr, DeleteProperty)
                    class XMLElement : public XML
                    {
                    public:
                        XMLAttr* GetAttr(unsigned __int64 index) const { return Attrs[index]; }

                        uint8_t unknown050[0x20];
                        ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;

                    protected:
                        virtual CheckResult DeleteProperty(const Multiname& prop_name);
                    };

                    CheckResult XMLElement::DeleteProperty(const Multiname& prop_name)
                    {
                        // an attribute name deletes matching attributes
                        if (prop_name.IsAttr())
                        {
                            // removing one moves the rest down, so the index only advances past a kept one
                            for (unsigned __int64 index = 0; index < Attrs.GetSize();)
                            {
                                XMLAttr* attribute = GetAttr(index);
                                if (attribute->Matches(prop_name))
                                {
                                    attribute->SetParent(0);
                                    Attrs.RemoveAt(index);
                                }
                                else
                                {
                                    ++index;
                                }
                            }
                            return true;
                        }

                        // any other name deletes matching children
                        for (unsigned __int64 index = 0; index < Children.GetSize();)
                        {
                            XML* node = Children[index];
                            if (node->Matches(prop_name))
                            {
                                node->SetParent(0);
                                Children.RemoveAt(index);
                            }
                            else
                            {
                                ++index;
                            }
                        }
                        return true;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421850a0

// @f4 0x1421855f0
// Scaleform::GFx::AS3::XMLParser::EndElementExpatCallback   as3_obj_xml.cpp:625
namespace f4m_142185600 {
struct RefCounted_142084670;

struct Object2_142185600
{
    const char* text;                                       
};

struct Object_142185600
{
    uint64_t unk00;                                         
    uint64_t unk08;                                         
    uint64_t unk10;                                         
    Object_142185600* head;                                 
    uint32_t refCount;                                      
    uint8_t unk24[0x1c];                                    
    Object2_142185600* name;                            
    Object_142185600* next;                                 
    uint64_t count;                                         
};

void AS3_XMLParser_SetNodeKind(Object_142185600* object, int value);
void Scaleform_ArrayDataDH_Resize(Object_142185600** list, uint64_t index);
void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_142084670*);

static inline void IncRef_142185600(Object_142185600* object)
{
    uint32_t count = object->refCount;
    object->refCount = (count + 1) & 0x8fbfffff;
}

static inline void Release_142185600(Object_142185600* object)
{
    uint32_t count = object->refCount;
    if ((count & 0x3fffff) == 0)
        return;
    object->refCount = count - 1;
    AS3_RefCountBaseGC_ReleaseInternal((RefCounted_142084670*)object);
}

void AS3_XMLParser_EndElementExpatCallback(Object_142185600* local, const char* name)
{
    AS3_XMLParser_SetNodeKind(local, 1);
    Scaleform_ArrayDataDH_Resize(&local->next, local->count - 1);

    Object_142185600** slot = &local->head;
    while (*slot != 0)
    {
        Object_142185600* node = *slot;
        Object_142185600* next = node->next;
        if (next == 0)
            break;

        IncRef_142185600(next);
        if (&local != slot)
        {
            IncRef_142185600(next);
            Object_142185600* old = *slot;
            if (old != 0)
            {
                if (((uintptr_t)old & 1) != 0)
                    *slot = (Object_142185600*)((uintptr_t)old - 1);
                else
                    Release_142185600(old);
            }
            *slot = next;
        }

        if (strcmp(node->name->text, name) == 0)
        {
            if (((uintptr_t)next & 1) == 0)
                Release_142185600(next);
            return;
        }
        if (((uintptr_t)next & 1) == 0)
            Release_142185600(next);
    }
}
}   // namespace f4m_142185600

// @f4 0x142185a20
// Scaleform::GFx::AS3::Instances::fl::XMLAttr::EqualsInternal   as3_obj_xml.cpp:3014
namespace f4m_142185a30 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            enum Boolean3
            {
                boolean_undefined = 0,
                boolean_true = 1,
                boolean_false = 2
            };

            namespace Instances
            {
                namespace fl
                {
                    class XML
                    {
                    public:
                        virtual Boolean3 EqualsInternal(const XML& other);

                        uint8_t unknown008[0x50];
                        uint64_t unknown058;
                    };

                    class XMLAttr : public XML
                    {
                    };
                }
            }
        }
    }
}

Scaleform::GFx::AS3::Boolean3 fl_XMLAttr_EqualsInternal(
    Scaleform::GFx::AS3::Instances::fl::XMLAttr* object,
    const Scaleform::GFx::AS3::Instances::fl::XML& other)
{
    Scaleform::GFx::AS3::Boolean3 result =
        object->Scaleform::GFx::AS3::Instances::fl::XML::EqualsInternal(other);
    if (result == Scaleform::GFx::AS3::boolean_undefined)
    {
        result = (object->unknown058 == other.unknown058)
            ? Scaleform::GFx::AS3::boolean_true
            : Scaleform::GFx::AS3::boolean_false;
    }
    return result;
}
}   // namespace f4m_142185a30

// @f4 0x142185a60
// Scaleform::GFx::AS3::Instances::fl::XMLComment::EqualsInternal   as3_obj_xml.cpp:3148
namespace f4m_142185a70 {
int fl_XML_EqualsInternal();

int fl_XMLComment_EqualsInternal()
{
    int result = fl_XML_EqualsInternal();
    return (result == 0 ? 1 : result);
}
}   // namespace f4m_142185a70

// @f4 0x142185a80
// Scaleform::GFx::AS3::Instances::fl::XMLElement::EqualsInternal   as3_obj_xml.cpp:1525
namespace f4m_142185a90 {
namespace Scaleform {

// src: PC_PDB_2019 array type; capacity follows the size.
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

// src: PC_PDB_2019 type of the XML element arrays.
template <class T, int Stat, class Policy>
class ArrayLH
{
public:
    const T& operator[](size_t index) const { return Data[index]; }
    size_t GetSize() const { return Size; }
    const T* GetDataPtr() const { return Data; }

private:
    T* Data;
    size_t Size;
    Policy PolicyData;
};

namespace GFx {

struct ASStringNode;

// src: PC_PDB_2019 type name; equality compares interned string nodes.
class ASString
{
public:
    bool operator==(const ASString& other) const { return pNode == other.pNode; }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Traits;
class VM;

// src: reasoned names for the common object state preceding the XML fields.
class Object
{
public:
    virtual ~Object();

private:
    Object* pNext;
    Object* pPrev;
    uintptr_t RefCount;
    VM* pVM;
    Traits* pTraits;
    Object* pPrototype;
    void* pDynamicSlots;
};

// src: PC_PDB_2019 enum type; values inferred from the comparison paths.
enum Boolean3
{
    Boolean3_Undefined,
    Boolean3_True,
    Boolean3_False
};

// src: PC_PDB_2019 pointer type in the XML layouts.
template <class T>
class SPtr
{
public:
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }

private:
    T* pObject;
};

// src: PC_PDB_2019 return type of AbstractEqual.
class CheckResult
{
public:
    explicit CheckResult(bool succeeded) : Succeeded(succeeded) {}

private:
    bool Succeeded;
};

// src: PC_PDB_2019 member names; type and weak-reference masks identify retained values.
class Value
{
public:
    Value() : Flags(0), pWeakProxy(0) {}

    ~Value()
    {
        const uint32_t flags = Flags;
        const int kind = flags & KindMask;
        if (kind > LastPrimitiveKind)
        {
            const unsigned char weakRef = static_cast<unsigned char>(flags >> WeakRefShift);
            if (weakRef & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    void AssignUnsafe(Object* object) throw(); // Q14: These operations use the runtime's nonthrowing path.

private:
    enum
    {
        LastPrimitiveKind = 9,
        KindMask = 0x1f,
        WeakRefShift = 9
    };

    void ReleaseWeakRef() throw(); // Q14: These operations use the runtime's nonthrowing path.
    void ReleaseInternal() throw(); // Q14: These operations use the runtime's nonthrowing path.

    uint32_t Flags;
    void* pWeakProxy;
    uint64_t ValueData;
    uint64_t ExtraData;
};

CheckResult AbstractEqual(bool& result, const Value& left, const Value& right) throw(); // Q14: These operations use the runtime's nonthrowing path.

namespace Instances {
namespace fl {

// src: PC_PDB_2019 XML base class.
class Object : public AS3::Object
{
};

// src: PC_PDB_2019 type name; namespace equality compares the URI and kind.
class Namespace
{
public:
    bool operator==(const Namespace& other) const
    {
        return Uri == other.Uri && ((Flags ^ other.Flags) & KindMask) == 0;
    }

private:
    enum { KindMask = 0xf };

    virtual ~Namespace();

    Namespace* pNext;
    Namespace* pPrev;
    uintptr_t RefCount;
    VM* pVM;
    unsigned char Flags;
    unsigned UriHash;
    void* pFactory;
    ASString Uri;
};

// src: PC_PDB_2019 layout
class XML : public Object
{
public:
    virtual Boolean3 EqualsInternal(const XML& other);

protected:
    ASString Text;
    SPtr<XML> Parent;
};

// src: PC_PDB_2019 type name; content equality compares the name, namespace and text.
class XMLAttr : public XML
{
public:
    bool operator==(const XMLAttr& other) const
    {
        return Text == other.Text &&
               ((!Ns.GetPtr() && Ns.GetPtr() == other.Ns.GetPtr()) ||
                (Ns.GetPtr() && other.Ns.GetPtr() && *Ns == *other.Ns)) &&
               Data == other.Data;
    }

private:
    SPtr<Namespace> Ns;
    ASString Data;
};

// src: PC_PDB_2019 layout
class XMLElement : public XML
{
public:
    virtual Boolean3 EqualsInternal(const XML& other);

private:
    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
    ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
};

// src: PC_PDB_2019 0x142185a90
Boolean3 XMLElement::EqualsInternal(const XML& other)
{
    Boolean3 result = XML::EqualsInternal(other);
    if (result == Boolean3_Undefined)
    {
        const XMLElement& element = static_cast<const XMLElement&>(other);
        if (!(*Ns == *element.Ns))
            return Boolean3_False;

        const size_t attrCount = Attrs.GetSize();
        if (attrCount != element.Attrs.GetSize())
            return Boolean3_False;
        const size_t childCount = Children.GetSize();
        if (childCount != element.Children.GetSize())
            return Boolean3_False;

        for (size_t index = 0; index < attrCount; ++index)
        {
            const XMLAttr& attr = *Attrs[index];
            bool found = false;
            for (size_t match = 0; match < attrCount; ++match)
            {
                if (attr == *element.Attrs[match])
                {
                    found = true;
                    break;
                }
            }

            if (!found)
                return Boolean3_False;
        }

        for (size_t childIndex = 0; childIndex < childCount; ++childIndex)
        {
            bool equal;
            {
                Value right;
                right.AssignUnsafe(element.Children[childIndex].GetPtr());
                Value left;
                left.AssignUnsafe(Children[childIndex].GetPtr());
                AbstractEqual(equal, left, right);
            }
            if (!equal)
                return Boolean3_False;
        }

        result = Boolean3_True;
    }
    return result;

}

}
}
}
}
}
}   // namespace f4m_142185a90

// @f4 0x142185c80
// Scaleform::GFx::AS3::Instances::fl::XMLProcInstr::EqualsInternal   as3_obj_xml.cpp:3088
namespace f4m_142185c90 {
namespace Scaleform { namespace GFx { namespace AS3 {
enum Boolean3 { undefined3, true3, false3 };
namespace Instances { namespace fl {
class XML {
public:
    virtual ~XML();
    virtual Boolean3 EqualsInternal(const XML& other);
};
class XMLProcInstr : public XML {
public:
    virtual Boolean3 EqualsInternal(const XML& other);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* Target;   // 50 (ASString node)
};
}}
}}}

// src: PC_PDB_2019 0x142185c90
Scaleform::GFx::AS3::Boolean3 Scaleform::GFx::AS3::Instances::fl::XMLProcInstr::EqualsInternal(const XML& other) {
    Boolean3 result = XML::EqualsInternal(other);
    if (result == undefined3)
        result = Target == static_cast<const XMLProcInstr&>(other).Target ? true3 : false3;
    return result;
}
}   // namespace f4m_142185c90

// @f4 0x142185cc0
// Scaleform::GFx::AS3::Instances::fl::XML::EscapeAttributeValue   as3_obj_xml.cpp:4477
namespace f4m_142185cd0 {
struct TextBuffer_142185cd0
{
    const char* data;            
    uint8_t unk08[0x18];         
    uint32_t length;             
};

struct TextHolder_142185cd0
{
    TextBuffer_142185cd0* text;  
};

struct XmlOutput_142185cd0;

uint32_t Scaleform_UTF8Util_DecodeNextChar_Advance0(const char** position);
void Scaleform_StringBuffer_AppendString(XmlOutput_142185cd0* output, const char* entity, uint32_t length);
void Scaleform_StringBuffer_AppendChar(XmlOutput_142185cd0* output, uint32_t codepoint);

void fl_XML_EscapeAttributeValue(XmlOutput_142185cd0* output, TextHolder_142185cd0* source)
{
    const TextBuffer_142185cd0* text = source->text;
    const char* position = text->data;
    const char* end = position + text->length;

    while (position < end)
    {
        uint32_t codepoint = Scaleform_UTF8Util_DecodeNextChar_Advance0(&position);
        switch (codepoint)
        {
        case 9:
            Scaleform_StringBuffer_AppendString(output, "&#x9;", 5);
            break;
        case 10:
            Scaleform_StringBuffer_AppendString(output, "&#xA;", 5);
            break;
        case 13:
            Scaleform_StringBuffer_AppendString(output, "&#xD;", 5);
            break;
        case 60:
            Scaleform_StringBuffer_AppendString(output, "&lt;", 4);
            break;
        case 34:
            Scaleform_StringBuffer_AppendString(output, "&quot;", 6);
            break;
        case 39:
            Scaleform_StringBuffer_AppendString(output, "&apos;", 6);
            break;
        case 38:
            Scaleform_StringBuffer_AppendString(output, "&amp;", 5);
            break;
        default:
            Scaleform_StringBuffer_AppendChar(output, codepoint);
            break;
        }
    }
}
}   // namespace f4m_142185cd0

// @f4 0x142185e40
// Scaleform::GFx::AS3::Instances::fl::XML::EscapeElementValue   as3_obj_xml.cpp:4446
namespace f4m_142185e50 {
namespace Scaleform {

class StringBuffer
{
public:
    void AppendChar(unsigned long uchar);
    void AppendString(const char* putf8str, long long lenInBytes = -1);
};

namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
}

namespace GFx {

struct ASStringNode
{
    const char* pData;
    char pad08[0x18];
    unsigned long Size;
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
};

namespace AS3 { namespace Instances { namespace fl {

class XML
{
public:
    static void EscapeElementValue(StringBuffer& buf, const ASString& v);
};

}}}}}

// src: PC_PDB_2019 0x142185e50
void Scaleform::GFx::AS3::Instances::fl::XML::EscapeElementValue(Scaleform::StringBuffer& buf, const Scaleform::GFx::ASString& v)
{
    const char* psrc = v.pNode->pData;
    const char* pend = psrc + v.pNode->Size;
    while (psrc < pend)
    {
        unsigned long c = Scaleform::UTF8Util::DecodeNextChar_Advance0(&psrc);
        switch (c)
        {
        case '"':
            buf.AppendString("&quot;", 6);
            break;
        case '&':
            buf.AppendString("&amp;", 5);
            break;
        case '\'':
            buf.AppendString("&apos;", 6);
            break;
        case '<':
            buf.AppendString("&lt;", 4);
            break;
        case '>':
            buf.AppendString("&gt;", 4);
            break;
        default:
            buf.AppendChar(c);
            break;
        }
    }
}
}   // namespace f4m_142185e50

// @f4 0x142185f10
// Scaleform::GFx::AS3::Instances::CheckTypeTF::Execute   as3_obj_function.cpp:511
namespace f4m_142185f20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28;
    uint8_t pad30[0x20];
    Object2* m50;
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object4* m8;
};

extern "C" void* VM_Error_ctor(void*, int, void*);
extern "C" void* AS3_VM_GetClassTraits(void*, void*);
extern "C" bool ClassTraits_Traits_IsParentTypeOf(void*, void*);
extern "C" void AS3_VM_ThrowTypeError(void*, void*);
extern "C" void Instances_ThunkFunction_Execute(Object*, void*, int, void*, bool);
extern "C" void GFx_ASStringNode_ReleaseNode(void*);

void Instances_CheckTypeTF_Execute(Object* apArg1, void* apArg2, int apArg3, void* apArg4, bool apArg5)
{
    StackObj30 tmp;
    Object2* dataType = apArg1->m50;
    void* value = dataType->m28;
    Object3* vmHolder = apArg1->m28;
    void* vm = vmHolder->m80;
    void* traits = AS3_VM_GetClassTraits(vm, apArg2);
    bool result2 = ClassTraits_Traits_IsParentTypeOf(value, traits);
    if (!result2)
    {
        Object3* vmHolder2 = apArg1->m28;
        void* vm2 = vmHolder2->m80;
        void* result3 = VM_Error_ctor(&tmp, 0x40a, vm2);
        AS3_VM_ThrowTypeError(vm2, result3);
        Object4* ref = tmp.m8;
        if (--ref->m18 != 0)
        {
            return;
        }
        GFx_ASStringNode_ReleaseNode(ref);
    }
    else
    {
        Instances_ThunkFunction_Execute(apArg1, apArg2, apArg3, apArg4, apArg5);
    }
}
}   // namespace f4m_142185f20

// @f4 0x1421866a0
// Scaleform::GFx::AS3::Instances::ThunkFunction::Execute   as3_obj_function.cpp:470
namespace f4m_1421866b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x18];
    void* m48;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct ValueA
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

struct ValueB
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

extern "C" void AS3_Value_AddRefInternal(void*);
extern "C" void AS3_Value_AddRefWeakRef(void*);
extern "C" void AS3_VM_ExecuteInternalUnsafe(void*, void*, void*, void*, int, void*, unsigned char);
extern "C" void* AS3_Value_GetUndefined();
extern "C" void AS3_Value_ReleaseInternal(void*);
extern "C" void AS3_Value_ReleaseWeakRef(void*);

void Instances_ThunkFunction_Execute(Object* this_, void* _this, unsigned int argc, void* argv, bool discard_result)
{
    ValueB tmp;
    ValueA tmp2;
    void* thunk = this_->m48;
    tmp.m0 = 5;
    tmp.m8 = 0;
    tmp.m10 = thunk;
    void* vm = this_->m28->m80;
    ValueA* result = (ValueA*)AS3_Value_GetUndefined();
    tmp2.m0 = result->m0;
    tmp2.m8 = result->m8;
    tmp2.m10 = result->m10;
    tmp2.m18 = result->m18;
    uint32_t flags = result->m0;
    if ((int)(flags & 0x1f) > 9)
    {
        uint8_t shifted = (uint8_t)(flags >> 9);
        if ((shifted & 1) != 0)
        {
            AS3_Value_AddRefWeakRef(result);
        }
        else
        {
            AS3_Value_AddRefInternal(result);
        }
    }
    bool notDiscard = !discard_result;
    AS3_VM_ExecuteInternalUnsafe(vm, &tmp, _this, &tmp2, argc, argv, notDiscard);
    uint32_t flags2 = tmp2.m0;
    if ((int)(flags2 & 0x1f) > 9)
    {
        uint8_t shifted = (uint8_t)(flags2 >> 9);
        if ((shifted & 1) != 0)
        {
            AS3_Value_ReleaseWeakRef(&tmp2);
        }
        else
        {
            AS3_Value_ReleaseInternal(&tmp2);
        }
    }
    uint32_t flags3 = tmp.m0;
    if ((int)(flags3 & 0x1f) > 9)
    {
        uint8_t shifted = (uint8_t)(flags3 >> 9);
        if ((shifted & 1) != 0)
        {
            AS3_Value_ReleaseWeakRef(&tmp);
        }
        else
        {
            AS3_Value_ReleaseInternal(&tmp);
        }
    }
}
}   // namespace f4m_1421866b0

// @f4 0x1421867c0
// Scaleform::GFx::AS3::Instances::CheckTypeTF::ExecuteUnsafe   as3_obj_function.cpp:491
namespace f4m_1421867d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28;
    uint8_t pad30[0x20];
    Object2* m50;
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object4* m8;
};

extern "C" void* AS3_VM_GetClassTraits(void*, void*);
extern "C" unsigned char ClassTraits_Traits_IsParentTypeOf(void*, void*);
extern "C" void* VM_Error_ctor(void*, int, void*);
extern "C" void AS3_VM_ThrowTypeError(void*, void*);
extern "C" void Instances_ThunkFunction_ExecuteUnsafe(Object*, void*, void*, int, void*);
extern "C" void GFx_ASStringNode_ReleaseNode(void*);

void Instances_CheckTypeTF_ExecuteUnsafe(Object* apArg1, void* apArg2, void* apArg3, int apArg4, void* apArg5)
{
    StackObj30 tmp;
    void* value = apArg1->m50->m28;
    void* vm = apArg1->m28->m80;
    void* result = AS3_VM_GetClassTraits(vm, apArg2);
    unsigned char result2 = ClassTraits_Traits_IsParentTypeOf(value, result);
    if (result2 == 0)
    {
        void* value4 = apArg1->m28->m80;
        void* result3 = VM_Error_ctor(&tmp, 0x40a, value4);
        AS3_VM_ThrowTypeError(value4, result3);
        Object4* ref = tmp.m8;
        if (--ref->m18 != 0)
        {
            return;
        }
        GFx_ASStringNode_ReleaseNode(ref);
    }
    else
    {
        Instances_ThunkFunction_ExecuteUnsafe(apArg1, apArg2, apArg3, apArg4, apArg5);
    }
}
}   // namespace f4m_1421867d0

// @f4 0x142186880
// Scaleform::GFx::AS3::Instances::Function::ExecuteUnsafe   as3_obj_function.cpp:415
namespace f4m_142186890 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf4();
    virtual void vf6();
    virtual void vf3();
    virtual void vf5();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void* vf21(void*, int, void*, unsigned char) throw();
    uint8_t pad8[0x18];
    int m20; // +0x20
    uint8_t pad24[0x4];
    Object2* m28; // +0x28
    void Instances_Function_ExecuteUnsafe(void* apArg2, void* apArg3, int apArg4, void* apArg5);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0xa8];
    bool ma8; // +0xa8
};

void* AS3_VM_ExecuteCode(void*, int);
void* AS3_RefCountBaseGC_ReleaseInternal(Object*);
void* Instances_FunctionBase_RetrieveResult(Object*, void*);

void Object::Instances_Function_ExecuteUnsafe(void* apArg2, void* apArg3, int apArg4, void* apArg5)
{
    this->vf21(apArg2, apArg4, apArg5, 0);
    if (this->m28->m80->ma8 == 0)
    {
        this->m20 = 0x8fbfffff & ((&this->m20)[0] + 1);
        AS3_VM_ExecuteCode((&this->m28->m80)[0], 1);
        if (!this->m28->m80->ma8)
        {
            Instances_FunctionBase_RetrieveResult(this, apArg3);
        }
        if ((((unsigned __int64)this) & 1) == 0 && (0x3fffff & this->m20) != 0)
        {
            auto t1 = this->m20;
            this->m20 = t1 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
}
}   // namespace f4m_142186890

// @f4 0x142186940
// Scaleform::GFx::AS3::Instances::ThunkFunction::ExecuteUnsafe   as3_obj_function.cpp:464
namespace f4m_142186950 {
struct StackObj40
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x18];
    void* m48;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

void AS3_VM_ExecuteInternalUnsafe(void*, void*, void*, void*, int, void*, unsigned char);
void AS3_Value_ReleaseInternal(void*);
void AS3_Value_ReleaseWeakRef(void*);

void Instances_ThunkFunction_ExecuteUnsafe(Object* apArg1, void* apArg2, void* apArg3, int apArg4, void* apArg5)
{
    StackObj40 tmp;
    Object2* value = apArg1->m28;
    tmp.m10 = apArg1->m48;
    tmp.m0 = 5;
    tmp.m8 = 0;
    AS3_VM_ExecuteInternalUnsafe(value->m80, &tmp, apArg2, apArg3, apArg4, apArg5, 0);
    unsigned int val = tmp.m0;
    int ty = val & 0x1f;
    if (ty > 9)
    {
        uint8_t shifted = (uint8_t)(val >> 9);
        if (shifted & 1)
            AS3_Value_ReleaseWeakRef(&tmp);
        else
            AS3_Value_ReleaseInternal(&tmp);
    }
}
}   // namespace f4m_142186950

// @f4 0x142186b10
// Scaleform::GFx::AS3::NamespaceArray::FindByPrefix   as3_obj_xml.cpp:66
namespace f4m_142186b20 {
// src: PC_PDB_2019 0x142186b20
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    unsigned int RefCount;
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    bool operator==(const ASString& str) const { return pNode == str.pNode; }
    ASStringNode* pNode;
};

namespace AS3 {

class Value
{
public:
    enum KindType { kUndefined = 0, kNamespace = 10, kObject = 12 };
    unsigned int Flags;
    void* Bonus;
    void* pValue;
    KindType GetKind() const { return (KindType)(Flags & 0x1F); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNull() const
    {
        unsigned int k = GetKind();
        return ((k - kObject) <= 3 || k == kNamespace) && pValue == 0;
    }
    ASStringNode* GetStringNode() const { return (ASStringNode*)pValue; }
};

namespace Instances { namespace fl {
class Namespace
{
public:
    char pad[0x48];
    Value Prefix; // +0x48
    const Value& GetPrefix() const { return Prefix; }
};
} }

class NamespaceArray
{
public:
    Instances::fl::Namespace** Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    void* pHeap;

    bool FindByPrefix(const ASString& pref) const;
};

bool NamespaceArray::FindByPrefix(const ASString& pref) const
{
    bool found = false;
    const unsigned __int64 size = Size;
    unsigned __int64 i = 0;
    do
    {
        if (i >= size)
            break;
        const Value& prefix = Data[i]->GetPrefix();
        if (!prefix.IsUndefined() && !prefix.IsNull())
            found = (ASString(prefix.GetStringNode()) == pref);
        ++i;
    } while (!found);
    return found;
}

} } }
}   // namespace f4m_142186b20

// @f4 0x142186f40
// Scaleform::GFx::AS3::Instances::fl::XML::FindNamespaceByPrefix   as3_obj_xml.cpp:4362
namespace f4m_142186f50 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
};

class ASString {
public:
    ASStringNode* pNode;
};

namespace AS3 {

namespace Instances {
namespace fl {
class Namespace;
}
}

class VM {
public:
    uint8_t pad0[0x1C8];
    Instances::fl::Namespace* XMLNamespace;
};

class Traits {
public:
    uint8_t pad0[0x80];
    VM* pVM;
};

namespace Instances {
namespace fl {

class XML {
public:
    uint8_t pad0[0x20];
    Traits* pTraits;
    uint8_t pad30[0x18];
    XML* Parent;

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
    virtual Namespace* FindNamespaceByPrefix(const ASString& prefix, XML* lp) const;
};

// src: PC_PDB_2019 0x142186f50
Namespace* XML::FindNamespaceByPrefix(const ASString& prefix, XML* lp) const {
    if (Parent != lp) {
        return Parent->FindNamespaceByPrefix(prefix, lp);
    }

    if (strcmp(prefix.pNode->pData, "xml") == 0) {
        return pTraits->pVM->XMLNamespace;
    }

    return 0;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142186f50

// @f4 0x1421870c0
// Scaleform::GFx::AS3::Instances::fl::XML::FindNamespaceByURI   as3_obj_xml.cpp:4373
namespace f4m_1421870d0 {
struct Field_1421870d0 {
    virtual void unk00();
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void* unk180(void* arg2, void* arg3);
};

struct TextHolder_1421870d0 {
    const uint8_t* text;
};

struct NameWrapper_1421870d0 {
    TextHolder_1421870d0* holder;
};

struct Level3_1421870d0 {
    uint8_t unk000[0x1c8];
    void* result;
};

struct Level2_1421870d0 {
    uint8_t unk000[0x80];
    Level3_1421870d0* unk80;
};

struct Owner_1421870d0 {
    uint8_t unk000[0x28];
    Level2_1421870d0* unk28;
    uint8_t unk030[0x18];
    Field_1421870d0* unk48;
};

extern const char* GFx_AS3_NS_XML;

// src: PC_PDB_2019 0x1421870d0
void* fl_XML_FindNamespaceByURI(Owner_1421870d0* owner, NameWrapper_1421870d0* wrapper, void* other)
{
    Field_1421870d0* field = owner->unk48;
    if (field != other)
        return field->unk180(wrapper, other);

    TextHolder_1421870d0* holder = wrapper->holder;
    const char* str2 = GFx_AS3_NS_XML;
    const char* str1 = (const char*)holder->text;

    if (strcmp(str1, str2) == 0)
        return owner->unk28->unk80->result;

    return 0;
}
}   // namespace f4m_1421870d0

// @f4 0x142187120
// Scaleform::GFx::AS3::Instances::fl::XMLElement::FindNamespaceByURI   as3_obj_xml.cpp:2638
namespace f4m_142187130 {
namespace Scaleform
{
template <class T>
class ArrayLH
{
public:
    T* Data;
    size_t Size;
    size_t Capacity;

    size_t GetSize() const { return Size; }
    const T& operator[](size_t index) const { return Data[index]; }
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;

    const char* ToCStr() const { return pNode->pData; }
    bool operator==(const ASConstString& other) const { return pNode == other.pNode; }
    bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }
};

class ASString : public ASConstString
{
};

namespace AS3
{
template <class T>
class SPtr
{
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

namespace Instances
{
namespace fl
{
class Namespace;
class XML;
}
}

class VM
{
public:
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    Instances::fl::Namespace* pXMLNamespace;

    Instances::fl::Namespace* GetXMLNamespace() const { return pXMLNamespace; }
};

class Traits
{
public:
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
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

namespace Instances
{
namespace fl
{
class Namespace
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ASString Uri;

    const ASString& GetUri() const { return Uri; }
};

class XML
{
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* lp) const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
    ASString Text;
    SPtr<XML> Parent;

    VM& GetVM() const { return pTraits->GetVM(); }
};

class XMLElement : public XML
{
public:
    virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* lp) const;

    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace> > Namespaces;

    const SPtr<Namespace>* FindNamespace(const ASString& uri) const
    {
        for (size_t i = 0; i < Namespaces.GetSize(); ++i)
        {
            if (Namespaces[i]->GetUri() == uri)
            {
                return &Namespaces[i];
            }
        }
        return 0;
    }
};

// src: PC_PDB_2019 0x142187130
Namespace* XMLElement::FindNamespaceByURI(const ASString& uri, XML* lp) const
{
    Namespace* result = 0;
    const SPtr<Namespace>* pNs = FindNamespace(uri);
    if (pNs)
    {
        result = pNs->GetPtr();
    }
    else if (Parent != lp)
    {
        result = Parent->FindNamespaceByURI(uri, lp);
    }
    else if (uri == "xml")
    {
        result = GetVM().GetXMLNamespace();
    }
    return result;
}
}
}
}
}
}
}   // namespace f4m_142187130

// @f4 0x1421871e0
// Scaleform::GFx::AS3::Instances::fl::XMLList::FindNamespaceByURI   as3_obj_xmllist.cpp:1591
namespace f4m_1421871f0 {
struct NodeVtable_1421871f0 {
    virtual void unk00();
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
};

struct Node_1421871f0 : NodeVtable_1421871f0 {
    uint8_t unk08[0x30];                          
    void* unk38;                                  
    Node_1421871f0* unk40;                        
    uint8_t unk48[8];                             
    Node_1421871f0* unk50;                        
    uint8_t unk58[0x128];                         
    virtual void* unk180(void* arg, int flags);   
};

struct Holder_1421871f0 {
    uint8_t unk00[0x40];                          
    Node_1421871f0* node;                         
};

bool GFx_AS3_IsXMLObject(Node_1421871f0* node);
bool GFx_AS3_IsXMLListObject(Node_1421871f0* node);

void* fl_XMLList_FindNamespaceByURI(Holder_1421871f0* holder, void** key)
{
    Node_1421871f0* node = holder->node;
    while (node)
    {
        if (GFx_AS3_IsXMLObject(node))
            return node->unk180(key, 0);

        if (!GFx_AS3_IsXMLListObject(node))
            continue;

        Node_1421871f0* candidate = node->unk50;
        if (candidate && candidate->unk38 == *key)
            return candidate;

        node = node->unk40;
    }
    return 0;
}
}   // namespace f4m_1421871f0

// @f4 0x142187390
// Scaleform::GFx::AS3::Instances::fl::XMLElement::ForEachAttr   as3_obj_xml.cpp:2178
namespace f4m_1421873a0 {
// src: PC_PDB_2019 0x1421873a0
namespace Scaleform { namespace GFx { namespace AS3 {

class Multiname
{
public:
    char pad[0x10];
    unsigned int Kind;
    bool IsAttr() const { return (Kind & 0x1f) == 10; }
};

namespace Instances { namespace fl {

class XML
{
public:
    bool Matches(const Multiname& prop_name) const;
};

class XMLElement : public XML
{
public:
    class CallBack
    {
    public:
        virtual ~CallBack();
        virtual bool Call(unsigned __int64 pos); // slot 1 (+0x08)
    };
    char pad[0x70];
    XML** AttrsData;                  // +0x70
    unsigned __int64 AttrsSize;       // +0x78

    unsigned long ForEachAttr(const Multiname& prop_name, CallBack& cb);
};

unsigned long XMLElement::ForEachAttr(const Multiname& prop_name, CallBack& cb)
{
    unsigned long res = 0;
    if (prop_name.IsAttr())
    {
        const unsigned __int64 size = AttrsSize;
        for (unsigned __int64 i = 0; i < size; ++i)
        {
            XML* attr = AttrsData[i];
            if (attr->Matches(prop_name))
            {
                ++res;
                if (!cb.Call(i))
                    break;
            }
        }
    }
    return res;
}

} }
} } }
}   // namespace f4m_1421873a0

// @f4 0x142187990
// Scaleform::GFx::AS3::ClassTraits::Function::ForEachChild_GC   as3_obj_function.cpp:1005
namespace f4m_1421879a0 {
// src: PC_PDB_2019 0x1421879a0

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct RefCountBaseGC {};
struct RefCountCollector {};

typedef void (*GCOp)(RefCountCollector*, const RefCountBaseGC**);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;

extern "C" void ClassTraits_Traits_ForEachChild_GC(void* self, RefCountCollector* prcc, GCOp op);

struct Function {
    char reserved[0xd0];
    const RefCountBaseGC* ThunkTraits;
    const RefCountBaseGC* ThunkFunctionTraits;
    const RefCountBaseGC* MethodIndTraits;
    const RefCountBaseGC* VTableTraits;
};

extern "C" void ClassTraits_Function_ForEachChild_GC(Function* self, RefCountCollector* prcc, GCOp op)
{
    ClassTraits_Traits_ForEachChild_GC(self, prcc, op);
    if (self->ThunkTraits)
        op(prcc, &self->ThunkTraits);
    if (self->ThunkFunctionTraits)
        op(prcc, &self->ThunkFunctionTraits);
    if (self->MethodIndTraits)
        op(prcc, &self->MethodIndTraits);
    if (self->VTableTraits)
        op(prcc, &self->VTableTraits);
}
}   // namespace f4m_1421879a0

// @f4 0x142187a10
// Scaleform::GFx::AS3::InstanceTraits::Function::ForEachChild_GC   as3_obj_function.cpp:779
namespace f4m_142187a20 {
struct Object_142187a20
{
    uint8_t unk00[0xf8];        
    void* unkF8;                
    void* unk100;               
};

typedef void (*Callback_142187a20)(void* context, void** field);

void InstanceTraits_Traits_ForEachChild_GC(Object_142187a20* object, void* context, Callback_142187a20 callback);

void InstanceTraits_Function_ForEachChild_GC(Object_142187a20* object, void* context, Callback_142187a20 callback)
{
    InstanceTraits_Traits_ForEachChild_GC(object, context, callback);
    if (object->unkF8 != 0)
        callback(context, &object->unkF8);
    if (object->unk100 != 0)
        callback(context, &object->unk100);
}
}   // namespace f4m_142187a20

// @f4 0x142187af0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::ForEachChild_GC   as3_obj_global.cpp:505
namespace f4m_142187b00 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void AS3_Object_ForEachChild_GC(void);

void fl_GlobalObjectCPP_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  uint64_t value1;
  uint64_t value2;

  AS3_Object_ForEachChild_GC();
  value1 = *(uint64_t *)(argument1 + 0xd0);
  value2 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 200) + value2 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 200) + value2 * 8));
      }
      value2 = value2 + 1;
    } while (value2 < value1);
  }
  return;
}
}   // namespace f4m_142187b00

// @f4 0x142187b70
// Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObjectScript::ForEachChild_GC   as3_obj_global.cpp:1167
namespace f4m_142187b80 {
struct Node_142187b80
{
    char unk00[0xf0];                
    void* unkF0;                     
};

void InstanceTraits_CTraits_ForEachChild_GC(Node_142187b80* node);

void fl_GlobalObjectScript_ForEachChild_GC(Node_142187b80* node, void* arg, void (*callback)(void*, void**))
{
    InstanceTraits_CTraits_ForEachChild_GC(node);
    void** slot = &node->unkF0;
    if (*slot != 0)
        callback(arg, slot);
}
}   // namespace f4m_142187b80

// @f4 0x142187d30
// Scaleform::GFx::AS3::ClassTraits::UserDefined::ForEachChild_GC   as3_obj_userdefined.cpp:279
namespace f4m_142187d40 {
struct Object_142187d40;
struct Object2_142187d40;

struct Object_142187d40
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

struct Object2_142187d40
{
    void* m0; // +0x0
};

void* ClassTraits_Traits_ForEachChild_GC(void*, void*, void*);

void ClassTraits_UserDefined_ForEachChild_GC(Object_142187d40* apArg1, void* apArg2, void* apArg3)
{
    ClassTraits_Traits_ForEachChild_GC(apArg1, apArg2, apArg3);
    Object2_142187d40* sub = (Object2_142187d40*)&apArg1->md0;
    if (sub->m0 != 0)
    {
        ((void* (*)(void*, Object2_142187d40*))apArg3)(apArg2, sub);
    }
}
}   // namespace f4m_142187d40

// @f4 0x142187d70
// Scaleform::GFx::AS3::InstanceTraits::UserDefined::ForEachChild_GC   as3_obj_userdefined.cpp:459
namespace f4m_142187d80 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

struct Object2
{
    void* m0; // +0x0
};

void InstanceTraits_Traits_ForEachChild_GC(void*, void*, void*);

void InstanceTraits_UserDefined_ForEachChild_GC(Object* apArg1, void* apArg2, void* apArg3)
{
    InstanceTraits_Traits_ForEachChild_GC(apArg1, apArg2, apArg3);
    Object2* sub = (Object2*)&apArg1->md8;
    if (sub->m0 != 0)
    {
        ((void (*)(void*, Object2*))apArg3)(apArg2, sub);
    }
}
}   // namespace f4m_142187d80

// @f4 0x142187eb0
// Scaleform::GFx::AS3::Instances::fl::XMLElement::ForEachChild_GC   as3_obj_xml.cpp:919
namespace f4m_142187ec0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void AS3_Object_ForEachChild_GC(void);

void fl_XMLElement_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;

  AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x48) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x48));
  }
  if (*(int64_t *)(argument1 + 0x50) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x50));
  }
  value1 = *(uint64_t *)(argument1 + 0x60);
  value2 = 0;
  value3 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 0x58) + value3 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x58) + value3 * 8));
      }
      value3 = value3 + 1;
    } while (value3 < value1);
  }
  value1 = *(uint64_t *)(argument1 + 0x78);
  value3 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 0x70) + value3 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x70) + value3 * 8));
      }
      value3 = value3 + 1;
    } while (value3 < value1);
  }
  value1 = *(uint64_t *)(argument1 + 0x90);
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 0x88) + value2 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x88) + value2 * 8));
      }
      value2 = value2 + 1;
    } while (value2 < value1);
  }
  return;
}
}   // namespace f4m_142187ec0

// @f4 0x142191e90
// Scaleform::GFx::AS3::Instances::fl::XMLElement::GetChildIndex   as3_obj_xml.cpp:1056
namespace f4m_142191ea0 {
struct Container_142191ea0
{
    uint8_t unk00[0x48];
    void* owner;                 
};

struct Owner_142191ea0
{
    uint8_t unk00[0x88];
    void** items;                
    uint64_t count;              
};

bool* fl_XMLElement_GetChildIndex(Container_142191ea0* container, bool* result, uint64_t* index)
{
    Owner_142191ea0* owner = (Owner_142191ea0*)container->owner;
    if (owner != 0)
    {
        uint64_t count = owner->count;
        *index = 0;
        if (count != 0)
        {
            do
            {
                uint64_t i = *index;
                if (owner->items[i] == container)
                {
                    *result = true;
                    return result;
                }
                uint64_t next = i + 1;
                *index = next;
            } while (*index < count);
        }
    }
    *result = false;
    return result;
}
}   // namespace f4m_142191ea0

// @f4 0x142191f00
// Scaleform::GFx::AS3::Instances::fl::XMLElement::GetChildren   as3_obj_xml.cpp:1762
namespace f4m_142191f10 {
// vtable of the GetChildren child collector (not in the symbol map)
extern const void* const DAT_142ec2818[];

namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;

    // src: Scaleform SDK (ArrayLH<T>: data, size, capacity)
    template <class T>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt i) { return Data[i]; }

        T* Data;        // 00
        UPInt Size;     // 08
        UPInt Policy;   // 10
    };

namespace GFx
{
namespace AS3
{
    // src: Scaleform SDK (CheckResult: a returned success flag)
    class CheckResult
    {
    public:
        CheckResult(bool v) : Result(v) {}
        operator bool() const { return Result; }

        bool Result;
    };

    // src: Scaleform SDK (AS3::SPtr<T>)
    template <class T>
    class SPtr
    {
    public:
        T& operator*() const { return *pObject; }

        T* pObject;
    };

    class Multiname;

    CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);

namespace Instances
{
namespace fl
{
    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XML, reduced)
    class XML
    {
    public:
        virtual void GetChildren(class XMLList& list, const Multiname& prop_name);

        char XMLData[0x48];
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XMLList, reduced)
    class XMLList
    {
    public:
        void Apppend(XML& v);
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XMLElement, reduced)
    class XMLElement : public XML
    {
    public:
        // src: Scaleform SDK (XMLElement::CallBack: called for each matching child)
        class CallBack
        {
        public:
            CallBack(const void* const* vt) : vtable(vt) {}

            const void* const* vtable;
        };

        virtual void GetChildren(XMLList& list, const Multiname& prop_name);

        UInt32 ForEachChild(const Multiname& prop_name, CallBack& cb);

        char XMLElementData[0x38];
        ArrayLH<SPtr<XML> > Children;   // 88
    };

    // src: PC_PDB_2019 0x142191f10
    void XMLElement::GetChildren(XMLList& list, const Multiname& prop_name)
    {
        UInt32 ind;
        if (GetVectorInd(prop_name, ind))
        {
            if (ind <= Children.GetSize())
                list.Apppend(*Children[ind]);
        }
        else
        {
            // src: Scaleform SDK (appends every child that matches the name to the list)
            struct ChildCollector : public CallBack
            {
                ChildCollector(XMLElement& e, XMLList& l) : CallBack(DAT_142ec2818), Elem(e), List(l) {}

                XMLElement& Elem;
                XMLList& List;
            };

            ChildCollector cb(*this, list);
            ForEachChild(prop_name, cb);
        }
    }
}
}
}
}
}
}   // namespace f4m_142191f10

// @f4 0x142191fa0
// Scaleform::GFx::AS3::Instances::fl::XMLElement::GetChildren   as3_obj_xml.cpp:1026
namespace f4m_142191fb0 {
// src: PC_PDB_2019 0x142191fb0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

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

    // src: PDB 1.10.155 (member, operator=, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        const ArrayBase& operator=(const ArrayBase& other);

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
        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            const char* pData;
            uint8_t unknown008[0x18];
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetBuffer, GetSize, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* GetBuffer() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
        };

        // src: PDB 1.10.155 (base, operator==, operator!=)
        class ASString : public ASConstString
        {
        public:
            bool operator==(const char* str) const { return SFstrcmp(GetBuffer(), str) == 0; }
            bool operator!=(const ASString& other) const { return pNode != other.pNode; }
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (slots, layout)
            class Object
            {
            public:
                virtual void unknown000();
                virtual ~Object();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknownVirtual040();
                virtual void unknown048();
                virtual void unknownVirtual050();
                virtual void unknown058();
                virtual void unknown060();
                virtual void unknown068();
                virtual void unknown070();
                virtual void unknown078();
                virtual void unknown080();
                virtual void unknown088();
                virtual void unknown090();
                virtual void unknown098();

                uint8_t unknown008[0x38];
            };

            class Instance : public Object
            {
            };

            template <class T> class SPtr;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;

                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (Kind, slots, layout)
                    class XML : public Object
                    {
                    public:
                        enum Kind
                        {
                            kNone = 0,
                            kElement = 1,
                            kText = 2,
                            kComment = 3,
                            kInstruction = 4,
                            kAttr = 5
                        };

                        virtual void unknown0a0();
                        virtual void unknown0a8();
                        virtual void unknown0b0();
                        virtual void unknown0b8();
                        virtual void unknown0c0();
                        virtual void unknown0c8();
                        virtual Kind GetKind() const;
                        virtual void unknown0d8();
                        virtual void unknown0e0();
                        virtual void unknown0e8();
                        virtual const ASString& GetName() const;
                        virtual void unknown0f8();
                        virtual void unknown100();
                        virtual void unknown108();
                        virtual void unknown110();
                        virtual void unknown118();
                        virtual void GetChildren(XMLList& list, Kind k, const ASString* name);

                        uint8_t unknown040[0x10];
                    };

                    class XMLProcInstr : public XML
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator T*)
            template <>
            class SPtr<Instances::fl::XML>
            {
            public:
                operator Instances::fl::XML*() const { return pObject; }

                Instances::fl::XML* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, member, Apppend)
                    class XMLList : public Object
                    {
                    public:
                        void Apppend(XML& node);

                        uint8_t unknown040[0x18];
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> List;
                    };

                    // src: PDB 1.10.155 (base, member, GetChildren)
                    class XMLElement : public XML
                    {
                    public:
                        virtual void GetChildren(XMLList& list, Kind k, const ASString* name);

                        uint8_t unknown050[0x38];
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
                    };

                    void XMLElement::GetChildren(XMLList& list, Kind k, const ASString* name)
                    {
                        if (k == kNone)
                        {
                            list.List = Children;
                        }
                        else
                        {
                            bool all = !name || name->IsEmpty() || (*name == "*");

                            const unsigned __int64 count = Children.GetSize();
                            for (unsigned __int64 i = 0; i < count; ++i)
                            {
                                XML* child = Children[i];
                                const Kind childKind = child->GetKind();

                                if (childKind == k)
                                {
                                    if (childKind == kInstruction && name)
                                    {
                                        XMLProcInstr* instruction = static_cast<XMLProcInstr*>(child);

                                        if (!all && instruction->GetName() != *name)
                                        {
                                            continue;
                                        }
                                    }

                                    list.Apppend(*child);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142191fb0

// @f4 0x142192300
// Scaleform::GFx::AS3::Instances::fl::XML::GetCurrNamespace   as3_obj_xml.cpp:4265
namespace f4m_142192310 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x1a8];
    void* m1a8; // +0x1a8
};


void* fl_XML_GetCurrNamespace(Object* apArg1)
{
    return apArg1->m28->m80->m1a8;
}
}   // namespace f4m_142192310

// @f4 0x142192410
// Scaleform::GFx::AS3::Instances::fl::XMLElement::GetDescendants   as3_obj_xml.cpp:2254
namespace f4m_142192420 {
struct Element_142192420;
struct Helper_142192420;

struct Record_142192420
{
    uint32_t flags;                     
    uint8_t unk04[0x0c];                
    uint32_t kind;                      
};

struct HelperTable_142192420
{
    void* unk00;                        
    bool (*matches)(Helper_142192420* self, uint64_t index);  
};

extern "C" HelperTable_142192420 DAT_142ec2828;

struct Helper_142192420
{
    HelperTable_142192420* table;       
    void* owner;                        
    void* target;                       
};

struct Element_142192420
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(void* target, Record_142192420* record);
};

struct Owner_142192420
{
    uint8_t unk00[0x70];                
    Element_142192420** array1;         
    uint64_t count1;                    
    uint8_t unk80[0x08];                
    Element_142192420** array2;         
    uint64_t count2;                    
};

bool fl_XML_Matches(Element_142192420* element, Record_142192420* record);
void fl_XMLList_Apppend_2(void* target, Element_142192420* element);

void fl_XMLElement_GetDescendants(Owner_142192420* owner, void* target, Record_142192420* record)
{
    void* capturedTarget = target;
    uint64_t i = 0;

    if (((uint8_t)(record->flags >> 3) & 1) != 0) {
        Helper_142192420 helper;
        helper.owner = owner;
        helper.target = target;
        helper.table = &DAT_142ec2828;
        if ((record->kind & 0x1f) == 0xa) {
            uint64_t count = owner->count1;
            uint64_t j = i;
            for (; j < count; ++j) {
                Element_142192420* element = owner->array1[j];
                if (fl_XML_Matches(element, record)) {
                    if (!helper.table->matches(&helper, j))
                        break;
                }
            }
        }
    }

    uint64_t count2 = owner->count2;
    for (; i < count2; ++i) {
        Element_142192420* element = owner->array2[i];
        if (((uint8_t)(record->flags >> 3) & 1) == 0) {
            if (fl_XML_Matches(element, record))
                fl_XMLList_Apppend_2(capturedTarget, element);
        }
        element->unk38(capturedTarget, record);
    }
}
}   // namespace f4m_142192420

// @f4 0x142192610
// Scaleform::GFx::AS3::InstanceTraits::UserDefined::GetFile   as3_obj_userdefined.cpp:471
namespace f4m_142192620 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xd8];
    Object2* md8; // +0xd8
};

struct Object2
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
    uint8_t pad88[0x68];
    void* mf0; // +0xf0
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void AS3_VM_ExecuteCode(void*, int);

void* InstanceTraits_UserDefined_GetFile(Object* apArg1)
{
    void* value2 = apArg1->md8;
    if (apArg1->md8->m40 == 0)
    {
        Object2* value = apArg1->md8;
        apArg1->md8->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            AS3_VM_ExecuteCode(value->m28->m80, 1);
        }
        value2 = value;
    }
    return apArg1->md8->m28->mf0;
}
}   // namespace f4m_142192620

// @f4 0x1421926a0
// Scaleform::GFx::AS3::InstanceTraits::UserDefined::GetFilePtr   as3_obj_userdefined.cpp:413
namespace f4m_1421926b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xd8];
    Object2* md8; // +0xd8
};

struct Object2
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
    uint8_t pad88[0x68];
    void* mf0; // +0xf0
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void AS3_VM_ExecuteCode(void*, int);

void* InstanceTraits_UserDefined_GetFilePtr(Object* apArg1)
{
    void* value2 = apArg1->md8;
    if (apArg1->md8->m40 == 0)
    {
        Object2* value = apArg1->md8;
        apArg1->md8->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            AS3_VM_ExecuteCode(value->m28->m80, 1);
        }
        value2 = value;
    }
    return apArg1->md8->m28->mf0;
}
}   // namespace f4m_1421926b0

// @f4 0x142192850
// Scaleform::GFx::AS3::InstanceTraits::Function::GetGOS   as3_obj_function.cpp:854
namespace f4m_142192860 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x100];
    Object2* m100; // +0x100
};

struct Object2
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void AS3_VM_ExecuteCode(void*, int);

void* InstanceTraits_Function_GetGOS(Object* apArg1)
{
    if (apArg1->m100->m40 == 0)
    {
        Object2* value = apArg1->m100;
        apArg1->m100->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            AS3_VM_ExecuteCode(value->m28->m80, 1);
        }
    }
    return apArg1->m100;
}
}   // namespace f4m_142192860

// @f4 0x1421928d0
// Scaleform::GFx::AS3::InstanceTraits::UserDefined::GetGlobalObjectScript   as3_obj_userdefined.cpp:380
namespace f4m_1421928e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xd8];
    Object2* md8; // +0xd8
};

struct Object2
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void AS3_VM_ExecuteCode(void*, int);

void* InstanceTraits_UserDefined_GetGlobalObjectScript(Object* apArg1)
{
    if (apArg1->md8->m40 == 0)
    {
        Object2* value = apArg1->md8;
        apArg1->md8->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            AS3_VM_ExecuteCode(value->m28->m80, 1);
        }
    }
    return apArg1->md8;
}
}   // namespace f4m_1421928e0

// @f4 0x142192c50
// Scaleform::GFx::AS3::Instances::Function::GetMaxParamNum   as3_obj_function.cpp:439
namespace f4m_142192c60 {
// src: PC_PDB_2019 0x142192c60

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct MethodInfo;

template <class T>
struct ArrayLH_POD {
    T* Data;
    int Size;
    int Capacity;
    T operator[](int i) const { return Data[i]; }
};

struct MethodInfo {
    unsigned char Flags;
    int RetTypeInd;
    int MethodBodyInfoInd;
    ArrayLH_POD<unsigned int> ParamTypes;
};

struct MethodBodyInfo {
    unsigned char Prefix[0x18];
    int method_info_ind;
};

struct MethodTable {
    ArrayLH_POD<MethodInfo*> Info;
    unsigned char Rest[8];
};

struct MethodBodyTable {
    ArrayLH_POD<MethodBodyInfo*> Info;
    unsigned char Rest[8];
};

namespace Abc {
struct File {
    unsigned char Prefix[0xe0];
    MethodTable Methods;
    unsigned char Between[0x158 - 0xe0 - sizeof(MethodTable)];
    MethodBodyTable MethodBodies;
};
}

struct VMAbcFile {
    unsigned char Prefix[0x98];
    Abc::File* File;
};

namespace InstanceTraits {
struct Function {
    unsigned char Prefix[0xf0];
    int MethodInfoInd;
    VMAbcFile* File;
};
}

namespace Instances {
class Function {
public:
    virtual unsigned long GetMaxParamNum() const;
private:
    unsigned char Prefix[0x20];
    InstanceTraits::Function* pTraits;
};
}
}
}
}

using namespace Scaleform::GFx::AS3;

unsigned long Instances::Function::GetMaxParamNum() const
{
    InstanceTraits::Function* t = pTraits;
    const MethodInfo* mi = t->File->File->Methods.Info[t->MethodInfoInd];
    const MethodBodyInfo* mb = t->File->File->MethodBodies.Info[mi->MethodBodyInfoInd];
    const MethodInfo* def = pTraits->File->File->Methods.Info[mb->method_info_ind];

    return def->ParamTypes.Size;
}
}   // namespace f4m_142192c60

// @f4 0x142192f00
// Scaleform::GFx::AS3::Instances::fl::XML::GetNamespace   as3_obj_xml.cpp:4260
namespace f4m_142192f10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x1a8];
    void* m1a8; // +0x1a8
};


void* fl_XML_GetNamespace(Object* apArg1)
{
    return apArg1->m28->m80->m1a8;
}
}   // namespace f4m_142192f10

// @f4 0x1421931a0
// Scaleform::GFx::AS3::Instances::fl::XML::GetNextDynPropIndex   as3_obj_xml.cpp:4533
namespace f4m_1421931b0 {
uint32_t* fl_XML_GetNextDynPropIndex(void* unused, uint32_t* output, uint32_t flag)
{
    if (flag != 0) {
        *output = 0;
        return output;
    }
    *output = 1;
    return output;
}
}   // namespace f4m_1421931b0

// @f4 0x1421933b0
// Scaleform::GFx::AS3::Instances::fl::XML::GetNextPropertyName   as3_obj_xml.cpp:4520
namespace f4m_1421933c0 {
struct RefTarget_14219e1d0;

struct Tag_1421933c0 {};

struct Node_1421933c0
{
    uint8_t unk00[0x10];          
    Node_1421933c0* unk10;        
    int refCount;                 
    uint8_t unk1C[0x1ec];         
    void* unk208;                 
};

struct Mid_1421933c0
{
    uint8_t unk00[0x80];          
    Node_1421933c0* unk80;        
};

struct Outer_1421933c0
{
    uint8_t unk00[0x28];          
    Mid_1421933c0* unk28;         
};

extern uint8_t DAT_142c98a50;

Node_1421933c0* GFx_ASStringManager_CreateConstStringNode(void* data, void* context, int count, int flags);
void AS3_Value_Assign(void* context, Node_1421933c0** slot);
void GFx_ASStringNode_ReleaseNode(RefTarget_14219e1d0*);

static inline void releaseIfZero_1421933c0(Node_1421933c0* result)
{
    if (--result->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefTarget_14219e1d0*)result);
}

void fl_XML_GetNextPropertyName(Outer_1421933c0* outer, void* context, int flag, Tag_1421933c0)
{
    Node_1421933c0* node = outer->unk28->unk80->unk10;

    if (flag)
    {
        void* data = node->unk208;
        Node_1421933c0* result = GFx_ASStringManager_CreateConstStringNode(data, &DAT_142c98a50, 1, 0);
        ++result->refCount;
        AS3_Value_Assign(context, &result);
        releaseIfZero_1421933c0(result);
    }
    else
    {
        AS3_Value_Assign(context, &node->unk10);
    }
}
}   // namespace f4m_1421933c0

// @f4 0x142193630
// Scaleform::GFx::AS3::Instances::fl::XML::GetNextPropertyValue   as3_obj_xml.cpp:4541
namespace f4m_142193640 {
namespace Scaleform
{
namespace GFx
{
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
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl
{
class XML
{
public:
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);

    unsigned char m_pad_0008[0x08];         // +0x08
};
}
}
}
}
}

extern "C" void AS3_Value_Assign_3(void* apValue, void* apObject);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142193640
void Scaleform::GFx::AS3::Instances::fl::XML::GetNextPropertyValue(Scaleform::GFx::AS3::Value& value,
                                                                  Scaleform::GFx::AS3::GlobalSlotIndex ind)
{
    if (ind.Index != 0)
    {
        AS3_Value_Assign_3(&value, this);
        return;
    }
    if ((value.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(value.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&value);
        else
            AS3_Value_ReleaseInternal(&value);
    }
    value.Flags &= 0xffffffe0;
}
}   // namespace f4m_142193640

// @f4 0x1421937b0
// Scaleform::GFx::AS3::Instances::fl::XML::GetProperty   as3_obj_xml.cpp:4584
namespace f4m_1421937c0 {
struct Variant_1421937c0 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;
};

struct Result_1421937c0 {
    uint8_t ok;
};

bool* GFx_AS3_GetVectorInd(bool* out, void* key, uint32_t* index);
void AS3_Value_Assign_3(void* target, void* source);
void AS3_Value_ReleaseWeakRef(Variant_1421937c0* variant);
void AS3_Value_ReleaseInternal(Variant_1421937c0* variant);

Result_1421937c0* fl_XML_GetProperty(void* source, Result_1421937c0* result, void* key, Variant_1421937c0* variant)
{
    uint32_t index;
    bool found;
    if (*GFx_AS3_GetVectorInd(&found, key, &index))
    {
        if (index == 0)
        {
            AS3_Value_Assign_3(variant, source);
            result->ok = 1;
            return result;
        }

        int bitsCopy = variant->bits;
        if ((bitsCopy & 0x1f) > 9)
        {
            if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
                AS3_Value_ReleaseWeakRef(variant);
            else
                AS3_Value_ReleaseInternal(variant);
        }
        variant->bits &= 0xffffffe0;
    }

    result->ok = 0;
    return result;
}
}   // namespace f4m_1421937c0

// @f4 0x142193850
// Scaleform::GFx::AS3::Instances::fl::XML::GetProperty   as3_obj_xml.cpp:4565
namespace f4m_142193860 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    unsigned char m0;
};

void fl_XMLList_Apppend_2(void*, void*);
Object* GFx_AS3_GetVectorInd(void*, void*, void*, void*);

void* fl_XML_GetProperty_2(void* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    unsigned char tmp;
    int ind;
    if ((GFx_AS3_GetVectorInd(&tmp, apArg3, &ind, apArg4))->m0 != 0 && ind == 0)
    {
        fl_XMLList_Apppend_2(apArg4, apArg1);
        apArg2->m0 = 1;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142193860

// @f4 0x1421938c0
// Scaleform::GFx::AS3::Instances::fl::XMLElement::GetProperty   as3_obj_xml.cpp:2024
namespace f4m_1421938d0 {
namespace Scaleform {
template <class T>
class Pickable {
public:
    T* GetPtr() const { return pV; }
    T* pV;
};
namespace GFx { namespace AS3 {
class Object;
class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
class Value {
public:
    enum KindType { kUndefined = 0, kThunkFunction = 9 };
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }
    void SetUndefined() {
        Release();
        Flags &= ~0x1f;
    }
    void Assign(Object* v);
    void Pick(Object* v);
private:
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal
public:
    uint32_t Flags;     // 00
    void* pWeakProxy;   // 08
    void* VObj;         // 10
    void* VObj2;        // 18
};
class Multiname;
CheckResult GetVectorInd(const Multiname& m, unsigned long& ind);
class Object {
public:
    virtual ~Object();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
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
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
};
namespace Instances { namespace fl {
class XMLList : public Object {};
class XML : public Object {
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);   // 1b0
    Pickable<XMLList> MakeXMLListInstance(const Multiname& mn);
};
class XMLElement : public XML {
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);
};
}}
}}}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl;

// src: PC_PDB_2019 0x1421938d0
CheckResult XMLElement::GetProperty(const Multiname& prop_name, Value& value) {
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind == 0) {
            value.Assign(this);
            return true;
        }
        value.SetUndefined();
        return false;
    }
    XMLList* list = MakeXMLListInstance(prop_name).GetPtr();
    value.Pick(list);
    return GetProperty(prop_name, *list);
}
}   // namespace f4m_1421938d0

// @f4 0x1421939a0
// Scaleform::GFx::AS3::Instances::fl::XMLElement::GetProperty   as3_obj_xml.cpp:1992
namespace f4m_1421939b0 {
// Vtables of the attribute and child visitor callbacks used below.
extern const void* DAT_142ec2828[];
extern const void* DAT_142ec2818[];

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

class Multiname
{
public:
    bool IsAttr() const { return ((Kind >> 3) & 1) != 0; }

    unsigned int Kind;
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

namespace Instances
{
namespace fl
{
class XML
{
public:
    virtual ~XML();
};

class XMLList
{
public:
    void Apppend(XML& node);
};

class XMLElement : public XML
{
public:
    // Visitor handed to ForEachAttr / ForEachChild: vtable, the element, the result list.
    class CallBack
    {
    public:
        CallBack(const void* const* table, XMLElement* element, XMLList& list) : vtable(table), Element(element), List(list) {}

        const void* const* vtable;
        XMLElement* Element;
        XMLList& List;
    };

    unsigned long ForEachAttr(const Multiname& prop_name, CallBack& cb);
    unsigned long ForEachChild(const Multiname& prop_name, CallBack& cb);

protected:
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);

public:
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    XML* Ns;
    XML** NamespacesData;
    size_t NamespacesSize;
    size_t NamespacesCapacity;
    XML** AttrsData;
    size_t AttrsSize;
    size_t AttrsCapacity;
    XML** ChildrenData;
    size_t ChildrenSize;
    size_t ChildrenCapacity;
};

// src: PC_PDB_2019 0x1421939b0
CheckResult XMLElement::GetProperty(const Multiname& prop_name, XMLList& list)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind))
    {
        if (ind < ChildrenSize)
        {
            list.Apppend(*ChildrenData[ind]);
        }
        return true;
    }
    if (prop_name.IsAttr())
    {
        CallBack cb(DAT_142ec2828, this, list);
        ForEachAttr(prop_name, cb);
        return true;
    }
    CallBack cb(DAT_142ec2818, this, list);
    return ForEachChild(prop_name, cb) != 0;
}
}
}
}
}
}
}   // namespace f4m_1421939b0

// @f4 0x142193a80
// Scaleform::GFx::AS3::Instances::fl::XMLList::GetProperty   as3_obj_xmllist.cpp:1676
namespace f4m_142193a90 {
extern uint8_t DAT_142ec2a58[];

struct Flags_142193a90 {
    uint32_t value;
};

struct Other_142193a90 {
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
};

struct Element_142193a90 {
    virtual void unk00();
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0(bool* result, Flags_142193a90* flags, Other_142193a90* other);
};

struct Context_142193a90 {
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
    Element_142193a90** elements;
    uint64_t count;
};

struct SearchParams_142193a90 {
    void* unk00;
    Context_142193a90* context;
    Other_142193a90* other;
};

extern "C" int fl_XMLList_ForEachChild(Context_142193a90* context, Flags_142193a90* flags, SearchParams_142193a90* params);
__forceinline void Help_1(bool*& out, bool& result)
{
    *out = result;
}

bool* fl_XMLList_GetProperty(Context_142193a90* context, bool* out, Flags_142193a90* flags, Other_142193a90* other)
{
    uint32_t flagBits = flags->value;
    bool result;
    if (((uint8_t)(flagBits >> 3) & 1) != 0) {
        uint64_t count = context->count;
        __declspec(align(16)) bool local;
        for (uint64_t i = 0; count > i; ++i) {
            (*(i + (context->elements)))->unk1b0(&local, flags, other);
        }
        result = other->unk60 != 0;
    } else {
        SearchParams_142193a90 params;
        params.context = context;
        params.other = other;
        params.unk00 = DAT_142ec2a58;
        result = fl_XMLList_ForEachChild(context, flags, &params) != 0;
    }
    *out = result;
    return out;
}
}   // namespace f4m_142193a90

// @f4 0x142193d90
// Scaleform::GFx::AS3::Instances::fl::XMLAttr::GetQName   as3_obj_xml.cpp:2989
namespace f4m_142193da0 {
struct RefCounted_142193da0 {
    uint8_t unk00[0x18];
    int refCount;               
};

struct Shared_142193da0 {
    uint8_t unk00[0x20];
    uint32_t flags;             
};

struct Created_142193da0 {
    void* vtable;               
    uint8_t unk08[0x38];
    RefCounted_142193da0* owner; 
    Shared_142193da0* shared;   
};

struct Source_142193da0 {
    uint8_t unk00[0x28];
    void* unk28;                
    uint8_t unk30[0x10];
    RefCounted_142193da0* owner; 
    uint8_t unk48[8];
    Shared_142193da0* shared;   
};

extern void* DAT_142ebfd90;

void* AS3_Traits_Alloc(void* arg);
void AS3_Instance_ctor(void* created, void* arg);

Created_142193da0** fl_XMLAttr_GetQName(Source_142193da0* source, Created_142193da0** out)
{
    void* unk28 = source->unk28;
    Shared_142193da0* shared = source->shared;
    void* r8 = *(void**)((uint8_t*)unk28 + 0x80);
    void* rax = *(void**)((uint8_t*)r8 + 0x220);
    void* r14 = *(void**)((uint8_t*)rax + 0xc8);

    Created_142193da0* created = (Created_142193da0*)AS3_Traits_Alloc(r14);
    if (created)
    {
        AS3_Instance_ctor(created, r14);
        created->vtable = &DAT_142ebfd90;
        RefCounted_142193da0* owner = source->owner;
        created->owner = owner;
        owner->refCount++;
        created->shared = shared;
        if (shared)
        {
            uint32_t flags = shared->flags;
            flags++;
            flags &= 0x8fbfffff;
            shared->flags = flags;
        }
        *out = created;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace f4m_142193da0

// @f4 0x142193e40
// Scaleform::GFx::AS3::Instances::fl::XMLElement::GetQName   as3_obj_xml.cpp:1080
namespace f4m_142193e50 {
struct RefCounted_142193e50 {
    uint8_t unk00[0x18];
    int refCount;               
};

struct Shared_142193e50 {
    uint8_t unk00[0x20];
    uint32_t flags;             
};

struct Created_142193e50 {
    void* vtable;               
    uint8_t unk08[0x38];
    RefCounted_142193e50* owner; 
    Shared_142193e50* shared;   
};

struct Source_142193e50 {
    uint8_t unk00[0x28];
    void* unk28;                
    uint8_t unk30[0x10];
    RefCounted_142193e50* owner; 
    uint8_t unk48[8];
    Shared_142193e50* shared;   
};

extern void* DAT_142ebfd90;

void* AS3_Traits_Alloc(void* arg);
void AS3_Instance_ctor(void* created, void* arg);

Created_142193e50** fl_XMLElement_GetQName(Source_142193e50* source, Created_142193e50** out)
{
    void* unk28 = source->unk28;
    Shared_142193e50* shared = source->shared;
    void* r8 = *(void**)((uint8_t*)unk28 + 0x80);
    void* rax = *(void**)((uint8_t*)r8 + 0x220);
    void* r14 = *(void**)((uint8_t*)rax + 0xc8);

    Created_142193e50* created = (Created_142193e50*)AS3_Traits_Alloc(r14);
    if (created)
    {
        AS3_Instance_ctor(created, r14);
        created->vtable = &DAT_142ebfd90;
        RefCounted_142193e50* owner = source->owner;
        created->owner = owner;
        owner->refCount++;
        created->shared = shared;
        if (shared)
        {
            uint32_t flags = shared->flags;
            flags++;
            flags &= 0x8fbfffff;
            shared->flags = flags;
        }
        *out = created;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace f4m_142193e50

// @f4 0x142193ef0
// Scaleform::GFx::AS3::Instances::fl::XMLProcInstr::GetQName   as3_obj_xml.cpp:3058
namespace f4m_142193f00 {
extern char DAT_142ebfd90;

void* AS3_Traits_Alloc(void* traits) throw();
void AS3_Instance_ctor(void* object, void* traits) throw();

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class QName
{
public:
    void* vtable;
    uint8_t pad08[0x38];
    void* owner;
    void* flags;
};

template <class T>
class SPtr_193f00
{
public:
    T* pObject;
};

class XMLProcInstr
{
public:
    uint8_t pad00[0x28];
    void* traitsContext;
    uint8_t pad30[0x10];
    void* owner;
    uint8_t pad48[0x38];
    virtual SPtr_193f00<QName> GetQName();
};

}
}
}
}
}

using Scaleform::GFx::AS3::Instances::fl::QName;
using Scaleform::GFx::AS3::Instances::fl::SPtr_193f00;
using Scaleform::GFx::AS3::Instances::fl::XMLProcInstr;

struct TraitsContext_142193f00
{
    uint8_t pad00[0x80];
    void* traits;
};

struct Traits_142193f00
{
    uint8_t pad00[0x1a8];
    void* flags;
    uint8_t pad1b0[0x70];
    void* inner;
};

struct Inner_142193f00
{
    uint8_t pad00[0xc8];
    void* traitsArg;
};

struct Owner_142193f00
{
    uint8_t pad00[0x18];
    uint32_t refCount;
};

struct Flags_142193f00
{
    uint8_t pad00[0x20];
    uint32_t flags;
};

// src: PC_PDB_2019 0x142193f00
SPtr_193f00<QName> XMLProcInstr::GetQName()
{
    SPtr_193f00<QName> result;
    TraitsContext_142193f00* context = *(TraitsContext_142193f00**)((uint8_t*)this + 0x28);
    Traits_142193f00* traits = (Traits_142193f00*)context->traits;
    Inner_142193f00* inner = (Inner_142193f00*)traits->inner;
    void* traitsArg = inner->traitsArg;
    Flags_142193f00* flags = (Flags_142193f00*)traits->flags;

    QName* object = (QName*)AS3_Traits_Alloc(traitsArg);
    if (object != 0)
    {
        AS3_Instance_ctor(object, traitsArg);
        object->vtable = &DAT_142ebfd90;
        Owner_142193f00* owner = *(Owner_142193f00**)((uint8_t*)this + 0x40);
        object->owner = owner;
        owner->refCount++;
        object->flags = flags;
        if (flags != 0)
        {
            uint32_t value = flags->flags;
            value++;
            value &= 0x8fbfffff;
            flags->flags = value;
        }
        result.pObject = object;
    }
    else
    {
        result.pObject = 0;
    }
    return result;
}
}   // namespace f4m_142193f00

// @f4 0x142194010
// Scaleform::GFx::AS3::InstanceTraits::Function::GetReturnType   as3_obj_function.cpp:844
namespace f4m_142194020 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances { namespace fl { class GlobalObjectScript; } }

template <class T>
class SPtr {
public:
    T* ptr;

    T* operator->() const { return ptr; }
};

namespace Abc {

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    uint32_t Kind;
};

class MethodInfo {
public:
    long unk00;
    long RetTypeInd;
    long MethodBodyInfoInd;
};

class MethodBodyInfo {
public:
    long unk00;
    long unk04;
    long unk08;
    long unk0c;
    long unk10;
    long unk14;
    long MethodInfoInd;
};

class File {
public:
    uint8_t unk00[0xb0];
    Multiname* Multinames;
    uint8_t unkB8[0x28];
    MethodInfo** MethodInfos;
    uint8_t unkE8[0x70];
    MethodBodyInfo** MethodBodyInfos;
};

typedef long MiInd;

}

class VMAbcFile {
public:
    uint8_t unk00[0x98];
    Abc::File* pFile;
};

namespace InstanceTraits {

class Function {
public:
    const Abc::Multiname& GetReturnType() const;

    uint8_t unkF0[0xf0];
    const Abc::MiInd MethodInfoInd;
    const SPtr<VMAbcFile> File;
    const SPtr<Instances::fl::GlobalObjectScript> GOS;
};

inline Abc::File* GetAbcFile(const SPtr<VMAbcFile>& f) { return f.ptr->pFile; }

}
}
}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142194020
const Abc::Multiname& InstanceTraits::Function::GetReturnType() const
{
    const Abc::MiInd methodInfoInd = MethodInfoInd;
    Abc::MethodInfo* const methodInfo = GetAbcFile(File)->MethodInfos[methodInfoInd];
    Abc::File* const abcFile = GetAbcFile(File);
    Abc::MethodBodyInfo* const bodyInfo = abcFile->MethodBodyInfos[methodInfo->MethodBodyInfoInd];
    Abc::MethodInfo* const returnMethodInfo = abcFile->MethodInfos[bodyInfo->MethodInfoInd];
    return abcFile->Multinames[returnMethodInfo->RetTypeInd];
}
}   // namespace f4m_142194020

// @f4 0x142194120
// Scaleform::GFx::AS3::XMLParser::GetRootNodes   as3_obj_xml.cpp:354
namespace f4m_142194130 {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };
template<class T, int N> struct AllocatorLH {};

namespace GFx {
namespace AS3 {

namespace Instances { namespace fl { class XML; } }

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& o) throw() : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* pObject;
};

namespace Instances { namespace fl {

class XML
{
public:
    char pad00[0x20];
    uint32_t refCountFlags;         // 0x20

    void AddRef()
    {
        refCountFlags = (refCountFlags + 1) & 0x8fbfffff;
    }
};

} }

}}

template<class T, class A, class P>
class ArrayDataBase : public A
{
public:
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) throw();
    T* Data;
    unsigned __int64 Size;
    P Policy;

    void PushBack(const T& val) throw()
    {
        ResizeNoConstruct(this, Size + 1);
        ::new (Data + Size - 1) T(val);
    }
};

template <class T, int N, class P>
class ArrayLH
{
public:
    ArrayDataBase<T, AllocatorLH<T, N>, P> Data;
};

namespace GFx { namespace AS3 {

class XMLParser
{
public:
    void GetRootNodes(ArrayLH<SPtr<Instances::fl::XML>, 2, ArrayDefaultPolicy>& nodes) const;

    char pad00[0x20];
    SPtr<Instances::fl::XML>* RootData;     // 0x20
    unsigned __int64 RootSize;              // 0x28
};

// src: PC_PDB_2019 0x142194130
void XMLParser::GetRootNodes(ArrayLH<SPtr<Instances::fl::XML>, 2, ArrayDefaultPolicy>& nodes) const
{
    for (unsigned __int64 i = 0; i < RootSize; i++)
        nodes.Data.PushBack(RootData[i]);
}

}}}
}   // namespace f4m_142194130

// @f4 0x1421941e0
// Scaleform::GFx::AS3::InstanceTraits::UserDefined::GetScript   as3_obj_userdefined.cpp:482
namespace f4m_1421941f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xd8];
    Object2* md8; // +0xd8
};

struct Object2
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void AS3_VM_ExecuteCode(void*, int);

void* InstanceTraits_UserDefined_GetScript(Object* apArg1)
{
    if (apArg1->md8->m40 == 0)
    {
        Object2* value = apArg1->md8;
        apArg1->md8->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            AS3_VM_ExecuteCode(value->m28->m80, 1);
        }
    }
    return apArg1->md8;
}
}   // namespace f4m_1421941f0

// @f4 0x142194a80
// Scaleform::GFx::AS3::Instances::fl::XMLElement::HasProperty   as3_obj_xml.cpp:2297
namespace f4m_142194a90 {
struct Tag {};

struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    volatile unsigned int m0; // +0x0
};

struct StackObj28
{
    void* m0; // +0x0
    void* volatile m8; // +0x8
    ~StackObj28() {}
};

extern unsigned char DAT_142ec27e8[];
Object* GFx_AS3_GetVectorInd(void*, void*, void*);
int fl_XMLElement_ForEachAttr(void*, void*, void*);
int fl_XMLElement_ForEachChild(void*, void*, void*);

bool fl_XMLElement_HasProperty(void* apArg1, Object2* apArg2, Tag)
{
    char tmp2;
    {
      int tmp;
      {
        
        if ((GFx_AS3_GetVectorInd(&tmp2, apArg2, &tmp))->m0 != 0)
        {
            return (tmp == 0);
        }
        StackObj28 tmp3;
        tmp3.m8 = apArg1;
        tmp3.m0 = DAT_142ec27e8;
        if ((((uint8_t)(apArg2->m0 >> 3) & 1)) != 0)
        {
            return ((fl_XMLElement_ForEachAttr(apArg1, apArg2, &tmp3)) != 0);
        }
        if ((fl_XMLElement_ForEachChild(apArg1, apArg2, &tmp3)) != 0)
        {
            return true;
        }
      }
    }
    return false;
}
}   // namespace f4m_142194a90

// @f4 0x142194ce0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript::InitOnDemand   as3_obj_global.cpp:252
namespace f4m_142194cf0 {
typedef void (*Callback0V)(void);
extern void AS3_VM_ExecuteCode(uint64_t, uint64_t);

void fl_GlobalObjectScript_InitOnDemand(int64_t *argument1)
{
  if ((char)argument1[8] == '\0') {
    ((Callback0V)(*(uint64_t *)(*argument1 + 0xa0)))();
    if (*(char *)(*(int64_t *)(argument1[5] + 0x80) + 0xa8) == '\0') {
      AS3_VM_ExecuteCode((uint64_t)(*(int64_t *)(argument1[5] + 0x80)), (uint64_t)(1));
      return;
    }
  }
  return;
}
}   // namespace f4m_142194cf0

// @f4 0x142194d30
// Scaleform::GFx::AS3::InstanceTraits::UserDefined::InitOnDemand   as3_obj_userdefined.cpp:466
namespace f4m_142194d40 {
typedef void (*Callback1V)(uint64_t);
extern void AS3_VM_ExecuteCode(uint64_t, uint64_t);

void InstanceTraits_UserDefined_InitOnDemand(int64_t argument1)
{
  int64_t *value1;

  value1 = *(int64_t **)(argument1 + 0xd8);
  if ((char)value1[8] == '\0') {
    ((Callback1V)(*(uint64_t *)(*value1 + 0xa0)))((uint64_t)(value1));
    if (*(char *)(*(int64_t *)(value1[5] + 0x80) + 0xa8) == '\0') {
      AS3_VM_ExecuteCode((uint64_t)(*(int64_t *)(value1[5] + 0x80)), (uint64_t)(1));
    }
  }
  value1 = *(int64_t **)(argument1 + 0xd8);
  if ((char)value1[8] == '\0') {
    ((Callback1V)(*(uint64_t *)(*value1 + 0xa0)))((uint64_t)(value1));
    if (*(char *)(*(int64_t *)(value1[5] + 0x80) + 0xa8) == '\0') {
      AS3_VM_ExecuteCode((uint64_t)(*(int64_t *)(value1[5] + 0x80)), (uint64_t)(1));
    }
  }
  return;
}
}   // namespace f4m_142194d40

// @f4 0x142195290
// Scaleform::GFx::AS3::Classes::fl::RegExp::InitPrototype   as3_obj_regexp.cpp:452
namespace f4m_1421952a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

extern unsigned char f_6[];
void AS3_Class_InitPrototypeFromVTableCheckType(void*, void*);
void AS3_Object_AddDynamicFunc(void*, void*);

void fl_RegExp_InitPrototype(Object* apArg1, void* apArg2)
{
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf23(apArg2);
    }
    AS3_Class_InitPrototypeFromVTableCheckType(apArg1, apArg2);
    AS3_Object_AddDynamicFunc(apArg2, f_6);
}
}   // namespace f4m_1421952a0

// @f4 0x1421952e0
// Scaleform::GFx::AS3::Classes::fl::String::InitPrototype   as3_obj_string.cpp:1192
namespace f4m_1421952f0 {
struct Object_142195150;

class Handler_1421952f0 {
public:
    virtual void unk00();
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Object_1421952f0 {
    uint8_t unk00[0x40];                 
    Handler_1421952f0* handler;          
};

struct Descriptor_1421952f0 {
    void* name;                          
    uint32_t index;                      
};

struct Object2_1421952f0 {
    uint8_t unk00[0x30];                 
};

extern uint8_t AS3_Class_ConvertCopy;
extern Object2_1421952f0 fl_String_f[2];

void AS3_Class_InitPrototypeFromVTable(Object_1421952f0* source, void* event, Descriptor_1421952f0 descriptor);
void AS3_Object_AddDynamicFunc(void*,void*);
void AS3_Class_AddConstructor(Object_142195150*,void*);

void fl_String_InitPrototype(Object_1421952f0* source, void* event)
{
    Handler_1421952f0* handler = source->handler;
    if (handler != 0)
        handler->unkb8();

    Descriptor_1421952f0 descriptor = { &AS3_Class_ConvertCopy, 0 };
    AS3_Class_InitPrototypeFromVTable(source, event, descriptor);

    for (uint32_t i = 0; i < 2; ++i)
        AS3_Object_AddDynamicFunc(event, (void*)(&fl_String_f[i]));

    return AS3_Class_AddConstructor((Object_142195150*)source, event);
}
}   // namespace f4m_1421952f0

// @f4 0x142195390
// Scaleform::GFx::AS3::Classes::fl::XML::InitPrototype   as3_obj_xml.cpp:5059
namespace f4m_1421953a0 {
struct Object_142195150;

class Object_1421953a0;

class Object_1421953a0
{
public:
    virtual void unk00();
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Owner_1421953a0
{
    uint8_t unk00[0x40];
    Object_1421953a0* object;
};

extern uint8_t fl_XML_f;

void AS3_Class_InitPrototypeFromVTableCheckType(Owner_1421953a0* owner, void* arg);
void AS3_Object_AddDynamicFunc(void* arg, void* entry);
void AS3_Class_AddConstructor(Object_142195150*,void*);

void fl_XML_InitPrototype(Owner_1421953a0* owner, void* arg)
{
    Object_1421953a0* object = owner->object;
    if (object != 0)
        object->unkb8();

    AS3_Class_InitPrototypeFromVTableCheckType(owner, arg);

    uint8_t* entry = &fl_XML_f;
    for (int i = 0; i < 3; ++i)
    {
        AS3_Object_AddDynamicFunc(arg, entry);
        entry += 0x30;
    }

    AS3_Class_AddConstructor((Object_142195150*)owner, arg);
}
}   // namespace f4m_1421953a0

// @f4 0x142195410
// Scaleform::GFx::AS3::Classes::fl::XMLList::InitPrototype   as3_obj_xmllist.cpp:1989
namespace f4m_142195420 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Classes
			{
				namespace fl
				{
					class XMLList;
				}
			}

			struct ThunkInfo
			{
				void* Method;
				const void* Name;
				const char* NamespaceName;
				uint64_t NamespaceKind;
				uint64_t MinArgNum;
				uint64_t MaxArgNum;
			};

			class Object
			{
				friend class Classes::fl::XMLList;

			protected:
				void AddDynamicFunc(const ThunkInfo& func);
			};

			class Class
			{
			public:
				virtual ~Class();
			virtual void V01();
			virtual void V02();
			virtual void V03();
			virtual void V04();
			virtual void V05();
			virtual void V06();
			virtual void V07();
			virtual void V08();
			virtual void V09();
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
				virtual void InitPrototype(Object& obj) const;

				Class* GetParentClass() const { return pParentClass; }
				void InitPrototypeFromVTableCheckType(Object& obj) const;

			protected:
				void AddConstructor(Object& obj) const;

			public:
				uint64_t unk08;
				uint64_t unk10;
				uint64_t unk18;
				uint64_t unk20;
				uint64_t unk28;
				uint64_t unk30;
				uint64_t unk38;
				Class* pParentClass;
			};

			namespace Classes
			{
				namespace fl
				{
					extern const ThunkInfo fl_XMLList_f[2];

					class XMLList : public Class
					{
					private:
						virtual void InitPrototype(Object& obj) const;
					};

					// src: PC_PDB_2019 0x142195420
					void XMLList::InitPrototype(Object& obj) const
					{
						if (GetParentClass())
							GetParentClass()->InitPrototype(obj);
						InitPrototypeFromVTableCheckType(obj);
						for (size_t i = 0; i < sizeof(fl_XMLList_f) / sizeof(fl_XMLList_f[0]); ++i)
							obj.AddDynamicFunc(fl_XMLList_f[i]);
						AddConstructor(obj);
					}
				}
			}
		}
	}
}
}   // namespace f4m_142195420

// @f4 0x1421956e0
// Scaleform::GFx::AS3::ClassTraits::UserDefined::Initialize   as3_obj_userdefined.cpp:171
namespace f4m_1421956f0 {
struct VirtualObject_1421956f0
{
    virtual void unk00() = 0;                                  
    virtual void unk08() = 0;                                  
    virtual void unk10() = 0;                                  
    virtual void unk18() = 0;                                  
    virtual void unk20() = 0;                                  
    virtual void unk28() = 0;                                  
    virtual void unk30() = 0;                                  
    virtual void unk38() = 0;                                  
    virtual void unk40() = 0;                                  
    virtual void unk48() = 0;                                  
    virtual void* unk50(uint32_t id, void* unused) = 0;        
};

struct SubObject_1421956f0
{
    uint8_t unk00[0x30];                                       
    VirtualObject_1421956f0* unk30;                            
    uint8_t unk38[0x70];                                       
    uint8_t flagA8;                                            
};

struct Target_1421956f0
{
    uint8_t unk00[0xc8];                                       
    Target_1421956f0* unkC8;                                   
};

struct Object_1421956f0
{
    uint8_t unk00[0x80];                                       
    SubObject_1421956f0* unk80;                                
    void* unk88;                                               
    void* unk90;                                               
    uint8_t unk98[0x30];                                       
    void* unkC8;                                               
    uint64_t unkD0;                                            
    uint64_t unkD8;                                            
};

Target_1421956f0* ClassTraits_UserDefined_GetSuperClassTraits(uint64_t first, uint64_t second);
void AS3_SPtr_SetPtr_8(void** slot, Target_1421956f0* target);
Target_1421956f0* InstanceTraits_UserDefined_ctor(void* source, uint64_t first, Target_1421956f0* current, uint64_t second);
void ClassTraits_Traits_SetInstanceTraits(Object_1421956f0* self, Target_1421956f0* value);
void ClassTraits_UserDefined_RegisterSlots(Object_1421956f0* self, bool* result);

bool* ClassTraits_UserDefined_Initialize(Object_1421956f0* self, bool* result)
{
    Target_1421956f0* target = ClassTraits_UserDefined_GetSuperClassTraits(self->unkD0, self->unkD8);
    if (self->unk80->flagA8 != 0) {
        *result = false;
        return result;
    }
    void** slot = &self->unk90;
    if (*slot == 0)
        AS3_SPtr_SetPtr_8(slot, target);
    if (self->unkC8 != 0) {
        *result = true;
        return result;
    }
    Target_1421956f0* best = 0;
    Target_1421956f0* current = target;
    if (current != 0) {
        if (current->unkC8 == best) {
            void* context;
            ClassTraits_UserDefined_Initialize((Object_1421956f0*)current, (bool*)&context);
            if (self->unk80->flagA8 != 0) {
                *result = false;
                return result;
            }
        }
        current = current->unkC8;
    } else {
        current = best;
    }
    void* found = self->unk80->unk30->unk50(0xe8, 0);
    if (found != 0)
        best = InstanceTraits_UserDefined_ctor(found, self->unkD0, current, self->unkD8);
    ClassTraits_Traits_SetInstanceTraits(self, best);
    if (self->unk80->flagA8 != 0) {
        *result = false;
    } else {
        ClassTraits_UserDefined_RegisterSlots(self, result);
    }
    return result;
}
}   // namespace f4m_1421956f0

// @f4 0x142195830
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::InitializeOnDemand   as3_obj_global.cpp:553
namespace f4m_142195840 {
namespace Scaleform
{
    template <typename T>
    class Pickable
    {
    public:
        T* pV;
        explicit Pickable(T* p) : pV(p) {}
    };

    namespace GFx
    {
        class ASString;

        namespace AS3
        {
            class SlotInfo;
            class Class;
            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class VMAppDomain;

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    uint64_t unk00[0x19];
                    void* pITraits;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class VM
            {
            public:
                uint64_t unk00[0x10];
                VM* pVM;

                VMAppDomain& GetFrameAppDomain() const;
                const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        uint64_t unk00[4];
                        mutable uint32_t RefCount;
                        uint32_t unk24;
                        int64_t Kind : 4;
                        uint64_t IsInterface : 1;

                        enum NamespaceKind
                        {
                            NS_Public = 0
                        };

                        NamespaceKind GetKind() const
                        {
                            return static_cast<NamespaceKind>(Kind);
                        }

                        void AddRef() const
                        {
                            RefCount = (RefCount + 1) & 0x8fbfffffu;
                        }
                    };

                    class GlobalObject
                    {
                    public:
                        virtual ~GlobalObject();
                        uint64_t unk08[4];
                        VM* pTraits;
                    };

                    class GlobalObjectCPP : public GlobalObject
                    {
                    public:
                        const SlotInfo& AddFixedSlot(Class& cl, Pickable<const Namespace> ns, uint64_t& index);
                        virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Namespace& ns, uint64_t& index);
                    };
                }
            }
        }
    }
}

extern Scaleform::GFx::AS3::Class& AS3_Traits_GetConstructor(void* apTraits);

// src: PC_PDB_2019 0x142195840
const Scaleform::GFx::AS3::SlotInfo* Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::InitializeOnDemand(
    const Scaleform::GFx::AS3::SlotInfo* si,
    const Scaleform::GFx::ASString& name,
    const Scaleform::GFx::AS3::Instances::fl::Namespace& ns,
    uint64_t& index)
{
    if (si != nullptr || ns.GetKind() != Namespace::NS_Public)
        return si;
    VM* vm = pTraits->pVM;
    const ClassTraits::Traits* ct = vm->Resolve2ClassTraits(name, ns, vm->GetFrameAppDomain());
    if (ct != nullptr)
    {
        Class& cl = AS3_Traits_GetConstructor(ct->pITraits);
        ns.AddRef();
        si = &AddFixedSlot(cl, Pickable<const Namespace>(&ns), index);
    }
    return si;
}
}   // namespace f4m_142195840

// @f4 0x1421958f0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript::InitializeOnDemand   as3_obj_global.cpp:244
namespace f4m_142195900 {
typedef void (*Callback0V)(void);
extern void AS3_VM_ExecuteCode(uint64_t, uint64_t);

int64_t fl_GlobalObjectScript_InitializeOnDemand(int64_t *argument1,int64_t argument2)
{
  if ((argument2 != 0) && ((char)argument1[8] == '\0')) {
    ((Callback0V)(*(uint64_t *)(*argument1 + 0xa0)))();
    if (*(char *)(*(int64_t *)(argument1[5] + 0x80) + 0xa8) == '\0') {
      AS3_VM_ExecuteCode((uint64_t)(*(int64_t *)(argument1[5] + 0x80)), (uint64_t)(1));
    }
  }
  return argument2;
}
}   // namespace f4m_142195900

// @f4 0x142195c80
// Scaleform::GFx::AS3::Instances::fl::XMLElement::InsertChildAfter   as3_obj_xml.cpp:2457
#pragma push_macro("S")
namespace f4m_142195c90 {
// src: PC_PDB_2019 0x142195c90
// Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Object;

class Value {
public:
    enum KindType { kUndefined = 0, kString = 10, kObject = 12, kClass = 13, kFunction = 14, kNamespace = 15 };
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsObjectStrict() const { const KindType k = GetKind(); return k >= kObject && k <= kNamespace; }
    bool IsNull() const { return (IsObjectStrict() || GetKind() == kString) && value.pObj == 0; }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    unsigned long Flags;
    void* Bonus;
    union VU { Object* pObj; void* p; } value;
    void* pExtra;
};

template <class T> class SPtr { public: T* pObject; T* GetPtr() const { return pObject; } };

namespace Instances { namespace fl {
class Namespace; class XMLAttr; class XML;

template <class T> struct ArrayLHStub { T* Data; unsigned __int64 Size; unsigned __int64 Policy; };

class XML {
public:
#define S(n) virtual void VirtualSlot##n();
    S(0) S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9) S(10) S(11) S(12) S(13) S(14) S(15) S(16) S(17) S(18) S(19)
    S(20) S(21) S(22) S(23) S(24) S(25) S(26) S(27) S(28) S(29) S(30) S(31) S(32) S(33) S(34) S(35) S(36) S(37) S(38)
#undef S
    virtual CheckResult InsertChildAt(unsigned __int64 pos, const Value& child);
    void* pUnknown08; void* pUnknown10; void* pUnknown18; void* pUnknown20;
    void* pUnknown28; void* pUnknown30; void* pUnknown38; void* pUnknown40; void* pUnknown48;
};

class XMLElement : public XML {
public:
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
    XML* ToXML(const Value& v) const;
    bool FindChild(XML* ch, unsigned int& ind) const {
        const unsigned __int64 n = Children.Size;
        for (unsigned __int64 i = 0; i < n; ++i) {
            if (Children.Data[i].GetPtr() == ch) { ind = static_cast<unsigned int>(i); return true; }
        }
        return false;
    }
    SPtr<Namespace> Ns;
    ArrayLHStub<SPtr<Namespace> > Namespaces;
    ArrayLHStub<SPtr<XMLAttr> > Attrs;
    ArrayLHStub<SPtr<XML> > Children;
};

CheckResult XMLElement::InsertChildAfter(const Value& child1, const Value& child2)
{
    bool result = false;
    if (child1.IsNullOrUndefined()) {
        result = InsertChildAt(0, child2);
    } else if (XML* ch1 = ToXML(child1)) {
        unsigned int ind;
        if (FindChild(ch1, ind))
            result = InsertChildAt(ind + 1, child2);
    }
    return result;
}
}}}}}
}   // namespace f4m_142195c90
#pragma pop_macro("S")

// @f4 0x142196310
// Scaleform::GFx::AS3::Instances::fl::XMLElement::InsertChildBefore   as3_obj_xml.cpp:2485
namespace f4m_142196320 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r = true) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    unsigned int Flags; // +0x00
    unsigned int pad04;
    void* VWeak; // +0x08
    void* VObj1; // +0x10
    void* VObj2; // +0x18

    bool IsNullOrUndefined() const {
        unsigned int k = Flags & 0x1F;
        return k == 0 || (((k >= 12 && k <= 15) || k == 10) && VObj1 == 0);
    }
};

namespace Instances {
namespace fl {

class XML;

class XMLElement {
public:
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void v30() {}
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void v60() {}
    virtual void v68() {}
    virtual void v70() {}
    virtual void v78() {}
    virtual void v80() {}
    virtual void v88() {}
    virtual void v90() {}
    virtual void v98() {}
    virtual void va0() {}
    virtual void va8() {}
    virtual void vb0() {}
    virtual void vb8() {}
    virtual void vc0() {}
    virtual void vc8() {}
    virtual void vd0() {}
    virtual void vd8() {}
    virtual void ve0() {}
    virtual void ve8() {}
    virtual void vf0() {}
    virtual void vf8() {}
    virtual void v100() {}
    virtual void v108() {}
    virtual void v110() {}
    virtual void v118() {}
    virtual void v120() {}
    virtual void v128() {}
    virtual void v130() {}
    virtual CheckResult InsertChildAt(unsigned __int64 pos, const Value& value) { return CheckResult(false); } // +0x138

    char pad08[0x80];
    XML** ChildrenData; // +0x88
    unsigned __int64 ChildrenSize; // +0x90

    XML* ToXML(const Value& v) const;

    CheckResult InsertChildBefore_142196320(const Value& child1, const Value& child2);
};

CheckResult XMLElement::InsertChildBefore_142196320(const Value& child1, const Value& child2) {
    bool result = false;
    if (child1.IsNullOrUndefined()) {
        result = InsertChildAt(static_cast<unsigned int>(ChildrenSize), child2);
    } else {
        XML* x = ToXML(child1);
        if (x) {
            unsigned __int64 n = ChildrenSize;
            for (unsigned __int64 i = 0; i < n; ++i) {
                if (ChildrenData[i] == x) {
                    result = InsertChildAt(static_cast<unsigned int>(i), child2);
                    break;
                }
            }
        }
    }
    return CheckResult(result);
}

}
}
}
}
}
}   // namespace f4m_142196320

// @f4 0x1421965d0
// Scaleform::GFx::AS3::IsNCNameChar   as3_obj_xml.cpp:3302
namespace f4m_1421965e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

    bool Result;
};

CheckResult IsNameStartChar(int c);

// src: PC_PDB_2019 0x1421965e0
CheckResult IsNCNameChar(int c)
{
    bool part = IsNameStartChar(c) || static_cast<unsigned>(c - '-') <= 1 || static_cast<unsigned>(c - '0') <= 9;
    if (!part)
    {
        if (c == 0xB7)
            part = true;
        else if (static_cast<unsigned>(c - 0x300) <= 0x6F || static_cast<unsigned>(c - 0x203F) <= 1)
            part = true;
    }
    return CheckResult(part && c != ':');
}

}
}
}
}   // namespace f4m_1421965e0

// @f4 0x142196650
// Scaleform::GFx::AS3::IsNCNameStartChar   as3_obj_xml.cpp:3307
namespace f4m_142196660 {
bool* GFx_AS3_IsNameStartChar(int* state);

bool* GFx_AS3_IsNCNameStartChar(bool* result, int ch)
{
    int state = 0;
    bool* flag = GFx_AS3_IsNameStartChar(&state);
    if (*flag && ch != 0x3a)
        *result = true;
    else
        *result = false;
    return result;
}
}   // namespace f4m_142196660

// @f4 0x1421966c0
// Scaleform::GFx::AS3::IsNameChar   as3_obj_xml.cpp:3273
namespace f4m_1421966d0 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};

Object* GFx_AS3_IsNameStartChar(void*, int);

void* GFx_AS3_IsNameChar(Object2* apArg1, int apArg2)
{
    int tmp;
    if (((((GFx_AS3_IsNameStartChar(&tmp, apArg2))->m0 == 0 && ((unsigned int)(apArg2 - 0x2d)) > 1) && ((unsigned int)(apArg2 - 0x30)) > 9) && apArg2 != 0xb7) && ((unsigned int)(apArg2 - 0x300)) > 0x6f)
    {
        if (((unsigned int)(apArg2 - 0x203f)) <= 1)
        {
            apArg1->m0 = 1;
            return apArg1;
        }
        apArg1->m0 = 0;
        return apArg1;
    }
    apArg1->m0 = 1;
    return apArg1;
}
}   // namespace f4m_1421966d0

// @f4 0x142196730
// Scaleform::GFx::AS3::IsNameStartChar   as3_obj_xml.cpp:3208
namespace f4m_142196740 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev


namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result; // +0x0
};



// src: PC_PDB_2019 0x142196740
CheckResult IsNameStartChar(int c)
{
    if ((((((((((((((c != 0x3a && c != 0x5f) && ((unsigned int)(c - 0x41)) > 0x19) && ((unsigned int)(c - 0x61)) > 0x19) && ((unsigned int)(c - 0xc0)) > 0x16) && ((unsigned int)(c - 0xd8)) > 0x1e) && ((unsigned int)(c - 0xf8)) > 0x207) && ((unsigned int)(c - 0x370)) > 0xd) && ((unsigned int)(c - 0x37f)) > 0x1c80) && ((unsigned int)(c - 0x200c)) > 1) && ((unsigned int)(c - 0x2070)) > 0x11f) && ((unsigned int)(c - 0x2c00)) > 0x3ef) && ((unsigned int)(c - 0x3001)) > 0xa7fe) && ((unsigned int)(c - 0xf900)) > 0x4cf) && ((unsigned int)(c - 0xfdf0)) > 0x20d)
    {
        if (((unsigned int)(c - 0x10000)) <= 0xdffff)
        {
            return CheckResult(true);
        }
        return CheckResult(false);
    }
    return CheckResult(true);
}
}
}
}
}   // namespace f4m_142196740

// @f4 0x142196810
// Scaleform::GFx::AS3::IsNamespaceObject   as3_value.h:1993
namespace f4m_142196820 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool GFx_AS3_IsNamespaceObject(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 0xb);
}
}   // namespace f4m_142196820

// @f4 0x142196820
// Scaleform::GFx::AS3::IsNsDeclPref   as3_obj_xml.cpp:363
namespace f4m_142196830 {
bool GFx_AS3_IsNsDeclPref(uint64_t length, const char* data)
{
    if (length > 4)
    {
        if (data[0] == 'x' && data[1] == 'm' && data[2] == 'l' && data[3] == 'n' && data[4] == 's')
            return true;
    }
    return false;
}
}   // namespace f4m_142196830

// @f4 0x1421968d0
// Scaleform::GFx::AS3::IsValidName   as3_obj_xml.cpp:3312
namespace f4m_1421968e0 {
namespace Scaleform
{
namespace GFx
{

class ASStringNode
{
public:
    const char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;
    unsigned GetLength() const;
    char operator[](unsigned index) const
    {
        return pNode->pData[index];
    }
};

class ASString : public ASConstString
{
};

namespace AS3
{

class CheckResult
{
public:
    CheckResult(bool r) : Result(r)
    {
    }
    ~CheckResult()
    {
    }
    bool Result;
};

__declspec(noalias) CheckResult IsNameStartChar(int c);

// src: PC_PDB_2019 0x1421968e0
CheckResult IsValidName(const ASString& name)
{
    if (name.GetLength() == 0)
        return CheckResult(false);

    if (!IsNameStartChar(name[0]).Result)
        return CheckResult(false);

    const unsigned nameSize = name.GetLength();
    for (unsigned i = 1; i < nameSize; ++i)
    {
        char ch = name[i];
        if (IsNameStartChar(ch).Result)
            continue;
        if ((unsigned)(ch - '-') <= 1)
            continue;
        if ((unsigned)(ch - '0') <= 9)
            continue;
        if (ch == 0xB7)
            continue;
        if ((unsigned)(ch - 0x300) <= 0x6F)
            continue;
        if ((unsigned)(ch - 0x203F) <= 1)
            continue;
        return CheckResult(false);
    }
    return CheckResult(true);
}

}
}
}
}   // namespace f4m_1421968e0

// @f4 0x1421969b0
// Scaleform::GFx::AS3::Instances::fl::IsWhiteSpaceString   as3_obj_xml.cpp:2564
namespace f4m_1421969c0 {
bool GFx_ASUtils_IsWhiteSpace(int character);

struct StringResult_1421969c0 {
    char* data;
    uint8_t unk08[0x18];
    uint32_t length;
};

struct StringHolder_1421969c0 {
    StringResult_1421969c0* string;
};

bool Instances_fl_IsWhiteSpaceString(StringHolder_1421969c0* holder)
{
    uint32_t index = 0;
    uint32_t length = holder->string->length;
    if (index < length) {
        do {
            char character = holder->string->data[index];
            if (!GFx_ASUtils_IsWhiteSpace((int)(signed char)character))
                return false;
            index++;
        } while (index < holder->string->length);
    }
    return true;
}
}   // namespace f4m_1421969c0

// @f4 0x142196a90
// Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::LogWarning   gfx_log.h:245
namespace f4m_142196aa0 {
namespace Scaleform {
class LogMessageId {
    unsigned int value;
public:
    LogMessageId(unsigned int id) : value(id) {}
    LogMessageId(const LogMessageId& other) : value(other.value) {}
};
class Log {
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId id, const char* format, va_list args);
};
namespace GFx {
class State {
    uintptr_t stateData[2];
public:
    virtual ~State();
};
template<class T> class LogBase {
public:
    virtual ~LogBase();
    void LogWarning(const char* format, ...) const;
};
class LogState : public State, public LogBase<LogState> {
    Log* log;
public:
    Log* GetLog() const { return log; }
};
}}

Scaleform::Log* Scaleform_Log_GetGlobalLog();

// src: PC_PDB_2019 0x142196aa0
template<> void Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::LogWarning(const char* format, ...) const
{
    va_list args;
    va_start(args, format);
    const LogState* state = static_cast<const LogState*>(this);
    Log* log = state->GetLog() ? state->GetLog() : Scaleform_Log_GetGlobalLog();
    log->LogMessageVarg(LogMessageId(0x21000), format, args);
    va_end(args);
}
}   // namespace f4m_142196aa0

// @f4 0x142196af0
// Scaleform::GFx::AS3::LookupNamespace   as3_obj_xml.cpp:3330
namespace f4m_142196b00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    unsigned char m38;
    uint8_t pad39[0xf];
    unsigned char m48;
};

struct Object2
{
    void* m0;
    void* m8;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0x8];
    unsigned char m48;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0x8];
    unsigned char m48;
};

void AS3_Value_Assign_2(void*, void*);
void* AS3_VM_MakeNamespace(void*, void*, int, void*, void*);

void* GFx_AS3_LookupNamespace(Object3* apArg1, Object* apArg2, Object2* apArg3)
{
    void* result;
    uint64_t i;
    Object5* current;
    void* namespaceValue;

    result = AS3_VM_MakeNamespace(apArg2->m30, apArg1, 0, &apArg2->m38, &apArg2->m48);
    if (apArg3 != nullptr)
    {
        uint64_t count = (uint64_t)apArg3->m8;
        i = 0;
        if (count != 0)
        {
            namespaceValue = apArg1->m0->m38;
            current = (Object5*)apArg3->m0;
            do
            {
                Object6* item = current->m0;
                if (item->m38 == namespaceValue)
                {
                    AS3_Value_Assign_2(&apArg1->m0->m48, (uint8_t*)item + 0x48);
                    break;
                }
                ++i;
                current = (Object5*)((uint8_t*)current + 8);
            } while (i < count);
        }
    }
    return apArg1;
}
}   // namespace f4m_142196b00

// @f4 0x142196b80
// Scaleform::GFx::AS3::Classes::Function::MakeCheckTypeInstance   as3_obj_function.cpp:63
namespace f4m_142196b90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
    uint8_t pad88[0x50];
    void* md8; // +0xd8
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30; // +0x30
};

struct Object4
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
    virtual Object5* vf10(int, int, void*);
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    void* m50; // +0x50
};

struct Object6
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebf030[];
void Instances_FunctionBase_ctor(Object5*, void*);

void* Classes_Function_MakeCheckTypeInstance(Object* apArg1, Object6* apArg2, void* apArg3, void* apArg4)
{
    void* value = apArg1->m28->md8;
    Object5* result = (Object5*)(apArg1->m28->m80->m30->vf10(0 + 0x58, 0, apArg4));
    if (result != 0)
    {
        Instances_FunctionBase_ctor(result, value);
        result->m48 = apArg4;
        result->m0 = DAT_142ebf030;
        result->m50 = apArg3;
        apArg2->m0 = result;
    }
    else
    {
        apArg2->m0 = 0;
    }
    return apArg2;
}
}   // namespace f4m_142196b90

// @f4 0x142196d20
// Scaleform::GFx::AS3::ClassTraits::Function::MakeClassTraits   as3_obj_function.cpp:998
namespace f4m_142196d30 {
extern void* AS3_fl_FunctionCI;

void* ClassTraits_Function_ctor(void* object, void* key, void* typeInfo);

struct AllocatorHolder_142196d30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* allocator;
};

struct AllocatorVtable_142196d30
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* (*unk50)(void* self, uint32_t size, uint32_t flags);
};

struct AllocatorObject_142196d30
{
    AllocatorVtable_142196d30* vtable;
};

void** ClassTraits_Function_MakeClassTraits(void** slot, AllocatorHolder_142196d30* holder)
{
    AllocatorObject_142196d30* allocator = (AllocatorObject_142196d30*)holder->allocator;
    void* object = allocator->vtable->unk50(allocator, 0xf0, 0);

    if (object)
        *slot = ClassTraits_Function_ctor(object, holder, &AS3_fl_FunctionCI);
    else
        *slot = 0;

    return slot;
}
}   // namespace f4m_142196d30

// @f4 0x142196d90
// Scaleform::GFx::AS3::Instances::fl::Date::DateHolder::MakeDate   as3_obj_date.cpp:944
namespace f4m_142196da0 {
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    double POSITIVE_INFINITY();
    inline bool IsNonFinite(double value) {
        const uint64_t exponent = 0x7ff0000000000000ULL;
        return (*reinterpret_cast<const uint64_t*>(&value) & exponent) == exponent;
    }
}
namespace AS3 { namespace Instances { namespace fl {
class Date {
public:
    static double MakeDay(double, double, double);
    struct DateHolder {
        double Entries[3];
        double TimeInDay, TZA;
        double MakeDate() const;
    };
};
// src: PC_PDB_2019 0x142196da0
 double Date::DateHolder::MakeDate() const
{
    double value = MakeDay(Entries[0], Entries[1], Entries[2]) * 86400000.0 + TimeInDay - TZA;
    if (NumberUtil::IsNonFinite(value) || fabs(value) > 8.64e15)
        return NumberUtil::POSITIVE_INFINITY();
    return value > 0.0 ? floor(value) : ceil(value);
}
}}}}}
}   // namespace f4m_142196da0

// @f4 0x142196f40
// Scaleform::GFx::AS3::Instances::fl::Date::TimeHolder::MakeDate   as3_obj_date.cpp:926
namespace f4m_142196f50 {
struct TimeData_142196f50
{
    double unk00; 
    double unk08; 
    double unk10; 
    double unk18; 
    double unk20; 
    double unk28; 
};

extern "C" double DAT_142ec3ad8;
extern "C" double DAT_142ec3af8;

extern "C" double fl_Date_MakeTime(double a, double b, double c, double d);
extern "C" double GFx_NumberUtil_NaN();
extern "C" double fabs(double value);
extern "C" double floor(double value);
extern "C" double ceil(double value);

double Date_TimeHolder_MakeDate(TimeData_142196f50* data)
{
    double base = fl_Date_MakeTime(data->unk00, data->unk08, data->unk10, data->unk18);

    __m128d field = _mm_load_sd(&data->unk20);
    __m128d product = _mm_mul_sd(field, _mm_load_sd(&DAT_142ec3ad8));
    double scaled = _mm_cvtsd_f64(product) + base - data->unk28;

    union { double d; uint64_t u; } bits;
    bits.d = scaled;
    if ((bits.u & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL || fabs(scaled) > DAT_142ec3af8)
        return GFx_NumberUtil_NaN();

    return scaled > 0.0 ? floor(scaled) : ceil(scaled);
}
}   // namespace f4m_142196f50

// @f4 0x142197350
// Scaleform::GFx::AS3::Classes::Function::MakeInstance   as3_obj_function.cpp:36
namespace f4m_142197360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void* AS3_Traits_Alloc(void*);
void* AS3_VMAbcFile_GetFunctionInstanceTraits(void*, void*, int, int);
void* Instances_Function_ctor(void*, void*, void*);

void* Classes_Function_MakeInstance(void* apArg1, Object* apArg2, void* apArg3, int apArg4, void* apArg5, void* apArg6)
{
    void* result = AS3_VMAbcFile_GetFunctionInstanceTraits(apArg3, apArg6, apArg4, apArg4);
    void* result2 = AS3_Traits_Alloc(result);
    if (result2 != 0)
    {
        void* result3 = Instances_Function_ctor(result2, result, apArg5);
        apArg2->m0 = result3;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142197360

// @f4 0x1421973c0
// Scaleform::GFx::AS3::InstanceTraits::Function::MakeInstance   as3_obj_function.h:395
namespace f4m_1421973d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void* AS3_Traits_Alloc(void*, void*, void*);
void* Instances_FunctionBase_ctor(void*, void*);

void* InstanceTraits_Function_MakeInstance(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = AS3_Traits_Alloc(apArg3, apArg2, apArg3);
    if (result != 0)
    {
        void* result2 = Instances_FunctionBase_ctor(result, apArg1);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1421973d0

// @f4 0x142197410
// Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObjectScript::MakeInstance   as3_obj_global.cpp:1174
namespace f4m_142197420 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2d90[];
void AS3_Instance_ctor(Object*, void*);
Object* AS3_Traits_Alloc(void*, void*);

void* fl_GlobalObjectScript_MakeInstance(void* apArg1, Object2* apArg2)
{
    Object* result = AS3_Traits_Alloc(apArg1, apArg2);
    if (result != 0)
    {
        AS3_Instance_ctor(result, apArg1);
        result->m40 = 0;
        result->m0 = DAT_142ec2d90;
        apArg2->m0 = result;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142197420

// @f4 0x1421974f0
// Scaleform::GFx::AS3::InstanceTraits::fl::QName::MakeInstance   as3_obj_qname.h:214
namespace f4m_142197500 {
// src: PC_PDB_2019 0x142197500 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ebfd90[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
void AS3_Instance_ctor(uint8_t*, uint8_t*);

uint8_t* fl_QName_MakeInstance(uint8_t* self, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint8_t* a4)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* r0;
    uint64_t t1;
    uint32_t t2;
    r0 = AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        AS3_Instance_ctor(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142ebfd90;
        t1 = *(uint64_t*)(a3);
        *(uint64_t*)(r0 + 0x40) = t1;
        *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x18) = (*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x18) + 1);
        *(uint64_t*)(r0 + 0x48) = (uint64_t)a4;
        if (((uint64_t)a4 != (uint64_t)0)) {
            t2 = *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x20);
            *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x20) = ((t2 + 1) & 0x8fbfffffu);
            v0 = (uint8_t*)((t2 + 1) & 0x8fbfffffu);
        } else {
            v0 = DAT_142ebfd90;
        }
        *(uint64_t*)(a1) = (uint64_t)r0;
        v1 = r0;
        v2 = v0;
    } else {
        *(uint64_t*)(a1) = (uint64_t)0;
        v1 = 0;
        v2 = 0;
    }
    return a1;
}
}   // namespace f4m_142197500

// @f4 0x142197670
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::MakeInstance   as3_obj_xml.cpp:3162
namespace f4m_142197680 {
extern "C" const void* const DAT_142ec1950[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    unsigned long RefCount;
};

struct ASString
{
    ASStringNode* pNode;

    ASString& operator=(const ASString& other)
    {
        pNode = other.pNode;
        ++pNode->RefCount;
        return *this;
    }
};

class MemoryHeap
{
public:
    virtual void slot08() {}
    virtual void slot10() {}
    virtual void slot18() {}
    virtual void slot20() {}
    virtual void slot28() {}
    virtual void slot30() {}
    virtual void slot38() {}
    virtual void slot40() {}
    virtual void slot48() {}
    virtual void slot50() {}
    virtual void* Alloc(unsigned int size, unsigned int flags) { return 0; }
};

struct VM
{
    char vmState[0x30];
    MemoryHeap* pHeap;
};

namespace AS3
{
class Traits
{
public:
    char traitsState[0x80];
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

class Instance
{
public:
    __declspec(nothrow) explicit Instance(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char instanceState[0x20];
    AS3::Traits* pTraits;
    char instanceTail[0x10];
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Instance
{
public:
    __forceinline explicit Object(InstanceTraits::Traits& traits) : AS3::Instance(traits) {}
};

template <class T>
class SPtr
{
public:
    SPtr& operator=(T* value)
    {
        p = value;
        if (p)
        {
            unsigned int* counter = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p) + 0x20);
            unsigned int next = *counter + 1;
            *counter = next & 0x8fbfffff;
        }
        return *this;
    }

private:
    T* p;
};

class XML : public Object
{
public:
    __forceinline explicit XML(InstanceTraits::Traits& traits) : Object(traits)
    {
        ((const void**)this)[0] = DAT_142ec1950;
    }

    ASString Text;
    SPtr<XML> Parent;
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML : public Object
{
public:
    Pickable<Instances::fl::XML> MakeInstance(InstanceTraits::Traits& t, const ASString& n, Instances::fl::XML* p);
};

// src: PC_PDB_2019 0x142197680
Pickable<Instances::fl::XML> XML::MakeInstance(InstanceTraits::Traits& t, const ASString& n, Instances::fl::XML* p)
{
    void* storage = this->pVM->pHeap->Alloc(0x50, 0);
    if (storage)
    {
        Instances::fl::XML* obj = new (storage) Instances::fl::XML(t);
        obj->Text = n;
        obj->Parent = p;
        return Pickable<Instances::fl::XML>(obj);
    }
    return Pickable<Instances::fl::XML>(0);
}
}
}
}
}
}
}   // namespace f4m_142197680

// @f4 0x142197710
// Scaleform::GFx::AS3::Instances::fl::XML::MakeInstance   as3_obj_xml.cpp:4167
namespace f4m_142197720 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

void fl_XML_MakeInstance_2(void*, void*);

void* fl_XML_MakeInstance_3(Object* apArg1, void* apArg2)
{
    fl_XML_MakeInstance_2(apArg2, apArg1->m28);
    return apArg2;
}
}   // namespace f4m_142197720

// @f4 0x142197730
// Scaleform::GFx::AS3::InstanceTraits::fl::XMLList::MakeInstance   as3_obj_xmllist.cpp:1907
namespace f4m_142197740 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x48];
    Object5* m48;
    unsigned char m50;
};

struct Object4
{
    Object6* m0;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char DAT_142ec25a0[];
void AS3_Instance_ctor(Object*, void*);
Object* AS3_Traits_Alloc(void*, void*, void*);
void* AS3_SPtr_SetPtr_3(void*, void*);
void* AS3_SPtr_SetPtr_4(void*, void*);
void GFx_ASStringNode_ReleaseNode(void*);

void* fl_XMLList_MakeInstance(void* apThis, Object2* t, void* target_obj, void* target_prop, Object4* target_ns, void* apArg6)
{
    Object* result = (Object*)(AS3_Traits_Alloc(target_obj, t, target_obj));
    if (result != 0)
    {
        AS3_Instance_ctor(result, target_obj);
        result->m0 = DAT_142ec25a0;
        result->m40 = 0;
        result->m48 = 0;
        result->m50 = 0;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
    }
    else
    {
        result = 0;
    }
    t->m0 = (Object3*)result;
    AS3_SPtr_SetPtr_4(&result->m40, target_prop);
    Object3* value10 = t->m0;
    Object6* value9 = target_ns->m0;
    if (value10->m48 != 0)
    {
        void* value7 = value10->m48;
        if (--value10->m48->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(value7);
        }
    }
    value10->m48 = (Object5*)value9;
    if (value9 != 0)
    {
        ++value9->m18;
    }
    AS3_SPtr_SetPtr_3(&t->m0->m50, apArg6);
    return t;
}
}   // namespace f4m_142197740

// @f4 0x142197800
// Scaleform::GFx::AS3::Instances::fl::XMLList::MakeInstance   as3_obj_xmllist.cpp:947
namespace f4m_142197810 {
extern void fl_XMLList_MakeInstance(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t fl_XMLList_MakeInstance_2(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  fl_XMLList_MakeInstance((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5));
  return argument2;
}
}   // namespace f4m_142197810

// @f4 0x142197a90
// Scaleform::GFx::AS3::Instances::fl::XMLList::MakeInstance   as3_obj_xmllist.cpp:891
namespace f4m_142197aa0 {
extern void fl_XMLList_MakeInstance_3(uint64_t, uint64_t);
extern void fl_XMLList_MakeInstance(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void GFx_ASStringNode_ReleaseNode(uint64_t);

uint64_t fl_XMLList_MakeInstance_4(int64_t argument1,uint64_t argument2)
{
  int *value1;
  uint64_t value2;
  int64_t value3;
  int64_t value4;
  int64_t home8;

  value2 = *(uint64_t *)(argument1 + 0x28);
  value3 = *(int64_t *)(argument1 + 0x50);
  if (((value3 == 0) || (*(int64_t *)(argument1 + 0x40) == 0)) ||
     (value4 = *(int64_t *)(argument1 + 0x48), value4 == 0)) {
    fl_XMLList_MakeInstance_3((uint64_t)(argument2), (uint64_t)(value2));
  }
  else {
    *(int *)(value4 + 0x18) = *(int *)(value4 + 0x18) + 1;
    home8 = value4;
    fl_XMLList_MakeInstance((uint64_t)(value2), (uint64_t)(argument2), (uint64_t)(value2), (uint64_t)(*(uint64_t *)(argument1 + 0x40)), (uint64_t)(&home8), (uint64_t)(value3));
    value1 = (int *)(value4 + 0x18);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      GFx_ASStringNode_ReleaseNode((uint64_t)(value4));
      return argument2;
    }
  }
  return argument2;
}
}   // namespace f4m_142197aa0

// @f4 0x142197b20
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::MakeInstanceAttr   as3_obj_xml.cpp:3189
namespace f4m_142197b30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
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
    virtual void* vf10(int, int, void*);
};

struct Object4
{
    void* m0; // +0x0
};

void* fl_XMLAttr_ctor(void*, void*, void*, void*, void*, void*);

void* fl_XML_MakeInstanceAttr(Object* apArg1, Object4* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7)
{
    void* result = apArg1->m80->m30->vf10(0 + 0x60, 0, apArg4);
    if (result != 0)
    {
        void* result2 = fl_XMLAttr_ctor(result, apArg3, apArg4, apArg5, apArg6, apArg7);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142197b30

// @f4 0x142197bb0
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::MakeInstanceComment   as3_obj_xml.cpp:3201
namespace f4m_142197bc0 {
// src: reasoned names for the XML and XMLComment dispatch tables
extern const uintptr_t DAT_142ec1950;
extern const uintptr_t DAT_142ec23d0;

namespace Scaleform
{
// src: PC_PDB_2019, Scaleform heap allocation interface
struct AllocInfo;
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapSlot1();
    virtual void HeapSlot2();
    virtual void HeapSlot3();
    virtual void HeapSlot4();
    virtual void HeapSlot5();
    virtual void HeapSlot6();
    virtual void HeapSlot7();
    virtual void HeapSlot8();
    virtual void HeapSlot9();
    virtual void* Alloc(size_t size, const AllocInfo* info = nullptr);
};

// src: PC_PDB_2019, ownership transfer result
template <class T>
class Pickable
{
public:
    Pickable() {}
    explicit Pickable(T* object) : pV(object) {}

private:
    T* pV;
};

// src: reasoned name for constructing an ownership transfer result
template <class T>
Pickable<T> MakePickable(T* object)
{
    return Pickable<T>(object);
}

namespace GFx
{
// src: PC_PDB_2019, string node and handle; node layout inferred from its reference count
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    void Initialize(const ASString& text)
    {
        pNode = text.pNode;
        pNode->AddRef();
    }
};

namespace AS3
{
// src: reasoned partial VM layout for retrieving the allocation heap
class VM
{
    uintptr_t vmHeader0;
    uintptr_t vmHeader1;
    uintptr_t vmHeader2;
    uintptr_t vmHeader3;
    uintptr_t vmHeader4;
    uintptr_t vmHeader5;
    MemoryHeap* pHeap;

public:
    MemoryHeap* GetMemoryHeap() const { return pHeap; }
};

// src: reasoned partial layout for the VM link in the traits base
class Traits
{
    uintptr_t traitsHeader0;
    uintptr_t traitsHeader1;
    uintptr_t traitsHeader2;
    uintptr_t traitsHeader3;
    uintptr_t traitsHeader4;
    uintptr_t traitsHeader5;
    uintptr_t traitsHeader6;
    uintptr_t traitsHeader7;
    uintptr_t traitsHeader8;
    uintptr_t traitsHeader9;
    uintptr_t traitsHeader10;
    uintptr_t traitsHeader11;
    uintptr_t traitsHeader12;
    uintptr_t traitsHeader13;
    uintptr_t traitsHeader14;
    uintptr_t traitsHeader15;
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};

namespace InstanceTraits
{
// src: PC_PDB_2019, instance traits inherit the AS3 traits base
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 for the constructor; reference count and dispatch inferred from initialization
class Instance
{
public:
    explicit Instance(InstanceTraits::Traits& traits) throw();

    void AddRef()
    {
        const uint32_t referenceMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & referenceMask;
    }

protected:
    const uintptr_t* pVtable;

private:
    uintptr_t instanceHeader1;
    uintptr_t instanceHeader2;
    uintptr_t instanceHeader3;
    uint32_t RefCount;
    uint32_t instanceHeaderFlags;
    uintptr_t instanceHeader5;
    uintptr_t instanceHeader6;
    uintptr_t instanceHeader7;
};

// src: PC_PDB_2019 for the smart pointer; retention inferred from XML parent initialization
template <class T>
class SPtr
{
public:
    void Initialize(T* object)
    {
        pObject = object;
        if (object)
            object->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: PC_PDB_2019, XML object inheritance and member layout
class Object : public Instance
{};

class XML : public Object
{
public:
    void InitializeText(const ASString& text)
    {
        pVtable = &DAT_142ec1950;
        Text.Initialize(text);
    }

    void InitializeParent(XML* parent)
    {
        Parent.Initialize(parent);
    }

private:
    ASString Text;
    SPtr<XML> Parent;
};

class XMLComment : public XML
{
public:
    void SetCommentDispatch() { pVtable = &DAT_142ec23d0; }
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML : public Traits
{
public:
    Pickable<Instances::fl::XMLComment> MakeInstanceComment(Traits& t, const ASString& n,
                                                            Instances::fl::XML* p);
};
}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142197bc0
Pickable<Instances::fl::XMLComment> InstanceTraits::fl::XML::MakeInstanceComment(
    Traits& t, const ASString& n, Instances::fl::XML* p)
{
    typedef Instances::fl::XMLComment Comment;
    Pickable<Comment> result;
    Comment* comment = static_cast<Comment*>(GetVM().GetMemoryHeap()->Alloc(sizeof(Comment)));
    if (comment)
    {
        new (static_cast<Instance*>(comment)) Instance(t);
        comment->InitializeText(n);
        comment->InitializeParent(p);
        result = MakePickable(comment);
        comment->SetCommentDispatch();
    }
    else
    {
        result = Pickable<Comment>(nullptr);
    }
    return result;
}
}   // namespace f4m_142197bc0

// @f4 0x142197c60
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::MakeInstanceElement   as3_obj_xml.cpp:3168
namespace f4m_142197c70 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
template <class T>
class Pickable
{
public:
    Pickable(T* p) : pV(p) {}
    T* pV;
};

struct AllocInfo;

class MemoryHeap
{
public:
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
    virtual void* vf10(unsigned __int64 size, const AllocInfo* info);
};

namespace GFx {
class ASString;

namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
class XMLElement;
class XML;
}
}

struct Object2
{
    uint8_t pad0[0x30];
    MemoryHeap* m30;
};

namespace InstanceTraits {
class Traits;

namespace fl {
class XML
{
public:
    Pickable<Instances::fl::XMLElement> MakeInstanceElement(Traits& t, Instances::fl::Namespace& ns, ASString& n, Instances::fl::XML* p);
    uint8_t pad0[0x80];
    Object2* m80;
};
}
}
}
}
}

Scaleform::GFx::AS3::Instances::fl::XMLElement* fl_XMLElement_ctor(void*, Scaleform::GFx::AS3::InstanceTraits::Traits*, Scaleform::GFx::AS3::Instances::fl::Namespace*, Scaleform::GFx::ASString*, Scaleform::GFx::AS3::Instances::fl::XML*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {
// src: PC_PDB_2019 0x142197c70
Pickable<Instances::fl::XMLElement> XML::MakeInstanceElement(Traits& t, Instances::fl::Namespace& ns, ASString& n, Instances::fl::XML* p)
{
    void* mem = m80->m30->vf10(0xa0, 0);
    if (mem != 0)
    {
        return Pickable<Instances::fl::XMLElement>(fl_XMLElement_ctor(mem, &t, &ns, &n, p));
    }
    return Pickable<Instances::fl::XMLElement>(0);
}
}
}
}
}
}
}   // namespace f4m_142197c70

// @f4 0x142197cf0
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::MakeInstanceProcInstr   as3_obj_xml.cpp:3195
namespace f4m_142197d00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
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
    virtual void* vf10(int, int, void*);
};

struct Object4
{
    void* m0; // +0x0
};

void* fl_XMLProcInstr_ctor(void*, void*, void*, void*, void*);

void* fl_XML_MakeInstanceProcInstr(Object* apArg1, Object4* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    void* result = apArg1->m80->m30->vf10(0 + 0x58, 0, apArg4);
    if (result != 0)
    {
        void* result2 = fl_XMLProcInstr_ctor(result, apArg3, apArg4, apArg5, apArg6);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142197d00

// @f4 0x142197d80
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::MakeInstanceText   as3_obj_xml.cpp:3174
namespace f4m_142197d90 {

// src: reasoned names for the XML and XMLText dispatch tables
extern const uintptr_t DAT_142ec1950;
extern const uintptr_t DAT_142ec2050;

namespace Scaleform
{
// src: PC_PDB_2019, Scaleform heap allocation interface
struct AllocInfo;
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapSlot1();
    virtual void HeapSlot2();
    virtual void HeapSlot3();
    virtual void HeapSlot4();
    virtual void HeapSlot5();
    virtual void HeapSlot6();
    virtual void HeapSlot7();
    virtual void HeapSlot8();
    virtual void HeapSlot9();
    virtual void* Alloc(size_t size, const AllocInfo* info = nullptr);
};

// src: PC_PDB_2019, ownership transfer result
template <class T>
class Pickable
{
public:
    Pickable() {}
    explicit Pickable(T* object) : pV(object) {}

private:
    T* pV;
};

// src: reasoned name for constructing an ownership transfer result
template <class T>
Pickable<T> MakePickable(T* object)
{
    return Pickable<T>(object);
}

namespace GFx
{
// src: PC_PDB_2019, string node and handle; node layout inferred from its reference count
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    void Initialize(const ASString& text)
    {
        pNode = text.pNode;
        pNode->AddRef();
    }
};

namespace AS3
{
// src: reasoned partial VM layout for retrieving the allocation heap
class VM
{
    uintptr_t vmHeader0;
    uintptr_t vmHeader1;
    uintptr_t vmHeader2;
    uintptr_t vmHeader3;
    uintptr_t vmHeader4;
    uintptr_t vmHeader5;
    MemoryHeap* pHeap;

public:
    MemoryHeap* GetMemoryHeap() const { return pHeap; }
};

// src: reasoned partial layout for the VM link in the traits base
class Traits
{
    uintptr_t traitsHeader0;
    uintptr_t traitsHeader1;
    uintptr_t traitsHeader2;
    uintptr_t traitsHeader3;
    uintptr_t traitsHeader4;
    uintptr_t traitsHeader5;
    uintptr_t traitsHeader6;
    uintptr_t traitsHeader7;
    uintptr_t traitsHeader8;
    uintptr_t traitsHeader9;
    uintptr_t traitsHeader10;
    uintptr_t traitsHeader11;
    uintptr_t traitsHeader12;
    uintptr_t traitsHeader13;
    uintptr_t traitsHeader14;
    uintptr_t traitsHeader15;
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};

namespace InstanceTraits
{
// src: PC_PDB_2019, instance traits inherit the AS3 traits base
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 for the constructor; reference count and dispatch inferred from initialization
class Instance
{
public:
    explicit Instance(InstanceTraits::Traits& traits) throw();

    void AddRef()
    {
        const uint32_t referenceMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & referenceMask;
    }

protected:
    const uintptr_t* pVtable;

private:
    uintptr_t instanceHeader1;
    uintptr_t instanceHeader2;
    uintptr_t instanceHeader3;
    uint32_t RefCount;
    uint32_t instanceHeaderFlags;
    uintptr_t instanceHeader5;
    uintptr_t instanceHeader6;
    uintptr_t instanceHeader7;
};

// src: PC_PDB_2019 for the smart pointer; retention inferred from XML parent initialization
template <class T>
class SPtr
{
public:
    void Initialize(T* object)
    {
        pObject = object;
        if (object)
            object->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: PC_PDB_2019, XML object inheritance and member layout
class Object : public Instance
{};

class XML : public Object
{
public:
    void InitializeText(const ASString& text)
    {
        pVtable = &DAT_142ec1950;
        Text.Initialize(text);
    }

    void InitializeParent(XML* parent)
    {
        Parent.Initialize(parent);
    }

private:
    ASString Text;
    SPtr<XML> Parent;
};

class XMLText : public XML
{
public:
    void SetCommentDispatch() { pVtable = &DAT_142ec2050; }
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML : public Traits
{
public:
    Pickable<Instances::fl::XMLText> MakeInstanceText(Traits& t, const ASString& n,
                                                            Instances::fl::XML* p);
};
}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142197d90
Pickable<Instances::fl::XMLText> InstanceTraits::fl::XML::MakeInstanceText(
    Traits& t, const ASString& n, Instances::fl::XML* p)
{
    typedef Instances::fl::XMLText Comment;
    Pickable<Comment> result;
    Comment* comment = static_cast<Comment*>(GetVM().GetMemoryHeap()->Alloc(sizeof(Comment)));
    if (comment)
    {
        new (static_cast<Instance*>(comment)) Instance(t);
        comment->InitializeText(n);
        comment->InitializeParent(p);
        result = MakePickable(comment);
        comment->SetCommentDispatch();
    }
    else
    {
        result = Pickable<Comment>(nullptr);
    }
    return result;
}
}   // namespace f4m_142197d90

// @f4 0x142197e30
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::MakeInstanceText   as3_obj_xml.cpp:3180
namespace f4m_142197e40 {
// MakeInstanceText of the XML instance traits: builds the string node for the
// text, allocates the instance from the VM heap and wires text and parent into it.
// src: PC_PDB_2019 0x142197e40

extern "C"
{
void  GFx_ASStringNode_ReleaseNode(void* node);                                                    // ReleaseNode
void  AS3_Instance_ctor(void* object, void* traits);                                    // Instance::Instance
extern const unsigned char DAT_142ec1950[];
extern const unsigned char DAT_142ec2050[];
}

struct StringDataPtr
{
    const char*        pStr;    // +0x00
    unsigned __int64   Size;    // +0x08
};

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    char pad00[0x18];
    int  RefCount;              // +0x18
};

struct ASStringManager
{
    char pad00[0x208];
    ASStringManager* pStringManager;    // +0x208

    ASStringNode* CreateStringNode(const char* pStr, unsigned __int64 size);
};
}
}

struct MemoryHeap;

struct MemoryHeapVtbl
{
    char pad00[0x50];
    void* (__fastcall* Alloc)(MemoryHeap* heap, unsigned __int64 size, unsigned __int64 align);  // +0x50
};

struct MemoryHeap
{
    MemoryHeapVtbl* vtable;     // +0x00
};

struct VM
{
    char pad00[0x10];
    Scaleform::GFx::ASStringManager* StringManagerRef;  // +0x10
    char pad18[0x18];
    MemoryHeap*      MHeap;             // +0x30
};

struct AS3Traits
{
    char pad00[0x80];
    VM*  pVM;                   // +0x80
};

struct ASString
{
    Scaleform::GFx::ASStringNode* pNode;    // +0x00
};

struct XMLInstance
{
    char pad00[0x20];
    unsigned int RefCount;      // +0x20
    char pad24[0x1C];
    Scaleform::GFx::ASStringNode* TextNode; // +0x40
    XMLInstance*  Parent;       // +0x48
};

struct XMLText
{
    void*        pVtbl;         // +0x00
    char pad08[0x18];
    unsigned int RefCount;      // +0x20
    char pad24[0x1C];
    Scaleform::GFx::ASStringNode* TextNode; // +0x40
    XMLInstance*  Parent;       // +0x48
};

template <class T>
class Pickable
{
public:
    T* pV;                      // +0x00

    Pickable(T* pv = 0) : pV(pv) {}
    Pickable(const Pickable& other) : pV(other.pV) {}
};

struct XML
{
    Pickable<XMLText> MakeInstanceText(AS3Traits* t, const StringDataPtr* txt, XMLInstance* p);
};

Pickable<XMLText> XML::MakeInstanceText(AS3Traits* t, const StringDataPtr* txt, XMLInstance* p)
{
    VM* pVM = t->pVM;
    Scaleform::GFx::ASStringManager* stringManager = pVM->StringManagerRef;
    Scaleform::GFx::ASStringManager* pool = stringManager->pStringManager;
    Scaleform::GFx::ASStringNode* node = pool->CreateStringNode(txt->pStr, txt->Size);
    ASString text;
    text.pNode = node;
    text.pNode->RefCount++;

    MemoryHeap* heap = pVM->MHeap;
    XMLText* obj = (XMLText*)heap->vtable->Alloc(heap, sizeof(XMLText), 0);
    if (obj)
    {
        AS3_Instance_ctor(obj, t);
        obj->pVtbl = (void*)DAT_142ec1950;
        obj->TextNode = text.pNode;
        text.pNode->RefCount++;
        obj->Parent = p;
        if (p)
            p->RefCount = (p->RefCount + 1) & 0x8FBFFFFF;
        obj->pVtbl = (void*)DAT_142ec2050;
    }
    else
        obj = nullptr;

    Pickable<XMLText> result(obj);
    if (--text.pNode->RefCount == 0)
        GFx_ASStringNode_ReleaseNode(text.pNode);
    return result;
}
}   // namespace f4m_142197e40

// @f4 0x142198190
// Scaleform::GFx::AS3::Instances::fl::XMLElement::MakeNsPrefix   as3_obj_xml.cpp:1105
namespace f4m_1421981a0 {
struct Value_1421981a0 {
    uint32_t type;                       
    uint32_t unk04;                      
    uint64_t unk08;                      
};

struct StringData_1421981a0 {
    const char* text;                    
    uint8_t unk08[0x18];                 
    uint32_t length;                     
};

struct StringCheck_1421981a0 {
    uint8_t unk00[0x20];                 
    uint32_t count;                      
};

struct Namespace_1421981a0 {
    uint8_t unk00[0x38];                 
    void* unk38;                         
    uint64_t unk40;                      
    Value_1421981a0 value;               
    StringData_1421981a0* name;          
};

struct XmlContext_1421981a0;

struct XmlObject_1421981a0 {
    uint8_t unk00[0x80];                 
    XmlContext_1421981a0* unk80;         
};

struct XmlContext_1421981a0 {
    uint8_t unk00[0x280];                
    Namespace_1421981a0* defaultNs;      
};

struct Element_1421981a0 {
    uint8_t unk00[0x28];                 
    XmlObject_1421981a0* unk28;          
};

struct StringBuffer_1421981a0 {
    uint8_t unk00;                       
};

bool GFx_AS3_StrictEqual(const Value_1421981a0& lhs, const Value_1421981a0& rhs);
void Scaleform_StringBuffer_AppendString(StringBuffer_1421981a0* buf, const char* text, uint32_t length);
void Scaleform_StringBuffer_AppendChar(StringBuffer_1421981a0* buf, unsigned long ch);

// src: PC_PDB_2019 0x1421981a0
void fl_XMLElement_MakeNsPrefix(Element_1421981a0* element, StringBuffer_1421981a0* buf, Namespace_1421981a0* ns, bool checkDefaultNs)
{
    if (checkDefaultNs)
    {
        Namespace_1421981a0* defaultNs = element->unk28->unk80->defaultNs;
        if (defaultNs != 0 && defaultNs->unk38 == ns->unk38 && GFx_AS3_StrictEqual(defaultNs->value, ns->value))
            return;
    }

    if ((ns->value.type & 0x1f) == 0xa)
    {
        StringData_1421981a0* data = ns->name;
        StringCheck_1421981a0* check = reinterpret_cast<StringCheck_1421981a0*>(ns->name);
        if (check->count != 0)
        {
            Scaleform_StringBuffer_AppendString(buf, data->text, data->length);
            Scaleform_StringBuffer_AppendChar(buf, 0x3a);
        }
    }
}
}   // namespace f4m_1421981a0

// @f4 0x142198220
// Scaleform::GFx::AS3::Instances::fl::XMLElement::MakeNsSuffix   as3_obj_xml.cpp:1126
namespace f4m_142198230 {
struct Payload_142198230 {
    void* data;                        
    void* unk08;                       
    void* unk10;                       
    void* unk18;                       
    uint32_t count;                    
};

struct Candidate_142198230 {
    void* unk00;                       
    void* unk08;                       
    void* unk10;                       
    void* unk18;                       
    void* unk20;                       
    void* unk28;                       
    void* unk30;                       
    void* unk38;                       
    void* unk40;                       
    uint32_t unk48;                    
};

struct Table_142198230 {
    void* unk00;                       
    void* unk08;                       
    void* unk10;                       
    void* unk18;                       
    void* unk20;                       
    void* unk28;                       
    void* unk30;                       
    void* unk38;                       
    void* unk40;                       
    void* unk48;                       
    void* unk50;                       
    void* unk58;                       
    void* unk60;                       
    void* unk68;                       
    void* unk70;                       
    void* unk78;                       
    void* unk80;                       
    void* unk88;                       
    void* unk90;                       
    void* unk98;                       
    void* unka0;                       
    void* unka8;                       
    void* unkb0;                       
    void* unkb8;                       
    void* unkc0;                       
    void* unkc8;                       
    void* unkd0;                       
    void* unkd8;                       
    void* unke0;                       
    void* unke8;                       
    void* unkf0;                       
    void* unkf8;                       
    void* unk100;                      
    void* unk108;                      
    void* unk110;                      
    void* unk118;                      
    void* unk120;                      
    void* unk128;                      
    void* unk130;                      
    void* unk138;                      
    void* unk140;                      
    void* unk148;                      
    void* unk150;                      
    void* unk158;                      
    void* unk160;                      
    void* unk168;                      
    void* unk170;                      
    void* unk178;                      
    void* unk180;                      
    void* unk188;                      
    void* unk190;                      
    void* unk198;                      
    void* unk1a0;                      
    void* unk1a8;                      
    void* unk1b0;                      
    void* unk1b8;                      
    void* unk1c0;                      
    void* unk1c8;                      
    void* unk1d0;                      
    void* unk1d8;                      
    void* unk1e0;                      
    void* unk1e8;                      
    void* unk1f0;                      
    void* unk1f8;                      
    void* unk200;                      
    void* unk208;                      
    void* unk210;                      
    void* unk218;                      
    void* unk220;                      
    void* unk228;                      
    void* unk230;                      
    void* unk238;                      
    void* unk240;                      
    void* unk248;                      
    void* unk250;                      
    void* unk258;                      
    void* unk260;                      
    void* unk268;                      
    void* unk270;                      
    void* unk278;                      
    Candidate_142198230* unk280;       
};

struct Link_142198230 {
    void* unk00;                       
    void* unk08;                       
    void* unk10;                       
    void* unk18;                       
    void* unk20;                       
    void* unk28;                       
    void* unk30;                       
    void* unk38;                       
    void* unk40;                       
    void* unk48;                       
    void* unk50;                       
    void* unk58;                       
    void* unk60;                       
    void* unk68;                       
    void* unk70;                       
    void* unk78;                       
    Table_142198230* unk80;            
};

struct Object_142198230 {
    void* unk00;                       
    void* unk08;                       
    void* unk10;                       
    void* unk18;                       
    void* unk20;                       
    Link_142198230* unk28;             
};

struct Item_142198230 {
    void* unk00;                       
    void* unk08;                       
    void* unk10;                       
    void* unk18;                       
    void* unk20;                       
    void* unk28;                       
    void* unk30;                       
    void* unk38;                       
    void* unk40;                       
    uint32_t unk48;                    
    uint32_t unk4c;                    
    void* unk50;                       
    Payload_142198230* unk58;          
};

bool GFx_AS3_StrictEqual(uint32_t* first, uint32_t* second);
void Scaleform_StringBuffer_AppendChar(void* target, int code);
void Scaleform_StringBuffer_AppendString(void* target, void* data, uint32_t count);

void fl_XMLElement_MakeNsSuffix(Object_142198230* object, void* target, Item_142198230* item, bool useCandidate)
{
    if (useCandidate)
    {
        Candidate_142198230* candidate = object->unk28->unk80->unk280;
        if (candidate != 0 && candidate->unk38 == item->unk38)
        {
            if (GFx_AS3_StrictEqual(&candidate->unk48, &item->unk48))
                return;
        }
    }

    if ((item->unk48 & 0x1f) == 0xa)
    {
        Payload_142198230* payload = item->unk58;
        if (payload->count != 0)
        {
            Scaleform_StringBuffer_AppendChar(target, 0x3a);
            Scaleform_StringBuffer_AppendString(target, payload->data, payload->count);
        }
    }
}
}   // namespace f4m_142198230

// @f4 0x142198370
// Scaleform::GFx::AS3::ClassTraits::ClassClass::MakeObject   as3_obj_classclass.cpp:68
namespace f4m_142198380 {
// Empty stub: returns immediately without touching any state.
void ClassTraits_ClassClass_MakeObject() {
}
}   // namespace f4m_142198380

// @f4 0x1421984e0
// Scaleform::GFx::AS3::InstanceTraits::Function::MakeObject   as3_obj_function.cpp:816
namespace f4m_1421984f0 {
// src: PC_PDB_2019 0x1421984f0

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

class Traits {
public:
    virtual ~Traits();
    void* Alloc() const;
};

namespace InstanceTraits {
    class Traits;
    class Function;
}

namespace Instances {
    class FunctionBase {
        friend class InstanceTraits::Function;
    protected:
        FunctionBase(InstanceTraits::Traits& t) throw();
    };
}

namespace InstanceTraits {
    class Traits : public Scaleform::GFx::AS3::Traits {
    };

    class CTraits : public Traits {
    };

    class Function : public CTraits {
    public:
        virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
    };
}

class Value {
public:
    struct VU {
        void* VObj;
        void* VRef;
        VU() {}
        VU(void* p) : VObj(p) {}
    };

    unsigned int Flags;
    void* Bonus;
    VU value;

private:
    void ReleaseWeakRef();

    bool IsWeakRef() const throw() {
        return (Flags >> 9) & 1;
    }

    void Release() throw() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    void SetFunctionUnsafe(void* f) throw() {
        Flags = (Flags & ~0x1F) | 0x0E;
        value = VU(f);
    }

public:
    void Pick(void* f) throw() {
        Release();
        SetFunctionUnsafe(f);
    }
};

void InstanceTraits::Function::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    Instances::FunctionBase* obj = (Instances::FunctionBase*)t.Alloc();
    if (obj)
        obj = new (obj) Instances::FunctionBase(*this);
    else
        obj = 0;
    result.Pick(obj);
}

} // AS3
} // GFx
} // Scaleform
}   // namespace f4m_1421984f0

// @f4 0x142198760
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::MakeObject   as3_obj_xml.cpp:4721
namespace f4m_142198770 {
extern "C" void* AS3_Traits_Alloc(void*);
extern "C" void AS3_Instance_ctor(void*, void*);
extern "C" void AS3_Value_Pick(void*, void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class Object;

namespace InstanceTraits {
class Traits;
}

class Traits
{
public:
    void* Alloc() const;
};

class Instance_198770
{
public:
    Instance_198770(InstanceTraits::Traits& t);
};

class Global
{
public:
    uint8_t pad00[0x10];
    void* Support;
};

namespace InstanceTraits {
class Traits : public Scaleform::GFx::AS3::Traits
{
public:
    uint8_t pad00[0x80];
    Global* GlobalObject;
};
}

namespace Instances {
namespace fl {
class XML_198770
{
public:
    void* VTable;
    uint8_t pad08[0x38];
    void* TextNode;
    void* Parent;
};
}
}

extern const char DAT_142ec1950[];

class Value
{
public:
    void Pick(Object* obj);
};

namespace InstanceTraits {
namespace fl {
class XML_198770
{
public:
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};
}
}

// src: PC_PDB_2019 0x142198770
void InstanceTraits::fl::XML_198770::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    Instances::fl::XML_198770* obj = (Instances::fl::XML_198770*)AS3_Traits_Alloc(&t);
    Instances::fl::XML_198770* made;
    if (obj)
    {
        AS3_Instance_ctor(obj, &t);
        obj->VTable = (void*)DAT_142ec1950;
        void* support = t.GlobalObject->Support;
        obj->TextNode = (uint8_t*)*(void**)((uint8_t*)support + 0x208) + 0x40;
        ++*(uint32_t*)((uint8_t*)obj->TextNode + 0x18);
        obj->Parent = 0;
        made = obj;
    }
    else
    {
        made = 0;
    }
    AS3_Value_Pick(&result, made);
}

}
}
}
}   // namespace f4m_142198770

// @f4 0x1421988e0
// Scaleform::GFx::AS3::Classes::fl::Date::MakePrototype   as3_obj_date.cpp:1713
namespace f4m_1421988f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;
}
}
}
uint8_t * fl_Date_MakePrototype(uint8_t *self,uint8_t *a1);
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits {
public:
    void * Alloc() const;
};
}
}
}

extern uint8_t* AS3_fl_DateCI;
extern uint8_t* DAT_142ec11e0;
uint8_t AS3_Instance_ctor(uint8_t *, uint8_t *);
uint64_t InstanceTraits_Prototype_ctor(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

void AS3_RefCountBaseGC_ReleaseInternal(uint8_t *);

inline uint8_t * acc_0x80_0(uint8_t *r) { return *(uint8_t * *)(r + 0x80); }

inline uint8_t * acc_200_1(uint8_t *r) { return *(uint8_t * *)(r + 200); }

uint8_t * fl_Date_MakePrototype(uint8_t *self,uint8_t *a1)
{
    int64_t *v1;
    uint8_t *this_00;
    uint8_t *this_01;
    uint8_t *this_02;

    v1 = *(int64_t **)(*(int64_t *)(*(int64_t *)(self + 0x28) + 0x80) + 0x30);
    this_00 = (uint8_t *)(*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(*v1 + 0x50))(v1,0xf0,0);
    if (this_00 != (uint8_t *)0x0) {
        this_01 = (uint8_t *) InstanceTraits_Prototype_ctor(this_00,acc_0x80_0((uint8_t *)(*(int64_t *)(self + 0x28))), (uint8_t *)&AS3_fl_DateCI,(uint8_t *)self);
    }
    else {
        this_01 = (uint8_t *)0x0;
    }
    this_02 = ((uint8_t *)(((Scaleform::GFx::AS3::Traits *)(acc_200_1((uint8_t *)(*(int64_t *)(self + 0x28)))))->Alloc()));
    if (this_02 != (uint8_t *)0x0) {
        AS3_Instance_ctor(this_02,(uint8_t *)this_01);
        *(uint32_t *)(this_02 + 0x40) = 0;
        *(uint8_t ***)this_02 = &DAT_142ec11e0;
        this_02[0x44] = (uint8_t)0x0;
        *(uint64_t *)(this_02 + 0x48) = 0;
    }
    else {
        this_02 = (uint8_t *)0x0;
    }
    *(uint8_t **)a1 = this_02;
    if (((this_01 != (uint8_t *)0x0) && (((uint64_t)this_01 & 1) == 0)) && ((*(uint32_t *)(this_01 + 0x20) & 0x3fffff) != 0)) {
        *(uint32_t *)(this_01 + 0x20) = *(uint32_t *)(this_01 + 0x20) - 1;
        AS3_RefCountBaseGC_ReleaseInternal(this_01);
    }
    return a1;
}
}   // namespace f4m_1421988f0

// @f4 0x142198a20
// Scaleform::GFx::AS3::Classes::Function::MakePrototype   as3_obj_function.cpp:79
namespace f4m_142198a30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
};

void* AS3_Traits_Alloc(void*, void*);
void* Instances_FunctionBase_ctor(void*, void*);

void* Classes_Function_MakePrototype(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m28->mc8;
    void* result = AS3_Traits_Alloc(apArg1->m28->mc8, apArg2);
    if (result != 0)
    {
        void* result2 = Instances_FunctionBase_ctor(result, value);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142198a30

// @f4 0x142198a80
// Scaleform::GFx::AS3::Classes::fl::RegExp::MakePrototype   as3_obj_regexp.cpp:446
namespace f4m_142198a90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    void* fl_RegExp_MakePrototype(Object4* apArg2);
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned int m48; // +0x48
    int m4c; // +0x4c
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3];
    int m5c; // +0x5c
    int m60; // +0x60
    unsigned char m64; // +0x64
};

struct Object4
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0860[];
void AS3_Instance_ctor(Object3*, void*);
Object3* AS3_Traits_Alloc(void*, void*);
void Scaleform_String_ctor(void*);

void* Object::fl_RegExp_MakePrototype(Object4* apArg2)
{
    Object3* __restrict result;
    void* value = this->m28->mc8;
    result = AS3_Traits_Alloc(this->m28->mc8, apArg2);
    if (result != 0)
    {
        AS3_Instance_ctor(result, value);
        result->m40 = 0;
        result->m48 = 0xffffffff;
        result->m0 = DAT_142ec0860;
        result->m4c = 0;
        Scaleform_String_ctor(&result->m50);
        result->m58 = 0;
        result->m5c = 0;
        result->m60 = 0x800;
        result->m64 = 0;
        apArg2->m0 = result;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142198a90

// @f4 0x142198b20
// Scaleform::GFx::AS3::Classes::Function::MakeThunkFunction   as3_obj_function.cpp:52
namespace f4m_142198b30 {
struct Owner_142198b30 {
    char unk00[0x28];
    void* unk28;
};

struct Source_142198b30 {
    char unk00[0xd8];
    void* unkD8;
};

struct Result_142198b30 {
    void* vtable;
    char unk08[0x40];
    void* unk48;
};

extern char DAT_142ebef70;

void* AS3_Traits_Alloc(void* source);
void Instances_FunctionBase_ctor(Result_142198b30* result, void* source);

Result_142198b30** Classes_Function_MakeThunkFunction(Owner_142198b30* owner, Result_142198b30** out, void* arg)
{
    Source_142198b30* source = *(Source_142198b30**)((char*)owner->unk28 + 0xd8);
    Result_142198b30* result = (Result_142198b30*)AS3_Traits_Alloc(source);
    if (result)
    {
        Instances_FunctionBase_ctor(result, source);
        result->unk48 = arg;
        result->vtable = &DAT_142ebef70;
        *out = result;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace f4m_142198b30

// @f4 0x142198d10
// Scaleform::GFx::AS3::Instances::fl::XML::MakeXMLListInstance   as3_obj_xml.cpp:4225
namespace f4m_142198d20 {
struct Inner_142198d20 {
    virtual void unk00();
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
    virtual void* unk60();
};

struct Middle_142198d20 {
    uint8_t unk00[0x38];
    Inner_142198d20* inner;
};

struct Outer_142198d20 {
    uint8_t unk00[0x80];
    Middle_142198d20* middle;
};

struct Root_142198d20 {
    uint8_t unk00[0x28];
    Outer_142198d20* outer;
};

void fl_XMLList_MakeInstance(void* target, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6);

void* fl_XML_MakeXMLListInstance(Root_142198d20* root, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6)
{
    Inner_142198d20* inner = root->outer->middle->inner;
    void* result = inner->unk60();
    void* target = *(void**)((uint8_t*)result + 0xc8);
    fl_XMLList_MakeInstance(target, arg2, target, arg3, arg4, arg5);
    return arg2;
}
}   // namespace f4m_142198d20

// @f4 0x142198f70
// Scaleform::GFx::AS3::Instances::fl::XML::MakeXMLListInstance   as3_obj_xml.cpp:4173
namespace f4m_142198f80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
template <class T>
class Pickable
{
public:
    Pickable(T* p) : pV(p) {}
    T* pV;
};

namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {
class XMLList;
}
}

namespace Instances {
namespace fl {
class XMLList;
}
}

struct Object4_142198f80
{
    uint8_t pad0[0xc8];
    InstanceTraits::fl::XMLList* mc8;
};

struct Object3_142198f80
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
    virtual Object4_142198f80* vf12();
};

struct Object2_142198f80
{
    uint8_t pad0[0x38];
    Object3_142198f80* m38;
};

struct Object1_142198f80
{
    uint8_t pad0[0x80];
    Object2_142198f80* m80;
};

namespace Instances {
namespace fl {
class XML
{
public:
    Pickable<XMLList> MakeXMLListInstance();
    uint8_t pad0[0x28];
    Object1_142198f80* m28;
};
}
}
}
}
}

Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> fl_XMLList_MakeInstance_3(Scaleform::GFx::AS3::InstanceTraits::fl::XMLList*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// src: PC_PDB_2019 0x142198f80
Pickable<XMLList> XML::MakeXMLListInstance()
{
    return fl_XMLList_MakeInstance_3(m28->m80->m38->vf12()->mc8);
}
}
}
}
}
}
}   // namespace f4m_142198f80

// @f4 0x1421992c0
// Scaleform::GFx::AS3::Instances::fl::Date::MonthFromYearDay   as3_obj_date.cpp:775
namespace f4m_1421992d0 {
// month-end day-of-year table, [leap][month]
extern const int fl_Date_Months[2][12];

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class Date
                    {
                    public:
                        static bool IsLeapYear(int year)
                        {
                            return (year % 4 == 0) && ((year % 100 != 0) || (year % 400 == 0));
                        }
                        static int MonthFromYearDay(int year, int dayWithinYear);
                    };

                    // src: PC_PDB_2019 0x1421992d0
                    int Date::MonthFromYearDay(int year, int dayWithinYear)
                    {
                        int leap = IsLeapYear(year) ? 1 : 0;
                        int month;
                        for (month = 0; month < 12; month++)
                        {
                            if (fl_Date_Months[leap][month] > dayWithinYear)
                                break;
                        }
                        return month;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421992d0

// @f4 0x142199590
// Scaleform::GFx::AS3::Instances::fl::XMLElement::Normalize   as3_obj_xml.cpp:2573
namespace f4m_1421995a0 {
namespace Scaleform
{
struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorLH;
template<class T, class A, class P> struct ArrayData
{
    T* Data;
    size_t Size;
    size_t Capacity;
};
template<class D> class ArrayBase
{
public:
    D Data;
    void RemoveAt(size_t index);
};
template<class T, int Stat, class P> class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, P> > {};

namespace GFx
{
namespace ASUtils { bool IsWhiteSpace(unsigned long code); }

struct ASStringNode
{
    const char* pData;
    unsigned char nodeState[24];
    unsigned int Size;
};
class ASString
{
public:
    ASStringNode* pNode;
    void Append(const ASString& other);

};

namespace AS3
{
template<class T> class SPtr
{
public:
    T* pObject;
};

namespace Instances { namespace fl {
class XML
{
public:
    // Earlier virtual slots precede the node-kind query.
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    enum Kind { TextNode = 2 };
    virtual Kind GetKind() const;
    unsigned char objectState[56];
    ASString Text;
    unsigned char xmlState[8];
};
class Namespace;
class XMLAttr;
class XMLElement : public XML
{
public:
    virtual void Normalize();
    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
    ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
};

// src: PC_PDB_2019 0x1421995a0
void XMLElement::Normalize()
{
    XML* previous = 0;
    size_t count = Children.Data.Size;
    for (size_t i = 0; i < count; ++i)
    {
        XML* child = Children.Data.Data[i].pObject;
        if (child->GetKind() == XML::TextNode)
        {
            if (previous)
            {
                if (child->Text.pNode->Size != 0)
                    previous->Text.Append(child->Text);
                Children.RemoveAt(i);
                --i;
                --count;
            }
            else
            {
                bool whitespaceOnly = true;
                if (child->Text.pNode->Size != 0)
                {
                    for (unsigned int j = 0; j < child->Text.pNode->Size; ++j)
                    {
                        if (!ASUtils::IsWhiteSpace(child->Text.pNode->pData[j]))
                        {
                            whitespaceOnly = false;
                            break;
                        }
                    }
                }
                if (whitespaceOnly)
                {
                    Children.RemoveAt(i);
                    --i;
                    --count;
                }
                else
                    previous = child;
            }
        }
        else
            previous = 0;
    }
}
} } } } }
}   // namespace f4m_1421995a0

// @f4 0x1421998a0
// Scaleform::GFx::AS3::XMLParser::Parse   as3_obj_xml.cpp:192
namespace f4m_1421998b0 {
struct XML_ParserStruct;
typedef XML_ParserStruct* XML_Parser;

enum XML_Status
{
    XML_STATUS_ERROR = 0,
    XML_STATUS_OK = 1
};

enum XML_Error
{
    XML_ERROR_NONE = 0,
    XML_ERROR_NO_MEMORY = 1,
    XML_ERROR_SYNTAX = 2,
    XML_ERROR_NO_ELEMENTS = 3,
    XML_ERROR_INVALID_TOKEN = 4,
    XML_ERROR_UNCLOSED_TOKEN = 5,
    XML_ERROR_PARTIAL_CHAR = 6,
    XML_ERROR_TAG_MISMATCH = 7,
    XML_ERROR_DUPLICATE_ATTRIBUTE = 8,
    XML_ERROR_JUNK_AFTER_DOC_ELEMENT = 9,
    XML_ERROR_UNCLOSED_CDATA_SECTION = 20,
    XML_ERROR_ABORTED = 35
};

extern "C" XML_Status XML_Parse(XML_Parser parser, const char* s, int len, int isFinal) throw();
extern "C" long XML_GetCurrentByteIndex(XML_Parser parser) throw();
// XML_GetErrorCode; the linker folded it with expat's errorProcessor
extern "C" XML_Error XML_GetErrorCode_f(XML_Parser parser) throw();

namespace Scaleform
{
    typedef size_t UPInt;

    struct StringDataPtr
    {
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        class ASStringNode
        {
        public:
            void ReleaseNode() throw();

            void Release() throw()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            const char* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
        };

        class ASString
        {
        public:
            ~ASString() throw() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) throw() : Result(result) {}

                bool Result;
            };

            class VM
            {
            public:
                enum ErrorID
                {
                    eOutOfMemoryError = 1000,
                    eXMLPrefixNotBound = 1085,
                    eXMLMarkupMustBeWellFormed = 1088,
                    eXMLMalformedElement = 1090,
                    eXMLUnterminatedCData = 1091,
                    eXMLUnterminatedElement = 1097,
                    eXMLDuplicateAttribute = 1104
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm) throw();

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowUninitializedError(const Error& e) throw();
            };

            namespace Instances
            {
                namespace fl
                {
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kNone,
                            kElement,
                            kText,
                            kComment,
                            kInstruction,
                            kAttr
                        };

                        virtual ~XML();
                        virtual void Slot08();
                        virtual void Slot10();
                        virtual void Slot18();
                        virtual void Slot20();
                        virtual void Slot28();
                        virtual void Slot30();
                        virtual void Slot38();
                        virtual void Slot40();
                        virtual void Slot48();
                        virtual void Slot50();
                        virtual void Slot58();
                        virtual void Slot60();
                        virtual void Slot68();
                        virtual void Slot70();
                        virtual void Slot78();
                        virtual void Slot80();
                        virtual void Slot88();
                        virtual void Slot90();
                        virtual void Slot98();
                        virtual void SlotA0();
                        virtual void SlotA8();
                        virtual void SlotB0();
                        virtual void SlotB8();
                        virtual void SlotC0();
                        virtual void SlotC8();
                        virtual Kind GetKind() const throw();
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    class XML
                    {
                    public:
                        VM& GetVM() const { return *pVM; }

                        char Unknown00[0x80];
                        VM* pVM;
                    };
                }
            }

            template<class T>
            class ArrayDH_POD
            {
            public:
                UPInt GetSize() const { return Size; }
                const T& Back() const { return Data[Size - 1]; }

                T* Data;
                UPInt Size;
                UPInt Policy;
                void* pHeap;
            };

            class XMLParser
            {
            public:
                enum Kind
                {
                    kNone,
                    kElement
                };

                CheckResult Parse(const StringDataPtr& str, UPInt& pos, bool isList) throw();

            private:
                void SetNodeKind(Kind k) throw();

                Kind GetCurrKind() const
                {
                    Kind kind = kNone;
                    if (KindStack.GetSize() != 0)
                        kind = KindStack.Back();
                    return kind;
                }

                char NsSep;
                Kind NodeKind;
                InstanceTraits::fl::XML& ITr;
                XML_Parser Parser;
                Instances::fl::XML* pCurrElem;
                void* RootElementsData;
                UPInt RootElementsSize;
                UPInt RootElementsPolicy;
                void* RootElementsHeap;
                ASString Text;
                ArrayDH_POD<Kind> KindStack;
            };

            // src: PC_PDB_2019 0x1421998b0
            CheckResult XMLParser::Parse(const StringDataPtr& str, UPInt& pos, bool isList) throw()
            {
                const UPInt start = pos;
                bool result = XML_Parse(Parser, str.ToCStr() + start, static_cast<int>(str.GetSize() - start), true) == XML_STATUS_OK;
                bool updatePos = true;

                if (!result)
                {
                    const XML_Error code = XML_GetErrorCode_f(Parser);
                    VM& vm = ITr.GetVM();
                    VM::ErrorID errorID = VM::eXMLMalformedElement;
                    const Kind kind = GetCurrKind();
                    bool throwError = true;

                    switch (code)
                    {
                    case XML_ERROR_NONE:
                        if (pos == start && pCurrElem && pCurrElem->GetKind() == Instances::fl::XML::kInstruction)
                        {
                            const UPInt size = str.GetSize() - start;
                            for (UPInt i = 0; i < size; ++i)
                            {
                                if (str.ToCStr()[i] == '?' && i + 1 < size && str.ToCStr()[i + 1] == '>')
                                {
                                    pos += i + 2;
                                    return true;
                                }
                            }
                        }
                        break;
                    case XML_ERROR_JUNK_AFTER_DOC_ELEMENT:
                        if (isList)
                        {
                            result = true;
                            throwError = false;
                        }
                        else if (pCurrElem && kind == kElement)
                            errorID = VM::eXMLPrefixNotBound;
                        else
                            errorID = VM::eXMLMarkupMustBeWellFormed;
                        break;
                    case XML_ERROR_NO_MEMORY:
                        errorID = VM::eOutOfMemoryError;
                        break;
                    case XML_ERROR_TAG_MISMATCH:
                        if (kind == kElement)
                            errorID = VM::eXMLPrefixNotBound;
                        break;
                    case XML_ERROR_NO_ELEMENTS:
                        if (isList)
                        {
                            updatePos = false;
                            throwError = false;
                        }
                        if (pCurrElem && kind == kElement)
                            errorID = VM::eXMLPrefixNotBound;
                        else
                            throwError = false;
                        break;
                    case XML_ERROR_DUPLICATE_ATTRIBUTE:
                        errorID = VM::eXMLDuplicateAttribute;
                        break;
                    case XML_ERROR_UNCLOSED_TOKEN:
                        errorID = VM::eXMLUnterminatedElement;
                        break;
                    case XML_ERROR_UNCLOSED_CDATA_SECTION:
                        errorID = VM::eXMLUnterminatedCData;
                        break;
                    case XML_ERROR_INVALID_TOKEN:
                        if (!pCurrElem)
                            throwError = false;
                        break;
                    case XML_ERROR_ABORTED:
                        updatePos = false;
                        throwError = false;
                        break;
                    default:
                        break;
                    }

                    if (throwError)
                        vm.ThrowUninitializedError(VM::Error(errorID, vm));
                }

                if (updatePos)
                    pos += XML_GetCurrentByteIndex(Parser);
                SetNodeKind(kNone);
                return result;
            }
        }
    }
}
}   // namespace f4m_1421998b0

// @f4 0x14219a220
// Scaleform::GFx::AS3::Value::PickUnsafe   as3_obj_function.cpp:957
namespace f4m_14219a230 {
struct VU {
    unsigned __int64 lo;
    unsigned __int64 hi;
};

struct Value {
    unsigned long Flags;
    unsigned __int64 unk08;
    VU value;
};

struct ThunkFunction;

struct Holder {
    unsigned __int64 unk00;
    unsigned __int64 field08;
    Holder() {}
};

// src: PC_PDB_2019 0x14219a230
void AS3_Value_PickUnsafe_5(Value* self, ThunkFunction* v)
{
    Holder h;
    VU src;
    src.lo = (unsigned __int64)v;
    src.hi = h.field08;
    self->Flags = (self->Flags & ~0x10u) | 0xFu;
    self->value = src;
}
}   // namespace f4m_14219a230

// @f4 0x14219a570
// Scaleform::GFx::AS3::InstanceTraits::UserDefined::PreInit   as3_obj_userdefined.cpp:429
namespace f4m_14219a580 {
struct Object;
struct Object2;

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
    virtual void vf8(void*, void*);
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* InstanceTraits_UserDefined_PreInit(Object* apArg1, void* apArg2, Object2* apArg3)
{
    apArg1->vf8(apArg2, apArg3->m10);
    return apArg2;
}
}   // namespace f4m_14219a580

// @f4 0x14219ae20
// Scaleform::GFx::AS3::Instances::FunctionBase::PushResult   as3_obj_function.cpp:316
namespace f4m_14219ae30 {
struct Record_14219ae90;
void AS3_Value_AddRefWeakRef(Record_14219ae90*);

namespace Scaleform { namespace GFx { namespace AS3 {

// src: PC_PDB_2019 Scaleform::GFx::AS3::Value
class Value
{
public:
    struct VU_14219ae30
    {
        unsigned __int64 first;
        unsigned __int64 second;
    };

    // src: PC_PDB_2019 Scaleform::GFx::AS3::Value
    Value(const Value& other) throw()
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if ((int)(other.Flags & 0x1f) > 9)
            other.AddRef();
    }

    // src: PC_PDB_2019 0x1420b5ef0
    bool IsWeakRef() const
    {
        return ((Flags >> 9) & 1) != 0;
    }

    unsigned long Flags;
    void* Bonus;
    VU_14219ae30 value;

private:
    // src: PC_PDB_2019 0x14207da40
    void AddRef() const
    {
        if (IsWeakRef())
            AS3_Value_AddRefWeakRef((Record_14219ae90*)this);
        else
            AddRefInternal();
    }

    // src: PC_PDB_2019 0x14207dae0
    void AddRefInternal() const;
};

struct ValueStack_14219ae30
{
    char pad00[0x40];
    Value* pCurrent;

    void Push(const Value& v)
    {
        ++pCurrent;
        ::new(pCurrent) Value(v);
    }
};

struct VM_14219ae30
{
    char pad00[0x80];
    ValueStack_14219ae30* stack;
};

namespace Instances {

// src: PC_PDB_2019 Scaleform::GFx::AS3::Instances::FunctionBase
class FunctionBase
{
protected:
    void PushResult(Value& value) const;

private:
    char pad00[0x28];
    VM_14219ae30* vm;
};

// src: PC_PDB_2019 0x14219ae30
void FunctionBase::PushResult(Value& value) const
{
    vm->stack->Push(value);
}

}
}}}
}   // namespace f4m_14219ae30

// @f4 0x14219af90
// Scaleform::GFx::AS3::InstanceTraits::Function::RegisterSlots   as3_obj_function.cpp:787
namespace f4m_14219afa0 {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
    Pickable(T* p) : pV(p) {
        if (pV) {
            pV->AddRef();
        }
    }
};

namespace GFx {

struct ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;

    void ReleaseNode() throw();
    void Release() throw() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;
    ASString(ASStringNode* node) throw() : pNode(node) {
        ++pNode->RefCount;
    }
    ~ASString() throw() {
        pNode->Release();
    }
};

struct ASStringManager {
    ASStringNode* CreateConstStringNode(const char* pchar, unsigned __int64 length, unsigned long flags) throw();
};

namespace AS3 {

class StringManager {
public:
    char pad00[0x208];
    ASStringManager* pASStringManager;
};

class AbsoluteIndex {
public:
    __int64 Index;
    explicit AbsoluteIndex(__int64 idx) : Index(idx) {}
};

class SlotInfo {
public:
    enum BindingType {
        BT_Unknown = 0,
        BT_Object = 4
    };
};

struct ClassInfo {
    char pad[0x40];
};

struct ThunkInfo {
    void* Method;
    void* ResultType;
    const char* Name;
    const char* NamespaceName;
    unsigned __int64 ArgInfo1;
    unsigned __int64 ArgInfo2;
};

namespace ClassTraits {
class Traits;
}

namespace Instances {
namespace fl {

class Namespace {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;
    void AddRef() const {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }
};

} // namespace fl
} // namespace Instances

class VM {
public:
    char pad00[0x10];
    StringManager* pStringManager;
    char pad18[0x1a8 - 0x18];
    const Instances::fl::Namespace* PublicNamespace;
    char pad1b0[0x1d8 - 0x1b0];
    const ClassTraits::Traits* TraitsObject;

    StringManager& GetStringManager() const { return *pStringManager; }
    const Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
    const ClassTraits::Traits* GetClassTraitsObject() const { return TraitsObject; }
};

class Traits {
public:
    char pad00[0x80];
    VM* pVM;

    VM& GetVM() const { return *pVM; }

protected:
    void AddSlotCPP(
        const ASString& name,
        Pickable<const Instances::fl::Namespace> ns,
        const ClassTraits::Traits* tr,
        SlotInfo::BindingType bt,
        AbsoluteIndex idx,
        bool isConst) throw();

    void Add2VT(const ClassInfo& ci, const ThunkInfo& func) throw();
};

namespace InstanceTraits {

class Traits : public AS3::Traits {
};

class CTraits : public Traits {
};

class Function : public CTraits {
private:
    void RegisterSlots();
};

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" {
extern const Scaleform::GFx::AS3::ClassInfo AS3_fl_FunctionCI;
extern const Scaleform::GFx::AS3::ThunkInfo InstanceTraits_Function_f[3];
}

// src: PC_PDB_2019 0x14219afa0
void Scaleform::GFx::AS3::InstanceTraits::Function::RegisterSlots()
{
    const ClassTraits::Traits* tr = GetVM().GetClassTraitsObject();
    Pickable<const Instances::fl::Namespace> ns(&GetVM().GetPublicNamespace());
    AddSlotCPP(
        ASString(GetVM().GetStringManager().pASStringManager->CreateConstStringNode("prototype", 9, 0)),
        ns,
        tr,
        SlotInfo::BT_Object,
        AbsoluteIndex(0x40),
        false);

    for (unsigned __int64 i = 0; i < 3; ++i) {
        Add2VT(AS3_fl_FunctionCI, InstanceTraits_Function_f[i]);
    }
}
}   // namespace f4m_14219afa0

// @f4 0x14219b760
// Scaleform::GFx::AS3::Impl::SparseArray::RemoveMultipleAt   as3_obj_array.cpp:502
namespace f4m_14219b770 {
// src: PC_PDB_2019 0x14219b770 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, template arguments, enum values)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Max)
        template <class T>
        inline T Max(T a, T b)
        {
            return (b < a) ? a : b;
        }
    }

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH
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

    // src: PDB 1.10.155 (base, member)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], RemoveMultipleAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void RemoveMultipleAt(unsigned __int64 index, unsigned __int64 num);

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <class T>
    class FixedSizeHash
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* data_in, unsigned __int64 size, unsigned __int64 seed = 5381)
        {
            // the bytes from last to first, each step hash * 65599 + byte
            const unsigned char* bytes = static_cast<const unsigned char*>(data_in);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                size--;
                hash = hash * 65599 + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(const T& data) const { return SDBM_Hash(&data, sizeof(T)); }
    };

    // src: PDB 1.10.155 (members, NodeRef with its members, constructors, GetHash and conversion, NodeHashF, NodeAltHashF,
    // constructors, the assignment from a NodeRef)
    template <class Key, class Item, class Hashing>
    struct HashNode
    {
        struct NodeRef
        {
            NodeRef(const Key& f, const Item& s) : pFirst(&f), pSecond(&s) {}
            NodeRef(const NodeRef& other) : pFirst(other.pFirst), pSecond(other.pSecond) {}

            unsigned __int64 GetHash() const { return Hashing()(*pFirst); }
            operator const Key&() const { return *pFirst; }

            const Key* pFirst;
            const Item* pSecond;
        };

        struct NodeHashF
        {
            template <class Arg>
            unsigned __int64 operator()(const Arg& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
        };

        HashNode(const NodeRef& other) : First(*other.pFirst), Second(*other.pSecond) {}
        HashNode(const HashNode& other) : First(other.First), Second(other.Second) {}

        void operator=(const NodeRef& other)
        {
            First = *other.pFirst;
            Second = *other.pSecond;
        }

        template <class Arg>
        bool operator==(const Arg& other) const { return First == other; }

        Key First;
        Item Second;
    };

    // src: PDB 1.10.155 (members, constructors, IsEmpty, GetCachedHash, SetCachedHash)
    template <class Node, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        HashsetCachedNodeEntry(const typename Node::NodeRef& key, __int64 next) : NextInChain(next), Value(key) {}
        HashsetCachedNodeEntry(const HashsetCachedNodeEntry& other)
            : NextInChain(other.NextInChain), HashValue(other.HashValue), Value(other.Value)
        {
        }

        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
        void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Node Value;
    };

    // src: PDB 1.10.155 (member, TableType, IsEmpty, Set and its parameters, E, findIndexCore, add, CheckExpand)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
        void Clear();

        template <class Ref>
        void Set(void* pmemAddr, const Ref& key)
        {
            const unsigned __int64 hashValue = Hasher()(key);
            __int64 index = -1;

            if (pTable != 0)
            {
                index = findIndexCore(key, hashValue & pTable->SizeMask);
            }

            if (index >= 0)
            {
                // the key is there already: it takes the new value
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Arg>
        __int64 findIndexCore(const Arg& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const EntryType* entry = &E(index);

            // an empty slot, or one taken by another chain, means the key is not there
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                {
                    return index;
                }

                index = entry->NextInChain;
                if (index == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(index);
            }
            return -1;
        }

        void CheckExpand(void* pmemAddr);

        template <class Ref>
        void add(void* pmemAddr, const Ref& key, unsigned __int64 hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            const __int64 index = hashValue;
            EntryType* home = &E(index);

            if (home->IsEmpty())
            {
                ::new (home) EntryType(key, -1);
            }
            else
            {
                // the next free slot after the natural one
                __int64 freeIndex = index;
                do
                {
                    freeIndex = (freeIndex + 1) & pTable->SizeMask;
                } while (!E(freeIndex).IsEmpty());

                EntryType* freeEntry = &E(freeIndex);

                if (home->GetCachedHash(pTable->SizeMask) == (unsigned __int64)index)
                {
                    // the slot heads this key's own chain: its entry moves to the free slot and the new one goes first
                    ::new (freeEntry) EntryType(*home);
                    home->Value = key;
                    home->NextInChain = freeIndex;
                }
                else
                {
                    // the slot holds an entry of another chain: that entry moves to the free slot, its chain relinked
                    __int64 chainIndex = home->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryType* link = &E(chainIndex);
                        if (link->NextInChain == index)
                        {
                            ::new (freeEntry) EntryType(*home);
                            link->NextInChain = freeIndex;
                            break;
                        }
                        chainIndex = link->NextInChain;
                    }

                    home->Value = key;
                    home->NextInChain = -1;
                }
            }

            home->SetCachedHash(hashValue);
        }
    };

    // src: PDB 1.10.155 (base, member, Set)
    template <class T, class Hasher, class AltHasher, int Id, class EntryType>
    class HashSetDH : public HashSetBase<T, Hasher, AltHasher, AllocatorDH<T, Id>, EntryType>
    {
    public:
        template <class Ref>
        void Set(const Ref& key)
        {
            HashSetBase<T, Hasher, AltHasher, AllocatorDH<T, Id>, EntryType>::Set(pHeap, key);
        }

        void* pHeap;
    };

    // src: PDB 1.10.155 (member, Set, IsEmpty, Clear)
    template <class Key, class Item, class Hashing, class Allocation, class Node, class EntryType, class Container>
    class Hash
    {
    public:
        void Set(const Key& key, const Item& value)
        {
            typename Node::NodeRef entry(key, value);
            mHash.Set(entry);
        }
        bool IsEmpty() const { return mHash.IsEmpty(); }
        void Clear() { mHash.Clear(); }

        Container mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class Key, class Item, class Hashing, int Id>
    class HashDH
        : public Hash<Key, Item, Hashing, AllocatorDH<Key, Id>, HashNode<Key, Item, Hashing>,
                      HashsetCachedNodeEntry<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF>,
                      HashSetDH<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF,
                                typename HashNode<Key, Item, Hashing>::NodeAltHashF, Id,
                                HashsetCachedNodeEntry<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF> > >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (layout, copy constructor, Assign, assignment)
            class Value
            {
            public:
                Value(const Value& other);

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                uint8_t unknown000[0x20];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (members, OP values, GetValueHLowInd, GetValueHHighInd, RemoveHash, GetLeftEqualInd,
                // GetRightEqualInd, RemoveMultipleAt)
                class SparseArray
                {
                public:
                    enum OP
                    {
                        opCut = 0,
                        opRemove = 1
                    };

                    unsigned __int64 GetValueHLowInd() const { return ValueHLowInd; }
                    unsigned __int64 GetValueHHighInd() const { return ValueHHighInd; }

                    void RemoveMultipleAt(unsigned __int64 pos, unsigned __int64 count, OP op);

                    unsigned __int64 Length;
                    unsigned __int64 ValueHLowInd;
                    unsigned __int64 ValueHHighInd;
                    uint8_t unknown018[0x20];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> ValueA;
                    HashDH<unsigned __int64, Value, FixedSizeHash<unsigned __int64>, 2> ValueH;

                private:
                    void RemoveHash(unsigned __int64 pos, unsigned __int64 count);
                    unsigned __int64 GetLeftEqualInd(unsigned __int64 ind) const;
                    unsigned __int64 GetRightEqualInd(unsigned __int64 ind, unsigned __int64 maxInd) const;
                };

                void SparseArray::RemoveMultipleAt(unsigned __int64 pos, unsigned __int64 count, OP op)
                {
                    if (count == 0)
                    {
                        return;
                    }

                    if (pos < ValueA.GetSize())
                    {
                        // the dense part ends at pos; what followed the removed range moves into the hash
                        const unsigned __int64 removed = ValueA.GetSize() - pos;

                        if (pos + count < ValueA.GetSize())
                        {
                            const unsigned __int64 size = ValueA.GetSize();
                            for (unsigned __int64 i = pos + count; i < size; ++i)
                            {
                                if (ValueHLowInd == 0)
                                {
                                    ValueHLowInd = i;
                                }

                                ValueH.Set(i, ValueA[i]);

                                if (ValueHHighInd < i)
                                {
                                    ValueHHighInd = i;
                                }
                            }
                        }

                        ValueA.RemoveMultipleAt(pos, removed);
                    }

                    // the hash's index range overlaps the removed range
                    if (!ValueH.IsEmpty() && (GetValueHLowInd() < pos + count && GetValueHHighInd() >= pos))
                    {
                        if (GetValueHLowInd() >= pos && GetValueHHighInd() < pos + count)
                        {
                            // all of the hash lies inside the range
                            ValueH.Clear();
                            ValueHLowInd = 0;
                            ValueHHighInd = 0;
                        }
                        else
                        {
                            RemoveHash(Alg::Max(pos, GetValueHLowInd()), count);

                            if (GetValueHHighInd() < pos + count)
                            {
                                ValueHHighInd = GetLeftEqualInd(pos);
                            }

                            if (GetValueHLowInd() >= pos)
                            {
                                ValueHLowInd = GetRightEqualInd(pos + count, GetValueHHighInd());
                            }
                        }
                    }

                    if (op == opCut)
                    {
                        if (Length <= pos + count)
                        {
                            Length = pos;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14219b770

// @f4 0x14219be30
// Scaleform::GFx::AS3::Instances::fl::XMLElement::Replace   as3_obj_xml.cpp:2730
namespace f4m_14219be40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    bool m0;
};

struct Object2
{
    bool pad0[0x28];
    Object3* m28;
    void* fl_XMLElement_Replace(Object5* __restrict apArg2, void* __restrict apArg3, void* __restrict apArg4) throw();
};

struct Object3
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    unsigned int m18;
};

struct Object5
{
    bool m0;
};

struct StackObj28
{
    uint8_t pad0[0x8];
    Object4* __restrict m8;
};

void* VM_Error_ctor(void*, int, void*) throw();
Object* GFx_AS3_GetVectorInd(void*, void*, void*, void*) throw();
void AS3_VM_ThrowTypeError(void*, void*) throw();
void fl_XMLElement_Replace_2(void*, void*, unsigned int, void*) throw();
void GFx_ASStringNode_ReleaseNode(void*) throw();
void* Object2::fl_XMLElement_Replace(Object5* __restrict apArg2, void* apArg3, void* __restrict apArg4)
{
    unsigned int tmp;
    char tmp2[2];
    StackObj28 tmp3;
    if (0 != ((Object*)(GFx_AS3_GetVectorInd(tmp2, apArg3, &tmp, apArg4)))->m0)
    {
        fl_XMLElement_Replace_2(this, apArg2, tmp, apArg4);
        return apArg2;
    }
    void* __restrict value3 = (&this->m28->m80)[0];
    AS3_VM_ThrowTypeError(value3, (VM_Error_ctor(&tmp3, 0x43f, value3)));
    Object4* node = tmp3.m8;
    if (--node->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(node);
    }
    (&apArg2->m0)[0] = 0;
    return apArg2;
}
}   // namespace f4m_14219be40

// @f4 0x14219d4a0
// Scaleform::GFx::AS3::Instances::FunctionBase::RetrieveResult   as3_obj_function.cpp:326
namespace f4m_14219d4b0 {

namespace Scaleform
{
namespace GFx
{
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
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    Value& operator=(const Value& arOther)
    {
        Flags = arOther.Flags;
        Bonus = arOther.Bonus;
        value = arOther.value;
        return *this;
    }

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct ResultStack
{
    unsigned char m_pad_0000[0x40];         // +0x00
    Value* pCurrent;                        // +0x40
};

struct FunctionOwner
{
    unsigned char m_pad_0000[0x80];         // +0x00
    ResultStack* m_pResultStack;            // +0x80
};

namespace Instances
{
class FunctionBase
{
public:
    void RetrieveResult(Value& result) const;

    unsigned char m_pad_0000[0x28];         // +0x00
    FunctionOwner* m_pOwner;                // +0x28
};
}
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x14219d4b0
void Scaleform::GFx::AS3::Instances::FunctionBase::RetrieveResult(Scaleform::GFx::AS3::Value& result) const
{
    Scaleform::GFx::AS3::ResultStack* pStack = m_pOwner->m_pResultStack;
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&result);
        else
            AS3_Value_ReleaseInternal(&result);
    }
    Value* pValue = pStack->pCurrent;
    result = *pValue;
    pStack->pCurrent--;
}
}   // namespace f4m_14219d4b0

// @f4 0x1421a0800
// Scaleform::GFx::AS3::XMLParser::StartCDataSectionExpatCallback   as3_obj_xml.cpp:717
namespace f4m_1421a0810 {
namespace Scaleform {

struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <typename T, int SID>
struct AllocatorDH_POD {};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, size_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.Capacity >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <typename T, int SID, typename SizePolicy>
struct ArrayDH_POD : ArrayDataBase<T, AllocatorDH_POD<T, SID>, SizePolicy> {
    const void* pHeap;

    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

namespace GFx {
namespace AS3 {

class XMLParser {
public:
    enum Kind {
        kCData = 5
    };

    uint8_t pad00[0x48];
    ArrayDH_POD<Kind, 2, ArrayDefaultPolicy> KindStack;

private:
    static void StartCDataSectionExpatCallback(void* userData);
};

// src: PC_PDB_2019 0x1421a0810
void XMLParser::StartCDataSectionExpatCallback(void* userData) {
    XMLParser* parser = static_cast<XMLParser*>(userData);
    parser->KindStack.PushBack(kCData);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a0810

// @f4 0x1421a0870
// Scaleform::GFx::AS3::XMLParser::StartDoctypeDeclExpatCallback   as3_obj_xml.cpp:737
namespace f4m_1421a0880 {
struct EntryArray_1421a0880
{
    uint32_t* data;       
    uint64_t size;        
    uint64_t capacity;    
};

struct Object_1421a0880
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    EntryArray_1421a0880 entries; 
    void* arg;        
};

void Scaleform_ArrayDataBase_Reserve_3(EntryArray_1421a0880* array, void* arg, uint64_t newCapacity);

void AS3_XMLParser_StartDoctypeDeclExpatCallback(Object_1421a0880* object)
{
    uint64_t count = object->entries.size;
    void* arg = object->arg;
    EntryArray_1421a0880* array = &object->entries;
    uint64_t newCount = count + 1;

    if (newCount < count)
    {
        if (newCount < array->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_3(array, arg, newCount);
    }
    else
    {
        if (newCount > array->capacity)
            Scaleform_ArrayDataBase_Reserve_3(array, arg, newCount + newCount / 4);
    }

    uint32_t* data = array->data;
    array->size = newCount;
    data[newCount - 1] = 6;
}
}   // namespace f4m_1421a0880

// @f4 0x1421a1b50
// Scaleform::GFx::AS3::InstanceTraits::fl::String::StringSubstring   as3_obj_string.cpp:1069
namespace f4m_1421a1b60 {
struct StringRef_1421a1b60 {
    void* data;
};

struct Owner_1421a1b60 {
    uint8_t unk00[0x208];
    void* unk208;
};

struct Result_1421a1b60 {
    void* data;
};

int GFx_ASConstString_GetLength(void* str);
void* GFx_ASConstString_SubstringNode(void* str, int start, int end);

Result_1421a1b60* fl_String_StringSubstring(Result_1421a1b60* result, Owner_1421a1b60* owner, void* str, int start, int length)
{
    if (length == 0) {
        void* p = (uint8_t*)owner->unk208 + 0x40;
        result->data = p;
        ++*(int*)((uint8_t*)p + 0x18);
        return result;
    }

    if (start < 0)
        start = 0;

    int total = GFx_ASConstString_GetLength(str);
    void* p;
    if (start >= total) {
        p = (uint8_t*)owner->unk208 + 0x40;
    } else {
        if (length < 0 || start + length > total)
            length = total - start;
        p = GFx_ASConstString_SubstringNode(str, start, start + length);
    }
    result->data = p;
    ++*(int*)((uint8_t*)p + 0x18);
    return result;
}
}   // namespace f4m_1421a1b60

// @f4 0x1421a2490
// Scaleform::GFx::AS3::Instances::fl::XML::ToString   as3_obj_xml.cpp:4411
namespace f4m_1421a24a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

void Scaleform_StringBuffer_AppendString(void*, void*, int);

void fl_XML_ToString(Object* apArg1, void* apArg2)
{
    Scaleform_StringBuffer_AppendString(apArg2, apArg1->m40->m0, apArg1->m40->m20);
}
}   // namespace f4m_1421a24a0

// @f4 0x1421a24b0
// Scaleform::GFx::AS3::Instances::fl::XMLAttr::ToString   as3_obj_xml.cpp:3003
namespace f4m_1421a24c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

void Scaleform_StringBuffer_AppendString(void*, void*, int);

void fl_XMLAttr_ToString(Object* apArg1, void* apArg2)
{
    Scaleform_StringBuffer_AppendString(apArg2, apArg1->m58->m0, apArg1->m58->m20);
}
}   // namespace f4m_1421a24c0

// @f4 0x1421a2730
// Scaleform::GFx::AS3::Instances::fl::XMLElement::ToXML   as3_obj_xml.cpp:2280
namespace f4m_1421a2740 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Object;

    bool IsXMLObject(Object* object);
    bool IsXMLListObject(Object* object);

    template <class T>
    struct SPtr
    {
        T* pObject;

        operator T*() const { return pObject; }
    };

    class Value
    {
    public:
        uint32_t Flags;
        uint64_t Bonus;
        Object* VObj;

        int GetKind() const { return Flags & 0x1f; }
        bool IsObject() const { int kind = GetKind(); return kind >= 12 && kind <= 15; }
        Object* GetObject() const { return VObj; }
    };

    inline bool IsXMLObject(const Value& value) { return value.IsObject() && IsXMLObject(value.GetObject()); }
    inline bool IsXMLListObject(const Value& value) { return value.IsObject() && IsXMLListObject(value.GetObject()); }

namespace Instances
{
namespace fl
{
    class XML;

    struct XMLArray
    {
        SPtr<XML>* Data;
        uint64_t Size;
        uint64_t Policy;

        uint64_t GetSize() const { return Size; }
        const SPtr<XML>& operator[](uint64_t index) const { return Data[index]; }
    };

    // Only the list storage of an XMLList is read here; it sits at +0x58 in the instance.
    inline const XMLArray& GetXMLListItems(Object* list)
    {
        return *reinterpret_cast<const XMLArray*>(reinterpret_cast<const char*>(list) + 0x58);
    }

    class XMLElement
    {
    public:
        XML* ToXML(const Value& value) const;
    };

    // Returns the XML instance held by value, or the single element of a one-item XMLList.
    // src: PC_PDB_2019 0x1421a2740
    XML* XMLElement::ToXML(const Value& value) const
    {
        if (IsXMLObject(value))
            return reinterpret_cast<XML*>(value.GetObject());
        if (IsXMLListObject(value))
        {
            const XMLArray& items = GetXMLListItems(value.GetObject());
            if (items.GetSize() == 1)
                return items[0];
        }
        return 0;
    }
}
}
}
}
}
}   // namespace f4m_1421a2740

// @f4 0x1421a27a0
// Scaleform::GFx::AS3::Instances::fl::XML::ToXMLString   as3_obj_xml.cpp:4417
namespace f4m_1421a27b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

void Scaleform_StringBuffer_AppendString(void*, void*, int);

void fl_XML_ToXMLString(Object* apArg1, void* apArg2)
{
    Scaleform_StringBuffer_AppendString(apArg2, apArg1->m40->m0, apArg1->m40->m20);
}
}   // namespace f4m_1421a27b0

// @f4 0x1421a27d0
// Scaleform::GFx::AS3::Instances::fl::XMLComment::ToXMLString   as3_obj_xml.cpp:3121
namespace f4m_1421a27e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0x10];
    Object3* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x53];
    unsigned char m53; // +0x53
    int m54; // +0x54
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

Object2* AS3_Traits_GetConstructor(void*, void*, int);
void Scaleform_StringBuffer_AppendString(void*, void*, int);
void fl_XML_AppendIdent(void*, int);

void fl_XMLComment_ToXMLString(Object* apArg1, void* apArg2, int apArg3)
{
    Object2* result = (Object2*)(AS3_Traits_GetConstructor(apArg1->m28, apArg2, apArg3));
    if ((result->m54 >= 0 && result->m53 != 0) && apArg3 > 0)
    {
        fl_XML_AppendIdent(apArg2, apArg3);
    }
    Scaleform_StringBuffer_AppendString(apArg2, "<!--", 4);
    Scaleform_StringBuffer_AppendString(apArg2, apArg1->m40->m0, apArg1->m40->m20);
    Scaleform_StringBuffer_AppendString(apArg2, "-->", 3);
}
}   // namespace f4m_1421a27e0

// @f4 0x1421a3960
// Scaleform::GFx::AS3::Instances::fl::XMLProcInstr::ToXMLString   as3_obj_xml.cpp:3064
namespace f4m_1421a3970 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct XMLProcInstr;
struct Object2;
struct Object3;
struct Object4;

struct XMLProcInstr
{
    void ToXMLString(void* buf, int ident);
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0x10];
    Object3* m40; // +0x40
    uint8_t pad48[0x8];
    Object4* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x53];
    unsigned char m53; // +0x53
    int m54; // +0x54
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

Object2* AS3_Traits_GetConstructor(void*, void*, int);
void* Scaleform_StringBuffer_AppendChar(void*, int);
void* Scaleform_StringBuffer_AppendString(void*, void*, int);
void* fl_XML_AppendIdent(void*, int);

// src: PC_PDB_2019 0x1421a3970
void XMLProcInstr::ToXMLString(void* buf, int ident)
{
    Object2* result = (Object2*)(AS3_Traits_GetConstructor(this->m28, buf, ident));
    if ((result->m54 >= 0 && result->m53 != 0) && ident > 0)
    {
        fl_XML_AppendIdent(buf, ident);
    }
    Scaleform_StringBuffer_AppendString(buf, "<\077", 2);
    Scaleform_StringBuffer_AppendString(buf, this->m40->m0, this->m40->m20);
    Scaleform_StringBuffer_AppendChar(buf, 0x20);
    Scaleform_StringBuffer_AppendString(buf, this->m50->m0, this->m50->m20);
    Scaleform_StringBuffer_AppendString(buf, "\077>", 2);
}
}   // namespace f4m_1421a3970

// @f4 0x1421a3a10
// Scaleform::GFx::AS3::Instances::fl::XMLText::ToXMLString   as3_obj_xml.cpp:2894
namespace f4m_1421a3a20 {
namespace Scaleform
{

class StringBuffer
{
    char* pData;
    uint64_t Size;
    uint64_t BufferSize;
    uint64_t GrowSize;
    bool LengthIsSize;
    uint8_t pad28[3];
    void* pHeap;
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    int32_t refCount;
};

class ASString
{
public:
    ASStringNode* pNode;
    uint8_t pad8[0x18];
};

}

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class NamespaceArray;

namespace Instances
{
namespace fl
{

class XMLText;
class XML;

}
}
}
}
}

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class XML
{
public:
    virtual void ToXMLString(Scaleform::StringBuffer& buf, long ident,
        const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);

    uint8_t pad0[0x20];
    void* pTraits;
    uint8_t pad30[0x10];
    Scaleform::ASString Text;
};

class XMLText : public XML
{
public:
    virtual void ToXMLString(Scaleform::StringBuffer& buf, long ident,
        const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);
};

}
}
}
}
}

struct TraitInfo
{
    uint8_t pad0[0x53];
    uint8_t flag53;
    int32_t value54;
};

extern "C" TraitInfo* AS3_Traits_GetConstructor(void* traits);
extern "C" void fl_XML_AppendIdent(void* buf, long ident);
extern "C" void fl_XML_EscapeElementValue(void* buf, void* value);
extern "C" void GFx_ASStringNode_ReleaseNode(void* node);
extern "C" Scaleform::ASStringNode* GFx_ASConstString_TruncateWhitespaceNode(const Scaleform::ASString& value);

// src: PC_PDB_2019 0x1421a3a20
void Scaleform::GFx::AS3::Instances::fl::XMLText::ToXMLString(Scaleform::StringBuffer& buf, long ident,
    const Scaleform::GFx::AS3::NamespaceArray* ancestorNamespaces,
    const Scaleform::GFx::AS3::NamespaceArray* usedNotDeclared)
{
    TraitInfo* info = AS3_Traits_GetConstructor(this->pTraits);
    if (info->value54 >= 0 && info->flag53 != 0 && ident > 0)
    {
        fl_XML_AppendIdent(&buf, ident);
    }

    info = AS3_Traits_GetConstructor(this->pTraits);
    if (info->flag53 != 0)
    {
        Scaleform::ASStringNode* node = GFx_ASConstString_TruncateWhitespaceNode(this->Text);
        ++node->refCount;
        {
            struct K2Temp { Scaleform::ASStringNode* pNode; } value;
            value.pNode = node;
            fl_XML_EscapeElementValue(&buf, &value);
        }
        if (--node->refCount == 0)
        {
            return GFx_ASStringNode_ReleaseNode(node);
        }
    }
    else
    {
        fl_XML_EscapeElementValue(&buf, &this->Text);
    }
}
}   // namespace f4m_1421a3a20

// @f4 0x1421a44f0
// Scaleform::GFx::AS3::Classes::fl::Domain::currentDomainGet   as3_obj_domain.cpp:239
namespace f4m_1421a4500 {
// src: PC_PDB_2019 0x1421a4500 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ec2a70[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
uint8_t* AS3_VM_GetFrameAppDomain(uint8_t*);
uint8_t* AS3_SPtr_SetPtr_12(uint8_t*, uint8_t*);
void AS3_Instance_ctor(uint8_t*, uint8_t*);
void AS3_RefCountBaseGC_ReleaseInternal(uint8_t*);
void Scaleform_String_ctor(uint8_t*);

void fl_Domain_currentDomainGet(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* r5;
    uint64_t t6;
    uint64_t t7;
    uint64_t t8;
    uint64_t t9;
    uint64_t t10;
    t0 = *(uint64_t*)(self + 0x28);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xc8);
    r2 = AS3_Traits_Alloc((uint8_t*)t1);
    if (((uint64_t)r2 != (uint64_t)0)) {
        AS3_Instance_ctor(r2, (uint8_t*)t1);
        *(uint64_t*)(r2) = (uint64_t)DAT_142ec2a70;
        t3 = *(uint64_t*)(r2 + 0x28);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x80);
        r5 = AS3_VM_GetFrameAppDomain((uint8_t*)t4);
        *(uint64_t*)(r2 + 0x40) = (uint64_t)r5;
        if (((uint64_t)r5 != (uint64_t)0)) {
            *(uint32_t*)(r5 + 0x20) = ((*(uint32_t*)(r5 + 0x20) + 1) & 0x8fbfffffu);
            v0 = r5;
        } else {
            v0 = 0;
        }
        Scaleform_String_ctor((r2 + 0x48));
        *(uint64_t*)(r2 + 0x50) = (uint64_t)0;
        *(uint64_t*)(r2 + 0x58) = (uint64_t)0;
        *(uint64_t*)(r2 + 0x60) = (uint64_t)0;
        v1 = 0;
        v2 = r2;
    } else {
        v1 = 0;
        v2 = 0;
    }
    t6 = *(uint64_t*)(a1);
    if (((uint64_t)v2 != t6)) {
        if ((t6 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t6 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)(a1) = (t6 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) - 1);
                    AS3_RefCountBaseGC_ReleaseInternal((uint8_t*)t6);
                }
            }
        }
        *(uint64_t*)(a1) = (uint64_t)v2;
    }
    t7 = *(uint64_t*)(self + 0x28);
    t8 = *(uint64_t*)(a1);
    t9 = *(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x80);
    t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9 + 0x1a0);
    AS3_SPtr_SetPtr_12((uint8_t*)(t8 + (uint64_t)0x40), (uint8_t*)t10);
}
}   // namespace f4m_1421a4500

// @f4 0x1421a46d0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::decodeURI   as3_obj_global.cpp:574
namespace f4m_1421a46e0 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56() = 0;
    virtual void vf57() = 0;
    virtual void vf58() = 0;
    virtual void vf59() = 0;
    virtual void vf60() = 0;
    virtual void vf61() = 0;
    virtual void vf62() = 0;
    virtual void vf63() = 0;
    virtual void vf64() = 0;
    virtual void vf65() = 0;
    virtual void vf66() = 0;
    virtual void vf67() = 0;
    virtual void vf68() = 0;
    virtual void vf69() = 0;
    virtual void vf70() = 0;
    virtual void vf71() = 0;
    virtual void vf72() = 0;
    virtual void vf73() = 0;
    virtual void vf74() = 0;
    virtual void vf75() = 0;
    virtual void vf76() = 0;
    virtual void vf77() = 0;
    virtual void vf78() = 0;
    virtual void vf79() = 0;
    virtual void vf80() = 0;
    virtual void vf81() = 0;
    virtual void vf82() = 0;
    virtual void vf83() = 0;
    virtual void vf84() = 0;
    virtual void vf85() = 0;
    virtual void vf86() = 0;
    virtual void vf87() = 0;
    virtual void vf88() = 0;
    virtual void vf89() = 0;
    virtual void vf90() = 0;
    virtual void vf91() = 0;
    virtual void vf92() = 0;
    virtual void vf93() = 0;
    virtual void vf94() = 0;
    virtual void vf95() = 0;
    virtual void vf96() = 0;
    virtual void vf97() = 0;
    virtual void vf98() = 0;
    virtual void vf99() = 0;
    virtual void vf100() = 0;
    virtual void vf101() = 0;
    virtual void vf102() = 0;
    virtual void vf103() = 0;
    virtual void vf104() = 0;
    virtual void vf105() = 0;
    virtual void vf106() = 0;
    virtual void vf107() = 0;
    virtual void vf108() = 0;
    virtual void vf109() = 0;
    virtual void vf110() = 0;
    virtual void vf111() = 0;
    virtual void vf112() = 0;
    virtual void vf113() = 0;
    virtual void vf114() = 0;
    virtual void vf115() = 0;
    virtual void vf116() = 0;
    virtual void vf117() = 0;
    virtual void vf118() = 0;
    virtual void vf119() = 0;
    virtual void vf120() = 0;
    virtual void vf121() = 0;
    virtual void vf122() = 0;
    virtual void vf123() = 0;
    virtual void vf124() = 0;
    virtual void vf125() = 0;
    virtual void vf126() = 0;
    virtual void vf127() = 0;
    virtual MemoryHeap* GetHeapByAddress(const void*) = 0;
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
protected:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
        unsigned __int64 GetSize() const { return Size & 0x7fffffffffffffffULL; }
    };
    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
public:
    const char* GetChars() const {
        return (const char*)((uintptr_t)pData & ~(uintptr_t)3) + 0xc;
    }
    unsigned __int64 GetLength() const {
        const DataDesc* d = (const DataDesc*)((uintptr_t)pData & ~(uintptr_t)3);
        return d->Size & 0x7fffffffffffffffULL;
    }
    String() throw();
    ~String() {
        DataDesc* d = (DataDesc*)((uintptr_t)pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&d->RefCount) == 0) {
            void* alloc = Scaleform_Memory_pGlobalHeap;
            void** vt = *(void***)alloc;
            ((void (*)(void*, void*))vt[0x60 / 8])(alloc, d);
        }
    }
};

namespace GFx {

struct ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;

    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    const char* GetChars() const { return pNode->pData; }
    unsigned int GetLength() const { return pNode->Size; }
    ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString& operator=(const ASString& other) {
        ASStringNode* n = other.pNode;
        n->AddRef();
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) old->ReleaseNode();
        pNode = n;
        return *this;
    }
    ~ASString() { pNode->Release(); }
};

struct ASStringManager {
    ASStringNode* CreateStringNode(const char* chars, size_t length);
};

namespace ASUtils {
namespace AS3 {
bool Unescape(const char* uri, size_t length, Scaleform::String& result, bool useUtf8);
}
}

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eURIError = 0x41c
    };
    struct StringManagerHolder {
        char pad00[0x208];
        ASStringManager* pManager;
    };
    char pad00[0x10];
    StringManagerHolder* pStringState;
    class Error {
    public:
        ErrorID ID;
        ASString Message;
        Error(ErrorID id, VM& vm) throw();
        ~Error() {}
    };
    ASStringManager* GetStringManager() const { return pStringState->pManager; }
    void ThrowURIError(const Error& error) throw();
};

struct Traits {
    char pad00[0x80];
    VM* pVM;
};

namespace Instances {
namespace fl {

class GlobalObjectCPP {
public:
    char pad_00[0x28];
    Traits* pTraits;

    // src: PC_PDB_2019 0x1421a46e0
    void decodeURI(ASString& result, const ASString& uri) throw();
};

void GlobalObjectCPP::decodeURI(ASString& result, const ASString& uri) throw()
{
    Scaleform::String unescapedStr;
    bool ok = ASUtils::AS3::Unescape(uri.GetChars(), uri.GetLength(), unescapedStr, false);
    if (!ok)
    {
        VM* vm = pTraits->pVM;
        vm->ThrowURIError(VM::Error((VM::ErrorID)0x41c, *vm));
    }
    else
    {
        VM* vm = pTraits->pVM;
        ASStringNode* node = vm->GetStringManager()->CreateStringNode(unescapedStr.GetChars(), unescapedStr.GetLength());
        ASString tmp(node);
        result = tmp;
    }
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a46e0

// @f4 0x1421a48d0
// Scaleform::GFx::AS3::Instances::fl::Date::decodeUTCArgs   as3_obj_date.cpp:873
namespace f4m_1421a48e0 {
// src: PC_PDB_2019 0x1421a48e0 (function name, class names)
// src: PDB 1.10.155 (parameter and helper names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (member, constructors, destructor, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (size, Convert2Number)
            class Value
            {
            public:
                CheckResult Convert2Number(double& result) const;

                uint8_t unknown000[0x20];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (decodeUTCArgs, MakeDay, MakeTime, MakeDate, TimeClip)
                    class Date
                    {
                    public:
                        static double decodeUTCArgs(unsigned int argc, const Value* const argv, double tza);

                        static double MakeDay(double yearNumber, double monthNumber, double dayOfMonth);
                        static double MakeTime(double hourPart, double minutePart, double secondPart, double msPart);
                        // a day number and a time of day in milliseconds give one time value
                        static double MakeDate(double dayNumber, double timeOfDay) { return dayNumber * 86400000.0 + timeOfDay; }
                        static double TimeClip(double timeValue);
                    };

                    double Date::decodeUTCArgs(unsigned int argc, const Value* const argv, double tza)
                    {
                        // the numbers stay doubles so that NaN still yields an invalid date
                        double rawYear;
                        if (!argv[0].Convert2Number(rawYear))
                        {
                            return 0;
                        }
                        // two-digit years count from 1900
                        const double yearNumber = (int(rawYear) > 99 || int(rawYear) < 0) ? rawYear : 1900.0 + rawYear;

                        double monthNumber;
                        if (!argv[1].Convert2Number(monthNumber))
                        {
                            return 0;
                        }

                        double dayOfMonth = 1.0;
                        double hourPart = 0.0;
                        double minutePart = 0.0;
                        double secondPart = 0.0;
                        double msPart = 0.0;

                        if (argc >= 3)
                        {
                            if (!argv[2].Convert2Number(dayOfMonth))
                            {
                                return 0;
                            }
                        }
                        if (argc >= 4)
                        {
                            if (!argv[3].Convert2Number(hourPart))
                            {
                                return 0;
                            }
                            hourPart = int(hourPart);
                        }
                        if (argc >= 5)
                        {
                            if (!argv[4].Convert2Number(minutePart))
                            {
                                return 0;
                            }
                            minutePart = int(minutePart);
                        }
                        if (argc >= 6)
                        {
                            if (!argv[5].Convert2Number(secondPart))
                            {
                                return 0;
                            }
                            secondPart = int(secondPart);
                        }
                        if (argc >= 7)
                        {
                            if (!argv[6].Convert2Number(msPart))
                            {
                                return 0;
                            }
                            msPart = int(msPart);
                        }

                        return TimeClip(MakeDate(MakeDay(yearNumber, monthNumber, dayOfMonth), MakeTime(hourPart, minutePart, secondPart, msPart)) - tza);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a48e0

// @f4 0x1421a4ad0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::describeType   as3_obj_global.cpp:904
namespace f4m_1421a4ae0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1421a4ae0;
struct Object2_1421a4ae0;
struct Object3_1421a4ae0;
struct Object4_1421a4ae0;

struct Object_1421a4ae0
{
    uint8_t pad0[0x28];
    Object2_1421a4ae0* m28; // +0x28
};

struct Object2_1421a4ae0
{
    uint8_t pad0[0x80];
    Object3_1421a4ae0* m80; // +0x80
};

struct Object3_1421a4ae0
{
    uint8_t pad0[0x38];
    Object4_1421a4ae0* m38; // +0x38
};

struct Object4_1421a4ae0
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
    virtual void vf9(void*, void*, void*);
};


void fl_GlobalObjectCPP_describeType(Object_1421a4ae0* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m28->m80->m38->vf9(apArg1->m28->m80, apArg2, apArg3);
}
}   // namespace f4m_1421a4ae0

// @f4 0x1421a4bd0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::encodeURIComponent   as3_obj_global.cpp:612
namespace f4m_1421a4be0 {
// src: PC_PDB_2019 0x1421a4be0 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
uint8_t* Scaleform_String_ctor(uint8_t*);
uint8_t* GFx_ASStringManager_CreateStringNode(uint8_t*, uint8_t*, uint64_t);
void GFx_ASStringNode_ReleaseNode(uint8_t*);
void ASUtils_AS3_EncodeURIComponent(uint8_t*, uint64_t, uint8_t*, bool);

void fl_GlobalObjectCPP_encodeURIComponent(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint64_t h8;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint8_t* r6;
    uint32_t t7;
    uint64_t t8;
    uint32_t t9;
    uint64_t t10;
    Scaleform_String_ctor((uint8_t*)&h8);
    ASUtils_AS3_EncodeURIComponent((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a2)), (uint64_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a2) + 0x20), (uint8_t*)&h8, true);
    t0 = *(uint64_t*)(self + 0x28);
    t1 = h8;
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x80);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x10);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)(t1 & 0xfffffffffffffffcull));
    t5 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x208);
    r6 = GFx_ASStringManager_CreateStringNode((uint8_t*)t5, (uint8_t*)((t1 & 0xfffffffffffffffcull) + (uint64_t)0xc), (t4 & 0x7fffffffffffffffull));
    *(uint32_t*)(r6 + 0x18) = (*(uint32_t*)(r6 + 0x18) + 2);
    t7 = *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x18);
    t8 = *(uint64_t*)(a1);
    *(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x18) = (t7 - 1);
    if (((t7 - 1) == 0)) {
        GFx_ASStringNode_ReleaseNode((uint8_t*)t8);
    }
    *(uint64_t*)(a1) = (uint64_t)r6;
    t9 = *(uint32_t*)(r6 + 0x18);
    *(uint32_t*)(r6 + 0x18) = (t9 - 1);
    if (((t9 - 1) == 0)) {
        GFx_ASStringNode_ReleaseNode(r6);
    }
    t10 = h8;
    if ((_InterlockedDecrement((long*)((uint8_t*)(uint8_t*)(t10 & 0xfffffffffffffffcull) + 0x8)) == 0)) {
        ((void (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)Scaleform_Memory_pGlobalHeap) + 0x60))(Scaleform_Memory_pGlobalHeap, (uint8_t*)(t10 & 0xfffffffffffffffcull));
    }
}
}   // namespace f4m_1421a4be0

// @f4 0x1421a5550
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::getClassByAlias   as3_obj_global.cpp:854
namespace f4m_1421a5560 {
// src: PC_PDB_2019 0x1421a5560

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    char pad[0x18];
    unsigned int RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class Class;

template <class T>
class SPtr {
public:
    T* pObject;
};

class FlashUI {
public:
    enum OutputMessageType {
        Output_Warning = 2
    };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* msg) = 0;
};

class VM {
public:
    enum ErrorID {
        e_ClassNotFoundError = 1014
    };

    class Error {
    public:
        ErrorID ID;
        ASString Message;

        Error(ErrorID id, VM& vm);
    };

    char pad_00[0x20];
    FlashUI* pUI;

    FlashUI& GetUI() const { return *pUI; }
    void ThrowReferenceError(const Error& err) throw();
};

class Traits {
public:
    char pad_00[0x80];
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

namespace Instances {
namespace fl {

class GlobalObjectCPP {
public:
    char pad_00[0x28];
    Traits* pTraits;

    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return pTraits->GetVM(); }

    void getClassByAlias(SPtr<Class>&, const ASString&);
};

void GlobalObjectCPP::getClassByAlias(SPtr<Class>&, const ASString&)
{
    GetVM().GetUI().Output(FlashUI::Output_Warning, "The method instance::getClassByAlias() is not implemented\n");
    VM& vm = GetVM();
    vm.ThrowReferenceError(VM::Error((VM::ErrorID)0x3f6, vm));
}

} // namespace fl
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a5560

// @f4 0x1421a5740
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::getQualifiedSuperclassName   as3_obj_global.cpp:951
namespace f4m_1421a5750 {
namespace Scaleform {
namespace GFx {

class ASStringManager;

// src: RTTI and string node reference counting
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;

    void ReleaseNode();
};

// src: string assignment signature
class ASString {
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Object;
class VM;
class Value;
class VMAbcFile;

// src: trait virtual methods and superclass lookup
class Traits {
public:
    enum QNameFormat { qnfWithColons };

    virtual ~Traits();
    virtual void ForEachChild_GC() const;
    virtual void Finalize_GC();
    virtual unsigned GetFixedMemSize() const;
    virtual ASString GetName() const;
    virtual ASString GetQualifiedName(QNameFormat format) const;

    // Members preceding the VM and parent are unused here.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    VM* pVM;
    VMAbcFile* pFile;
    const Traits* pParent;
};

extern "C" const Traits& AS3_VM_GetInstanceTraits(const VM* vm, const Value& value);
extern "C" void AS3_Value_ReleaseInternal(Value* value);

// src: value layout and assignment and release signatures
class Value {
public:
    void Assign(const ASString& string) throw();

    void SetNull()
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & KindMask) > LastTrivialKind) {
            if (static_cast<unsigned char>(flags >> WeakRefShift) & 1)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }

        VU nullValue;
        nullValue.pObject = nullptr;
        Flags = (Flags & ~KindMask) | KindObject;
        value = nullValue;
    }

private:
    void ReleaseWeakRef();

    // src: value kind and weak reference flag encoding
    enum {
        KindMask = 0x1f,
        LastTrivialKind = 9,
        KindObject = 12,
        WeakRefShift = 9
    };

    union VU {
        Object* pObject;
        struct {
            const void* pCode;
            Object* pReceiver;
        } closure;
    };

    unsigned long Flags;
    uintptr_t Bonus;
    VU value;
};

namespace Instances {
namespace fl {

// src: global object layout and access to the instance traits
class GlobalObjectCPP {
public:
    void getQualifiedSuperclassName(Value& result, const Value& value);

private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    const Traits* pTraits;
};

// src: PC_PDB_2019 0x1421a5750
void GlobalObjectCPP::getQualifiedSuperclassName(Value& result, const Value& value)
{
    const VM* vm = pTraits->pVM;
    const Traits& traits = AS3_VM_GetInstanceTraits(vm, value);
    const Traits* parent = traits.pParent;
    if (parent) {
        result.Assign(parent->GetQualifiedName(Traits::qnfWithColons));
        return;
    }
    result.SetNull();
}

}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1421a5750

// @f4 0x1421a5830
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::getTimer   as3_obj_global.cpp:962
namespace f4m_1421a5840 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
};

struct Object4
{
    uint8_t pad0[0x10];
    Object5* m10; // +0x10
};

struct Object5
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
    virtual int vf11(void*);
};

struct Object6
{
    int m0; // +0x0
};


void fl_GlobalObjectCPP_getTimer(Object* apArg1, Object6* apArg2)
{
    apArg2->m0 = apArg1->m28->m80->m2d0->m10->vf11(apArg2);
}
}   // namespace f4m_1421a5840

// @f4 0x1421a5a50
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::isFinite   as3_obj_global.cpp:626
namespace f4m_1421a5a60 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// The bits of a floating point number.
inline uint64_t BitsOf(double number)
{
    union
    {
        double asDouble;
        uint64_t asBits;
    };
    asDouble = number;
    return asBits;
}
const uint64_t ExponentMask = 0x7FF0000000000000ui64;
const uint64_t FractionMask = 0x000FFFFFFFFFFFFFui64;

namespace Instances {
namespace fl {

class GlobalObjectCPP
{
public:
    void isFinite(bool& result, double value);
};

// src: STRING "isFinite" (method of the ActionScript class GlobalObjectCPP)
void GlobalObjectCPP::isFinite(bool& result, double value)
{
    result = (BitsOf(value) & ExponentMask) != ExponentMask;
}

}
}
}
}
}
}   // namespace f4m_1421a5a60

// @f4 0x1421a5a80
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::isNaN   as3_obj_global.cpp:620
namespace f4m_1421a5a90 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// True when the bits of a number stand for "not a number".
inline bool IsNaN(double number)
{
    union
    {
        double asDouble;
        uint64_t asBits;
    };
    asDouble = number;
    return (asBits & 0x7FF0000000000000ui64) == 0x7FF0000000000000ui64 && (asBits & 0x000FFFFFFFFFFFFFui64) != 0;
}

namespace Instances {
namespace fl {

class GlobalObjectCPP
{
public:
    void isNaN(bool& result, double value);
};

// src: STRING "isNaN" (method of the ActionScript class GlobalObjectCPP)
void GlobalObjectCPP::isNaN(bool& result, double value)
{
    result = IsNaN(value);
}

}
}
}
}
}
}   // namespace f4m_1421a5a90

// @f4 0x1421a5d10
// Scaleform::GFx::AS3::Instances::ThunkFunction::length   as3_obj_function.cpp:476
namespace f4m_1421a5d20 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo {
    void* Method;
    void* Name;
    void* NamespaceName;
    void* Unk18;
    uint64_t Packed;
    unsigned GetArgNum() const
    {
        unsigned n = (unsigned)((Packed >> 9) & 0xfff);
        if (n == 0xfff)
            n = (unsigned)((Packed >> 6) & 7);
        return n;
    }
};

class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kThunk, k6, k7, k8, kNamespace };
    union VU {
        int32_t VInt;
        uint32_t VUInt;
        const ThunkInfo* pThunk;
        struct { void* _1; void* _2; } VS;
    };

    Value(const ThunkInfo& t) : Flags(5), Bonus(0)
    {
        value.pThunk = &t;
    }
    ~Value() { Release(); }

    void SetUInt32(uint32_t v)
    {
        Release();
        Flags = (Flags & ~0x1fu) | 3u;
        VU tmp;
        tmp.VUInt = v;
        value = tmp;
    }

    signed char GetKind() const { return (signed char)(Flags & 0x1f); }
    static bool IsWeakRef(unsigned long f) { return ((f >> 9) & 1) != 0; }
    void Release()
    {
        const unsigned long f = Flags;
        if ((KindType)(f & 0x1f) > kNamespace) {
            if (IsWeakRef(f))
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }

    unsigned long Flags;
    void* Bonus;
    VU value;

private:
    void ReleaseWeakRef() throw();
    void AS3_Value_ReleaseInternal() throw();
};

namespace Instances {

class ThunkFunction {
public:
    void length(Value& result, unsigned argc, const Value* argv);
    char pad[0x48];
    const ThunkInfo& Thunk;
};

// src: PC_PDB_2019 0x1421a5d20
void ThunkFunction::length(Value& result, unsigned argc, const Value* argv)
{
    Value v(Thunk);
    result.SetUInt32(Thunk.GetArgNum());
}

} } } }
}   // namespace f4m_1421a5d20

// @f4 0x1421a5ec0
// Scaleform::GFx::AS3::InstanceTraits::Thunk::lengthGet   as3_obj_function.cpp:566
namespace f4m_1421a5ed0 {
extern "C" void AS3_Value_ReleaseInternal(void*);
extern "C" void AS3_Value_ReleaseWeakRef(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Blob {
    unsigned char pad[0x20];
    uint64_t length;
};

union VU {
    const Blob* blob;
    uint32_t i;
    unsigned char raw[16];
    struct { uint32_t v; unsigned char rest[12]; } s;
};

struct Value {
    union {
        unsigned long Flags;
        struct {
            unsigned long Type : 5;
            unsigned long Padding : 4;
            unsigned long Weak : 1;
            unsigned long Other : 22;
        } bits;
    };
    unsigned char Extra[8];
    VU value;
};

struct ThunkInfo {
    unsigned char pad[48];
};

struct VM {
    unsigned char pad[720];
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;

void InstanceTraits_Thunk_lengthGet(const ThunkInfo& ti, VM& vm, const Value& self, Value& result,
                   unsigned int formal, const Value* args)
{
    uint64_t bits = self.value.blob->length;
    unsigned int n = (unsigned int)((bits >> 9) & 0xfff);
    if (n == 0xfff)
        n = (unsigned int)((bits >> 6) & 7);

    unsigned int flags = result.Flags;
    if ((int)(flags & 0x1fu) > 9) {
        if ((unsigned char)(flags >> 9) & 1u)
            AS3_Value_ReleaseWeakRef(&result);
        else
            AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= ~0x1fu;
    result.Flags |= 3u;

    VU tmp;
    tmp.s.v = n;
    result.value = tmp;
}
}   // namespace f4m_1421a5ed0

// @f4 0x1421a6b30
// Scaleform::GFx::AS3::Instances::fl::RegExp::optionFlagsGet   as3_obj_regexp.cpp:340
namespace f4m_1421a6b40 {
extern "C" char DAT_142c4bb83[];
extern "C" char DAT_142ec1910[];
extern "C" char DAT_142dd7fec[];
extern "C" char DAT_142ce3220[];
extern "C" char DAT_142ce0210[];
extern "C" char DAT_142c7b718[];

namespace Scaleform {
namespace GFx {

class ASString {
public:
    const char* m_data;
    void Append(const char* text, unsigned __int64 length);
};

namespace AS3 {
namespace Instances {
namespace fl {

class Object {
public:
    char m_unknown[0x58];
    bool IsGlobal;
    char m_pad[7];
    unsigned int OptionFlags;
};

class RegExp : public Object {
};

// src: PC_PDB_2019 0x1421a6b40
ASString* fl_RegExp_optionFlagsGet(RegExp* self, ASString* result) {
    char* owner = *(char**)((char*)self + 0x28);
    char* holder = *(char**)(owner + 0x80);
    char* table = *(char**)(holder + 0x10);
    char* data = *(char**)(table + 0x208) + 0x40;
    result->m_data = data;
    ++*(int*)(data + 0x18);

    const char* text = self->IsGlobal ? DAT_142ec1910 : DAT_142c4bb83;
    result->Append(text, strlen(text));

    text = (self->OptionFlags & 1) ? DAT_142dd7fec : DAT_142c4bb83;
    result->Append(text, strlen(text));

    unsigned char low = (unsigned char)(self->OptionFlags >> 1);
    text = (low & 1) ? DAT_142ce3220 : DAT_142c4bb83;
    result->Append(text, strlen(text));

    low = (unsigned char)(self->OptionFlags >> 2);
    text = (low & 1) ? DAT_142ce0210 : DAT_142c4bb83;
    result->Append(text, strlen(text));

    low = (unsigned char)(self->OptionFlags >> 3);
    text = (low & 1) ? DAT_142c7b718 : DAT_142c4bb83;
    result->Append(text, strlen(text));

    return result;
}

}}}}}
}   // namespace f4m_1421a6b40

// @f4 0x1421a6c80
// Scaleform::GFx::AS3::Instances::fl::Domain::parentDomainGet   as3_obj_domain.cpp:76
namespace f4m_1421a6c90 {
namespace Scaleform {

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() : pV(0) {}
    explicit Pickable(T* p) : pV(p) {}
};

namespace GFx {
namespace AS3 {

class VMAppDomain;

template <int Stat>
class RefCountBaseGC {
public:
    void* vftable;
    uint64_t pad08[3];
    mutable uint32_t RefCount;

    void Release() const {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

template <typename T>
class SPtr {
public:
    T* pObject;

    SPtr<T>& SetPtr(T* p);

    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    SPtr<T>& operator=(T* p) {
        if (pObject != p) {
            Release();
            pObject = p;
        }
        return *this;
    }

    SPtr<T>& Pick(Pickable<T> p) {
        if (p.pV != pObject) {
            Release();
            pObject = p.pV;
        }
        return *this;
    }
};

namespace Instances {
namespace fl {
class Domain;
}
}

namespace InstanceTraits {
namespace fl {
class Domain {
public:
    static Pickable<Instances::fl::Domain> MakeInstance(Domain& t);
};
}
}

namespace Instances {
namespace fl {

class Domain : public RefCountBaseGC<328> {
public:
    InstanceTraits::fl::Domain* pTraits;
    uint64_t pad30[2];
    SPtr<VMAppDomain> VMDomain;

    void parentDomainGet(SPtr<Domain>& result);
};

}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

Scaleform::GFx::AS3::VMAppDomain* AS3_VMAppDomain_GetParent(Scaleform::GFx::AS3::VMAppDomain* domain);

// src: PC_PDB_2019 0x1421a6c90
void Scaleform::GFx::AS3::Instances::fl::Domain::parentDomainGet(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Domain>& result) {
    VMAppDomain* parent = AS3_VMAppDomain_GetParent(VMDomain.pObject);
    if (!parent) {
        result = 0;
        return;
    }

    result.Pick(InstanceTraits::fl::Domain::MakeInstance(*pTraits));
    result.pObject->VMDomain.SetPtr(parent);
}
}   // namespace f4m_1421a6c90

// @f4 0x1421a6ec0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::parseInt   as3_obj_global.cpp:632
namespace f4m_1421a6ed0 {
namespace Scaleform { namespace GFx {

// Reference counted string node behind ASString. // src: PDB 1.10.155
class ASStringNode
{
public:
    const char* pData;          // 0x00
    void* pManager;             // 0x08
    ASStringNode* pLower;       // 0x10
    unsigned int RefCount;      // 0x18
    unsigned int HashFlags;     // 0x1c
    unsigned int Size;          // 0x20

    void ReleaseNode();
};

// Constant string node holder. // src: PDB 1.10.155
class ASStringNodeHolder
{
public:
    ASStringNode* pNode;
};

// 8 byte string handle. // src: PDB 1.10.155
class ASString
{
public:
    ASStringNode* pNode;
};

namespace NumberUtil {
    double POSITIVE_INFINITY();
    double StringToInt(const char* pstr, unsigned long size, long radix, unsigned long* pOffset);
}

namespace AS3 {

// Outcome of a value conversion. // src: PDB 1.10.155
class CheckResult
{
public:
    bool Result;

    CheckResult() : Result(false) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
};

class VM;
class Traits;

// 65 builtin strings, index 16 holds the empty string. // src: PDB 1.10.155
class StringManager
{
public:
    ASStringNodeHolder Builtins[65];
};

// Script virtual machine. // src: PDB 1.10.155
class VM
{
public:
    void* __vftable;                        // 0x00
    bool Initialized;                       // 0x08
    bool InDestructor;                      // 0x09
    bool LoadingAbcFile;                    // 0x0a
    char gap_0b[5];
    StringManager* StringManagerRef;        // 0x10
};

// Traits every object points at, pVM sits at 0x80. // src: reasoned
class Traits
{
public:
    char gap_00[0x80];
    VM* pVM;                                // 0x80
};

template<class T>
class SPtr
{
public:
    T* pObject;
};

// AS3 value: 32 bytes, type tag, weak reference and the payload. // src: PDB 1.10.155
class Value
{
public:
    union Extra
    {
        void* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        int VInt;
        unsigned int VUInt;
        void* VObject;
        Scaleform::GFx::ASStringNode* VStr;
    };

    union V2U
    {
        void* VObject;
        const void* pTraits;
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

    unsigned int Flags;     // 0x00
    Extra Bonus;            // 0x08
    VU value;               // 0x10

    Value();
    Value(double number);

    CheckResult Convert2String(Scaleform::GFx::ASString& str) const;
    CheckResult Convert2Int32(long& value) const;
    void Assign(const Value& other);
};

// Value::ReleaseWeakRef // src: PC_PDB_2019 0x1420c6b30
void AS3_Value_ReleaseWeakRef(Value* pValue);

// Value::ReleaseInternal // src: PC_PDB_2019 0x1420c6890
void AS3_Value_ReleaseInternal(Value* pValue);

inline Value::Value() : Flags(0)
{
    Bonus.pWeakProxy = nullptr;
    value.VS._1.VObject = nullptr;
    value.VS._2.VObject = nullptr;
}

inline Value::Value(double number) : Flags(4)
{
    Bonus.pWeakProxy = nullptr;
    value.VNumber = number;
}

namespace Instances { namespace fl {

// The ActionScript global object. // src: PDB 1.10.155
class GlobalObjectCPP
{
public:
    char gap_00[0x28];
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Traits> pTraits;   // 0x28

    void parseInt(Value& result, unsigned int argc, Value const* const argv);
};

}}

}}}

// src: PC_PDB_2019 0x1421a6ed0
void Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::parseInt(
    Scaleform::GFx::AS3::Value& result, unsigned int argc,
    Scaleform::GFx::AS3::Value const* const argv)
{
    unsigned long offset;
    ASString str;
    str.pNode = this->pTraits.pObject->pVM->StringManagerRef->Builtins[16].pNode;
    ++str.pNode->RefCount;

    if (argc < 1 || argv->Convert2String(str).Result)
    {
        long radix = 0;
        unsigned int size = str.pNode->Size;
        offset = 0;

        if (size == 0)
        {
            Value number(NumberUtil::POSITIVE_INFINITY());
            result.Assign(number);

            int flags = number.Flags;
            if ((flags & 0x1f) > 9)
            {
                if ((unsigned char)((unsigned int)flags >> 9) & 1)
                    AS3_Value_ReleaseWeakRef(&number);
                else
                    AS3_Value_ReleaseInternal(&number);
            }
        }
        else if (argc < 2 || argv[1].Convert2Int32(radix).Result)
        {
            const char* pText = str.pNode->pData;
            Value number(NumberUtil::StringToInt(pText, size, radix, &offset));
            result.Assign(number);

            int flags = number.Flags;
            if ((flags & 0x1f) > 9)
            {
                if ((unsigned char)((unsigned int)flags >> 9) & 1)
                    AS3_Value_ReleaseWeakRef(&number);
                else
                    AS3_Value_ReleaseInternal(&number);
            }
        }
    }

    Scaleform::GFx::ASStringNode* pNode = str.pNode;
    if (--pNode->RefCount == 0)
        pNode->ReleaseNode();
}
}   // namespace f4m_1421a6ed0

// @f4 0x1421a70e0
// Scaleform::GFx::AS3::Instances::fl::XML::prototypeGet   as3_obj_xml.cpp:3478
namespace f4m_1421a70f0 {
struct VTab
{
    char gap[0x60];
    void* slot12;
};

struct InstanceTraits
{
    virtual void* v0() = 0;
    virtual void* v1() = 0;
    virtual void* v2() = 0;
    virtual void* v3() = 0;
    virtual void* v4() = 0;
    virtual void* v5() = 0;
    virtual void* v6() = 0;
    virtual void* v7() = 0;
    virtual void* v8() = 0;
    virtual void* v9() = 0;
    virtual void* v10() = 0;
    virtual void* v11() = 0;
    virtual void* getClassTraits() = 0;
};

struct TraitsWithIT
{
    char gap[0x38];
    InstanceTraits* it;
};

struct OuterWithTraits
{
    char gap[0x80];
    TraitsWithIT* traits;
};

struct Traits
{
    char gap[0xc8];
    Traits* allocatedTraits;
};

struct XMLList
{
    void* vptr;
    char gap1[0x18];
    int refcount;
    char gap2[0x1c];
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* f68;
};

struct SPtr
{
    XMLList* pObject;
};

struct XML
{
    char gap[0x28];
    OuterWithTraits* outer;
    void prototypeGet(SPtr& result);
};

extern "C" void* AS3_Traits_Alloc(void* traits);
extern "C" void AS3_Instance_ctor(void* object, void* traits);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* object);
extern "C" char DAT_142ec25a0;

inline XMLList* createList(Traits* traits)
{
    XMLList* p = (XMLList*)AS3_Traits_Alloc(traits);
    if (p)
    {
        AS3_Instance_ctor(p, traits);
        p->vptr = &DAT_142ec25a0;
        p->f40 = 0;
        p->f48 = 0;
        p->f50 = 0;
        p->f58 = 0;
        p->f60 = 0;
        p->f68 = 0;
        return p;
    }
    return p;
}

// src: PC_PDB_2019 0x1421a70f0
void XML::prototypeGet(SPtr& result)
{
    InstanceTraits* it = outer->traits->it;
    Traits* source = (Traits*)it->getClassTraits();
    Traits* traits = source->allocatedTraits;
    XMLList* created = createList(traits);
    XMLList* old = result.pObject;
    if (created != old)
    {
        if (old)
        {
            if ((unsigned __int64)old & 1)
                result.pObject = (XMLList*)((char*)old - 1);
            else
            {
                int refs = old->refcount;
                if (refs & 0x3fffff)
                {
                    old->refcount = refs - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(old);
                }
            }
        }
        result.pObject = created;
    }
}
}   // namespace f4m_1421a70f0

// @f4 0x1421a71b0
// Scaleform::GFx::AS3::Instances::fl::XMLList::prototypeGet   as3_obj_xmllist.cpp:129
namespace f4m_1421a71c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    void* traits;
    uint8_t pad30[0x10];
    void* TargetObject;
    Object2* TargetProperty;
    void* TargetNamespace;
};

struct Object2
{
    uint8_t pad0[0x18];
    int refCount;
};

struct Object3
{
    void* vtable;
    uint8_t pad8[0x38];
    void* TargetObject;
    Object4* TargetProperty;
    void* TargetNamespace;
    void* m58;
    void* m60;
    void* m68;
};

struct Object4
{
    uint8_t pad0[0x18];
    int refCount;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    uint8_t pad0[0x20];
    int refCount;
};

extern unsigned char DAT_142ec25a0[];
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void GFx_ASStringNode_ReleaseNode(void*);
Object3* AS3_Traits_Alloc(void*);
void AS3_Instance_ctor(Object3*, void*);
void* AS3_SPtr_SetPtr_4(void*, void*);
void* AS3_SPtr_SetPtr_3(void*, void*);

void fl_XMLList_prototypeGet(Object* apArg1, Object5* apArg2)
{
    void* traits = apArg1->traits;
    Object5* resultHolder = apArg2;
    void* targetNamespace = apArg1->TargetNamespace;
    Object3* result;

    if (targetNamespace != 0 && apArg1->TargetObject != 0 && apArg1->TargetProperty != 0)
    {
        Object2* targetProperty = apArg1->TargetProperty;
        ++targetProperty->refCount;
        void* targetObject = apArg1->TargetObject;
        result = AS3_Traits_Alloc(traits);
        if (result != 0)
        {
            AS3_Instance_ctor(result, traits);
            result->vtable = DAT_142ec25a0;
            result->TargetObject = 0;
            result->TargetProperty = 0;
            result->TargetNamespace = 0;
            result->m58 = 0;
            result->m60 = 0;
            result->m68 = 0;
        }
        else
        {
            result = 0;
        }
        AS3_SPtr_SetPtr_4(&result->TargetObject, targetObject);
        Object4* oldProperty = result->TargetProperty;
        if (oldProperty != 0)
        {
            if (--oldProperty->refCount == 0)
            {
                GFx_ASStringNode_ReleaseNode(oldProperty);
            }
        }
        result->TargetProperty = (Object4*)targetProperty;
        ++targetProperty->refCount;
        AS3_SPtr_SetPtr_3(&result->TargetNamespace, targetNamespace);
        if (--targetProperty->refCount == 0)
        {
            GFx_ASStringNode_ReleaseNode(targetProperty);
        }
    }
    else
    {
        result = AS3_Traits_Alloc(traits);
        if (result != 0)
        {
            AS3_Instance_ctor(result, traits);
            result->vtable = DAT_142ec25a0;
            result->TargetObject = 0;
            result->TargetProperty = 0;
            result->TargetNamespace = 0;
            result->m58 = 0;
            result->m60 = 0;
            result->m68 = 0;
        }
        else
        {
            result = 0;
        }
    }

    Object6* oldValue = resultHolder->m0;
    if (result != (Object3*)oldValue)
    {
        if (oldValue == 0)
        {
            resultHolder->m0 = (Object6*)result;
            return;
        }
        if (!(((uintptr_t)oldValue & 1) == 0)) {
            resultHolder->m0 = (Object6*)((uint8_t*)oldValue - 1);
        } else {
            if ((oldValue->refCount & 0x3fffff) != 0)
            {
                --oldValue->refCount;
                AS3_RefCountBaseGC_ReleaseInternal(oldValue);
            }
        }
        resultHolder->m0 = (Object6*)result;
    }
}
}   // namespace f4m_1421a71c0

// @f4 0x1421a7de0
// Scaleform::GFx::AS3::Instances::fl::RegExp::sourceGet   as3_obj_regexp.cpp:76
namespace f4m_1421a7df0 {
struct Counted_1421a7df0
{
    char pad00[0x18];
    int32_t refCount;               // 0x18
};

struct Buffer_1421a7df0
{
    uint64_t length;                // 0x00 (top bit is a flag)
    uint32_t pad08;
    char data[1];                   // 0x0c
};

struct Pool_1421a7df0
{
    char pad00[0x208];
    void* strings;                  // 0x208
};

struct Level2_1421a7df0
{
    char pad00[0x10];
    Pool_1421a7df0* pool;           // 0x10
};

struct Level1_1421a7df0
{
    char pad00[0x80];
    Level2_1421a7df0* inner;        // 0x80
};

struct Owner_1421a7df0
{
    char pad00[0x28];
    Level1_1421a7df0* context;      // 0x28
    char pad30[0x20];
    uint64_t pattern;               // 0x50 (tagged String data)
};

Counted_1421a7df0* GFx_ASStringManager_CreateStringNode(void* strings, const char* data, uint64_t length);
void GFx_ASStringNode_ReleaseNode(Counted_1421a7df0* object);

void fl_RegExp_sourceGet(Owner_1421a7df0* self, Counted_1421a7df0** dst)
{
    void* strings = self->context->inner->pool->strings;
    Buffer_1421a7df0* buf = (Buffer_1421a7df0*)(self->pattern & ~3ull);
    Counted_1421a7df0* created = GFx_ASStringManager_CreateStringNode(strings, buf->data, buf->length & 0x7fffffffffffffffull);
    created->refCount += 2;
    Counted_1421a7df0* old = *dst;
    if (--old->refCount == 0)
        GFx_ASStringNode_ReleaseNode(old);
    *dst = created;
    if (--created->refCount == 0)
        GFx_ASStringNode_ReleaseNode(created);
}
}   // namespace f4m_1421a7df0

// @f4 0x1421a81b0
// Scaleform::GFx::AS3::Instances::fl::RegExp::toStringProto   as3_obj_regexp.cpp:361
namespace f4m_1421a81c0 {
struct RefCounted_1421a64f0;

struct RefCounted_1421a81c0 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint32_t refCount;           
};

struct SourceObject_1421a81c0 {
    uint64_t unk00;              
    uint64_t unk08;              
    void* unk10;                 
};

void* fl_RegExp_ToString(void* source, RefCounted_1421a81c0** out);
void AS3_Value_Assign(void* context, void* value);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421a64f0*);

void fl_RegExp_toStringProto(void* arg1, void* arg2, SourceObject_1421a81c0* source, void* context)
{
    RefCounted_1421a81c0* local;
    void* value = fl_RegExp_ToString(source->unk10, &local);
    AS3_Value_Assign(context, value);
    RefCounted_1421a81c0* object = local;
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421a64f0*)object);
}
}   // namespace f4m_1421a81c0

// @f4 0x142b160e0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b160f0 {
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
}   // namespace f4m_142b160f0

// @f4 0x142b19150
// `dynamic initializer for 'Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::Numbers''   as3_obj_global.cpp:1047
namespace f4m_142b19160 {
extern double DAT_14386c530;
extern double DAT_14386c538;
extern double DAT_14386c540;
extern double DAT_14386c548;
extern double DAT_14386c550;
extern double DAT_142c5ac18;
extern double DAT_142d264d8;
double GFx_NumberUtil_NaN();
double GFx_NumberUtil_NEGATIVE_INFINITY();
double GFx_NumberUtil_POSITIVE_INFINITY();

// Initializes the five constants at 0x14386c530.
void init_Numbers()
{
    DAT_14386c530 = GFx_NumberUtil_NaN();
    DAT_14386c538 = GFx_NumberUtil_NEGATIVE_INFINITY();
    DAT_14386c540 = GFx_NumberUtil_POSITIVE_INFINITY();
    DAT_14386c548 = DAT_142c5ac18;
    DAT_14386c550 = DAT_142d264d8;
}
}   // namespace f4m_142b19160

// @f4 0x142b191a0
// `dynamic initializer for 'Scaleform::GFx::AS3::InstanceTraits::Function::f''   as3_obj_function.cpp:828
namespace f4m_142b191b0 {
extern const char* GFx_AS3_NS_AS3;
extern const void* DAT_1438683c8;
extern const void* DAT_1438683c0;

extern "C" void AS3_ThunkFunc0_Func_7();
extern "C" void Instances_FunctionBase_call();

struct FunctionThunkInfo {
    typedef void (*TThunkFunc)(const FunctionThunkInfo&, void*&, const void*&, void*&, unsigned int, const void*);
    TThunkFunc Method;
    const void* const* ArgType;
    const char* Name;
    const char* NamespaceName;
    uint64_t Flags;
    const void* DefArgValue;
};

extern FunctionThunkInfo InstanceTraits_Function_f[3];

// src: PC_PDB_2019 0x142b191b0
void init_f()
{
    InstanceTraits_Function_f[0].NamespaceName = GFx_AS3_NS_AS3;
    memset(&InstanceTraits_Function_f[0].DefArgValue, 0, sizeof(InstanceTraits_Function_f[0].DefArgValue));

    InstanceTraits_Function_f[1].Method = reinterpret_cast<FunctionThunkInfo::TThunkFunc>(&Instances_FunctionBase_call);
    InstanceTraits_Function_f[1].ArgType = &DAT_1438683c0;
    InstanceTraits_Function_f[1].Name = "call";
    InstanceTraits_Function_f[1].NamespaceName = GFx_AS3_NS_AS3;
    InstanceTraits_Function_f[1].Flags = 0x3ffe00;
    memset(&InstanceTraits_Function_f[1].DefArgValue, 0, sizeof(InstanceTraits_Function_f[1].DefArgValue));

    InstanceTraits_Function_f[2].Method = reinterpret_cast<FunctionThunkInfo::TThunkFunc>(&AS3_ThunkFunc0_Func_7);
    InstanceTraits_Function_f[2].ArgType = &DAT_1438683c8;
    InstanceTraits_Function_f[2].Name = "length";
    InstanceTraits_Function_f[2].NamespaceName = 0;
    InstanceTraits_Function_f[2].Flags = 0x10;
    memset(&InstanceTraits_Function_f[2].DefArgValue, 0, sizeof(InstanceTraits_Function_f[2].DefArgValue));
}
}   // namespace f4m_142b191b0

// @f4 0x142b19250
// `dynamic initializer for 'Scaleform::GFx::AS3::InstanceTraits::MethodInd::f''   as3_obj_function.cpp:646
namespace f4m_142b19260 {
extern const char* GFx_AS3_NS_AS3;
extern const void* DAT_1438682a0;
extern const void* DAT_1438682a8;

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class Value;
struct TypeInfo;

struct ThunkInfo {
    typedef void (*TThunkFunc)(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
    TThunkFunc Method;
    const TypeInfo* const* ArgType;
    const char* Name;
    const char* NamespaceName;
    uint64_t Flags;
    const Value* DefArgValue;
};

namespace Instances {
class FunctionBase {
public:
    static void call(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};
}

namespace InstanceTraits {
class MethodInd {
public:
    static void lengthGet(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern Scaleform::GFx::AS3::ThunkInfo InstanceTraits_MethodInd_f[3];

void init_f_2()
{
    using namespace Scaleform::GFx::AS3;
    InstanceTraits_MethodInd_f[0].NamespaceName = GFx_AS3_NS_AS3;
    memset(&InstanceTraits_MethodInd_f[0].DefArgValue, 0, sizeof(InstanceTraits_MethodInd_f[0].DefArgValue));

    InstanceTraits_MethodInd_f[1].Method = &Instances::FunctionBase::call;
    InstanceTraits_MethodInd_f[1].ArgType = reinterpret_cast<const TypeInfo* const*>(&DAT_1438682a0);
    InstanceTraits_MethodInd_f[1].Name = "call";
    InstanceTraits_MethodInd_f[1].NamespaceName = GFx_AS3_NS_AS3;
    InstanceTraits_MethodInd_f[1].Flags = 0x3ffe00;
    memset(&InstanceTraits_MethodInd_f[1].DefArgValue, 0, sizeof(InstanceTraits_MethodInd_f[1].DefArgValue));

    InstanceTraits_MethodInd_f[2].Method = &InstanceTraits::MethodInd::lengthGet;
    InstanceTraits_MethodInd_f[2].ArgType = reinterpret_cast<const TypeInfo* const*>(&DAT_1438682a8);
    InstanceTraits_MethodInd_f[2].Name = "length";
    InstanceTraits_MethodInd_f[2].NamespaceName = 0;
    InstanceTraits_MethodInd_f[2].Flags = 0x10;
    memset(&InstanceTraits_MethodInd_f[2].DefArgValue, 0, sizeof(InstanceTraits_MethodInd_f[2].DefArgValue));
}
}   // namespace f4m_142b19260

// @f4 0x142b19300
// `dynamic initializer for 'Scaleform::GFx::AS3::InstanceTraits::Thunk::f''   as3_obj_function.cpp:589
namespace f4m_142b19310 {
extern const char* GFx_AS3_NS_AS3;
extern const void* DAT_143868280;
extern const void* DAT_143868278;

extern "C" void InstanceTraits_Thunk_lengthGet();
extern "C" void Instances_FunctionBase_call();

struct FunctionThunkInfo {
    typedef void (*TThunkFunc)(const FunctionThunkInfo&, void*&, const void*&, void*&, unsigned int, const void*);
    TThunkFunc Method;
    const void* const* ArgType;
    const char* Name;
    const char* NamespaceName;
    uint64_t Flags;
    const void* DefArgValue;
};

extern FunctionThunkInfo InstanceTraits_Thunk_f[3];

// src: PC_PDB_2019 0x142b19310
void init_f_3()
{
    InstanceTraits_Thunk_f[0].NamespaceName = GFx_AS3_NS_AS3;
    memset(&InstanceTraits_Thunk_f[0].DefArgValue, 0, sizeof(InstanceTraits_Thunk_f[0].DefArgValue));

    InstanceTraits_Thunk_f[1].Method = reinterpret_cast<FunctionThunkInfo::TThunkFunc>(&Instances_FunctionBase_call);
    InstanceTraits_Thunk_f[1].ArgType = &DAT_143868278;
    InstanceTraits_Thunk_f[1].Name = "call";
    InstanceTraits_Thunk_f[1].NamespaceName = GFx_AS3_NS_AS3;
    InstanceTraits_Thunk_f[1].Flags = 0x3ffe00;
    memset(&InstanceTraits_Thunk_f[1].DefArgValue, 0, sizeof(InstanceTraits_Thunk_f[1].DefArgValue));

    InstanceTraits_Thunk_f[2].Method = reinterpret_cast<FunctionThunkInfo::TThunkFunc>(&InstanceTraits_Thunk_lengthGet);
    InstanceTraits_Thunk_f[2].ArgType = &DAT_143868280;
    InstanceTraits_Thunk_f[2].Name = "length";
    InstanceTraits_Thunk_f[2].NamespaceName = 0;
    InstanceTraits_Thunk_f[2].Flags = 0x10;
    memset(&InstanceTraits_Thunk_f[2].DefArgValue, 0, sizeof(InstanceTraits_Thunk_f[2].DefArgValue));
}
}   // namespace f4m_142b19310

// @f4 0x142b193b0
// `dynamic initializer for 'Scaleform::GFx::AS3::InstanceTraits::VTableInd::f''   as3_obj_function.cpp:693
namespace f4m_142b193c0 {
extern const char* GFx_AS3_NS_AS3;
extern const void* DAT_143868348;
extern const void* DAT_143868350;

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class Value;
struct TypeInfo;

struct ThunkInfo {
    typedef void (*TThunkFunc)(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
    TThunkFunc Method;
    const TypeInfo* const* ArgType;
    const char* Name;
    const char* NamespaceName;
    uint64_t Flags;
    const Value* DefArgValue;
};

namespace Instances {
class FunctionBase {
public:
    static void call(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};
}

namespace InstanceTraits {
class VTableInd {
public:
    static void lengthGet(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern Scaleform::GFx::AS3::ThunkInfo InstanceTraits_VTableInd_f[3];

// src: PC_PDB_2019 0x142b193c0
void init_f_4()
{
    using namespace Scaleform::GFx::AS3;
    InstanceTraits_VTableInd_f[0].NamespaceName = GFx_AS3_NS_AS3;
    memset(&InstanceTraits_VTableInd_f[0].DefArgValue, 0, sizeof(InstanceTraits_VTableInd_f[0].DefArgValue));

    InstanceTraits_VTableInd_f[1].Method = &Instances::FunctionBase::call;
    InstanceTraits_VTableInd_f[1].ArgType = reinterpret_cast<const TypeInfo* const*>(&DAT_143868348);
    InstanceTraits_VTableInd_f[1].Name = "call";
    InstanceTraits_VTableInd_f[1].NamespaceName = GFx_AS3_NS_AS3;
    InstanceTraits_VTableInd_f[1].Flags = 0x3ffe00;
    memset(&InstanceTraits_VTableInd_f[1].DefArgValue, 0, sizeof(InstanceTraits_VTableInd_f[1].DefArgValue));

    InstanceTraits_VTableInd_f[2].Method = &InstanceTraits::VTableInd::lengthGet;
    InstanceTraits_VTableInd_f[2].ArgType = reinterpret_cast<const TypeInfo* const*>(&DAT_143868350);
    InstanceTraits_VTableInd_f[2].Name = "length";
    InstanceTraits_VTableInd_f[2].NamespaceName = 0;
    InstanceTraits_VTableInd_f[2].Flags = 0x10;
    memset(&InstanceTraits_VTableInd_f[2].DefArgValue, 0, sizeof(InstanceTraits_VTableInd_f[2].DefArgValue));
}
}   // namespace f4m_142b193c0
