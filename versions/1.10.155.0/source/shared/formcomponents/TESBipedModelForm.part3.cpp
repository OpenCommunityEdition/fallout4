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
