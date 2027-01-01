#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>

// @f4 0x1401471c0
// BGSSkinForm::BGSSkinForm   bgsskinform.cpp:25
namespace f4m_1401471d0 {
extern void* DAT_142c587c8[];

void** BGSSkinForm_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142c587c8;
	return apThis;
}
}   // namespace f4m_1401471d0

// @f4 0x1401471e0
// BGSSkinForm::InitializeDataComponent   bgsskinform.cpp:32
namespace f4m_1401471f0 {
struct Self1401471f0 {
    long long unk00;
    long long field08;
};

// src: reasoned — clear a qword field at offset 8
void BGSSkinForm_InitializeDataComponent(Self1401471f0* self)
{
    self->field08 = 0;
}
}   // namespace f4m_1401471f0

// @f4 0x1401471f0
// BGSSkinForm::ClearDataComponent   bgsskinform.cpp:44
namespace f4m_140147200 {
// Does nothing (an empty override or callback).
void BGSSkinForm_ClearDataComponent()
{
}
}   // namespace f4m_140147200

// @f4 0x140147200
// BGSSkinForm::CopyComponent   bgsskinform.cpp:73
namespace f4m_140147210 {
// src: FO4 RTTI identifies BaseFormComponent and BGSSkinForm.
class BaseFormComponent{public:virtual ~BaseFormComponent();};class BGSSkinForm:public BaseFormComponent{public:void* skin;void BGSSkinForm_CopyComponent(BaseFormComponent*);};void BGSSkinForm::BGSSkinForm_CopyComponent(BaseFormComponent* value){BGSSkinForm* other=dynamic_cast<BGSSkinForm*>(value);if(other)skin=other->skin;}
}   // namespace f4m_140147210

// @f4 0x140147250
// BGSSkinForm::InitComponent   bgsskinform.cpp:123
namespace f4m_140147260 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback140147260_73)(uint64_t);

extern unsigned char DAT_1436d6158[];
extern unsigned char DAT_1436cb140[];

void BGSSkinForm_InitComponent(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value101 == 0)) {
        const uint32_t value231 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
        outputValue1 = value231;
        const uint64_t callResult361 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
        TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult361);
        const uint32_t value541 = outputValue1;
        const uint64_t callResult581 = TESForm_GetFormByNumericID(value541);
        const uint64_t callResult901 = RTDynamicCast(callResult581, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d6158), 0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult901;
        if (!(callResult901 != 0)) {
            if (!(arg2 == 0)) {
                const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(arg2);
                (*reinterpret_cast<const MemberCallback140147260_73*>(value1091 + 0x1c8))(arg2);
            }
        }
    }
}
}   // namespace f4m_140147260

// @f4 0x140147310
// BGSSkinForm::QFormSkin   bgsskinform.cpp:51
namespace f4m_140147320 {
extern "C" void* DAT_1436d6130;
extern "C" void* DAT_1436cb140;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* dstType, int flag);

extern "C" void* BGSSkinForm_QFormSkin(void* self)
{
    void* result = RTDynamicCast(self, nullptr, &DAT_1436cb140, &DAT_1436d6130, 0);
    if (result != nullptr) {
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 8);
    }
    return nullptr;
}
}   // namespace f4m_140147320

// @f4 0x140147350
// BGSSkinForm::GetFormSkinEditorID   bgsskinform.cpp:164
namespace f4m_140147360 {
extern "C" void* RTDynamicCast(void* obj, void* typeInfo, void* srcTypeInfo, void* targetTypeInfo, int32_t isReference);
extern "C" void* DAT_1436d6130;
extern "C" void* DAT_1436cb140;
extern "C" uint8_t DAT_142c4bb83;

extern "C" void* BGSSkinForm_GetFormSkinEditorID(void* self)
{
    void* result = RTDynamicCast(self, nullptr, &DAT_1436cb140, &DAT_1436d6130, 0);
    if (result != nullptr) {
        void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 8);
        if (inner != nullptr) {
            void** vtable = *reinterpret_cast<void***>(inner);
            typedef void* (*Func)(void*);
            return reinterpret_cast<Func>(vtable[0x1D0 / 8])(inner);
        }
    }
    return &DAT_142c4bb83;
}
}   // namespace f4m_140147360

// @f4 0x1401473b0
// BGSSkinForm::`scalar deleting destructor'
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_1401473c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* BGSSkinForm_scalar_deleting_destructor(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401473c0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
