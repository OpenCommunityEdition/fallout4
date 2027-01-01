#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <typeinfo>

// @f4 0x140049920
// BGSCraftingUseSound::BGSCraftingUseSound   bgscraftingusesound.cpp:27
namespace f4m_140049920 {
class BGSCraftingUseSound {
public:
    virtual ~BGSCraftingUseSound() {}
    uint64_t unk08;
    BGSCraftingUseSound();
};

BGSCraftingUseSound::BGSCraftingUseSound() : unk08(0) {}

BGSCraftingUseSound* BGSCraftingUseSound_ctor(BGSCraftingUseSound* self)
{
    self->BGSCraftingUseSound::BGSCraftingUseSound();
    return self;
}
}   // namespace f4m_140049920

// @f4 0x140049940
// BGSCraftingUseSound::~BGSCraftingUseSound   bgscraftingusesound.cpp:33
namespace f4m_140049940 {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const DAT_142c4bf38[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent_140049940(BaseFormComponent* object)
{
    object->vtable = DAT_142c4bf38;
}
}   // namespace f4m_140049940

// @f4 0x140049960
// BGSCraftingUseSound::InitializeDataComponent   bgscraftingusesound.cpp:39
namespace f4m_140049960 {
void BGSCraftingUseSound_InitializeDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140049960

// @f4 0x140049970
// BGSCraftingUseSound::ClearDataComponent   bgscraftingusesound.cpp:45
namespace f4m_140049970 {
// Does nothing (an empty override or callback).
void BGSCraftingUseSound_ClearDataComponent()
{
}
}   // namespace f4m_140049970

// @f4 0x140049980
// BGSCraftingUseSound::CopyComponent   bgscraftingusesound.cpp:52
namespace f4m_140049980 {
struct BSTArrayBase_140049980 {
    uint32_t size;
    uint64_t unk08;
};

void BGSCraftingUseSound_CopyComponent(BSTArrayBase_140049980* dest, BSTArrayBase_140049980* src)
{
    if (src != 0)
        dest->unk08 = src->unk08;
}
}   // namespace f4m_140049980

// @f4 0x1400499a0
// BGSCraftingUseSound::InitComponent   bgscraftingusesound.cpp:61
namespace f4m_1400499a0 {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
};

class BGSSoundDescriptorForm;

TESForm* BGSAudio_GetSoundDescriptor(uint32_t formId);

class BGSCraftingUseSound_Base
{
public:
    virtual ~BGSCraftingUseSound_Base();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

class BGSCraftingUseSound : public BGSCraftingUseSound_Base
{
public:
    void BGSCraftingUseSound_InitComponent(TESForm* owner);

    union
    {
        uint32_t soundId;
        TESForm* sound;
    };
};

void BGSCraftingUseSound::BGSCraftingUseSound_InitComponent(TESForm* owner)
{
    uint32_t id = soundId;
    if (id && owner)
    {
        TESForm::AddCompileIndex(id, owner->GetFile(-1));
        sound = BGSAudio_GetSoundDescriptor(id);
    }
}
}   // namespace f4m_1400499a0

// @f4 0x1400499f0
// BGSCraftingUseSound::GetCraftingUseSound   bgscraftingusesound.cpp:74
namespace f4m_1400499f0 {
extern "C" void* TESForm_GetFormComponent(void* a, uint32_t tag);
void* BGSCraftingUseSound_GetCraftingUseSound(void* a)
{
    void* p = TESForm_GetFormComponent(a, 0x53554343);
    if (p) return *(void**)((char*)p + 8);
    return nullptr;
}
}   // namespace f4m_1400499f0

// @f4 0x140049a40
// TESForm::InitItemTT<BGSSoundDescriptorForm,BGSAudio::SoundResolver>   tesform.h:1165
namespace f4m_140049a40 {
struct FileList;
struct PluginFile;
struct FormData;

union SavedFormReference
{
    uint32_t formId;
    FormData* data;
};

PluginFile* TESForm_GetFile(const FileList* files, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formId, const PluginFile* file);
FormData* BGSAudio_GetSoundDescriptor(uint32_t formId);

bool TESForm_InitItemTT(SavedFormReference* reference, uint32_t& formId, const FileList* files)
{
    formId = reference->formId;
    if (formId && files)
    {
        const PluginFile* file = TESForm_GetFile(files, -1);
        TESForm_AddCompileIndex(&formId, file);
        reference->data = BGSAudio_GetSoundDescriptor(formId);
        return reference->data != 0;
    }
    return true;
}
}   // namespace f4m_140049a40

// @f4 0x140049ab0
// BGSCraftingUseSound::`scalar deleting destructor'
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140049ab0 {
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

BaseFormComponent* BGSCraftingUseSound_scalar_deleting_destructor(BaseFormComponent* object, unsigned int flags)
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
}   // namespace f4m_140049ab0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
