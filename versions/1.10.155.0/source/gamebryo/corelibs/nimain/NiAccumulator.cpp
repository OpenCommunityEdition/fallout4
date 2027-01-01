#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141bda5a0
// NiAccumulator::CopyMembers   niaccumulator.cpp:48
namespace f4m_141bda5b0 {
void NiObject_CopyMembers();

void NiAccumulator_CopyMembers(void)
{
    NiObject_CopyMembers();
    return;
}
}   // namespace f4m_141bda5b0

// @f4 0x141bda5b0
// NiAccumulator::LoadBinary   niaccumulator.cpp:63
namespace f4m_141bda5c0 {
void NiObject_LoadBinary();

void NiAccumulator_LoadBinary(void)
{
    NiObject_LoadBinary();
    return;
}
}   // namespace f4m_141bda5c0

// @f4 0x141bda5c0
// NiAccumulator::LinkObject   niaccumulator.cpp:69
namespace f4m_141bda5d0 {
void NiObject_LinkObject();

void NiAccumulator_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_141bda5d0

// @f4 0x141bda5d0
// NiAccumulator::RegisterStreamables   niaccumulator.cpp:74
namespace f4m_141bda5e0 {
void NiObject_RegisterStreamables();

void NiAccumulator_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace f4m_141bda5e0

// @f4 0x141bda5e0
// NiAccumulator::SaveBinary   niaccumulator.cpp:79
namespace f4m_141bda5f0 {
void NiObject_SaveBinary();

void NiAccumulator_SaveBinary(void)
{
    NiObject_SaveBinary();
    return;
}
}   // namespace f4m_141bda5f0

// @f4 0x141bda5f0
// NiAccumulator::IsEqual   niaccumulator.cpp:85
namespace f4m_141bda600 {
void NiObject_IsEqual();

void NiAccumulator_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace f4m_141bda600

// @f4 0x141bda600
// NiAccumulator::NiAccumulator   niaccumulator.cpp:23
namespace f4m_141bda610 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 uiValue;
};
extern void* DAT_142e1b7d8[];
void NiObject_ctor(Object* apThis);

Object* NiAccumulator_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = DAT_142e1b7d8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_141bda610

// @f4 0x141bda630
// NiAccumulator::StartAccumulating   niaccumulator.cpp:28
namespace f4m_141bda640 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void NiAccumulator_StartAccumulating(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace f4m_141bda640

// @f4 0x141bda640
// NiAccumulator::FinishAccumulating   niaccumulator.cpp:35
namespace f4m_141bda650 {
void NiAccumulator_FinishAccumulating(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_141bda650

// @f4 0x141bda650
// NiAccumulator::IsAccumulating   niaccumulator.cpp:40
namespace f4m_141bda660 {
struct Object_141bda660
{
    bool NiAccumulator_IsAccumulating() const;

    uint8_t unk00[0x10];
    void* value; // 0x10
};

// Whether the field is set.
bool Object_141bda660::NiAccumulator_IsAccumulating() const
{
    return value ? true : false;
}
}   // namespace f4m_141bda660

// @f4 0x141bda660
// NiAccumulator::~NiAccumulator   niaccumulator.h:55
namespace f4m_141bda670 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142c4cc38;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void NiAccumulator_dtor(Obj* self) { self->m_vt = &DAT_142c4cc38; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace f4m_141bda670

// @f4 0x141bda680
// NiAccumulator::`scalar deleting destructor'
namespace f4m_141bda690 {
extern volatile long NiRefObject_ms_uiObjects;
extern const void* const DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiAccumulator; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiAccumulator(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141bda690

// @f4 0x141bda6e0
// NiAccumulator::GetRTTI   niaccumulator.h:47
namespace f4m_141bda6f0 {
struct NiRTTI;
extern const NiRTTI NiAccumulator_ms_RTTI;

class NiAccumulator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAccumulator::GetRTTI() const
{
    return &NiAccumulator_ms_RTTI;
}
}   // namespace f4m_141bda6f0

// @f4 0x141bda6f0
// NiAccumulator::RegisterObject   niaccumulator.h:68
namespace f4m_141bda700 {
class NiAccumulator;

bool NiAccumulator_RegisterObject(const NiAccumulator*)
{
    return false;
}
}   // namespace f4m_141bda700

// @f4 0x142af0350
// `dynamic initializer for 'NiAccumulator::ms_RTTI''   niaccumulator.cpp:19
namespace f4m_142af0360 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAccumulator_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAccumulator type by name.  src: STRING "NiAccumulator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiAccumulator_ms_RTTI, "NiAccumulator", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af0360
