#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b33d00
// <lambda_57425a1d79b79913162aff57eaf93f4f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b33d10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_57425a1d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b33d10

// @f4 0x140b33f70
// <lambda_656d89e106561daedfc8a7efa3d05c10>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b33f80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b33f80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b33f80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b33f80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b33f80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_656d89e1_op_call(void* context, Entry140b33f80** item)
{
    EntryManager140b33f80* manager = DAT_1458cd0a0;
    Entry140b33f80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b33f80

// @f4 0x142a83f70
// `dynamic initializer for 'GenericMenu::spPickRef''   genericmenu.cpp:40
namespace f4m_142a83f80 {
void atexit_f(void (*)());
void destroy_spPickRef();

void init_spPickRef()
{
    atexit_f(destroy_spPickRef);
}
}   // namespace f4m_142a83f80

// @f4 0x142a83f80
// `dynamic initializer for 'GenericMenu::strAnim''   genericmenu.cpp:43
namespace f4m_142a83f90 {
struct GlobalObject;
extern GlobalObject GenericMenu_strAnim;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_strAnim();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_strAnim()
{
    BSFixedString_ctor_2(&GenericMenu_strAnim);
    return atexit_f(destroy_strAnim);
}
}   // namespace f4m_142a83f90

// @f4 0x142a83fa0
// `dynamic initializer for 'GenericMenu::strAnimClose''   genericmenu.cpp:44
namespace f4m_142a83fb0 {
struct GlobalObject;
extern GlobalObject GenericMenu_strAnimClose;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_strAnimClose();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_strAnimClose()
{
    BSFixedString_ctor_2(&GenericMenu_strAnimClose);
    return atexit_f(destroy_strAnimClose);
}
}   // namespace f4m_142a83fb0

// @f4 0x142a83fc0
// `dynamic initializer for 'GenericMenu::strPath''   genericmenu.cpp:42
namespace f4m_142a83fd0 {
struct GlobalObject;
extern GlobalObject GenericMenu_strPath;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_strPath();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_strPath()
{
    BSFixedString_ctor_2(&GenericMenu_strPath);
    return atexit_f(destroy_strPath);
}
}   // namespace f4m_142a83fd0

// @f4 0x142a840b0
// `dynamic initializer for 'g_GenericMenuFactory''   genericmenu.cpp:37
namespace f4m_142a840c0 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu();

void init_g_GenericMenuFactory()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    UI_RegisterMenu(p, "GenericMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a840c0

// @f4 0x142a840f0
// `dynamic initializer for 'g_PipboyOpeningSequenceMenuFactory''   genericmenu.cpp:38
namespace f4m_142a84100 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu_2();

void init_g_PipboyOpeningSequenceMenuFactory()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    UI_RegisterMenu(p, "PipboyOpeningSequenceMenu", TMenuFactory_CreateMenu_2, 0);
}
}   // namespace f4m_142a84100

// @f4 0x142bcc420
// `dynamic atexit destructor for 'GenericMenu::spPickRef''
namespace f4m_142bcc430 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> GenericMenu_spPickRef;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void destroy_spPickRef()
{
    GenericMenu_spPickRef.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142bcc430

// @f4 0x142bcc450
// `dynamic atexit destructor for 'GenericMenu::strAnim''
namespace f4m_142bcc460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GenericMenu_strAnim;
void BSFixedString_dtor(void *object);

void destroy_strAnim() { BSFixedString_dtor(&GenericMenu_strAnim); }
}   // namespace f4m_142bcc460

// @f4 0x142bcc460
// `dynamic atexit destructor for 'GenericMenu::strAnimClose''
namespace f4m_142bcc470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GenericMenu_strAnimClose;
void BSFixedString_dtor(void *object);

void destroy_strAnimClose() { BSFixedString_dtor(&GenericMenu_strAnimClose); }
}   // namespace f4m_142bcc470

// @f4 0x142bcc470
// `dynamic atexit destructor for 'GenericMenu::strPath''
namespace f4m_142bcc480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GenericMenu_strPath;
void BSFixedString_dtor(void *object);

void destroy_strPath() { BSFixedString_dtor(&GenericMenu_strPath); }
}   // namespace f4m_142bcc480
