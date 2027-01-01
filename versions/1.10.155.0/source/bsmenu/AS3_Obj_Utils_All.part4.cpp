#include "f4_common.h"
#include <new>
#include <cstdint>
#include <string.h>

// @f4 0x14229e110
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::AdjustByteOrder<double>   as3_obj_utils_bytearray.h:140
namespace f4m_14229e120 {
namespace Scaleform { namespace Alg { namespace ByteUtil {
double SwapOrder(double value);
} } }

// Stand-in for the byte-array object: the inherited portion occupies the
// first 64 bytes, and the endian bitfields sit at offset 64.
class ByteOrderHelper {
    unsigned int unk00, unk04, unk08, unk0C;
    unsigned int unk10, unk14, unk18, unk1C;
    unsigned int unk20, unk24, unk28, unk2C;
    unsigned int unk30, unk34, unk38, unk3C;
public:
    unsigned int Encoding : 3;
    unsigned int Endian : 2;
    void fl_utils_ByteArray_AdjustByteOrder(double& v) const;
};

// src: PC_PDB_2019 0x14229e120
void ByteOrderHelper::fl_utils_ByteArray_AdjustByteOrder(double& v) const
{
    // Endian value 1 means native order; anything else needs a byte swap.
    if (Endian != 1)
        v = Scaleform::Alg::ByteUtil::SwapOrder(v);
}
}   // namespace f4m_14229e120

// @f4 0x14229f300
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ByteArray   as3_obj_utils_bytearray.cpp:817
namespace f4m_14229f310 {
extern const unsigned char DAT_142ee1ef0[];

// The traits object is only passed through.
struct Traits_14229f310;

struct ByteArray_14229f310
{
	void* m_vtable;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	unsigned int m_encoding : 3;
	unsigned int m_endian : 2;
	unsigned int m_flagsRest : 27;
	unsigned int Position;
	unsigned int Length;
	unsigned char unk48;
	unsigned char unk49;
	unsigned char unk4a;
	unsigned char unk4b;
	unsigned long long m_word50;
	unsigned long long m_word58;
	unsigned long long m_word60;
};

void fl_Object_ctor_3(ByteArray_14229f310* self, Traits_14229f310* t);

// src: PC_PDB_2019 0x14229f310
void* fl_utils_ByteArray_ctor_5(ByteArray_14229f310* self, Traits_14229f310* t, unsigned int enc)
{
	fl_Object_ctor_3(self, t);
	self->m_vtable = (void*)DAT_142ee1ef0;
	self->m_encoding = enc & 7;
	self->m_endian = 0;
	self->Position = 0;
	self->m_word50 = 0;
	self->m_word58 = 0;
	self->m_word60 = 0;
	return self;
}
}   // namespace f4m_14229f310

// @f4 0x14229f680
// Scaleform::GFx::AS3::ZStream::ZStream   as3_obj_utils_bytearray.cpp:90
namespace f4m_14229f690 {
void inflateInit(void* self, const char* version, size_t size);

struct PluginInfo_14229f690
{
    uint8_t unk00[0x58];
};

PluginInfo_14229f690* AS3_ZStream_ctor(PluginInfo_14229f690* self)
{
    memset(self, 0, 0x58);
    inflateInit(self, "1.2.7", 0x58);
    return self;
}
}   // namespace f4m_14229f690

// @f4 0x1422a0630
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::AS3Constructor   as3_obj_utils_timer.cpp:155
namespace f4m_1422a0640 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x28];
    unsigned char m58;
    uint8_t pad59[0x7];
    uint8_t m60;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

extern "C" void* VM_Error_ctor(void*, int, void*);
extern "C" void AS3_VM_ThrowArgumentError(void*, void*);
extern "C" void AS3_Value_Convert2Int32(void*, void*, void*);
extern "C" void AS3_Value_Convert2Number(void*, void*, void*);
extern "C" void GFx_ASStringNode_ReleaseNode(void*);

void fl_utils_Timer_AS3Constructor(Object* __restrict apArg1, int apArg2, Object4* apArg3)
{
    StackObj20 tmp;
    int tmp2;
    if ((unsigned int)apArg2 < 0x1)
    {
        void* value = apArg1->m28->m80;
        void* error = VM_Error_ctor(&tmp, 0x427, value);
        AS3_VM_ThrowArgumentError(value, error);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    AS3_Value_Convert2Number(apArg3, &tmp2, &apArg1->m60);
    if ((unsigned int)apArg2 >= 2)
    {
        AS3_Value_Convert2Int32(&apArg3->m20, &tmp2, &apArg1->m58);
    }
}
}   // namespace f4m_1422a0640

// @f4 0x1422a0cc0
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::DeleteProperty   as3_obj_utils_dictionary.cpp:324
namespace f4m_1422a0cd0 {
struct Result_1422a0cd0
{
    uint8_t flag;
};

struct Element_1422a0cd0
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

struct List_1422a0cd0
{
    uint64_t unk00;
    int64_t count;
    uint64_t unk10;
    uint64_t unk18;
    Element_1422a0cd0 unk20[1];
};

struct Holder_1422a0cd0
{
    List_1422a0cd0* list;
};

struct Found_1422a0cd0
{
    Holder_1422a0cd0* holder;
    int64_t index;
};

struct Source_1422a0cd0
{
    uint8_t unk00[0x1a8];
    void* checkValue;
};

struct Owner_1422a0cd0
{
    uint8_t unk00[0x80];
    Source_1422a0cd0* source;
};

struct Context_1422a0cd0
{
    uint8_t unk00[0x28];
    Owner_1422a0cd0* owner;
};

bool AS3_Multiname_ContainsNamespace(void* item, void* checkValue);
void fl_utils_Dictionary_FindKey(Context_1422a0cd0* context, Found_1422a0cd0* found, void* item);
void HashSetBase_Iterator_RemoveAlt(Found_1422a0cd0* found, Element_1422a0cd0* element);

Result_1422a0cd0* fl_utils_Dictionary_DeleteProperty(Context_1422a0cd0* context, Result_1422a0cd0* result, void* item)
{
    uint8_t status = 0;
    void* checkValue = context->owner->source->checkValue;
    if (AS3_Multiname_ContainsNamespace(item, checkValue))
    {
        Found_1422a0cd0 found;
        fl_utils_Dictionary_FindKey(context, &found, item);
        Holder_1422a0cd0* holder = found.holder;
        if (holder)
        {
            List_1422a0cd0* list = holder->list;
            if (list)
            {
                int64_t index = found.index;
                if (index <= list->count)
                {
                    Element_1422a0cd0* element = &list->unk20[index];
                    HashSetBase_Iterator_RemoveAlt(&found, element);
                    status = 1;
                }
            }
        }
    }
    result->flag = status;
    return result;
}
}   // namespace f4m_1422a0cd0

// @f4 0x1422a1040
// Scaleform::GFx::AS3::VM::Execute   as3_vm.h:2545
namespace f4m_1422a1050 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

extern "C" void AS3_VM_ExecuteInternalUnsafe(VM* self, Value const& func, Value const& _this, Value& result, unsigned int argc, Value const* argv, bool flag);
extern "C" void AS3_Value_Swap(Value* self, Value& other);
extern "C" void AS3_Value_ReleaseWeakRef(Value* self);
extern "C" void AS3_Value_ReleaseInternal(Value* self);

class Value {
public:
    int Flags;
    unsigned char _pad0[4];
    unsigned long long Bonus;
    unsigned char value[16];

    Value() : Flags(0), Bonus(0) {}
};

class VM {
public:
    void Execute(Value const& func, Value const& _this, Value& result, unsigned int argc, Value const* argv);
};

// src: PC_PDB_2019 0x1422a1050
void VM::Execute(Value const& func, Value const& _this, Value& result, unsigned int argc, Value const* argv)
{
    Value _result;
    AS3_VM_ExecuteInternalUnsafe(this, func, _this, _result, argc, argv, false);
    AS3_Value_Swap(&_result, result);
    if ((_result.Flags & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)_result.Flags >> 9) & 1))
            AS3_Value_ReleaseWeakRef(&_result);
        else
            AS3_Value_ReleaseInternal(&_result);
    }
}

} } }
}   // namespace f4m_1422a1050

// @f4 0x1422a1540
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::FindDynamicSlot   as3_obj_utils_dictionary.cpp:268
namespace f4m_1422a1550 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;

namespace Instances {
namespace fl {
class Namespace;
}
}

class Multiname {
public:
    bool ContainsNamespace(const Instances::fl::Namespace& ns) const;
};

class Value {
public:
    uint32_t Flags;
    uint32_t Pad04;
    void* Bonus;
    uint64_t Data0;
    uint64_t Data1;

    Value() : Flags(0), Bonus(0) {}
    Value(Object* obj);
};

class PropRef {
public:
    union {
        const void* pSI;
        Value* pValue;
        Object* pObject;
    };
    uint64_t SlotIndex;
    Value This;

    PropRef() : pSI(0), SlotIndex(0), This() {}
    PropRef(Object* obj, Value* val)
        : pValue(reinterpret_cast<Value*>(reinterpret_cast<uintptr_t>(val) | 1))
        , This(obj)
    {
    }
};

struct DictionaryEntry {
    uint64_t NextCached;
    uint64_t CachedHash;
    Value First;
    Value Second;
};

struct DictionaryTable {
    uint64_t EntryCount;
    int64_t SizeMask;
    DictionaryEntry Entries[1];
};

struct DictionaryIterator {
    DictionaryTable** pHash;
    int64_t Index;
};

struct VM {
    uint64_t Pad00[53];
    Instances::fl::Namespace* PublicNamespace;

    const Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
};

struct Traits {
    uint64_t Pad00[16];
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

}
}
}

extern void fl_utils_Dictionary_FindKey(const void* dict,
                          Scaleform::GFx::AS3::DictionaryIterator* outIt,
                          const Scaleform::GFx::AS3::Multiname& prop_name);
extern bool AS3_Value_IsValidWeakRef(const Scaleform::GFx::AS3::Value* value);
extern void HashSetBase_Iterator_RemoveAlt(Scaleform::GFx::AS3::DictionaryIterator* it,
                          Scaleform::GFx::AS3::Value* node);
extern void AS3_Value_ctor_2(Scaleform::GFx::AS3::Value* outValue,
                          Scaleform::GFx::AS3::Object* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

inline Value::Value(Object* obj)
{
    AS3_Value_ctor_2(this, obj);
}

namespace Instances {
namespace fl_utils {

class Dictionary {
public:
    uint64_t Pad08;
    uint64_t Pad10;
    uint64_t Pad18;
    uint64_t Pad20;
    Traits* pTraits;
    uint64_t Pad30;
    uint64_t Pad38;
    bool WeakKeys;

    const Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }

    virtual PropRef FindDynamicSlot(const Multiname& prop_name);
};

// src: PC_PDB_2019 0x1422a1550
PropRef Dictionary::FindDynamicSlot(const Multiname& prop_name)
{
    if (prop_name.ContainsNamespace(GetVM().GetPublicNamespace())) {
        DictionaryIterator it;
        fl_utils_Dictionary_FindKey(this, &it, prop_name);

        DictionaryTable** pHash = it.pHash;
        if (pHash && *pHash) {
            int64_t index = it.Index;
            if (index <= (*pHash)->SizeMask) {
                if (!WeakKeys || AS3_Value_IsValidWeakRef(&(*pHash)->Entries[index].First)) {
                    return PropRef(reinterpret_cast<Object*>(this),
                                   &(*pHash)->Entries[index].Second);
                }
                HashSetBase_Iterator_RemoveAlt(&it, &(*pHash)->Entries[index].First);
            }
        }
    }

    return PropRef();
}

}
}
}
}
}
}   // namespace f4m_1422a1550

// @f4 0x1422a1cd0
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::ForEachChild_GC   as3_obj_utils_dictionary.cpp:342
namespace f4m_1422a1ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    unsigned char m48; // +0x48
};

void AS3_Object_ForEachChild_GC(void*, void*, void*);
void GFx_AS3_ForEachChild_GC(void*, int, void*, void*);

void fl_utils_Dictionary_ForEachChild_GC(Object* apArg1, void* apArg2, void* apArg3)
{
    AS3_Object_ForEachChild_GC(apArg1, apArg2, apArg3);
    GFx_AS3_ForEachChild_GC(apArg2, apArg1->m40, &apArg1->m48, apArg3);
}
}   // namespace f4m_1422a1ce0

// @f4 0x1422a2810
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Get   as3_obj_utils_bytearray.cpp:968
namespace f4m_1422a2820 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;
    typedef unsigned short UInt16;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v)
                {
                    const UInt32 newPos = Position + 1;
                    if (newPos >= Data.GetSize())
                        Resize(newPos);
                    else if (newPos >= Length)
                        Length = newPos;
                    Data[Position++] = v;
                }

                void Write(bool v);

                template<typename T>
                void AdjustByteOrder(T& v) const
                {
                    if (Endian != endianLittle)
                        v = Alg::ByteUtil::SwapOrder(v);
                }

                void ThrowEOFError();

                UInt16 ReadU16();

            public:
                void Get(void* dst, UPInt size);

            protected:
                bool Read(void* dst, UInt32 size)
                {
                    if (Position + size > Data.GetSize())
                    {
                        ThrowEOFError();
                        return false;
                    }
                    memcpy(dst, Data.GetDataPtr() + Position, size);
                    Position += size;
                    return true;
                }

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // Copies the first size bytes, independent of the read position.
            // src: PC_PDB_2019 0x1422a2820
            void ByteArray::Get(void* dst, UPInt size)
            {
                Position = 0;
                Read(dst, static_cast<UInt32>(size));
                Position = 0;
            }
        }
    } } }
}
}   // namespace f4m_1422a2820

// @f4 0x1422a2870
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Get   as3_obj_utils_bytearray.cpp:959
namespace f4m_1422a2880 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefCounted_1422a2880
{
    uint8_t unk00[0x18];           
    uint32_t refCount;             
};

struct StackObject_1422a2880
{
    void* unk00;                   
    RefCounted_1422a2880* obj;     
};

struct Outer_1422a2880
{
    uint8_t unk00[0x80];           
    void* unk80;                   
};

struct Container_1422a2880
{
    uint8_t unk00[0x28];           
    Outer_1422a2880* outer;        
    uint8_t unk30[0x18];           
    uint32_t count;                
    uint32_t unk4c;                
    uint8_t* data;                 
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowArgumentError(void* obj, void* value);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

uint8_t fl_utils_ByteArray_Get(Container_1422a2880* container, uint32_t index)
{
    if (index < container->count)
        return container->data[index];

    StackObject_1422a2880 stack;
    Outer_1422a2880* outer = container->outer;
    void* obj = outer->unk80;
    void* value = VM_Error_ctor((FindResult_1422a5590*)&stack, 0x5e4, obj);
    AS3_VM_ThrowArgumentError(obj, value);
    RefCounted_1422a2880* ref = stack.obj;
    if (--ref->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)ref);
    return 0;
}
}   // namespace f4m_1422a2880

// @f4 0x1422a2ba0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::GetDynamicProperty   as3_obj_utils_bytearray.cpp:1028
namespace f4m_1422a2bb0 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    unsigned char pad[0x18];
    unsigned int RefCount;
};

namespace AS3 {

struct AbsoluteIndex
{
    __int64 Index;
};

struct Value
{
    union Extra
    {
        void* pWeakProxy;
    };

    struct VU
    {
        __int64 _0;
        __int64 _1;
    };

    unsigned int Flags;
    unsigned int pad04;
    Extra Bonus;
    VU value;
};

class VM
{
public:
    struct Error
    {
        int ID;
        unsigned int pad04;
        struct
        {
            ASStringNode* pNode;
        } Message;
    };
};

template <typename T>
struct SPtr
{
    T* pObject;
};

struct Traits
{
    unsigned char pad[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_utils {

struct ByteArrayData
{
    unsigned char* Data;
};

class ByteArray
{
public:
    unsigned char pad08[0x20];   // 0x08 (vptr at 0x00)
    SPtr<Traits> pTraits;        // 0x28
    unsigned char pad30[0x10];   // 0x30
    unsigned int EncodingEndian; // 0x40
    unsigned int Position;       // 0x44
    unsigned int Length;         // 0x48
    unsigned int pad4C;          // 0x4C
    ByteArrayData Data;          // 0x50

    // src: PC_PDB_2019 0x1422a2bb0
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
};

}} // Instances::fl_utils

}}} // Scaleform::GFx::AS3

extern "C" Scaleform::GFx::AS3::VM::Error* VM_Error_ctor(Scaleform::GFx::AS3::VM::Error* error, int code, Scaleform::GFx::AS3::VM* vm);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* value);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* value);
extern "C" void AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, Scaleform::GFx::AS3::VM::Error* error);
extern "C" void GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* node);

// src: PC_PDB_2019 0x1422a2bb0
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::GetDynamicProperty(Scaleform::GFx::AS3::AbsoluteIndex ind, Scaleform::GFx::AS3::Value& value)
{
    signed char v4;
    Scaleform::GFx::AS3::VM* pVM;
    Scaleform::GFx::AS3::VM::Error v9;

    if ((unsigned int)ind.Index < this->Length)
    {
        v4 = (signed char)this->Data.Data[(unsigned int)ind.Index];
    }
    else
    {
        pVM = this->pTraits.pObject->pVM;
        AS3_VM_ThrowArgumentError(pVM, VM_Error_ctor(&v9, 1508, pVM));
        Scaleform::GFx::ASStringNode* pNode = v9.Message.pNode;
        if (--pNode->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(pNode);
        v4 = 0;
    }

    if ((int)(value.Flags & 0x1Fu) > 9)
    {
        unsigned char weakFlags = (unsigned char)(value.Flags >> 9);
        if ((weakFlags & 1) != 0)
            AS3_Value_ReleaseWeakRef(&value);
        else
            AS3_Value_ReleaseInternal(&value);
    }

    value.Flags &= 0xFFFFFFE2u;
    value.Flags |= 2u;
    v9.ID = (signed char)v4;
    value.value = *(Scaleform::GFx::AS3::Value::VU*)&v9;
}
}   // namespace f4m_1422a2bb0

// @f4 0x1422a2c50
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::GetDynamicProperty   as3_obj_utils_dictionary.cpp:316
namespace f4m_1422a2c60 {
struct Tag {};

struct Object_1422a2c60;
struct Object2_1422a2c60;
struct Object3_1422a2c60;
struct Object4_1422a2c60;

struct Object_1422a2c60
{
    uint8_t pad0[0x48];
    unsigned char m48; 
};

struct Object2_1422a2c60
{
    Object3_1422a2c60* m0; 
};

struct Object3_1422a2c60
{
    uint8_t pad0[0x8];
    void* m8; 
    unsigned char m10; 
};

struct Object4_1422a2c60
{
    void* m0; 
};

void AS3_Value_Assign(void*, void*, void*, Object2_1422a2c60*);

void fl_utils_Dictionary_GetDynamicProperty(Object_1422a2c60* apArg1, int apArg2, void* apArg3, Tag)
{
    Object2_1422a2c60* sub;
    Object2_1422a2c60* value7;
    void* value2;
    void* value3 = apArg3;
    __int64 cur;
    Object4_1422a2c60* cur2;
    sub = (Object2_1422a2c60*)&apArg1->m48;
    value7 = 0;
    if (sub->m0 != 0)
    {
        value2 = &sub->m0->m10;
        value3 = sub->m0->m8;
        cur = 0;
        cur2 = (Object4_1422a2c60*)value2;
        do
        {
            if ((unsigned __int64)cur2->m0 != -2)
            {
                goto L_32;
            }
            cur = cur + 1;
            cur2 = (Object4_1422a2c60*)((uint8_t*)cur2 + 0x50);
        } while (((unsigned __int64)(cur)) <= (unsigned __int64)value3);
        L_32: ;
        value7 = sub;
    }
    AS3_Value_Assign(apArg3, (uint8_t*)value7->m0 + (((((unsigned __int64)(unsigned int)apArg2) * 5) << 4) + 0x40), value3, sub);
}
}   // namespace f4m_1422a2c60

// @f4 0x1422a2df0
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::GetNextDynPropIndex   as3_obj_utils_dictionary.cpp:365
namespace f4m_1422a2e00 {
// src: PC_PDB_2019 0x1422a2e00 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helper names)
namespace Scaleform
{
    template <class T, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class T, class Mapped, class Hasher>
    struct HashNode
    {
        struct NodeHashF;
        struct NodeAltHashF;

        T First;
        Mapped Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty)
    template <class T, class Hasher>
    struct HashsetCachedNodeEntry
    {
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (members, TableType, ConstIterator, Iterator, both Begin, E)
    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        class ConstIterator
        {
        public:
            ConstIterator(const HashSetBase* hash, __int64 index) : pHash(hash), Index(index) {}

            const T* operator->() const { return &pHash->E(Index).Value; }

            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    ++Index;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        ++Index;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            const HashSetBase* GetContainer() const { return pHash; }
            __int64 GetIndex() const { return Index; }

        protected:
            const HashSetBase* pHash;
            __int64 Index;
        };

        class Iterator : public ConstIterator
        {
        public:
            Iterator(const HashSetBase* hash, __int64 index) : ConstIterator(hash, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 index = 0;
            while (index <= pTable->SizeMask && E(index).IsEmpty())
            {
                ++index;
            }
            return Iterator(this, index);
        }

        ConstIterator Begin() const { return const_cast<HashSetBase*>(this)->Begin(); }

        const Element& E(unsigned __int64 index) const { return reinterpret_cast<const Element*>(pTable + 1)[index]; }

        TableType* pTable;
    };

    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, Element>
    {
    };

    // src: PDB 1.10.155 (member, Begin)
    template <class T, class Mapped, class Hasher, class Allocation, class Node, class Element, class Storage>
    class Hash
    {
    public:
        typedef typename Storage::ConstIterator ConstIterator;

        ConstIterator Begin() const { return mHash.Begin(); }

        Storage mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Mapped, class Hasher, int Id, class Node, class Element>
    class HashLH
        : public Hash<T, Mapped, Hasher, AllocatorLH<T, Id>, Node, Element,
                      HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF,
                              AllocatorLH<T, Id>, Element> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            class GlobalSlotIndex;

            // src: PDB 1.10.155 (member, constructors, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 index) : Index(index) {}
                explicit AbsoluteIndex(GlobalSlotIndex index);

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

                __int64 Index;
            };

            // src: PDB 1.10.155 (member, constructors, IsValid, Get)
            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long index) : Index(index) {}
                explicit GlobalSlotIndex(AbsoluteIndex index) : Index(index.Get() + 1) {}

                bool IsValid() const { return Index != 0; }
                unsigned long Get() const { return Index; }

                unsigned long Index;
            };

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex index) : Index(index.Get() - 1) {}

            // src: PDB 1.10.155 (size, IsValidWeakRef)
            class Value
            {
            public:
                struct HashFunctor;

                bool IsValidWeakRef() const;

                uint8_t unknown000[0x20];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (size; the AS3::Object virtual this class overrides)
                    class Object
                    {
                    public:
                        virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;

                        uint8_t unknown008[0x38];
                    };
                }

                namespace fl_utils
                {
                    // src: PDB 1.10.155 (base, members)
                    class Dictionary : public fl::Object
                    {
                    public:
                        virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;

                        bool WeakKeys;
                        HashLH<Value, Value, Value::HashFunctor, 2, HashNode<Value, Value, Value::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<Value, Value, Value::HashFunctor>,
                                                      HashNode<Value, Value, Value::HashFunctor>::NodeHashF> >
                            ValueH;
                    };

                    GlobalSlotIndex Dictionary::GetNextDynPropIndex(GlobalSlotIndex ind) const
                    {
                        HashLH<Value, Value, Value::HashFunctor, 2, HashNode<Value, Value, Value::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<Value, Value, Value::HashFunctor>,
                                                      HashNode<Value, Value, Value::HashFunctor>::NodeHashF> >::
                            ConstIterator first = ValueH.Begin();
                        HashLH<Value, Value, Value::HashFunctor, 2, HashNode<Value, Value, Value::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<Value, Value, Value::HashFunctor>,
                                                      HashNode<Value, Value, Value::HashFunctor>::NodeHashF> >::
                            ConstIterator it(first.GetContainer(),
                                             ind.IsValid() ? static_cast<__int64>(AbsoluteIndex(ind).Get()) : -1);

                        if (!it.IsEnd())
                        {
                            for (++it; !it.IsEnd(); ++it)
                            {
                                if (!WeakKeys || it->First.IsValidWeakRef())
                                {
                                    return GlobalSlotIndex(AbsoluteIndex(it.GetIndex()));
                                }
                            }
                        }

                        return GlobalSlotIndex(0);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422a2e00

// @f4 0x1422a3170
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::GetNextPropertyName   as3_obj_utils_dictionary.cpp:349
namespace f4m_1422a3180 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class GlobalSlotIndex
{
public:
    unsigned long Index;

    bool IsValid() const { return Index != 0; }
    unsigned long Get() const { return Index; }
};

class Value
{
public:
    void Assign(const Value& other);
    bool MakeStrongRef();

private:
    unsigned long Flags;
    unsigned long FlagsPad;
    uint64_t Bonus;
    uint64_t ValueLow;
    uint64_t ValueHigh;
};

struct HashNode
{
    Value First;
    Value Second;
};

struct HashsetCachedNodeEntry
{
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;

    bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct HashLH
{
    TableType* pTable;

    HashsetCachedNodeEntry& E(uint64_t index) const
    {
        return ((HashsetCachedNodeEntry*)(pTable + 1))[index];
    }

    struct ConstIterator
    {
        const HashLH* pHash;
        uint64_t Index;

        ConstIterator(const HashLH* hash, uint64_t idx) : pHash(hash), Index(idx) {}

        const HashNode& operator*() const
        {
            return pHash->E(Index).Value;
        }

        const HashNode* operator->() const
        {
            return &pHash->E(Index).Value;
        }
    };

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        uint64_t idx = 0;
        while (idx <= pTable->SizeMask && E(idx).IsEmpty())
            ++idx;
        return ConstIterator(this, idx);
    }
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    virtual ~Object();

private:
    uint64_t RefCount;
    uint64_t TraitsPtr;
    uint64_t DynAttrsPtr;
    uint64_t Unused0;
    uint64_t Unused1;
    uint64_t Unused2;
    uint64_t Unused3;
};
} // namespace fl

namespace fl_utils
{
class Dictionary : public fl::Object
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

private:
    bool WeakKeys;
    HashLH ValueH;
};
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422a3180
void Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (!ind.IsValid())
        return;

    Scaleform::GFx::AS3::HashLH::ConstIterator it = ValueH.Begin();
    it.Index = ind.Get() - 1;
    name.Assign(it->First);
    if (WeakKeys)
        name.MakeStrongRef();
}
}   // namespace f4m_1422a3180

// @f4 0x1422a3680
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::GetProperty   as3_obj_utils_dictionary.cpp:293
namespace f4m_1422a3690 {
struct Context_1422a0cd0;
struct Element_1422a0cd0;
struct Found_1422a0cd0;

struct Inner_1422a3690
{
    uint8_t unk00[0x1a8];       
    void* unk1a8;               
};

struct Holder_1422a3690
{
    uint8_t unk00[0x80];        
    Inner_1422a3690* unk80;     
};

struct Source_1422a3690
{
    uint8_t unk00[0x28];        
    Holder_1422a3690* unk28;    
    uint8_t unk30[0x10];        
    bool flag40;                
};

struct SubItem_1422a3690
{
    uint8_t unk00[0x30];        
};

struct Item_1422a3690
{
    uint8_t unk00[0x20];        
    SubItem_1422a3690 sub20;    
};

struct ItemArray_1422a3690
{
    uint8_t unk00[0x08];        
    int64_t count;              
    uint8_t unk10[0x10];        
    Item_1422a3690 items[1];    
};

struct Wrapper_1422a3690
{
    ItemArray_1422a3690* array; 
};

struct Bundle_1422a3690
{
    Wrapper_1422a3690* wrapper; 
    int64_t index;              
};

bool AS3_Multiname_ContainsNamespace(void* arg, void* value);
void fl_utils_Dictionary_FindKey(Context_1422a0cd0*,Found_1422a0cd0*,void*);
bool AS3_Value_IsValidWeakRef(Item_1422a3690* item);
void HashSetBase_Iterator_RemoveAlt(Found_1422a0cd0*,Element_1422a0cd0*);
void AS3_Value_Assign(void* arg, SubItem_1422a3690* sub);

bool* fl_utils_Dictionary_GetProperty(Source_1422a3690* source, bool* result, void* arg3, void* arg4)
{
    bool changed = false;
    Holder_1422a3690* holder = source->unk28;
    Inner_1422a3690* inner = holder->unk80;
    void* value = inner->unk1a8;
    if (AS3_Multiname_ContainsNamespace(arg3, value)) {
        Bundle_1422a3690 bundle;
        fl_utils_Dictionary_FindKey((Context_1422a0cd0*)source, (Found_1422a0cd0*)&bundle, arg3);
        Wrapper_1422a3690* wrapper = bundle.wrapper;
        if (wrapper != 0 && wrapper->array != 0) {
            int64_t index = bundle.index;
            if (index <= wrapper->array->count) {
                if (!source->flag40 || AS3_Value_IsValidWeakRef(&wrapper->array->items[index])) {
                    AS3_Value_Assign(arg4, &wrapper->array->items[index].sub20);
                    changed = true;
                } else {
                    HashSetBase_Iterator_RemoveAlt((Found_1422a0cd0*)&bundle, (Element_1422a0cd0*)(&wrapper->array->items[index]));
                }
            }
        }
    }
    *result = changed;
    return result;
}
}   // namespace f4m_1422a3690

// @f4 0x1422a42d0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Read   as3_obj_utils_bytearray.cpp:848
namespace f4m_1422a42e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct CheckResult
{
    bool Result;
};

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
    CheckResult Read(void* dest, unsigned long buff_size);

private:
    char pad00[0x44];
    uint32_t Position;
    uint32_t Length;
    char pad4C[4];
    uint8_t* Data;
    uint64_t DataSize;
};

}
}
}
}
}

extern "C" void fl_utils_ByteArray_ThrowEOFError(void* self);
extern "C" void memcpy_f(void* dest, const void* src, size_t count);

// src: PC_PDB_2019 0x1422a42e0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Read(void* dest, unsigned long buff_size)
{
    CheckResult result;
    uint32_t position = Position;
    uint32_t end = position + buff_size;
    if (end > DataSize)
    {
        fl_utils_ByteArray_ThrowEOFError(this);
        result.Result = false;
        return result;
    }
    memcpy_f(dest, Data + position, buff_size);
    Position += buff_size;
    result.Result = true;
    return result;
}
}   // namespace f4m_1422a42e0

// @f4 0x1422a4350
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ReadS16   as3_obj_utils_bytearray.h:182
namespace f4m_1422a4360 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {
class ByteArray {
public:
    enum EndianType { endianBig = 0, endianLittle = 1 };
    static uint16_t SwapBytes(uint16_t v) { return static_cast<uint16_t>((v << 8) | (v >> 8)); }
protected:
    bool ReadBytes(void* dst, unsigned size) {
        const unsigned newPos = Position + size;
        if (newPos > Length) {
            ThrowEOFError();
            return false;
        }
        memcpy(dst, Data + Position, size);
        Position = newPos;
        return true;
    }
    int16_t ReadS16();
    void ThrowEOFError();
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    unsigned Encoding : 3;   // 40
    unsigned Endian : 2;
    unsigned Position;       // 44
    uint64_t unk48;
    const char* Data;        // 50
    size_t Length;           // 58
};
}}}}}

using namespace Scaleform::GFx::AS3::Instances::fl_utils;

// src: PC_PDB_2019 0x1422a4360
int16_t ByteArray::ReadS16() {
    uint16_t v;
    if (!ReadBytes(&v, sizeof(v)))
        return static_cast<int16_t>(v);
    if (Endian != endianLittle)
        v = SwapBytes(v);
    return static_cast<int16_t>(v);
}
}   // namespace f4m_1422a4360

// @f4 0x1422a43a0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ReadU16   as3_obj_utils_bytearray.cpp:927
namespace f4m_1422a43b0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;
    typedef unsigned short UInt16;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v)
                {
                    const UInt32 newPos = Position + 1;
                    if (newPos >= Data.GetSize())
                        Resize(newPos);
                    else if (newPos >= Length)
                        Length = newPos;
                    Data[Position++] = v;
                }

                void Write(bool v);

                template<typename T>
                void AdjustByteOrder(T& v) const
                {
                    if (Endian != endianLittle)
                        v = Alg::ByteUtil::SwapOrder(v);
                }

                void ThrowEOFError();

                UInt16 ReadU16();

            public:
                void Get(void* dst, UPInt size);

            protected:
                bool Read(void* dst, UInt32 size)
                {
                    if (Position + size > Data.GetSize())
                    {
                        ThrowEOFError();
                        return false;
                    }
                    memcpy(dst, Data.GetDataPtr() + Position, size);
                    Position += size;
                    return true;
                }

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a43b0
            UInt16 ByteArray::ReadU16()
            {
                UInt16 v;
                if (Read(&v, sizeof(v)))
                    AdjustByteOrder(v);
                return v;
            }
        }
    } } }
}
}   // namespace f4m_1422a43b0

// @f4 0x1422a4640
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::SetProperty   as3_obj_utils_bytearray.cpp:990
namespace f4m_1422a4650 {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) throw() : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Multiname;
class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

class Object
{
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
public:
    char pad08[0x38];
};
}
namespace fl_utils {

class ByteArray : public fl::Object
{
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);

protected:
    void Resize(unsigned long newSize);

public:
    uint32_t Encoding;          // 0x40
    uint32_t Position;          // 0x44
    uint32_t Length;            // 0x48
    char pad4c[4];
    unsigned char* Data;        // 0x50
};

// src: PC_PDB_2019 0x1422a4650
CheckResult ByteArray::SetProperty(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind))
    {
        unsigned long v;
        if (!value.Convert2UInt32(v))
            return false;
        unsigned char b = (unsigned char)v;
        unsigned long i = ind;
        if (i >= Length)
            Resize(i + 1);
        Data[i] = b;
        return true;
    }
    return Object::SetProperty(prop_name, value);
}

}}}}}
}   // namespace f4m_1422a4650

// @f4 0x1422a4a60
// Scaleform::Alg::ByteUtil::SwapOrder   sf_alg.h:939
namespace f4m_1422a4a70 {
namespace Scaleform
{
    typedef unsigned __int64 UInt64;

    namespace Alg { namespace ByteUtil
    {
        inline UInt64 SwapOrder(UInt64 v)
        {
            return (v >> 56) |
                   ((v & UInt64(0x00FF000000000000ULL)) >> 40) |
                   ((v & UInt64(0x0000FF0000000000ULL)) >> 24) |
                   ((v & UInt64(0x000000FF00000000ULL)) >> 8) |
                   ((v & UInt64(0x00000000FF000000ULL)) << 8) |
                   ((v & UInt64(0x0000000000FF0000ULL)) << 24) |
                   ((v & UInt64(0x000000000000FF00ULL)) << 40) |
                   (v << 56);
        }

        // src: PC_PDB_2019 0x1422a4a70
        double SwapOrder(double p)
        {
            union
            {
                double d;
                UInt64 v;
            } u;
            u.d = p;
            u.v = SwapOrder(u.v);
            return u.d;
        }
    } }
}
}   // namespace f4m_1422a4a70

// @f4 0x1422a4b00
// Scaleform::Alg::ByteUtil::SwapOrder   sf_alg.h:916
namespace f4m_1422a4b10 {
namespace Scaleform {
namespace Alg {
namespace ByteUtil {

// src: PC_PDB_2019 0x1422a4b10
unsigned __int64 SwapOrder(unsigned __int64 v)
{
    return ((v & 0x00000000000000FFull) << 56) |
           ((v & 0x000000000000FF00ull) << 40) |
           ((v & 0x0000000000FF0000ull) << 24) |
           ((v & 0x00000000FF000000ull) << 8) |
           ((v & 0x000000FF00000000ull) >> 8) |
           ((v & 0x0000FF0000000000ull) >> 24) |
           ((v & 0x00FF000000000000ull) >> 40) |
           ((v & 0xFF00000000000000ull) >> 56);
}

} // namespace ByteUtil
} // namespace Alg
} // namespace Scaleform
}   // namespace f4m_1422a4b10

// @f4 0x1422a4b90
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ThrowEOFError   as3_obj_utils_bytearray.cpp:821
namespace f4m_1422a4ba0 {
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
    void ThrowEOFError();
};

// src: PC_PDB_2019 0x1422a4ba0
void ByteArray::ThrowEOFError()
{
    Value v;
    VM& vm = GetVM();

    vm.Construct("flash.errors.EOFError", vm.GetCurrentAppDomain(), v, 0, 0, true);
    if (!vm.IsException() && !v.IsNullOrUndefined())
        GetVM().Throw(v);
}

}}   // Instances::fl_utils

}}}   // Scaleform::GFx::AS3
}   // namespace f4m_1422a4ba0

// @f4 0x1422a4c60
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ThrowMemoryError   as3_obj_utils_bytearray.cpp:829
namespace f4m_1422a4c70 {
void AS3_Value_ReleaseInternal(void* value) throw();

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
    void Assign(const Value& other) throw();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return Flags & 0x1f; }
    bool IsUndefined() const { return GetKind() == 0; }
    bool IsObjectKind() const { return (unsigned)(GetKind() - 12) <= 3 || GetKind() == 10; }
    bool IsNullObject() const { return IsObjectKind() && pObject == 0; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t Bonus;     // 0x08
    void* pObject;      // 0x10
    uint64_t pad18;

private:
    void ReleaseWeakRef() throw();
};

class VMAppDomain;

namespace Instances { namespace fl_utils { class ByteArray; } }

class VM
{
    friend class Instances::fl_utils::ByteArray;
    bool Construct(const char* className, VMAppDomain& appDomain, Value& result, unsigned argc, const Value* argv, bool extCall) throw();
public:

    char pad00[0xa8];
    bool HandleException;           // 0xa8
    Value ExceptionObj;             // 0xb0
    char pad_d0[0x1a0 - 0xd0];
    VMAppDomain* pCurrentAppDomain; // 0x1a0
};

class TracedObject
{
public:
    char pad00[0x28];
    struct Traits { char pad[0x80]; VM* pVM; }* pTraits;
};

namespace Instances { namespace fl_utils {

class ByteArray : public TracedObject
{
public:
    void ThrowMemoryError();
};

// src: PC_PDB_2019 0x1422a4c70
void ByteArray::ThrowMemoryError()
{
    Value v;
    VM& vm = *pTraits->pVM;
    vm.Construct("flash.errors.MemoryError", *vm.pCurrentAppDomain, v, 0, 0, true);
    if (!vm.HandleException && !v.IsUndefined() && !v.IsNullObject())
    {
        VM& vm2 = *pTraits->pVM;
        vm2.HandleException = true;
        vm2.ExceptionObj.Assign(v);
    }
}

}}

}}}
}   // namespace f4m_1422a4c70

// @f4 0x1422a4d30
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Write   as3_obj_utils_bytearray.cpp:899
namespace f4m_1422a4d40 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                // Grows the buffer with zero bytes if needed; the position stays inside the new length.
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(SInt8 v);

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a4d40
            void ByteArray::Write(SInt8 v)
            {
                const UInt32 newPos = Position + 1;
                if (newPos >= Data.GetSize())
                    Resize(newPos);
                else if (newPos >= Length)
                    Length = newPos;
                Data[Position++] = v;
            }
        }
    } } }
}
}   // namespace f4m_1422a4d40

// @f4 0x1422a4dc0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Write   as3_obj_utils_bytearray.cpp:887
namespace f4m_1422a4dd0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                // Grows the buffer with zero bytes if needed; the position stays inside the new length.
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v);

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a4dd0
            void ByteArray::Write(UInt8 v)
            {
                const UInt32 newPos = Position + 1;
                if (newPos >= Data.GetSize())
                    Resize(newPos);
                else if (newPos >= Length)
                    Length = newPos;
                Data[Position++] = v;
            }
        }
    } } }
}
}   // namespace f4m_1422a4dd0

// @f4 0x1422a4f30
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Write   as3_obj_utils_bytearray.cpp:875
namespace f4m_1422a4f40 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;
    typedef unsigned short UInt16;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v)
                {
                    const UInt32 newPos = Position + 1;
                    if (newPos >= Data.GetSize())
                        Resize(newPos);
                    else if (newPos >= Length)
                        Length = newPos;
                    Data[Position++] = v;
                }

                void Write(bool v);

                template<typename T>
                void AdjustByteOrder(T& v) const
                {
                    if (Endian != endianLittle)
                        v = Alg::ByteUtil::SwapOrder(v);
                }

                void ThrowEOFError();

                UInt16 ReadU16();

            public:
                void Get(void* dst, UPInt size);

            protected:
                bool Read(void* dst, UInt32 size)
                {
                    if (Position + size > Data.GetSize())
                    {
                        ThrowEOFError();
                        return false;
                    }
                    memcpy(dst, Data.GetDataPtr() + Position, size);
                    Position += size;
                    return true;
                }

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a4f40
            void ByteArray::Write(bool v)
            {
                const UInt32 newPos = Position + 1;
                if (newPos >= Data.GetSize())
                    Resize(newPos);
                else if (newPos >= Length)
                    Length = newPos;
                Data[Position++] = v ? 1 : 0;
            }
        }
    } } }
}
}   // namespace f4m_1422a4f40

// @f4 0x1422a4ff0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::clear   as3_obj_utils_bytearray.cpp:280
namespace f4m_1422a5000 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ValueDetail
{
struct Extra { uint64_t data[2]; };
struct VU { uint64_t data[2]; };
}
struct Value
{
    uint64_t Flags;
    ValueDetail::Extra Bonus;
    ValueDetail::VU value;
};
namespace Instances
{
namespace fl
{
struct Object { uint64_t vtable; };
}
namespace fl_utils
{
struct ByteArrayArrayData
{
    uint64_t field50;
    uint64_t Capacity;
    uint64_t Data;
};
struct ByteArray : fl::Object
{
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint32_t EncodingAndEndian;
    uint32_t Position;
    uint32_t Length;
    uint32_t field4c;
    ByteArrayArrayData Data;

    // src: PC_PDB_2019 0x1422a5000
    void clear(Value const& result);
};
}
}
}
}
}

extern "C" void Scaleform_ArrayDataBase_Reserve(void* data, const void* source, size_t count);

void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::clear(Value const& result)
{
    ByteArray* obj = this;
    ByteArrayArrayData* data = &obj->Data;
    if (data->Capacity > 0 && (data->Data & 0xFFFFFFFFFFFFFFFEull) > 0)
        Scaleform_ArrayDataBase_Reserve(data, data, 0);
    data->Capacity = 0;
    obj->Position = 0;
    obj->Length = 0;
}
}   // namespace f4m_1422a5000

// @f4 0x1422a5040
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::compress   as3_obj_utils_bytearray.cpp:289
namespace f4m_1422a5050 {
struct Object_1422a6770;

struct State_1422a5050 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint32_t unk40; 
    uint32_t unk44; 
    uint32_t count; 
    uint32_t unk4c; 
    void* buffer;   
};

struct Allocator_1422a5050 {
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
    virtual void unk60(void* object);
    virtual void unk68();
    virtual void* unk70(void* owner, uint64_t size, uint32_t flags);
};

extern void* Scaleform_Memory_pGlobalHeap;

void compress2(void* destination, uint64_t* size, void* source, uint32_t count, int mode);
void fl_utils_ByteArray_Write(Object_1422a6770*, double*, uint32_t);

void fl_utils_ByteArray_compress(State_1422a5050* state)
{
    if (state->count == 0)
        return;

    uint64_t size = (uint32_t)(((state->count * 3) >> 1) + 0x20);
    void* result = (*reinterpret_cast<Allocator_1422a5050**>(&Scaleform_Memory_pGlobalHeap))->unk70(state, size, 0);

    compress2(result, &size, state->buffer, state->count, 9);

    state->count = 0;
    if (state->unk44 > 0)
        state->unk44 = 0;

    fl_utils_ByteArray_Write(reinterpret_cast<Object_1422a6770*>(state), reinterpret_cast<double*>(result), (uint32_t)size);
    (*reinterpret_cast<Allocator_1422a5050**>(&Scaleform_Memory_pGlobalHeap))->unk60(result);
}
}   // namespace f4m_1422a5050

// @f4 0x1422a5100
// Scaleform::GFx::AS3::Classes::fl_utils::ByteArray::defaultObjectEncodingSet   as3_obj_utils_bytearray.cpp:1168
namespace f4m_1422a5110 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct Inner_1422a5110 {
    uint8_t unk00[0x80];   
    void* item;            
};

struct Context_1422a5110 {
    uint8_t unk00[0x28];       
    Inner_1422a5110* inner;    
    uint8_t unk30[0x20];       
    uint32_t mode;             
};

struct RefCounted_1422a5110 {
    uint8_t unk00[0x18];       
    uint32_t refCount;         
};

struct Local_1422a5110 {
    uint8_t unk00[0x08];            
    RefCounted_1422a5110* object;   
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowRangeError(void* item, void* result);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_ByteArray_defaultObjectEncodingSet(Context_1422a5110* context, void* unused, uint32_t value)
{
    if (value == 0 || value == 3) {
        context->mode = value;
        return;
    }

    Local_1422a5110 local;
    void* item = context->inner->item;
    void* result = VM_Error_ctor((FindResult_1422a5590*)&local, 0x422, item);
    AS3_VM_ThrowRangeError(item, result);
    RefCounted_1422a5110* refObj = local.object;
    if (--refObj->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)refObj);
}
}   // namespace f4m_1422a5110

// @f4 0x1422a51b0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::endianGet   as3_obj_utils_bytearray.cpp:212
namespace f4m_1422a51c0 {
struct ASStringNode
{
    char reserved[0x18];
    int RefCount;
};

struct ASString
{
    ASStringNode* Node;
};

struct EndianManagerHost
{
    char reserved[0x208];
    void* Manager;
    void* GetManager() const { return Manager; }
};

struct EndianVM
{
    char reserved[0x10];
    EndianManagerHost* Host;
};

struct EndianObject
{
    char reserved[0x80];
    EndianVM* VM;
};

struct EndianByteArray
{
    char reserved0[0x28];
    EndianObject* Object;
    char reserved1[0x10];
    unsigned char Flags;
    char reserved2[0x37];
};

extern "C" ASStringNode* GFx_ASStringManager_CreateConstStringNode(void* manager, const char* text, unsigned __int64 length, unsigned __int64 hash);
extern "C" void GFx_ASStringNode_ReleaseNode(ASStringNode* node);

void fl_utils_ByteArray_endianGet(EndianByteArray* self, ASString& result)
{
    ASStringNode* node;
    if (!(self->Flags & 0x18))
        node = GFx_ASStringManager_CreateConstStringNode(self->Object->VM->Host->GetManager(), "bigEndian", 9, 0);
    else
        node = GFx_ASStringManager_CreateConstStringNode(self->Object->VM->Host->GetManager(), "littleEndian", 12, 0);
    node->RefCount += 2;
    ASStringNode* previous = result.Node;
    if (--previous->RefCount == 0)
        GFx_ASStringNode_ReleaseNode(previous);
    result.Node = node;
    if (--node->RefCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
}
}   // namespace f4m_1422a51c0

// @f4 0x1422a5230
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::endianSet   as3_obj_utils_bytearray.cpp:221
namespace f4m_1422a5240 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct StringEntry_1422a5240 {
    const char* name;                              
};

struct EndianHolder_1422a5240 {
    StringEntry_1422a5240* entry;                  
};

struct ErrorSource_1422a5240 {
    uint8_t unk00[0x80];                           
    void* unk80;                                   
};

struct FlagsObject_1422a5240 {
    uint8_t unk00[0x28];                           
    ErrorSource_1422a5240* unk28;                  
    uint8_t unk30[0x10];                           
    uint32_t flags;                                
};

struct RefCounter_1422a5240 {
    uint8_t unk00[0x18];                           
    uint32_t refCount;                             
};

struct LocalState_1422a5240 {
    uint64_t unk00;                                
    RefCounter_1422a5240* unk08;                   
};

extern char DAT_142ec8810[];
extern char DAT_142ec8820[];

extern "C" int strcmp_f(const char* left, const char* right);
void* VM_Error_ctor(FindResult_1422a5590*, uint32_t, void*);
void AS3_VM_ThrowArgumentError(void*, void*);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_ByteArray_endianSet(FlagsObject_1422a5240* object, void* context, EndianHolder_1422a5240* holder)
{
    const char* name = holder->entry->name;

    if (strcmp_f(name, DAT_142ec8810) == 0)
    {
        object->flags &= ~0x18u;
        return;
    }

    if (strcmp_f(name, DAT_142ec8820) == 0)
    {
        object->flags &= ~0x10u;
        object->flags |= 8u;
        return;
    }

    void* source = object->unk28->unk80;
    LocalState_1422a5240 state;
    void* result = VM_Error_ctor(reinterpret_cast<FindResult_1422a5590*>(&state), 0x5e4, source);
    AS3_VM_ThrowArgumentError(source, result);

    RefCounter_1422a5240* counter = state.unk08;
    if (--counter->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefObject_1422a5590*>(counter));
}
}   // namespace f4m_1422a5240

// @f4 0x1422a52d0
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxycallProperty   as3_obj_utils_proxy.cpp:80
namespace f4m_1422a52e0 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct ObjectB_1422a52e0;

struct ObjectA_1422a52e0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    ObjectB_1422a52e0* inner;           
};

struct ObjectB_1422a52e0 {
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
    void* target;                       
};

struct RefCounted_1422a52e0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint32_t refCount;                  
};

struct Handle_1422a52e0 {
    uint64_t unk00;                     
    RefCounted_1422a52e0* object;       
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void* target, void* result);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxycallProperty(ObjectA_1422a52e0* outer)
{
    void* target = outer->inner->target;
    Handle_1422a52e0 handle;
    void* result = VM_Error_ctor((FindResult_1422a5590*)&handle, 0x82a, target);
    AS3_VM_ThrowError(target, result);
    RefCounted_1422a52e0* object = handle.object;
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)object);
}
}   // namespace f4m_1422a52e0

// @f4 0x1422a5320
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxydeleteProperty   as3_obj_utils_proxy.cpp:88
namespace f4m_1422a5330 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct Counted_1422a5330 {
    uint32_t unk00;    
    uint32_t unk04;    
    uint32_t unk08;    
    uint32_t unk0c;    
    uint32_t unk10;    
    uint32_t unk14;    
    uint32_t refCount; 
};

struct Local_1422a5330 {
    void* unk00;                   
    Counted_1422a5330* refObject;  
};

struct Inner_1422a5330 {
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
    void* obj;   
};

struct Outer_1422a5330 {
    void* unk00;            
    void* unk08;            
    void* unk10;            
    void* unk18;            
    void* unk20;            
    Inner_1422a5330* inner; 
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void* obj, void* arg);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxydeleteProperty(Outer_1422a5330* self)
{
    Inner_1422a5330* inner = self->inner;
    Local_1422a5330 local;
    void* obj = inner->obj;
    void* result = VM_Error_ctor((FindResult_1422a5590*)&local, 0x82c, obj);
    AS3_VM_ThrowError(obj, result);
    Counted_1422a5330* counted = local.refObject;
    if (--counted->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)counted);
}
}   // namespace f4m_1422a5330

// @f4 0x1422a5370
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxygetDescendants   as3_obj_utils_proxy.cpp:96
namespace f4m_1422a5380 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefCounted_1422a5380 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    int32_t refCount;    
};

struct Local_1422a5380 {
    uint64_t unk00;                  
    RefCounted_1422a5380* object;    
};

struct Mid_1422a5380 {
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

struct Context_1422a5380 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    Mid_1422a5380* unk28;    
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void* resource, void* value);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxygetDescendants(Context_1422a5380* self)
{
    Local_1422a5380 local;
    void* resource = self->unk28->unk80;
    void* value = VM_Error_ctor((FindResult_1422a5590*)&local, 0x82d, resource);
    AS3_VM_ThrowError(resource, value);
    RefCounted_1422a5380* object = local.object;
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)object);
}
}   // namespace f4m_1422a5380

// @f4 0x1422a53c0
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxygetProperty   as3_obj_utils_proxy.cpp:104
namespace f4m_1422a53d0 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefObj_1422a53d0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint32_t refCount;                 
};

struct Local_1422a53d0 {
    void* unk00;                       
    RefObj_1422a53d0* target;          
};

struct MidObj_1422a53d0 {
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

struct Context_1422a53d0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    MidObj_1422a53d0* unk28;           
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void* node, void* result);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxygetProperty(Context_1422a53d0* context)
{
    void* node = context->unk28->unk80;
    Local_1422a53d0 local;
    void* result = VM_Error_ctor((FindResult_1422a5590*)&local, 0x828, node);
    AS3_VM_ThrowError(node, result);
    RefObj_1422a53d0* target = local.target;
    if (--target->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)target);
}
}   // namespace f4m_1422a53d0

// @f4 0x1422a5410
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxyhasProperty   as3_obj_utils_proxy.cpp:112
namespace f4m_1422a5420 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct TargetObject_1422a5420 {
    uint64_t unk00; 
};

struct MidObject_1422a5420 {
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
    TargetObject_1422a5420* target; 
};

struct OuterObject_1422a5420 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    MidObject_1422a5420* mid; 
};

struct RefCounted_1422a5420 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    int refCount; 
};

struct LocalStruct_1422a5420 {
    uint64_t unk00; 
    RefCounted_1422a5420* object; 
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void*,void*);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxyhasProperty(OuterObject_1422a5420* self)
{
    MidObject_1422a5420* mid = self->mid;
    TargetObject_1422a5420* target = mid->target;
    LocalStruct_1422a5420 local;
    void* value = VM_Error_ctor((FindResult_1422a5590*)&local, 0x82b, (void*)target);
    AS3_VM_ThrowError((void*)target, value);
    RefCounted_1422a5420* object = local.object;
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)object);
}
}   // namespace f4m_1422a5420

// @f4 0x1422a5490
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxynextName   as3_obj_utils_proxy.cpp:127
namespace f4m_1422a54a0 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefCounted_1422a54a0
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    int32_t refCount;           
};

struct Holder_1422a54a0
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
    RefCounted_1422a54a0* unk80; 
};

struct Source_1422a54a0
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    Holder_1422a54a0* unk28;    
};

struct Local_1422a54a0
{
    void* unk00;                        
    RefCounted_1422a54a0* unk08;        
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void*,void*);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxynextName(Source_1422a54a0* self)
{
    Holder_1422a54a0* holder = self->unk28;
    RefCounted_1422a54a0* obj = holder->unk80;

    Local_1422a54a0 local;
    void* value = VM_Error_ctor((FindResult_1422a5590*)&local, 0x83a, (void*)obj);
    AS3_VM_ThrowError((void*)obj, value);

    RefCounted_1422a54a0* released = local.unk08;
    if (--released->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)released);
}
}   // namespace f4m_1422a54a0

// @f4 0x1422a54e0
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxynextNameIndex   as3_obj_utils_proxy.cpp:135
namespace f4m_1422a54f0 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefCounted_1422a54f0 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint32_t refCount;                       
};

struct Local_1422a54f0 {
    uint64_t unk00;                          
    RefCounted_1422a54f0* refObj;            
};

struct Inner_1422a54f0 {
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

struct Outer_1422a54f0 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    uint64_t unk20;                          
    Inner_1422a54f0* inner;                  
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void* object, void* value);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxynextNameIndex(Outer_1422a54f0* self)
{
    Inner_1422a54f0* inner = self->inner;
    Local_1422a54f0 local;
    void* object = inner->unk80;
    void* result = VM_Error_ctor((FindResult_1422a5590*)&local, 0x839, object);
    AS3_VM_ThrowError(object, result);
    RefCounted_1422a54f0* refObj = local.refObj;
    if (--refObj->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)refObj);
}
}   // namespace f4m_1422a54f0

// @f4 0x1422a5530
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxynextValue   as3_obj_utils_proxy.cpp:143
namespace f4m_1422a5540 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefObj_1422a5540 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint32_t refCount;   
};

struct LocalResult_1422a5540 {
    uint64_t unk00;                     
    RefObj_1422a5540* object;           
};

struct Table_1422a5540 {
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
    void* entry;         
};

struct Source_1422a5540 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    Table_1422a5540* table;             
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void* entry, void* result);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxynextValue(Source_1422a5540* source)
{
    Table_1422a5540* table = source->table;
    void* entry = table->entry;

    LocalResult_1422a5540 result;
    void* found = VM_Error_ctor((FindResult_1422a5590*)&result, 0x83b, entry);

    AS3_VM_ThrowError(entry, found);

    RefObj_1422a5540* object = result.object;
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)object);
}
}   // namespace f4m_1422a5540

// @f4 0x1422a5580
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxysetProperty   as3_obj_utils_proxy.cpp:151
namespace f4m_1422a5590 {
struct RefObject_1422a5590
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    uint32_t refCount;               
};

struct Inner_1422a5590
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
    void* unk50;                     
    void* unk58;                     
    void* unk60;                     
    void* unk68;                     
    void* unk70;                     
    void* unk78;                     
    RefObject_1422a5590* target;     
};

struct Outer_1422a5590
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    Inner_1422a5590* inner;          
};

struct FindResult_1422a5590
{
    void* first;                     
    RefObject_1422a5590* second;     
};

void* VM_Error_ctor(FindResult_1422a5590* out, uint32_t id, void* obj);
void AS3_VM_ThrowError(void* first, void* second);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590* obj);

void fl_utils_Proxy_flash_proxysetProperty(Outer_1422a5590* self)
{
    RefObject_1422a5590* target = self->inner->target;
    FindResult_1422a5590 result;
    void* found = VM_Error_ctor(&result, 0x829, target);
    AS3_VM_ThrowError(target, found);
    RefObject_1422a5590* obj = result.second;
    if (--obj->refCount == 0)
        GFx_ASStringNode_ReleaseNode(obj);
}
}   // namespace f4m_1422a5590

// @f4 0x1422a5620
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::objectEncodingGet   as3_obj_utils_bytearray.cpp:249
namespace f4m_1422a5630 {
struct FlagsHolder_1422a5630
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;      
};

void fl_utils_ByteArray_objectEncodingGet(FlagsHolder_1422a5630* holder, int* out)
{
    *out = (int)(holder->flags << 29) >> 29;
}
}   // namespace f4m_1422a5630

// @f4 0x1422a5630
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::objectEncodingSet   as3_obj_utils_bytearray.cpp:255
namespace f4m_1422a5640 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x10];
    int m40;
    void fl_utils_ByteArray_objectEncodingSet(void* apArg2, int apArg3);
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

extern "C" void* VM_Error_ctor(void*, int, void*);
extern "C" void AS3_VM_ThrowRangeError(void*, void*);
extern "C" void GFx_ASStringNode_ReleaseNode(void*);

void Object::fl_utils_ByteArray_objectEncodingSet(void* apArg2, int apArg3)
{
    StackObj20 tmp;
    if (apArg3 != 0 && apArg3 != 3)
    {
        void* value = this->m28->m80;
        AS3_VM_ThrowRangeError(value, VM_Error_ctor(&tmp, 0x422, value));
        Object3* node = tmp.m8;
        if (--node->m18 != 0)
        {
            return;
        }
        GFx_ASStringNode_ReleaseNode(node);
        return;
    }
    (&this->m40)[0] &= -8;
    (&this->m40)[0] |= 7 & apArg3;
}
}   // namespace f4m_1422a5640

// @f4 0x1422a57f0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readDouble   as3_obj_utils_bytearray.cpp:366
namespace f4m_1422a5800 {
namespace Scaleform {
namespace Alg {
namespace ByteUtil {
double SwapOrder(double value);
}
}

namespace GFx {
namespace AS3 {
class CheckResult {
    bool Result;

public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

namespace Instances {
namespace fl_utils {
class ByteArray {
    enum { EndianMask = 0x18, LittleEndian = 0x08 };

    unsigned GetFlags() const
    {
        return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x40);
    }

    unsigned& Position()
    {
        return *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 0x44);
    }

    const unsigned char* GetData() const
    {
        return *reinterpret_cast<unsigned char* const*>(reinterpret_cast<const char*>(this) + 0x50);
    }

    size_t GetSize() const
    {
        return *reinterpret_cast<const size_t*>(reinterpret_cast<const char*>(this) + 0x58);
    }

    CheckResult ReadAtPosition(void* buffer, unsigned long width)
    {
        const unsigned position = Position();
        if (position + width > GetSize()) {
            ThrowEOFError();
            return false;
        }
        memcpy(buffer, GetData() + position, width);
        return true;
    }

protected:
    void ThrowEOFError();

public:
    void readDouble(double& result);
};

// src: PC_PDB_2019 0x1422a5800
void ByteArray::readDouble(double& result)
{
    if (ReadAtPosition(&result, sizeof(result))) {
        const unsigned flags = GetFlags();
        Position() += sizeof(result);
        if ((flags & EndianMask) != LittleEndian)
            result = Alg::ByteUtil::SwapOrder(result);
    }
}
}
}
}
}
}
}   // namespace f4m_1422a5800

// @f4 0x1422a5ac0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readFloat   as3_obj_utils_bytearray.cpp:375
namespace f4m_1422a5ad0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

inline UInt32 SwapBytes(UInt32 number)
{
    return (number >> 24) | ((number & 0x00FF0000) >> 8) | ((number & 0x0000FF00) << 8) | (number << 24);
}

inline float SwapBytes(float number)
{
    union
    {
        float asFloat;
        UInt32 asBits;
    };
    asFloat = number;
    asBits = SwapBytes(asBits);
    return asFloat;
}

class ByteArray
{
public:
    enum { Endian_Big, Endian_Little };

protected:
    void ThrowEOFError();

public:
    // Copies the next bytes of the data; false, with an ActionScript error, when there are not enough.
    bool ReadBytes(void* target, UInt32 size)
    {
        if (position + size > length)
        {
            ThrowEOFError();
            return false;
        }
        memcpy(target, pData + position, size);
        position += size;
        return true;
    }


    void readFloat(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unkBits : 3, endian : 2;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readFloat" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readFloat(double& result)
{
    float number;
    if (ReadBytes(&number, sizeof(number)))
    {
        if (endian != Endian_Little)
            number = SwapBytes(number);
        result = number;
    }
}

}
}
}
}
}
}   // namespace f4m_1422a5ad0

// @f4 0x1422a5b40
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readInt   as3_obj_utils_bytearray.cpp:387
namespace f4m_1422a5b50 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

inline UInt32 SwapBytes(UInt32 number)
{
    return (number >> 24) | ((number & 0x00FF0000) >> 8) | ((number & 0x0000FF00) << 8) | (number << 24);
}

class ByteArray
{
public:
    enum { Endian_Big, Endian_Little };

protected:
    void ThrowEOFError();

public:
    // Copies the next bytes of the data; false, with an ActionScript error, when there are not enough.
    bool ReadBytes(void* target, UInt32 size)
    {
        if (position + size > length)
        {
            ThrowEOFError();
            return false;
        }
        memcpy(target, pData + position, size);
        position += size;
        return true;
    }


    void readInt(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unkBits : 3, endian : 2;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readInt" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readInt(SInt32& result)
{
    if (ReadBytes(&result, sizeof(result)) && endian != Endian_Little)
        result = SwapBytes(result);
}

}
}
}
}
}
}   // namespace f4m_1422a5b50

// @f4 0x1422a5e70
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readObject   as3_obj_utils_bytearray.cpp:452
namespace f4m_1422a5e80 {
extern "C" void* VM_Error_ctor(void*, int, void*);
extern "C" void AS3_VM_ThrowError(void*, void*);
extern "C" void GFx_ASStringNode_ReleaseNode(void*);

struct AS3VM_1422a5e80
{
    uint8_t pad0[0x80];
    void* m80;
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    int RefCount;
};

struct ASString
{
    ASStringNode* pNode;
};

struct ErrorObject
{
    uint8_t pad0[8];
    ASString First;
};

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Object
{
public:
    uint8_t pad0[0x28];
    void* m28;
};
}

namespace fl_utils {

class ByteArray : public fl::Object
{
public:
    void readObject(void* result);
};

}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {

// src: PC_PDB_2019 0x1422a5e80
void ByteArray::readObject(void* result)
{
    AS3VM_1422a5e80* vmHolder = (AS3VM_1422a5e80*)m28;
    void* vm = vmHolder->m80;
    ErrorObject error;
    void* err = VM_Error_ctor(&error, 0x3e9, vm);
    AS3_VM_ThrowError(vm, err);
    ASStringNode* node = error.First.pNode;
    if (--node->RefCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
}

}
}
}
}
}
}   // namespace f4m_1422a5e80

// @f4 0x1422a5ec0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readShort   as3_obj_utils_bytearray.cpp:459
namespace f4m_1422a5ed0 {
namespace Scaleform
{
template <class T>
struct ArrayDefaultPolicy;

template <class T, int SID, class Policy>
struct ArrayLH_POD
{
    T* Data;
    size_t Size;
    size_t Capacity;

    size_t GetSize() const { return Size; }
};

namespace GFx
{
namespace AS3
{
struct CheckResult
{
    bool Result;

    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    virtual ~Object();

private:
    unsigned char objectState[0x38];
};
} // namespace fl

namespace fl_utils
{
class ByteArray : public fl::Object
{
public:
    void readShort(long& result);

protected:
    void ThrowEOFError();

private:
    enum EndianType
    {
        endianBig = 0,
        endianLittle = 1
    };

    CheckResult Read(void* dest, unsigned long size)
    {
        if (Position + size > Data.GetSize())
        {
            ThrowEOFError();
            return false;
        }
        memcpy(dest, Data.Data + Position, size);
        Position += size;
        return true;
    }

    short ReadS16()
    {
        short value;
        if (Read(&value, sizeof(value)))
        {
            if (Endian != endianLittle)
            {
                unsigned short bits = static_cast<unsigned short>(value);
                value = static_cast<short>((bits << 8) | (bits >> 8));
            }
        }
        return value;
    }

    unsigned long Encoding : 3;
    unsigned long Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy<unsigned char> > Data;
};
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422a5ed0
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readShort(long& result)
{
    result = ReadS16();
}
}   // namespace f4m_1422a5ed0

// @f4 0x1422a5f20
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUTF   as3_obj_utils_bytearray.cpp:489
namespace f4m_1422a5f30 {
// src: PC_PDB_2019 0x1422a5f30

namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class CheckResult {
    bool ok;
public:
    CheckResult(bool b = false) : ok(b) {}
    operator bool() const { return ok; }
    void DoNotCheck() const {}
};

namespace Instances {
namespace fl {
class Object {
    char pad[0x40];
};
}

namespace fl_utils {

class ByteArray : public Instances::fl::Object {
public:
    enum EndianType {
        endianBig = 0,
        endianLittle = 1
    };

    unsigned int Encoding : 3;
    unsigned int Endian : 2;
    unsigned int Position;
    unsigned int Length;

    struct DataStorage {
        unsigned char* Data;
        size_t Size;
        size_t Policy;
        const unsigned char* GetDataPtr() const { return Data; }
        unsigned char* GetDataPtr() { return Data; }
        size_t GetSize() const { return Size; }
    } Data;

    EndianType GetEndian() const { return (EndianType)Endian; }
    static EndianType GetNativeEndian() { return endianLittle; }

    template <typename T>
    void AdjustByteOrder(T& v) const
    {
        if (GetEndian() != GetNativeEndian())
            v = (v >> 8) | (v << 8);
    }

protected:
    void ThrowEOFError();
    CheckResult ReadUTFBytes(Scaleform::GFx::ASString& result, unsigned long length);

    __forceinline CheckResult Read(void* dest, unsigned int buff_size)
    {
        if (Position + buff_size > Data.GetSize())
        {
            ThrowEOFError();
            return false;
        }

        memcpy(dest, Data.GetDataPtr() + Position, buff_size);
        Position += buff_size;

        return true;
    }

    __forceinline unsigned short ReadU16()
    {
        unsigned short v;

        if (!Read(&v, sizeof(v)))
            return v;

        AdjustByteOrder(v);
        return v;
    }

public:
    void readUTF(Scaleform::GFx::ASString& result);
};

void ByteArray::readUTF(Scaleform::GFx::ASString& result)
{
    ReadUTFBytes(result, ReadU16()).DoNotCheck();
}

} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a5f30

// @f4 0x1422a5fe0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUnsignedInt   as3_obj_utils_bytearray.cpp:474
namespace f4m_1422a5ff0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {

class ByteArray {
public:
    void readUnsignedInt(unsigned long& result);

protected:
    void ThrowEOFError();

private:
    enum { EndianMask = 0x18, LittleEndian = 0x08 };

    unsigned char ObjectState[0x40];
    unsigned Flags;
    unsigned Position;
    void* BufferOwner;
    const unsigned char* Data;
    size_t Size;

    bool ReadAtPosition(void* buffer, unsigned width)
    {
        const unsigned position = Position;
        if (position + width > Size) {
            ThrowEOFError();
            return false;
        }
        memcpy(buffer, Data + position, width);
        return true;
    }
};

// src: PC_PDB_2019 0x1422a5ff0
void ByteArray::readUnsignedInt(unsigned long& result)
{
    const unsigned width = sizeof(result);
    if (!ReadAtPosition(&result, width)) {
        return;
    }
    const unsigned flags = Flags;
    Position += width;
    if ((flags & EndianMask) != LittleEndian) {
        const unsigned long data = result;
        result = (((data & 0x00ff0000) | (data >> 16)) >> 8) |
                 (((data & 0x0000ff00) | (data << 16)) << 8);
    }
}

} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a5ff0

// @f4 0x1422a6040
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUnsignedShort   as3_obj_utils_bytearray.cpp:483
namespace f4m_1422a6050 {
namespace Scaleform
{
template <typename T>
struct ArrayDefaultPolicy
{
};

template <typename T, int SID = 2, typename Alloc = ArrayDefaultPolicy<T> >
struct ArrayLH_POD
{
    T* Data;
    size_t Size;
    size_t Capacity;

    size_t GetSize() const
    {
        return Size;
    }
};

namespace GFx
{
namespace AS3
{
struct CheckResult
{
    bool Result;

    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    virtual ~Object() {}

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
} // namespace fl

namespace fl_utils
{
class ByteArray : public fl::Object
{
public:
    enum EncodingType
    {
        encAMF0 = 0,
        encAMF3 = 3
    };

    enum EndianType
    {
        endianBig = 0,
        endianLittle = 1
    };

    void readUnsignedShort(unsigned long& result);

protected:
    void ThrowEOFError();

    CheckResult Read(void* dest, unsigned long buffSize)
    {
        if (Position + buffSize > Data.GetSize())
        {
            ThrowEOFError();
            return false;
        }
        memcpy(dest, Data.Data + Position, buffSize);
        Position += buffSize;
        return true;
    }

    unsigned short ReadU16()
    {
        unsigned short v;
        if (Read(&v, sizeof(v)))
        {
            if (Endian != endianLittle)
                v = static_cast<unsigned short>((v << 8) | (v >> 8));
        }
        return v;
    }

private:
    unsigned long Encoding : 3;
    unsigned long Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy<unsigned char> > Data;
};
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422a6050
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUnsignedShort(unsigned long& result)
{
    result = ReadU16();
}
}   // namespace f4m_1422a6050

// @f4 0x1422a60c0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::reset   as3_obj_utils_timer.cpp:113
namespace f4m_1422a60d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
    uint8_t pad30[0x2c];
    int m5c; // +0x5c
    uint8_t pad60[0x8];
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual int vf8();
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0x2d0];
    Object5* m2d0; // +0x2d0
};

struct Object5
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void GFx_MovieImpl_ClearIntervalTimer(void*, int);
void Scaleform_RefCountImpl_Release(void*);

int fl_utils_Timer_reset(Object* apArg1)
{
    if (apArg1->m68 != 0)
    {
        unsigned char result = apArg1->m68->vf3();
        if (result != 0)
        {
            void* value2 = apArg1->m28->m80->m2d0->m10;
            int result2 = apArg1->m68->vf8();
            GFx_MovieImpl_ClearIntervalTimer(value2, result2);
        }
    }
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68);
    }
    apArg1->m68 = 0;
    apArg1->m5c = 0;
    return 0;
}
}   // namespace f4m_1422a60d0

// @f4 0x1422a6310
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::start   as3_obj_utils_timer.cpp:120
namespace f4m_1422a6320 {
struct TypeE_1422a6320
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
    virtual void* unk50(uint32_t arg1, uint32_t arg2) = 0;
};

struct TypeC_1422a6320
{
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
};

struct TypeB_1422a6320
{
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void* unk20;                      
    void* unk28;                      
    TypeE_1422a6320* unk30;           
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
    void* unk280;                     
    void* unk288;                     
    void* unk290;                     
    void* unk298;                     
    void* unk2a0;                     
    void* unk2a8;                     
    void* unk2b0;                     
    void* unk2b8;                     
    void* unk2c0;                     
    void* unk2c8;                     
    TypeC_1422a6320* unk2d0;          
};

struct TypeA_1422a6320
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
    void* unk50;                      
    void* unk58;                      
    void* unk60;                      
    void* unk68;                      
    void* unk70;                      
    void* unk78;                      
    TypeB_1422a6320* unk80;           
};

struct Child_1422a6320
{
    virtual void unk00() = 0;
    virtual void unk08(void* arg) = 0;
    virtual void unk10() = 0;
    virtual bool unk18() = 0;

    void* field08;                    
    void* field10;                    
    void* field18;                    
    void* field20;                    
    void* field28;                    
    void* field30;                    
    void* field38;                    
    void* field40;                    
    void* field48;                    
    uint32_t unk50;                   
};

struct Object_1422a6320
{
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void* unk20;                      
    TypeA_1422a6320* unk28;           
    void* unk30;                      
    void* unk38;                      
    void* unk40;                      
    void* unk48;                      
    void* unk50;                      
    uint32_t unk58;                   
    uint32_t unk5c;                   
    double unk60;                     
    Child_1422a6320* unk68;           
};

void Scaleform_RefCountImpl_Release(Child_1422a6320* child);
Child_1422a6320* AS3_IntervalTimer_ctor(void* allocated, Object_1422a6320* object, int64_t converted, uint32_t flags, uint32_t extra);
void GFx_MovieImpl_AddIntervalTimer(void* first, void* second);

void fl_utils_Timer_start(Object_1422a6320* object)
{
    void* captured = object->unk28->unk80->unk2d0->unk10;

    if (object->unk68 != 0) {
        if (object->unk68->unk18())
            return;
        object->unk5c = object->unk68->unk50;
        if (object->unk68 != 0)
            Scaleform_RefCountImpl_Release(object->unk68);
        object->unk68 = 0;
    }

    void* allocated = object->unk28->unk80->unk30->unk50(0x70, 0);

    Child_1422a6320* replacement = 0;
    if (allocated != 0) {
        uint32_t extra = object->unk58;
        int64_t converted = (int64_t)object->unk60;
        uint32_t flags = object->unk5c;
        replacement = AS3_IntervalTimer_ctor(allocated, object, converted, flags, extra);
    }

    if (object->unk68 != 0)
        Scaleform_RefCountImpl_Release(object->unk68);
    object->unk68 = replacement;
    GFx_MovieImpl_AddIntervalTimer(captured, replacement);
    object->unk68->unk08(captured);
}
}   // namespace f4m_1422a6320

// @f4 0x1422a6530
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::uncompress   as3_obj_utils_bytearray.cpp:540
namespace f4m_1422a6540 {
struct internal_state;

// src: zlib stream interface
struct z_stream_s
{
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" int inflateInit(z_stream_s* stream, const char* version, int streamSize);
extern "C" int inflate(z_stream_s* stream, int flush);
extern "C" int inflateEnd(z_stream_s* stream);

namespace Scaleform
{
struct AllocInfo;

// src: MemoryHeapPT and MemoryHeapMH symbols, with inferred virtual slots
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void AssignToCurrentThread();
    virtual void UnknownHeapOperation7();
    virtual void UnknownHeapOperation8();
    virtual void UnknownHeapOperation9();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void Free(void* memory);
    virtual void* Realloc(void* memory, size_t size);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 container type and inferred array layout
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int Stat, class Policy>
struct ArrayLH_POD
{
    T* pData;
    size_t Size;
    Policy SizePolicy;
};

namespace GFx
{
// src: ASStringNode::ReleaseNode symbol and inferred reference count layout
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;

    void ReleaseNode() throw();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

namespace AS3
{
class Value;

// src: VM::Error constructor symbol and inferred message ownership
class VM
{
public:
    enum ErrorID
    {
        kCompressedDataError = 1509
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() throw() { Message->Release(); }

    private:
        ErrorID Id;
        ASStringNode* Message;
    };

    void AS3_VM_ThrowError(const Error& error) throw();
};

// src: Traits and Object symbols, with inferred offsets for VM and traits
class Traits
{
public:
    uintptr_t unknown00;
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

class Object
{
protected:
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    Traits* pTraits;
    uintptr_t unknown30;
    uintptr_t unknown38;
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}

namespace fl_utils
{
// src: PC_PDB_2019 ByteArray layout and Write symbol
class ByteArray : public fl::Object
{
public:
    void uncompress(Value& result, unsigned int argc, const Value* const argv);

protected:
    void Write(const void* data, unsigned long size);

private:
    enum EncodingType { EncodingNone };
    enum EndianType { BigEndian, LittleEndian };

    EncodingType Encoding : 3;
    EndianType Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
};
}
}
}
}
}

// src: PC_PDB_2019 0x1422a6540
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::uncompress(
    Value&, unsigned int, const Value* const)
{
    if (Length == 0)
        return;

    const size_t compressedSize = Length;
    unsigned char* compressed = static_cast<unsigned char*>(
        Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, compressedSize, 0));
    memcpy(compressed, Data.pData, compressedSize);

    Length = 0;
    if (Position > Length)
        Position = Length;

    z_stream_s zstream;
    memset(&zstream, 0, sizeof(zstream));
    inflateInit(&zstream, "1.2.7", sizeof(zstream));
    zstream.next_in = compressed;
    zstream.avail_in = static_cast<unsigned int>(compressedSize);

    const unsigned long bufferSize = 8192;
    unsigned char* buffer = static_cast<unsigned char*>(
        Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, bufferSize, 0));
    int status;
    do
    {
        zstream.next_out = buffer;
        zstream.avail_out = bufferSize;
        status = inflate(&zstream, 0);
        Write(buffer, bufferSize - zstream.avail_out);
    } while (status == 0);

    Scaleform_Memory_pGlobalHeap->Free(buffer);
    Scaleform_Memory_pGlobalHeap->Free(compressed);
    Position = 0;
    if (status != 1)
    {
        VM& vm = *pTraits->pVM;
        vm.AS3_VM_ThrowError(VM::Error(VM::kCompressedDataError, vm));
    }
    inflateEnd(&zstream);
}
}   // namespace f4m_1422a6540

// @f4 0x1422a66c0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeByte   as3_obj_utils_bytearray.cpp:588
#pragma push_macro("F4_BYTE_ARRAY_DECL")
namespace f4m_1422a66d0 {
#ifndef F4_BYTE_ARRAY_DECL
#define F4_BYTE_ARRAY_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {
class ByteArray
{
protected:
    void Write(bool);
    void Write(char);
public:
    void WriteValue(bool value) { Write(value); }
    void WriteValue(char value) { Write(value); }
};
}}}}}
#endif

void fl_utils_ByteArray_writeByte(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray* self, void*, char value)
{
    self->WriteValue(value);
}
}   // namespace f4m_1422a66d0
#pragma pop_macro("F4_BYTE_ARRAY_DECL")

// @f4 0x1422a6760
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeDouble   as3_obj_utils_bytearray.cpp:617
namespace f4m_1422a6770 {
struct Object_1422a6770
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint32_t unk40;                      
};

double Alg_ByteUtil_SwapOrder(double value);
void fl_utils_ByteArray_Write(Object_1422a6770* obj, double* value, uint32_t size);

void fl_utils_ByteArray_writeDouble(Object_1422a6770* obj, int kind, double value)
{
    if ((obj->unk40 & 0x18) != 8)
        value = Alg_ByteUtil_SwapOrder(value);
    fl_utils_ByteArray_Write(obj, &value, 8);
}
}   // namespace f4m_1422a6770

// @f4 0x1422a69c0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeInt   as3_obj_utils_bytearray.cpp:636
namespace f4m_1422a69d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl { class Object { public: virtual ~Object(); char pad[0x38]; }; } }

namespace Instances { namespace fl_utils {

class ByteArray : public fl::Object
{
public:
    void writeInt(const Value& result, long value);

protected:
    void Write(const void* data, unsigned long size);

public:
    unsigned Encoding : 3;
    unsigned Endian : 2;
    unsigned long Position;
    unsigned long Length;
};

// src: PC_PDB_2019 0x1422a69d0
void ByteArray::writeInt(const Value& result, long value)
{
    if (Endian != 1)
        value = (long)((((value & 0xFF0000) | ((unsigned long)value >> 16)) >> 8) | (((value & 0xFF00) | ((unsigned long)value << 16)) << 8));
    Write(&value, 4);
}

} }
} } }
}   // namespace f4m_1422a69d0

// @f4 0x1422a6a20
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeMultiByte   as3_obj_utils_bytearray.cpp:645
namespace f4m_1422a6a30 {
extern const char* const fl_utils_ByteArray_UTF8_Names[];
extern const char* const fl_utils_ByteArray_UTF16_Names[];

namespace Scaleform {
class WStringBuffer {
public:
    WStringBuffer() : pData(0), Size(0), BufferSize(0), Flags(0) {}
    ~WStringBuffer() throw();
    void SetString(const char* pstr, size_t length) throw();
    wchar_t* pData;
    size_t Size;
    size_t BufferSize;
    size_t Flags;
};

namespace GFx {

class ASStringNode {
public:
    const char* pData;
    char pad[0x10];
    unsigned long RefCount;
    char pad2[4];
    unsigned long Size;
    void ReleaseNode() throw();
    void Release() throw() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString {
public:
    ASStringNode* pNode;
};
class ASString : public ASConstString {
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
};

class VM {
public:
    enum ErrorID { eNotInitializedError = 0x5e4 };
    class Error {
    public:
        int ID;
        ASStringNode* Msg;
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { Msg->Release(); }
    };
    void ThrowUninitializedError(const Error& e) throw();
};

namespace Instances {
namespace fl {
class Object {
public:
    char pad[0x40];
};
}
namespace fl_utils {

class ByteArray : public fl::Object {
public:
    void writeMultiByte(const Value& result, const ASString& value, const ASString& charSet) throw();
protected:
    void Write(const void* pData, unsigned long size) throw();
public:
    char pad2[0x68 - 0x40];
};

}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422a6a30
void Instances::fl_utils::ByteArray::writeMultiByte(const Value& result, const ASString& value, const ASString& charSet) throw()
{
    for (unsigned int i = 0; fl_utils_ByteArray_UTF8_Names[i]; ++i) {
        if (strcmp(charSet.pNode->pData, fl_utils_ByteArray_UTF8_Names[i]) == 0) {
            ASStringNode* n = value.pNode;
            Write(n->pData, n->Size);
            return;
        }
    }
    for (unsigned int i = 0; fl_utils_ByteArray_UTF16_Names[i]; ++i) {
        if (strcmp(charSet.pNode->pData, fl_utils_ByteArray_UTF16_Names[i]) == 0) {
            WStringBuffer wbuff;
            ASStringNode* n = value.pNode;
            wbuff.SetString(n->pData, n->Size);
            if (wbuff.Size <= 0xffffffffUL)
                Write(wbuff.pData, (unsigned long)wbuff.Size);
            return;
        }
    }
    VM* vm = *(VM**)(*(char**)((char*)this + 0x28) + 0x80);
    vm->ThrowUninitializedError(VM::Error(VM::eNotInitializedError, *vm));
}
}   // namespace f4m_1422a6a30

// @f4 0x1422a6cb0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeUTF   as3_obj_utils_bytearray.cpp:710
namespace f4m_1422a6cc0 {
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    const char* pData;       // 0x00
    char pad08[0x10];
    unsigned int RefCount;   // 0x18
    char pad1c[4];
    unsigned int Size;       // 0x20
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
    enum ErrorID { eOutOfRangeError = 0x3e9 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

class Value
{
public:
    unsigned long Flags;
};

struct Traits
{
    char pad00[0x80];
    VM* pVM;                // 0x80
};

namespace Instances {

namespace fl_utils {

class ByteArray
{
public:
    void writeUTF(const Value& result, const ASString& value);
protected:
    void Write(const void* data, unsigned long size) throw();
public:

    void* vptr;
    char pad08[0x20];
    Traits* pTraits;                // 0x28
    char pad30[0x10];
    unsigned long Encoding : 3;     // 0x40
    unsigned long Endian : 2;
};

// src: PC_PDB_2019 0x1422a6cc0
void ByteArray::writeUTF(const Value& result, const ASString& value)
{
    if (value.pNode->Size > 0xffff)
    {
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return;
    }
    unsigned short length = (unsigned short)value.pNode->Size;
    unsigned short swapped = length;
    if (Endian != 1)
        swapped = (unsigned short)((length << 8) | (length >> 8));
    Write(&swapped, 2);
    Write(value.pNode->pData, length);
}

}}
}}}
}   // namespace f4m_1422a6cc0

// @f4 0x1422a6e30
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeUnsignedInt   as3_obj_utils_bytearray.cpp:701
namespace f4m_1422a6e40 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl_utils {
class ByteArray {
public:
    enum EncodingType { encodingDefault };
    enum EndianType { endianBig = 0, endianLittle = 1 };
    static uint32_t SwapOrder(uint32_t v) { return (v >> 24) | ((v & 0x00ff0000) >> 8) | ((v & 0x0000ff00) << 8) | (v << 24); }
    void writeUnsignedInt(const Value& result, unsigned long value);
protected:
    void Write(const void* src, unsigned long size);
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    unsigned Encoding : 3;   // 40
    unsigned Endian : 2;
};
}}
}}}

using namespace Scaleform::GFx::AS3::Instances::fl_utils;

// src: PC_PDB_2019 0x1422a6e40
void ByteArray::writeUnsignedInt(const Scaleform::GFx::AS3::Value&, unsigned long value) {
    if (Endian != endianLittle)
        value = SwapOrder(value);
    Write(&value, 4);
}
}   // namespace f4m_1422a6e40

// @f4 0x142b21380
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b21390 {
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
}   // namespace f4m_142b21390
