#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include <new>

// @f4 0x140305d50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140305d60 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140305d60

// @f4 0x140305da0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140305db0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140305db0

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

// @f4 0x140305eb0
// BGSTalkingActivator::~BGSTalkingActivator   bgstalkingactivator.cpp:69
namespace f4m_140305ec0 {
// Reference: saved FNV teskey.cpp destructor ordering; ABI storage-view approach from own task0988.
// src: original RTTI vtable groups identify BGSTalkingActivator and component offsets.
extern const unsigned char DAT_142c73778[];
extern const unsigned char DAT_142c73ac8[];
extern const unsigned char DAT_142c73b18[];
extern const unsigned char DAT_142c73b78[];
extern const unsigned char DAT_142c73bb8[];
extern const unsigned char DAT_142c73be8[];
extern const unsigned char DAT_142c73c30[];
extern const unsigned char DAT_142c73c58[];
extern const unsigned char DAT_142c73c98[];
extern const unsigned char DAT_142c73cd8[];
struct BGSTalkingActivator;void TESObjectACTI_dtor(BGSTalkingActivator*);
struct BGSTalkingActivator {
const void* vtable0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
const void* vtable68;
unsigned __int64 field70;
const void* vtable78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
const void* vtableb8;
unsigned __int64 fieldc0;
const void* vtablec8;
const void* vtabled0;
const void* vtabled8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
const void* vtablef0;
unsigned __int64 fieldf8;
const void* vtable100;
unsigned __int64 field108;
const void* vtable110;
void TESObjectACTI_ClearData();~BGSTalkingActivator();};
BGSTalkingActivator::~BGSTalkingActivator(){
vtable0=DAT_142c73778;
vtable68=DAT_142c73ac8;
vtable78=DAT_142c73b18;
vtableb8=DAT_142c73b78;
vtablec8=DAT_142c73bb8;
vtabled0=DAT_142c73be8;
vtabled8=DAT_142c73c30;
vtablef0=DAT_142c73c58;
vtable100=DAT_142c73c98;
vtable110=DAT_142c73cd8;
TESObjectACTI_ClearData();TESObjectACTI_dtor(this);}
}   // namespace f4m_140305ec0

// @f4 0x140305f60
// BGSTalkingActivator::InitializeData   bgstalkingactivator.cpp:75
namespace f4m_140305f70 {
// BGSTalkingActivator virtual slot 7: clears a field then delegates. // src: RTTI (owner in pack.json)

extern "C" {
    void TESObjectACTI_InitializeData(void*);
}

void BGSTalkingActivator_Clear(void* self)
{
    *(void**)((char*)self + 0x150) = 0;
    TESObjectACTI_InitializeData(self);
}
}   // namespace f4m_140305f70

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

// @f4 0x140306330
// BGSTalkingActivator::SetTempRef   bgstalkingactivator.cpp:196
namespace f4m_140306340 {
// src: reasoned — assigns an optional form of type 65 and updates its change
// flag.
void SetOptionalForm65(void *object, void *form) {
  if (form) {
    void *typedForm = *(static_cast<uint8_t *>(form) + 0x1A) == 65 ? form : 0;
    if (!typedForm)
      return;
  }
  *reinterpret_cast<void **>(static_cast<uint8_t *>(object) + 0x148) = form;
  typedef void (*ChangeFlags)(void *, uint32_t);
  ChangeFlags *methods = *static_cast<ChangeFlags **>(object);
  if (form)
    methods[13](object, 0x800000);
  else
    methods[14](object, 0x800000);
}
}   // namespace f4m_140306340

// @f4 0x140306370
// BGSTalkingActivator::GetTempRef   bgstalkingactivator.cpp:209
namespace f4m_140306380 {
struct Obj {
    char m_pad_0x0[0x148];
    void* m_value;
};

void* BGSTalkingActivator_GetTempRef(Obj* self) { return self->m_value; }
}   // namespace f4m_140306380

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

// @f4 0x140306490
// <lambda_f1fb25222b7a15689eec7d6acd968927>::operator()   bgsbasealias.h:166
namespace f4m_1403064a0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_f1fb2522_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1403064a0

// @f4 0x1403064c0
// <lambda_f1fb25222b7a15689eec7d6acd968927>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1403064d0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_f1fb2522(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1403064d0

// @f4 0x140306500
// <lambda_d2c7115f8f7b7b8e329320062fef3293>::operator()   aiprocess.h:1380
namespace f4m_140306510 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d2c7115f_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140306510

// @f4 0x140306530
// <lambda_7e6eeaeb724ca731cdd5469b94542068>::operator()   aiprocess.h:1395
namespace f4m_140306540 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_7e6eeaeb_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140306540

// @f4 0x140306560
// <lambda_7f3217ccf1a5999102eeb546a1fed60d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140306570 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7f3217cc_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140306570

// @f4 0x1403065e0
// <lambda_d0f9c740600ab37a887279ecfaf49062>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403065f0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d0f9c740_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403065f0

// @f4 0x140306670
// <lambda_8d73318d5d3b76433198bde36ae74388>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140306680 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_8d73318d_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140306680

// @f4 0x140306690
// <lambda_8d73318d5d3b76433198bde36ae74388>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403066a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8d73318d(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1403066a0

// @f4 0x1403066e0
// <lambda_23243045db186647dad1a7cbb98dacc9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403066f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_23243045_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403066f0

// @f4 0x140306730
// <lambda_23243045db186647dad1a7cbb98dacc9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140306740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_23243045(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140306740

// @f4 0x1403067d0
// <lambda_4adb17b17da9570573526e39d001f40a>::operator()   aiprocess.h:1441
namespace f4m_1403067e0 {
class TESForm;
class FormEntryArray;

struct FormEntry1403067e0 {
    TESForm* form;
};

struct FormTypeCollector1403067e0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1403067e0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1403067e0(FormTypeCollector1403067e0* collector, const FormEntry1403067e0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1403067e0

// @f4 0x140306810
// <lambda_ce6a76176352f9d1795702cca2a5b530>::operator()   aiprocess.h:1453
namespace f4m_140306820 {
void BSTArray_Add_2(void* apArg1);

int lambda_ce6a7617_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140306820

// @f4 0x140306850
// <lambda_a16b03567a897b04e4e90a421bbfdcb8>::operator()   aiprocess.h:1441
namespace f4m_140306860 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_a16b0356_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140306860

// @f4 0x140306880
// ConcreteFormFactory<BGSTalkingActivator,28>::ConcreteFormFactory<BGSTalkingActivator,28>   tesform.h:206
namespace f4m_140306890 {
class TESForm;
class BGSTalkingActivator;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSTalkingActivator, 28>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(28, this);
}
}   // namespace f4m_140306890

// @f4 0x1403068f0
// ConcreteFormFactory<BGSTalkingActivator,28>::~ConcreteFormFactory<BGSTalkingActivator,28>   tesform.h:207
namespace f4m_140306900 {
class TESForm;
class BGSTalkingActivator;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSTalkingActivator, 28>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(28);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140306900

// @f4 0x1403069c0
// ConcreteFormFactory<BGSTalkingActivator,28>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403069d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSTalkingActivator;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSTalkingActivator, 28>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSTalkingActivator, 28>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTalkingActivator, 28>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403069d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140306a30
// ConcreteObjectFormFactory<BGSTalkingActivator,28,33,0>::`scalar deleting destructor'
namespace f4m_140306a40 {
// Deleting destructor of the BGSTalkingActivator object factory: unregisters the factory for form type 0x1C, runs the
// base factory cleanup and frees the factory when asked to.

class BGSTalkingActivator;  // src: RTTI

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void IFormFactory_UnregisterFormFactory(uint8_t a_formType) throw();

class IFormFactory  // src: RTTI
{
public:
	IFormFactory(const char* a_name) :
		name(a_name)
	{
	}

	virtual void* Create();

	void IFormFactory_dtor() throw();

	const char* name;  // 08
};

template <class T, int FORM_TYPE>
class ConcreteFormFactory : public IFormFactory  // src: RTTI
{
public:
	ConcreteFormFactory(const char* a_name);

	virtual ~ConcreteFormFactory()
	{
		IFormFactory_UnregisterFormFactory((uint8_t)FORM_TYPE);
		IFormFactory_dtor();
	}

	virtual void* Create();
};

template <class T, int FORM_TYPE, int UNK1, int UNK2>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE>  // src: RTTI
{
public:
	ConcreteObjectFormFactory(const char* a_name) :
		ConcreteFormFactory<T, FORM_TYPE>(a_name)
	{
	}

	static void operator delete(void* a_memory)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(a_memory, false);
	}

	virtual void* Create();
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template ConcreteObjectFormFactory<BGSTalkingActivator, 0x1C, 0x21, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140306a40

// @f4 0x140306aa0
// BGSTalkingActivator::`scalar deleting destructor'
namespace f4m_140306ab0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSTalkingActivator_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTalkingActivator_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSTalkingActivator_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140306ab0

// @f4 0x140306b10
// ConcreteFormFactory<BGSTalkingActivator,28>::Create   tesform.h:210
namespace f4m_140306b20 {
class MemoryManager;
class BGSTalkingActivator;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSTalkingActivator* BGSTalkingActivator_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSTalkingActivator, static_cast<ENUM_FORM_ID>(28)> {
public:
    virtual BGSTalkingActivator* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
BGSTalkingActivator* ConcreteFormFactory<BGSTalkingActivator, static_cast<ENUM_FORM_ID>(28)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x158;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return BGSTalkingActivator_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140306b20

// @f4 0x140306b60
// BGSTalkingActivator::GetDangerous   bgstalkingactivator.h:43
namespace f4m_140306b70 {
class BGSTalkingActivator;

bool BGSTalkingActivator_GetDangerous(const BGSTalkingActivator*)
{
    return false;
}
}   // namespace f4m_140306b70

// @f4 0x140306b70
// ConcreteFormFactory<BGSTalkingActivator,28>::GetFormID   tesform.h:219
namespace f4m_140306b80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSTalkingActivator factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSTalkingActivatorFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1c);
}
}   // namespace f4m_140306b80

// @f4 0x140306b80
// ConcreteFormFactory<BGSTalkingActivator,28>::GetFormName   tesform.h:215
namespace f4m_140306b90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140306b90

// @f4 0x140306b90
// TESObjectACTI::GetIgnoredBySandbox   tesobjectacti.h:233
namespace f4m_140306ba0 {
// Tells whether sandboxing ignores the activator: activator flag bit 1.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
// src: RTTI (TESObjectACTI)
class TESObjectACTI
{
public:
    bool TESObjectACTI_GetIgnoredBySandbox() const;

    unsigned char unknown000[0x140];
    uint16_t flags;
};

bool TESObjectACTI::TESObjectACTI_GetIgnoredBySandbox() const
{
    return ((flags >> 1) & 1) != 0;
}
}   // namespace f4m_140306ba0

// @f4 0x140306ba0
// ConcreteObjectFormFactory<BGSTalkingActivator,28,33,0>::GetObjectCategory   tesform.h:235
namespace f4m_140306bb0 {
// Virtual slot 6 of the talking activator object form factory; returns zero.
int ConcreteObjectFormFactory_GetObjectCategory()
{
	return 0;
}
}   // namespace f4m_140306bb0

// @f4 0x140306bb0
// ConcreteObjectFormFactory<BGSTalkingActivator,28,33,0>::GetObjectName   tesform.h:233
namespace f4m_140306bc0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140306bc0

// @f4 0x140306bc0
// ConcreteObjectFormFactory<BGSTalkingActivator,28,33,0>::GetObjectType   tesform.h:234
namespace f4m_140306bd0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSTalkingActivator factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSTalkingActivatorFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x21);
}
}   // namespace f4m_140306bd0

// @f4 0x140306bd0
// BGSTalkingActivator::GetObjectVoiceType   bgstalkingactivator.h:49
namespace f4m_140306be0 {
void *BGSTalkingActivator_GetObjectVoiceType(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x150);
}
}   // namespace f4m_140306be0

// @f4 0x140306be0
// TESTopic::GetOwnerQuest   testopic.h:267
namespace f4m_140306bf0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* TESTopic_GetOwnerQuest(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_140306bf0

// @f4 0x140306bf0
// TESObjectACTI::GetPlayable   tesobjectacti.h:164
namespace f4m_140306c00 {
class BGSTalkingActivator;

bool TESObjectACTI_GetPlayable(const BGSTalkingActivator*)
{
    return true;
}
}   // namespace f4m_140306c00

// @f4 0x140306c00
// BGSTalkingActivator::GetReflectedByAutoWater   bgstalkingactivator.h:45
namespace f4m_140306c10 {
class BGSTalkingActivator;

bool BGSTalkingActivator_GetReflectedByAutoWater(const BGSTalkingActivator*)
{
    return false;
}
}   // namespace f4m_140306c10

// @f4 0x140306c10
// TESObjectACTI::GetWaterType   tesobjectacti.h:152
namespace f4m_140306c20 {
uintptr_t TESObjectACTI_GetWaterType(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace f4m_140306c20

// @f4 0x140306c20
// BGSOpenCloseForm::HandleCloseFinish   bgsopencloseform.h:75
namespace f4m_140306c30 {
// Does nothing (an empty override or callback).
void BGSOpenCloseForm_HandleCloseFinish()
{
}
}   // namespace f4m_140306c30

// @f4 0x140306c30
// BGSOpenCloseForm::HandleCloseStart   bgsopencloseform.h:73
namespace f4m_140306c40 {
// Does nothing (an empty override or callback).
void BGSOpenCloseForm_HandleCloseStart()
{
}
}   // namespace f4m_140306c40

// @f4 0x140306c40
// BGSOpenCloseForm::HandleOpenFinish   bgsopencloseform.h:74
namespace f4m_140306c50 {
// Does nothing (an empty override or callback).
void BGSOpenCloseForm_HandleOpenFinish()
{
}
}   // namespace f4m_140306c50

// @f4 0x140306c50
// BGSOpenCloseForm::HandleOpenStart   bgsopencloseform.h:72
namespace f4m_140306c60 {
// Does nothing (an empty override or callback).
void BGSOpenCloseForm_HandleOpenStart()
{
}
}   // namespace f4m_140306c60

// @f4 0x140306c60
// TESBoundAnimObject::IsBoundAnimObject   tesobject.h:412
namespace f4m_140306c70 {
class BGSTalkingActivator;

bool TESBoundAnimObject_IsBoundAnimObject(const BGSTalkingActivator*)
{
    return true;
}
}   // namespace f4m_140306c70

// @f4 0x140306c70
// TESObjectACTI::IsHeadingMarker   tesobjectacti.h:163
namespace f4m_140306c80 {
struct Record_140306c80
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESObjectACTI_IsHeadingMarker(const Record_140306c80* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140306c80

// @f4 0x140306c80
// TESObjectACTI::IsHeadtrackMarker   tesobjectacti.h:165
namespace f4m_140306c90 {
class BGSMovableStatic {
public:
    const void* virtualTable;
    void* sourceFiles;
    uint32_t formFlags;
};

uint8_t TESObjectACTI_IsHeadtrackMarker(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace f4m_140306c90

// @f4 0x140306c90
// BGSTalkingActivator::SetObjectVoiceType   bgstalkingactivator.h:48
namespace f4m_140306ca0 {
class BGSVoiceType;

class BGSTalkingActivator
{
public:
    void BGSTalkingActivator_SetObjectVoiceType(BGSVoiceType* voiceType);
};

void BGSTalkingActivator::BGSTalkingActivator_SetObjectVoiceType(BGSVoiceType* voiceType)
{
    // The voice type follows the inherited activator data.
    BGSVoiceType*& objectVoiceType =
        *reinterpret_cast<BGSVoiceType**>(reinterpret_cast<char*>(this) + 0x150);
    objectVoiceType = voiceType;
}
}   // namespace f4m_140306ca0

// @f4 0x140306ca0
// MenuTopicManager::SetReady3rdPersonCamera   menutopic.h:137
namespace f4m_140306cb0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140306cb0 {
    uint8_t unknown0[86];
    bool value;
};

// Stores the incoming value into the object's field.
void MenuTopicManager_SetReady3rdPersonCamera(Owner_140306cb0* p, bool value) { p->value = value; }
}   // namespace f4m_140306cb0

// @f4 0x140306cb0
// PlayerCharacter::SetSayingHello   playercharacter.h:1315
namespace f4m_140306cc0 {
extern "C" void PlayerCharacter_SetSayingHello(void* rcx, uint32_t edx)
{
    uint8_t* target = (uint8_t*)rcx + 0xe00;

    uint8_t bit_check = static_cast<uint8_t>(edx & 1);
    uint8_t shifted_bit = static_cast<uint8_t>(bit_check << 6);

    *target = (*target & 0xbf) | shifted_bit;
}
}   // namespace f4m_140306cc0

// @f4 0x140306cd0
// BGSTalkingActivator::SetVoiceType   bgstalkingactivator.h:47
namespace f4m_140306ce0 {
class BGSVoiceType;

class BGSTalkingActivator
{
public:
    void BGSTalkingActivator_SetVoiceType(BGSVoiceType* voiceType);
};

void BGSTalkingActivator::BGSTalkingActivator_SetVoiceType(BGSVoiceType* voiceType)
{
    // The voice type follows the inherited activator data.
    BGSVoiceType*& objectVoiceType =
        *reinterpret_cast<BGSVoiceType**>(reinterpret_cast<char*>(this) + 0x150);
    objectVoiceType = voiceType;
}
}   // namespace f4m_140306ce0

// @f4 0x1429c28d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429c28e0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429c28e0

// @f4 0x1429c2900
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429c2910 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429c2910

// @f4 0x1429c2910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c2920 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c2920

// @f4 0x1429c2920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c2930 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c2930

// @f4 0x1429c2930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429c2940 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c2940

// @f4 0x1429c2940
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c2950 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429c2950

// @f4 0x1429c2950
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c2960 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c2960

// @f4 0x1429c2970
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c2980 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c2980

// @f4 0x1429c2990
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c29a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c29a0

// @f4 0x1429c29a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c29b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c29b0

// @f4 0x1429c29c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c29d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c29d0

// @f4 0x1429c29e0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429c29f0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429c29f0

// @f4 0x1429c2a00
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c2a10 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c2a10

// @f4 0x1429c2a20
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c2a30 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c2a30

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

// @f4 0x1429c2a70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c2a80 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e3194;
extern "C" float DAT_1458e3198;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e3194 = v;
    DAT_1458e3198 = v;
}
}   // namespace f4m_1429c2a80

// @f4 0x1429c2aa0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c2ab0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e3184;
extern "C" float DAT_1458e3188;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e3184 = v;
    DAT_1458e3188 = v;
}
}   // namespace f4m_1429c2ab0

// @f4 0x142b63720
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b63730 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b63730() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b63730

// @f4 0x142b63780
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b63790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b63790

// @f4 0x142b63790
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b637a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b637a0

// @f4 0x142b637a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b637b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b637b0

// @f4 0x142b637b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b637c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b637c0
