#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14014d460
// TESBipedModelForm::TESBipedModelForm   tesbipedmodelform.cpp:43
namespace f4m_14014d470 {
extern "C" void BGSModelMaterialSwap_ctor(void* self);
extern "C" void TESIcon_ctor(void* self);
extern "C" void BGSMessageIcon_ctor(void* self);
extern "C" void TESModel_ctor(void* self);
extern "C" void* DAT_142c58e58;
extern "C" void* DAT_142c58df8;

struct Cls_14014d470 {
    void* vtbl00;
    uint8_t unk08[0x40];
    uint8_t unk48[0x40];
    uint8_t unk88[0x10];
    uint8_t unk98[0x10];
    uint8_t unka8[0x30];
    void* vtbl_d8;
};

extern "C" Cls_14014d470* TESBipedModelForm_ctor(Cls_14014d470* self)
{
    self->vtbl00 = &DAT_142c58e58;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    int esi = 1;
    do {
        BGSModelMaterialSwap_ctor(rbx);
        rbx += 0x40;
        --esi;
    } while (esi >= 0);

    rbx = reinterpret_cast<uint8_t*>(self) + 0x88;
    esi = 1;
    do {
        TESIcon_ctor(rbx);
        rbx += 0x10;
        --esi;
    } while (esi >= 0);

    rbx = reinterpret_cast<uint8_t*>(self) + 0xa8;
    int edi = 1;
    do {
        BGSMessageIcon_ctor(rbx);
        rbx += 0x18;
        --edi;
    } while (edi >= 0);

    TESModel_ctor(reinterpret_cast<uint8_t*>(self) + 0xd8);
    self->vtbl_d8 = &DAT_142c58df8;

    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 8);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(reinterpret_cast<uint8_t*>(self) + 8);

    vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x48);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(reinterpret_cast<uint8_t*>(self) + 0x48);

    vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x88);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(reinterpret_cast<uint8_t*>(self) + 0x88);

    vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x98);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(reinterpret_cast<uint8_t*>(self) + 0x98);

    vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0xd8);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(reinterpret_cast<uint8_t*>(self) + 0xd8);

    return self;
}
}   // namespace f4m_14014d470

// @f4 0x14014d650
// TESBipedModelForm::InitializeDataComponent   tesbipedmodelform.cpp:60
namespace f4m_14014d660 {
// Sets a biped model component's data to its defaults: both world models, both inventory icons and the constraint
// template set theirs.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    unsigned char unknown008[0x38];
};

class TESIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x8];
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x10];
};

class TESModelRDT : public BaseFormComponent
{
};

// src: RTTI (TESBipedModelForm)
class TESBipedModelForm : public BaseFormComponent
{
public:
    void TESBipedModelForm_InitializeDataComponent();

    BGSModelMaterialSwap worldModel[2];
    TESIcon inventoryIcon[2];
    BGSMessageIcon messageIcon[2];
    TESModelRDT constraintTemplate;
};

void TESBipedModelForm::TESBipedModelForm_InitializeDataComponent()
{
    worldModel[0].InitializeDataComponent();
    worldModel[1].InitializeDataComponent();
    inventoryIcon[0].InitializeDataComponent();
    inventoryIcon[1].InitializeDataComponent();
    constraintTemplate.InitializeDataComponent();
}
}   // namespace f4m_14014d660

// @f4 0x14014d6b0
// TESBipedModelForm::ClearDataComponent   tesbipedmodelform.cpp:86
namespace f4m_14014d6c0 {
// Clears a biped model component's data: both world models, both inventory icons and the constraint template clear
// theirs.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    unsigned char unknown008[0x38];
};

class TESIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x8];
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x10];
};

class TESModelRDT : public BaseFormComponent
{
};

// src: RTTI (TESBipedModelForm)
class TESBipedModelForm : public BaseFormComponent
{
public:
    void TESBipedModelForm_ClearDataComponent();

    BGSModelMaterialSwap worldModel[2];
    TESIcon inventoryIcon[2];
    BGSMessageIcon messageIcon[2];
    TESModelRDT constraintTemplate;
};

void TESBipedModelForm::TESBipedModelForm_ClearDataComponent()
{
    worldModel[0].ClearDataComponent();
    worldModel[1].ClearDataComponent();
    inventoryIcon[0].ClearDataComponent();
    inventoryIcon[1].ClearDataComponent();
    constraintTemplate.ClearDataComponent();
}
}   // namespace f4m_14014d6c0

// @f4 0x14014d710
// TESBipedModelForm::InitComponent   tesbipedmodelform.cpp:120
namespace f4m_14014d720 {
extern "C" void TESBipedModelForm_InitComponent(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** vtable1 = *reinterpret_cast<void***>(p + 8);
    typedef void (*Func1)(void*, void*);
    Func1 f1 = reinterpret_cast<Func1>(vtable1[4]);
    f1(p + 8, arg);
    void** vtable2 = *reinterpret_cast<void***>(p + 0x48);
    typedef void (*Func2)(void*, void*);
    Func2 f2 = reinterpret_cast<Func2>(vtable2[4]);
    f2(p + 0x48, arg);
}
}   // namespace f4m_14014d720

// @f4 0x14014d750
// TESBipedModelForm::CopyComponent   tesbipedmodelform.cpp:129
namespace f4m_14014d760 {
// Clears a biped model component's data: both world models, both inventory icons and the constraint template clear
// theirs.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads in its order: Visual C++ gives
// overloads their slots in reverse).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy);                   // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);   // 05
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    unsigned char unknown008[0x38];
};

class TESIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x8];
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x10];
};

class TESModelRDT : public BaseFormComponent
{
};

// src: RTTI (TESBipedModelForm)
class TESBipedModelForm : public BaseFormComponent
{
public:
    void TESBipedModelForm_CopyComponent(BaseFormComponent* source);

    BGSModelMaterialSwap worldModel[2];
    TESIcon inventoryIcon[2];
    BGSMessageIcon messageIcon[2];
    TESModelRDT constraintTemplate;
};

void TESBipedModelForm::TESBipedModelForm_CopyComponent(BaseFormComponent* source)
{
    TESBipedModelForm* other = dynamic_cast<TESBipedModelForm*>(source);
    if (other) {
        worldModel[0].CopyComponent(&other->worldModel[0]);
        worldModel[1].CopyComponent(&other->worldModel[1]);
        inventoryIcon[0].CopyComponent(&other->inventoryIcon[0]);
        messageIcon[0].CopyComponent(&other->messageIcon[0]);
        inventoryIcon[1].CopyComponent(&other->inventoryIcon[1]);
        messageIcon[1].CopyComponent(&other->messageIcon[1]);
        constraintTemplate.CopyComponent(&other->constraintTemplate);
    }
}
}   // namespace f4m_14014d760

// @f4 0x14014d830
// TESBipedModelForm::GetFormAsBipedModel   tesbipedmodelform.cpp:190
namespace f4m_14014d840 {
struct ArmorFormView14014d840 {
    void* vtable;
    char unk08[0x12];
    uint8_t formType;
    char unk1b[0xad];
    char armorComponent[8];
};

// src: reasoned name (checks form type 0x1D, ARMO, and returns its component at 0xC8)
void* GetArmorComponentFromForm(ArmorFormView14014d840* form) {
    if (form && form->formType == 0x1d)
        return form->armorComponent;
    return 0;
}
}   // namespace f4m_14014d840

// @f4 0x14014d850
// TESBipedModelForm::GetIcon   tesbipedmodelform.cpp:239
namespace f4m_14014d860 {
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436d4320[];
__int64 RTDynamicCast(__int64, int, __int64, __int64, int);
const char* BSFixedString_QString(const char*);
unsigned int BSFixedString_QLength(const char*);
__int64 TESObjectREFR_GetOwnerAsNPC(__int64);
int TESActorBase_GetSex(__int64);

struct TESForm;
struct TESObjectREFR;

// TESBipedModelForm::GetIcon  // src: PC_PDB_2019 0x14014d860
const char* TESBipedModelForm_GetIcon(TESForm* apObj, TESObjectREFR* apRef)
{
    const char* icon = (const char*)RTDynamicCast(
        (__int64)apObj, 0, (__int64)DAT_1436cb140, (__int64)DAT_1436d4320, 0);
    if (icon != nullptr)
    {
        if (apRef == nullptr)
            return BSFixedString_QString(icon + 144);
        __int64 owner = TESObjectREFR_GetOwnerAsNPC((__int64)apRef);
        int sex;
        if (owner != 0)
            sex = TESActorBase_GetSex(owner);
        else
            sex = 0;
        if (BSFixedString_QLength(icon + 16 * ((__int64)sex + 9)) == 0 && sex == 1)
            sex = 0;
        return BSFixedString_QString(icon + 16 * ((__int64)sex + 9));
    }
    return icon;
}
}   // namespace f4m_14014d860

// @f4 0x14014d920
// TESBipedModelForm::GetMessageIcon   tesbipedmodelform.cpp:266
namespace f4m_14014d930 {
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

struct SexIcon
{
    BSFixedString path;
    char pad08[16];
};

class TESNPC
{
public:
    SEX GetSex();
};

TESNPC* TESObjectREFR_GetOwnerAsNPC(TESObjectREFR* ref);

class TESBipedModelForm
{
public:
    virtual ~TESBipedModelForm();
    char pad08[0xb8 - 8];
    SexIcon icons[2];
    static const char* GetMessageIcon(TESForm* apObj, TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x14014d930
const char* TESBipedModelForm::GetMessageIcon(TESForm* apObj, TESObjectREFR* apRef)
{
    TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(apObj);
    if (biped)
    {
        if (!apRef)
            return biped->icons[0].path.QString();
        TESNPC* owner = TESObjectREFR_GetOwnerAsNPC(apRef);
        int sex = owner ? owner->GetSex() : SEX_MALE;
        if (!biped->icons[sex].path.QLength() && sex == SEX_FEMALE)
            sex = SEX_MALE;
        return biped->icons[sex].path.QString();
    }
    return 0;
}
}   // namespace f4m_14014d930

// @f4 0x14014da00
// TESBipedModelForm::GetWorldModel   tesbipedmodelform.cpp:217
namespace f4m_14014da10 {
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void* TESObjectREFR_GetOwnerAsNPC(void* self);
extern "C" int TESActorBase_GetSex(void* self);
extern "C" int BSFixedString_QLength(void* self);
extern "C" void* DAT_1436d4320;
extern "C" void* DAT_1436cb140;

extern "C" void* TESBipedModelForm_GetWorldModel(void* self, void* a2)
{
    void* rdi = RTDynamicCast(self, nullptr, &DAT_1436cb140, &DAT_1436d4320, 0);
    if (rdi == nullptr) {
        return nullptr;
    }
    int ebx;
    if (a2 == nullptr) {
        void* rcx = reinterpret_cast<uint8_t*>(rdi) + 8;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        return reinterpret_cast<void*(*)(void*)>(vtbl[7])(rcx);
    }
    void* rax = TESObjectREFR_GetOwnerAsNPC(a2);
    if (rax != nullptr) {
        ebx = TESActorBase_GetSex(rax);
    } else {
        ebx = 0;
    }
    void* rcx = reinterpret_cast<uint8_t*>(rdi) + 0x10 + (static_cast<int64_t>(ebx) << 6);
    if (BSFixedString_QLength(rcx) == 0) {
        if (ebx == 1) {
            ebx = 0;
        }
    }
    rcx = reinterpret_cast<uint8_t*>(rdi) + 8 + (static_cast<int64_t>(ebx) << 6);
    void** vtbl = *reinterpret_cast<void***>(rcx);
    return reinterpret_cast<void*(*)(void*)>(vtbl[7])(rcx);
}
}   // namespace f4m_14014da10

// @f4 0x14014dac0
// TESBipedModelForm::GetWorldTESModel   tesbipedmodelform.cpp:294
namespace f4m_14014dad0 {
struct BSFixedString
{
    const void* data;

    uint32_t BSFixedString_QLength() const;
};

// One 0x40-byte model entry: the model path at +0x08.
struct BipedModel
{
    const void* const* vtable;
    BSFixedString model;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

class TESBipedModelForm
{
public:
    virtual ~TESBipedModelForm();

    BipedModel models[2];
};

class TESNPC
{
public:
    int TESActorBase_GetSex() const;
};

class TESObjectREFR
{
public:
    TESNPC* TESObjectREFR_GetOwnerAsNPC() const;
};

// Picks the form's biped model for the reference's sex, falling back to the first model when the second has no path.
BipedModel* TESBipedModelForm_GetWorldTESModel(TESForm* form, TESObjectREFR* ref)
{
    TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(form);
    if (!biped)
        return 0;
    if (!ref)
        return &biped->models[0];
    TESNPC* npc = ref->TESObjectREFR_GetOwnerAsNPC();
    int sex = npc ? npc->TESActorBase_GetSex() : 0;
    if (biped->models[sex].model.BSFixedString_QLength() == 0 && sex == 1)
        sex = 0;
    return &biped->models[sex];
}
}   // namespace f4m_14014dad0

// @f4 0x14014db80
// TESBipedModelForm::GetWorldTESModel   tesbipedmodelform.cpp:316
namespace f4m_14014db90 {
extern "C" int32_t BSFixedString_QLength(void* self);

extern "C" void* TESBipedModelForm_GetWorldTESModel_2(void* self, int32_t index)
{
    int32_t idx = index;
    int32_t ok = BSFixedString_QLength(reinterpret_cast<uint8_t*>(self) + 0x10 + (static_cast<int64_t>(idx) << 6));
    if (ok == 0 && idx == 1) {
        idx = 0;
    }
    return reinterpret_cast<uint8_t*>(self) + 8 + (static_cast<int64_t>(idx) << 6);
}
}   // namespace f4m_14014db90

// @f4 0x14014dbd0
// TESBipedModelForm::GetIcon   tesbipedmodelform.cpp:342
namespace f4m_14014dbe0 {
struct LocalizedEntry // src: reasoned
{
    void* unk00;
    void* unk08;
};

int32_t BSFixedString_QLength( const LocalizedEntry* entry );
const char* BSFixedString_QString( const LocalizedEntry* entry );

struct EntryTable // src: reasoned
{
    uint64_t unk00[18];
    LocalizedEntry entries[4];

    const char* TESBipedModelForm_GetIcon_f( int32_t index ) const;
};

const char* EntryTable::TESBipedModelForm_GetIcon_f( int32_t index ) const
{
    if ( BSFixedString_QLength( &entries[index] ) == 0 && index == 1 )
    {
        index = 0;
    }
    return BSFixedString_QString( &entries[index] );
}
}   // namespace f4m_14014dbe0

// @f4 0x14014dc20
// TESBipedModelForm::GetMessageIcon   tesbipedmodelform.cpp:360
namespace f4m_14014dc30 {
extern uint32_t BSFixedString_QLength(const void *string);
extern const char *BSFixedString_QString(const void *string);
inline const void *PreferredTextSlot(const void *object, int32_t index) {
  return static_cast<const uint8_t *>(object) +
         (static_cast<int64_t>(index) * 3 + 23) * 8;
}
// src: reasoned — selects the preferred text slot with a fallback for an empty
// alternate.
const char *GetPreferredSlotText(const void *object, int32_t index) {
  if (!BSFixedString_QLength(PreferredTextSlot(object, index)) && index == 1)
    index = 0;
  return BSFixedString_QString(PreferredTextSlot(object, index));
}
}   // namespace f4m_14014dc30

// @f4 0x14014dc80
// TESBipedModelForm::GetWorldModel   tesbipedmodelform.cpp:329
namespace f4m_14014dc90 {
// src: RTTI (class key TESModel)
class TESModel {
public:
    virtual ~TESModel();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Copy(TESModel* source);
    virtual const char* GetName();

    BSFixedString name;  // +0x08
    uint64_t unk10;      // +0x10
    uint64_t unk18;      // +0x18
    uint64_t unk20;      // +0x20
    uint32_t unk28;      // +0x28
    uint8_t unk2c;       // +0x2c
    uint8_t pad2d[3];
};

// src: RTTI (class key BGSModelMaterialSwap)
class BGSModelMaterialSwap : public TESModel {
public:
    void* materialSwap;       // +0x30
    float materialSwapScale;  // +0x38
};

// src: RTTI (base class of the form components)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
};

// src: RTTI (class key TESBipedModelForm)
class TESBipedModelForm : public BaseFormComponent {
public:
    const char* GetModelName(int index);

    BGSModelMaterialSwap models[2];  // +0x08
};

// src: reasoned name (length of an engine string)
int BSFixedString_QLength(const BSFixedString* value);

// Name of the male or female model; an empty female model falls back to the
// male one.
const char* TESBipedModelForm::GetModelName(int index)
{
    if (!BSFixedString_QLength(&models[index].name)) {
        if (index == 1) {
            index = 0;
        }
    }
    return models[index].GetName();
}
}   // namespace f4m_14014dc90

// @f4 0x14014dd00
// TESBipedModelForm::CalcFemaleFilename   tesbipedmodelform.cpp:385
namespace f4m_14014dd10 {
// src: PC_PDB_2019 0x14014dd10
// TESBipedModelForm::CalcFemaleFilename

class TESBipedModelForm;

template <class T, int N>
class DynamicMemoryManagementPol {
    friend class TESBipedModelForm;

protected:
    size_t Allocate(size_t aCount, char*& apBuffer);

public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <class T, int N, template <class, int> class Policy>
class BSStringT : public DynamicMemoryManagementPol<T, N> {
public:
    bool Set(const char* apSource, size_t aLength);
};

class MemoryManager {
    friend class TESBipedModelForm;

protected:
    static void UpdateInitState(char* apManager, uint32_t* apFence);

public:
    void Deallocate(void* apBlock, bool aThreadSafe);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern const char DAT_142c58e90[];

class TESBipedModelForm {
public:
    static void CalcFemaleFilename(const char* apMaleFilename,
                                   BSStringT<char, -1, DynamicMemoryManagementPol>& aOutFemaleFilename);
};

// src: PC_PDB_2019 0x14014dd10
void TESBipedModelForm::CalcFemaleFilename(
    const char* apMaleFilename,
    BSStringT<char, -1, DynamicMemoryManagementPol>& aOutFemaleFilename)
{
    char* const oldString = aOutFemaleFilename.pString;
    size_t capacity = 1;

    if (capacity > aOutFemaleFilename.sMaxLen) {
        size_t allocated = aOutFemaleFilename.Allocate(capacity, aOutFemaleFilename.pString);
        aOutFemaleFilename.sMaxLen = static_cast<uint16_t>(allocated <= 0xffffu ? allocated : uint64_t(0xffffu));
        if (aOutFemaleFilename.sMaxLen < capacity)
            capacity = aOutFemaleFilename.sMaxLen;
    }

    if (aOutFemaleFilename.pString) {
        if (capacity) {
            aOutFemaleFilename.pString[0] = '\0';
            aOutFemaleFilename.sLen = 0;
        } else {
            aOutFemaleFilename.pString = 0;
            aOutFemaleFilename.sLen = 0;
            aOutFemaleFilename.sMaxLen = 0;
        }

        if (oldString != aOutFemaleFilename.pString && oldString) {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
            DAT_1438cc980.Deallocate(oldString, false);
        }
    }

    if (apMaleFilename && *apMaleFilename) {
        char filename[260];
        strcpy_s(filename, sizeof(filename), apMaleFilename);
        char* marker = strstr(filename, DAT_142c58e90);
        if (marker) {
            marker[1] = 'F';
            aOutFemaleFilename.Set(filename, 0);
        }
    }
}
}   // namespace f4m_14014dd10

// @f4 0x14014e060
// TESModelRDT::TESModelRDT
namespace f4m_14014e070 {
extern char DAT_142c58df8;

struct VtableObject {
    void* vtable;
};

void TESModel_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESModelRDT_ctor(VtableObject* object)
{
    TESModel_ctor(object);
    object->vtable = &DAT_142c58df8;
    return object;
}
}   // namespace f4m_14014e070

// @f4 0x14014e0a0
// TESBipedModelForm::`scalar deleting destructor'
namespace f4m_14014e0b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESBipedModelForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESBipedModelForm_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESBipedModelForm_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14014e0b0

// @f4 0x14014e100
// TESModelRDT::`scalar deleting destructor'
namespace f4m_14014e110 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESModel_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESModelRDT_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESModel_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14014e110

// @f4 0x142b57a10
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b57a20 {
class BSHandleRefObject142b57a20 {
public:
    virtual ~BSHandleRefObject142b57a20();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b57a20 {
    BSHandleRefObject142b57a20* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b57a20 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b57a20()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b57a20* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b57a20* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b57a20
