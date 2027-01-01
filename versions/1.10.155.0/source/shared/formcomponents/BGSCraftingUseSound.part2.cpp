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
