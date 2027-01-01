#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include <new>

// @f4 0x140305df0
// BGSTalkingActivator::BGSTalkingActivator   bgstalkingactivator.cpp:62
namespace f4m_140305e00 {
extern const void* DAT_142c73778;
extern const void* DAT_142c73ac8;
extern const void* DAT_142c73b18;
extern const void* DAT_142c73b78;
extern const void* DAT_142c73bb8;
extern const void* DAT_142c73be8;
extern const void* DAT_142c73c30;
extern const void* DAT_142c73c58;
extern const void* DAT_142c73c98;
extern const void* DAT_142c73cd8;

struct TalkingActivator
{
    const void* const* formVtable;
    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
    uint64_t objectData;
    uint64_t bounds;
    uint64_t modelData;
    uint64_t instanceData;
    uint64_t keywords;
    uint64_t keywordCount;
    uint64_t properties;
    uint64_t interactionData;
    uint64_t objectFlags;
    const void* const* nameVtable;
    const char* fullName;
    const void* const* modelVtable;
    const char* modelPath;
    void* modelMaterials;
    void* modelTextures;
    void* modelAddons;
    uint32_t modelFlags;
    uint32_t modelTextureCount;
    void* destructionData;
    void* modelSwapData;
    const void* const* destructionVtable;
    void* destructionStages;
    const void* const* openCloseVtable;
    const void* const* keywordVtable;
    const void* const* propertyVtable;
    void* propertySheet;
    uint32_t propertyCount;
    const void* const* soundVtable;
    void* loopingSound;
    const void* const* activationVtable;
    const char* activationText;
    const void* const* interactionVtable;
    void* interactionKeyword;
    void* waterType;
    void* activateSound;
    void* dialogueTopic;
    void* activationConditions;
    uint64_t activationFlags;
    uint64_t dialogueFlags;
    void* voiceType;
};

void TESObjectACTI_ctor(TalkingActivator* activator);
void TESObjectACTI_InitializeData(TalkingActivator* activator);

TalkingActivator* BGSTalkingActivator_ctor(TalkingActivator* activator)
{
    TESObjectACTI_ctor(activator);
    activator->formVtable = &DAT_142c73778;
    activator->nameVtable = &DAT_142c73ac8;
    activator->formType = 0x1c;
    activator->modelVtable = &DAT_142c73b18;
    activator->voiceType = 0;
    activator->destructionVtable = &DAT_142c73b78;
    activator->openCloseVtable = &DAT_142c73bb8;
    activator->keywordVtable = &DAT_142c73be8;
    activator->propertyVtable = &DAT_142c73c30;
    activator->soundVtable = &DAT_142c73c58;
    activator->activationVtable = &DAT_142c73c98;
    activator->interactionVtable = &DAT_142c73cd8;
    TESObjectACTI_InitializeData(activator);
    return activator;
}
}   // namespace f4m_140305e00

// @f4 0x140305f80
// BGSTalkingActivator::Load   bgstalkingactivator.cpp:115
namespace f4m_140305f90 {
class TESFile;
class BGSVoiceType;

// src: RTTI BGSTalkingActivator
struct BGSTalkingActivator {
    uint8_t activatorData[0x150];
    BGSVoiceType* voiceType;   // holds the form id until the form is resolved
};

void TESForm_LoadForm(BGSTalkingActivator* form, TESFile* file);    // base class Load
void TESForm_SetInitialized(BGSTalkingActivator* form, int flags);
uint32_t TESFile_GetTESChunk(TESFile* file);                           // current chunk id
bool TESFile_NextChunk(TESFile* file);                               // advances to the next chunk
void TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);  // reads the chunk data
void TESObjectACTI_LoadActivatorData(BGSTalkingActivator* form, TESFile* file);    // activator chunk handler

// src: RTTI (BGSTalkingActivator vtable slot 9, TESForm::Load)
bool BGSTalkingActivator_Load(BGSTalkingActivator* form, TESFile* file)
{
    TESForm_LoadForm(form, file);
    TESForm_SetInitialized(form, 0);
    for (uint32_t chunk = TESFile_GetTESChunk(file); chunk != 0; chunk = TESFile_GetTESChunk(file)) {
        switch (chunk) {
        case 0x4D414E56: {   // 'VNAM'
            uint32_t voiceTypeID = 0;
            TESFile_GetChunkData(file, &voiceTypeID, 4);
            form->voiceType = (BGSVoiceType*)(uintptr_t)voiceTypeID;
            break;
        }
        default:
            TESObjectACTI_LoadActivatorData(form, file);
            break;
        }
        if (!TESFile_NextChunk(file)) {
            break;
        }
    }
    return true;
}
}   // namespace f4m_140305f90

// @f4 0x140306030
// BGSTalkingActivator::InitItemImpl   bgstalkingactivator.cpp:84
namespace f4m_140306040 {
// Engine helpers.  src: reasoned name
extern "C" void TESObjectACTI_InitActivatorData(void* self);
extern "C" void* TESForm_GetFormByNumericID(uint32_t formID);
extern "C" void TESForm_SetInitialized(void* self, bool set);
// CRT __RTDynamicCast.  src: CRT
extern "C" void* RTDynamicCast(void* object, int vfDelta, void* srcType,
                               void* targetType, int isReference);

// RTTI type descriptors.  src: RTTI
extern "C" char DAT_1436cb140[];
extern "C" char DAT_1436d2f18[];

class TESFile;
struct BGSVoiceType;

// Form being post-loaded.  src: RTTI
struct TESForm {
    char pad000[0x10];
    uint32_t field10;       // +0x10
    char pad014[0x134];
    uint64_t field148;      // +0x148
    union {
        uint32_t id;            // +0x150
        BGSVoiceType* voiceType;
    } field150;

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

// Post-load: converts the stored voice type handle.  src: reasoned name
void BGSTalkingActivator_InitItemImpl(TESForm* self)
{
    uint32_t flags = self->field10;
    uint8_t bit = (uint8_t)(flags >> 3) & 1;
    if (bit != 0)
        return;

    TESObjectACTI_InitActivatorData(self);

    uint32_t formID = self->field150.id;
    self->field148 = 0;
    if (formID != 0) {
        TESFile* file = self->GetFile(-1);
        TESForm::AddCompileIndex(formID, file);

        TESForm* form = (TESForm*)TESForm_GetFormByNumericID(formID);
        self->field150.voiceType = (BGSVoiceType*)RTDynamicCast(
            form, 0, DAT_1436cb140, DAT_1436d2f18, 0);
    }

    TESForm_SetInitialized(self, true);
}
}   // namespace f4m_140306040

// @f4 0x140306380
// BGSTalkingActivator::SaveGame   bgstalkingactivator.cpp:217
namespace f4m_140306390 {
uint64_t TESObjectACTI_SaveGame();
uint64_t BGSSaveGameBuffer_SaveFormID(uint64_t, uint64_t, uint32_t);

void BGSTalkingActivator_SaveGame(uint64_t arg1, uint64_t arg2)
{
    TESObjectACTI_SaveGame();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1b);
    if ((static_cast<uint8_t>((value2 >> 0x17)) & 1) == 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
    BGSSaveGameBuffer_SaveFormID(arg2, value3, 0);
    return;
}
}   // namespace f4m_140306390

// @f4 0x1403063d0
// BGSTalkingActivator::LoadGame   bgstalkingactivator.cpp:227
namespace f4m_1403063e0 {
uint64_t TESObjectACTI_LoadGame();
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cb328[];
extern unsigned char DAT_1436cb140[];

void BGSTalkingActivator_LoadGame(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    TESObjectACTI_LoadGame();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    if ((static_cast<uint8_t>((value2 >> 0x17)) & 1) == 0) {
        return;
    }
    outputValue1 = 0;
    BGSLoadGameBuffer_LoadFormID(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value5 = outputValue1;
    const uint64_t callResult3 = TESForm_GetFormByNumericID(value5);
    const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cb328), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x148) = callResult4;
    return;
}
}   // namespace f4m_1403063e0

// @f4 0x140306450
// BGSTalkingActivator::Revert   bgstalkingactivator.cpp:237
namespace f4m_140306460 {
extern "C" void TESForm_Revert(void* self);

struct Obj_140306460 {
    uint8_t unk000[0x148];
    uint64_t unk148;
};

struct Param_140306460 {
    uint8_t unk00[0x44];
    uint32_t flags44;
};

extern "C" void BGSTalkingActivator_Revert(Obj_140306460* self, Param_140306460* param)
{
    TESForm_Revert(self);
    uint32_t v = param->flags44;
    v = v >> 0x17;
    if ((uint8_t)v & 1) {
        self->unk148 = 0;
    }
}
}   // namespace f4m_140306460

// @f4 0x1429c2a40
// `anonymous namespace'::`dynamic initializer for 'sTalkingActivatorFactory''   bgstalkingactivator.cpp:57
namespace f4m_1429c2a50 {
extern const unsigned char DAT_142c73d68[]; // src: PDB 1.10.155 (ConcreteObjectFormFactory<BGSTalkingActivator,28,33,0>::vftable)
extern unsigned __int64 sTalkingActivatorFactory_f; // src: PDB 1.10.155 (sTalkingActivatorFactory)

void IFormFactory_RegisterFormFactory(unsigned char formType, void* factory); // src: PDB 1.10.155 (IFormFactory::RegisterFormFactory)
__int64 atexit_f(__int64 func); // src: PDB 1.10.155 (atexit)
void destroy_sTalkingActivatorFactory(void); // src: PDB 1.10.155 (dynamic atexit destructor for sTalkingActivatorFactory)

// src: PDB 1.10.155 (anonymous namespace dynamic initializer for sTalkingActivatorFactory)
__int64 init_sTalkingActivatorFactory()
{
    IFormFactory_RegisterFormFactory(0x1Cu, &sTalkingActivatorFactory_f);
    sTalkingActivatorFactory_f = (unsigned __int64)DAT_142c73d68;
    return atexit_f((__int64)destroy_sTalkingActivatorFactory);
}
}   // namespace f4m_1429c2a50
