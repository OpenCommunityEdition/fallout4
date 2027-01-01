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
