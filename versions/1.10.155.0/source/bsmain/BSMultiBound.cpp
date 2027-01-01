#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141caa5f0
// BSMultiBound::CopyMembers   bsmultibound.cpp:70
namespace f4m_141caa600 {
uint64_t NiObject_CopyMembers();
class DispatchInterface141caa600_27 {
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
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141caa600_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSMultiBound_CopyMembers(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    NiObject_CopyMembers();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t callResult391 = reinterpret_cast<DispatchInterface141caa600_27*>(value291)->Invoke(arg3);
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    if (!(value451 == callResult391)) {
        if (!(callResult391 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult391)->value);
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0x18) = callResult391;
        if (!(value451 == 0)) {
            const uint32_t atomicValue721 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value451)->value));
            if (!(atomicValue721 != 0)) {
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>(value451);
                const uint64_t callResult811 = reinterpret_cast<DispatchInterface141caa600_51*>(value451)->Invoke();
                return callResult811;
            } else {
                return callResult391;
            }
        } else {
            return callResult391;
        }
    } else {
        return callResult391;
    }
}
}   // namespace f4m_141caa600

// @f4 0x141caa660
// BSMultiBound::LoadBinary   bsmultibound.cpp:86
namespace f4m_141caa670 {
void NiObject_LoadBinary(void*, void*);
void NiStream_ReadLinkID(void*);

void BSMultiBound_LoadBinary(void* apArg1, void* apArg2)
{
    NiObject_LoadBinary(apArg1, apArg2);
    NiStream_ReadLinkID(apArg2);
}
}   // namespace f4m_141caa670

// @f4 0x141caa690
// BSMultiBound::LinkObject   bsmultibound.cpp:97
namespace f4m_141caa6a0 {
// src: RTTI (NiRefObject); layout src: modding community.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long refCount; // 0x08
};

// src: modding community (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* other)
    {
        if (object != other)
        {
            T* previous = object;
            if (other)
                other->IncRefCount();
            object = other;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* object;
};

class NiStream;
class BSMultiBoundShape;

// src: RTTI
class BSMultiBound : public NiRefObject
{
public:
    void LinkObject(NiStream& stream);

    uint32_t                     unk10;
    NiPointer<BSMultiBoundShape> shape; // 0x18
};

// src: RTTI
class BSMultiBoundShape : public NiRefObject
{
};

void               NiObject_LinkObject(BSMultiBound* object, NiStream& stream); // the base class LinkObject
BSMultiBoundShape* NiStream_GetObjectFromLinkID(NiStream& stream);                       // next linked object from the stream

// Resolves the shape reference after loading.
// src: RTTI (BSMultiBound, virtual slot 28) + modding community (slot 28 of NiObject is LinkObject)
void BSMultiBound::LinkObject(NiStream& stream)
{
    NiObject_LinkObject(this, stream);
    shape = NiStream_GetObjectFromLinkID(stream);
}
}   // namespace f4m_141caa6a0

// @f4 0x141caa6f0
// BSMultiBound::RegisterStreamables   bsmultibound.cpp:111
namespace f4m_141caa700 {
extern "C" bool NiObject_RegisterStreamables(void* self, void* arg);

extern "C" bool BSMultiBound_RegisterStreamables(void* self, void* arg)
{
    if (!NiObject_RegisterStreamables(self, arg)) {
        return false;
    }
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*VFunc)(void*, void*);
    VFunc func = reinterpret_cast<VFunc>(vtable[0xE8 / 8]);
    func(obj, arg);
    return true;
}
}   // namespace f4m_141caa700

// @f4 0x141caa740
// BSMultiBound::SaveBinary   bsmultibound.cpp:127
namespace f4m_141caa750 {
class Arg1;
struct Object;

class Arg1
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
	virtual void V11(unsigned __int64);
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void NiObject_SaveBinary();

void BSMultiBound_SaveBinary(Object* apThis, Arg1* apArg1)
{
	NiObject_SaveBinary();
	apArg1->V11(apThis->u18);
}
}   // namespace f4m_141caa750

// @f4 0x141caa780
// BSMultiBound::IsEqual   bsmultibound.cpp:139
namespace f4m_141caa790 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

void NiObject_IsEqual();

unsigned char BSMultiBound_IsEqual(Object* apThis, Arg1* apArg1)
{
	NiObject_IsEqual();
	if (apThis->u18 == apArg1->u18)
	{
	unsigned int v0 = apArg1->u10;
	if (apThis->u10 == v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_141caa790

// @f4 0x141caa860
// BSMultiBound::BSMultiBound   bsmultibound.cpp:37
namespace f4m_141caa870 {
extern void* DAT_142e2e758[]; // ??_7BSMultiBound@@6B@

void NiObject_ctor(void* object); // base constructor

// A reference-counted object (count at 8; slot 1 destroys it).
struct RefCounted_141caa870
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: Bethesda's NiPointer
struct Pointer_141caa870
{
    void Reset()
    {
        RefCounted_141caa870* old = ptr;
        if (old)
        {
            ptr = NULL;
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                old->DeleteThis();
            }
        }
    }

    RefCounted_141caa870* volatile ptr;
};

// src: RTTI
struct BSMultiBound_141caa870
{
    BSMultiBound_141caa870* BSMultiBound_ctor(); // constructor

    void**            vtable; // 0x00
    uint8_t           unk08[8];
    uint32_t          unk10;  // 0x10
    uint8_t           unk14[4];
    Pointer_141caa870 data;   // 0x18
};

BSMultiBound_141caa870* BSMultiBound_141caa870::BSMultiBound_ctor()
{
    NiObject_ctor(this);
    vtable = DAT_142e2e758;
    data.ptr = NULL;
    unk10 = 0;
    data.Reset();
    return this;
}
}   // namespace f4m_141caa870

// @f4 0x141caa8b0
// BSMultiBound::~BSMultiBound   bsmultibound.cpp:46
namespace f4m_141caa8c0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141caa8c0_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141caa8c0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142e2e758[];
extern unsigned char DAT_142c4cc38[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t BSMultiBound_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e2e758);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface141caa8c0_31*>(value231)->Invoke();
        }
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value521 == 0)) {
        const uint32_t atomicValue611 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
        if (!(atomicValue611 != 0)) {
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface141caa8c0_46*>(value521)->Invoke();
        }
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(DAT_142c4cc38);
}
}   // namespace f4m_141caa8c0

// @f4 0x141caa920
// BSMultiBound::GetPointWithin   bsmultibound.cpp:185
namespace f4m_141caa930 {
class Target_141caa930 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual bool Slot47();
};

struct Object_141caa930 {
    char unk00[0x18];
    Target_141caa930* target;  // 18
};

// src: reasoned; slot 47 of the target, or false without one. Name unknown.
bool BSMultiBound_GetPointWithin(const Object_141caa930* object)
{
    Target_141caa930* target = object->target;
    if (target) {
        return target->Slot47();
    }
    return false;
}
}   // namespace f4m_141caa930

// @f4 0x141caa940
// CreateNS_BSMultiBound::Create   bsmultibound.cpp:161
namespace f4m_141caa950 {
void BSMultiBound_CreateObject();

void CreateNS_BSMultiBound_Create(void)
{
    BSMultiBound_CreateObject();
    return;
}
}   // namespace f4m_141caa950

// @f4 0x141caa950
// NiPointer<BSMultiBoundShape>::NiPointer<BSMultiBoundShape>   nismartpointer.h:36
namespace f4m_141caa960 {
struct Pointer {
    void* ptr;
};

Pointer* NiPointer_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_141caa960

// @f4 0x141caa960
// NiPointer<BSMultiBoundShape>::~NiPointer<BSMultiBoundShape>   nismartpointer.h:119
namespace f4m_141caa970 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_141caa970

// @f4 0x141caa980
// NiPointer<BSMultiBoundShape>::operator==   nismartpointer.h:179
namespace f4m_141caa990 {
class NiObject {
public:
    bool NiPointer_op_equals(const NiObject* other);

    void* vtable;
};

bool NiObject::NiPointer_op_equals(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_141caa990

// @f4 0x141caa990
// BSMultiBound::`scalar deleting destructor'
namespace f4m_141caa9a0 {
struct MemoryManager;
struct Object;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSMultiBound_dtor(Object* object);

Object* BSMultiBound_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    BSMultiBound_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141caa9a0

// @f4 0x141caa9f0
// BSMultiBound::GetRTTI   bsmultibound.h:41
namespace f4m_141caaa00 {
struct NiRTTI;
extern const NiRTTI BSMultiBound_ms_RTTI;

class BSMultiBound {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBound::GetRTTI() const
{
    return &BSMultiBound_ms_RTTI;
}
}   // namespace f4m_141caaa00

// @f4 0x141caaa00
// BSMultiBound::QBoundFrameCount   bsmultibound.h:54
namespace f4m_141caaa10 {
struct Object_141caaa10
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t BSMultiBound_QBoundFrameCount(const Object_141caaa10* object)
{
    return object->value;
}
}   // namespace f4m_141caaa10

// @f4 0x142af45d0
// `dynamic initializer for 'BSMultiBound::ms_RTTI''   bsmultibound.cpp:25
namespace f4m_142af45e0 {
extern unsigned char NiObject_ms_RTTI;
extern unsigned char BSMultiBound_ms_RTTI;
extern void NiRTTI_ctor(void* registration, const char* name, void* type);
// src: executable string BSMultiBound identifies the registered type.
void RegisterBSMultiBoundType()
{
    NiRTTI_ctor(&BSMultiBound_ms_RTTI, "BSMultiBound", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af45e0
