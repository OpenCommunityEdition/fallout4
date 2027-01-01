#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c56690
// NiFloatController::CopyMembers   nifloatcontroller.cpp:65
namespace f4m_141c566a0 {
uint64_t NiTimeController_CopyMembers();
class DispatchInterface141c566a0_2c {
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
class DispatchInterface141c566a0_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiFloatController_CopyMembers(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult241 = NiTimeController_CopyMembers();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (!(value291 == 0)) {
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value291);
        const uint64_t callResult441 = reinterpret_cast<DispatchInterface141c566a0_2c*>(value291)->Invoke(arg3);
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg2 + 0x50);
        if (!(value501 == callResult441)) {
            if (!(callResult441 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult441)->value);
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x50) = callResult441;
            if (!(value501 == 0)) {
                const uint32_t atomicValue771 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value501)->value));
                if (!(atomicValue771 != 0)) {
                    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value501);
                    const uint64_t callResult861 = reinterpret_cast<DispatchInterface141c566a0_56*>(value501)->Invoke();
                    return callResult861;
                } else {
                    return callResult441;
                }
            } else {
                return callResult441;
            }
        } else {
            return callResult441;
        }
    } else {
        return callResult241;
    }
}
}   // namespace f4m_141c566a0

// @f4 0x141c56700
// NiFloatController::LoadBinary   nifloatcontroller.cpp:94
namespace f4m_141c56710 {
void NiTimeController_LoadBinary(void*, void*);
void NiStream_ReadLinkID(void*);

void NiFloatController_LoadBinary(void* apArg1, void* apArg2)
{
    NiTimeController_LoadBinary(apArg1, apArg2);
    NiStream_ReadLinkID(apArg2);
}
}   // namespace f4m_141c56710

// @f4 0x141c56730
// NiFloatController::LinkObject   nifloatcontroller.cpp:101
namespace f4m_141c56740 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* NiStream_GetObjectFromLinkID(LoadSource* a_source);

class LoadedObject_141c56740;

void NiTimeController_LinkObject(LoadedObject_141c56740* a_object, LoadSource* a_source);

// Loads the first part through NiTimeController_LinkObject, then the object pointer at +0x50 from the source.
class LoadedObject_141c56740
{
public:
	void NiFloatController_LinkObject(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	void*                  unk30;     // 30
	void*                  unk38;     // 38
	void*                  unk40;     // 40
	void*                  unk48;     // 48
	NiPointer<NiRefObject> m_object;  // 50
};

void LoadedObject_141c56740::NiFloatController_LinkObject(LoadSource* a_source)
{
	NiTimeController_LinkObject(this, a_source);
	NiRefObject* object = NiStream_GetObjectFromLinkID(a_source);
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_141c56740

// @f4 0x141c56790
// NiFloatController::RegisterStreamables   nifloatcontroller.cpp:108
namespace f4m_141c567a0 {
struct NiStream;

class ControlledInterpolator {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual bool RegisterStreamables(NiStream* stream);
};

struct NiFloatController {
    char base[0x50];
    ControlledInterpolator* interpolator;
};

bool NiTimeController_RegisterStreamables(NiFloatController* controller, NiStream* stream);

bool NiFloatController_RegisterStreamables(NiFloatController* controller, NiStream* stream) {
    if (!NiTimeController_RegisterStreamables(controller, stream)) {
        return false;
    }
    controller->interpolator->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c567a0

// @f4 0x141c567e0
// NiFloatController::SaveBinary   nifloatcontroller.cpp:117
namespace f4m_141c567f0 {
class BinaryStream {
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
    virtual void Slot10();
    virtual void WriteControllerData(const void* data);
};

struct FloatController {
    char base[0x50];
    const void* controllerData;
};

extern void NiTimeController_SaveBinary(FloatController* controller, BinaryStream* stream);

void NiFloatController_SaveBinary(FloatController* controller, BinaryStream* stream)
{
    NiTimeController_SaveBinary(controller, stream);
    stream->WriteControllerData(controller->controllerData);
}
}   // namespace f4m_141c567f0

// @f4 0x141c56820
// NiFloatController::IsEqual   nifloatcontroller.cpp:124
namespace f4m_141c56830 {
class ControlledInterpolator {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual void UnusedSlot29();
    virtual void UnusedSlot30();
    virtual bool IsEqual(const ControlledInterpolator* other) const;
};

struct NiFloatController {
    char base[0x50];
    ControlledInterpolator* interpolator;
};

bool NiTimeController_IsEqual(const NiFloatController* controller, const NiFloatController* other);

bool NiFloatController_IsEqual(const NiFloatController* controller, const NiFloatController* other) {
    if (!NiTimeController_IsEqual(controller, other)) {
        return false;
    }
    return controller->interpolator->IsEqual(other->interpolator) != false;
}
}   // namespace f4m_141c56830

// @f4 0x141c56870
// NiFloatController::~NiFloatController   nifloatcontroller.cpp:26
namespace f4m_141c56880 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// src: RTTI (??_7NiFloatController@@6B@ at DAT_142e23738, the vtable this teardown installs).
extern const void* DAT_142e23738;

// A NiFloatController: the base part (torn down by NiTimeController_dtor) up to +0x50, then a reference-counted pointer of its own.
struct NiFloatController
{
	const void* m_vtable;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50

	void* NiFloatController_dtor();
	void* NiTimeController_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0x50 to null (releasing what it
// held), the member's own release (now of null), then the base part's teardown.
void* NiFloatController::NiFloatController_dtor()
{
	m_vtable = &DAT_142e23738;
	NiRefObject* old = m_object50.m_object;
	if (old) {
		m_object50.m_object = 0;
		old->DecRefCount();
	}
	m_object50.Release();
	return NiTimeController_dtor();
}
}   // namespace f4m_141c56880

// @f4 0x141c568e0
// NiFloatController::GetAnim   nifloatcontroller.cpp:32
namespace f4m_141c568f0 {
uint64_t NiFloatController_GetAnim(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        *reinterpret_cast<uint32_t*>(arg3) = value4;
        const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value1 + 0x24);
        *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
        return value8;
    }
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint32_t*>(arg3) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(value1);
    return value1;
}
}   // namespace f4m_141c568f0

// @f4 0x141c56910
// NiFloatController::ReplaceAnim   nifloatcontroller.cpp:44
namespace f4m_141c56920 {
struct NiFloatKey {
    uint32_t m_type;
};

struct NiFloatData {
    void** vtable;
    volatile long refCount;
    uint8_t pad0c[0x4];
    uint32_t m_numKeys;
    uint8_t pad14[0x4];
    void* m_keys;
    uint32_t field20;
    uint8_t field24;
};

struct NiFloatController {
    uint8_t pad0[0x1c];
    uint32_t field1c;
    uint32_t field20;
    uint8_t pad24[0x24];
    uint32_t m_uiLastIdx;
    uint8_t pad4c[0x4];
    NiFloatData* m_spFloatData;

    void ReplaceAnim(uint32_t uiNumKeys, NiFloatKey* pkKeys, int eType);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char NiAnimationKey_ms_keysizes[];
extern char DAT_142c85658[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void NiObject_ctor(void*) throw();
void NiFloatData_ReplaceAnim(void*, NiFloatKey*, uint32_t, int);

void NiFloatController::ReplaceAnim(uint32_t uiNumKeys, NiFloatKey* pkKeys, int eType)
{
    NiFloatData* newData = 0;
    if (m_spFloatData == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        NiFloatData* allocated = (NiFloatData*)MemoryManager_Allocate(DAT_1438cc980, 0x28, 0, 0);
        if (allocated)
        {
            NiObject_ctor(allocated);
            allocated->m_numKeys = 0;
            allocated->vtable = (void**)DAT_142c85658;
            allocated->m_keys = 0;
            allocated->field20 = 0;
            allocated->field24 = 0;
            newData = allocated;
        }
        else
        {
            newData = 0;
        }
        NiFloatData* oldData = m_spFloatData;
        if (oldData != newData)
        {
            if (newData)
            {
                NiFloatData* saved = m_spFloatData;
                _InterlockedIncrement(&newData->refCount);
                oldData = saved;
            }
            m_spFloatData = newData;
            if (oldData)
            {
                long count0 = _InterlockedDecrement(&oldData->refCount);
                if (count0 == 0)
                {
                    ((void(__fastcall*)(NiFloatData*))oldData->vtable[1])(oldData);
                }
            }
        }
    }
    NiFloatData_ReplaceAnim(m_spFloatData, pkKeys, uiNumKeys, eType);
    uint8_t keySize = NiAnimationKey_ms_keysizes[eType];
    uint32_t lastKeyIdx = uiNumKeys - 1;
    m_uiLastIdx = 0;
    field1c = pkKeys->m_type;
    field20 = *(uint32_t*)((uint8_t*)pkKeys + lastKeyIdx * keySize);
}
}   // namespace f4m_141c56920

// @f4 0x141c56a20
// NiFloatController::ProcessClone   nifloatcontroller.cpp:80
namespace f4m_141c56a30 {
struct ControllerContext_141c56a30;

struct ControllerInterpolator_141c56a30 {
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
    virtual void Visit(ControllerContext_141c56a30* context);
};

struct NiFloatController {
    char unknown[0x50];
    ControllerInterpolator_141c56a30* interpolator;

    void NiFloatController_ProcessClone(ControllerContext_141c56a30* context);
};

void NiTimeController_ProcessClone(NiFloatController* controller, ControllerContext_141c56a30* context);

void NiFloatController::NiFloatController_ProcessClone(ControllerContext_141c56a30* context)
{
    NiTimeController_ProcessClone(this, context);
    if (interpolator) {
        interpolator->Visit(context);
    }
}
}   // namespace f4m_141c56a30

// @f4 0x142af2360
// `dynamic initializer for 'NiFloatController::ms_RTTI''   nifloatcontroller.cpp:22
namespace f4m_142af2370 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatController_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatController type by name.  src: STRING "NiFloatController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatController_ms_RTTI, "NiFloatController", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142af2370
