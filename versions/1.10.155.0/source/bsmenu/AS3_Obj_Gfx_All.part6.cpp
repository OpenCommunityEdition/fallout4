#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <type_traits>

// @f4 0x14240ea50
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::DisplayObjectEx::DisplayObjectEx   as3_obj_gfx_displayobjectex.cpp:152
namespace f4m_14240ea60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f174b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_DisplayObjectEx_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_DisplayObjectEx_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f174b0;
    return this;
}
}   // namespace f4m_14240ea60

// @f4 0x14240ea80
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::DisplayObjectEx   as3_obj_gfx_displayobjectex.cpp:35
namespace f4m_14240ea90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17510[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_DisplayObjectEx_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_DisplayObjectEx_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f17510;
    return this;
}
}   // namespace f4m_14240ea90

// @f4 0x14240eab0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::Extensions::Extensions   as3_obj_gfx_extensions.cpp:321
namespace f4m_14240eac0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17110[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_Extensions_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_Extensions_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f17110;
    return this;
}
}   // namespace f4m_14240eac0

// @f4 0x14240eae0
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::Extensions   as3_obj_gfx_extensions.cpp:41
namespace f4m_14240eaf0 {
extern "C" void AS3_Class_ctor(void* self);
extern "C" void* DAT_142f17170;

struct Cls_14240eaf0 {
    void* vtable;
    uint8_t unk08[0x48];
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
};

extern "C" Cls_14240eaf0* fl_gfx_Extensions_ctor_2(Cls_14240eaf0* self)
{
    AS3_Class_ctor(self);
    self->vtable = &DAT_142f17170;
    self->unk50 = 0;
    self->unk54 = 1;
    self->unk58 = 2;
    self->unk5c = 3;
    return self;
}
}   // namespace f4m_14240eaf0

// @f4 0x14240eb20
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusEventEx::FocusEventEx   as3_obj_gfx_focuseventex.cpp:96
namespace f4m_14240eb30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f181d0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_FocusEventEx_ctor();
};
// Base class constructor.
void fl_events_FocusEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_FocusEventEx_ctor()
{
    fl_events_FocusEvent_ctor(this);
    vftable = DAT_142f181d0;
    return this;
}
}   // namespace f4m_14240eb30

// @f4 0x14240eb50
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::FocusEventEx::FocusEventEx   as3_obj_gfx_focuseventex.cpp:74
namespace f4m_14240eb60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18150[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_FocusEventEx_ctor_2();
};
// Base class constructor.
void fl_events_FocusEvent_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_FocusEventEx_ctor_2()
{
    fl_events_FocusEvent_ctor_2(this);
    vftable = DAT_142f18150;
    return this;
}
}   // namespace f4m_14240eb60

// @f4 0x14240eb80
// Scaleform::GFx::AS3::Instances::fl_gfx::FocusEventEx::FocusEventEx   as3_obj_gfx_focuseventex.cpp:39
namespace f4m_14240eb90 {
struct Object
{
	void** pVtable;
	char pad08[0x68];
	unsigned int uiValue;
};
extern void* DAT_142f18090[];
void fl_events_FocusEvent_ctor_3(Object* apThis);

Object* fl_gfx_FocusEventEx_ctor_3(Object* apThis)
{
	fl_events_FocusEvent_ctor_3(apThis);
	apThis->pVtable = DAT_142f18090;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_14240eb90

// @f4 0x14240ebb0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusManager::FocusManager   as3_obj_gfx_focusmanager.cpp:540
namespace f4m_14240ebc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f16f90[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_FocusManager_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_FocusManager_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f16f90;
    return this;
}
}   // namespace f4m_14240ebc0

// @f4 0x14240ebe0
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::FocusManager   as3_obj_gfx_focusmanager.cpp:36
namespace f4m_14240ebf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f16ff0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_FocusManager_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_FocusManager_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f16ff0;
    return this;
}
}   // namespace f4m_14240ebf0

// @f4 0x14240ec10
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePad::GamePad   as3_obj_gfx_gamepad.cpp:134
namespace f4m_14240ec20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17cf0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_GamePad_ctor_2();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_GamePad_ctor_2()
{
    fl_Object_ctor(this);
    vftable = DAT_142f17cf0;
    return this;
}
}   // namespace f4m_14240ec20

// @f4 0x14240f590
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePadAnalogEvent::GamePadAnalogEvent   as3_obj_gfx_gamepadanalogevent.cpp:296
namespace f4m_14240f5a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17f60[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_GamePadAnalogEvent_ctor();
};
// Base class constructor.
void fl_events_Event_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_GamePadAnalogEvent_ctor()
{
    fl_events_Event_ctor(this);
    vftable = DAT_142f17f60;
    return this;
}
}   // namespace f4m_14240f5a0

// @f4 0x14240f5c0
// Scaleform::GFx::AS3::Classes::fl_gfx::GamePadAnalogEvent::GamePadAnalogEvent   as3_obj_gfx_gamepadanalogevent.cpp:277
namespace f4m_14240f5d0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
};
extern void* DAT_142f17fc0[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142eaf208[];

Object* fl_gfx_GamePadAnalogEvent_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f17fc0;
	apThis->pVtable50 = DAT_142eaf208;
	return apThis;
}
}   // namespace f4m_14240f5d0

// @f4 0x14240f5f0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::GamePadAnalogEvent::GamePadAnalogEvent   as3_obj_gfx_gamepadanalogevent.cpp:256
namespace f4m_14240f600 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17ee0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_GamePadAnalogEvent_ctor_3();
};
// Base class constructor.
void fl_events_Event_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_GamePadAnalogEvent_ctor_3()
{
    fl_events_Event_ctor_2(this);
    vftable = DAT_142f17ee0;
    return this;
}
}   // namespace f4m_14240f600

// @f4 0x14240f620
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::GamePadAnalogEvent   as3_obj_gfx_gamepadanalogevent.cpp:59
namespace f4m_14240f630 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17e20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_GamePadAnalogEvent_ctor_4();
};
// Base class constructor.
void fl_events_Event_ctor_3(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_GamePadAnalogEvent_ctor_4()
{
    fl_events_Event_ctor_3(this);
    vftable = DAT_142f17e20;
    return this;
}
}   // namespace f4m_14240f630

// @f4 0x14240f650
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMECandidateListStyle::IMECandidateListStyle   as3_obj_gfx_imecandidateliststyle.cpp:98
namespace f4m_14240f660 {
extern char DAT_142f188e0;      // the games vtable for this class
extern void fl_Object_ctor(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14240f660 {
public:
    void* vtbl;                 // +0x00

    Cls14240f660* fl_gfx_IMECandidateListStyle_ctor();
};

Cls14240f660* Cls14240f660::fl_gfx_IMECandidateListStyle_ctor()
{
    fl_Object_ctor(this);
    vtbl = &DAT_142f188e0;
    return this;
}
}   // namespace f4m_14240f660

// @f4 0x14240f680
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMECandidateListStyle::IMECandidateListStyle   as3_obj_gfx_imecandidateliststyle.cpp:76
namespace f4m_14240f690 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18860[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_IMECandidateListStyle_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_IMECandidateListStyle_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f18860;
    return this;
}
}   // namespace f4m_14240f690

// @f4 0x14240f6b0
// Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle::IMECandidateListStyle   as3_obj_gfx_imecandidateliststyle.cpp:47
namespace f4m_14240f6c0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
};
extern void* DAT_142f187c0[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_gfx_IMECandidateListStyle_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f187c0;
	apThis->u40 = 0xffffffffffffffff;
	apThis->u48 = 0xffffffffffffffff;
	apThis->u50 = 0xffffffffffffffff;
	apThis->u58 = 0xffffffffffffffff;
	apThis->u60 = 0xffffffffffffffff;
	return apThis;
}
}   // namespace f4m_14240f6c0

// @f4 0x14240f700
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEventEx::IMEEventEx   as3_obj_gfx_imeeventex.cpp:112
namespace f4m_14240f710 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f185e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_IMEEventEx_ctor_2();
};
// Base class constructor.
void fl_events_Event_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_IMEEventEx_ctor_2()
{
    fl_events_Event_ctor(this);
    vftable = DAT_142f185e0;
    return this;
}
}   // namespace f4m_14240f710

// @f4 0x14240f730
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEventEx::IMEEventEx   as3_obj_gfx_imeeventex.cpp:86
namespace f4m_14240f740 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
	void** pVtable70;
	void** pVtable78;
	void** pVtable80;
	void** pVtable88;
};
extern void* DAT_142f18640[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142f18708[];
extern void* DAT_142f18720[];
extern void* DAT_142f18738[];
extern void* DAT_142f18750[];
extern void* DAT_142f18760[];
extern void* DAT_142f18778[];
extern void* DAT_142f18790[];
extern void* DAT_142f187a8[];

Object* fl_gfx_IMEEventEx_ctor(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f18640;
	apThis->pVtable50 = DAT_142f18708;
	apThis->pVtable58 = DAT_142f18720;
	apThis->pVtable60 = DAT_142f18738;
	apThis->pVtable68 = DAT_142f18750;
	apThis->pVtable70 = DAT_142f18760;
	apThis->pVtable78 = DAT_142f18778;
	apThis->pVtable80 = DAT_142f18790;
	apThis->pVtable88 = DAT_142f187a8;
	return apThis;
}
}   // namespace f4m_14240f740

// @f4 0x14240f7b0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMEEventEx::IMEEventEx   as3_obj_gfx_imeeventex.cpp:58
namespace f4m_14240f7c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18560[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_IMEEventEx_ctor_3();
};
// Base class constructor.
void fl_events_Event_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_IMEEventEx_ctor_3()
{
    fl_events_Event_ctor_2(this);
    vftable = DAT_142f18560;
    return this;
}
}   // namespace f4m_14240f7c0

// @f4 0x14240f830
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEx::IMEEx   as3_obj_gfx_imeex.cpp:287
namespace f4m_14240f840 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18940[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_IMEEx_ctor();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_IMEEx_ctor()
{
    fl_events_EventDispatcher_ctor(this);
    vftable = DAT_142f18940;
    return this;
}
}   // namespace f4m_14240f840

// @f4 0x14240f860
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx::IMEEx   as3_obj_gfx_imeex.cpp:38
namespace f4m_14240f870 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f189a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_IMEEx_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_IMEEx_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f189a0;
    return this;
}
}   // namespace f4m_14240f870

// @f4 0x14240f890
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::InteractiveObjectEx::InteractiveObjectEx   as3_obj_gfx_interactiveobjectex.cpp:124
namespace f4m_14240f8a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f175e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_InteractiveObjectEx_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_InteractiveObjectEx_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f175e0;
    return this;
}
}   // namespace f4m_14240f8a0

// @f4 0x14240f8c0
// Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx::InteractiveObjectEx   as3_obj_gfx_interactiveobjectex.cpp:36
namespace f4m_14240f8d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17640[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_InteractiveObjectEx_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_InteractiveObjectEx_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f17640;
    return this;
}
}   // namespace f4m_14240f8d0

// @f4 0x14240f8f0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::KeyboardEventEx::KeyboardEventEx   as3_obj_gfx_keyboardeventex.cpp:95
namespace f4m_14240f900 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17c90[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_KeyboardEventEx_ctor();
};
// Base class constructor.
void fl_events_KeyboardEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_KeyboardEventEx_ctor()
{
    fl_events_KeyboardEvent_ctor(this);
    vftable = DAT_142f17c90;
    return this;
}
}   // namespace f4m_14240f900

// @f4 0x14240f920
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::KeyboardEventEx::KeyboardEventEx   as3_obj_gfx_keyboardeventex.cpp:73
namespace f4m_14240f930 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17c10[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_KeyboardEventEx_ctor_2();
};
// Base class constructor.
void fl_events_KeyboardEvent_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_KeyboardEventEx_ctor_2()
{
    fl_events_KeyboardEvent_ctor_2(this);
    vftable = DAT_142f17c10;
    return this;
}
}   // namespace f4m_14240f930

// @f4 0x14240f950
// Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx::KeyboardEventEx   as3_obj_gfx_keyboardeventex.cpp:39
namespace f4m_14240f960 {
struct Object
{
	void** pVtable;
	char pad08[0x70];
	unsigned int uiValue;
};
extern void* DAT_142f17b50[];
void fl_events_KeyboardEvent_ctor_3(Object* apThis);

Object* fl_gfx_KeyboardEventEx_ctor_3(Object* apThis)
{
	fl_events_KeyboardEvent_ctor_3(apThis);
	apThis->pVtable = DAT_142f17b50;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_14240f960

// @f4 0x14240f980
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseCursorEvent::MouseCursorEvent   as3_obj_gfx_mousecursorevent.cpp:102
namespace f4m_14240f990 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17380[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_MouseCursorEvent_ctor();
};
// Base class constructor.
void fl_events_Event_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_MouseCursorEvent_ctor()
{
    fl_events_Event_ctor(this);
    vftable = DAT_142f17380;
    return this;
}
}   // namespace f4m_14240f990

// @f4 0x14240f9b0
// Scaleform::GFx::AS3::Classes::fl_gfx::MouseCursorEvent::MouseCursorEvent   as3_obj_gfx_mousecursorevent.cpp:83
namespace f4m_14240f9c0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
};
extern void* DAT_142f173e0[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142eaf158[];

Object* fl_gfx_MouseCursorEvent_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f173e0;
	apThis->pVtable50 = DAT_142eaf158;
	return apThis;
}
}   // namespace f4m_14240f9c0

// @f4 0x14240f9e0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseCursorEvent::MouseCursorEvent   as3_obj_gfx_mousecursorevent.cpp:62
namespace f4m_14240f9f0 {
// Base-object initialiser for this record.
void fl_events_Event_ctor_2(void* self);

// Static description object this record points at.
extern uint8_t DAT_142f17300;

// Record whose first field is the static description it belongs to.
struct DescribedObject
{
    void* unk00;   // 0x00
};

// Initialises the base part and points the record at its description.
DescribedObject* fl_gfx_MouseCursorEvent_ctor_3(DescribedObject* self)
{
    fl_events_Event_ctor_2(self);
    self->unk00 = &DAT_142f17300;
    return self;
}
}   // namespace f4m_14240f9f0

// @f4 0x14240fa70
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseEventEx::MouseEventEx   as3_obj_gfx_mouseeventex.cpp:127
namespace f4m_14240fa80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17a20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_MouseEventEx_ctor();
};
// Base class constructor.
void fl_events_MouseEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_MouseEventEx_ctor()
{
    fl_events_MouseEvent_ctor(this);
    vftable = DAT_142f17a20;
    return this;
}
}   // namespace f4m_14240fa80

// @f4 0x14240faa0
// Scaleform::GFx::AS3::Classes::fl_gfx::MouseEventEx::MouseEventEx   as3_obj_gfx_mouseeventex.cpp:106
namespace f4m_14240fab0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
};
extern void* DAT_142f17a80[];
void AS3_Class_ctor(Object* apThis);

Object* fl_gfx_MouseEventEx_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f17a80;
	apThis->u50 = 0;
	apThis->u54 = 1;
	apThis->u58 = 2;
	return apThis;
}
}   // namespace f4m_14240fab0

// @f4 0x14240fae0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx::MouseEventEx   as3_obj_gfx_mouseeventex.cpp:83
namespace f4m_14240faf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f179a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_MouseEventEx_ctor_3();
};
// Base class constructor.
void fl_events_MouseEvent_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_MouseEventEx_ctor_3()
{
    fl_events_MouseEvent_ctor_2(this);
    vftable = DAT_142f179a0;
    return this;
}
}   // namespace f4m_14240faf0

// @f4 0x14240fb10
// Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx::MouseEventEx   as3_obj_gfx_mouseeventex.cpp:41
namespace f4m_14240fb20 {
struct Object
{
	void** pVtable;
	char pad08[0x80];
	unsigned __int64 u88;
	unsigned int u90;
};
extern void* DAT_142f178e0[];
void fl_events_MouseEvent_ctor_3(Object* apThis);

Object* fl_gfx_MouseEventEx_ctor_4(Object* apThis)
{
	fl_events_MouseEvent_ctor_3(apThis);
	apThis->pVtable = DAT_142f178e0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	return apThis;
}
}   // namespace f4m_14240fb20

// @f4 0x14240fb40
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::SystemEx::SystemEx   as3_obj_gfx_systemex.cpp:188
namespace f4m_14240fb50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f16e60[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_SystemEx_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_SystemEx_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f16e60;
    return this;
}
}   // namespace f4m_14240fb50

// @f4 0x14240fb70
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::SystemEx   as3_obj_gfx_systemex.cpp:41
namespace f4m_14240fb80 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};
extern void* DAT_142f16ec0[];
void AS3_Class_ctor(Object* apThis);

Object* fl_gfx_SystemEx_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f16ec0;
	apThis->u50 = 1;
	apThis->u54 = 2;
	apThis->u58 = 4;
	apThis->u5c = 8;
	return apThis;
}
}   // namespace f4m_14240fb80

// @f4 0x14240fbb0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextEventEx::TextEventEx   as3_obj_gfx_texteventex.cpp:117
namespace f4m_14240fbc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18370[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_TextEventEx_ctor();
};
// Base class constructor.
void fl_events_TextEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_TextEventEx_ctor()
{
    fl_events_TextEvent_ctor(this);
    vftable = DAT_142f18370;
    return this;
}
}   // namespace f4m_14240fbc0

// @f4 0x14240fbe0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextEventEx::TextEventEx   as3_obj_gfx_texteventex.cpp:97
namespace f4m_14240fbf0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* DAT_142f183d0[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142eb3558[];
extern void* DAT_142eb3568[];

Object* fl_gfx_TextEventEx_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f183d0;
	apThis->pVtable50 = DAT_142eb3558;
	apThis->pVtable58 = DAT_142eb3568;
	return apThis;
}
}   // namespace f4m_14240fbf0

// @f4 0x14240fc20
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::TextEventEx::TextEventEx   as3_obj_gfx_texteventex.cpp:75
namespace f4m_14240fc30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f182f0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_TextEventEx_ctor_3();
};
// Base class constructor.
void fl_events_TextEvent_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_TextEventEx_ctor_3()
{
    fl_events_TextEvent_ctor_2(this);
    vftable = DAT_142f182f0;
    return this;
}
}   // namespace f4m_14240fc30

// @f4 0x14240fc50
// Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx::TextEventEx   as3_obj_gfx_texteventex.cpp:40
namespace f4m_14240fc60 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};
extern "C" void* DAT_142f18230;
void fl_events_TextEvent_ctor_3(void* entry);
struct EntryObject {
    void* vtable;
    unsigned char reserved[0x60];
    PairOfUInt32 lock;
};
EntryObject* fl_gfx_TextEventEx_ctor_4(EntryObject* self) {
    fl_events_TextEvent_ctor_3(self);
    self->vtable = &DAT_142f18230;
    self->lock.first = 0;
    self->lock.second = 0;
    return self;
}
}   // namespace f4m_14240fc60

// @f4 0x14240fc80
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextFieldEx::TextFieldEx   as3_obj_gfx_textfieldex.cpp:697
namespace f4m_14240fc90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17710[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_TextFieldEx_ctor_2();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_TextFieldEx_ctor_2()
{
    fl_Object_ctor(this);
    vftable = DAT_142f17710;
    return this;
}
}   // namespace f4m_14240fc90

// @f4 0x14240fcb0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::TextFieldEx   as3_obj_gfx_textfieldex.cpp:50
namespace f4m_14240fcc0 {
struct LabelStyleBase {
    void* vtable;
    char pad[0x48];
};

struct LabelStyle : LabelStyleBase {
    const char* vAlign0;
    const char* unitA0;
    const char* hAlign0;
    const char* vAlign1;
    const char* autoSize0;
    const char* fitMode;
    void* handler;
    const char* autoSize1;
    const char* unitA1;
    const char* hAlign1;
    const char* vAlign2;
};

extern void AS3_Class_ctor(LabelStyle* self);
extern char DAT_142f17770[];
extern char DAT_142f17840[];
extern char DAT_142d19ca4[];

LabelStyle* fl_gfx_TextFieldEx_ctor(LabelStyle* self)
{
    AS3_Class_ctor(self);
    self->vtable = DAT_142f17770;
    self->vAlign0 = "none";
    self->unitA0 = DAT_142d19ca4;
    self->hAlign0 = "center";
    self->vAlign1 = "bottom";
    self->autoSize0 = "none";
    self->fitMode = "shrink";
    self->handler = DAT_142f17840;
    self->autoSize1 = "none";
    self->unitA1 = DAT_142d19ca4;
    self->hAlign1 = "center";
    self->vAlign2 = "bottom";
    return self;
}
}   // namespace f4m_14240fcc0

// @f4 0x14240fea0
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~DefArgs3<Scaleform::GFx::AS3::Instances::fl_disp
namespace f4m_14240feb0 {
// An object with a plain (not interlocked) reference count at +0x18.
struct CountedObject_14240feb0
{
	void* m_00;        // 00
	void* m_08;        // 08
	void* m_10;        // 10
	int   m_refCount;  // 18
};

void GFx_ASStringNode_ReleaseNode(CountedObject_14240feb0* a_object);

// Holds two counted objects at +8 and +0x10.
struct CountedPair_14240feb0
{
	void*                    m_00;      // 00
	CountedObject_14240feb0* m_first;   // 08
	CountedObject_14240feb0* m_second;  // 10

	void AS3_DefArgs3_dtor();
};

// Drops one reference on each object, the second first; an object whose count reaches zero goes to GFx_ASStringNode_ReleaseNode.
void CountedPair_14240feb0::AS3_DefArgs3_dtor()
{
	CountedObject_14240feb0* second = m_second;
	if (--second->m_refCount == 0)
		GFx_ASStringNode_ReleaseNode(second);
	CountedObject_14240feb0* first = m_first;
	if (--first->m_refCount == 0)
		GFx_ASStringNode_ReleaseNode(first);
}
}   // namespace f4m_14240feb0

// @f4 0x142410730
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~UnboxArgV3<S
namespace f4m_142410740 {
struct Counted_142410740
{
    char pad[0x18];
    int refCount;
};

struct Pair_142410740
{
    char pad[0x18];
    Counted_142410740* first;
    Counted_142410740* second;
};

void GFx_ASStringNode_ReleaseNode(Counted_142410740* obj);

void AS3_UnboxArgV3_dtor(Pair_142410740* self)
{
    Counted_142410740* b = self->second;
    if (--b->refCount == 0)
        GFx_ASStringNode_ReleaseNode(b);
    Counted_142410740* a = self->first;
    if (--a->refCount == 0)
        GFx_ASStringNode_ReleaseNode(a);
}
}   // namespace f4m_142410740

// @f4 0x1424107f0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::DisplayObjectEx::~DisplayObjectEx
namespace f4m_142410800 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_DisplayObjectEx_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_142410800

// @f4 0x142410860
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::Extensions::~Extensions
namespace f4m_142410870 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_Extensions_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_142410870

// @f4 0x1424108d0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusEventEx::~FocusEventEx
namespace f4m_1424108e0 {
// Shared node whose low 22 bits of flags count references.
struct SharedNode
{
    uint8_t headerData[0x20];
    uint32_t flags;  // 0x20
};

// Owner of a tagged reference: an odd value is an inline count, an even one points at a SharedNode.
struct TaggedOwner
{
    uint8_t headerData[0xc8];
    uintptr_t reference;  // 0xc8
};

void AS3_RefCountBaseGC_ReleaseInternal(SharedNode* node);
void AS3_Traits_dtor(TaggedOwner* owner);

// Drops one reference (inline count or shared node), then finishes the release of the owner.
void fl_gfx_FocusEventEx_dtor(TaggedOwner* owner)
{
    uintptr_t reference = owner->reference;
    if (reference)
    {
        if (reference & 1)
        {
            owner->reference = reference - 1;
        }
        else
        {
            SharedNode* node = reinterpret_cast<SharedNode*>(reference);
            if (node->flags & 0x3fffff)
            {
                --node->flags;
                AS3_RefCountBaseGC_ReleaseInternal(node);
            }
        }
    }
    AS3_Traits_dtor(owner);
}
}   // namespace f4m_1424108e0

// @f4 0x142410940
// Scaleform::GFx::AS3::Instances::fl_gfx::FocusEventEx::~FocusEventEx
namespace f4m_142410950 {
uint64_t fl_events_Event_dtor(uint64_t);
uint64_t AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

uint64_t fl_gfx_FocusEventEx_dtor_2(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x68) = value1 - 0x1;
            return fl_events_Event_dtor(arg1);
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            AS3_RefCountBaseGC_ReleaseInternal(value1);
            return fl_events_Event_dtor(arg1);
        }
        return fl_events_Event_dtor(arg1);
    }
    return fl_events_Event_dtor(arg1);
}
}   // namespace f4m_142410950

// @f4 0x142410990
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusManager::~FocusManager
namespace f4m_1424109a0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_FocusManager_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1424109a0

// @f4 0x142410a00
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePad::~GamePad
namespace f4m_142410a10 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_GamePad_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_142410a10

// @f4 0x142410ed0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePadAnalogEvent::~GamePadAnalogEvent
namespace f4m_142410ee0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_GamePadAnalogEvent_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_142410ee0

// @f4 0x142410f60
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMECandidateListStyle::~IMECandidateListStyle
namespace f4m_142410f70 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_IMECandidateListStyle_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_142410f70

// @f4 0x142410fe0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEventEx::~IMEEventEx
namespace f4m_142410ff0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_IMEEventEx_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_142410ff0

// @f4 0x142411090
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEx::~IMEEx
namespace f4m_1424110a0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_IMEEx_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1424110a0

// @f4 0x142411100
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::InteractiveObjectEx::~InteractiveObjectEx
namespace f4m_142411110 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_InteractiveObjectEx_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_142411110

// @f4 0x142411170
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::KeyboardEventEx::~KeyboardEventEx
namespace f4m_142411180 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_KeyboardEventEx_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_142411180

// @f4 0x1424111f0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseCursorEvent::~MouseCursorEvent
namespace f4m_142411200 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_MouseCursorEvent_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_142411200

// @f4 0x1424112a0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseEventEx::~MouseEventEx
namespace f4m_1424112b0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_MouseEventEx_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1424112b0

// @f4 0x142411320
// Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx::~MouseEventEx
namespace f4m_142411330 {
uint64_t fl_events_Event_dtor(uint64_t);
uint64_t AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

uint64_t fl_gfx_MouseEventEx_dtor_2(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x68) = value1 - 0x1;
            return fl_events_Event_dtor(arg1);
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            AS3_RefCountBaseGC_ReleaseInternal(value1);
            return fl_events_Event_dtor(arg1);
        }
        return fl_events_Event_dtor(arg1);
    }
    return fl_events_Event_dtor(arg1);
}
}   // namespace f4m_142411330

// @f4 0x142411370
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::SystemEx::~SystemEx
namespace f4m_142411380 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_SystemEx_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_142411380

// @f4 0x1424113e0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextEventEx::~TextEventEx
namespace f4m_1424113f0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_TextEventEx_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1424113f0

// @f4 0x142411460
// Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx::~TextEventEx
namespace f4m_142411470 {
struct Shared18_142411470 { char pad[0x18]; int refCount; };
struct Holder60_142411470 { char pad[0x60]; Shared18_142411470* shared; };
void GFx_ASStringNode_ReleaseNode(Shared18_142411470* p); void fl_events_Event_dtor(Holder60_142411470* h);
void ReleaseSharedAndDestroy_142411470(Holder60_142411470* h) { Shared18_142411470* s = h->shared; if (--s->refCount == 0) GFx_ASStringNode_ReleaseNode(s); fl_events_Event_dtor(h); }
}   // namespace f4m_142411470

// @f4 0x142411490
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextFieldEx::~TextFieldEx
namespace f4m_1424114a0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_gfx_TextFieldEx_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1424114a0

// @f4 0x142411590
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::DisplayObjectEx::`scalar deleting destructor'
namespace f4m_1424115a0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_DisplayObjectEx_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1424115a0

// @f4 0x142411600
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::`scalar deleting destructor'
namespace f4m_142411610 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_gfx_DisplayObjectEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411610

// @f4 0x142411640
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::Extensions::`scalar deleting destructor'
namespace f4m_142411650 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_Extensions_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411650

// @f4 0x1424116b0
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::`scalar deleting destructor'
namespace f4m_1424116c0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_gfx_Extensions_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424116c0

// @f4 0x1424116f0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusEventEx::`scalar deleting destructor'
namespace f4m_142411700 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_FocusEventEx_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411700

// @f4 0x142411760
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::FocusEventEx::`scalar deleting destructor'
namespace f4m_142411770 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_142411770(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411770

// @f4 0x1424117a0
// Scaleform::GFx::AS3::Instances::fl_gfx::FocusEventEx::`scalar deleting destructor'
namespace f4m_1424117b0 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject1424117b0 {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void AS3_RefCountBaseGC_ReleaseInternal(GcObject1424117b0* object);

// The allocator; slot 12 frees an object.
struct Allocator1424117b0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* object);
};
extern Allocator1424117b0* Scaleform_Memory_pGlobalHeap;

struct Object1424117b0 {
    char pad00[0x68];
    uintptr_t gcObject;  // 68 (bit 0 set: tagged, not owned)

    Object1424117b0* fl_gfx_FocusEventEx_scalar_deleting_destructor_2(uint32_t flags);
};
// Base class destructor.
void fl_events_Event_dtor(Object1424117b0* object);

// Scalar deleting destructor: release the held GC object, destroy the base, free when asked.
Object1424117b0* Object1424117b0::fl_gfx_FocusEventEx_scalar_deleting_destructor_2(uint32_t flags)
{
    uintptr_t held = gcObject;
    if (held != 0)
    {
        if (held & 1)
        {
            gcObject = held - 1;
        }
        else
        {
            GcObject1424117b0* object = reinterpret_cast<GcObject1424117b0*>(held);
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(object);
            }
        }
    }
    fl_events_Event_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_1424117b0

// @f4 0x142411810
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusManager::`scalar deleting destructor'
namespace f4m_142411820 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_FocusManager_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411820

// @f4 0x142411880
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::`scalar deleting destructor'
namespace f4m_142411890 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_gfx_FocusManager_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411890

// @f4 0x1424118c0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePad::`scalar deleting destructor'
namespace f4m_1424118d0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_GamePad_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1424118d0

// @f4 0x142411970
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePadAnalogEvent::`scalar deleting destructor'
namespace f4m_142411980 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_GamePadAnalogEvent_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411980

// @f4 0x1424119e0
// Scaleform::GFx::AS3::Classes::fl_gfx::GamePadAnalogEvent::`scalar deleting destructor'
namespace f4m_1424119f0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_gfx_GamePadAnalogEvent_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424119f0

// @f4 0x142411a20
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::GamePadAnalogEvent::`scalar deleting destructor'
namespace f4m_142411a30 {
struct ManagedObject;

struct StorageAllocator
{
    typedef void (*ReleaseStorage)(StorageAllocator* allocator, void* storage);

    const void* const* operations;

    void Free(void* storage)
    {
        const size_t freeSlot = 12;
        reinterpret_cast<ReleaseStorage>(operations[freeSlot])(this, storage);
    }
};

extern StorageAllocator* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(ManagedObject* object);

ManagedObject* fl_gfx_GamePadAnalogEvent_scalar_deleting_destructor_3(ManagedObject* object, uint32_t flags)
{
    InstanceTraits_CTraits_dtor(object);
    const uint32_t releaseStorage = 1;
    if (flags & releaseStorage)
    {
        Scaleform_Memory_pGlobalHeap->Free(object);
    }
    return object;
}
}   // namespace f4m_142411a30

// @f4 0x142411a60
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::`scalar deleting destructor'
namespace f4m_142411a70 {
struct FUN_142411a70_Heap {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Deallocate(void* block);
};

struct FUN_142411a70_Object;

void fl_events_Event_dtor(FUN_142411a70_Object* object);

extern FUN_142411a70_Heap* Scaleform_Memory_pGlobalHeap;

// Scalar deleting destructor: runs the destructor body and frees the object on request.
FUN_142411a70_Object* fl_gfx_GamePadAnalogEvent_scalar_deleting_destructor_4(FUN_142411a70_Object* object, uint32_t flags)
{
    fl_events_Event_dtor(object);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Deallocate(object);
    }
    return object;
}
}   // namespace f4m_142411a70

// @f4 0x142411aa0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMECandidateListStyle::`scalar deleting destructor'
namespace f4m_142411ab0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_IMECandidateListStyle_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411ab0

// @f4 0x142411b10
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMECandidateListStyle::`scalar deleting destructor'
namespace f4m_142411b20 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_142411b20(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411b20

// @f4 0x142411b90
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEventEx::`scalar deleting destructor'
namespace f4m_142411ba0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_IMEEventEx_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411ba0

// @f4 0x142411c00
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEventEx::`scalar deleting destructor'
namespace f4m_142411c10 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_gfx_IMEEventEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411c10

// @f4 0x142411c40
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMEEventEx::`scalar deleting destructor'
namespace f4m_142411c50 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_142411c50(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411c50

// @f4 0x142411cd0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEx::`scalar deleting destructor'
namespace f4m_142411ce0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_IMEEx_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411ce0

// @f4 0x142411d40
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx::`scalar deleting destructor'
namespace f4m_142411d50 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_gfx_IMEEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411d50

// @f4 0x142411d80
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::InteractiveObjectEx::`scalar deleting destructor'
namespace f4m_142411d90 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_InteractiveObjectEx_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411d90

// @f4 0x142411df0
// Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx::`scalar deleting destructor'
namespace f4m_142411e00 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_gfx_InteractiveObjectEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411e00

// @f4 0x142411e30
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::KeyboardEventEx::`scalar deleting destructor'
namespace f4m_142411e40 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_KeyboardEventEx_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411e40

// @f4 0x142411ea0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::KeyboardEventEx::`scalar deleting destructor'
namespace f4m_142411eb0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_142411eb0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411eb0

// @f4 0x142411ee0
// Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx::`scalar deleting destructor'
namespace f4m_142411ef0 {
// Memory allocator interface; only the free entry (slot 12) is used here.
struct MemoryAllocator
{
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void Function05();
    virtual void Function06();
    virtual void Function07();
    virtual void Function08();
    virtual void Function09();
    virtual void Function10();
    virtual void Function11();
    virtual void Free(void* memory);
};

extern MemoryAllocator* Scaleform_Memory_pGlobalHeap;

struct AllocatedObject;

void fl_events_Event_dtor(AllocatedObject* object);

struct AllocatedObject
{
    AllocatedObject* fl_gfx_KeyboardEventEx_scalar_deleting_destructor_2(uint32_t flags);
};

// Deleting destructor: destroys the object and returns its memory to the allocator when asked to.
AllocatedObject* AllocatedObject::fl_gfx_KeyboardEventEx_scalar_deleting_destructor_2(uint32_t flags)
{
    fl_events_Event_dtor(this);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_142411ef0

// @f4 0x142411f20
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseCursorEvent::`scalar deleting destructor'
namespace f4m_142411f30 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_MouseCursorEvent_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411f30

// @f4 0x142411f90
// Scaleform::GFx::AS3::Classes::fl_gfx::MouseCursorEvent::`scalar deleting destructor'
namespace f4m_142411fa0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_gfx_MouseCursorEvent_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411fa0

// @f4 0x142411fd0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseCursorEvent::`scalar deleting destructor'
namespace f4m_142411fe0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_142411fe0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411fe0

// @f4 0x142412060
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseEventEx::`scalar deleting destructor'
namespace f4m_142412070 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_MouseEventEx_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142412070

// @f4 0x1424120d0
// Scaleform::GFx::AS3::Classes::fl_gfx::MouseEventEx::`scalar deleting destructor'
namespace f4m_1424120e0 {
// Heap interface with the release entry at slot 12.
struct Allocator
{
    virtual ~Allocator();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* memory);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

// Object kept on the shared allocator.
struct AllocatedObject
{
    AllocatedObject* fl_gfx_MouseEventEx_scalar_deleting_destructor_2(uint32_t flags);
};

void AS3_Class_dtor(AllocatedObject* object);

// Deleting destructor: runs the destructor and returns the memory to the allocator when asked to.
AllocatedObject* AllocatedObject::fl_gfx_MouseEventEx_scalar_deleting_destructor_2(uint32_t flags)
{
    AS3_Class_dtor(this);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_1424120e0

// @f4 0x142412110
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx::`scalar deleting destructor'
namespace f4m_142412120 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_142412120(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142412120

// @f4 0x142412150
// Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx::`scalar deleting destructor'
namespace f4m_142412160 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject142412160 {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void AS3_RefCountBaseGC_ReleaseInternal(GcObject142412160* object);

// The allocator; slot 12 frees an object.
struct Allocator142412160 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* object);
};
extern Allocator142412160* Scaleform_Memory_pGlobalHeap;

struct Object142412160 {
    char pad00[0x68];
    uintptr_t gcObject;  // 68 (bit 0 set: tagged, not owned)

    Object142412160* fl_gfx_MouseEventEx_scalar_deleting_destructor_3(uint32_t flags);
};
// Base class destructor.
void fl_events_Event_dtor(Object142412160* object);

// Scalar deleting destructor: release the held GC object, destroy the base, free when asked.
Object142412160* Object142412160::fl_gfx_MouseEventEx_scalar_deleting_destructor_3(uint32_t flags)
{
    uintptr_t held = gcObject;
    if (held != 0)
    {
        if (held & 1)
        {
            gcObject = held - 1;
        }
        else
        {
            GcObject142412160* object = reinterpret_cast<GcObject142412160*>(held);
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(object);
            }
        }
    }
    fl_events_Event_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_142412160

// @f4 0x1424121c0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::SystemEx::`scalar deleting destructor'
namespace f4m_1424121d0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_SystemEx_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1424121d0

// @f4 0x142412230
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::`scalar deleting destructor'
namespace f4m_142412240 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_gfx_SystemEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142412240

// @f4 0x142412270
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextEventEx::`scalar deleting destructor'
namespace f4m_142412280 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_TextEventEx_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142412280

// @f4 0x1424122e0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextEventEx::`scalar deleting destructor'
namespace f4m_1424122f0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_gfx_TextEventEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424122f0

// @f4 0x142412320
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::TextEventEx::`scalar deleting destructor'
namespace f4m_142412330 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_142412330(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142412330

// @f4 0x142412360
// Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx::`scalar deleting destructor'
namespace f4m_142412370 {
// fl_gfx_TextEventEx_scalar_deleting_destructor_3: scalar deleting destructor for a class that owns a
// reference-counted Scaleform string at +0x60.
// src: PDB 1.10.155 (GFx_ASStringNode_ReleaseNode = Scaleform::GFx::ASStringNode::ReleaseNode)

struct ASStringNode {
    uint8_t gap_00[0x18];
    int32_t refCount;      // +0x18
};

struct StringHolder {
    uint8_t gap_00[0x60];
    ASStringNode* node;    // +0x60
};

// Virtual heap interface: Free is entry 12 (byte offset 0x60).
class MemoryHeap {
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;          // Memory::GetGlobalHeap::heap
extern void GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern void fl_events_Event_dtor(StringHolder* object);

void* fl_gfx_TextEventEx_scalar_deleting_destructor_3(StringHolder* object, uint32_t flags)
{
    ASStringNode* node = object->node;
    if (--node->refCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
    fl_events_Event_dtor(object);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142412370

// @f4 0x1424123b0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextFieldEx::`scalar deleting destructor'
namespace f4m_1424123c0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_gfx_TextFieldEx_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1424123c0

// @f4 0x142412420
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::`scalar deleting destructor'
namespace f4m_142412430 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_gfx_TextFieldEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142412430

// @f4 0x142413cc0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::codeGet   as3_obj_gfx_gamepadanalogevent.cpp:65
namespace f4m_142413cd0 {
// Same code as 0x1422cfb80 (matched). Original name unknown.

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class Object {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

namespace fl_vec {

template <typename T>
class VectorBase {
public:
    T* Data;
    unsigned Count;
    unsigned Capacity;
    void* unk50;
    void* unk58;
    unsigned long Length;
    unsigned long unk64;
    unsigned long unk68;
    unsigned long unk6c;
    void* unk70;
};

class Vector_uint : public Object {
public:
    VectorBase<unsigned long> V;
    void fl_gfx_GamePadAnalogEvent_codeGet(unsigned long& result);
};

void Vector_uint::fl_gfx_GamePadAnalogEvent_codeGet(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace f4m_142413cd0

// @f4 0x142413cd0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::codeSet   as3_obj_gfx_gamepadanalogevent.cpp:73
namespace f4m_142413ce0 {
struct Record_142413ce0
{
    unsigned char unknown[0x60];
    unsigned value;
};

void fl_gfx_GamePadAnalogEvent_codeSet(Record_142413ce0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142413ce0

// @f4 0x142413ce0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::controllerIdxGet   as3_obj_gfx_gamepadanalogevent.cpp:82
namespace f4m_142413cf0 {
struct Record_142413cf0
{
    unsigned char unknown[0x64];
    unsigned value;
};

void fl_gfx_GamePadAnalogEvent_controllerIdxGet(const Record_142413cf0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_142413cf0

// @f4 0x142413cf0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::controllerIdxSet   as3_obj_gfx_gamepadanalogevent.cpp:90
namespace f4m_142413d00 {
struct Record_142413d00
{
    unsigned char unknown[0x64];
    unsigned value;
};

void fl_gfx_GamePadAnalogEvent_controllerIdxSet(Record_142413d00* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142413d00

// @f4 0x142413d60
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::disableBatching   as3_obj_gfx_displayobjectex.cpp:40
namespace f4m_142413d70 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    void DisableBatching(bool disable);
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class DisplayObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class DisplayObjectEx
{
public:
    void disableBatching(const Value& result, Instances::fl_display::DisplayObject* object, bool disable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "disableBatching" (method of the ActionScript class DisplayObjectEx)
void DisplayObjectEx::disableBatching(const Value& result, Instances::fl_display::DisplayObject* object, bool disable)
{
    if (object)
        object->pDispObj->DisableBatching(disable);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413d70

// @f4 0x1424150d0
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::getRendererFloat   as3_obj_gfx_displayobjectex.cpp:99
namespace f4m_1424150e0 {
// The object holding the value source.  src: reasoned name
struct Object
{
    uint8_t pad000[0x60];
    void*   field60;   // +0x60
};

// Returns the value as a float.  src: reasoned name
extern "C" float GFx_DisplayObjectBase_GetRendererFloat(void* p);

// Reads the value and stores it as a double.  src: reasoned name
void fl_gfx_DisplayObjectEx_getRendererFloat(void* unused, double* out, Object* obj)
{
    if (obj == NULL)
        return;
    *out = (double)GFx_DisplayObjectBase_GetRendererFloat(obj->field60);
}
}   // namespace f4m_1424150e0

// @f4 0x142415540
// Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx::getTopmostLevel   as3_obj_gfx_interactiveobjectex.cpp:78
namespace f4m_142415550 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void getTopmostLevel(bool& result, Instances::fl_display::InteractiveObject* object);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "getTopmostLevel" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::getTopmostLevel(bool& result, Instances::fl_display::InteractiveObject* object)
{
    if (object && object->pDispObj && object->pDispObj->IsInteractiveObject())
        result = object->pDispObj->IsTopmostLevelFlagSet();
    else
        result = false;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142415550

// @f4 0x142415730
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::isBatchingDisabled   as3_obj_gfx_displayobjectex.cpp:51
namespace f4m_142415740 {
// The object reached through the extra field.
struct Holder
{
    unsigned char pad60[0x60];
    void* value;              // 0x60
};

extern "C" uint8_t GFx_DisplayObjectBase_IsBatchingDisabled(void* value);

// Writes the holder's value byte into the output slot when a holder is present.
extern "C" void fl_gfx_DisplayObjectEx_isBatchingDisabled(void* unused, uint8_t* out, Holder* holder)
{
    if (holder != 0)
        *out = GFx_DisplayObjectBase_IsBatchingDisabled(holder->value);
}
}   // namespace f4m_142415740

// @f4 0x142415750
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::isScaleformGet   as3_obj_gfx_extensions.cpp:234
namespace f4m_142415760 {
void fl_gfx_Extensions_isScaleformGet(void*, unsigned char* result)
{
    *result = 1;
}
}   // namespace f4m_142415760

// @f4 0x142416470
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::setRendererFloat   as3_obj_gfx_displayobjectex.cpp:88
namespace f4m_142416480 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    void SetRendererFloat(float number);
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class DisplayObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class DisplayObjectEx
{
public:
    void setRendererFloat(const Value& result, Instances::fl_display::DisplayObject* object, double number);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "setRendererFloat" (method of the ActionScript class DisplayObjectEx)
void DisplayObjectEx::setRendererFloat(const Value& result, Instances::fl_display::DisplayObject* object, double number)
{
    if (object)
        object->pDispObj->SetRendererFloat(static_cast<float>(number));
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142416480

// @f4 0x142416b70
// Scaleform::GFx::AS3::Classes::fl_gfx::GamePad::supportsAnalogEvents   as3_obj_gfx_gamepad.cpp:68
namespace f4m_142416b80 {
void fl_gfx_GamePad_supportsAnalogEvents(void*, unsigned char* result)
{
    *result = 1;
}
}   // namespace f4m_142416b80

// @f4 0x1424173a0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::xvalueGet   as3_obj_gfx_gamepadanalogevent.cpp:99
namespace f4m_1424173b0 {
struct Record_1424173b0
{
    unsigned char unknown[0x68];
    unsigned __int64 value;
};

void fl_gfx_GamePadAnalogEvent_xvalueGet(const Record_1424173b0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1424173b0

// @f4 0x1424173b0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::xvalueSet   as3_obj_gfx_gamepadanalogevent.cpp:107
namespace f4m_1424173c0 {
struct Record_1424173c0
{
    unsigned char unknown[0x68];
    double value;
};

void fl_gfx_GamePadAnalogEvent_xvalueSet(Record_1424173c0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1424173c0

// @f4 0x1424173c0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::yvalueGet   as3_obj_gfx_gamepadanalogevent.cpp:116
namespace f4m_1424173d0 {
struct Record_1424173d0
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
};

void fl_gfx_GamePadAnalogEvent_yvalueGet(const Record_1424173d0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1424173d0

// @f4 0x1424173d0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::yvalueSet   as3_obj_gfx_gamepadanalogevent.cpp:124
namespace f4m_1424173e0 {
struct Record_1424173e0
{
    unsigned char unknown[0x70];
    double value;
};

void fl_gfx_GamePadAnalogEvent_yvalueSet(Record_1424173e0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1424173e0
