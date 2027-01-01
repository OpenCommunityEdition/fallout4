#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <emmintrin.h>
#include <stdlib.h>
#include "BSFixedString.h"
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x1426ebf90
// BSScript::Object::~Object   bsscriptobject.cpp:48
namespace f4m_1426ebfa0 {
// BSScript_Object_dtor: destructor body of a script struct instance. When its variables were
// constructed, clears each of them (the count comes from the struct type) and drops the
// constructed flags; then releases the lock handle, the name and the type.

struct ScriptVariable
{
    unsigned char pad00[0x10];
};

class ScriptStructType
{
public:
    virtual ~ScriptStructType() throw();

    volatile long refCount;
};

uint32_t BSScript_ObjectTypeInfo_GetVariableCount(ScriptStructType* a_type) throw();
void BSScript_Variable_Cleanup(ScriptVariable* a_variable) throw();

struct NameString
{
    ~NameString() throw();

    void* data;
};

void BSFixedString_dtor(NameString* a_name) throw();

inline NameString::~NameString() throw()
{
    BSFixedString_dtor(this);
}

struct TypeRef
{
    ~TypeRef() throw()
    {
        ScriptStructType* counted = type;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
            delete counted;
        }
    }

    ScriptStructType* type;
};

struct LockCount
{
    volatile long count;
};

struct TaggedLockRef
{
    ~TaggedLockRef() throw()
    {
        LockCount* lock = reinterpret_cast<LockCount*>(bits & ~static_cast<uint64_t>(1));
        if (lock) {
            _InterlockedDecrement(&lock->count);
        }
    }

    uint64_t bits;
};

struct ScriptStructInstance
{
    void BSScript_Object_dtor();

    uint32_t flags;
    uint32_t pad04;
    TypeRef type;
    NameString name;
    TaggedLockRef lock;
    unsigned char pad20[0x10];
    ScriptVariable variables[1];
};

void ScriptStructInstance::BSScript_Object_dtor()
{
    if (flags & 1) {
        uint32_t count = BSScript_ObjectTypeInfo_GetVariableCount(type.type);
        for (uint32_t i = 0; i < count; ++i) {
            BSScript_Variable_Cleanup(&variables[i]);
        }
        flags &= ~3u;
    }
    lock.~TaggedLockRef();
    name.~NameString();
    type.~TypeRef();
}
}   // namespace f4m_1426ebfa0

// @f4 0x1426ec030
// BSScript::Object::CastToString   bsscriptobject.cpp:445
namespace f4m_1426ec040 {
class BSFixedString
{
public:
    BSFixedString();
    const char* QString() const;
    void* data;
};

void BSFixedString_dtor(BSFixedString* str);

int BSsprintf(char* buffer, uint64_t size, const char* format, ...);

class VirtualMachine_1426ec040
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void GetHandleString(uint64_t handle, BSFixedString& out);
};

extern VirtualMachine_1426ec040* BSScript_Object_pHandlePolicy;

namespace BSScript
{
    class Object
    {
    public:
        uint64_t GetHandle() const;
        void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;

        uint32_t flags;
        void* pType;
        BSFixedString sCurrentState;
        void* pLockStructure;
        uint64_t hHandle;
        uint32_t uiRefCountAndHandleLock;
    };
}

struct ObjectTypeInfo_1426ec040
{
    void* unk00;
    void* unk08;
    BSFixedString name;
};

// src: PC_PDB_2019 0x1426ec040
void BSScript::Object::CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const
{
    BSFixedString shandleString;
    BSScript_Object_pHandlePolicy->GetHandleString(GetHandle(), shandleString);
    if (abObjectHandleOnly) {
        const char* handleText = shandleString.QString();
        strcpy_s(asBuffer, auiBufferSize, handleText);
    } else {
        BSsprintf(asBuffer, auiBufferSize, "[%s <%s>]",
                  static_cast<ObjectTypeInfo_1426ec040*>(pType)->name.QString(), shandleString.QString());
    }
    BSFixedString_dtor(&shandleString);
}
}   // namespace f4m_1426ec040

// @f4 0x1426ec100
// BSScript::Object::GetHandle   bsscriptobject.cpp:462
namespace f4m_1426ec110 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class Notifier_1426ec110
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Notify();      // slot 6 (0x30)
};

extern Notifier_1426ec110* BSScript_Object_pHandlePolicy;

struct Owner_1426ec110
{
    char pad00[0x20];
    void* value;                // 0x20
    volatile long lock;         // 0x28

    void* BSScript_Object_GetHandle();
};

void* Owner_1426ec110::BSScript_Object_GetHandle()
{
    BSScript_Object_pHandlePolicy->Notify();
    uint32_t spins = 0;
    for (;;)
    {
        long state = lock;
        if (state < 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
            continue;
        }
        uint32_t locked = state | 0x80000000u;
        if (_InterlockedCompareExchange(&lock, locked, state) == state)
        {
            _mm_mfence();
            void* result = value;
            _mm_mfence();
            lock = state;
            return result;
        }
    }
}
}   // namespace f4m_1426ec110

// @f4 0x1426ec180
// BSScript::Object::PreSave   bsscriptobject.cpp:60
namespace f4m_1426ec190 {
class DispatchInterface1426ec190_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Internal_WritableStringTable_AddToStringTable(uint64_t, uint64_t);
class DispatchInterface1426ec190_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Internal_WritableTypeTable_AddToTypeTable(uint64_t, uint64_t, uint64_t);
uint64_t BSScript_ObjectTypeInfo_GetVariableCount(uint64_t);
uint64_t BSScript_Variable_PreSave(uint64_t, uint64_t);

uint64_t BSScript_Object_PreSave(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult271 = reinterpret_cast<DispatchInterface1426ec190_1b*>(arg2)->Invoke();
    Internal_WritableStringTable_AddToStringTable(callResult271, arg1 + 0x10);
    const uint64_t callResult511 = reinterpret_cast<DispatchInterface1426ec190_33*>(arg2)->Invoke();
    const uint64_t callResult671 = Internal_WritableTypeTable_AddToTypeTable(callResult511, arg1 + 0x8, arg2);
    const uint8_t value721 = *reinterpret_cast<const uint8_t*>(arg1);
    if ((value721 & 1) == 0) {
        return callResult671;
    } else {
        const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult811 = BSScript_ObjectTypeInfo_GetVariableCount(value771);
        if (static_cast<uint32_t>(callResult811) == 0) {
            return callResult811;
        } else {
            uint64_t loopValue1 = (arg1 + 0x30);
            uint64_t loopValue2 = static_cast<uint64_t>(static_cast<uint32_t>(callResult811));
            for (;;) {
                const uint64_t callResult1021 = BSScript_Variable_PreSave(loopValue1, arg2);
                loopValue1 = (loopValue1 + 16);
                loopValue2 = (loopValue2 - 1);
                if (loopValue2 != 0) {
                    continue;
                } else {
                    return callResult1021;
                }
            }
        }
    }
}
}   // namespace f4m_1426ec190

// @f4 0x1426ed150
// BSScript::Object::IncRef   bsscriptobject.cpp:340
namespace f4m_1426ed160 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

class Manager_1426ed160
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c();
    virtual void Init(void* arg);   // 0x68
};

extern Manager_1426ed160* BSScript_Object_pHandlePolicy;

struct Object_1426ed160
{
    char pad00[0x20];
    void* arg;                      // 0x20
    volatile long state;            // 0x28

    void BSScript_Object_IncRef();
};

struct SpinWait_1426ed160
{
    SpinWait_1426ed160() : count(0) {}
    void Wait()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    uint32_t count;
};

void Object_1426ed160::BSScript_Object_IncRef()
{
    SpinWait_1426ed160 spin;
    _mm_mfence();
    for (;;)
    {
        long s = state;
        if (s < 0)
            spin.Wait();
        else if (s == 1)
        {
            if (_InterlockedCompareExchange(&state, 0x80000001, 1) == 1)
            {
                _mm_mfence();
                BSScript_Object_pHandlePolicy->Init(arg);
                _mm_mfence();
                state = 2;
                return;
            }
        }
        else if (_InterlockedCompareExchange(&state, s + 1, s) == s)
            return;
    }
}
}   // namespace f4m_1426ed160

// @f4 0x1426ed200
// BSScript::Object::DecRef   bsscriptobject.cpp:390
namespace f4m_1426ed210 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual void vf00();
        virtual void vf01();
        virtual void vf02();
        virtual void vf03();
        virtual void vf04();
        virtual void vf05();
        virtual void vf06();
        virtual void vf07();
        virtual void vf08();
        virtual void vf09();
        virtual void vf10();
        virtual void vf11();
        virtual void vf12();
        virtual void vf13();
        virtual void ReleaseHandle(uint64_t auiHandle);
    };

    class Object
    {
    public:
        unsigned int DecRef();

        uint32_t flags;
        void* pType;
        const char* sCurrentState;
        void* pLockStructure;
        uint64_t hHandle;
        volatile long uiRefCountAndHandleLock;
    };
}

extern BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

struct BSSpinWait
{
    uint32_t uiSpinCount;

    BSSpinWait() : uiSpinCount(0) {}

    void Wait()
    {
        if (uiSpinCount < 10000)
        {
            ++uiSpinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 0x1426ed210
unsigned int BSScript::Object::DecRef()
{
    BSSpinWait spin;
    for (;;)
    {
        long iOld = uiRefCountAndHandleLock;
        if (iOld < 0)
        {
            spin.Wait();
        }
        else if (iOld == 2)
        {
            if (_InterlockedCompareExchange(&uiRefCountAndHandleLock, static_cast<long>(0x80000002), 2) == 2)
            {
                _mm_mfence();
                BSScript_Object_pHandlePolicy->ReleaseHandle(hHandle);
                _mm_mfence();
                uiRefCountAndHandleLock = 1;
                return 1;
            }
        }
        else
        {
            long iNew = iOld - 1;
            if (_InterlockedCompareExchange(&uiRefCountAndHandleLock, iNew, iOld) == iOld)
            {
                return static_cast<unsigned int>(iNew);
            }
        }
    }
}
}   // namespace f4m_1426ed210

// @f4 0x1426ed2b0
// BSScript::Object::GetInUse   bsscriptobject.cpp:541
namespace f4m_1426ed2c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSStringPool {
class Entry;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
};

namespace BSScript {
class ObjectTypeInfo;

class Object {
public:
    bool GetInUse(unsigned refsToIgnore) const;

private:
    uint32_t flagsAndInitializationCount;
    BSTSmartPointer<ObjectTypeInfo> type;
    BSFixedString currentState;
    uintptr_t taggedRunningStack;
    uint64_t handle;
    volatile uint32_t refCountAndHandleLock;
};

// src: PC_PDB_2019 0x1426ed2c0
bool Object::GetInUse(unsigned refsToIgnore) const
{
    unsigned yields = 0;
    bool haveCount = false;
    bool inUse = false;
    while (!haveCount) {
        const unsigned count = refCountAndHandleLock;
        if (count & 0x80000000u) {
            if (yields < 10000) {
                ++yields;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            inUse = count > refsToIgnore + 1;
            haveCount = true;
        }
    }
    return inUse;
}
}
}   // namespace f4m_1426ed2c0

// @f4 0x1426ed310
// BSScript::Object::Object   bsscriptobject.cpp:41
namespace f4m_1426ed320 {
extern "C" void BSFixedString_ctor(void* self);
extern "C" void* BSScript_Object_pHandlePolicy;

struct Cls_1426ed320 {
    uint32_t flags;
    uint32_t unk04;
    void* unk08;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
    uint32_t unk28;
};

struct RefCounted_1426ed320 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" Cls_1426ed320* BSScript_Object_ctor(Cls_1426ed320* self, void** src, void* r8, uint32_t r9)
{
    self->flags = (r9 * 8) | 4;
    void* p = *src;
    self->unk08 = p;
    void* q = *src;
    if (q != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted_1426ed320*>(q)->refCount);
    }
    BSFixedString_ctor(&self->unk10);
    self->unk18 = nullptr;
    void** vtbl = *reinterpret_cast<void***>(r8);
    void* result = reinterpret_cast<void*(*)(void*)>(vtbl[6])(r8);
    self->unk28 = 0;
    self->unk20 = result;
    BSScript_Object_pHandlePolicy = r8;
    return self;
}
}   // namespace f4m_1426ed320

// @f4 0x1426ed380
// BSScript::Object::TryLockForRunning   bsscriptobject.cpp:572
namespace f4m_1426ed390 {
struct RefCounted {
    long refCount;
};

struct Slot {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* value;
};

// BSScript_Object_TryLockForRunning: installs a value in an empty slot (taking a reference), or reports whether the slot already holds it
// (plain or with the low tag bit).  src: reasoned name (placeholder kept)
bool BSScript_Object_TryLockForRunning(Slot* slot, RefCounted* value)
{
    RefCounted* previous = (RefCounted*)_InterlockedCompareExchangePointer(&slot->value, value, 0);
    if (previous == 0) {
        if (value)
            _InterlockedIncrement(&value->refCount);
    } else if (previous != value && previous != (RefCounted*)((uintptr_t)value | 1)) {
        return false;
    }
    return true;
}
}   // namespace f4m_1426ed390

// @f4 0x1426ed3b0
// BSScript::Object::UnlockForRunning   bsscriptobject.cpp:599
namespace f4m_1426ed3c0 {
// src: PC_PDB_2019 0x1426ed3c0 (declaration types; members are read and written at byte offsets)

// Atomically replaces *dest with value when it still holds expected; otherwise loads its current value into expected.
inline bool CompareExchange1426ed3c0(volatile int64_t* dest, int64_t value, int64_t& expected)
{
    int64_t previous = _InterlockedCompareExchange64(dest, value, expected);
    if (previous == expected) {
        return true;
    }
    expected = previous;
    return false;
}

namespace BSScript {

    class Stack {
    public:
        volatile long refCount;  // 00: BSIntrusiveRefCounted

        void DecRef() { _InterlockedDecrement(&refCount); }
    };

    class Object {
    public:
        uint32_t flags;            // 00
        void* type;                // 08: BSTSmartPointer<ObjectTypeInfo>
        void* currentState;        // 10: BSFixedString
        volatile int64_t lockStructure;  // 18: owning stack, low bit kept

    private:
        void UnlockForRunning(Stack* stack);
    };

    void Object::UnlockForRunning(Stack* stack)
    {
        if (stack) {
            int64_t current = lockStructure;
            do {
                if ((Stack*)(current & ~1ll) != stack) {
                    return;
                }
            } while (!CompareExchange1426ed3c0(&lockStructure, current & 1, current));
            stack->DecRef();
        }
    }

}
}   // namespace f4m_1426ed3c0

// @f4 0x1426ed3f0
// BSScript::Object::LockForReset   bsscriptobject.cpp:634
namespace f4m_1426ed400 {
struct Object_1426ed400 {
    char pad00[0x18];
    volatile long flags;  // 18
};

// Sets bit 0 of the flags at +0x18 atomically.
void BSScript_Object_LockForReset(Object_1426ed400* object)
{
    long old;
    do {
        old = object->flags;
    } while (_InterlockedCompareExchange(&object->flags, old | 1, old) != old);
}
}   // namespace f4m_1426ed400

// @f4 0x1426ed420
// BSScript::Object::UnlockForReset   bsscriptobject.cpp:640
namespace f4m_1426ed430 {
struct Object_1426ed430 {
    char pad00[0x18];
    volatile long flags;  // 18
};

// Clears bit 0 of the flags at +0x18 atomically.
void BSScript_Object_UnlockForReset(Object_1426ed430* object)
{
    long old;
    do {
        old = object->flags;
    } while (_InterlockedCompareExchange(&object->flags, old & ~1, old) != old);
}
}   // namespace f4m_1426ed430

// @f4 0x1426ed450
// BSScript::Object::Construct   bsscriptobject.cpp:646
namespace f4m_1426ed460 {
// src: PC_PDB_2019 (fixed string constructor, destructor, and assignment)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& other);

    static const BSFixedString& QEmptyString();

    bool operator!=(const BSFixedString& other) const { return entry != other.entry; }

private:
    const void* entry; // src: reasoned name for the interned string entry
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern void QEmptyString_2_destroy_empty();
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);

inline const BSFixedString& BSFixedString::QEmptyString()
{
    const unsigned int guard = DAT_1458d4178;
    if ((guard & 1u) == 0) {
        DAT_1458d4178 = guard | 1u;
        BSFixedString_ctor_2(&DAT_1458d4170, "");
        atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

// src: RTTI (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted
{
    long refCount; // src: reasoned name for the intrusive reference count
};

// src: PC_PDB_2019 (intrusive smart pointer type in Object)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* const& get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr; // src: reasoned name for the owned pointer
};

namespace BSScript
{
class Variable;

// src: PC_PDB_2019 (ObjectTypeInfo member functions)
class ObjectTypeInfo : public BSIntrusiveRefCounted
{
public:
    virtual ~ObjectTypeInfo();
    const BSFixedString& QInitialState() const;
    void ConstructObjectMemberVars(Variable* variables) const;

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

    bool IsLinked() const { return linkState == kLinked; }
    const BSTSmartPointer<ObjectTypeInfo>& GetParent() const { return parentTypeInfo; }

private:
    enum { kLinked = 3 };

    // src: reasoned names for the type metadata and parent link
    struct PropertyGroups : BSTArrayHeapAllocator, BSTArrayBase {};

    BSFixedString name;
    BSTSmartPointer<ObjectTypeInfo> parentTypeInfo;
    BSFixedString docString;
    PropertyGroups propertyGroups;
    unsigned int linkState : 2;
};

// src: PC_PDB_2019 (Object layout)
class Object
{
    void Construct();

    // src: reasoned name for the variables stored after the object header
    Variable* GetVariables() { return reinterpret_cast<Variable*>(this + 1); }

    unsigned int bConstructed : 1;
    unsigned int bInitialized : 1;
    unsigned int bValid : 1;
    unsigned int uiRemainingPropsToInit : 29;
    BSTSmartPointer<ObjectTypeInfo> pType;
    BSFixedString sCurrentState;
    void* pLockStructure;
    uint64_t hHandle;
    unsigned int uiRefCountAndHandleLock;
};
}

// src: PC_PDB_2019 0x1426ed460
void BSScript::Object::Construct()
{
    const BSTSmartPointer<ObjectTypeInfo>& rootType = pType;
    bValid = true;
    ObjectTypeInfo* type = rootType.get();
    if (type)
        type->IncRef();
    bool foundInitialState = false;
    while (type) {
        bValid = bValid && type->IsLinked();
        if (!foundInitialState) {
            sCurrentState = type->QInitialState();
            foundInitialState = sCurrentState != BSFixedString::QEmptyString();
        }
        ObjectTypeInfo* parent = type->GetParent().get();
        if (parent != type) {
            ObjectTypeInfo* previous = type;
            type = parent;
            if (parent)
                parent->IncRef();
            if (previous)
                previous->DecRef();
        }
    }

    if (bValid) {
        rootType->ConstructObjectMemberVars(GetVariables());
        bConstructed = true;
    }

    if (type)
        type->DecRef();
}
}   // namespace f4m_1426ed460

// @f4 0x1426ed590
// BSScript::Object::Reset   bsscriptobject.cpp:679
namespace f4m_1426ed5a0 {
uint64_t BSScript_ObjectTypeInfo_GetVariableCount(uint64_t);
void BSScript_Variable_Cleanup(uint64_t);
void BSScript_Object_Construct(uint64_t);

void BSScript_Object_Reset(uint32_t *argument1,int argument2)

{
  uint32_t value1;
  uint32_t *value2;
  uint64_t value3;
  
  if ((*argument1 & 1) != 0) {
    value1 = (uint32_t)(BSScript_ObjectTypeInfo_GetVariableCount((uint64_t)(*(uint64_t *)(argument1 + 2))));
    if (value1 != 0) {
      value3 = (uint64_t)value1;
      value2 = argument1 + 0xc;
      do {
        BSScript_Variable_Cleanup((uint64_t)(value2));
        value2 = value2 + 4;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    *argument1 = *argument1 & 0xfffffffc;
  }
  BSScript_Object_Construct((uint64_t)(argument1));
  *argument1 = *argument1 & 7 | argument2 * 8;
  return;
}
}   // namespace f4m_1426ed5a0

// @f4 0x1426ed610
// BSScript::Object::DestructVariables   bsscriptobject.cpp:690
namespace f4m_1426ed620 {
// src: modding community (BSScript::Variable, 16 bytes)
struct Variable_1426ed620
{
    uint64_t type;
    uint64_t value;
};

uint32_t BSScript_ObjectTypeInfo_GetVariableCount(void* info);               // the variable count
void     BSScript_Variable_Cleanup(Variable_1426ed620* variable); // clears a variable

// src: reasoned (a script object: flags, its type info and its variables)
struct ScriptObject_1426ed620
{
    void BSScript_Object_DestructVariables();

    uint32_t           flags;   // 0x00, bit 0: variables initialised
    uint32_t           unk04;
    void*              info;    // 0x08
    uint8_t            unk10[0x20];
    Variable_1426ed620 variables[1]; // 0x30
};

// Clears the variables when they were initialised, then clears the two low flags.
void ScriptObject_1426ed620::BSScript_Object_DestructVariables()
{
    if (flags & 1)
    {
        uint32_t count = BSScript_ObjectTypeInfo_GetVariableCount(info);
        if (count)
        {
            size_t remaining = count;
            Variable_1426ed620* variable = variables;
            do
            {
                BSScript_Variable_Cleanup(variable);
                ++variable;
            } while (--remaining);
        }
        flags &= ~3u;
    }
}
}   // namespace f4m_1426ed620

// @f4 0x1426ed670
// BSScript::Object::CountRefsToRef   bsscriptobject.cpp:707
namespace f4m_1426ed680 {
// One entry of the per-object work list; the loop walks these in place.
struct WorkItem {
    uint64_t key;
    uint64_t value;
};

// The global registry object exposes its version tag through a virtual slot.
struct Registry {
    virtual uint64_t slot0() = 0;
    virtual uint64_t slot1() = 0;
    virtual uint64_t slot2() = 0;
    virtual uint64_t slot3() = 0;
    virtual uint64_t slot4() = 0;
    virtual uint64_t slot5() = 0;
    virtual uint64_t versionTag() = 0;
};

extern "C" {
extern Registry* BSScript_Object_pHandlePolicy;
int BSScript_ObjectTypeInfo_GetVariableCount(void* source);
int BSScript_Variable_CountRefsToRef(WorkItem* item, void* arg2, void* arg3, uint32_t count);
}

struct Walker {
    uint8_t enabled;          // 0x00
    void* source;             // 0x08
    uint64_t reserved10;      // 0x10
    uint64_t reserved18;      // 0x18
    uint64_t tag;             // 0x20
    uint64_t reserved28;      // 0x28
    WorkItem items[1];        // 0x30
};

int BSScript_Object_CountRefsToRef(Walker* self, void* arg2, void* arg3, uint32_t arg4)
{
    int total = 0;
    if ((self->enabled & 1) && arg4 != 0) {
        if (self == arg2 || self->tag == BSScript_Object_pHandlePolicy->versionTag()) {
            int n = BSScript_ObjectTypeInfo_GetVariableCount(self->source);
            if (n != 0) {
                uint64_t remaining = (uint32_t)n;
                WorkItem* item = self->items;
                do {
                    total += BSScript_Variable_CountRefsToRef(item, arg2, arg3, arg4 - 1);
                    ++item;
                } while (--remaining != 0);
            }
        }
    }
    return total;
}
}   // namespace f4m_1426ed680

// @f4 0x1426ed710
// BSScript::Object::ClearCircularRefsToSelf   bsscriptobject.cpp:723
namespace f4m_1426ed720 {
uint64_t BSScript_ObjectTypeInfo_GetVariableCount(uint64_t);
uint64_t BSScript_Variable_ClearIfRefTo(uint64_t, uint64_t);

void BSScript_Object_ClearCircularRefsToSelf(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1);
    if ((value61 & 1) == 0) {
        return;
    } else {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult181 = BSScript_ObjectTypeInfo_GetVariableCount(value141);
        if (static_cast<uint32_t>(callResult181) == 0) {
            return;
        } else {
            uint64_t loopValue1 = arg1 + 0x30;
            uint64_t loopValue2 = static_cast<uint64_t>(static_cast<uint32_t>(callResult181));
            for (;;) {
                BSScript_Variable_ClearIfRefTo(loopValue1, arg1);
                loopValue1 = (loopValue1 + 16);
                loopValue2 = (loopValue2 - 1);
                if (loopValue2 != 0) {
                    continue;
                } else {
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_1426ed720

// @f4 0x1426ed770
// BSScript::Object::ClearRefVariables   bsscriptobject.cpp:734
namespace f4m_1426ed780 {
namespace BSScript {

// src: RTTI and the raw-type query
class IComplexType {
public:
    virtual ~IComplexType();
    virtual unsigned int GetRawType() const = 0;
};

// src: PC_PDB_2019 0x1404de1a0
class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kVar = 6,
        kStruct = 7,
        kObjectArray = 11,
        kStructArray = 17,
        kComplexType = 18
    };

    bool IsArray() const
    {
        return (rawType >= kObjectArray && rawType <= kStructArray) ||
               (rawType >= kComplexType && (typeBits & 1) != 0);
    }

    RawType GetRawType() const
    {
        if (rawType < kComplexType)
            return static_cast<RawType>(rawType);

        return static_cast<RawType>(QComplexTypePtr()->GetRawType() +
                                    (static_cast<unsigned int>(IsArray()) ? kObjectArray - kObject : 0));
    }

private:
    // src: reasoned names for the primitive code and tagged pointer
    union {
        unsigned int rawType;
        uintptr_t typeBits;
    };

    // src: PC_PDB_2019 0x1404de800
    const IComplexType* QComplexTypePtr() const
    {
        if (IsArray())
            return reinterpret_cast<const IComplexType*>(typeBits & ~uintptr_t(1));
        return reinterpret_cast<const IComplexType*>(typeBits);
    }
};

// src: PC_PDB_2019 0x1426f08c0
class Variable {
    friend class Object;

    TypeInfo type;  // src: reasoned name for the variable's type descriptor
    void* value;   // src: reasoned name for the variable's reference payload

    void ClearRefVariables();

    // src: PC_PDB_2019 0x1413e3730
    bool IsNone() const
    {
        const TypeInfo::RawType rawType = type.GetRawType();
        return rawType == TypeInfo::kNone ||
               ((type.IsArray() || rawType == TypeInfo::kObject ||
                 rawType == TypeInfo::kVar || rawType == TypeInfo::kStruct) &&
                value == nullptr);
    }
};

// src: PC_PDB_2019 0x1426f4290
class ObjectTypeInfo {
public:
    unsigned int GetVariableCount() const;
};

// src: PC_PDB_2019 0x1426ed780
class Object {
    unsigned int bConstructed : 1;
    unsigned int bInitialized : 1;
    unsigned int bValid : 1;
    unsigned int uiRemainingPropsToInit : 29;
    ObjectTypeInfo* pType;
    BSFixedString sCurrentState;
    void* pLockStructure;
    unsigned __int64 hHandle;
    unsigned int uiRefCountAndHandleLock;

    void ClearRefVariables();
};

// src: PC_PDB_2019 0x1426ed780
void Object::ClearRefVariables()
{
    if (!bConstructed)
        return;

    const unsigned int variableCount = pType->GetVariableCount();
    if (variableCount == 0)
        return;

    // The variables are stored immediately after the object.
    Variable* variable = reinterpret_cast<Variable*>(this + 1);
    size_t remaining = variableCount;
    do {
        if (!variable->IsNone())
            variable->ClearRefVariables();
        ++variable;
    } while (--remaining);
}

}
}   // namespace f4m_1426ed780

// @f4 0x1426ed9f0
// BSScript::Object::SetHandle   bsscriptobject.cpp:499
namespace f4m_1426eda00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct SharedValue;
struct SharedValueManager;

struct SharedValueDispatch
{
    std::aligned_storage<0x68, 8>::type managerMethods;
    void (*retain)(SharedValueManager*, SharedValue*);
    void (*release)(SharedValueManager*, SharedValue*);
};

struct SharedValueManager
{
    SharedValueDispatch* dispatch;
};

extern SharedValueManager* BSScript_Object_pHandlePolicy;

struct SharedValueSlot
{
    std::aligned_storage<0x20, 8>::type slotState;
    SharedValue* value;
    volatile long referenceState;

    union LockState
    {
        long word;
        struct Bits
        {
            unsigned references : 31;
            unsigned locked : 1;
        } bits;
    };

    long Lock()
    {
        struct WaitState
        {
            uint32_t yields;
            void Pause()
            {
                if (yields < 10000)
                {
                    ++yields;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
            }
        } wait = { 0 };
        long previous;
        for (;;)
        {
            previous = referenceState;
            if (previous < 0)
                wait.Pause();
            else
            {
                LockState desired;
                desired.word = previous;
                desired.bits.locked = true;
                if (_InterlockedCompareExchange(&referenceState, desired.word, previous) == previous)
                    break;
            }
        }
        _mm_mfence();
        return previous;
    }

    void Unlock(long previous)
    {
        _mm_mfence();
        referenceState = previous;
    }

    void BSScript_Object_SetHandle(SharedValue* replacement);
};

void SharedValueSlot::BSScript_Object_SetHandle(SharedValue* replacement)
{
    const long previous = Lock();
    if (static_cast<uint32_t>(previous) > 1)
    {
        BSScript_Object_pHandlePolicy->dispatch->retain(BSScript_Object_pHandlePolicy, replacement);
        BSScript_Object_pHandlePolicy->dispatch->release(BSScript_Object_pHandlePolicy, value);
    }
    value = replacement;
    Unlock(previous);
}
}   // namespace f4m_1426eda00

// @f4 0x1426edaa0
// BSScript::IHandleReaderWriter::~IHandleReaderWriter   bsscriptobject.cpp:785
namespace f4m_1426edab0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d8e310[];
}

void BSScript_IHandleReaderWriter_dtor(void* self)
{
    *(void**)self = DAT_142d8e310;
}
}   // namespace f4m_1426edab0

// @f4 0x1426edac0
// <lambda_aa508c0490b5d03f84e8df305b079f1d>::<lambda_aa508c0490b5d03f84e8df305b079f1d>   bsscriptobject.cpp:764
namespace f4m_1426edad0 {
struct Object_1426edad0
{
    Object_1426edad0& lambda_aa508c04_ctor(const Object_1426edad0& other);

    void* value; // 0x00
};

// Assignment.
Object_1426edad0& Object_1426edad0::lambda_aa508c04_ctor(const Object_1426edad0& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1426edad0

// @f4 0x1426edad0
// <lambda_aa508c0490b5d03f84e8df305b079f1d>::operator()   bsscriptobject.cpp:762
namespace f4m_1426edae0 {
extern "C" {
    uint64_t BSScript_Object_GetHandle(void* param);
}

bool lambda_aa508c04_op_call(void* self, void* param) {
    uint64_t result = BSScript_Object_GetHandle(param);
    return result == *(uint64_t*)self;
}
}   // namespace f4m_1426edae0

// @f4 0x1426edb20
// <lambda_c4dfd8b813eb5a6fb55e5f83560882ce>::operator()   bsscriptobject.cpp:766
namespace f4m_1426edb30 {
struct Arg1 {
    void* p0;
    uint32_t value;
    uint8_t padc[0x4];
    void* p10;
};

struct StackObj30 {
    char m0[0x400];
    void* m400;
    int m408;
};

extern void BSFixedString_ctor(void* str);
extern void BSFixedString_dtor(void* str);
extern void BSFixedString_op_shift_left(void* str, const char* text);
extern const char* BSFixedString_QString(void* str);
extern unsigned char DAT_142c4bb83[];
extern void* BSScript_Object_pHandlePolicy;
extern int BSsprintf_f(char* buffer, uint64_t size, const char* fmt, ...);
extern int BSStringT_SPrintF(char* out, const char* fmt, ...);
extern uint64_t BSScript_Object_GetHandle(void* obj);
extern void BSScript_ObjectTypeInfo_GetNameForVariable(void* obj, void* str, uint32_t value);

void lambda_c4dfd8b8_op_call(Arg1* apArg1, BSFixedString* apArg2)
{
    StackObj30 out;
    char sbuffer[0x400];
    BSFixedString name;
    BSFixedString type;
    void* object = *(void**)apArg1;
    BSFixedString_ctor(&name);
    void* vm = BSScript_Object_pHandlePolicy;
    void* vtbl = *(void**)vm;
    uint64_t handle = BSScript_Object_GetHandle(object);
    typedef void(*Fn)(void*, uint64_t, void*);
    ((Fn)((void**)vtbl)[0x78 / 8])(BSScript_Object_pHandlePolicy, handle, &name);
    const char* result3 = BSFixedString_QString(&name);
    const char* result4 = BSFixedString_QString((BSFixedString*)((uint8_t*)*(void**)((uint8_t*)object + 8) + 0x10));
    BSsprintf_f(sbuffer, 0x400, "[%s <%s>]", result4, result3);
    BSFixedString_dtor(&name);
    BSFixedString_ctor(&type);
    BSScript_ObjectTypeInfo_GetNameForVariable((void*)*(void**)((uint8_t*)*(void**)apArg1 + 8), &type, apArg1->value);
    void* zero = 0;
    *(void**)((uint8_t*)&out + 0x400) = zero;
    *(int*)((uint8_t*)&out + 0x408) = 0;
    const char* result6 = BSFixedString_QString(&type);
    BSStringT_SPrintF(out.m0, "%s%s.%s", apArg1->p10, sbuffer, result6);
    void* selected = out.m400 != 0 ? out.m400 : DAT_142c4bb83;
    BSFixedString_op_shift_left(apArg2, (const char*)selected);
    *(void**)((uint8_t*)&out + 0x400) = zero;
    BSFixedString_dtor(&type);
}
}   // namespace f4m_1426edb30

// @f4 0x1426ee0d0
// std::_Callable_obj<<lambda_aa508c0490b5d03f84e8df305b079f1d>,0>::_ApplyX<bool,BSScript::Object const &>   xrefwrap:431
namespace f4m_1426ee0e0 {
extern "C" {
    uint64_t BSScript_Object_GetHandle(void* param);
}

bool std_Callable_obj_ApplyX(void* self, void* param) {
    uint64_t result = BSScript_Object_GetHandle(param);
    return result == *(uint64_t*)self;
}
}   // namespace f4m_1426ee0e0

// @f4 0x1426ee120
// std::_Func_class<void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>,0>,BSTThreadS   functional:515
namespace f4m_1426ee130 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143079b48;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_c4dfd8b8 {
    explicit ScriptArrayCallbackImpl_c4dfd8b8(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_143079b48), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_c4dfd8b8_ResetAlloc_1426ee130(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_c4dfd8b8));
    function->impl = new (block) ScriptArrayCallbackImpl_c4dfd8b8(*lambda);
}
}   // namespace f4m_1426ee130

// @f4 0x1426ee1f0
// std::_Func_class<void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_c4dfd8b813eb5a6fb55e5f83560882ce> &,BSTThreadScrapSTLAllocator<void> >   functional:515
namespace f4m_1426ee200 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143079b48;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_c4dfd8b8 {
    explicit ScriptArrayCallbackImpl_c4dfd8b8(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_143079b48), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_c4dfd8b8_ResetAlloc_1426ee200(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_c4dfd8b8));
    function->impl = new (block) ScriptArrayCallbackImpl_c4dfd8b8(*lambda);
}
}   // namespace f4m_1426ee200

// @f4 0x1426ee400
// BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1426ee410 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BSScript_Stack_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSScript_Stack_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1426ee410

// @f4 0x1426ee460
// BSTThreadScrapFunction<bool __cdecl(BSScript::Object const &)>::~BSTThreadScrapFunction<bool __cdecl(BSScript::Object const &)>   bstscrapfunction.h:95
namespace f4m_1426ee470 {
struct F4Child {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Detach(bool notOwner);
};

struct F4Owner {
    uint8_t pad00[0x18];
    F4Child* child;         // +0x18
};

void BSTThreadScrapFunction_dtor(F4Owner* self)
{
    if (self->child != nullptr) {
        self->child->Detach(self->child != reinterpret_cast<F4Child*>(self));
        self->child = nullptr;
    }
    if (self->child != nullptr) {
        self->child->Detach(self->child != reinterpret_cast<F4Child*>(self));
        self->child = nullptr;
    }
}
}   // namespace f4m_1426ee470

// @f4 0x1426ee4e0
// std::_Func_class<bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Ni   functional:515
namespace f4m_1426ee4f0 {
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
}   // namespace f4m_1426ee4f0

// @f4 0x1426ee530
// std::function<bool __cdecl(BSScript::Object const &)>::~function<bool __cdecl(BSScript::Object const &)>   functional:637
namespace f4m_1426ee540 {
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
}   // namespace f4m_1426ee540

// @f4 0x1426ee5c0
// std::_Func_base<bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_1426ee5d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143079ac8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143079ac8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426ee5d0

// @f4 0x1426ee610
// std::_Func_impl<std::_Callable_obj<<lambda_aa508c0490b5d03f84e8df305b079f1d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_1426ee620 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_143079ac8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1426ee620 {
    const void* const* vftable;

    EventSink1426ee620* std_Func_impl_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1426ee620* EventSink1426ee620::std_Func_impl_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_143079ac8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1426ee620

// @f4 0x1426ee660
// std::_Func_impl<std::_Callable_obj<<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`sca
namespace f4m_1426ee670 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9bd48[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142c9bd48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426ee670

// @f4 0x1426ee6b0
// BSScript::Stack::`scalar deleting destructor'
namespace f4m_1426ee6c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Stack_dtor(void*, int);

void* BSScript_Stack_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_Stack_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1426ee6c0

// @f4 0x1426ee740
// BSScript::ObjectTypeInfo::QInitialState   bsscriptobjecttypeinfo.h:129
namespace f4m_1426ee750 {
extern const unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern unsigned DAT_1458d4178;

extern "C" void BSFixedString_ctor_2(void*, const void*);
extern "C" void atexit_f(void (*)());
extern "C" void QEmptyString_2_destroy_empty();

// Private layout: BSScript::ObjectTypeInfo is not in the shared headers.
// src: PDB 1.10.155 - bitfields packed into three 32-bit words.
struct ScriptObjectTypeInfo {
	char pad0[0x40];
	unsigned int linkedFlags;      // eLinkedValid(2), bConst(1), uiUserFlagCount(5), uiVariableCount(10), uiVariableUserFlagCount(6)
	unsigned int functionCounts;   // uiInitialValueCount(10), uiPropertyCount(10), uiStaticFunctionCount(9)
	unsigned int stateCounts;      // uiEmptyStateMemberFunctionCount(11), uiNamedStateCount(7), uiInitialState(7)
	char pad1[4];
	void* pData;
};

// BSScript::ObjectTypeInfo::QInitialState  // src: PDB 1.10.155
const BSFixedString* BSScript_ObjectTypeInfo_QInitialState(ScriptObjectTypeInfo* this_)
{
	if ((this_->linkedFlags & 3u) == 3u)
	{
		unsigned int states = this_->stateCounts;
		if (((states >> 7) & 0x3f800u) < (states & 0x3f800u))
		{
			unsigned int counts = this_->functionCounts;
			unsigned int userFlagCount = (this_->linkedFlags >> 3) & 0x1fu;
			unsigned int variableCount = (this_->linkedFlags >> 8) & 0x3ffu;
			unsigned int propertyCount = (counts >> 10) & 0x3ffu;
			unsigned int initialValueCount = counts & 0x3ffu;
			unsigned int staticFunctionCount = (counts >> 20) & 0x1ffu;
			unsigned int emptyStateMemberFunctionCount = states & 0x7ffu;
			unsigned int initialState = (states >> 18) & 0x7fu;
			unsigned __int64 index = 3ull * (3ull * propertyCount + variableCount + initialValueCount)
				+ 2ull * initialState
				+ userFlagCount + staticFunctionCount + emptyStateMemberFunctionCount;
			return (const BSFixedString*)this_->pData + index;
		}
	}
	if ((DAT_1458d4178 & 1u) == 0)
	{
		DAT_1458d4178 |= 1u;
		BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
		atexit_f(QEmptyString_2_destroy_empty);
	}
	return (const BSFixedString*)DAT_1458d4170;
}
}   // namespace f4m_1426ee750

// @f4 0x1426ee8a0
// BSTSmartPointerIntrusiveRefCount<BSScript::Stack>::Release   bstsmartpointer.h:428
namespace f4m_1426ee8b0 {
class MemoryManager;

struct ReferencedResourceStorag1426ee8b0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSScript_Stack_dtor(ReferencedResourceStorag1426ee8b0* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1426ee8b0(ReferencedResourceStorag1426ee8b0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BSScript_Stack_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1426ee8b0

// @f4 0x1426ee8f0
// std::_Func_impl<std::_Callable_obj<<lambda_aa508c0490b5d03f84e8df305b079f1d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1426ee900 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143079b08;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_aa508c0490b5d03f84e8df305b079f1d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_aa508c04_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_143079b08;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1426ee900

// @f4 0x1426ee970
// std::_Func_impl<std::_Callable_obj<<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Cop   functional:239
namespace f4m_1426ee980 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143079b48;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_c4dfd8b8_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_143079b48;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_1426ee980

// @f4 0x1426eea00
// std::_Func_impl<std::_Callable_obj<<lambda_aa508c0490b5d03f84e8df305b079f1d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1426eea10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_aa508c04...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaaa508c04FuncImpl
{
    virtual Lambdaaa508c04FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaaa508c04FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaaa508c04FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaaa508c04FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1426eea10

// @f4 0x1426eea60
// std::_Func_impl<std::_Callable_obj<<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Del   functional:239
namespace f4m_1426eea70 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c4dfd8b8...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac4dfd8b8FuncImpl
{
    virtual Lambdac4dfd8b8FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac4dfd8b8FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac4dfd8b8FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac4dfd8b8FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1426eea70

// @f4 0x1426eeac0
// std::_Func_impl<std::_Callable_obj<<lambda_aa508c0490b5d03f84e8df305b079f1d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1426eead0 {
extern "C" {
    uint64_t BSScript_Object_GetHandle(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

bool std_Func_impl_Do_call(TargetObject* self, void* param) {
    uint64_t result = BSScript_Object_GetHandle(param);
    return result == self->unk_field_2;
}
}   // namespace f4m_1426eead0

// @f4 0x1426eeae0
// std::_Func_impl<std::_Callable_obj<<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_   functional:239
namespace f4m_1426eeaf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_c4dfd8b8_op_call(void*);

void std_Func_impl_Do_call_2(Object* apArg1)
{
    lambda_c4dfd8b8_op_call(&apArg1->m8);
}
}   // namespace f4m_1426eeaf0

// @f4 0x1426eeaf0
// std::_Callable_base<<lambda_aa508c0490b5d03f84e8df305b079f1d>,0>::_Get   xrefwrap:326
namespace f4m_1426eeb00 {
struct Holder;

Holder* std_Callable_base_Get(Holder* self)
{
    return self;
}
}   // namespace f4m_1426eeb00

// @f4 0x1426eeb00
// std::_Callable_base<<lambda_aa508c0490b5d03f84e8df305b079f1d>,0>::_Get   xrefwrap:321
namespace f4m_1426eeb10 {
struct Holder;

Holder* std_Callable_base_Get_2(Holder* self)
{
    return self;
}
}   // namespace f4m_1426eeb10

// @f4 0x1426eeb10
// std::_Callable_base<<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>,0>::_Get   xrefwrap:326
namespace f4m_1426eeb20 {
// Returns the object it is given.
void* std_Callable_base_Get_3(void* object)
{
    return object;
}
}   // namespace f4m_1426eeb20

// @f4 0x1426eeb20
// std::_Callable_base<<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>,0>::_Get   xrefwrap:321
namespace f4m_1426eeb30 {
struct Holder;

Holder* std_Callable_base_Get_4(Holder* self)
{
    return self;
}
}   // namespace f4m_1426eeb30

// @f4 0x1426eeb30
// std::_Func_impl<std::_Callable_obj<<lambda_aa508c0490b5d03f84e8df305b079f1d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1426eeb40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1426eeb40

// @f4 0x1426eeb40
// std::_Func_impl<std::_Callable_obj<<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get   functional:239
namespace f4m_1426eeb50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1426eeb50

// @f4 0x1426eeb50
// std::_Func_class<bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_1426eeb60 {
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
}   // namespace f4m_1426eeb60

// @f4 0x1426eeb60
// std::_Func_impl<std::_Callable_obj<<lambda_aa508c0490b5d03f84e8df305b079f1d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1426eeb70 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143079b08;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_aa508c0490b5d03f84e8df305b079f1d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_aa508c04_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_143079b08;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1426eeb70

// @f4 0x1426eebe0
// std::_Func_impl<std::_Callable_obj<<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Mov   functional:239
namespace f4m_1426eebf0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143079b48;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_c4dfd8b8_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_143079b48;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_1426eebf0

// @f4 0x1426eec80
// std::_Func_impl<std::_Callable_obj<<lambda_aa508c0490b5d03f84e8df305b079f1d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1426eec90 {
// src: reasoned name

extern unsigned char DAT_1438bcf50[];

void* std_Func_impl_Target_type()
{
    return DAT_1438bcf50;
}
}   // namespace f4m_1426eec90

// @f4 0x1426eec90
// std::_Func_impl<std::_Callable_obj<<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tar   functional:239
namespace f4m_1426eeca0 {
// src: reasoned name

extern unsigned char DAT_1438bcf90[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1438bcf90;
}
}   // namespace f4m_1426eeca0

// @f4 0x1426eeca0
// std::_Func_class<bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_1426eecb0 {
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
}   // namespace f4m_1426eecb0

// @f4 0x1426eecd0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_aa508c0490b5d03f84e8df305b079f1d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_1426eece0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1426eece0

// @f4 0x1426eed20
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:105
namespace f4m_1426eed30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1426eed30

// @f4 0x1426eed70
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_aa508c0490b5d03f84e8df305b079f1d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_1426eed80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1426eed80

// @f4 0x1426eedc0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:114
namespace f4m_1426eedd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_2(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1426eedd0

// @f4 0x142c071c0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c071d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c071d0

// @f4 0x142c071d0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c071e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c071e0

// @f4 0x142c071e0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c071f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c071f0

// @f4 0x142c071f0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07200
