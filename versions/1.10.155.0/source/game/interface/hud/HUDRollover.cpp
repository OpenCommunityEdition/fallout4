#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x140ab19c0
// HUDRollover::ShowRollover   hudrollover.cpp:101
namespace f4m_140ab19d0 {
struct Object;
struct HUDRollover;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    unsigned char m10;
    uint8_t pad11[0x7];
    unsigned char m18;
    unsigned char m19;
    unsigned char m1a;
    unsigned char m1b;
    unsigned char m1c;
};

struct HUDRollover
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0xef];
    unsigned char mf8;
    uint8_t padf9[0x7];
    unsigned char m100;
    uint8_t pad101[0x17f];
    unsigned char m280;
    uint8_t pad281[0xaf];
    unsigned char m330;
    uint8_t pad331[0xaf];
    unsigned char m3e0;
    uint8_t pad3e1[0x97];
    unsigned char m478;
};

extern unsigned char DAT_142d19374[];
void HUDComponentBase_EnableWidgetDisplay(void*, void*);
void ButtonHintData_SetButtonText(void*, void*);
void ButtonHintData_SetButtonDisabled(void*, bool);
void ButtonHintData_SetButtonVisible(void*, unsigned char);
void UIUtils_SetText(void*, void*, int, bool);
void* BSFixedString_QString(void*);
uint32_t BSFixedString_QLength(void*);
void* BSFixedStringCS_ctor(void*, void*);
void BSFixedStringCS_dtor(void*);
void BSGFxObject_Invoke(void*, const char*, int);
void* BSGFxDisplayObjectScopedUpdate_ctor(void*, void*);
void BSGFxDisplayObjectScopedUpdate_dtor(void*);
void BSGFxDisplayObjectScopedUpdate_SetVisible(void*, unsigned char);

void HUDRollover_ShowRollover(HUDRollover* apThis, Object* arRolloverParams)
{
    HUDComponentBase_EnableWidgetDisplay(apThis, arRolloverParams);
    uint32_t result2 = BSFixedString_QLength(&arRolloverParams->m8);
    {
        __int64 tmp;
        unsigned char tmp2[464];
        if (result2 == 0)
        {
            ButtonHintData_SetButtonVisible(&apThis->m3e0, 0);
        }
        else
        {
            void* result4 = BSFixedString_QString(&arRolloverParams->m8);
            ButtonHintData_SetButtonVisible(&apThis->m3e0, 1);
            void* result6 = BSFixedStringCS_ctor(&tmp, result4);
            ButtonHintData_SetButtonText(&apThis->m3e0, result6);
            BSFixedStringCS_dtor(&tmp);
            ButtonHintData_SetButtonDisabled(&apThis->m3e0, (arRolloverParams->m18 == 0));
        }
        uint32_t result10 = BSFixedString_QLength(arRolloverParams);
        if (result10 == 0)
        {
            BSGFxDisplayObjectScopedUpdate_ctor(tmp2, &apThis->mf8);
            BSGFxDisplayObjectScopedUpdate_SetVisible(tmp2, 0);
        }
        else
        {
            void* result13 = BSFixedString_QString(arRolloverParams);
            BSGFxDisplayObjectScopedUpdate_ctor(tmp2, &apThis->mf8);
            BSGFxDisplayObjectScopedUpdate_SetVisible(tmp2, 1);
            UIUtils_SetText(&apThis->m100, result13, 0, true);
        }
        BSGFxDisplayObjectScopedUpdate_dtor(tmp2);
        uint32_t result18 = BSFixedString_QLength(&arRolloverParams->m10);
        if (result18 != 0)
        {
            void* result19 = BSFixedString_QString(&arRolloverParams->m10);
            ButtonHintData_SetButtonVisible(&apThis->m478, 1);
            void* result21 = BSFixedStringCS_ctor(&tmp, result19);
            ButtonHintData_SetButtonText(&apThis->m478, result21);
            BSFixedStringCS_dtor(&tmp);
            ButtonHintData_SetButtonDisabled(&apThis->m478, (arRolloverParams->m19 == 0));
        }
        else
        {
            if (arRolloverParams->m1a != 0)
            {
                ButtonHintData_SetButtonVisible(&apThis->m478, 1);
                void* result26 = BSFixedStringCS_ctor(&tmp, DAT_142d19374);
                ButtonHintData_SetButtonText(&apThis->m478, result26);
                BSFixedStringCS_dtor(&tmp);
                ButtonHintData_SetButtonDisabled(&apThis->m478, (arRolloverParams->m18 == 0));
            }
            else
            {
                ButtonHintData_SetButtonVisible(&apThis->m478, 0);
            }
        }
        uint8_t value35 = arRolloverParams->m1b;
        BSGFxDisplayObjectScopedUpdate_ctor(tmp2, &apThis->m280);
        BSGFxDisplayObjectScopedUpdate_SetVisible(tmp2, value35);
        BSGFxDisplayObjectScopedUpdate_dtor(tmp2);
        uint8_t value39 = arRolloverParams->m1c;
        BSGFxDisplayObjectScopedUpdate_ctor(tmp2, &apThis->m330);
        BSGFxDisplayObjectScopedUpdate_SetVisible(tmp2, value39);
        BSGFxDisplayObjectScopedUpdate_dtor(tmp2);
    }
    BSGFxObject_Invoke(&apThis->m8, "AdjustRolloverPositions", 0);
}
}   // namespace f4m_140ab19d0

// @f4 0x140ab1c20
// HUDRollover::HideRollover   hudrollover.cpp:178
namespace f4m_140ab1c30 {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(DisplayObjectView* view, void* member);  // builds the view
void BSGFxDisplayObjectScopedUpdate_dtor(DisplayObjectView* view);                // destroys it
void BSGFxDisplayObjectScopedUpdate_SetVisible(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. A panel: its display at +0xf8 and two parts at +0x3e0 and +0x478.
struct HiddenPanel {
    char unk000[0xf8];
    char display[8];   // 0F8
    char unk100[0x2e0];
    char first[8];     // 3E0
    char unk3E8[0x90];
    char second[8];    // 478
};

void ButtonHintData_SetButtonVisible(void* part, bool shown);  // shows or hides a part
void HUDComponentBase_DisableWidgetDisplay(HiddenPanel* panel);      // finishes hiding the panel

// src: reasoned name. Hides the panel's display (through a temporary view) and both parts, then finishes hiding it.
void HUDRollover_HideRollover(HiddenPanel* panel)
{
    {
        DisplayObjectView view;
        BSGFxDisplayObjectScopedUpdate_ctor(&view, panel->display);
        BSGFxDisplayObjectScopedUpdate_SetVisible(&view, false);
        BSGFxDisplayObjectScopedUpdate_dtor(&view);
    }
    ButtonHintData_SetButtonVisible(panel->first, false);
    ButtonHintData_SetButtonVisible(panel->second, false);
    HUDComponentBase_DisableWidgetDisplay(panel);
}
}   // namespace f4m_140ab1c30

// @f4 0x140ab1c90
// HUDRollover::ShowActivateButton   hudrollover.cpp:43
namespace f4m_140ab1ca0 {
struct Object;
struct Local8;

struct Member3e0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x3e0];
	Member3e0_Object k3e0;
};

struct Local8
{
	char pad00[0x8];
};

void ButtonHintData_SetButtonVisible(void*, unsigned char);
unsigned __int64 BSFixedStringCS_ctor(void*, unsigned __int64);
void ButtonHintData_SetButtonText(void*, unsigned __int64);
void BSFixedStringCS_dtor(void*);

void HUDRollover_ShowActivateButton(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	ButtonHintData_SetButtonVisible(&apThis->k3e0, 1);
	unsigned __int64 r1 = BSFixedStringCS_ctor(&kLocal8, auiArg1);
	ButtonHintData_SetButtonText(&apThis->k3e0, r1);
	BSFixedStringCS_dtor(&kLocal8);
}
}   // namespace f4m_140ab1ca0

// @f4 0x140ab1d10
// HUDRollover::ShowSecondaryButton   hudrollover.cpp:85
namespace f4m_140ab1d20 {
struct Object;
struct Local8;

struct Member478_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x478];
	Member478_Object k478;
};

struct Local8
{
	char pad00[0x8];
};

void ButtonHintData_SetButtonVisible(void*, unsigned char);
unsigned __int64 BSFixedStringCS_ctor(void*, unsigned __int64);
void ButtonHintData_SetButtonText(void*, unsigned __int64);
void BSFixedStringCS_dtor(void*);

void HUDRollover_ShowSecondaryButton(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	ButtonHintData_SetButtonVisible(&apThis->k478, 1);
	unsigned __int64 r1 = BSFixedStringCS_ctor(&kLocal8, auiArg1);
	ButtonHintData_SetButtonText(&apThis->k478, r1);
	BSFixedStringCS_dtor(&kLocal8);
}
}   // namespace f4m_140ab1d20

// @f4 0x140ab1d90
// HUDRollover::SetLegendaryIconVisible   hudrollover.cpp:73
namespace f4m_140ab1da0 {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(DisplayObjectView* view, void* member);  // builds the view
void BSGFxDisplayObjectScopedUpdate_dtor(DisplayObjectView* view);                // destroys it

void BSGFxDisplayObjectScopedUpdate_SetVisible(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. An object with a display member at +0x280.
struct DisplayOwner280 {
    char unk000[0x280];
    char member[8];  // 280
};

// src: reasoned name (one instance of a template). Shows or hides the display member through a temporary view.
void HUDRollover_SetLegendaryIconVisible(DisplayOwner280* owner, bool visible)
{
    DisplayObjectView view;
    BSGFxDisplayObjectScopedUpdate_ctor(&view, owner->member);
    BSGFxDisplayObjectScopedUpdate_SetVisible(&view, visible);
    BSGFxDisplayObjectScopedUpdate_dtor(&view);
}
}   // namespace f4m_140ab1da0

// @f4 0x140ab1de0
// HUDRollover::SetTaggedForSearchIconVisible   hudrollover.cpp:79
namespace f4m_140ab1df0 {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(DisplayObjectView* view, void* member);  // builds the view
void BSGFxDisplayObjectScopedUpdate_dtor(DisplayObjectView* view);                // destroys it

void BSGFxDisplayObjectScopedUpdate_SetVisible(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. An object with a display member at +0x330.
struct DisplayOwner330 {
    char unk000[0x330];
    char member[8];  // 330
};

// src: reasoned name (one instance of a template). Shows or hides the display member through a temporary view.
void HUDRollover_SetTaggedForSearchIconVisible(DisplayOwner330* owner, bool visible)
{
    DisplayObjectView view;
    BSGFxDisplayObjectScopedUpdate_ctor(&view, owner->member);
    BSGFxDisplayObjectScopedUpdate_SetVisible(&view, visible);
    BSGFxDisplayObjectScopedUpdate_dtor(&view);
}
}   // namespace f4m_140ab1df0

// @f4 0x140ab1e70
// HUDRollover::ShowRolloverNoun   hudrollover.cpp:59
namespace f4m_140ab1e80 {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(DisplayObjectView* view, void* member);  // builds the view
void BSGFxDisplayObjectScopedUpdate_dtor(DisplayObjectView* view);                // destroys it
void BSGFxDisplayObjectScopedUpdate_SetVisible(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. A panel: its display at +0xf8 and the text it shows at +0x100.
struct TextPanel {
    char unk000[0xf8];
    char display[8];  // 0F8
    char text[8];     // 100
};

void UIUtils_SetText(void* text, const void* source, void* extra, bool update);  // sets the text

// src: reasoned name. Shows the panel's display and, while the view is held, sets its text from the source.
void HUDRollover_ShowRolloverNoun(TextPanel* panel, const void* source)
{
    DisplayObjectView view;
    BSGFxDisplayObjectScopedUpdate_ctor(&view, panel->display);
    BSGFxDisplayObjectScopedUpdate_SetVisible(&view, true);
    UIUtils_SetText(panel->text, source, 0, true);
    BSGFxDisplayObjectScopedUpdate_dtor(&view);
}
}   // namespace f4m_140ab1e80

// @f4 0x140ab1ee0
// HUDRollover::HideRolloverNoun   hudrollover.cpp:67
namespace f4m_140ab1ef0 {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(DisplayObjectView* view, void* member);  // builds the view
void BSGFxDisplayObjectScopedUpdate_dtor(DisplayObjectView* view);                // destroys it

void BSGFxDisplayObjectScopedUpdate_SetVisible(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. An object with a display member at +0xf8.
struct DisplayOwnerF8 {
    char unk000[0xf8];
    char member[8];  // F8
};

// src: reasoned name. Hides the display member through a temporary view.
void HUDRollover_HideRolloverNoun(DisplayOwnerF8* owner)
{
    DisplayObjectView view;
    BSGFxDisplayObjectScopedUpdate_ctor(&view, owner->member);
    BSGFxDisplayObjectScopedUpdate_SetVisible(&view, false);
    BSGFxDisplayObjectScopedUpdate_dtor(&view);
}
}   // namespace f4m_140ab1ef0

// @f4 0x140ab1f20
// HUDRollover::RefreshRolloverIconsFromMappings   hudrollover.cpp:190
namespace f4m_140ab1f30 {
struct Object_140ab1f30
{
    const char* data;                 
    uint32_t lock;                    
};

struct EntryList_140ab1f30
{
    void* unk00;                      
};

extern "C" {
extern Object_140ab1f30 DAT_145a65830;
extern uint32_t DAT_145a65838;
extern Object_140ab1f30 DAT_145a65850;
extern uint32_t DAT_145a65858;
extern uint8_t QActivate_2_destroy_ActivateStr;
extern uint8_t QReadyWeapon_2_destroy_ReadyWeaponStr;
extern char DAT_142cb0560;
extern char DAT_142d18520;
}

void BSFixedString_ctor(Object_140ab1f30* str, const char* text);
void atexit_f(void* pool);
void BSFixedStringCS_ctor_2(EntryList_140ab1f30* list);
void BSFixedStringCS_dtor(EntryList_140ab1f30* list);
void UIUtils_GetAllButtonsForUserEvent(Object_140ab1f30* name, EntryList_140ab1f30* first, EntryList_140ab1f30* second);
void ButtonHintData_SetButtonIcons(void* target, EntryList_140ab1f30* first, EntryList_140ab1f30* second, EntryList_140ab1f30* third);

void HUDRollover_RefreshRolloverIconsFromMappings(uint64_t* owner)
{
    EntryList_140ab1f30 list1;
    EntryList_140ab1f30 list2;

    BSFixedStringCS_ctor_2(&list2);
    BSFixedStringCS_ctor_2(&list1);

    uint32_t flags = DAT_145a65838;
    if (!(flags & 1))
    {
        DAT_145a65838 = flags | 1;
        BSFixedString_ctor(&DAT_145a65830, &DAT_142cb0560);
        atexit_f(&QActivate_2_destroy_ActivateStr);
    }

    UIUtils_GetAllButtonsForUserEvent(&DAT_145a65830, &list2, &list1);
    ButtonHintData_SetButtonIcons(&owner[0x3e0 / 8], &list2, &list1, &list1);

    flags = DAT_145a65858;
    if (!(flags & 1))
    {
        DAT_145a65858 = flags | 1;
        BSFixedString_ctor(&DAT_145a65850, &DAT_142d18520);
        atexit_f(&QReadyWeapon_2_destroy_ReadyWeaponStr);
    }

    UIUtils_GetAllButtonsForUserEvent(&DAT_145a65850, &list2, &list1);
    ButtonHintData_SetButtonIcons(&owner[0x478 / 8], &list2, &list1, &list1);

    BSFixedStringCS_dtor(&list1);
    BSFixedStringCS_dtor(&list2);
}
}   // namespace f4m_140ab1f30

// @f4 0x140ab2040
// <lambda_d48d8aa451f28d0ab6aa0b1bfff37313>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ab2050 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d48d8aa4_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ab2050

// @f4 0x140ab20c0
// <lambda_ff59eef2ab545e6d5168de73cb033d00>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ab20d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ff59eef2_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ab20d0

// @f4 0x140ab2150
// <lambda_6c2884a3bd4e2838493d4b5d58401a24>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ab2160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6c2884a3_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ab2160

// @f4 0x140ab21a0
// <lambda_6c2884a3bd4e2838493d4b5d58401a24>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ab21b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6c2884a3(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ab21b0

// @f4 0x140ab2220
// <lambda_bcb0461839d60eac68f3a325a4c8f717>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ab2230 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_bcb04618_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ab2230

// @f4 0x140ab2240
// <lambda_bcb0461839d60eac68f3a325a4c8f717>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ab2250 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_bcb04618(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140ab2250

// @f4 0x140ab2370
// Find<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent   bstarrayalg.h:197
namespace f4m_140ab2380 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab2380

// @f4 0x140ab23c0
// Find<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *>   bstarrayalg.h:220
namespace f4m_140ab23d0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab23d0

// @f4 0x140ab2410
// Find<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,BSTEventSink<BSTValueRequestEvent<Multi   bstarrayalg.h:197
namespace f4m_140ab2420 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab2420

// @f4 0x140ab2460
// Find<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *>   bstarrayalg.h:220
namespace f4m_140ab2470 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab2470

// @f4 0x140ab24b0
// Find<BSTEventSink<HUDRolloverStateEvent> *,ArrayEqualFunctor<BSTEventSink<HUDRolloverStateEvent> *,BSTEventSink<HUDRolloverStateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDRolloverStateEvent> *>   bstarrayalg.h:197
namespace f4m_140ab24c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab24c0

// @f4 0x140ab2500
// Find<BSTEventSink<HUDRolloverStateEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDRolloverStateEvent> *>   bstarrayalg.h:220
namespace f4m_140ab2510 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab2510

// @f4 0x140ab2550
// Find<BSTEventSink<MultiActivateUseRolloverEvent> *,ArrayEqualFunctor<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTEventSink<MultiActivateUseRolloverEvent> *>,BSTArrayHeapAllocator,BSTEventSink<Mul   bstarrayalg.h:197
namespace f4m_140ab2560 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_7(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab2560

// @f4 0x140ab25a0
// Find<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTArrayHeapAllocator,BSTEventSink<MultiActivateUseRolloverEvent> *>   bstarrayalg.h:220
namespace f4m_140ab25b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_8(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ab25b0

// @f4 0x140ab25f0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140ab2600 {
extern unsigned char DAT_145a66180[];
extern void* DAT_145a660f8;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145a660f8 == 0)
    {
        DAT_145a660f8 = BSTGlobalEvent_EventSource_ctor(DAT_145a66180, apArg1);
    }
}
}   // namespace f4m_140ab2600

// @f4 0x140ab2620
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140ab2630 {
extern unsigned char DAT_145a66260[];
extern void* DAT_145a66108;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* apArg1)
{
    if (DAT_145a66108 == 0)
    {
        DAT_145a66108 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a66260, apArg1);
    }
}
}   // namespace f4m_140ab2630

// @f4 0x140ab2650
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140ab2660 {
extern unsigned char DAT_145a66110[];
extern void* DAT_145a660f0;
void* BSTGlobalEvent_EventSource_ctor_3(void*, void*);

void BSTSingletonSDM_InitSDM_3(void* apArg1)
{
    if (DAT_145a660f0 == 0)
    {
        DAT_145a660f0 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a66110, apArg1);
    }
}
}   // namespace f4m_140ab2660

// @f4 0x140ab2680
// BSTSingletonSDM<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140ab2690 {
extern unsigned char DAT_145a661f0[];
extern void* DAT_145a66100;
void* BSTGlobalEvent_EventSource_ctor_4(void*, void*);

void BSTSingletonSDM_InitSDM_4(void* apArg1)
{
    if (DAT_145a66100 == 0)
    {
        DAT_145a66100 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a661f0, apArg1);
    }
}
}   // namespace f4m_140ab2690

// @f4 0x140ab26b0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverSta   bstsingleton.h:111
namespace f4m_140ab26c0 {
extern unsigned char DAT_145a66180[];
extern void* DAT_145a660f8;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145a660f8 == 0)
    {
        DAT_145a660f8 = BSTGlobalEvent_EventSource_ctor(DAT_145a66180, apArg1);
    }
}
}   // namespace f4m_140ab26c0

// @f4 0x140ab26e0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiA   bstsingleton.h:111
namespace f4m_140ab26f0 {
extern unsigned char DAT_145a66260[];
extern void* DAT_145a66108;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDMBase_InitSDM_2(void* apArg1)
{
    if (DAT_145a66108 == 0)
    {
        DAT_145a66108 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a66260, apArg1);
    }
}
}   // namespace f4m_140ab26f0

// @f4 0x140ab2710
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent> > > >::InitSDM<BSTGlobalEvent::Kill   bstsingleton.h:111
namespace f4m_140ab2720 {
extern unsigned char DAT_145a66110[];
extern void* DAT_145a660f0;
void* BSTGlobalEvent_EventSource_ctor_3(void*, void*);

void BSTSingletonSDMBase_InitSDM_3(void* apArg1)
{
    if (DAT_145a660f0 == 0)
    {
        DAT_145a660f0 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a66110, apArg1);
    }
}
}   // namespace f4m_140ab2720

// @f4 0x140ab2740
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent> > > >::InitSDM<BSTG   bstsingleton.h:111
namespace f4m_140ab2750 {
extern unsigned char DAT_145a661f0[];
extern void* DAT_145a66100;
void* BSTGlobalEvent_EventSource_ctor_4(void*, void*);

void BSTSingletonSDMBase_InitSDM_4(void* apArg1)
{
    if (DAT_145a66100 == 0)
    {
        DAT_145a66100 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a661f0, apArg1);
    }
}
}   // namespace f4m_140ab2750

// @f4 0x140ab2770
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDRolloverState   bstarrayalg.h:305
namespace f4m_140ab2780 {
struct ListedObject;

// BSTArray<ListedObject*>.
struct ObjectPointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    static const uint32_t NOT_FOUND = 0xffffffff;

    ListedObject** items() const { return (ListedObject**)data; }

    bool IsInArray_f(ListedObject* const& object) const;
};

// Returns whether object is in the array.
bool ObjectPointerArray::IsInArray_f(ListedObject* const& object) const
{
    uint32_t index = NOT_FOUND;
    for (uint32_t i = 0; i < size && index == NOT_FOUND; ++i)
    {
        if (items()[i] == object)
            index = i;
    }
    return index != NOT_FOUND;
}
}   // namespace f4m_140ab2780

// @f4 0x140ab27d0
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *>   bstarrayalg.h:310
namespace f4m_140ab27e0 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray& array, BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ab27e0

// @f4 0x140ab2830
// IsInArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,BSTEventSink<BSTValueRequestEvent<   bstarrayalg.h:305
namespace f4m_140ab2840 {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent* a, const BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray& array, BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent*& key, BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ab2840

// @f4 0x140ab2890
// IsInArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *>   bstarrayalg.h:310
namespace f4m_140ab28a0 {
struct PointerArray
{
    void** entries;
    size_t capacity;
    uint32_t count;
};

bool IsInArray_2(const PointerArray* array, void* const& sought)
{
    const uint32_t count = array->count;
    int32_t match = -1;
    uint32_t index = 0;
    if (count)
    {
        do
        {
            if (match != -1)
                break;
            if (array->entries[index] == sought)
                match = index;
            ++index;
        } while (index < count);
    }
    return match != -1;
}
}   // namespace f4m_140ab28a0

// @f4 0x140ab28f0
// IsInArray<BSTEventSink<HUDRolloverStateEvent> *,ArrayEqualFunctor<BSTEventSink<HUDRolloverStateEvent> *,BSTEventSink<HUDRolloverStateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDRolloverStateEvent>   bstarrayalg.h:305
namespace f4m_140ab2900 {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDRolloverStateEvent>*, BSTEventSink<HUDRolloverStateEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDRolloverStateEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDRolloverStateEvent* a, const BSTEventSinkHUDRolloverStateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDRolloverStateEventPtrArray& array, BSTEventSinkHUDRolloverStateEvent*& key, BSTEventSinkHUDRolloverStateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHUDRolloverStateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ab2900

// @f4 0x140ab2950
// IsInArray<BSTEventSink<HUDRolloverStateEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDRolloverStateEvent> *>   bstarrayalg.h:310
namespace f4m_140ab2960 {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHUDRolloverStateEventPtrArray& array, BSTEventSinkHUDRolloverStateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHUDRolloverStateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ab2960

// @f4 0x140ab29b0
// IsInArray<BSTEventSink<MultiActivateUseRolloverEvent> *,ArrayEqualFunctor<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTEventSink<MultiActivateUseRolloverEvent> *>,BSTArrayHeapAllocator,BSTEventSin   bstarrayalg.h:305
namespace f4m_140ab29c0 {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTEventSink<MultiActivateUseRolloverEvent>*>: tells whether two items are the same.
struct BSTEventSinkMultiActivateUseRolloverEventEqualFunctor {
    bool operator()(const BSTEventSinkMultiActivateUseRolloverEvent* a, const BSTEventSinkMultiActivateUseRolloverEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMultiActivateUseRolloverEventPtrArray& array, BSTEventSinkMultiActivateUseRolloverEvent*& key, BSTEventSinkMultiActivateUseRolloverEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMultiActivateUseRolloverEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ab29c0

// @f4 0x140ab2a10
// IsInArray<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTArrayHeapAllocator,BSTEventSink<MultiActivateUseRolloverEvent> *>   bstarrayalg.h:310
namespace f4m_140ab2a20 {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMultiActivateUseRolloverEventPtrArray& array, BSTEventSinkMultiActivateUseRolloverEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMultiActivateUseRolloverEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ab2a20

// @f4 0x140ab2a70
// BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDRolloverStateEvent> >   bstglobalevent.h:86
namespace f4m_140ab2a80 {
struct Manager140ab2a80 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ab2a80 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ab2a80* DAT_145a660f8;
extern Source140ab2a80* DAT_1458cec18;
extern char DAT_145a66180[];
Manager140ab2a80* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140ab2a80* manager = DAT_145a660f8;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a66180, DAT_1458cec18->data);
        DAT_145a660f8 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140ab2a80

// @f4 0x140ab2ac0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >   bstglobalevent.h:86
namespace f4m_140ab2ad0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a66108;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a66260;
Owner* BSTGlobalEvent_EventSource_ctor_2(Pool* pool, Part* part);
void BSTEventSource_Notify_2(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_2(Item* item)
{
    if (!DAT_145a66108)
        DAT_145a66108 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a66260, &DAT_1458cec18->part);
    BSTEventSource_Notify_2(&DAT_145a66108->part, item);
}
}   // namespace f4m_140ab2ad0

// @f4 0x140ab2bf0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ab2c00 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ab2c00

// @f4 0x140ab2c10
// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,BSTArrayHeapAllocato   bstarray.inl:43
namespace f4m_140ab2c20 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ab2c20

// @f4 0x140ab2c30
// BSTArray<BSTEventSink<HUDRolloverStateEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDRolloverStateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ab2c40 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ab2c40

// @f4 0x140ab2c50
// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ab2c60 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ab2c60

// @f4 0x140ab2cd0
// BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >::BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >   bstevent.h:126
namespace f4m_140ab2ce0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AB2CE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AB2CE0();
};

// Starts unlocked with empty lists.
LockedLists140AB2CE0::LockedLists140AB2CE0() : flag(false)
{
}
}   // namespace f4m_140ab2ce0

// @f4 0x140ab2d40
// BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >   bstevent.h:126
namespace f4m_140ab2d50 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AB2D50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AB2D50();
};

// Starts unlocked with empty lists.
LockedLists140AB2D50::LockedLists140AB2D50() : flag(false)
{
}
}   // namespace f4m_140ab2d50

// @f4 0x140ab2db0
// BSTEventSource<HUDRolloverStateEvent>::BSTEventSource<HUDRolloverStateEvent>   bstevent.h:126
namespace f4m_140ab2dc0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AB2DC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AB2DC0();
};

// Starts unlocked with empty lists.
LockedLists140AB2DC0::LockedLists140AB2DC0() : flag(false)
{
}
}   // namespace f4m_140ab2dc0

// @f4 0x140ab2e20
// BSTEventSource<MultiActivateUseRolloverEvent>::BSTEventSource<MultiActivateUseRolloverEvent>   bstevent.h:126
namespace f4m_140ab2e30 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AB2E30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AB2E30();
};

// Starts unlocked with empty lists.
LockedLists140AB2E30::LockedLists140AB2E30() : flag(false)
{
}
}   // namespace f4m_140ab2e30

// @f4 0x140ab2e90
// BSTOptional<ShowRolloverParameters>::BSTOptional<ShowRolloverParameters>   bstoptional.h:142
namespace f4m_140ab2ea0 {
// src: reasoned name. An optional value with its flag at +0x28.
struct OptionalCopiedF28 {
    char value[0x28];  // 00
    bool present;       // 28
};

void ShowRolloverParameters_ctor(OptionalCopiedF28* optional, const OptionalCopiedF28* other);  // copy-constructs the value

// src: reasoned name (one instance of an optional copy constructor template). Starts empty and copies the other
// value when it holds one.
OptionalCopiedF28* BSTOptional_ctor(OptionalCopiedF28* optional, const OptionalCopiedF28* other)
{
    optional->present = false;
    if (other->present) {
        ShowRolloverParameters_ctor(optional, other);
        optional->present = true;
    }
    return optional;
}
}   // namespace f4m_140ab2ea0

// @f4 0x140ab30a0
// BSTValueEventSink<HUDRolloverStateEvent>::BSTValueEventSink<HUDRolloverStateEvent>   bstvalueevent.h:192
namespace f4m_140ab30b0 {
// vtable of BSTValueEventSink<HUDRolloverStateEvent> (src: RTTI)
extern const void* const DAT_142d19280[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140ab30b0 {
    const void* const* vtable;
    SinkVtableSlot140ab30b0() : vtable(DAT_142d19280) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140ab30b0 {
    bool value;
    SinkFlag140ab30b0() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140ab30b0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140ab30b0() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDRolloverStateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDRolloverStateEvent {
public: // members
    BSTValueEventSink_HUDRolloverStateEvent();

    SinkVtableSlot140ab30b0 vtable;
    uint8_t value[40];
    SinkFlag140ab30b0 hasValue;
    uint8_t pad31[7];
    SinkFlag140ab30b0 pending;
    uint8_t pad39[7];
    SinkLock140ab30b0 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a660f0;
extern char* DAT_145a660f8;
extern uint8_t DAT_145a66110[];
extern uint8_t DAT_145a66180[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_3(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink(void* source, BSTValueEventSink_HUDRolloverStateEvent* sink);
void BSTEventSource_Notify(void* source, BSTValueEventSink_HUDRolloverStateEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDRolloverStateEvent> (registers with the value event source)
BSTValueEventSink_HUDRolloverStateEvent::BSTValueEventSink_HUDRolloverStateEvent()
{
    char* source = DAT_145a660f0;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_3(DAT_145a66110, DAT_1458cec18 + 0x10);
        DAT_145a660f0 = source;
    }
    BSTEventSource_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDRolloverStateEvent* self = this;
    char* requests = DAT_145a660f8;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor(DAT_145a66180, DAT_1458cec18 + 0x10);
        DAT_145a660f8 = requests;
    }
    BSTEventSource_Notify(requests + 0x10, &self);
}
}   // namespace f4m_140ab30b0

// @f4 0x140ab3150
// BSTValueEventSink<MultiActivateUseRolloverEvent>::BSTValueEventSink<MultiActivateUseRolloverEvent>   bstvalueevent.h:192
namespace f4m_140ab3160 {
// vtable of BSTValueEventSink<MultiActivateUseRolloverEvent> (src: RTTI)
extern const void* const DAT_142d192b0[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140ab3160 {
    const void* const* vtable;
    SinkVtableSlot140ab3160() : vtable(DAT_142d192b0) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140ab3160 {
    bool value;
    SinkFlag140ab3160() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140ab3160 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140ab3160() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<MultiActivateUseRolloverEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_MultiActivateUseRolloverEvent {
public: // members
    BSTValueEventSink_MultiActivateUseRolloverEvent();

    SinkVtableSlot140ab3160 vtable;
    uint8_t value[4];
    SinkFlag140ab3160 hasValue;
    uint8_t pad0d[3];
    SinkFlag140ab3160 pending;
    uint8_t pad11[3];
    SinkLock140ab3160 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a66100;
extern char* DAT_145a66108;
extern uint8_t DAT_145a661f0[];
extern uint8_t DAT_145a66260[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_4(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink_2(void* source, BSTValueEventSink_MultiActivateUseRolloverEvent* sink);
void BSTEventSource_Notify_2(void* source, BSTValueEventSink_MultiActivateUseRolloverEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<MultiActivateUseRolloverEvent> (registers with the value event source)
BSTValueEventSink_MultiActivateUseRolloverEvent::BSTValueEventSink_MultiActivateUseRolloverEvent()
{
    char* source = DAT_145a66100;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_4(DAT_145a661f0, DAT_1458cec18 + 0x10);
        DAT_145a66100 = source;
    }
    BSTEventSource_RegisterSink_2(source + 0x10, this);
    BSTValueEventSink_MultiActivateUseRolloverEvent* self = this;
    char* requests = DAT_145a66108;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_2(DAT_145a66260, DAT_1458cec18 + 0x10);
        DAT_145a66108 = requests;
    }
    BSTEventSource_Notify_2(requests + 0x10, &self);
}
}   // namespace f4m_140ab3160

// @f4 0x140ab34e0
// BSTValueEventSink<HUDRolloverStateEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140ab34f0 {
// src: reasoned name. An optional 0x28-byte value (flag at +0x28) followed by a byte at +0x30.
struct OptionalWithByte_28_30 {
    char value[0x28];      // 00
    bool present;           // 28
    char unk29[0x7];  // 29
    uint8_t trailing;       // 30
};

void ShowRolloverParameters_ctor(OptionalWithByte_28_30* optional, const OptionalWithByte_28_30* other);  // copy-constructs the value

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the optional
// value when the other has one, then the trailing byte; returns the copy.
OptionalWithByte_28_30* BSTValueEventSink_BSTEventValueData_ctor(OptionalWithByte_28_30* optional, const OptionalWithByte_28_30* other)
{
    optional->present = false;
    if (other->present) {
        ShowRolloverParameters_ctor(optional, other);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace f4m_140ab34f0

// @f4 0x140ab3540
// ShowRolloverParameters::ShowRolloverParameters
namespace f4m_140ab3550 {
void BSFixedString_ctor_2(void* string, const void* other);  // the string's copy constructor

// src: reasoned name. A record of three BSFixedStrings, five flag bytes and a word.
struct ThreeStringRecord {
    void* first;     // 00 (a BSFixedString)
    void* second;    // 08 (a BSFixedString)
    void* third;     // 10 (a BSFixedString)
    uint8_t flag18;  // 18
    uint8_t flag19;  // 19
    uint8_t flag1a;  // 1a
    uint8_t flag1b;  // 1b
    uint8_t flag1c;  // 1c
    char pad1d[3];   // 1d
    uint32_t word20; // 20
};

// src: reasoned name (the record's copy constructor, written out). Copy-constructs the three strings and copies the rest member by
// member; returns this.
ThreeStringRecord* ShowRolloverParameters_ctor(ThreeStringRecord* record, const ThreeStringRecord* other)
{
    BSFixedString_ctor_2(&record->first, &other->first);
    BSFixedString_ctor_2(&record->second, &other->second);
    BSFixedString_ctor_2(&record->third, &other->third);
    record->flag18 = other->flag18;
    record->flag19 = other->flag19;
    record->flag1a = other->flag1a;
    record->flag1b = other->flag1b;
    record->flag1c = other->flag1c;
    record->word20 = other->word20;
    return record;
}
}   // namespace f4m_140ab3550

// @f4 0x140ab35b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140ab35c0 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ab35c0

// @f4 0x140ab35f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,BSTArrayHeapAllocat   bstarray.inl:155
namespace f4m_140ab3600 {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ab3600

// @f4 0x140ab3630
// BSTArray<BSTEventSink<HUDRolloverStateEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDRolloverStateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140ab3640 {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDRolloverStateEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ab3640

// @f4 0x140ab3670
// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140ab3680 {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMultiActivateUseRolloverEventPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ab3680

// @f4 0x140ab3710
// BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >::~BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >
namespace f4m_140ab3720 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140ab3720

// @f4 0x140ab37b0
// BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::~BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >
namespace f4m_140ab37c0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140ab37c0

// @f4 0x140ab3850
// BSTEventSource<HUDRolloverStateEvent>::~BSTEventSource<HUDRolloverStateEvent>
namespace f4m_140ab3860 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_3(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140ab3860

// @f4 0x140ab38f0
// BSTEventSource<MultiActivateUseRolloverEvent>::~BSTEventSource<MultiActivateUseRolloverEvent>
namespace f4m_140ab3900 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_4(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140ab3900

// @f4 0x140ab3990
// BSTOptional<ShowRolloverParameters>::~BSTOptional<ShowRolloverParameters>   bstoptional.h:178
namespace f4m_140ab39a0 {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional value of three BSFixedStrings with its flag at +0x28.
struct OptionalThreeStringsF28 {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

// src: reasoned name (one instance of an optional reset template). Releases the strings last to first and clears
// the flag.
void BSTOptional_dtor(OptionalThreeStringsF28* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->third);
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140ab39a0

// @f4 0x140ab3b10
// BSTValueEventSink<MultiActivateUseRolloverEvent>::~BSTValueEventSink<MultiActivateUseRolloverEvent>   bstvalueevent.h:201
namespace f4m_140ab3b20 {
// BSTValueEventSink<MultiActivateUseRolloverEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_MultiActivateUseRolloverEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<MultiActivateUseRolloverEvent> and of its base BSTEventSink<MultiActivateUseRolloverEvent> (src: RTTI)
extern const void* const DAT_142d192b0[];
extern const void* const DAT_142d19298[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a66100;
// BSTEventSource<MultiActivateUseRolloverEvent>::UnregisterSink
void BSTEventSource_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<MultiActivateUseRolloverEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_MultiActivateUseRolloverEvent(BSTValueEventSink_MultiActivateUseRolloverEvent* sink)
{
    sink->vtable = DAT_142d192b0;
    if (DAT_145a66100) {
        BSTEventSource_UnregisterSink(DAT_145a66100 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d19298;
}
}   // namespace f4m_140ab3b20

// @f4 0x140ab3b60
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >::~EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >
namespace f4m_140ab3b70 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a660f8;

struct EventSource140ab3b70 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140ab3b70::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a660f8 = NULL;
}
}   // namespace f4m_140ab3b70

// @f4 0x140ab3b90
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::~EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >
namespace f4m_140ab3ba0 {
namespace BSTGlobalEvent
{
// Event sent when singleton data managers shut down.  src: RTTI
struct KillSDMEvent;
}

// Receiver of events of type Event.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class KillSDMListener;

extern KillSDMListener* DAT_145a66108;

// Registers the listener as the single instance; clears the instance on destruction.
struct ListenerSingleton
{
    ~ListenerSingleton() { DAT_145a66108 = 0; }
};

struct ListenerData;

void BSTEventSource_dtor_2(ListenerData* data) throw();

// Listener state torn down by its own routine.
struct ListenerData
{
    ~ListenerData() { BSTEventSource_dtor_2(this); }

    uint8_t bytes[0x10];
};

// Singleton listener for the shutdown event.
class KillSDMListener : public ListenerSingleton, public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    void BSTGlobalEvent_EventSource_dtor_2();

    void* unk08;        // 0x08
    ListenerData data;  // 0x10
};

// Destructor: tears down the listener state and the sink, then clears the instance pointer.
void KillSDMListener::BSTGlobalEvent_EventSource_dtor_2()
{
    this->KillSDMListener::~KillSDMListener();
}
}   // namespace f4m_140ab3ba0

// @f4 0x140ab3bc0
// BSTGlobalEvent::EventSource<HUDRolloverStateEvent>::~EventSource<HUDRolloverStateEvent>
namespace f4m_140ab3bd0 {
struct RegisteredObject140ab3bd0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_3(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a660f0;

void BSTGlobalEvent_EventSource_dtor_3(RegisteredObject140ab3bd0* self)
{
    BSTEventSource_dtor_3(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a660f0 = nullptr;
}
}   // namespace f4m_140ab3bd0

// @f4 0x140ab3bf0
// BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>::~EventSource<MultiActivateUseRolloverEvent>
namespace f4m_140ab3c00 {
struct RegisteredObject140ab3c00 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_4(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66100;

void BSTGlobalEvent_EventSource_dtor_4(RegisteredObject140ab3c00* self)
{
    BSTEventSource_dtor_4(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66100 = nullptr;
}
}   // namespace f4m_140ab3c00

// @f4 0x140ab3c20
// BSTValueEventSink<HUDRolloverStateEvent>::BSTEventValueData::~BSTEventValueData
namespace f4m_140ab3c30 {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional value of three BSFixedStrings with its flag at +0x28.
struct OptionalThreeStringsF28 {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

// src: reasoned name (one instance of an optional reset template). Releases the strings last to first and clears
// the flag.
void BSTValueEventSink_BSTEventValueData_dtor(OptionalThreeStringsF28* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->third);
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140ab3c30

// @f4 0x140ab3c70
// HUDRollover::~HUDRollover
namespace f4m_140ab3c80 {
namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *) throw();
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *mValue;
  bool IsManagedValue() const throw() { return ((Type >> 6) & 1) != 0; }
  ~Value() throw() {
    if (IsManagedValue()) {
      pObjectInterface->ObjectRelease(this, mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform

class BSGFxDisplayObject {
public:
  virtual ~BSGFxDisplayObject() throw();
  char state[0x48];
};

class BSGFxShaderFXTarget {
public:
  virtual ~BSGFxShaderFXTarget() throw();
  char state[0xa8];
};

class ButtonHintBar : public BSGFxShaderFXTarget {
public:
  Scaleform::GFx::Value ButtonHintBarArgs;
  char state[0x10];
};

class ButtonHintData {
public:
  ~ButtonHintData() throw();
  char state[0x98];
};

template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() throw() {}
};
template <class T> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<T> *apSink) throw();
  char state[0x58];
};
template <class T> class BSTGlobalEventSource {
public:
  char header[0x10];
  BSTEventSource<T> source;
};
template <class T> BSTGlobalEventSource<T> *GetGlobalEventSource() throw();

template <class T> class BSTOptional {
public:
  T value;
  bool bHasValue;
  __forceinline ~BSTOptional() throw() {
    if (bHasValue)
      bHasValue = false;
  }
};

template <class T> class BSTValueEventSink : public BSTEventSink<T> {
public:
  BSTOptional<typename T::value_type> optionalValue;
  bool eventReceived;
  unsigned dataLock[2];
  __forceinline ~BSTValueEventSink() throw() {
    if (BSTGlobalEventSource<T> *psource = GetGlobalEventSource<T>())
      psource->source.UnregisterSink(this);
  }
};

struct ApplyColorUpdateEvent;
class HUDRolloverStateEvent {
public:
  typedef char value_type[0x34];
};
struct HUDRolloverIsCrime {
  typedef bool value_type;
};
class ControlsRemappedEvent {
public:
  typedef bool value_type;
};
class MultiActivateUseRolloverEvent {
public:
  typedef unsigned value_type;
};

template <> BSTValueEventSink<HUDRolloverStateEvent>::~BSTValueEventSink() throw();

extern BSTGlobalEventSource<MultiActivateUseRolloverEvent> *DAT_145a66100;
extern BSTGlobalEventSource<ControlsRemappedEvent> *DAT_145a65870;
extern BSTGlobalEventSource<HUDRolloverIsCrime> *DAT_145a60d40;
template <> inline BSTGlobalEventSource<MultiActivateUseRolloverEvent> *GetGlobalEventSource() throw() { return DAT_145a66100; }
template <> inline BSTGlobalEventSource<ControlsRemappedEvent> *GetGlobalEventSource() throw() { return DAT_145a65870; }
template <> inline BSTGlobalEventSource<HUDRolloverIsCrime> *GetGlobalEventSource() throw() { return DAT_145a60d40; }

class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
  virtual ~HUDComponentBase() throw();
  char state[0xa0];
};

class HUDRollover : public HUDComponentBase {
public:
  BSGFxShaderFXTarget RolloverName_tf;                                        // 0f8
  ButtonHintBar ButtonHintbar_mc;                                             // 1a8
  BSGFxShaderFXTarget LegendaryIcon_mc;                                       // 280
  BSGFxShaderFXTarget TaggedForSearchIcon_mc;                                 // 330
  ButtonHintData ActivateButton;                                              // 3e0
  ButtonHintData SecondaryButton;                                             // 478
  BSTValueEventSink<HUDRolloverStateEvent> CurrentRolloverState;              // 510
  BSTValueEventSink<HUDRolloverIsCrime> RolloverIsCrime;                      // 558
  BSTValueEventSink<ControlsRemappedEvent> ControllerRemappedEvent;           // 570
  BSTValueEventSink<MultiActivateUseRolloverEvent> MultiActivateUseRollover;  // 588
};

template <class T> struct Owner {
  ~Owner() throw() {}
  T member;
};
// src: PC_PDB_2019 0x140ab3c80
template struct Owner<HUDRollover>;
}   // namespace f4m_140ab3c80

// @f4 0x140ab3e00
// ShowRolloverParameters::~ShowRolloverParameters
namespace f4m_140ab3e10 {
// src: reasoned name. A record of three parts.
struct ThreePartRecord_0_8_10 {
    void* part0;  // 0
    void* part8;  // 8
    void* part10;  // 10
};

void BSFixedString_dtor(void* part);  // destroys one part

// src: reasoned name (one instance of a destructor, written out as a free function). Destroys the three parts, last first.
void ShowRolloverParameters_dtor(ThreePartRecord_0_8_10* record)
{
    BSFixedString_dtor(&record->part10);
    BSFixedString_dtor(&record->part8);
    BSFixedString_dtor(&record->part0);
}
}   // namespace f4m_140ab3e10

// @f4 0x140ab3e30
// BSTOptional<ShowRolloverParameters>::operator=   bstoptional.h:200
namespace f4m_140ab3e40 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t ShowRolloverParameters_ctor();
uint64_t ShowRolloverParameters_op_assign();

uint64_t BSTOptional_op_assign(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    if (!(arg2 == arg1)) {
        const uint8_t value141 = *reinterpret_cast<const uint8_t*>(arg2 + 0x28);
        if (!(value141 == 0)) {
            const uint8_t value201 = *reinterpret_cast<const uint8_t*>(arg1 + 0x28);
            if (!(value201 == 0)) {
                ShowRolloverParameters_op_assign();
            } else {
                ShowRolloverParameters_ctor();
                *reinterpret_cast<uint8_t*>(arg1 + 0x28) = 1;
            }
        } else {
            const uint8_t value581 = *reinterpret_cast<const uint8_t*>(arg1 + 0x28);
            if (!(value581 == 0)) {
                BSFixedString_dtor((arg1 + 16));
                BSFixedString_dtor(arg1 + 0x8);
                BSFixedString_dtor(arg1);
                *reinterpret_cast<uint8_t*>(arg1 + 0x28) = 0;
            }
        }
    }
    result = arg1;
    return result;
}
}   // namespace f4m_140ab3e40

// @f4 0x140ab3ed0
// ShowRolloverParameters::operator=
namespace f4m_140ab3ee0 {
void BSFixedString_op_assign(void* string, const void* other);  // the string's assignment

// src: reasoned name. A record of three BSFixedStrings, five flag bytes and a word.
struct ThreeStringRecord {
    void* first;     // 00 (a BSFixedString)
    void* second;    // 08 (a BSFixedString)
    void* third;     // 10 (a BSFixedString)
    uint8_t flag18;  // 18
    uint8_t flag19;  // 19
    uint8_t flag1a;  // 1a
    uint8_t flag1b;  // 1b
    uint8_t flag1c;  // 1c
    char pad1d[3];   // 1d
    uint32_t word20; // 20
};

// src: reasoned name (the record's copy assignment, written out). Assigns the three strings and copies the rest member by
// member; returns this.
ThreeStringRecord* ShowRolloverParameters_op_assign(ThreeStringRecord* record, const ThreeStringRecord* other)
{
    BSFixedString_op_assign(&record->first, &other->first);
    BSFixedString_op_assign(&record->second, &other->second);
    BSFixedString_op_assign(&record->third, &other->third);
    record->flag18 = other->flag18;
    record->flag19 = other->flag19;
    record->flag1a = other->flag1a;
    record->flag1b = other->flag1b;
    record->flag1c = other->flag1c;
    record->word20 = other->word20;
    return record;
}
}   // namespace f4m_140ab3ee0

// @f4 0x140ab4030
// BSTEventSink<HUDRolloverStateEvent>::`scalar deleting destructor'
namespace f4m_140ab4040 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDRolloverStateEvent;

// src: RTTI (BSTEventSink<HUDRolloverStateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDRolloverStateEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ab4040

// @f4 0x140ab4080
// BSTEventSink<MultiActivateUseRolloverEvent>::`scalar deleting destructor'
namespace f4m_140ab4090 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MultiActivateUseRolloverEvent;

// src: RTTI (BSTEventSink<MultiActivateUseRolloverEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<MultiActivateUseRolloverEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ab4090

// @f4 0x140ab40d0
// BSTValueEventSink<HUDRolloverStateEvent>::`scalar deleting destructor'
namespace f4m_140ab40e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSink_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSink_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSink_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140ab40e0

// @f4 0x140ab4130
// BSTValueEventSink<MultiActivateUseRolloverEvent>::`scalar deleting destructor'
namespace f4m_140ab4140 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (MultiActivateUseRolloverEvent): the event; its value is four bytes.
class MultiActivateUseRolloverEvent {
public:
    uint32_t value;
};

extern BSTValueEventSourceSingleton<MultiActivateUseRolloverEvent>* DAT_145a66100;  // the event's value source

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<MultiActivateUseRolloverEvent>::~BSTValueEventSink()
{
    if (DAT_145a66100) {
        BSTEventSource_UnregisterSink(DAT_145a66100->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<MultiActivateUseRolloverEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<MultiActivateUseRolloverEvent>* BSTValueEventSink_scalar_deleting_destructor_2(BSTValueEventSink<MultiActivateUseRolloverEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<MultiActivateUseRolloverEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140ab4140

// @f4 0x140ab41c0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >::`scalar deleting destructor'
namespace f4m_140ab41d0 {
extern void* DAT_145a660f8;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDRolloverStateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDRolloverStateEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a660f8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140ab41d0

// @f4 0x140ab4230
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::`scalar deleting destructor'
namespace f4m_140ab4240 {
class RolloverEventSource;
class RolloverEventListeners;
class MemoryManager;

extern RolloverEventSource* DAT_145a66108;
extern const void* const DAT_142c4b900[];
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSTEventSource_dtor_2(RolloverEventListeners* listeners);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* pointer, bool aligned);

// src: RTTI (MultiActivateUseRolloverEvent source) and the clearing of its global registration.
RolloverEventSource* DestroyMultiActivateRolloverSource(RolloverEventSource* source, uint32_t flags)
{
    unsigned char* storage = reinterpret_cast<unsigned char*>(source);
    BSTEventSource_dtor_2(reinterpret_cast<RolloverEventListeners*>(storage + 0x10));
    *reinterpret_cast<const void* const**>(storage) = DAT_142c4b900;
    DAT_145a66108 = nullptr;

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, source, false);
    }
    return source;
}
}   // namespace f4m_140ab4240

// @f4 0x140ab42a0
// BSTGlobalEvent::EventSource<HUDRolloverStateEvent>::`scalar deleting destructor'
namespace f4m_140ab42b0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a660f0;

struct EventSource140ab42b0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140ab42b0* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_3(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140ab42b0* EventSource140ab42b0::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor_3(source);
    vftable = DAT_142c4b900;
    DAT_145a660f0 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140ab42b0

// @f4 0x140ab4310
// BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>::`scalar deleting destructor'
namespace f4m_140ab4320 {
extern void* DAT_145a66100;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_4(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfMultiActivateUseRolloverEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfMultiActivateUseRolloverEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_4(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66100 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140ab4320

// @f4 0x140ab4380
// HUDRollover::`scalar deleting destructor'
namespace f4m_140ab4390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDRollover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDRollover_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDRollover_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140ab4390

// @f4 0x140ab43e0
// ShowRolloverParameters::`scalar deleting destructor'
namespace f4m_140ab43f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* ShowRolloverParameters_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m10);
    BSFixedString_dtor(&apArg1->m8);
    BSFixedString_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140ab43f0

// @f4 0x140ab4450
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140ab4460 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140ab4460

// @f4 0x140ab44b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140ab44c0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140ab44c0

// @f4 0x140ab4510
// BSTArray<BSTEventSink<HUDRolloverStateEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140ab4520 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140ab4520

// @f4 0x140ab4570
// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140ab4580 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140ab4580

// @f4 0x140ab45d0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140ab45e0 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent*));
}
}   // namespace f4m_140ab45e0

// @f4 0x140ab4610
// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140ab4620 {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent*));
}
}   // namespace f4m_140ab4620

// @f4 0x140ab4650
// BSTArray<BSTEventSink<HUDRolloverStateEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140ab4660 {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDRolloverStateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDRolloverStateEvent*));
}
}   // namespace f4m_140ab4660

// @f4 0x140ab4690
// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140ab46a0 {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMultiActivateUseRolloverEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMultiActivateUseRolloverEvent*));
}
}   // namespace f4m_140ab46a0

// @f4 0x140ab46d0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140ab46e0 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ab46e0

// @f4 0x140ab4700
// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140ab4710 {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ab4710

// @f4 0x140ab4730
// BSTArray<BSTEventSink<HUDRolloverStateEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140ab4740 {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDRolloverStateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ab4740

// @f4 0x140ab4760
// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140ab4770 {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMultiActivateUseRolloverEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ab4770

// @f4 0x140ab4790
// BSTOptional<ShowRolloverParameters>::ClearValue   bstoptional.h:187
namespace f4m_140ab47a0 {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional value of three BSFixedStrings with its flag at +0x28.
struct OptionalThreeStringsF28 {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

// src: reasoned name (one instance of an optional reset template). Releases the strings last to first and clears
// the flag.
void BSTOptional_ClearValue(OptionalThreeStringsF28* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->third);
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140ab47a0

// @f4 0x140ab48b0
// BSTOptional<ShowRolloverParameters>::Create   bstoptional.h:348
namespace f4m_140ab48c0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x28.
struct OptionalPlacedF28 {
    char value[0x28];  // 00
    bool present;       // 28
};

void ShowRolloverParameters_ctor(OptionalPlacedF28* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_Create(OptionalPlacedF28* optional)
{
    if (optional) {
        ShowRolloverParameters_ctor(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140ab48c0

// @f4 0x140ab4970
// BSTOptional<ShowRolloverParameters>::DestructValue   bstoptional.h:368
namespace f4m_140ab4980 {
// src: reasoned name. An optional value of three BSFixedStrings (flag at +0x28).
struct OptionalThreeStrings {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases the three
// strings (last first) and marks the optional empty.
void BSTOptional_DestructValue(OptionalThreeStrings* optional)
{
    BSFixedString_dtor(&optional->third);
    BSFixedString_dtor(&optional->second);
    BSFixedString_dtor(&optional->first);
    optional->present = false;
}
}   // namespace f4m_140ab4980

// @f4 0x140ab49b0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140ab49c0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent* g_145a660f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEventSDM::KillSDM()
{
    if (g_145a660f8) {
        g_145a660f8->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent();
        g_145a660f8 = nullptr;
    }
}
}   // namespace f4m_140ab49c0

// @f4 0x140ab49e0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140ab49f0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent* g_145a66108;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEventSDM::KillSDM()
{
    if (g_145a66108) {
        g_145a66108->~BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent();
        g_145a66108 = nullptr;
    }
}
}   // namespace f4m_140ab49f0

// @f4 0x140ab4a10
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140ab4a20 {
// BSTGlobalEvent::EventSource<HUDRolloverStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDRolloverStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDRolloverStateEvent();
};

extern BSTGlobalEvent_EventSourceHUDRolloverStateEvent* g_145a660f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDRolloverStateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDRolloverStateEventSDM::KillSDM()
{
    if (g_145a660f0) {
        g_145a660f0->~BSTGlobalEvent_EventSourceHUDRolloverStateEvent();
        g_145a660f0 = nullptr;
    }
}
}   // namespace f4m_140ab4a20

// @f4 0x140ab4a40
// BSTSingletonSDM<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140ab4a50 {
// BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent();
};

extern BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent* g_145a66100;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceMultiActivateUseRolloverEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceMultiActivateUseRolloverEventSDM::KillSDM()
{
    if (g_145a66100) {
        g_145a66100->~BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent();
        g_145a66100 = nullptr;
    }
}
}   // namespace f4m_140ab4a50

// @f4 0x140ab4a70
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverSta   bstsingleton.h:128
namespace f4m_140ab4a80 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent* g_145a660f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEventSDMBase::KillSDM()
{
    if (g_145a660f8) {
        g_145a660f8->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent();
        g_145a660f8 = nullptr;
    }
}
}   // namespace f4m_140ab4a80

// @f4 0x140ab4aa0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiA   bstsingleton.h:128
namespace f4m_140ab4ab0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent* g_145a66108;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEventSDMBase::KillSDM()
{
    if (g_145a66108) {
        g_145a66108->~BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent();
        g_145a66108 = nullptr;
    }
}
}   // namespace f4m_140ab4ab0

// @f4 0x140ab4ad0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140ab4ae0 {
// BSTGlobalEvent::EventSource<HUDRolloverStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDRolloverStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDRolloverStateEvent();
};

extern BSTGlobalEvent_EventSourceHUDRolloverStateEvent* g_145a660f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>>>
struct BSTGlobalEvent_EventSourceHUDRolloverStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDRolloverStateEventSDMBase::KillSDM()
{
    if (g_145a660f0) {
        g_145a660f0->~BSTGlobalEvent_EventSourceHUDRolloverStateEvent();
        g_145a660f0 = nullptr;
    }
}
}   // namespace f4m_140ab4ae0

// @f4 0x140ab4b00
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140ab4b10 {
// BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent();
};

extern BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent* g_145a66100;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>>>
struct BSTGlobalEvent_EventSourceMultiActivateUseRolloverEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceMultiActivateUseRolloverEventSDMBase::KillSDM()
{
    if (g_145a66100) {
        g_145a66100->~BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent();
        g_145a66100 = nullptr;
    }
}
}   // namespace f4m_140ab4b10

// @f4 0x140ab4b30
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140ab4b40 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent*));
}
}   // namespace f4m_140ab4b40

// @f4 0x140ab4b60
// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140ab4b70 {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent*));
}
}   // namespace f4m_140ab4b70

// @f4 0x140ab4b90
// BSTArray<BSTEventSink<HUDRolloverStateEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140ab4ba0 {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDRolloverStateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDRolloverStateEvent*));
}
}   // namespace f4m_140ab4ba0

// @f4 0x140ab4bc0
// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140ab4bd0 {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMultiActivateUseRolloverEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMultiActivateUseRolloverEvent*));
}
}   // namespace f4m_140ab4bd0

// @f4 0x140ab4bf0
// BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >::Notify   bstevent.h:207
namespace f4m_140ab4c00 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ab4c00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140ab4c00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140ab4c00;
class Unknown140ab4c00;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ab4c00 {
public:
    virtual ~UnknownSink140ab4c00();
    virtual int ProcessEvent(const UnknownEvent140ab4c00* event, Unknown140ab4c00* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ab4c00 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ab4c00*> sinks;
    BSTArray<UnknownSink140ab4c00*> pendingRegisters;
    BSTArray<UnknownSink140ab4c00*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140ab4c00* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ab4c00::BSTEventSource_Notify(const UnknownEvent140ab4c00* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140ab4c00

// @f4 0x140ab4ef0
// BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::Notify   bstevent.h:207
namespace f4m_140ab4f00 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ab4f00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140ab4f00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140ab4f00;
class Unknown140ab4f00;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ab4f00 {
public:
    virtual ~UnknownSink140ab4f00();
    virtual int ProcessEvent(const UnknownEvent140ab4f00* event, Unknown140ab4f00* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ab4f00 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ab4f00*> sinks;
    BSTArray<UnknownSink140ab4f00*> pendingRegisters;
    BSTArray<UnknownSink140ab4f00*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140ab4f00* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ab4f00::BSTEventSource_Notify_2(const UnknownEvent140ab4f00* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140ab4f00

// @f4 0x140ab5230
// BSTValueEventSink<HUDRolloverStateEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140ab5240 {
// Holds the spin lock for its scope.
struct BSAutoLock_140ab5240
{
    explicit BSAutoLock_140ab5240(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_140ab5240() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class ShowRolloverParameters
{
public:
    static void* operator new(size_t, void* where) { return where; }
    ShowRolloverParameters(const ShowRolloverParameters& other) throw();
    ShowRolloverParameters& operator=(const ShowRolloverParameters& other) throw();
    ~ShowRolloverParameters() throw()
    {
    }

    BSFixedString first;        // 0x00
    BSFixedString second;       // 0x08
    BSFixedString third;        // 0x10
    char pad18[0x10];
};

struct BSTOptional_ShowRolloverParameters
{
    ShowRolloverParameters& Value() { return *(ShowRolloverParameters*)buffer; }

    void Assign(const BSTOptional_ShowRolloverParameters& other)
    {
        if (&other == this)
            return;
        if (other.hasValue)
        {
            if (hasValue)
                Value() = *(const ShowRolloverParameters*)other.buffer;
            else
            {
                new ((void*)buffer) ShowRolloverParameters(*(const ShowRolloverParameters*)other.buffer);
                hasValue = true;
            }
        }
        else if (hasValue)
        {
            Value().~ShowRolloverParameters();
            hasValue = false;
        }
    }

    char buffer[0x28];
    bool hasValue;              // 0x28
    char pad29[7];
};

class BSTValueEventSink_HUDRolloverStateEvent
{
public:
    virtual void Unk00();
    void OnEventReceived(const BSTOptional_ShowRolloverParameters& arRHS);

    BSTOptional_ShowRolloverParameters value;   // 0x08
    bool changed;                               // 0x38
    char pad39[7];
    BSSpinLock DataLock;                        // 0x40
};

// src: PC_PDB_2019 0x140ab5240
void BSTValueEventSink_HUDRolloverStateEvent::OnEventReceived(const BSTOptional_ShowRolloverParameters& arRHS)
{
    BSAutoLock_140ab5240 lock(&DataLock);
    value.Assign(arRHS);
    changed = true;
}
}   // namespace f4m_140ab5240

// @f4 0x140ab52f0
// BSTValueEventSink<MultiActivateUseRolloverEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140ab5300 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (MultiActivateUseRolloverEvent): the event; its value is four bytes.
class MultiActivateUseRolloverEvent {
public:
    uint32_t value;
};

// src: reasoned name (BSTValueEventSink<MultiActivateUseRolloverEvent>, called from its ProcessEvent at 0x140ab53b0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived(ValueEventSinkFields<MultiActivateUseRolloverEvent>* sink, const OptionalEventValue<MultiActivateUseRolloverEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140ab5300

// @f4 0x140ab5390
// BSTValueEventSink<HUDRolloverStateEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140ab53a0 {
void BSTValueEventSink_OnEventReceived_2();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived_2();
    return 0;
}
}   // namespace f4m_140ab53a0

// @f4 0x140ab53a0
// BSTValueEventSink<MultiActivateUseRolloverEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140ab53b0 {
// BSTValueEventSink_ProcessEvent_2: 16 bytes.
// src: disasm analysis
extern "C" void BSTValueEventSink_OnEventReceived(void);

int BSTValueEventSink_ProcessEvent_2(void)
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140ab53b0

// @f4 0x140ab53b0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140ab53c0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a660f8;
void BSTEventSource_UnregisterSink_2(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent(void* source, void*, void* target) {
    BSTEventSource_UnregisterSink_2(target, source);
    if (DAT_145a660f8) {
        DAT_145a660f8->Destroy(false);
        DAT_145a660f8 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140ab53c0

// @f4 0x140ab53f0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140ab5400 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class MultiActivateUseRolloverEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent > >* g_145a66108;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_145a66108) {
        g_145a66108->~EventSource();
        g_145a66108 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140ab5400

// @f4 0x140ab5430
// BSTGlobalEvent::EventSource<HUDRolloverStateEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140ab5440 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDRolloverStateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDRolloverStateEvent >* g_145a660f0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDRolloverStateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_145a660f0) {
        g_145a660f0->~EventSource();
        g_145a660f0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140ab5440

// @f4 0x140ab5470
// BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140ab5480 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class MultiActivateUseRolloverEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent >* g_145a66100;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_145a66100) {
        g_145a66100->~EventSource();
        g_145a66100 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140ab5480

// @f4 0x140ab56e0
// BSTEventSource<HUDRolloverStateEvent>::RegisterSink   bstevent.h:131
namespace f4m_140ab56f0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140ab56f0

// @f4 0x140ab5890
// BSTEventSource<MultiActivateUseRolloverEvent>::RegisterSink   bstevent.h:131
namespace f4m_140ab58a0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_2(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140ab58a0

// @f4 0x140ab5a40
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140ab5a50 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ab5a50

// @f4 0x140ab5aa0
// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140ab5ab0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ab5ab0

// @f4 0x140ab5b00
// BSTArray<BSTEventSink<HUDRolloverStateEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140ab5b10 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ab5b10

// @f4 0x140ab5b60
// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140ab5b70 {
void BSTArray_RemoveFast_4(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ab5b70

// @f4 0x140ab5bc0
// BSTOptional<ShowRolloverParameters>::SetValue   bstoptional.h:242
namespace f4m_140ab5bd0 {
// src: reasoned name. An optional value with its flag at +0x28.
struct OptionalAssignedF28 {
    char value[0x28];  // 00
    bool present;       // 28
};

void ShowRolloverParameters_op_assign(OptionalAssignedF28* optional, const void* value);  // assigns over the held value
void ShowRolloverParameters_ctor(OptionalAssignedF28* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_SetValue(OptionalAssignedF28* optional, const void* value)
{
    if (optional->present) {
        ShowRolloverParameters_op_assign(optional, value);
    } else {
        ShowRolloverParameters_ctor(optional, value);
        optional->present = true;
    }
}
}   // namespace f4m_140ab5bd0

// @f4 0x140ab5c00
// BSTEventSource<HUDRolloverStateEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140ab5c10 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_3(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_3(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_3(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140ab5c10

// @f4 0x140ab5da0
// BSTEventSource<MultiActivateUseRolloverEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140ab5db0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_4(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_4(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ab5db0

// @f4 0x142a81400
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a81410 {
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
}   // namespace f4m_142a81410

// @f4 0x142a81430
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a81440 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a81440

// @f4 0x142a81440
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a81450 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a81450()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a81450

// @f4 0x142a81490
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a814a0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a814a0

// @f4 0x142a814a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a814b0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a814b0

// @f4 0x142a814b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a814c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a814c0

// @f4 0x142bcaf70
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcaf80 {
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
}   // namespace f4m_142bcaf80

// @f4 0x142bcafd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcafe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcafe0

// @f4 0x142bcafe0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcaff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bcaff0
