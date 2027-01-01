#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <memory>
#include <new>
#include <utility>
#include <stdint.h>
#include <functional>
#include "BSTArray.h"

// @f4 0x142780480
// BSAutoLock<BSScript::Struct,BSAutoLockDefaultPolicy>::BSAutoLock<BSScript::Struct,BSAutoLockDefaultPolicy>   bsautolock.h:99
namespace f4m_142780490 {
uint64_t BSSpinLock_Lock(uint64_t, uint32_t);

uint64_t BSAutoLock_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    BSSpinLock_Lock(arg2 + 0x4, 0);
    return arg1;
}
}   // namespace f4m_142780490

// @f4 0x1427822b0
// std::_Func_class<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std:   functional:515
namespace f4m_1427822c0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1427822c0

// @f4 0x1427822e0
// std::_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:515
namespace f4m_1427822f0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1427822f0

// @f4 0x142782310
// std::_Func_class<bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:515
namespace f4m_142782320 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142782320

// @f4 0x1427823c0
// std::function<BSScript::Variable * __cdecl(BSScript::Variable &)>::~function<BSScript::Variable * __cdecl(BSScript::Variable &)>   functional:637
namespace f4m_1427823d0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1427823d0

// @f4 0x142782410
// std::function<void __cdecl(BSScript::Variable &)>::~function<void __cdecl(BSScript::Variable &)>   functional:637
namespace f4m_142782420 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_2();
};

void ObjectStub::std_function_dtor_2()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_142782420

// @f4 0x142782460
// std::function<bool __cdecl(BSScript::Variable const &)>::~function<bool __cdecl(BSScript::Variable const &)>   functional:637
namespace f4m_142782470 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_3();
};

void ObjectStub::std_function_dtor_3()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_142782470

// @f4 0x142782530
// std::_Func_class<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_142782540 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_142782540

// @f4 0x142782550
// std::_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_142782560 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call_2(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_142782560

// @f4 0x142782570
// std::_Func_class<bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_142782580 {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call(); }

struct FuncImpl_142782580 {
    virtual void dummy0();
    virtual void dummy1();
    virtual void Invoke();
};

struct Holder_142782580 {
    char pad[0x18];
    FuncImpl_142782580* impl;
};

void std_Func_class_op_call_3(Holder_142782580* self) {
    if (!self->impl)
        std::_Xbad_function_call();
    self->impl->Invoke();
}
}   // namespace f4m_142782580

// @f4 0x1427846d0
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::AddN   bstarray.inl:714
namespace f4m_1427846e0 {
namespace BSScript
{
    // A value's type: a small type code, or a pointer to a complex type.
    union TypeInfo_1427846e0
    {
        TypeInfo_1427846e0(uint32_t code)
        {
            raw = 0;
            this->code = code;
        }

        uint32_t code;
        uint64_t raw;
    };

    // src: RTTI
    class Variable
    {
    public:
        Variable(const Variable& other) : type(0), value(0) { BSScript_Variable_Assign(other); }
        void BSScript_Variable_Assign(const Variable& other) throw(); // assignment

        TypeInfo_1427846e0 type;  // 0x00
        uint64_t           value; // 0x08
    };
}

// Grows the array to hold at least count items.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

struct VariableArray_1427846e0 : BSTArrayHeapAllocator, BSTArrayBase
{
    int32_t BSTArray_AddN(const BSScript::Variable& value, uint32_t count);
};

// Appends count copies of the value; returns the index of the first one, or -1 when the array cannot grow.
int32_t VariableArray_1427846e0::BSTArray_AddN(const BSScript::Variable& value, uint32_t count)
{
    uint32_t first = size;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (!BSTArrayBase_SetAllocSize(this, functor, capacity, first + count, sizeof(BSScript::Variable)))
    {
        return -1;
    }
    BSScript::Variable* item = static_cast<BSScript::Variable*>(data) + size;
    if (count)
    {
        uint64_t remaining = count;
        do
        {
            new (item) BSScript::Variable(value);
            ++item;
        } while (--remaining);
    }
    size += count;
    return first;
}
}   // namespace f4m_1427846e0

// @f4 0x142784830
// BSScript::Object::GetBoundToSameCObject   bsscriptobject.h:409
namespace f4m_142784840 {
namespace BSScript {

class Object {
public:
    uint64_t GetHandle() const;                 // 0x1426ec110
    bool GetBoundToSameCObject(const Object& akOther) const;
};

}  // namespace BSScript

// The binding table consulted through its virtual slot 6.  src: reasoned name
struct BindingHost {
    virtual uint64_t slot0() = 0;
    virtual uint64_t slot1() = 0;
    virtual uint64_t slot2() = 0;
    virtual uint64_t slot3() = 0;
    virtual uint64_t slot4() = 0;
    virtual uint64_t slot5() = 0;
    virtual uint64_t slot6() = 0;
};

extern "C" BindingHost* BSScript_Object_pHandlePolicy;

// src: PC_PDB_2019 0x142784840
bool BSScript::Object::GetBoundToSameCObject(const Object& akOther) const
{
    const uint64_t handle = GetHandle();
    const uint64_t bound = BSScript_Object_pHandlePolicy->slot6();
    if (handle != bound && handle == akOther.GetHandle())
        return true;
    return false;
}
}   // namespace f4m_142784840

// @f4 0x142787470
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_142787480 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace f4m_142787480

// @f4 0x1427874d0
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1427874e0 {
struct BSScript_Variable;  // BSScript::Variable

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>
struct BSScript_VariableArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSScript_VariableArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace f4m_1427874e0

// @f4 0x142787570
// BSScript::Stack::QReturnValue   bsscriptstack.h:341
namespace f4m_142787580 {
struct Value_142787580 {
    uint32_t type;   // 00
    char pad04[4];
    void* data;      // 08
};
struct Object_142787580 {
    char pad00[0x70];
    char member[1];  // 70
};
void BSScript_Variable_Assign(Value_142787580* value, void* member);

// Builds the value from the member at +0x70.
Value_142787580* BSScript_Stack_QReturnValue(Object_142787580* object, Value_142787580* value)
{
    *reinterpret_cast<uint64_t*>(value) = 0;
    value->type = 0;
    value->data = 0;
    BSScript_Variable_Assign(value, object->member);
    return value;
}
}   // namespace f4m_142787580

// @f4 0x1427875a0
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1427875b0 {
// One script value: its type (a raw type id or a pointer to a complex type) and the raw value.  src: PDB 1.10.155
namespace BSScript
{
	struct Variable
	{
		struct TypeInfo
		{
			void* uData; // union of a raw type enum and a complex type pointer
		};

		TypeInfo VarType;
		uint64_t uiValue;
	};
}

// The engine's dynamic array of script values: the heap block first, then the element count.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* pBuffer() { return static_cast<T*>(data); }
};

// Releases one script value's contents.  src: PDB 1.10.155
void BSScript_Variable_Cleanup(BSScript::Variable* value);

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::Remove  // src: PDB 1.10.155
void BSTArray_Remove(BSTArray<BSScript::Variable, BSTArrayHeapAllocator>* array, unsigned int aiIndex, unsigned int aiHowMany)
{
	unsigned int iSize = array->size;
	if (aiHowMany == iSize) {
		BSScript::Variable* pBuffer = array->pBuffer();
		if (pBuffer != nullptr) {
			if (iSize != 0) {
				for (__int64 i = iSize; i != 0; --i)
					BSScript_Variable_Cleanup(pBuffer++);
			}
			array->size = 0;
		}
	} else {
		BSScript::Variable* pBuffer = array->pBuffer() + aiIndex;
		if (aiHowMany != 0) {
			for (__int64 j = aiHowMany; j != 0; --j)
				BSScript_Variable_Cleanup(pBuffer++);
		}
		array->MoveItems(array->pBuffer(), aiIndex, aiIndex + aiHowMany, array->size - aiIndex - aiHowMany, sizeof(BSScript::Variable));
		array->size -= aiHowMany;
	}
}
}   // namespace f4m_1427875b0

// @f4 0x1427876a0
// BSScript::Array::RemoveLastElement   bsscriptarray.h:95
namespace f4m_1427876b0 {
struct ScriptValue {
    uint64_t type;
    uint64_t payload;
};

void BSScript_Variable_Cleanup(ScriptValue*);

struct ScriptValueStack {
    uint64_t stackState[3];
    ScriptValue* values;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t size;

    void BSScript_Array_RemoveLastElement();
};

void ScriptValueStack::BSScript_Array_RemoveLastElement()
{
    BSScript_Variable_Cleanup(&values[size - 1]);
    --size;
}
}   // namespace f4m_1427876b0

// @f4 0x1427876d0
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1427876e0 {
struct BSScript_Variable;  // BSScript::Variable
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>
struct BSScript_VariableArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSScript_VariableArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace f4m_1427876e0

// @f4 0x142788010
// std::_Func_class<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Empty   functional:515
namespace f4m_142788020 {
class NiRefObject {
public:
    bool IsNull();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::IsNull()
{
    return reference == 0;
}
}   // namespace f4m_142788020

// @f4 0x142788020
// std::_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Empty   functional:515
namespace f4m_142788030 {
class NiRefObject {
public:
    bool std_Func_class_Empty();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty()
{
    return reference == 0;
}
}   // namespace f4m_142788030

// @f4 0x1427881b0
// std::_Func_class<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_1427881c0 {
class NiPointer {
public:
    bool std_Func_class_Local();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local()
{
    return pointer == this;
}
}   // namespace f4m_1427881c0

// @f4 0x1427881c0
// std::_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_1427881d0 {
class NiPointer {
public:
    bool std_Func_class_Local_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_2()
{
    return pointer == this;
}
}   // namespace f4m_1427881d0

// @f4 0x1427881d0
// std::_Func_class<bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_1427881e0 {
class NiPointer {
public:
    bool std_Func_class_Local_3();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_3()
{
    return pointer == this;
}
}   // namespace f4m_1427881e0

// @f4 0x142788690
// std::_Func_class<BSScript::Variable *,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_1427886a0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1427886a0

// @f4 0x1427886c0
// std::_Func_class<void,BSScript::Variable &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_1427886d0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1427886d0

// @f4 0x1427886f0
// std::_Func_class<bool,BSScript::Variable const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_142788700 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142788700
