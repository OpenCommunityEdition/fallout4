#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <stddef.h>

// @f4 0x140146de0
// BGSPickupPutdownSounds::BGSPickupPutdownSounds   bgspickupputdownsounds.cpp:30
namespace f4m_140146df0 {
// Reference: saved FNV four-word reset constructor; target named vtable and16-byte zeroed payload independently verified.
// src: original RTTI ??_7BGSPickupPutdownSounds@@6B@. Explicit ABI storage view.
extern const unsigned char DAT_142c58788[];
struct Fields {void* first;void* second;};
struct BGSPickupPutdownSounds {const void* vtable;Fields fields;BGSPickupPutdownSounds* BGSPickupPutdownSounds_ctor();};
BGSPickupPutdownSounds* BGSPickupPutdownSounds::BGSPickupPutdownSounds_ctor(){vtable=DAT_142c58788;memset(&fields,0,sizeof(fields));return this;}
}   // namespace f4m_140146df0

// @f4 0x140146e00
// BGSPickupPutdownSounds::~BGSPickupPutdownSounds   bgspickupputdownsounds.cpp:36
namespace f4m_140146e10 {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const DAT_142c4bf38[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent_140146e10(BaseFormComponent* object)
{
    object->vtable = DAT_142c4bf38;
}
}   // namespace f4m_140146e10

// @f4 0x140146e20
// BGSPickupPutdownSounds::InitializeDataComponent   bgspickupputdownsounds.cpp:44
namespace f4m_140146e30 {
struct Object_140146e30
{
    void BGSPickupPutdownSounds_InitializeDataComponent();

    uint8_t unk00[0x8];
    void* first; // 0x08
    void* second; // 0x10
};

// Clears both pointers.
void Object_140146e30::BGSPickupPutdownSounds_InitializeDataComponent()
{
    first = NULL;
    second = NULL;
}
}   // namespace f4m_140146e30

// @f4 0x140146e40
// BGSPickupPutdownSounds::ClearDataComponent   bgspickupputdownsounds.cpp:53
namespace f4m_140146e50 {
// Does nothing (an empty override or callback).
void BGSPickupPutdownSounds_ClearDataComponent()
{
}
}   // namespace f4m_140146e50

// @f4 0x140146e50
// BGSPickupPutdownSounds::CopyComponent   bgspickupputdownsounds.cpp:75
namespace f4m_140146e60 {
class BaseFormComponent
{
public:
    virtual void unknown000();
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    uint64_t unknown008;
    uint64_t unknown010;
};

struct SoundFields
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint64_t unknown010;
};

void BGSPickupPutdownSounds_CopyComponent(SoundFields* object, BaseFormComponent* source)
{
    BGSPickupPutdownSounds* sounds = dynamic_cast<BGSPickupPutdownSounds*>(source);
    if (sounds)
    {
        object->unknown008 = sounds->unknown008;
        object->unknown010 = sounds->unknown010;
    }
}
}   // namespace f4m_140146e60

// @f4 0x140146ea0
// BGSPickupPutdownSounds::InitComponent   bgspickupputdownsounds.cpp:106
namespace f4m_140146eb0 {
class TESFile;

// src: RTTI; function names from the modding community
class TESForm {
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

TESForm* BGSAudio_GetSoundDescriptor(uint32_t formID);

// A reference to a form: its id as read from a file, replaced by the form itself once resolved.
union FormReference {
    uint32_t formID;
    TESForm* form;
};

// Turns the id read from the owner's file into the form it names.
inline void Resolve(FormReference& reference, TESForm* owner)
{
    uint32_t formID = reference.formID;
    if (formID && owner) {
        TESForm::AddCompileIndex(formID, owner->GetFile(-1));
        reference.form = BGSAudio_GetSoundDescriptor(formID);
    }
}

// A form component that refers to two other forms.
struct FormPairComponent {
    void BGSPickupPutdownSounds_InitComponent(TESForm* owner);

    uint64_t unk00;
    FormReference first;
    FormReference second;
};

// Resolves both references after the owner was loaded.
void FormPairComponent::BGSPickupPutdownSounds_InitComponent(TESForm* owner)
{
    Resolve(first, owner);
    Resolve(second, owner);
}
}   // namespace f4m_140146eb0

// @f4 0x140146f30
// BGSPickupPutdownSounds::GetPickupSound   bgspickupputdownsounds.cpp:123
namespace f4m_140146f40 {
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void* DAT_1436cee18;
extern "C" void* DAT_1436cb140;

struct Cls_140146f40 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" void* BGSPickupPutdownSounds_GetPickupSound(Cls_140146f40* self, uint8_t flag)
{
    void* rbx = nullptr;
    int flags = 0;
    void* cast = RTDynamicCast(self, nullptr, &DAT_1436cb140, &DAT_1436cee18, flags);
    if (cast != nullptr) {
        rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(cast) + 8);
        if (rbx != nullptr) {
            return rbx;
        }
    }
    if (flag == 0 || self == nullptr) {
        return rbx;
    }
    uint8_t t = self->unk1a;
    switch (t) {
    case 0x1d:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance()) + 0x538);
    case 0x1e:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance()) + 0x548);
    case 0x21:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance()) + 0x558);
    case 0x2b:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance()) + 0x528);
    default:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance()) + 0x518);
    }
}
}   // namespace f4m_140146f40

// @f4 0x140147040
// BGSPickupPutdownSounds::GetPutdownSound   bgspickupputdownsounds.cpp:162
namespace f4m_140147050 {
struct Object_140147050
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t  formType;   
};

struct Object2_140147050
{
    uint64_t unk00;
    uint64_t unk08;
    void*    pickupSound;   
};

struct GameSettings_140147050
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    void*    unk520;
    void*    unk528;
    void*    unk530;
    void*    unk538;
    void*    unk540;
    void*    unk548;
    void*    unk550;
    void*    unk558;
    void*    unk560;
};

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long vfdelta, void* srctype, void* targettype, int isreference);

extern uint8_t DAT_1436cee18;
extern uint8_t DAT_1436cb140;

GameSettings_140147050* BSTSingletonImplicit_QInstance();

void* BGSPickupPutdownSounds_GetPutdownSound(Object_140147050* form, uint8_t useFallback)
{
    void* result = 0;
    Object2_140147050* sounds = (Object2_140147050*)__RTDynamicCast(
        form, 0, &DAT_1436cb140, &DAT_1436cee18, 0);
    if (sounds != 0)
    {
        result = sounds->pickupSound;
        if (result != 0)
            return result;
    }

    if (!useFallback || form == 0)
        return result;

    GameSettings_140147050* settings;
    switch (form->formType)
    {
    case 0x1d:
        settings = BSTSingletonImplicit_QInstance();
        return settings->unk540;
    case 0x1e:
        settings = BSTSingletonImplicit_QInstance();
        return settings->unk550;
    case 0x21:
        settings = BSTSingletonImplicit_QInstance();
        return settings->unk560;
    case 0x2b:
        settings = BSTSingletonImplicit_QInstance();
        return settings->unk530;
    default:
        settings = BSTSingletonImplicit_QInstance();
        return settings->unk520;
    }
}
}   // namespace f4m_140147050

// @f4 0x140147150
// BGSPickupPutdownSounds::`scalar deleting destructor'
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140147160 {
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

BaseFormComponent* BGSPickupPutdownSounds_scalar_deleting_destructor(BaseFormComponent* object, unsigned int flags)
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
}   // namespace f4m_140147160
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
