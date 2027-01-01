#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x1422acbc0
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>   as3_obj_vec_vectorbase.h:504
namespace f4m_1422acbd0 {
// src: PC_PDB_2019 0x1422acbd0

namespace Scaleform {

extern "C" const void* DAT_142ee5dd0[];
extern "C" const void* DAT_142ee5648[];

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:
    const Class& AS3_Traits_GetConstructor() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;

    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void AS3_VM_ThrowError(const Error& e);
    void AS3_VM_ThrowRangeError(const Error& e);
    void AS3_VM_ThrowTypeError(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().AS3_VM_ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, DAT_142ee5648), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5dd0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5dd0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5dd0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5dd0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().AS3_Traits_GetConstructor().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().AS3_VM_ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<Ptr<ASStringNode>>::Concat<Instances::fl_vec::Vector_String>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_String&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422acbd0

// @f4 0x1422acd90
// Scaleform::GFx::AS3::VectorBase<double>::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>   as3_obj_vec_vectorbase.h:504
namespace f4m_1422acda0 {
extern const char DAT_142ee5b58[];
extern const char DAT_142ee5b80[];

namespace Scaleform
{
class MemoryHeap;

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

    uint64_t Capacity;
};

template <class T>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0), Policy() {}

    T* Data;
    uint64_t Size;
    ArrayDefaultPolicy Policy;
};

template <class T>
struct ArrayDataDH : ArrayDataBase<T>
{
    ArrayDataDH(MemoryHeap* heap) : pHeap(heap) {}

    const MemoryHeap* pHeap;
};

// A dynamic array that allocates from a given heap.
template <class T>
class ArrayDH
{
public:
    explicit ArrayDH(MemoryHeap* heap) : Data(heap) {}

    ArrayDataDH<T> Data;
};

namespace GFx
{
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    int32_t RefCount;

    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3
{
    class VM;
    class Class;
    class Object;
    class Value;

    namespace ClassTraits
    {
        class Traits;
    }

    class Traits
    {
    public:
        void* Alloc() const;
        Class& AS3_Traits_GetConstructor() const;
        Class& GetConstructor() const { return AS3_Traits_GetConstructor(); }
        bool IsArrayLike() const { return (Flags & 1) != 0; }
        VM& GetVM() const { return *pVM; }

        uint8_t TraitsData[0x70];
        uint8_t Flags;
        void* pParent;
        VM* pVM;
    };

    namespace ClassTraits
    {
        class Traits : public AS3::Traits
        {
        public:
            bool IsParentTypeOf(const Traits& other) const;
        };
    }

    namespace InstanceTraits
    {
        class Traits : public AS3::Traits
        {
        };
    }

    class Object
    {
    public:
        AS3::Traits& GetTraits() const { return *pTraits; }

        const void* pVtable;
        uint8_t RefCountData[0x20];
        AS3::Traits* pTraits;
        uint8_t DynamicAttrs[0x10];
    };

    class Class : public Object
    {
    public:
        const ClassTraits::Traits& GetClassTraits() const { return static_cast<const ClassTraits::Traits&>(GetTraits()); }
    };

    class Value
    {
    public:
        void Pick(Object* v);
        double AsNumber() const { return value.VNumber; }
        Object* GetObject() const { return value.VObj; }

        unsigned long Flags;
        void* Bonus;
        union
        {
            double VNumber;
            Object* VObj;
            uint64_t Raw[2];
        } value;
    };

    class VM
    {
    public:
        enum ErrorID
        {
            eNotImplementedYet = 1001,
            eCheckTypeFailedError = 1034
        };

        class Error
        {
        public:
            Error(ErrorID id, VM& vm);

            int ID;
            ASString Message;
        };

        Traits& GetValueTraits(const Value& v) const;
        const ClassTraits::Traits& GetClassTraits(const Value& v) const;
        const ClassTraits::Traits& GetClassTraitsArray() const { return *pClassTraitsArray; }
        MemoryHeap* GetMemoryHeap() const { return pHeap; }
        void AS3_VM_ThrowError(const Error& e);
        void ThrowError(const Error& e) { AS3_VM_ThrowError(e); }
        void ThrowUninitializedError(const Error& e);

        uint8_t VMHeader[0x30];
        MemoryHeap* pHeap;
        uint8_t VMState[0x1e0];
        const ClassTraits::Traits* pClassTraitsArray;
    };

    class ArrayBase
    {
    public:
        ArrayBase(VM& vm, const void* vtable)
        {
            Fixed = false;
            pVM = &vm;
            pVtable = vtable;
        }

        VM& GetVM() const { return *pVM; }

        const void* pVtable;
        bool Fixed;
        VM* pVM;
    };

    namespace Instances
    {
        namespace fl_vec
        {
            class Vector_double;
        }
    }

    template <class T>
    class VectorBase : public ArrayBase
    {
    public:
        VectorBase(MemoryHeap* heap, VM& vm) : ArrayBase(vm, DAT_142ee5b58), ValueA(heap) {}

        void Append(const VectorBase& other);

        template <class TR>
        void Concat(Value& result, unsigned argc, const Value* const argv, TR& currObj);

        ArrayDH<T> ValueA;
    };

    namespace Instances
    {
        namespace fl
        {
            class Object : public AS3::Object
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return static_cast<InstanceTraits::Traits&>(GetTraits()); }

            protected:
                Object(InstanceTraits::Traits& t);
            };
        }

        namespace fl_vec
        {
            // Installs the vector class's virtual table once the Object part is built.
            class VectorInstance : public fl::Object
            {
            protected:
                VectorInstance(InstanceTraits::Traits& t, const void* vtable) : fl::Object(t) { pVtable = vtable; }
            };

            class Vector_double : public VectorInstance
            {
            public:
                Vector_double(InstanceTraits::Traits& t) : VectorInstance(t, DAT_142ee5b80), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

                void PushBack(double v);

                VectorBase<double> V;
            };
        }
    }
}
}
}

// src: PC_PDB_2019 0x1422acda0
template <>
template <>
void Scaleform::GFx::AS3::VectorBase<double>::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(
    Scaleform::GFx::AS3::Value& result, unsigned argc, const Scaleform::GFx::AS3::Value* const argv,
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_double& currObj)
{
    typedef Instances::fl_vec::Vector_double TR;

    VM& vm = GetVM();
    const ClassTraits::Traits& ctr = currObj.GetInstanceTraits().GetConstructor().GetClassTraits();
    InstanceTraits::Traits& itr = currObj.GetInstanceTraits();

    // The result is a new vector of the same type holding this vector's elements.
    TR* r = new (itr.Alloc()) TR(itr);
    result.Pick(r);
    r->V.Append(currObj.V);

    for (unsigned i = 0; i < argc; ++i)
    {
        const Value& arg = argv[i];
        const Traits& argTraits = vm.GetValueTraits(arg);
        const ClassTraits::Traits& argClassTraits = vm.GetClassTraits(arg);

        if (argTraits.IsArrayLike())
        {
            if (vm.GetClassTraitsArray().IsParentTypeOf(argClassTraits))
            {
                // Concatenating a plain Array is not supported.
                GetVM().ThrowError(VM::Error(VM::eNotImplementedYet, GetVM()));
                return;
            }

            if (&ctr != &argClassTraits)
            {
                GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }

            r->V.Append(static_cast<TR*>(arg.GetObject())->V);
        }
        else
        {
            if (!ctr.IsParentTypeOf(GetVM().GetClassTraits(arg)))
            {
                GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }

            r->PushBack(arg.AsNumber());
        }
    }
}
}   // namespace f4m_1422acda0

// @f4 0x1422acf60
// Scaleform::GFx::AS3::VectorBase<long>::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>   as3_obj_vec_vectorbase.h:504
namespace f4m_1422acf70 {
// src: PC_PDB_2019 0x1422acf70

namespace Scaleform {

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
class AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

extern "C" const void* DAT_142ee56a0[];
extern "C" const void* DAT_142ee5670[];

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:

    const Class& AS3_Traits_GetConstructor() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:

    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:

    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;


    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:

    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
public:
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void AS3_VM_ThrowError(const Error& e);
    void ThrowRangeError(const Error& e);
    void AS3_VM_ThrowTypeError(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, DAT_142ee5670), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee56a0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().AS3_Traits_GetConstructor().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().AS3_VM_ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<long>::Concat<Instances::fl_vec::Vector_int>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_int&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422acf70

// @f4 0x1422ad130
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>   as3_obj_vec_vectorbase.h:504
namespace f4m_1422ad140 {
// src: PC_PDB_2019 0x1422ad140

namespace Scaleform {

extern "C" const void* DAT_142ee6020[];
extern "C" const void* DAT_142ee5620[];

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:
    const Class& AS3_Traits_GetConstructor() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;

    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void AS3_VM_ThrowError(const Error& e);
    void AS3_VM_ThrowRangeError(const Error& e);
    void AS3_VM_ThrowTypeError(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().AS3_VM_ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, DAT_142ee5620), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee6020, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee6020, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee6020, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee6020, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().AS3_Traits_GetConstructor().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().AS3_VM_ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<Value>::Concat<Instances::fl_vec::Vector_object>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_object&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ad140

// @f4 0x1422ad340
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>   as3_obj_vec_vectorbase.h:504
namespace f4m_1422ad350 {
// src: PC_PDB_2019 0x1422ad350

namespace Scaleform {

extern "C" const void* DAT_142ee5910[];
extern "C" const void* DAT_142ee58e8[];

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:
    const Class& AS3_Traits_GetConstructor() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;

    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void AS3_VM_ThrowError(const Error& e);
    void AS3_VM_ThrowRangeError(const Error& e);
    void AS3_VM_ThrowTypeError(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().AS3_VM_ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, DAT_142ee58e8), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5910, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5910, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5910, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5910, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().AS3_Traits_GetConstructor().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().AS3_VM_ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<unsigned long>::Concat<Instances::fl_vec::Vector_uint>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_uint&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ad350

// @f4 0x1422b1eb0
// Scaleform::GFx::AS3::VectorBase<long>::Pop<long>   as3_obj_vec_vectorbase.h:588
namespace f4m_1422b1ec0 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    void Resize(size_t newSize);
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Pop_1422b1ec0(long& result);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<long>::Pop_1422b1ec0(long& result) {
    if (!CheckFixed()) {
        return;
    }
    if (static_cast<uint32_t>(V.Size) > 0) {
        long val = V.Data[V.Size - 1];
        V.Resize(V.Size - 1);
        result = val;
    }
}
}   // namespace f4m_1422b1ec0

// @f4 0x1422b1f40
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Pop<unsigned long>   as3_obj_vec_vectorbase.h:588
namespace f4m_1422b1f50 {
namespace Scaleform
{
	struct ArrayDefaultPolicy {};
	template <class T, int SID> struct AllocatorDH {};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataDH
	{
		void Resize(size_t newSize);
		T* Data;
		size_t Size;
		size_t Policy;
	};

	namespace GFx
	{
		class ASStringNode
		{
		public:
			void ReleaseNode();
			void Release()
			{
				if (--RefCount == 0)
					ReleaseNode();
			}
			uint8_t unk00[0x18];
			int RefCount;  // 18
		};

		class ASString
		{
		public:
			~ASString() { pNode->Release(); }
			ASStringNode* pNode;
		};

		namespace AS3
		{
			class VM
			{
			public:
				enum ErrorID { eVectorFixedError = 1126 };

				class Error
				{
				public:
					Error(ErrorID id, VM& vm);
					ErrorID ID;
					ASString Message;
				};

				void ThrowSecurityError(const Error& e);
			};

			template <class T>
			class VectorBase
			{
			public:
				bool CheckFixed() const
				{
					if (Fixed)
						GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
					return !Fixed;
				}
				VM& GetVM() const { return *pVM; }
				uint32_t GetSize() const { return static_cast<uint32_t>(V.Size); }

				template <class U> void Pop(U& result);

				uint64_t unk00;  // 00
				bool Fixed;      // 08
				VM* pVM;         // 10
				ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;  // 18
			};

			// src: PC_PDB_2019 0x1422b1f50
			template <>
			template <>
			void VectorBase<unsigned long>::Pop<unsigned long>(unsigned long& result)
			{
				if (CheckFixed() && GetSize() > 0) {
					const unsigned long back = V.Data[V.Size - 1];
					V.Resize(V.Size - 1);
					result = back;
				}
			}
		}
	}
}
}   // namespace f4m_1422b1f50

// @f4 0x1422b2060
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Pop<Scaleform::GFx::ASString>   as3_obj_vec_vectorbase.h:588
namespace f4m_1422b2070 {
namespace Scaleform
{

template <class T>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr<T>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    operator T*() const { return pObject; }

    T* pObject;
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int SID>
struct AllocatorDH
{
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

template <class T, int SID, class SizePolicy = ArrayDefaultPolicy>
class ArrayDataDH : public ArrayDataBase<T, AllocatorDH<T, SID>, SizePolicy>
{
public:
    const void* pHeap;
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
    uint32_t RefCount;
};

class ASStringManager
{
public:
    void* pHeap;
    void* pStringNodePages;
    void* pFreeStringNodes;
    void* pTextBufferPages;
    void* pFreeTextBuffers;
    void* pLog;
    size_t AllocSize;
    size_t StringSetTable;
    size_t StringSetBuckets;
    size_t StringSetCount;
    size_t StringSetReserve;
    size_t StringSetMask;
    size_t StringSetFlags;
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }

    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    void Clear()
    {
        AssignNode(&pNode->pManager->EmptyStringNode);
    }

    ASStringNode* pNode;
};

namespace AS3
{

class VM
{
public:
    enum ErrorID
    {
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e);
};

class VectorBaseBase
{
public:
    virtual ~VectorBaseBase();

    bool Fixed;
    VM* pVM;
};

template <class T>
class VectorBase : public VectorBaseBase
{
public:
    template <class RT>
    void Pop(RT& result);

    ArrayDataDH<T, 2> V;
};

}
}
}

// src: PC_PDB_2019 0x1422b2070
template <>
template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Pop<Scaleform::GFx::ASString>(
    Scaleform::GFx::ASString& result)
{
    if (Fixed) {
        VM* vm = pVM;
        vm->ThrowSecurityError(VM::Error(VM::eVectorFixedError, *vm));
    }

    if (!Fixed && static_cast<uint32_t>(V.Size) > 0) {
        ArrayDataDH<Ptr<GFx::ASStringNode>, 2>& arr = V;
        Ptr<GFx::ASStringNode> val(arr.Data[arr.Size - 1]);
        size_t oldSize = arr.Size;
        size_t newSize = oldSize - 1;
        arr.ResizeNoConstruct(arr.pHeap, newSize);
        if (newSize > oldSize) {
            Ptr<GFx::ASStringNode>* p = arr.Data + oldSize;
            size_t count = newSize - oldSize;
            while (count) {
                new (p) Ptr<GFx::ASStringNode>();
                ++p;
                --count;
            }
        }
        if (val)
            result.AssignNode(val);
        else
            result.Clear();
    }
}
}   // namespace f4m_1422b2070

// @f4 0x1422b3ed0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Shift<Scaleform::GFx::AS3::Value>   as3_obj_vec_vectorbase.h:638
namespace f4m_1422b3ee0 {
namespace Scaleform {

typedef size_t UPInt;

class MemoryHeap;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    void RemoveAt(UPInt index);

    UPInt GetSize() const { return Data.Size; }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
public:
    T& operator[](UPInt index) { return this->Data.Data[index]; }
};

namespace GFx {

class ASStringManager;

class ASStringNode {
public:
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    void Assign(const Value& other);

    Value& operator=(const Value& other) {
        Assign(other);
        return *this;
    }

    unsigned long Flags;
    void* Bonus;
    void* pValue;
    void* pValueExtra;
};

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

    void ThrowSecurityError(const Error& e);
};

class ArrayBase {
public:
    VM& GetVM() const { return VMRef; }

    bool CheckFixed() const {
        if (Fixed) {
            VM& vm = GetVM();
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }

    void* pUnknown00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class U>
    void Shift(U& result) {
        if (CheckFixed() && ValueA.GetSize() != 0) {
            result = ValueA[0];
            ValueA.RemoveAt(0);
        }
    }

    ArrayDH<T> ValueA;
};

// src: PC_PDB_2019 0x1422b3ee0
template void VectorBase<Value>::Shift<Value>(Value& result);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422b3ee0

// @f4 0x1422c0710
// Scaleform::GFx::AS3::ArrayBase::CheckCorrectType   as3_obj_vec_vectorbase.cpp:246
namespace f4m_1422c0720 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace ClassTraits {
class Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;
};
} // namespace ClassTraits

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
};

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class ArrayBase {
public:
    virtual ~ArrayBase();

    VM& GetVM() const { return VMRef; }
    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const;

    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 0x1422c0720
CheckResult ArrayBase::CheckCorrectType(unsigned int argc, const Value* const argv,
                                        const ClassTraits::Traits& tr) const {
    unsigned int i = 0;
    if (argc != 0) {
        for (; i < argc; ++i) {
            if (!tr.IsParentTypeOf(GetVM().GetClassTraits(argv[i]))) {
                VM& vm = GetVM();
                vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
                return false;
            }
        }
        return true;
    }
    return true;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0720

// @f4 0x1422c0a60
// Scaleform::GFx::AS3::Impl::CompareFunct   as3_obj_vec_vectorbase.cpp:51
namespace f4m_1422c0a70 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class Value;

namespace Impl {
    // src: PC_PDB_2019 0x1422c0a70
    int CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
}

class CheckResult {
    bool ok;
public:
    CheckResult(bool b = false) : ok(b) {}
    operator bool() const { return ok; }
};

extern "C" void AS3_Value_ReleaseInternal(void* val);
extern "C" bool GFx_NumberUtil_IsNEGATIVE_ZERO(double v);
extern "C" bool GFx_NumberUtil_IsPOSITIVE_ZERO(double v);

class Value {
    friend int Impl::CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

public:
    enum KindType {
        kNotANumber = 0
    };

    unsigned long Flags;
    uint64_t Bonus;
    struct VU {
        uint64_t v[2];
    } value;

    Value() : Flags(0), Bonus(0) {}

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsWeakRef() const
    {
        return (Flags >> 9) & 1;
    }

    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    ~Value()
    {
        Release();
    }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    void AddRef() const
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    CheckResult Convert2Number(double& v) const;
    static const Value& GetUndefined();
};

class VM {
    friend int Impl::CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
    void ExecuteInternalUnsafe(const Value& funct, const Value& target, Value& result, unsigned int argc, const Value* argv, bool isNew);

public:
    char pad_00[0xa8];
    bool HandleException;
};

namespace NumberUtil {
    inline bool IsNEGATIVE_INFINITY(double v)
    {
        return *(const uint64_t*)&v == 0xfff0000000000000ULL;
    }
    inline bool IsPOSITIVE_INFINITY(double v)
    {
        return *(const uint64_t*)&v == 0x7ff0000000000000ULL;
    }
}

namespace Impl {

// src: PC_PDB_2019 0x1422c0a70
int CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b)
{
    Value result;
    Value argv[2] = { a, b };
    const Value& target = Value::GetUndefined();
    vm.ExecuteInternalUnsafe(Funct, target, result, 2, argv, false);
    if (!vm.HandleException)
    {
        double n;
        if (result.Convert2Number(n))
        {
            if (NumberUtil::IsNEGATIVE_INFINITY(n))
                return -1;
            if (NumberUtil::IsPOSITIVE_INFINITY(n))
                return 1;
            if (GFx_NumberUtil_IsNEGATIVE_ZERO(n))
                return -1;
            if (GFx_NumberUtil_IsPOSITIVE_ZERO(n))
                return 1;
            if (n != 0.0)
                return n < 0.0 ? -1 : 1;
        }
    }
    return 0;
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0a70

// @f4 0x1422ca170
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Insert   as3_obj_vec_vectorbase.h:947
namespace f4m_1422ca180 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t V1;
    uint64_t V2;

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), V1(other.V1), V2(other.V2)
    {
        other.AddRef();
    }

    ~Value()
    {
        Release();
    }

private:
    void AddRef() const {
        int f = static_cast<int>(Flags);
        if ((f & 0x1f) > 9) {
            if (static_cast<uint8_t>(static_cast<uint32_t>(f) >> 9) & 1) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

    void Release() {
        int f = static_cast<int>(Flags);
        if ((f & 0x1f) > 9) {
            if (static_cast<uint8_t>(static_cast<uint32_t>(f) >> 9) & 1) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void ReleaseInternal();
};

class ArrayBase {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

} // namespace AS3
} // namespace GFx

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Alloc, class SizePolicy>
struct ArrayDataDH {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;
    void InsertAt(unsigned __int64 index, const GFx::AS3::Value& val);
};

template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

template <class T>
class VectorBase : public ArrayBase {
protected:
    Scaleform::ArrayDH<T, 2, Scaleform::ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1422ca180
template <>
void VectorBase<Value>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i) {
        ValueA.InsertAt(pos + i, Value(argv[i]));
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ca180

// @f4 0x1422cd8a0
// Scaleform::GFx::AS3::VectorBase<long>::Resize   as3_obj_vec_vectorbase.h:402
namespace f4m_1422cd8b0 {
// src: PC_PDB_2019 0x1422cd8b0 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)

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

    void ThrowSecurityError(const Error& e);   // 0x1420d87c0, the name the shared symbols give this address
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
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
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
        if (CheckFixed()) {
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

template CheckResult VectorBase<long>::Resize(UPInt newSise);

}
}
}
}   // namespace f4m_1422cd8b0

// @f4 0x1422cda50
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Resize   as3_obj_vec_vectorbase.h:402
namespace f4m_1422cda60 {
// src: PDB 1.10.155

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(T* p) : pObject(p) {
        if (pObject) {
            ++pObject->RefCount;
        }
    }
    __forceinline Ptr<T>& operator=(const Ptr<T>& o) {
        if (o.pObject) {
            ++o.pObject->RefCount;
        }
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline ~Ptr() {
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize) {
            T* p = this->Data + oldSize;
            size_t cnt = newSize - oldSize;
            for (; cnt; --cnt, ++p) {
                ::new (p) T();
            }
        }
    }
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
struct StringManagerBuiltins {
    uint8_t unk00[0x68];
    ASStringNode NullNode;
};
struct StringManager {
    uint8_t unk00[0x208];
    StringManagerBuiltins* pBuiltins;
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class VM {
public:
    uint8_t unk00[0x10];
    StringManager* pStringManager;
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    CheckResult Resize_1422cda60(size_t newSize);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Resize_1422cda60(size_t newSize) {
    if (CheckFixed()) {
        size_t oldSize = V.Size;
        V.Resize(newSize);
        for (size_t i = oldSize; i < newSize; ++i) {
            V.Data[i] = Ptr<GFx::ASStringNode>(&pVM->pStringManager->pBuiltins->NullNode);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1422cda60

// @f4 0x1422cdba0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Resize   as3_obj_vec_vectorbase.h:402
namespace f4m_1422cdbb0 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
template <class ArrayData>
struct ArrayBase {
    ArrayData Data;
    void Resize(size_t newSize);
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    static const Value& GetNull();
    void AddRefInternal() const;
    void Assign(const Value& other);
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , V1(other.V1)
        , V2(other.V2)
    {
        if (other.GetKind() > 9) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayBase<ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    CheckResult Resize_1422cdbb0(size_t newSize);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Resize_1422cdbb0(size_t newSize) {
    if (CheckFixed()) {
        size_t oldSize = V.Data.Size;
        V.Resize(newSize);
        for (size_t i = oldSize; i < newSize; ++i) {
            V.Data.Data[i].Assign(Value(Value::GetNull()));
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1422cdbb0

// @f4 0x1422ce360
// Scaleform::GFx::AS3::VectorBase<long>::Set   as3_obj_vec_vectorbase.h:422
namespace f4m_1422ce370 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    void Resize(size_t newSize);
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    long VInt;
    uint8_t unk14[0x0c];

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465,
        eVectorFixedError = 0x466
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    __forceinline CheckResult ResizeInline(size_t newSize) {
        if (CheckFixed()) {
            size_t oldSize = V.Size;
            V.Resize(newSize);
            for (size_t i = oldSize; i < newSize; ++i) {
                V.Data[i] = 0;
            }
            return true;
        }
        return false;
    }
    CheckResult Set_1422ce370(uint32_t ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<long>::Set_1422ce370(
    uint32_t ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<uint32_t>(V.Size)) {
        if (!ResizeInline(ind + 1)) {
            return false;
        }
    }
    Value coerced;
    if (!tr.CoerceValue(v, coerced)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    V.Data[ind] = coerced.VInt;
    return true;
}
}   // namespace f4m_1422ce370

// @f4 0x1422ce520
// Scaleform::GFx::AS3::VectorBase<double>::Set   as3_obj_vec_vectorbase.h:422
namespace f4m_1422ce530 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    double VNumber;
    uint64_t unk18;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    CheckResult Resize(size_t newSize);
    CheckResult Set_1422ce530(uint32_t ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<double>::Set_1422ce530(
    uint32_t ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<uint32_t>(V.Size)) {
        if (!Resize(ind + 1)) {
            return false;
        }
    }
    Value coerced;
    if (!tr.CoerceValue(v, coerced)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    V.Data[ind] = coerced.VNumber;
    return true;
}
}   // namespace f4m_1422ce530

// @f4 0x1422ce650
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Set   as3_obj_vec_vectorbase.h:422
namespace f4m_1422ce660 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr<T>& operator=(T* p) {
        if (p) {
            ++p->RefCount;
        }
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
        pObject = p;
        return *this;
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    ASStringNode* VStr;
    uint64_t unk18;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    CheckResult Resize(size_t newSize);
    CheckResult Set_1422ce660(uint32_t ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Set_1422ce660(
    uint32_t ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<uint32_t>(V.Size)) {
        if (!Resize(ind + 1)) {
            return false;
        }
    }
    Value coerced;
    if (!tr.CoerceValue(v, coerced)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    V.Data[ind] = coerced.VStr;
    return true;
}
}   // namespace f4m_1422ce660

// @f4 0x1422ce7a0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Set   as3_obj_vec_vectorbase.h:422
namespace f4m_1422ce7b0 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    CheckResult Resize(size_t newSize);
    void SetUnsafe(unsigned long ind, const Value& v);
    CheckResult Set_1422ce7b0(unsigned long ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Set_1422ce7b0(
    unsigned long ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<unsigned long>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<unsigned long>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<unsigned long>(V.Size)) {
        if (!Resize(ind + 1)) {
            return false;
        }
    }
    Value coerced;
    if (!tr.CoerceValue(v, coerced)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    SetUnsafe(ind, coerced);
    return true;
}
}   // namespace f4m_1422ce7b0

// @f4 0x1422cf650
// Scaleform::GFx::AS3::VectorBase<double>::Unshift   as3_obj_vec_vectorbase.h:622
namespace f4m_1422cf660 {
namespace Scaleform {

struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorDH;
template<class T, class Alloc, class Policy> struct ArrayDataDH
{
    typedef T ValueType;
    T* Data;
};

template<class Storage> class ArrayBase
{
public:
    void InsertMultipleAt(size_t pos, size_t count, const typename Storage::ValueType& value);
    Storage Data;
};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> > {};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString
{
public:
    ~ASConstString() { pNode->Release(); }
    ASStringNode* pNode;
};
class ASString : public ASConstString {};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    union Extra { void* uiUnknown08; /* meaning unknown */ } Bonus;
    union VU {
        double VNumber;
        // Inferred from the two-pointer representation of a bound callable.
        struct { void* Function; void* Receiver; } Closure;
    } value;
};

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const;
};
}

class VM
{
public:
    enum ErrorID { TypeErrorID = 0x40a, FixedVectorErrorID = 0x466 }; // inferred names
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowSecurityError(const Error& error);
    void ThrowUninitializedError(const Error& error);
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class ArrayBase
{
public:
    CheckResult CheckFixed() const
    {
        if (Fixed) {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::FixedVectorErrorID, vm));
        }
        return !Fixed;
    }

    CheckResult OfCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned int i = 0; i < argc; ++i)
            if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[i])))
                return false;
        return true;
    }

    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        if (OfCorrectType(argc, argv, tr))
            return true;
        VM& vm = VMRef;
        vm.ThrowUninitializedError(VM::Error(VM::TypeErrorID, vm));
        return false;
    }

protected:
    virtual unsigned long GetArraySize() const = 0;
    bool Fixed; // inferred name
    VM& VMRef; // inferred name
};

template<class T>
class VectorBase : public ArrayBase
{
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
public:
    void Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);
};

// src: PC_PDB_2019 0x1422cf660
template<class T>
void VectorBase<T>::Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed() || !CheckCorrectType(argc, argv, tr))
        return;
    ValueA.InsertMultipleAt(0, argc, T());
    for (unsigned int i = 0; i < argc; ++i)
        ValueA.Data.Data[i] = argv[i].value.VNumber;
}

template void VectorBase<double>::Unshift(unsigned int, const Value* const, const ClassTraits::Traits&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cf660

// @f4 0x1422cf800
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Unshift   as3_obj_vec_vectorbase.h:622
namespace f4m_1422cf810 {
namespace Scaleform {

struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorDH;
template<class T, class Alloc, class Policy> struct ArrayDataDH
{
    typedef T ValueType;
    T* Data;
    size_t Size;
    void Resize(size_t);
};

template<class Storage> class ArrayBase
{
public:
    void InsertMultipleAt(size_t pos, size_t count, const typename Storage::ValueType& value);
    Storage Data;
};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> > {};

template<class C> class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString
{
public:
    ~ASConstString() { pNode->Release(); }
    ASStringNode* pNode;
};
class ASString : public ASConstString {};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    union Extra { void* uiUnknown08; /* meaning unknown */ } Bonus;
    struct VU {
        union {
            long VInt;
            ASStringNode* VStr;
            void* Object; // inferred from the object representation
        };
        void* uiUnknown18; // meaning unknown
    } value;
};

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const;
};
}

class VM
{
public:
    enum ErrorID { TypeErrorID = 0x40a, FixedVectorErrorID = 0x466 }; // inferred names
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowSecurityError(const Error& error);
    void ThrowUninitializedError(const Error& error);
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class ArrayBase
{
public:
    CheckResult CheckFixed() const
    {
        if (Fixed) {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::FixedVectorErrorID, vm));
        }
        return !Fixed;
    }

    CheckResult OfCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned int i = 0; i < argc; ++i)
            if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[i])))
                return false;
        return true;
    }

    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        if (OfCorrectType(argc, argv, tr))
            return true;
        VM& vm = VMRef;
        vm.ThrowUninitializedError(VM::Error(VM::TypeErrorID, vm));
        return false;
    }

protected:
    virtual unsigned long GetArraySize() const = 0;
    bool Fixed; // inferred name
    VM& VMRef; // inferred name
};

template<class T>
class VectorBase : public ArrayBase
{
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
public:
    void Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);
};

// src: PC_PDB_2019 0x1422cf810
template<class T>
void VectorBase<T>::Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed() || !CheckCorrectType(argc, argv, tr))
        return;
    ValueA.InsertMultipleAt(0, argc, T());
    for (unsigned int i = 0; i < argc; ++i)
        ValueA.Data.Data[i] = argv[i].value.VStr;
}

template void VectorBase<Ptr<ASStringNode> >::Unshift(unsigned int, const Value* const, const ClassTraits::Traits&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cf810

// @f4 0x1422cf950
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Unshift   as3_obj_vec_vectorbase.h:622
namespace f4m_1422cf960 {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;

// src: reasoned from the string node's release operation
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode(); // src: PC_PDB_2019 0x1421aca00
};

class ASString
{
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

private:
    ASStringNode* pNode; // src: reasoned from the string destructor
};

namespace AS3
{
namespace ClassTraits
{
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const; // src: PC_PDB_2019 0x1420b4e80
};
}

class WeakProxy;
class Object;

// src: PC_PDB_2019 0x1422cf960
class Value
{
public:
    Value() : Flags(0)
    {
        Bonus.pWeakProxy = 0;
    }

    ~Value()
    {
        if (GetKind() > LastPrimitiveKind)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

private:
    enum Kind { LastPrimitiveKind = 9, KindMask = 0x1f };
    enum { WeakRefBit = 9 }; // src: reasoned from the release tests

    Kind GetKind() const { return static_cast<Kind>(Flags & KindMask); }
    bool IsWeakRef() const { return static_cast<unsigned char>(Flags >> WeakRefBit) & 1; }

    void ReleaseInternal(); // src: PC_PDB_2019 0x1420c6890
    void ReleaseWeakRef(); // src: PC_PDB_2019 0x1420c6b30

    unsigned long Flags;
    union Extra
    {
        WeakProxy* pWeakProxy;
    } Bonus;
    union VU
    {
        struct
        {
            Object* pReceiver;
            Object* pFunction;
        } Closure;
        double Number;
        ASStringNode* pString;
    } value;
};

class VM
{
public:
    // src: reasoned from the fixed-vector and type checks
    enum ErrorID
    {
        TypeCheckFailedError = 1034,
        VectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm); // src: PC_PDB_2019 0x14205fb80

    private:
        ErrorID ID;
        ASString Message;
    };

    const ClassTraits::Traits& GetClassTraits(const Value& value) const; // src: PC_PDB_2019 0x1420a3550
    void ThrowSecurityError(const Error& error) throw(); // Q14: exception specification for temporary cleanup. src: PC_PDB_2019 0x1420d87c0
    void ThrowUninitializedError(const Error& error) throw(); // Q14: exception specification for temporary cleanup. src: PC_PDB_2019 0x1420d8800
};

// src: PC_PDB_2019 0x1422c07e0
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();

    // src: PC_PDB_2019 0x1422c07e0
    // Q14: This check is inlined into the vector operation.
    __forceinline CheckResult CheckFixed() const
    {
        if (Fixed)
        {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::VectorFixedError, vm));
        }
        return CheckResult(!Fixed);
    }

    // src: PC_PDB_2019 0x1422c0720
    // Q14: This check is inlined into the vector operation.
    __forceinline CheckResult CheckCorrectType(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned index = 0; index < argc; ++index)
        {
            const VM& vm = *pVM;
            const ClassTraits::Traits& valueTraits = vm.GetClassTraits(argv[index]);
            if (!tr.IsParentTypeOf(valueTraits))
            {
                VM& vm = *pVM;
                vm.ThrowUninitializedError(VM::Error(VM::TypeCheckFailedError, vm));
                return CheckResult(false);
            }
        }
        return CheckResult(true);
    }

protected:
    bool Fixed; // src: reasoned from the fixed-vector error
    VM* pVM; // src: reasoned from the VM member calls
};
}
}

class MemoryHeap;

// src: PC_PDB_2019 0x1422ca7c0
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorDH;

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH
{
    T* Data;
    size_t Size;
    SizePolicy Policy;
    MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    void InsertMultipleAt(size_t index, size_t count, const GFx::AS3::Value& value) throw(); // Q14: exception specification for temporary cleanup. src: PC_PDB_2019 0x1422ca7c0

protected:
    ArrayData Data;
};

template <class T, int Stat, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, SizePolicy> >
{
};

namespace GFx
{
namespace AS3
{
template <class T>
class VectorBase : public ArrayBase
{
public:
    void Unshift(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr);

protected:
    void SetUnsafe(unsigned long index, const Value& value); // src: PC_PDB_2019 0x1422cee10

private:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA; // src: PC_PDB_2019 0x1422cf960
};

// src: PC_PDB_2019 0x1422cf960
template <>
void VectorBase<Value>::Unshift(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (CheckFixed() && CheckCorrectType(argc, argv, tr))
    {
        ValueA.InsertMultipleAt(0, argc, Value());

        for (unsigned index = 0; index < argc; ++index)
            SetUnsafe(index, argv[index]);
    }
}
}
}
}
}   // namespace f4m_1422cf960
