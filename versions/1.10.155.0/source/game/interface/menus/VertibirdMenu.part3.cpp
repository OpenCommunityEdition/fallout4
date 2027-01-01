#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <cstring>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include <intrin.h>

// @f4 0x140be9450
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140be9460 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140be9460

// @f4 0x140be94a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140be94b0 {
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
}   // namespace f4m_140be94b0

// @f4 0x140be9730
// VertibirdMenu::MapCodeObjectFunctions   vertibirdmenu.cpp:58
namespace f4m_140be9740 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* target, const char* name, int argument);

// Calls SWFToCodeFunctionHandler_MapCodeMethodToASFunction on target with the name "Land" and 0.  src: STRING "Land"
void CallLand(void* target)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(target, "Land", 0);
}
}   // namespace f4m_140be9740

// @f4 0x140be9750
// VertibirdMenu::OnBeginFastTravel   vertibirdmenu.cpp:84
namespace f4m_140be9760 {
extern void* DAT_1458d0898;
extern void* DAT_1458d0ac8;

uint8_t UI_GetMenuOpen(void*, void*);
void* InterfaceStrings_QVertibirdMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void VertibirdMenu_OnBeginFastTravel()
{
    void* value = DAT_1458d0898;
    if (UI_GetMenuOpen(value, InterfaceStrings_QVertibirdMenu()) == 0) {
        void* value2 = DAT_1458d0ac8;
        UIMessageQueue_AddMessage(value2, InterfaceStrings_QVertibirdMenu(), 1);
    }
}
}   // namespace f4m_140be9760

// @f4 0x140be97a0
// VertibirdMenu::OnEndFastTravel   vertibirdmenu.cpp:92
namespace f4m_140be97b0 {
extern void* DAT_1458d0ac8;

void* InterfaceStrings_QVertibirdMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void VertibirdMenu_OnEndFastTravel()
{
    void* value = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QVertibirdMenu(), 3);
}
}   // namespace f4m_140be97b0

// @f4 0x140be97e0
// <lambda_5766844a9c5fe70e4c5e413faeb53790>::operator()   aiprocess.h:1380
namespace f4m_140be97f0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_5766844a_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140be97f0

// @f4 0x140be9810
// <lambda_7f167b6a82a9499d654b0f0ad1e6d2f9>::operator()   aiprocess.h:1395
namespace f4m_140be9820 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_7f167b6a_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140be9820

// @f4 0x140be9840
// <lambda_817ef81da75d85145acd79d4e0042a3d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140be9850 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_817ef81d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140be9850

// @f4 0x140be98c0
// <lambda_ab43bddca6c56f4ae1f713780facdcd1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140be98d0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ab43bddc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140be98d0

// @f4 0x140be9970
// <lambda_abbd7bd9b897e4420e27dd04d44ce50e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140be9980 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_abbd7bd9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140be9980

// @f4 0x140be9990
// <lambda_abbd7bd9b897e4420e27dd04d44ce50e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140be99a0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_abbd7bd9(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140be99a0

// @f4 0x140be99e0
// <lambda_a0ab6bad4f67605d63be14f197480d3f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140be99f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a0ab6bad_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140be99f0

// @f4 0x140be9a30
// <lambda_a0ab6bad4f67605d63be14f197480d3f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140be9a40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a0ab6bad(ManagedObject* const& object)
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
}   // namespace f4m_140be9a40

// @f4 0x140be9ab0
// <lambda_5513b457a85403db5c886a06ce0e2906>::operator()   aiprocess.h:1441
namespace f4m_140be9ac0 {
// src: modding community (TESForm_140be9ac0, formType at 0x1A)
struct TESForm_140be9ac0
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_140be9ac0* const& form);

struct FormTypeFilter_140be9ac0
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_5513b457_op_call(const FormTypeFilter_140be9ac0* filter, TESForm_140be9ac0* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_140be9ac0

// @f4 0x140be9af0
// <lambda_642c3c2568692bd85a77afdd88c28aa7>::operator()   aiprocess.h:1453
namespace f4m_140be9b00 {
void BSTArray_Add_2(void* apArg1);

int lambda_642c3c25_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140be9b00

// @f4 0x140be9b30
// <lambda_9f98d7c013f401be993ce1e0c46b60ac>::operator()   aiprocess.h:1441
namespace f4m_140be9b40 {
struct Form_140be9b40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140be9b40
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140be9b40** form);

struct Functor_140be9b40
{
    const uint8_t* formType;
    Collector_140be9b40** collector;

    uint32_t operator()(Form_140be9b40** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_9f98d7c0_op_call(Functor_140be9b40* self, Form_140be9b40** form)
{
    return (*self)(form);
}
}   // namespace f4m_140be9b40

// @f4 0x140be9b60
// TMenuFactory<VertibirdMenu,&g_pVertibirdMenuNameA>::TMenuFactory<VertibirdMenu,&g_pVertibirdMenuNameA>   tmenufactory.h:39
namespace f4m_140be9b70 {
extern unsigned char g_pVertibirdMenuNameA_f[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void TMenuFactory_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_ctor(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = UI_ctor(DAT_145a66dd0);
    }
    UI_RegisterMenu(DAT_1458d0898, g_pVertibirdMenuNameA_f, TMenuFactory_CreateMenu, object2);
    return object;
}
}   // namespace f4m_140be9b70

// @f4 0x140be9bd0
// VertibirdMenu::`scalar deleting destructor'
namespace f4m_140be9be0 {
// Scaleform memory heap: only its Free slot (vtable +0x60) is used here
struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};
// Scaleform::Memory::pGlobalHeap
extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// VertibirdMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct VertibirdMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of VertibirdMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const DAT_142d281e8[];
extern const void* const DAT_142d28298[];
// GameMenuBase destructor
void GameMenuBase_dtor(VertibirdMenu* menu);

// src: RTTI: scalar deleting destructor of VertibirdMenu (vtable slot 0)
VertibirdMenu* VertibirdMenu_ScalarDeletingDestructor(VertibirdMenu* menu, uint32_t flags)
{
    menu->vtable = DAT_142d281e8;
    menu->inputEventUserVtable = DAT_142d28298;
    GameMenuBase_dtor(menu);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, menu);
    }
    return menu;
}
}   // namespace f4m_140be9be0

// @f4 0x142a8d410
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a8d420 {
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
}   // namespace f4m_142a8d420

// @f4 0x142a8d440
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8d450 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8d450

// @f4 0x142a8d450
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a8d460 {
struct FloatPair
{
    float first;
    float second;
};

extern FloatPair Render_Matrix3x4_Identity, DAT_1458d0818, DAT_1458d0820;
extern FloatPair DAT_1458d0828, DAT_1458d0830, DAT_1458d0838;

void init_Identity()
{
    std::memset(&Render_Matrix3x4_Identity, 0, sizeof(FloatPair));
    std::memset(&DAT_1458d0820, 0, sizeof(FloatPair));
    std::memset(&DAT_1458d0838, 0, sizeof(FloatPair));

    Render_Matrix3x4_Identity.first = 1.0f;
    DAT_1458d0820.second = 1.0f;
    DAT_1458d0838.first = 1.0f;

    std::memset(&DAT_1458d0818, 0, sizeof(FloatPair));
    std::memset(&DAT_1458d0828, 0, sizeof(FloatPair));
    std::memset(&DAT_1458d0830, 0, sizeof(FloatPair));
}
}   // namespace f4m_142a8d460

// @f4 0x142a8d4a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a8d4b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a8d4b0

// @f4 0x142a8d4b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a8d4c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a8d4c0

// @f4 0x142a8d4c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a8d4d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a8d4d0

// @f4 0x142a8d4d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a8d4e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a8d4e0

// @f4 0x142a8d4e0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a8d4f0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a8d4f0

// @f4 0x142a8d500
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a8d510 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a8d510

// @f4 0x142a8d520
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8d530 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8d530

// @f4 0x142a8d530
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8d540 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8d540

// @f4 0x142a8d550
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8d560 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8d560

// @f4 0x142a8d570
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a8d580 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a8d580

// @f4 0x142a8d590
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a8d5a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a8d5a0

// @f4 0x142a8d5b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8d5c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8d5c0

// @f4 0x142a8d5d0
// `dynamic initializer for 'g_VertibirdMenuFactory''   vertibirdmenu.cpp:21
namespace f4m_142a8d5e0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_VertibirdMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "VertibirdMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a8d5e0

// @f4 0x142a8d610
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8d620 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a690b4;
extern float DAT_145a690b8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a690b4 = fBS2HkScaleSC_f;
    DAT_145a690b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8d620

// @f4 0x142a8d640
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8d650 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a690a4;
extern float DAT_145a690a8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a690a4 = fHk2BSScaleSC;
    DAT_145a690a8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8d650

// @f4 0x142bd1ab0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd1ac0 {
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
void DestroyNiPtrArray_142bd1ac0() {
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
}   // namespace f4m_142bd1ac0

// @f4 0x142bd1b10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd1b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd1b20

// @f4 0x142bd1b20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd1b30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd1b30

// @f4 0x142bd1b30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd1b40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd1b40

// @f4 0x142bd1b40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd1b50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd1b50
