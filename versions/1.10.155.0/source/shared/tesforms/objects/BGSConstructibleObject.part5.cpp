#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1402e75e0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1402e75f0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1402e75f0

// @f4 0x1402e7640
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1402e7650 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1402e7650

// @f4 0x1402e77c0
// BGSConstructibleObject::InitializeData   bgsconstructibleobject.cpp:107
namespace f4m_1402e77d0 {
// Sets a constructible object form's data to its defaults: no created item, no bench keyword, no required items.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class TESForm;
class BGSKeyword;

// src: RTTI (BGSConstructibleObject)
class BGSConstructibleObject
{
public:
    void BGSConstructibleObject_InitializeData();

    unsigned char unknown000[0x50];
    void* requiredItems;
    unsigned char unknown058[0x8];
    TESForm* createdItem;
    BGSKeyword* benchKeyword;
};

void BGSConstructibleObject::BGSConstructibleObject_InitializeData()
{
    createdItem = 0;
    benchKeyword = 0;
    requiredItems = 0;
}
}   // namespace f4m_1402e77d0

// @f4 0x1402e8080
// BGSConstructibleObject::PlayerPassesConditions   bgsconstructibleobject.cpp:315
namespace f4m_1402e8090 {
extern "C" void* pPlayer;
extern "C" bool  TESCondition_IsTrue(void* field, void* a, void* b);

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x58];
    void*   m_pField58;  // 0x58
};

// src: reasoned name
bool BGSConstructibleObject_PlayerPassesConditions(Self* self)
{
    if (self->m_pField58)
    {
        void* global = pPlayer;
        if (!TESCondition_IsTrue(&self->m_pField58, global, global))
            return false;
    }

    return true;
}
}   // namespace f4m_1402e8090

// @f4 0x1402e8160
// BGSConstructibleObject::RefHasRequiredItems   bgsconstructibleobject.cpp:585
namespace f4m_1402e8170 {
extern "C" bool TESObjectREFR_MakeInventoryChanges(void* self);
extern "C" bool BGSConstructibleObject_ListHasRequiredItems(void* self, void* a, void* b, uint8_t c);

struct Cls_1402e8170 {
    uint8_t unk00[0xf8];
    void* unk_f8;
};

extern "C" bool BGSConstructibleObject_RefHasRequiredItems(void* self, Cls_1402e8170* obj, void* a, uint8_t b)
{
    if (TESObjectREFR_MakeInventoryChanges(obj)) {
        if (BGSConstructibleObject_ListHasRequiredItems(self, obj->unk_f8, a, b)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1402e8170

// @f4 0x1402e83f0
// BGSConstructibleObject::RefHasRequiredItems   bgsconstructibleobject.cpp:572
namespace f4m_1402e8400 {
extern "C" bool TESObjectREFR_MakeInventoryChanges(void* self);
extern "C" bool BGSConstructibleObject_ListHasRequiredItems(void* self, void* a, void* b, uint8_t c);

struct Cls_1402e8400 {
    uint8_t unk00[0x50];
    void* unk50;
};

struct Cls_1402e8400_arg {
    uint8_t unk00[0xf8];
    void* unk_f8;
};

extern "C" bool BGSConstructibleObject_RefHasRequiredItems_2(Cls_1402e8400* self, Cls_1402e8400_arg* arg, void* r8, uint8_t r9)
{
    void* rbp = self->unk50;
    if (TESObjectREFR_MakeInventoryChanges(arg)) {
        if (BGSConstructibleObject_ListHasRequiredItems(rbp, arg->unk_f8, r8, r9)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1402e8400

// @f4 0x1402ea690
// `anonymous namespace'::RecipeFinder::QFound   bgsconstructibleobject.cpp:356
namespace f4m_1402ea6a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* RecipeFinder_QFound(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ea6a0

// @f4 0x1402ea6a0
// `anonymous namespace'::ComponentFinder::QHasRequired   bgsconstructibleobject.cpp:479
namespace f4m_1402ea6b0 {
struct Obj {
    char m_pad_0x0[0x1c];
    int m_value;
};

bool ComponentFinder_QHasRequired(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1402ea6b0

// @f4 0x1402ea6d0
// `anonymous namespace'::ComponentFinder::QStillNeeded   bgsconstructibleobject.cpp:478
namespace f4m_1402ea6e0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402ea6e0 {
    uint8_t unknown0[28];
    int value;
};

// Reads the value through argument 1.
int ComponentFinder_QStillNeeded(Owner_1402ea6e0* p) { return p->value; }
}   // namespace f4m_1402ea6e0

// @f4 0x1429c13b0
// `anonymous namespace'::`dynamic initializer for 'iCraftingAptitudeComponentPrimary''   bgsconstructibleobject.cpp:46
namespace f4m_1429c13c0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e17d8[];
void SettingT_InitCollection();
void destroy_iCraftingAptitudeComponentPrimary();
int atexit_f(void (*callback)());

// src: string iCraftingAptitudeComponentPrimary; registers the game setting and its exit handler.
int RegisterICraftingAptitudeComponentPrimary() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e17d8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iCraftingAptitudeComponentPrimary);
}
}   // namespace f4m_1429c13c0

// @f4 0x1429c1410
// `anonymous namespace'::`dynamic initializer for 'iCraftingAptitudeComponentSecondary''   bgsconstructibleobject.cpp:47
namespace f4m_1429c1420 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e17f0[];
void SettingT_InitCollection();
void destroy_iCraftingAptitudeComponentSecondary();
int atexit_f(void (*callback)());

// src: string iCraftingAptitudeComponentSecondary; registers the game setting and its exit handler.
int RegisterICraftingAptitudeComponentSecondary() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e17f0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iCraftingAptitudeComponentSecondary);
}
}   // namespace f4m_1429c1420

// @f4 0x1429c1470
// `anonymous namespace'::`dynamic initializer for 'iCraftingAptitudeComponentTertiary''   bgsconstructibleobject.cpp:48
namespace f4m_1429c1480 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e1808[];
void SettingT_InitCollection();
void destroy_iCraftingAptitudeComponentTertiary();
int atexit_f(void (*callback)());

// src: string iCraftingAptitudeComponentTertiary; registers the game setting and its exit handler.
int RegisterICraftingAptitudeComponentTertiary() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e1808);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iCraftingAptitudeComponentTertiary);
}
}   // namespace f4m_1429c1480

// @f4 0x142b62990
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b629a0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142b629a0

// @f4 0x142b62a60
// `anonymous namespace'::`dynamic atexit destructor for 'iCraftingAptitudeComponentPrimary''
namespace f4m_142b62a70 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436e17d8;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void destroy_iCraftingAptitudeComponentPrimary()
{
    DAT_1436e17d8.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e17d8);
    Setting_dtor(&DAT_1436e17d8);
}
}   // namespace f4m_142b62a70

// @f4 0x142b62aa0
// `anonymous namespace'::`dynamic atexit destructor for 'iCraftingAptitudeComponentSecondary''
namespace f4m_142b62ab0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iCraftingAptitudeComponentSecondary" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e17f0;

void SettingDestructor_iCraftingAptitudeComponentSecondary()
{
    DAT_1436e17f0 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e17f0);

    Setting_dtor(&DAT_1436e17f0);
}
}   // namespace f4m_142b62ab0

// @f4 0x142b62ae0
// `anonymous namespace'::`dynamic atexit destructor for 'iCraftingAptitudeComponentTertiary''
namespace f4m_142b62af0 {
struct Setting;
struct GameSettingCollection;

extern "C" {
void SettingT_InitCollection();
void Setting_dtor(Setting* pSetting);
extern const unsigned char DAT_142c4a918[];
extern GameSettingCollection* SettingT_pCollection;
extern Setting DAT_1436e1808;
}

// Global setting object; only its vftable pointer is touched here. // src: PDB 1.10.155
struct Setting {
    const void* __vftable;
};

// Game setting collection; Remove is the third virtual slot (offset 0x10). // src: PDB 1.10.155
struct GameSettingCollection {
    virtual void slot0();
    virtual void slot1();
    virtual void Remove(Setting* pSetting);
};

// dynamic atexit destructor for iCraftingAptitudeComponentTertiary // src: PDB 1.10.155
void destroy_iCraftingAptitudeComponentTertiary()
{
    DAT_1436e1808.__vftable = DAT_142c4a918;
    SettingT_InitCollection();
    GameSettingCollection* pCollection = SettingT_pCollection;
    pCollection->Remove(&DAT_1436e1808);
    Setting_dtor(&DAT_1436e1808);
}
}   // namespace f4m_142b62af0
