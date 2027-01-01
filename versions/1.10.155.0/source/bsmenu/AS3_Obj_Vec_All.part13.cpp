#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include <cstring>
#include "BSSpinLock.h"
#include <stddef.h>
#include <atomic>
#include <cstdint>
#include <string.h>

// @f4 0x1422ac170
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::MakeClassTraits   as3_obj_vec_vector_object.cpp:567
namespace f4m_1422ac180 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object4* vf10(int, int32_t);
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    uint32_t m78; // +0x78
    uint8_t pad7c[0x54];
    void* md0; // +0xd0
};

extern unsigned char AS3_fl_vec_Vector_objectCI[];
extern unsigned char DAT_142ee6140[];
void* fl_Object_ctor(Object4*, Object*, void*);

void* fl_vec_Vector_object_MakeClassTraits(Object3* apArg1, Object* apArg2)
{
    Object4* __restrict result = (Object4*)(apArg2->m30->vf10(0xd8, 0));
    if (result)
    {
        fl_Object_ctor(result, apArg2, AS3_fl_vec_Vector_objectCI);
        apArg1->m0 = result;
        result->m0 = DAT_142ee6140;
        result->md0 = 0;
        result->m78 = 0xb;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422ac180

// @f4 0x1422ac9c0
// Scaleform::GFx::ASString::operator=<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >   gfx_asstring.h:883
namespace f4m_1422ac9d0 {
namespace Scaleform
{
    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };
}

namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASStringManager
    {
    public:
        ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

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
        ASStringNode EmptyStringNode;
    };

    class ASConstString
    {
    public:
        ASStringManager* GetManager() const { return pNode->pManager; }

    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }

        // A null node assigns the empty string.
        // src: PC_PDB_2019 0x1422ac9d0
        template<class T>
        void operator=(const T& str)
        {
            if (str.GetPtr())
                AssignNode(str.GetPtr());
            else
                AssignNode(GetManager()->GetEmptyStringNode());
        }
    };
} }

namespace Scaleform { namespace GFx
{
    template void ASString::operator=(const Ptr<ASStringNode>& str);
} }
}   // namespace f4m_1422ac9d0

// @f4 0x1422b1fd0
// Scaleform::GFx::AS3::VectorBase<double>::Pop<double>   as3_obj_vec_vectorbase.h:588
namespace f4m_1422b1fe0 {
struct Object_1422b21b0;
struct PtrArray_1422bb0b0;
struct RefCounted_1422b9bd0;
struct Variant_1422b21b0;

struct RefNode_1422b1fe0 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint32_t refCount;              
};

struct Scratch_1422b1fe0 {
    uint64_t unk00;                 
    RefNode_1422b1fe0* node;        
};

struct Source_1422b1fe0 {
    uint64_t unk00;                 
    uint8_t pending;                
    uint8_t unk09[7];               
    void* task;                     
    double* values;                 
    uint64_t count;                 
};
Object_1422b21b0* VM_Error_ctor(Variant_1422b21b0*,uint32_t,uint8_t*);
void AS3_VM_ThrowRangeError(uint8_t*,Object_1422b21b0*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);
void Scaleform_ArrayDataDH_Resize(PtrArray_1422bb0b0*,uint64_t);

void AS3_VectorBase_Pop(Source_1422b1fe0* source, double* out)
{
    if (source->pending)
    {
        void* task = source->task;
        Scratch_1422b1fe0 scratch;
        void* result = VM_Error_ctor((Variant_1422b21b0*)&scratch, 0x466, (uint8_t*)task);
        AS3_VM_ThrowRangeError((uint8_t*)task, (Object_1422b21b0*)result);
        RefNode_1422b1fe0* node = scratch.node;
        if (--node->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_1422b9bd0*)node);
    }

    if (!source->pending)
    {
        if ((uint32_t)source->count <= 0)
            return;
        uint64_t count = source->count;
        double last = source->values[count - 1];
        Scaleform_ArrayDataDH_Resize((PtrArray_1422bb0b0*)&source->values, count - 1);
        *out = last;
    }
}
}   // namespace f4m_1422b1fe0

// @f4 0x1422b21a0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Pop<Scaleform::GFx::AS3::Value>   as3_obj_vec_vectorbase.h:588
namespace f4m_1422b21b0 {
struct RefCounted_1422b9bd0;

struct Variant_1422b21b0
{
    int32_t bits;        
    uint64_t value;      
    uint64_t extra;      

    inline void Release();
};

struct Owner_1422b21b0
{
    uint8_t unk00[8];    
    uint8_t flag;        
    uint8_t unk09[7];    
    uint8_t* resource;   
    uint8_t unk18[8];    
    uint32_t count;      
};

struct Object_1422b21b0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint32_t refCount;   
};

Object_1422b21b0* VM_Error_ctor(Variant_1422b21b0* out, uint32_t id, uint8_t* resource);
void AS3_VM_ThrowRangeError(uint8_t* resource, Object_1422b21b0* buffer);
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);
Variant_1422b21b0* Scaleform_ArrayBase_Pop(uint8_t* array, Variant_1422b21b0* out);
void AS3_Value_Assign_2(void* target, Variant_1422b21b0* variant);
void AS3_Value_ReleaseWeakRef(Variant_1422b21b0* variant);
void AS3_Value_ReleaseInternal(Variant_1422b21b0* variant);

inline void Variant_1422b21b0::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

void AS3_VectorBase_Pop_2(Owner_1422b21b0* owner, void* target)
{
    Variant_1422b21b0 variant;

    if (owner->flag != 0) {
        uint8_t* resource = owner->resource;
        Object_1422b21b0* buffer = VM_Error_ctor(&variant, 0x466, resource);
        AS3_VM_ThrowRangeError(resource, buffer);
        Object_1422b21b0* held = (Object_1422b21b0*)variant.value;
        if (--held->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_1422b9bd0*)held);
    }

    if (owner->flag == 0 && owner->count > 0) {
        Variant_1422b21b0* result = Scaleform_ArrayBase_Pop(owner->unk18, &variant);
        AS3_Value_Assign_2(target, result);
        variant.Release();
    }
}
}   // namespace f4m_1422b21b0

// @f4 0x1422b3cb0
// Scaleform::GFx::AS3::VectorBase<long>::Shift<long>   as3_obj_vec_vectorbase.h:638
namespace f4m_1422b3cc0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
struct ArrayDataDH
{
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(size_t index) throw();
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, N>, Policy> >
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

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

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    template <class R>
    void Shift(R& result);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422b3cc0
template <class T>
template <class R>
void VectorBase<T>::Shift(R& result)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed && ValueA.Size)
    {
        result = ValueA.Data[0];
        ValueA.RemoveAt(0);
    }
}

template void VectorBase<long>::Shift<long>(long& result);

} } }
}   // namespace f4m_1422b3cc0

// @f4 0x1422b3d30
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Shift<unsigned long>   as3_obj_vec_vectorbase.h:638
namespace f4m_1422b3d40 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
struct ArrayDataDH
{
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(size_t index) throw();
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, N>, Policy> >
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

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

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    template <class R>
    void Shift(R& result);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422b3cc0
template <class T>
template <class R>
void VectorBase<T>::Shift(R& result)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed && ValueA.Size)
    {
        result = ValueA.Data[0];
        ValueA.RemoveAt(0);
    }
}

// src: PC_PDB_2019 0x1422b3d40
template void VectorBase<unsigned long>::Shift<unsigned long>(unsigned long& result);

} } }
}   // namespace f4m_1422b3d40

// @f4 0x1422b3db0
// Scaleform::GFx::AS3::VectorBase<double>::Shift<double>   as3_obj_vec_vectorbase.h:638
namespace f4m_1422b3dc0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
struct ArrayDataDH
{
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(size_t index) throw();
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, N>, Policy> >
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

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

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    template <class R>
    void Shift(R& result);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422b3cc0
template <class T>
template <class R>
void VectorBase<T>::Shift(R& result)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed && ValueA.Size)
    {
        result = ValueA.Data[0];
        ValueA.RemoveAt(0);
    }
}

// src: PC_PDB_2019 0x1422b3dc0
template void VectorBase<double>::Shift<double>(double& result);

} } }
}   // namespace f4m_1422b3dc0

// @f4 0x1422b3e30
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Shift<Scaleform::GFx::ASString>   as3_obj_vec_vectorbase.h:638
namespace f4m_1422b3e40 {
struct Object_1422b21b0;
struct RefCounted_1422b9bd0;
struct Variant_1422b21b0;

struct Counted_1422b3e40 {
    uint64_t unk00;                       
    uint8_t* data;                        
    uint64_t unk10;                       
    uint32_t refCount;                    
};

struct Object_1422b3e40 {
    uint64_t unk00;                       
    uint8_t flag;                         
    uint8_t unk09[7];                     
    void* unk10;                          
    Counted_1422b3e40** countedPtr;       
    uint64_t unk20;                       
};

struct Local_1422b3e40 {
    uint64_t unk00;                       
    Counted_1422b3e40* counted;           
};
Object_1422b21b0* VM_Error_ctor(Variant_1422b21b0*,uint32_t,uint8_t*);
void AS3_VM_ThrowRangeError(uint8_t*,Object_1422b21b0*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);
void Scaleform_ArrayBase_RemoveAt(Counted_1422b3e40*** owner, uint32_t value);

void AS3_VectorBase_Shift(Object_1422b3e40* object, Counted_1422b3e40** holder)
{
    if (object->flag) {
        void* obj = object->unk10;
        Local_1422b3e40 local;
        void* result = VM_Error_ctor((Variant_1422b21b0*)&local, 0x466, (uint8_t*)obj);
        AS3_VM_ThrowRangeError((uint8_t*)obj, (Object_1422b21b0*)result);
        Counted_1422b3e40* counted = local.counted;
        if (--counted->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_1422b9bd0*)counted);
    }

    if (!object->flag && object->unk20 != 0) {
        Counted_1422b3e40* replacement = *object->countedPtr;
        if (replacement == 0)
            replacement = reinterpret_cast<Counted_1422b3e40*>((*holder)->data + 0x68);
        ++replacement->refCount;
        Counted_1422b3e40* previous = *holder;
        if (--previous->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_1422b9bd0*)previous);
        *holder = replacement;
        Scaleform_ArrayBase_RemoveAt(&object->countedPtr, 0);
    }
}
}   // namespace f4m_1422b3e40

// @f4 0x1422b8c40
// Scaleform::GFx::AS3::UnboxArgV2<long,Scaleform::GFx::ASString const &,long>::UnboxArgV2<long,Scaleform::GFx::ASString const &,long>   as3_marshalling.h:2342
namespace f4m_1422b8c50 {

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

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading(0)
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    A0 a0;                                  // +0x18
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

    A1 a1;                                  // +0x20
};

template class UnboxArgV2<long, const ASString&, long>;
}
}
}

// src: PC_PDB_2019 0x1422b8c50
}   // namespace f4m_1422b8c50

// @f4 0x1422b9700
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::Vector_object   as3_obj_vec_vector_object.cpp:558
namespace f4m_1422b9710 {
struct ConstructedObject;

struct ConstructedObject_1422b9710
{
    const void* vtable;             
    uint8_t unk08[0x70];            
    int32_t typeId;                 
    uint8_t unk7c[0x54];            
    void* unkd0;                    
};
void fl_Object_ctor(ConstructedObject*);

extern const char DAT_142ee6140;

ConstructedObject_1422b9710* fl_vec_Vector_object_ctor(ConstructedObject_1422b9710* object)
{
    fl_Object_ctor((ConstructedObject*)object);
    object->vtable = &DAT_142ee6140;
    object->unkd0 = 0;
    object->typeId = 0xb;
    return object;
}
}   // namespace f4m_1422b9710

// @f4 0x1422b9740
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::Vector_object   as3_obj_vec_vector_object.cpp:584
namespace f4m_1422b9750 {
// Vector_object class traits: the AS3 class "Vector.<*>".

// ClassInfo of Vector.<*> passed to the base constructor.
extern const char AS3_fl_vec_Vector_objectCI[];
// Virtual function tables of the class traits and of the class object.
extern const void* const DAT_142ee6140[];
extern const void* const DAT_142ee61a0[];
// URI of the namespace the instance traits live in.
extern const char* GFx_AS3_NS_Vector;

namespace Scaleform
{
	// Memory heap; only the allocation slot is used here.
	class MemoryHeap
	{
	public:
		virtual void Slot00() throw();
		virtual void Slot01() throw();
		virtual void Slot02() throw();
		virtual void Slot03() throw();
		virtual void Slot04() throw();
		virtual void Slot05() throw();
		virtual void Slot06() throw();
		virtual void Slot07() throw();
		virtual void Slot08() throw();
		virtual void Slot09() throw();
		virtual void* Alloc(unsigned __int64 size, const void* info) throw();
	};

	namespace GFx
	{
		class ASString;

		namespace AS3
		{
			class VM;

			namespace Instances
			{
				namespace fl
				{
					class Namespace;
				}
			}

			namespace InstanceTraits
			{
				class Traits;
			}

			// Garbage-collected, reference-counted object.
			class RefCountBaseGC
			{
			public:
				const void* const* vfptr;	// 00
				char pad08[0x18];
				mutable unsigned RefCount;	// 20

				void AddRef() const
				{
					RefCount = (RefCount + 1) & 0x8FBFFFFF;
				}
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				void Init(T* p)
				{
					pObject = p;
					if (pObject)
						pObject->AddRef();
				}
			};

			// Freshly created object handed over without a reference count change.
			template <class T>
			class Pickable
			{
			public:
				T* pV;

				Pickable(T* p) : pV(p)
				{
				}

				T& operator*() const
				{
					return *pV;
				}
			};

			namespace ClassTraits
			{
				class Traits : public RefCountBaseGC
				{
				public:
					char pad28[0x78 - 0x28];
					int TraitsType;							// 78
					char pad7C[0xc8 - 0x7c];
					InstanceTraits::Traits* ITraits;		// C8

					// Scaleform::GFx::AS3::ClassTraits::Traits::SetInstanceTraits
					void ClassTraits_Traits_SetInstanceTraits(InstanceTraits::Traits* itraits) throw();
				};

				namespace fl
				{
					class Object : public Traits
					{
					public:
						// Scaleform::GFx::AS3::ClassTraits::fl::Object::Object
						void fl_Object_ctor(VM& vm, const char* ci) throw();
					};
				}

				namespace fl_vec
				{
					class Vector_object : public fl::Object
					{
					public:
						SPtr<const Traits> EnclosedClassTraits;	// D0

						Vector_object(VM& vm, const ASString& n, const Traits& ect) throw();
					};
				}
			}

			class VM
			{
			public:
				char pad000[0x30];
				MemoryHeap* MHeap;							// 30
				char pad038[0x1d8 - 0x38];
				ClassTraits::Traits* TraitsObject;		// 1D8

				// Scaleform::GFx::AS3::VM::MakeInternedNamespace
				Pickable<Instances::fl::Namespace> AS3_VM_MakeInternedNamespace(int kind, const char* uri) throw();
			};

			namespace InstanceTraits
			{
				namespace fl_vec
				{
					class Vector_object
					{
					public:
						// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object::Vector_object
						Traits* fl_vec_Vector_object_ctor_2(VM& vm, const ASString& n, Instances::fl::Namespace& ns, Traits* parent, bool isDynamic, bool isFinal) throw();
					};
				}
			}

			namespace Classes
			{
				namespace fl_vec
				{
					class Vector_object
					{
					public:
						const void* const* vfptr;	// 00

						// Scaleform::GFx::AS3::Class::Class
						void AS3_Class_ctor(ClassTraits::Traits& traits) throw();
					};
				}
			}
		}
	}
}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422b9750
ClassTraits::fl_vec::Vector_object::Vector_object(VM& vm, const ASString& n, const Traits& ect) throw()
{
	fl_Object_ctor(vm, AS3_fl_vec_Vector_objectCI);
	vfptr = DAT_142ee6140;
	EnclosedClassTraits.Init(&ect);
	TraitsType = 11;

	// Instance traits of Vector.<*>: dynamic and final, derived from Object.
	InstanceTraits::fl_vec::Vector_object* itraits = static_cast<InstanceTraits::fl_vec::Vector_object*>(vm.MHeap->Alloc(0xd8, 0));
	InstanceTraits::Traits* it;
	if (itraits)
	{
		InstanceTraits::Traits* parent = vm.TraitsObject->ITraits;
		it = itraits->fl_vec_Vector_object_ctor_2(vm, n, *vm.AS3_VM_MakeInternedNamespace(0, GFx_AS3_NS_Vector), parent, true, true);
	}
	else
	{
		it = 0;
	}
	ClassTraits_Traits_SetInstanceTraits(it);

	// The class object registers itself with these traits.
	Classes::fl_vec::Vector_object* cls = static_cast<Classes::fl_vec::Vector_object*>(vm.MHeap->Alloc(0x50, 0));
	if (cls)
	{
		cls->AS3_Class_ctor(*this);
		cls->vfptr = DAT_142ee61a0;
	}
}
}   // namespace f4m_1422b9750

// @f4 0x1422b9880
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object::Vector_object   as3_obj_vec_vector_object.cpp:472
namespace f4m_1422b9890 {
extern unsigned char AS3_fl_vec_Vector_objectCI[];
extern __int64 DAT_142ee5290;
extern unsigned char DAT_142ee60c0[];
void InstanceTraits_RTraits_ctor(__int64, __int64, __int64, __int64, __int64, unsigned char, unsigned char);
void AS3_Traits_Add2VT(__int64, __int64, __int64);
void AS3_Traits_AddSlot(__int64, __int64);

__int64 fl_vec_Vector_object_ctor_2(__int64 obj, __int64 value, __int64 value2, __int64 value3, __int64 value4, unsigned char flag, unsigned char flag2)
{
    __int64 value6;
    __int64 value8;
    InstanceTraits_RTraits_ctor(obj, value, value2, value3, value4, (unsigned char)(unsigned int)flag, (unsigned char)(unsigned int)flag2);
    *(__int64*)((char*)obj + 0x70) |= (__int64)1;
    *(int*)((char*)obj + 0x78) = 11;
    *(int*)((char*)obj + 0x68) = 120;
    *(__int64*)obj = (__int64)DAT_142ee60c0;
    __int64 ptr = *(__int64*)AS3_fl_vec_Vector_objectCI;
    unsigned char flag3 = 0;
    unsigned int value5 = *(unsigned short*)((char*)ptr + 0xc);
    if ((int)value5 > 0) {
        do {
            value6 = (unsigned int)flag3;
            AS3_Traits_AddSlot(obj, (value6 + (value6 << 1)) << 3);
            flag3 = (unsigned char)(flag3 + 1);
        } while ((int)(unsigned int)flag3 < (int)value5);
        ptr = *(__int64*)AS3_fl_vec_Vector_objectCI;
    }
    unsigned int value7 = *(unsigned short*)((char*)ptr + 0xa);
    unsigned char flag4 = 0;
    if ((int)value7 > 0) {
        do {
            value8 = (unsigned int)flag4;
            AS3_Traits_Add2VT(obj, (__int64)AS3_fl_vec_Vector_objectCI, ((value8 + (value8 << 1)) << 4) + DAT_142ee5290);
            flag4 = (unsigned char)(flag4 + 1);
        } while ((int)(unsigned int)flag4 < (int)value7);
    }
    return obj;
}
}   // namespace f4m_1422b9890

// @f4 0x1422ba4d0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::G
namespace f4m_1422ba4e0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_1422ba4e0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_1422ba4e0

// @f4 0x1422ba570
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::G
namespace f4m_1422ba580 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_1422ba580(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_1422ba580

// @f4 0x1422ba610
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx:
namespace f4m_1422ba620 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_1422ba620(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_1422ba620

// @f4 0x1422ba6b0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::G
namespace f4m_1422ba6c0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_1422ba6c0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_1422ba6c0

// @f4 0x1422ba750
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx
namespace f4m_1422ba760 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_1422ba760(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_1422ba760

// @f4 0x1422bae60
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::~Vector_object
namespace f4m_1422bae70 {
// src: PC_PDB_2019 0x1422bae70

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* self);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t pad[0xc8];
    void* fieldC8;
    void* fieldD0;
    ~Traits();
};

inline void ReleaseSlot(void** slot) {
    void* p = *slot;
    if (!p) return;
    if ((uintptr_t)p & 1) {
        *slot = (void*)((uintptr_t)p - 1);
        return;
    }
    uint32_t r = *(uint32_t*)((uint8_t*)p + 0x20);
    if (r & 0x3fffff) {
        --r;
        *(uint32_t*)((uint8_t*)p + 0x20) = r;
        AS3_RefCountBaseGC_ReleaseInternal(p);
    }
}

Traits::~Traits() {
    ReleaseSlot(&fieldD0);
    ReleaseSlot(&fieldC8);
    AS3_Traits_dtor(this);
}
}   // namespace f4m_1422bae70

// @f4 0x1422bcdf0
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::`scalar deleting destructor'
namespace f4m_1422bce00 {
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
void fl_vec_Vector_object_dtor_2(void*, int);

void* fl_vec_Vector_object_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    fl_vec_Vector_object_dtor_2(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bce00

// @f4 0x1422bce70
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object::`scalar deleting destructor'
namespace f4m_1422bce80 {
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
void InstanceTraits_RTraits_dtor(void*, int);

void* fl_vec_Vector_object_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    InstanceTraits_RTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bce80

// @f4 0x1422bf400
// Scaleform::GFx::AS3::ArrayBase::Append   as3_obj_vec_vectorbase.cpp:362
namespace f4m_1422bf410 {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;

// src: Type and ReleaseNode from the symbol map. Fields describe string storage and ownership.
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    int RefCount;

    void ReleaseNode(); // src: PC_PDB_2019 0x1421aca00

    void Release() // src: PC_PDB_2019 0x1420c65c0
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode; // src: The string owns a reference to its interned node.
};

namespace AS3
{
class Object;
class Namespace;

namespace ClassTraits
{
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const; // src: PC_PDB_2019 0x1420b4e80
};
}

// src: PC_PDB_2019 Value layout. Union alternatives describe the stored references and scalar values.
class Value
{
    union Extra
    {
        Object* Closure;
        Namespace* Ns;
    };

    union VU
    {
        double Number;
        Object* Obj;
        ASStringNode* Str;
        struct
        {
            void* Method;
            Object* Receiver;
        } Callable;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

class VM
{
public:
    enum ErrorID
    {
        kCheckTypeFailedError = 1034, // src: AS3 type coercion error number.
        kVectorFixedError = 1126     // src: AS3 fixed vector length error number.
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm); // src: PC_PDB_2019 0x14205fb80

    private:
        ErrorID ID;      // src: The constructor receives the error identifier.
        ASString Message; // src: The error owns its formatted message.
    };

    const ClassTraits::Traits& GetClassTraits(const Value& value) const; // src: PC_PDB_2019 0x1420a3550
    void ThrowSecurityError(const Error& error) throw(); // src: PC_PDB_2019 0x1420d87c0
    // Q14: The error is reported through the VM without unwinding.
    void ThrowUninitializedError(const Error& error) throw(); // src: PC_PDB_2019 0x1420d8800
};

// src: CheckResult is the return type of the ArrayBase validation methods.
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result; // src: The value records whether validation succeeded.
};

// src: PC_PDB_2019 ArrayBase layout and VectorBase virtual overrides.
class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned long GetArraySize() const = 0;
    virtual void GetValue(unsigned long index, Value& value) const = 0;
    virtual void GetValueUnsafe(unsigned long index, Value& value) const = 0;

    void Append(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);

protected:
    virtual void PushBackValueUnsafe(const Value& value) = 0;

public:
    bool CanChangeLength() const;
    bool CheckArgumentTypes(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const;

private:
    bool Fixed;
    VM& VMRef;
};

// src: Reports whether changing the vector length is allowed.
inline bool ArrayBase::CanChangeLength() const
{
    if (Fixed)
    {
        VM& vm = VMRef;
        vm.ThrowSecurityError(VM::Error(VM::kVectorFixedError, vm));
    }
    return !Fixed;
}

// src: Validates all arguments against the vector's element type.
__forceinline bool ArrayBase::CheckArgumentTypes(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
{
    for (unsigned int index = 0; index < argc; ++index)
    {
        if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[index])))
        {
            VM& vm = VMRef;
            vm.ThrowUninitializedError(VM::Error(VM::kCheckTypeFailedError, vm));
            return false;
        }
    }
    return true;
}

// src: PC_PDB_2019 0x1422bf410
void ArrayBase::Append(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (CanChangeLength() && CheckResult(CheckArgumentTypes(argc, argv, tr)))
    {
        const Value* arg = argv;
        for (size_t remaining = argc; remaining != 0; --remaining, ++arg)
            PushBackValueUnsafe(*arg);
    }
}
}
}
}
}   // namespace f4m_1422bf410

// @f4 0x1422bf920
// Scaleform::GFx::AS3::ArrayBase::AppendCoerce   as3_obj_vec_vectorbase.cpp:416
namespace f4m_1422bf930 {
// src: PC_PDB_2019 0x1422bf930 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, enum values, helpers, template arguments)
namespace Scaleform
{
    template <class T> class Ptr;

    namespace GFx
    {
        struct ASStringNode;

        namespace AS3
        {
            class Object;
            class VM;

            // src: PDB 1.10.155 (enum value)
            enum BuiltinTraitsType
            {
                Traits_Vector_object = 11
            };

            // src: PDB 1.10.155 (members, GetTraitsType, IsClassTraits)
            class Traits
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                bool IsClassTraits() const { return (Flags & 0x20) != 0; }

                uint8_t unknown000[0x70];
                __int64 Flags;
                BuiltinTraitsType TraitsType;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, IsParentTypeOf)
                class Traits : public AS3::Traits
                {
                public:
                    bool IsParentTypeOf(const Traits& other) const;
                };

                namespace fl
                {
                    class Array : public Traits
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_int : public Traits
                    {
                    };

                    class Vector_uint : public Traits
                    {
                    };

                    class Vector_double : public Traits
                    {
                    };

                    class Vector_String : public Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, GetObject)
            class Value
            {
            public:
                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Object* GetObject() const { return value.VS._1.VObj; }

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            // src: PDB 1.10.155 (members, GetClassTraits, class traits getters, IsException)
            class VM
            {
            public:
                const ClassTraits::Traits& GetClassTraits(const Value& value) const;

                const ClassTraits::fl::Array& GetClassTraitsArray() const { return *TraitsArray; }
                const ClassTraits::fl_vec::Vector_int& GetClassTraitsVectorSInt() const { return *TraitsVector_int; }
                const ClassTraits::fl_vec::Vector_uint& GetClassTraitsVectorUInt() const { return *TraitsVector_uint; }
                const ClassTraits::fl_vec::Vector_double& GetClassTraitsVectorNumber() const { return *TraitsVector_Number; }
                const ClassTraits::fl_vec::Vector_String& GetClassTraitsVectorString() const { return *TraitsVector_String; }

                bool IsException() const { return HandleException; }

                uint8_t unknown000[0xa8];
                bool HandleException;
                uint8_t unknown0a9[0x16f];
                SPtr<ClassTraits::fl::Array> TraitsArray;
                uint8_t unknown220[0x18];
                SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
                SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
                SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
                SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
            };

            // src: PDB 1.10.155 (layout)
            class Object
            {
                uint8_t unknown000[0x40];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    class Array : public Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (slot, members, GetVM, AppendCoerce)
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();

                VM& GetVM() const { return VMRef; }

                bool AppendCoerce(const Value& value, const ClassTraits::Traits& tr);
                void AppendCoerce(const ArrayBase& other, const ClassTraits::Traits& tr);
                void AppendCoerce(const Instances::fl::Array& array, const ClassTraits::Traits& tr);

                bool Fixed;
                VM& VMRef;
            };

            // src: PDB 1.10.155 (base, size)
            template <class T>
            class VectorBase : public ArrayBase
            {
                uint8_t unknown018[0x20];
            };

            namespace Instances
            {
                namespace fl_vec
                {
                    // src: PDB 1.10.155 (base, member V, GetArrayBase)
                    class Vector_int : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<long> V;
                    };

                    class Vector_uint : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<unsigned long> V;
                    };

                    class Vector_double : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<double> V;
                    };

                    class Vector_String : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<Ptr<ASStringNode> > V;
                    };

                    class Vector_object : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<Value> V;
                    };
                }
            }

            bool ArrayBase::AppendCoerce(const Value& value, const ClassTraits::Traits& tr)
            {
                VM& vm = GetVM();
                const ClassTraits::Traits& valueTraits = vm.GetClassTraits(value);

                if (valueTraits.IsParentTypeOf(vm.GetClassTraitsArray()))
                {
                    // the value is an Array
                    AppendCoerce(*static_cast<Instances::fl::Array*>(value.GetObject()), tr);
                    return !GetVM().IsException();
                }

                // the value is one of the vectors
                const ArrayBase* source = 0;
                if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorSInt()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_int*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorUInt()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_uint*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorNumber()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_double*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorString()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_String*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.GetTraitsType() == Traits_Vector_object && valueTraits.IsClassTraits())
                {
                    source = &static_cast<Instances::fl_vec::Vector_object*>(value.GetObject())->GetArrayBase();
                }

                if (source)
                {
                    AppendCoerce(*source, tr);
                    return !vm.IsException();
                }

                return false;
            }
        }
    }
}
}   // namespace f4m_1422bf930

// @f4 0x1422bfaf0
// Scaleform::GFx::AS3::Classes::fl_vec::Vector::ApplyTypeArgs   as3_obj_vec_vector.cpp:104
namespace f4m_1422bfb00 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    char pad[0x18];
    unsigned long RefCount;
    void ReleaseNode() throw();
    void Release() throw() { if (--RefCount == 0) ReleaseNode(); }
};

namespace AS3 {

class VM;
class Object;

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    union BonusU
                {
                    struct WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
    Object* pObject;
    void* pad2;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsObject() const { return (Flags & 0x1f) == 13; }
    bool IsNull() const
    {
        unsigned long kind = Flags & 0x1f;
        return (kind - 12 <= 3 || kind == 10) && pObject == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
};

class Traits {
public:
    char pad[0x100];
};

namespace ClassTraits {
class Traits {
public:
    char pad[0xc8];
    AS3::Traits* pInstanceTraits;
};
}

class Object {
public:
    char pad[0x28];
    ClassTraits::Traits* pTraits;
    char pad2[0x40 - 0x30];
};

class Class : public Object {
public:
    char pad3[0x50 - 0x40];
};

namespace Classes {
namespace fl_vec {
class Vector_uint : public Class {
public:
    char pad4[0x8];
};
}
}

class VM {
public:
    enum ErrorID { eWrongTypeArgCount = 0x468, eTypeAppOfNonType = 0x453 };
    class Error {
    public:
        int ID;
        ASStringNode* Msg;
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { Msg->Release(); }
    };
    void ThrowUninitializedError(const Error& e) throw();
    Classes::fl_vec::Vector_uint& GetClassVectorUInt() const throw();

    char pad[0x1d8];
    ClassTraits::Traits* TraitsObject;
    char pad1[0x1f8 - 0x1e0];
    ClassTraits::Traits* TraitsNumber;
    ClassTraits::Traits* TraitsInt;
    ClassTraits::Traits* TraitsUInt;
    ClassTraits::Traits* TraitsString;
};

class Traits2 { public: char pad[0x80]; VM* pVM; };

namespace Classes {
namespace fl_vec {

class VectorX : public Class {
public:
    // Vector::ApplyTypeArgs (a private class named Vector is refused by Q5)
    Class& fl_vec_Vector_ApplyTypeArgs(unsigned int argc, const Value* argv) throw();
    // Vector::Resolve2Vector (a private class named Vector is refused by Q5)
    const ClassTraits::Traits& fl_vec_Vector_Resolve2Vector(const ClassTraits::Traits& elem) const throw();
};

}
}
}
}
}

using namespace Scaleform::GFx::AS3;

Class& AS3_VM_GetClassVectorSInt(VM* vm) throw();
Class& AS3_VM_GetClassVectorNumber(VM* vm) throw();
Class& AS3_VM_GetClassVectorString(VM* vm) throw();
Class& AS3_Traits_GetConstructor_2(Traits* t) throw();

struct VMHolder { char pad[0x28]; Traits2* pTraits; };

// src: PC_PDB_2019 0x1422bfb00
Class& Classes::fl_vec::VectorX::fl_vec_Vector_ApplyTypeArgs(unsigned int argc, const Value* argv) throw()
{
    if (argc != 1) {
        VM& vm = *((VMHolder*)this)->pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eWrongTypeArgCount, vm));
        return *this;
    }
    const Value& arg = argv[0];
    if (!arg.IsObject() && !arg.IsNullOrUndefined()) {
        VM& vm = *((VMHolder*)this)->pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eTypeAppOfNonType, vm));
        return *this;
    }
    Class* elem;
    if (arg.IsNullOrUndefined())
    {
        Traits* it = ((VMHolder*)this)->pTraits->pVM->TraitsObject->pInstanceTraits;
        elem = &AS3_Traits_GetConstructor_2(it);
    }
    else
        elem = (Class*)arg.pObject;
    ClassTraits::Traits* tr = elem->pTraits;
    VM* v = ((VMHolder*)this)->pTraits->pVM;
    if (tr == v->TraitsInt)
        return AS3_VM_GetClassVectorSInt(v);
    if (tr == v->TraitsUInt)
        return v->GetClassVectorUInt();
    if (tr == v->TraitsNumber)
        return AS3_VM_GetClassVectorNumber(v);
    if (tr == v->TraitsString)
        return AS3_VM_GetClassVectorString(v);
    return AS3_Traits_GetConstructor_2(fl_vec_Vector_Resolve2Vector(*tr).pInstanceTraits);
}
}   // namespace f4m_1422bfb00

// @f4 0x1422c0650
// Scaleform::GFx::AS3::ArrayBase::CheckCorrectType   as3_obj_vec_vectorbase.cpp:265
namespace f4m_1422c0660 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

namespace AS3 {

class Value;

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const throw();
};
}

class VM
{
public:
    enum ErrorID { eVectorTypeError = 0x40a };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    void ThrowUninitializedError(const Error& err) throw();
    const ClassTraits::Traits& GetClassTraits(const Value& v) const throw();
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

namespace Impl {
class SparseArray
{
public:
    const Value& At(unsigned long long ind) const throw();
    unsigned long long GetSize() const { return Size; }
    unsigned long long Size;
};
}

namespace Instances { namespace fl {
class Array
{
public:
    char pad00[0x40];
    Impl::SparseArray SA;           // 0x40
};
}}

class ArrayBase
{
public:
    virtual void Dummy();
    CheckResult CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const;

    bool Fixed;                     // 0x08
    VM& VMRef;                      // 0x10
};

// src: PC_PDB_2019 0x1422c0660
CheckResult ArrayBase::CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const
{
    bool result = true;
    for (unsigned int i = 0; i < arr.SA.GetSize(); ++i)
    {
        const Value& v = arr.SA.At(i);
        if (!tr.IsParentTypeOf(VMRef.GetClassTraits(v)))
        {
            VM& vm = VMRef;
            vm.ThrowUninitializedError(VM::Error(VM::eVectorTypeError, vm));
            result = false;
            break;
        }
    }
    return CheckResult(result);
}

}
}
}
}   // namespace f4m_1422c0660

// @f4 0x1422c0970
// Scaleform::GFx::AS3::Impl::CompareAsStringInd::Compare   as3_obj_vec_vectorbase.cpp:28
namespace f4m_1422c0980 {
namespace Scaleform
{

class String
{
public:
    static int CompareNoCase(const char* pstr1, const char* pstr2);
};

namespace GFx
{

// Reference-counted string node the AS strings point at; its first member is the character data.
class ASStringNode
{
public:
    char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;

    const char* ToCStr() const { return pNode->pData; }
    unsigned    GetLength() const;
    int         LocaleCompare_CaseCheck(const char* pstr, size_t len, bool caseCheck) const;
};

class ASString : public ASConstString
{
};

namespace AS3
{
namespace Impl
{

class CompareAsStringInd
{
public:
    const bool Desc;
    const bool CaseInsensitive;
    const bool UseLocale;

private:
    int Compare(const ASString& a, const ASString& b) const;
};

// src: PC_PDB_2019 0x1422c0980
int CompareAsStringInd::Compare(const ASString& a, const ASString& b) const
{
    if (UseLocale)
    {
        // A locale comparison cannot be negated cheaply, so for descending order the two strings are swapped instead.
        if (Desc)
        {
            bool        caseCheck = !CaseInsensitive;
            const char* pstr = a.ToCStr();
            return b.LocaleCompare_CaseCheck(pstr, a.GetLength(), caseCheck);
        }
        bool        caseCheck = !CaseInsensitive;
        const char* pstr = b.ToCStr();
        return a.LocaleCompare_CaseCheck(pstr, b.GetLength(), caseCheck);
    }

    int result;
    if (CaseInsensitive)
        result = String::CompareNoCase(a.ToCStr(), b.ToCStr());
    else
        result = strcmp(a.ToCStr(), b.ToCStr());

    return Desc ? -result : result;
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0980

// @f4 0x1422c1f80
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::ForEachChild_GC   as3_obj_vec_vector_object.cpp:604
namespace f4m_1422c1f90 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat> class RefCountBaseGC {};
template <int Stat> class RefCountCollector {};
typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** child);
namespace InstanceTraits { class Traits; }
namespace ClassTraits {
class Traits {
public:
    virtual ~Traits();
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;
    void ClassTraits_Traits_ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;   // Traits::ForEachChild_GC (folded)
};
namespace fl_vec {
class Vector_object : public Traits {
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;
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
    RefCountBaseGC<328>* pVectorTraits;   // d0
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422c1f90
void ClassTraits::fl_vec::Vector_object::ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const {
    ClassTraits_Traits_ForEachChild_GC(prcc, op);
    const RefCountBaseGC<328>** pchild = const_cast<const RefCountBaseGC<328>**>(&pVectorTraits);
    if (*pchild)
        (*op)(prcc, pchild);
}
}   // namespace f4m_1422c1f90

// @f4 0x1422c8a00
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::GetNextArrayIndex   as3_obj_vec_vector_string.h:125
namespace f4m_1422c8a10 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_String
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8a10
AbsoluteIndex Vector_String::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8a10

// @f4 0x1422c8a70
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::GetNextArrayIndex   as3_obj_vec_vector_double.h:124
namespace f4m_1422c8a80 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_double
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8a80
AbsoluteIndex Vector_double::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8a80

// @f4 0x1422c8ae0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::GetNextArrayIndex   as3_obj_vec_vector_int.h:125
namespace f4m_1422c8af0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_int
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8af0
AbsoluteIndex Vector_int::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8af0

// @f4 0x1422c8b50
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetNextArrayIndex   as3_obj_vec_vector_object.h:134
namespace f4m_1422c8b60 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_object
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8b60
AbsoluteIndex Vector_object::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8b60

// @f4 0x1422c8bc0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::GetNextArrayIndex   as3_obj_vec_vector_uint.h:125
namespace f4m_1422c8bd0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_uint
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8bd0
AbsoluteIndex Vector_uint::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8bd0

// @f4 0x1422c9da0
// Scaleform::GFx::AS3::VectorBase<long>::Insert   as3_obj_vec_vectorbase.h:947
namespace f4m_1422c9db0 {
typedef unsigned __int64 UPInt;
extern "C" void* __cdecl memmove(void* dst, const void* src, UPInt count);

namespace Scaleform
{

template <class T, int SID>
struct AllocatorDH
{
};

struct ArrayDefaultPolicy
{
public:
    ArrayDefaultPolicy() : Capacity(0)
    {
    }
    unsigned __int64 GetCapacity() const
    {
        return Capacity;
    }
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    typedef T ValueType;

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
public:
    void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.GetCapacity() >> 1))
                this->Reserve(pheapAddr, newSize);
        }
        else if (newSize > this->Policy.GetCapacity())
        {
            this->Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void Resize(unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
        }
    }

    void InsertAt(unsigned __int64 index, const T& val)
    {
        this->Resize(this->Size + 1);
        if (index < this->Size - 1)
            memmove(this->Data + index + 1, this->Data + index, (this->Size - 1 - index) * sizeof(T));
        T* p = this->Data + index;
        if (p)
            *p = val;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    unsigned long Flags;
    unsigned long m_pad;
    double Bonus;
    union VU
    {
        int Int32;
        unsigned int UInt32;
        double Number;
    } value;
    unsigned long m_pad2[2];

    operator int() const
    {
        return value.Int32;
    }
};

template <class T>
class VectorBase
{
protected:
    char m_pad[0x18];
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

public:
    const ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>& GetValueA() const
    {
        return ValueA;
    }
};

// src: PC_PDB_2019 0x1422c9db0
template <class T>
void VectorBase<T>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i)
        ValueA.InsertAt(pos + i, typename ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>::ValueType(argv[i]));
}

template class VectorBase<long>;

}
}
}
}   // namespace f4m_1422c9db0

// @f4 0x1422c9e80
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Insert   as3_obj_vec_vectorbase.h:947
namespace f4m_1422c9e90 {
typedef unsigned __int64 UPInt;
extern "C" void* __cdecl memmove(void* dst, const void* src, UPInt count);

namespace Scaleform
{

template <class T, int SID>
struct AllocatorDH
{
};

struct ArrayDefaultPolicy
{
public:
    ArrayDefaultPolicy() : Capacity(0)
    {
    }
    unsigned __int64 GetCapacity() const
    {
        return Capacity;
    }
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    typedef T ValueType;

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
public:
    void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.GetCapacity() >> 1))
                this->Reserve(pheapAddr, newSize);
        }
        else if (newSize > this->Policy.GetCapacity())
        {
            this->Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void Resize(unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
        }
    }

    void InsertAt(unsigned __int64 index, const T& val)
    {
        this->Resize(this->Size + 1);
        if (index < this->Size - 1)
            memmove(this->Data + index + 1, this->Data + index, (this->Size - 1 - index) * sizeof(T));
        T* p = this->Data + index;
        if (p)
            *p = val;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    unsigned long Flags;
    unsigned long m_pad;
    double Bonus;
    union VU
    {
        int Int32;
        unsigned int UInt32;
        double Number;
    } value;
    unsigned long m_pad2[2];

    operator int() const
    {
        return value.Int32;
    }
};

template <class T>
class VectorBase
{
protected:
    char m_pad[0x18];
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

public:
    const ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>& GetValueA() const
    {
        return ValueA;
    }
};

// src: PC_PDB_2019 0x1422c9db0
template <class T>
void VectorBase<T>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i)
        ValueA.InsertAt(pos + i, typename ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>::ValueType(argv[i]));
}

template class VectorBase<unsigned long>;

}
}
}
}   // namespace f4m_1422c9e90

// @f4 0x1422c9f60
// Scaleform::GFx::AS3::VectorBase<double>::Insert   as3_obj_vec_vectorbase.h:947
namespace f4m_1422c9f70 {
typedef unsigned __int64 UPInt;
extern "C" void* __cdecl memmove(void* dst, const void* src, UPInt count);

namespace Scaleform
{

template <class T, int SID>
struct AllocatorDH
{
};

struct ArrayDefaultPolicy
{
public:
    ArrayDefaultPolicy() : Capacity(0)
    {
    }
    unsigned __int64 GetCapacity() const
    {
        return Capacity;
    }
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    typedef T ValueType;

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
public:
    void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.GetCapacity() >> 1))
                this->Reserve(pheapAddr, newSize);
        }
        else if (newSize > this->Policy.GetCapacity())
        {
            this->Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void Resize(unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
        }
    }

    void InsertAt(unsigned __int64 index, const T& val)
    {
        this->Resize(this->Size + 1);
        if (index < this->Size - 1)
            memmove(this->Data + index + 1, this->Data + index, (this->Size - 1 - index) * sizeof(T));
        T* p = this->Data + index;
        if (p)
            *p = val;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    unsigned long Flags;
    unsigned long m_pad;
    double Bonus;
    union VU
    {
        int Int32;
        unsigned int UInt32;
        double Number;
    } value;
    unsigned long m_pad2[2];

    operator int() const
    {
        return value.Int32;
    }
    operator double() const
    {
        return value.Number;
    }
};

template <class T>
class VectorBase
{
protected:
    char m_pad[0x18];
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

public:
    const ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>& GetValueA() const
    {
        return ValueA;
    }
};

// src: PC_PDB_2019 0x1422c9db0
template <class T>
void VectorBase<T>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i)
        ValueA.InsertAt(pos + i, typename ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>::ValueType(argv[i]));
}

template class VectorBase<double>;

}
}
}
}   // namespace f4m_1422c9f70

// @f4 0x1422ca050
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Insert   as3_obj_vec_vectorbase.h:947
namespace f4m_1422ca060 {
// src: PC_PDB_2019 0x1422ca060
extern "C" void* __cdecl memmove_f(void* dst, const void* src, size_t n);
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr(T* p) throw() : pObject(p) {
        if (pObject)
            ++pObject->refCount;
    }
    ~Ptr() throw() {
        T* p = pObject;
        if (p && --p->refCount == 0)
            p->ReleaseNode();
    }
    Ptr(Ptr const& other) throw() {
        T* p = other.pObject;
        if (p)
            ++p->refCount;
        pObject = p;
    }
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    const void* pHeap;
    void ResizeNoConstruct(const void* heap, unsigned __int64 size) throw();
};

template <class T, int SID, class Policy>
struct ArrayDH {
    ArrayDataBase<T, AllocatorDH<T, SID>, Policy> D;
};

namespace GFx {
struct ASStringNode {
    char pad[0x18];
    long refCount;
    void ReleaseNode() throw();
};

namespace AS3 {
class Value {
public:
    char pad[16];
    struct VU {
        ASStringNode* pObject;
        char tail[8];
    } value;
};

template <class T>
class VectorBase {
    char base[24];
public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
protected:
    void Insert(unsigned __int64 pos, unsigned int argc, Value const* argv);
};

template <>
void VectorBase<Ptr<ASStringNode> >::Insert(unsigned __int64 pos, unsigned int argc, Value const* argv)
{
    unsigned __int64 n = argc;
    if ((unsigned int)n == 0)
        return;

    unsigned __int64 posOffset = pos * sizeof(Ptr<ASStringNode>);
    do {
        ASStringNode* value = argv->value.pObject;
        if (value)
            ++value->refCount;
        ArrayDataBase<Ptr<ASStringNode>, AllocatorDH<Ptr<ASStringNode>, 2>, ArrayDefaultPolicy>& a = ValueA.D;
        unsigned __int64 oldSize = a.Size;
        unsigned __int64 newSize = oldSize + 1;
        a.ResizeNoConstruct(a.pHeap, newSize);
        if (newSize > oldSize) {
            void** p = (void**)a.Data + oldSize;
            unsigned __int64 count = newSize - oldSize;
            while (count != 0) {
                if (p)
                    *p = 0;
                ++p;
                --count;
            }
        }

        if (pos < a.Size - 1) {
            unsigned char* data = (unsigned char*)a.Data;
            memmove_f(data + posOffset + 8, data + posOffset,
                         (a.Size - pos - 1) * sizeof(Ptr<ASStringNode>));
        }

        Ptr<ASStringNode>* slot = (Ptr<ASStringNode>*)((unsigned char*)a.Data + posOffset);
        if (slot) {
            if (value)
                ++value->refCount;
            slot->pObject = value;
        }
        if (value && --value->refCount == 0)
            value->ReleaseNode();
        posOffset += 8;
        ++argv;
        ++pos;
        --n;
    } while (n != 0);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ca060

// @f4 0x1422cbb60
// Scaleform::GFx::AS3::VectorBase<long>::PushBack   as3_obj_vec_vectorbase.h:606
namespace f4m_1422cbb70 {
// src: PC_PDB_2019 0x1422cbb70
// void Scaleform::GFx::AS3::VectorBase<long>::PushBack(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr)
// (AS3_Obj_Vec_All.cpp): coerces each argument to the element type and appends it.

namespace Scaleform {

typedef unsigned __int64 UPInt;

// Scaleform SDK (SF_Array.h), only what this function needs.
template <class T, int SID>
struct AllocatorDH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity) throw();

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;

        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;    // 18
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};

namespace GFx {

// src: Scaleform SDK (ASStringNode / ASString)
struct ASStringNode {
    void ReleaseNode() throw();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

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
    long AsInt() const { return VInt; }

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned long flags;     // 00
        struct
        {
            unsigned long kind : 5;
            unsigned long unknown : 4;
            unsigned long weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    union
    {
        long VInt;
        void* pObject;
    };                      // 10
    void* pExtra;           // 18
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e) throw();        // 0x1420d87c0, the name the shared symbols give this address
    void ThrowUninitializedError(const Error& e) throw();   // 0x1420d8800, likewise
};

namespace ClassTraits {
// src: Scaleform SDK (ClassTraits::Traits, the virtual this function calls)
class Traits
{
public:
    virtual ~Traits();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual bool Coerce(const Value& value, Value& result) const throw();
};
}

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    CheckResult CheckCoerceTo(const ClassTraits::Traits& tr, const Value& v, Value& result) const
    {
        if (!tr.Coerce(v, result))
        {
            GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
            return false;
        }
        return true;
    }

    bool CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase
{
public:
    void PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw();

    ArrayDH<T> ValueA;       // 18
};

// src: PC_PDB_2019 0x1422cbb70
template <>
void VectorBase<long>::PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw()
{
    if (!CheckFixed())
        return;

    for (unsigned int i = 0; i < argc; ++i)
    {
        Value r;
        if (!CheckCoerceTo(tr, argv[i], r))
            return;
        ValueA.PushBack(r.AsInt());
    }
}

}
}
}
}   // namespace f4m_1422cbb70

// @f4 0x1422cbd80
// Scaleform::GFx::AS3::VectorBase<unsigned long>::PushBack   as3_obj_vec_vectorbase.h:606
namespace f4m_1422cbd90 {
// src: PC_PDB_2019 0x1422cbd90
// void Scaleform::GFx::AS3::VectorBase<unsigned long>::PushBack(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr)
// (AS3_Obj_Vec_All.cpp): coerces each argument to the element type and appends it.

namespace Scaleform {

typedef unsigned __int64 UPInt;

// Scaleform SDK (SF_Array.h), only what this function needs.
template <class T, int SID>
struct AllocatorDH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity) throw();

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;

        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;    // 18
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};

namespace GFx {

// src: Scaleform SDK (ASStringNode / ASString)
struct ASStringNode {
    void ReleaseNode() throw();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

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
    unsigned long AsUInt() const { return VUInt; }

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned long flags;     // 00
        struct
        {
            unsigned long kind : 5;
            unsigned long unknown : 4;
            unsigned long weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    union
    {
        unsigned long VUInt;
        void* pObject;
    };                      // 10
    void* pExtra;           // 18
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e) throw();        // 0x1420d87c0, the name the shared symbols give this address
    void ThrowUninitializedError(const Error& e) throw();   // 0x1420d8800, likewise
};

namespace ClassTraits {
// src: Scaleform SDK (ClassTraits::Traits, the virtual this function calls)
class Traits
{
public:
    virtual ~Traits();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual bool Coerce(const Value& value, Value& result) const throw();
};
}

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    CheckResult CheckCoerceTo(const ClassTraits::Traits& tr, const Value& v, Value& result) const
    {
        if (!tr.Coerce(v, result))
        {
            GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
            return false;
        }
        return true;
    }

    bool CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase
{
public:
    void PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw();

    ArrayDH<T> ValueA;       // 18
};

// src: PC_PDB_2019 0x1422cbd90
template <>
void VectorBase<unsigned long>::PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw()
{
    if (!CheckFixed())
        return;

    for (unsigned int i = 0; i < argc; ++i)
    {
        Value r;
        if (!CheckCoerceTo(tr, argv[i], r))
            return;
        ValueA.PushBack(r.AsUInt());
    }
}

}
}
}
}   // namespace f4m_1422cbd90

// @f4 0x1422cd960
// Scaleform::GFx::AS3::VectorBase<double>::Resize   as3_obj_vec_vectorbase.h:402
namespace f4m_1422cd970 {
// src: PC_PDB_2019 0x1422cd970 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
class ArrayDataDH {
public:
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    typedef ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> BaseType;

    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }
    T& operator[](UPInt index) { return Data.Data[index]; }

    BaseType Data;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e) throw();
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    bool CheckFixed() const
    {
        if (Fixed)
        {
            VM& vm = GetVM();
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase {
public:
    CheckResult Resize(UPInt newSise)
    {
        if (CheckFixed())
        {
            UPInt i = ValueA.GetSize();
            ValueA.Resize(newSise);
            for (; i < newSise; ++i)
                ValueA[i] = T();
            return true;
        }
        return false;
    }

    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 18
};

template CheckResult VectorBase<double>::Resize(UPInt newSise);

}
}
}
}   // namespace f4m_1422cd970
