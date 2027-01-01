#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <typeinfo>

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
