#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x142216560
// Scaleform::GFx::AS3::ClassTraits::fl_events::AccelerometerEvent::AccelerometerEvent   as3_obj_events_accelerometerevent.cpp:238
namespace f4m_142216570 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142ed0b30;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_events_AccelerometerEvent_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142ed0b30;
    return object;
}
}   // namespace f4m_142216570

// @f4 0x142216590
// Scaleform::GFx::AS3::Classes::fl_events::AccelerometerEvent::AccelerometerEvent   as3_obj_events_accelerometerevent.cpp:219
namespace f4m_1422165a0 {
extern uint8_t DAT_142ed0b90[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_AccelerometerEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed0b90);
  argument1[10] = (uint64_t)"update";
  return argument1;
}
}   // namespace f4m_1422165a0

// @f4 0x142216690
// Scaleform::GFx::AS3::Classes::fl_events::ActivityEvent::ActivityEvent   as3_obj_events_activityevent.cpp:56
namespace f4m_1422166a0 {
extern uint8_t DAT_142ed0f10[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_ActivityEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed0f10);
  argument1[10] = (uint64_t)"activity";
  return argument1;
}
}   // namespace f4m_1422166a0

// @f4 0x1422166f0
// Scaleform::GFx::AS3::Classes::fl_events::AppLifecycleEvent::AppLifecycleEvent   as3_obj_events_applifecycleevent.cpp:167
namespace f4m_142216700 {
extern uint8_t DAT_142ed4b10[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_AppLifecycleEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed4b10);
  argument1[10] = (uint64_t)"onPause";
  argument1[0xb] = (uint64_t)"onResume";
  return argument1;
}
}   // namespace f4m_142216700

// @f4 0x142216850
// Scaleform::GFx::AS3::Classes::fl_events::AsyncErrorEvent::AsyncErrorEvent   as3_obj_events_asyncerrorevent.cpp:93
namespace f4m_142216860 {
extern uint8_t DAT_142ed1670[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_AsyncErrorEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1670);
  argument1[10] = (uint64_t)"asyncError";
  return argument1;
}
}   // namespace f4m_142216860

// @f4 0x1422168b0
// Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent::AsyncErrorEvent   as3_obj_events_asyncerrorevent.cpp:38
namespace f4m_1422168c0 {
extern uint8_t DAT_142ed14d0[];
extern void fl_events_TextEvent_ctor(void);

uint64_t * fl_events_AsyncErrorEvent_ctor_4(uint64_t *argument1)
{
  fl_events_TextEvent_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed14d0);
  argument1[0xe] = 0;
  return argument1;
}
}   // namespace f4m_1422168c0

// @f4 0x142216920
// Scaleform::GFx::AS3::Classes::fl_events::ContextMenuEvent::ContextMenuEvent   as3_obj_events_contextmenuevent.cpp:62
namespace f4m_142216930 {
extern uint8_t DAT_142ed17b0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_ContextMenuEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed17b0);
  argument1[10] = (uint64_t)"menuItemSelect";
  argument1[0xb] = (uint64_t)"menuSelect";
  return argument1;
}
}   // namespace f4m_142216930

// @f4 0x142216990
// Scaleform::GFx::AS3::Classes::fl_events::DataEvent::DataEvent   as3_obj_events_dataevent.cpp:57
namespace f4m_1422169a0 {
extern uint8_t DAT_142dcedf8[];
extern uint8_t DAT_142ed1900[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_DataEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1900);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142dcedf8);
  argument1[0xb] = (uint64_t)"uploadCompleteData";
  return argument1;
}
}   // namespace f4m_1422169a0

// @f4 0x142216a00
// Scaleform::GFx::AS3::Classes::fl_events::ErrorEvent::ErrorEvent   as3_obj_events_errorevent.cpp:150
namespace f4m_142216a10 {
extern uint8_t DAT_142ed1400[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_ErrorEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1400);
  argument1[10] = (uint64_t)"error";
  return argument1;
}
}   // namespace f4m_142216a10

// @f4 0x142216a60
// Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent::ErrorEvent   as3_obj_events_errorevent.cpp:45
namespace f4m_142216a70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1260[];
void fl_events_TextEvent_ctor(void*);

void* fl_events_ErrorEvent_ctor_4(Object* apArg1)
{
    fl_events_TextEvent_ctor(apArg1);
    apArg1->m0 = DAT_142ed1260;
    return apArg1;
}
}   // namespace f4m_142216a70

// @f4 0x142216a90
// Scaleform::GFx::AS3::ClassTraits::fl_events::Event::Event   as3_obj_events_event.cpp:498
namespace f4m_142216aa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed08c0[];
void fl_Object_ctor(void*);

void* fl_events_Event_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed08c0;
    return apArg1;
}
}   // namespace f4m_142216aa0

// @f4 0x142216cf0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::Event::Event   as3_obj_events_event.cpp:384
namespace f4m_142216d00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed0840[];
void fl_Object_ctor_2(void*);

void* fl_events_Event_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed0840;
    return apArg1;
}
}   // namespace f4m_142216d00

// @f4 0x142216d80
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher::EventDispatcher   as3_obj_events_eventdispatcher.cpp:1620
namespace f4m_142216d90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed0d80[];
void fl_Object_ctor(void*);

void* fl_events_EventDispatcher_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed0d80;
    return apArg1;
}
}   // namespace f4m_142216d90

// @f4 0x142216db0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::EventDispatcher   as3_obj_events_eventdispatcher.cpp:1189
namespace f4m_142216dc0 {
// src: PC_PDB_2019 0x142216dc0
extern "C" uint8_t DAT_142ed0de0[];
extern "C" void* AS3_Class_ctor(void* self, void* t);
struct Class { void* vtable; uint8_t pad[0x48]; void* traits1; void* traits2; };
void* fl_events_EventDispatcher_ctor_2(Class* self, void* t)
{
    AS3_Class_ctor(self, t);
    self->vtable = DAT_142ed0de0;
    self->traits1 = nullptr;
    self->traits2 = nullptr;
    return self;
}
}   // namespace f4m_142216dc0

// @f4 0x142216de0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher::EventDispatcher   as3_obj_events_eventdispatcher.cpp:1169
namespace f4m_142216df0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed0d00[];
void fl_Object_ctor_2(void*);

void* fl_events_EventDispatcher_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed0d00;
    return apArg1;
}
}   // namespace f4m_142216df0

// @f4 0x142216e70
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventPhase::EventPhase   as3_obj_events_eventphase.cpp:59
namespace f4m_142216e80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3920[];
void fl_Object_ctor(void*);

void* fl_events_EventPhase_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed3920;
    return apArg1;
}
}   // namespace f4m_142216e80

// @f4 0x142216ea0
// Scaleform::GFx::AS3::Classes::fl_events::EventPhase::EventPhase   as3_obj_events_eventphase.cpp:38
namespace f4m_142216eb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
};

extern unsigned char DAT_142ed3980[];
void AS3_Class_ctor(void*);

void* fl_events_EventPhase_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ed3980;
    apArg1->m50 = 2;
    apArg1->m54 = 3;
    apArg1->m58 = 1;
    return apArg1;
}
}   // namespace f4m_142216eb0

// @f4 0x142216ee0
// Scaleform::GFx::AS3::ClassTraits::fl_events::FocusEvent::FocusEvent   as3_obj_events_focusevent.cpp:291
namespace f4m_142216ef0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2d90[];
void fl_Object_ctor(void*);

void* fl_events_FocusEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed2d90;
    return apArg1;
}
}   // namespace f4m_142216ef0

// @f4 0x142216f10
// Scaleform::GFx::AS3::Classes::fl_events::FocusEvent::FocusEvent   as3_obj_events_focusevent.cpp:269
namespace f4m_142216f20 {
extern uint8_t DAT_142ed2df0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_FocusEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2df0);
  argument1[10] = (uint64_t)"focusIn";
  argument1[0xb] = (uint64_t)"focusOut";
  argument1[0xc] = (uint64_t)"keyFocusChange";
  argument1[0xd] = (uint64_t)"mouseFocusChange";
  return argument1;
}
}   // namespace f4m_142216f20

// @f4 0x142216f60
// Scaleform::GFx::AS3::InstanceTraits::fl_events::FocusEvent::FocusEvent   as3_obj_events_focusevent.cpp:245
namespace f4m_142216f70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2d10[];
void fl_Object_ctor_2(void*);

void* fl_events_FocusEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed2d10;
    return apArg1;
}
}   // namespace f4m_142216f70

// @f4 0x142217030
// Scaleform::GFx::AS3::Classes::fl_events::FullScreenEvent::FullScreenEvent   as3_obj_events_fullscreenevent.cpp:54
namespace f4m_142217040 {
extern uint8_t DAT_142ed3b30[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_FullScreenEvent_ctor(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3b30);
  argument1[10] = (uint64_t)"fullScreen";
  return argument1;
}
}   // namespace f4m_142217040

// @f4 0x142217060
// Scaleform::GFx::AS3::ClassTraits::fl_events::GeolocationEvent::GeolocationEvent   as3_obj_events_geolocationevent.cpp:333
namespace f4m_142217070 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3750[];
void fl_Object_ctor(void*);

void* fl_events_GeolocationEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed3750;
    return apArg1;
}
}   // namespace f4m_142217070

// @f4 0x142217090
// Scaleform::GFx::AS3::Classes::fl_events::GeolocationEvent::GeolocationEvent   as3_obj_events_geolocationevent.cpp:314
namespace f4m_1422170a0 {
extern uint8_t DAT_142ed37b0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_GeolocationEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed37b0);
  argument1[10] = (uint64_t)"update";
  return argument1;
}
}   // namespace f4m_1422170a0

// @f4 0x1422170c0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::GeolocationEvent::GeolocationEvent   as3_obj_events_geolocationevent.cpp:293
namespace f4m_1422170d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed36d0[];
void fl_Object_ctor_2(void*);

void* fl_events_GeolocationEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed36d0;
    return apArg1;
}
}   // namespace f4m_1422170d0

// @f4 0x142217160
// Scaleform::GFx::AS3::ClassTraits::fl_events::GestureEvent::GestureEvent   as3_obj_events_gestureevent.cpp:478
namespace f4m_142217170 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2160[];
void fl_Object_ctor(void*);

void* fl_events_GestureEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed2160;
    return apArg1;
}
}   // namespace f4m_142217170

// @f4 0x142217190
// Scaleform::GFx::AS3::Classes::fl_events::GestureEvent::GestureEvent   as3_obj_events_gestureevent.cpp:459
namespace f4m_1422171a0 {
extern uint8_t DAT_142ed21c0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_GestureEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed21c0);
  argument1[10] = (uint64_t)"gestureTwoFingerTap";
  return argument1;
}
}   // namespace f4m_1422171a0

// @f4 0x1422171c0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::GestureEvent::GestureEvent   as3_obj_events_gestureevent.cpp:438
namespace f4m_1422171d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed20e0[];
void fl_Object_ctor_2(void*);

void* fl_events_GestureEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed20e0;
    return apArg1;
}
}   // namespace f4m_1422171d0

// @f4 0x142217280
// Scaleform::GFx::AS3::ClassTraits::fl_events::GesturePhase::GesturePhase   as3_obj_events_gesturephase.cpp:61
namespace f4m_142217290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4840[];
void fl_Object_ctor(void*);

void* fl_events_GesturePhase_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed4840;
    return apArg1;
}
}   // namespace f4m_142217290

// @f4 0x1422172b0
// Scaleform::GFx::AS3::Classes::fl_events::GesturePhase::GesturePhase   as3_obj_events_gesturephase.cpp:39
namespace f4m_1422172c0 {
extern uint8_t DAT_142c9c95c[];
extern uint8_t DAT_142d8f0bc[];
extern uint8_t DAT_142ed48a0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_GesturePhase_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed48a0);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142c9c95c);
  argument1[0xb] = (uint64_t)"begin";
  argument1[0xc] = reinterpret_cast<uint64_t>(DAT_142d8f0bc);
  argument1[0xd] = (uint64_t)"update";
  return argument1;
}
}   // namespace f4m_1422172c0

// @f4 0x142217330
// Scaleform::GFx::AS3::Classes::fl_events::HTTPStatusEvent::HTTPStatusEvent   as3_obj_events_httpstatusevent.cpp:64
namespace f4m_142217340 {
extern uint8_t DAT_142ed3c80[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_HTTPStatusEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3c80);
  argument1[10] = (uint64_t)"httpResponseStatus";
  argument1[0xb] = (uint64_t)"httpStatus";
  return argument1;
}
}   // namespace f4m_142217340

// @f4 0x142217370
// Scaleform::GFx::AS3::ClassTraits::fl_events::IEventDispatcher::IEventDispatcher   as3_obj_events_ieventdispatcher.cpp:60
namespace f4m_142217380 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3d70[];
void fl_Object_ctor(void*);

void* fl_events_IEventDispatcher_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed3d70;
    return apArg1;
}
}   // namespace f4m_142217380

// @f4 0x1422173d0
// Scaleform::GFx::AS3::Classes::fl_events::IMEEvent::IMEEvent   as3_obj_events_imeevent.cpp:110
namespace f4m_1422173e0 {
extern uint8_t DAT_142ed3f70[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_IMEEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3f70);
  argument1[10] = (uint64_t)"imeComposition";
  return argument1;
}
}   // namespace f4m_1422173e0

// @f4 0x142217430
// Scaleform::GFx::AS3::Instances::fl_events::IMEEvent::IMEEvent   as3_obj_events_imeevent.cpp:42
namespace f4m_142217440 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3dd0[];
void fl_events_TextEvent_ctor(void*);

void* fl_events_IMEEvent_ctor_4(Object* apArg1)
{
    fl_events_TextEvent_ctor(apArg1);
    apArg1->m0 = DAT_142ed3dd0;
    return apArg1;
}
}   // namespace f4m_142217440

// @f4 0x142217490
// Scaleform::GFx::AS3::Classes::fl_events::IOErrorEvent::IOErrorEvent   as3_obj_events_ioerrorevent.cpp:166
namespace f4m_1422174a0 {
extern uint8_t DAT_142ed3060[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_IOErrorEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3060);
  argument1[10] = (uint64_t)"ioError";
  return argument1;
}
}   // namespace f4m_1422174a0

// @f4 0x142217540
// Scaleform::GFx::AS3::ClassTraits::fl_events::KeyboardEvent::KeyboardEvent   as3_obj_events_keyboardevent.cpp:360
namespace f4m_142217550 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed28b0[];
void fl_Object_ctor(void*);

void* fl_events_KeyboardEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed28b0;
    return apArg1;
}
}   // namespace f4m_142217550

// @f4 0x142217570
// Scaleform::GFx::AS3::Classes::fl_events::KeyboardEvent::KeyboardEvent   as3_obj_events_keyboardevent.cpp:340
namespace f4m_142217580 {
extern uint8_t DAT_142ed2910[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_KeyboardEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2910);
  argument1[10] = (uint64_t)"keyDown";
  argument1[0xb] = (uint64_t)"keyUp";
  return argument1;
}
}   // namespace f4m_142217580

// @f4 0x1422175b0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::KeyboardEvent::KeyboardEvent   as3_obj_events_keyboardevent.cpp:318
namespace f4m_1422175c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2830[];
void fl_Object_ctor_2(void*);

void* fl_events_KeyboardEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed2830;
    return apArg1;
}
}   // namespace f4m_1422175c0

// @f4 0x142217740
// Scaleform::GFx::AS3::ClassTraits::fl_events::MouseEvent::MouseEvent   as3_obj_events_mouseevent.cpp:593
namespace f4m_142217750 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1c80[];
void fl_Object_ctor(void*);

void* fl_events_MouseEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed1c80;
    return apArg1;
}
}   // namespace f4m_142217750

// @f4 0x142217870
// Scaleform::GFx::AS3::InstanceTraits::fl_events::MouseEvent::MouseEvent   as3_obj_events_mouseevent.cpp:521
namespace f4m_142217880 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1c00[];
void fl_Object_ctor_2(void*);

void* fl_events_MouseEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed1c00;
    return apArg1;
}
}   // namespace f4m_142217880

// @f4 0x142217960
// Scaleform::GFx::AS3::Classes::fl_events::NetStatusEvent::NetStatusEvent   as3_obj_events_netstatusevent.cpp:183
namespace f4m_142217970 {
extern uint8_t DAT_142ed32d0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_NetStatusEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed32d0);
  argument1[10] = (uint64_t)"netStatus";
  return argument1;
}
}   // namespace f4m_142217970

// @f4 0x142217a80
// Scaleform::GFx::AS3::ClassTraits::fl_events::PressAndTapGestureEvent::PressAndTapGestureEvent   as3_obj_events_pressandtapgestureevent.cpp:319
namespace f4m_142217a90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2640[];
void fl_Object_ctor(void*);

void* fl_events_PressAndTapGestureEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed2640;
    return apArg1;
}
}   // namespace f4m_142217a90

// @f4 0x142217ab0
// Scaleform::GFx::AS3::Classes::fl_events::PressAndTapGestureEvent::PressAndTapGestureEvent   as3_obj_events_pressandtapgestureevent.cpp:300
namespace f4m_142217ac0 {
extern uint8_t DAT_142ed26a0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_PressAndTapGestureEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed26a0);
  argument1[10] = (uint64_t)"gesturePressAndTap";
  return argument1;
}
}   // namespace f4m_142217ac0

// @f4 0x142217ae0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::PressAndTapGestureEvent::PressAndTapGestureEvent   as3_obj_events_pressandtapgestureevent.cpp:279
namespace f4m_142217af0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed25c0[];
void fl_Object_ctor_2(void*);

void* fl_events_PressAndTapGestureEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed25c0;
    return apArg1;
}
}   // namespace f4m_142217af0

// @f4 0x142217b90
// Scaleform::GFx::AS3::Classes::fl_events::ProgressEvent::ProgressEvent   as3_obj_events_progressevent.cpp:182
namespace f4m_142217ba0 {
extern uint8_t DAT_142ed2b80[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_ProgressEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2b80);
  argument1[10] = (uint64_t)"progress";
  argument1[0xb] = (uint64_t)"socketData";
  return argument1;
}
}   // namespace f4m_142217ba0

// @f4 0x142217ca0
// Scaleform::GFx::AS3::Classes::fl_events::SecurityErrorEvent::SecurityErrorEvent   as3_obj_events_securityerrorevent.cpp:52
namespace f4m_142217cb0 {
extern uint8_t DAT_142ed41f0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_SecurityErrorEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed41f0);
  argument1[10] = (uint64_t)"securityError";
  return argument1;
}
}   // namespace f4m_142217cb0

// @f4 0x142217cd0
// Scaleform::GFx::AS3::ClassTraits::fl_events::StageOrientation::StageOrientation   as3_obj_events_stageorientation.cpp:63
namespace f4m_142217ce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4e90[];
void fl_Object_ctor(void*);

void* fl_events_StageOrientation_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed4e90;
    return apArg1;
}
}   // namespace f4m_142217ce0

// @f4 0x142217d00
// Scaleform::GFx::AS3::Classes::fl_events::StageOrientation::StageOrientation   as3_obj_events_stageorientation.cpp:40
namespace f4m_142217d10 {
extern uint8_t DAT_142ed4ef0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_StageOrientation_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed4ef0);
  argument1[10] = (uint64_t)"default";
  argument1[0xb] = (uint64_t)"rotatedLeft";
  argument1[0xc] = (uint64_t)"rotatedRight";
  argument1[0xd] = (uint64_t)"unknown";
  argument1[0xe] = (uint64_t)"upsideDown";
  return argument1;
}
}   // namespace f4m_142217d10

// @f4 0x142217d90
// Scaleform::GFx::AS3::Classes::fl_events::StageOrientationEvent::StageOrientationEvent   as3_obj_events_stageorientationevent.cpp:190
namespace f4m_142217da0 {
extern uint8_t DAT_142ed4d90[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_StageOrientationEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed4d90);
  argument1[10] = (uint64_t)"orientationChange";
  argument1[0xb] = (uint64_t)"orientationChanging";
  return argument1;
}
}   // namespace f4m_142217da0

// @f4 0x142217f30
// Scaleform::GFx::AS3::Classes::fl_events::StatusEvent::StatusEvent   as3_obj_events_statusevent.cpp:202
namespace f4m_142217f40 {
extern uint8_t DAT_142ed3540[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_StatusEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3540);
  argument1[10] = (uint64_t)"status";
  return argument1;
}
}   // namespace f4m_142217f40

// @f4 0x142218070
// Scaleform::GFx::AS3::Classes::fl_events::SyncEvent::SyncEvent   as3_obj_events_syncevent.cpp:57
namespace f4m_142218080 {
extern uint8_t DAT_142ed4330[];
extern uint8_t DAT_142ed43f8[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_SyncEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed4330);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142ed43f8);
  return argument1;
}
}   // namespace f4m_142218080

// @f4 0x1422180d0
// Scaleform::GFx::AS3::Classes::fl_events::TextEvent::TextEvent   as3_obj_events_textevent.cpp:166
namespace f4m_1422180e0 {
extern uint8_t DAT_142cadf98[];
extern uint8_t DAT_142ed1190[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_TextEvent_ctor_3(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1190);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142cadf98);
  argument1[0xb] = (uint64_t)"textInput";
  return argument1;
}
}   // namespace f4m_1422180e0

// @f4 0x142218200
// Scaleform::GFx::AS3::Classes::fl_events::TimerEvent::TimerEvent   as3_obj_events_timerevent.cpp:129
namespace f4m_142218210 {
extern uint8_t DAT_142ed45a0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_TimerEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed45a0);
  argument1[10] = (uint64_t)"timer";
  argument1[0xb] = (uint64_t)"timerComplete";
  return argument1;
}
}   // namespace f4m_142218210

// @f4 0x1422182e0
// Scaleform::GFx::AS3::ClassTraits::fl_events::TouchEvent::TouchEvent   as3_obj_events_touchevent.cpp:675
namespace f4m_1422182f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1ef0[];
void fl_Object_ctor(void*);

void* fl_events_TouchEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed1ef0;
    return apArg1;
}
}   // namespace f4m_1422182f0

// @f4 0x142218310
// Scaleform::GFx::AS3::Classes::fl_events::TouchEvent::TouchEvent   as3_obj_events_touchevent.cpp:649
namespace f4m_142218320 {
extern uint8_t DAT_142ed1f50[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_TouchEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1f50);
  argument1[10] = (uint64_t)"touchBegin";
  argument1[0xb] = (uint64_t)"touchEnd";
  argument1[0xc] = (uint64_t)"touchMove";
  argument1[0xd] = (uint64_t)"touchOut";
  argument1[0xe] = (uint64_t)"touchOver";
  argument1[0xf] = (uint64_t)"touchRollOut";
  argument1[0x10] = (uint64_t)"touchRollOver";
  argument1[0x11] = (uint64_t)"touchTap";
  return argument1;
}
}   // namespace f4m_142218320

// @f4 0x142218390
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TouchEvent::TouchEvent   as3_obj_events_touchevent.cpp:621
namespace f4m_1422183a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1e70[];
void fl_Object_ctor_2(void*);

void* fl_events_TouchEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed1e70;
    return apArg1;
}
}   // namespace f4m_1422183a0

// @f4 0x142218470
// Scaleform::GFx::AS3::ClassTraits::fl_events::TransformGestureEvent::TransformGestureEvent   as3_obj_events_transformgestureevent.cpp:402
namespace f4m_142218480 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed23d0[];
void fl_Object_ctor(void*);

void* fl_events_TransformGestureEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed23d0;
    return apArg1;
}
}   // namespace f4m_142218480

// @f4 0x1422184a0
// Scaleform::GFx::AS3::Classes::fl_events::TransformGestureEvent::TransformGestureEvent   as3_obj_events_transformgestureevent.cpp:380
namespace f4m_1422184b0 {
extern uint8_t DAT_142ed2430[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_TransformGestureEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2430);
  argument1[10] = (uint64_t)"gesturePan";
  argument1[0xb] = (uint64_t)"gestureRotate";
  argument1[0xc] = (uint64_t)"gestureSwipe";
  argument1[0xd] = (uint64_t)"gestureZoom";
  return argument1;
}
}   // namespace f4m_1422184b0

// @f4 0x1422184f0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TransformGestureEvent::TransformGestureEvent   as3_obj_events_transformgestureevent.cpp:356
namespace f4m_142218500 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2350[];
void fl_Object_ctor_2(void*);

void* fl_events_TransformGestureEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed2350;
    return apArg1;
}
}   // namespace f4m_142218500

// @f4 0x142218b80
// Scaleform::GFx::AS3::ClassTraits::fl_events::AccelerometerEvent::~AccelerometerEvent
namespace f4m_142218b90 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218b90 : public Traits {
    virtual ~TraitsSub_142218b90();
};

TraitsSub_142218b90::~TraitsSub_142218b90() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218b90

// @f4 0x142218dd0
// Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent::~AsyncErrorEvent   as3_obj_events_asyncerrorevent.cpp:46
namespace f4m_142218de0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    Object3* m60; // +0x60
    uint8_t pad68[0x8];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char DAT_142ed14d0[];
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void GFx_ASStringNode_ReleaseNode(void*);
void fl_events_Event_dtor(void*);

void fl_events_AsyncErrorEvent_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ed14d0;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    void* value4 = apArg1->m60;
    if (--apArg1->m60->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value4);
    }
    fl_events_Event_dtor(apArg1);
}
}   // namespace f4m_142218de0

// @f4 0x142218f90
// Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent::~ErrorEvent
namespace f4m_142218fa0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ErrorEvent;
struct Object2;

struct ErrorEvent
{
    ~ErrorEvent();
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void GFx_ASStringNode_ReleaseNode(void*);
void fl_events_Event_dtor(void*);

// src: PC_PDB_2019 0x142218fa0
ErrorEvent::~ErrorEvent()
{
    void* value = this->m60;
    if (--this->m60->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value);
    }
    fl_events_Event_dtor(this);
}
}   // namespace f4m_142218fa0

// @f4 0x142218fc0
// Scaleform::GFx::AS3::ClassTraits::fl_events::Event::~Event
namespace f4m_142218fd0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218fd0 : public Traits {
    virtual ~TraitsSub_142218fd0();
};

TraitsSub_142218fd0::~TraitsSub_142218fd0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218fd0

// @f4 0x142219040
// Scaleform::GFx::AS3::Instances::fl_events::Event::~Event   as3_obj_events_event.cpp:230
namespace f4m_142219050 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object4* m40; // +0x40
    Object3* m48; // +0x48
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char DAT_142ed0780[];
void AS3_Instance_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void GFx_ASStringNode_ReleaseNode(void*);

void fl_events_Event_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ed0780;
    if (apArg1->m50 != 0)
    {
        if ((((unsigned __int64)apArg1->m50) & 1) != 0)
        {
            apArg1->m50 = (Object2*)((uint8_t*)apArg1->m50 - 1);
        }
        else
        {
            if ((apArg1->m50->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m50;
                apArg1->m50->m20 = apArg1->m50->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object3*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value5 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value5);
            }
        }
    }
    void* value7 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value7);
    }
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_142219050

// @f4 0x1422190d0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::~EventDispatcher
namespace f4m_1422190e0 {
struct RefCounted_1422190e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;          
    uint32_t unk24;
};

struct Holder_1422190e0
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
    void* ptr50;                
    void* ptr58;                
};

void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_1422190e0* object);
void AS3_Class_dtor(Holder_1422190e0* holder);

static inline void Release_1422190e0(void** slot, RefCounted_1422190e0* object)
{
    if ((reinterpret_cast<uintptr_t>(object) & 1) != 0)
    {
        *slot = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(object) - 1);
    }
    else
    {
        uint32_t count = object->refCount;
        if ((count & 0x3fffff) != 0)
        {
            object->refCount = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}

void fl_events_EventDispatcher_dtor(Holder_1422190e0* holder)
{
    RefCounted_1422190e0* first = static_cast<RefCounted_1422190e0*>(holder->ptr58);
    if (first != 0)
        Release_1422190e0(&holder->ptr58, first);

    RefCounted_1422190e0* second = static_cast<RefCounted_1422190e0*>(holder->ptr50);
    if (second != 0)
        Release_1422190e0(&holder->ptr50, second);

    AS3_Class_dtor(holder);
}
}   // namespace f4m_1422190e0

// @f4 0x142219150
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::~EventDispatcher   as3_obj_events_eventdispatcher.cpp:374
namespace f4m_142219160 {
// src: PC_PDB_2019 0x142219160

// EventDispatcher's destructor restores this class's vftable, releases the
// EventDispatcherImpl held at 0x48, then lets the base class destructor free
// the rest of the object.

extern char DAT_142ed0c60;                  // EventDispatcher vftable
extern void AS3_Instance_dtor(void* pobject);   // base class destructor

namespace Scaleform
{
    template <class T>
    class AutoPtr
    {
    public:
        ~AutoPtr();

        T* pObject;
    };

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_events
    {
        class EventDispatcher
        {
        public:
            struct EventDispatcherImpl;

            char* m_vtable;     // 0x00
            void* unk08;        // 0x08
            void* unk10;        // 0x10
            void* unk18;        // 0x18
            void* unk20;        // 0x20
            void* unk28;        // 0x28
            void* unk30;        // 0x30
            void* unk38;        // 0x38
            void* m_vm;         // 0x40
            AutoPtr<EventDispatcherImpl> pImpl;   // 0x48
        };
    } } } }
}

using namespace Scaleform::GFx::AS3::Instances::fl_events;

void fl_events_EventDispatcher_dtor_2(EventDispatcher* pthis)
{
    pthis->m_vtable = &DAT_142ed0c60;
    pthis->pImpl.~AutoPtr();
    AS3_Instance_dtor(pthis);
}
}   // namespace f4m_142219160

// @f4 0x1422191a0
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventPhase::~EventPhase
namespace f4m_1422191b0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422191b0 : public Traits {
    virtual ~TraitsSub_1422191b0();
};

TraitsSub_1422191b0::~TraitsSub_1422191b0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422191b0

// @f4 0x142219210
// Scaleform::GFx::AS3::ClassTraits::fl_events::FocusEvent::~FocusEvent
namespace f4m_142219220 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219220 : public Traits {
    virtual ~TraitsSub_142219220();
};

TraitsSub_142219220::~TraitsSub_142219220() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219220

// @f4 0x142219350
// Scaleform::GFx::AS3::ClassTraits::fl_events::GeolocationEvent::~GeolocationEvent
namespace f4m_142219360 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219360 : public Traits {
    virtual ~TraitsSub_142219360();
};

TraitsSub_142219360::~TraitsSub_142219360() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219360

// @f4 0x1422193e0
// Scaleform::GFx::AS3::ClassTraits::fl_events::GestureEvent::~GestureEvent
namespace f4m_1422193f0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422193f0 : public Traits {
    virtual ~TraitsSub_1422193f0();
};

TraitsSub_1422193f0::~TraitsSub_1422193f0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422193f0

// @f4 0x142219550
// Scaleform::GFx::AS3::ClassTraits::fl_events::IEventDispatcher::~IEventDispatcher
namespace f4m_142219560 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219560 : public Traits {
    virtual ~TraitsSub_142219560();
};

TraitsSub_142219560::~TraitsSub_142219560() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219560

// @f4 0x142219630
// Scaleform::GFx::AS3::Instances::fl_events::IMEEvent::~IMEEvent
namespace f4m_142219640 {
extern "C" void GFx_ASStringNode_ReleaseNode(void* node);
extern "C" void fl_events_Event_dtor(void* self);

// A reference-counted string node: the count at +0x18.
struct IMEStringNode {
    void* unk00;
    void* unk08;
    void* unk10;
    int m_refCount;  // 18
};

// An IME event: the string node pointer at +0x60.
struct IMEEvent {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    IMEStringNode* m_stringNode;  // 60
};

// Drops the event's string node reference (freeing the node at zero), then runs the base destructor.
void fl_events_IMEEvent_dtor(IMEEvent* self) {
    IMEStringNode* node = self->m_stringNode;
    if (--node->m_refCount == 0) {
        GFx_ASStringNode_ReleaseNode(node);
    }
    fl_events_Event_dtor(self);
}
}   // namespace f4m_142219640

// @f4 0x142219720
// Scaleform::GFx::AS3::ClassTraits::fl_events::KeyboardEvent::~KeyboardEvent
namespace f4m_142219730 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219730 : public Traits {
    virtual ~TraitsSub_142219730();
};

TraitsSub_142219730::~TraitsSub_142219730() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219730

// @f4 0x142219910
// Scaleform::GFx::AS3::ClassTraits::fl_events::MouseEvent::~MouseEvent
namespace f4m_142219920 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219920 : public Traits {
    virtual ~TraitsSub_142219920();
};

TraitsSub_142219920::~TraitsSub_142219920() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219920

// @f4 0x142219aa0
// Scaleform::GFx::AS3::ClassTraits::fl_events::PressAndTapGestureEvent::~PressAndTapGestureEvent
namespace f4m_142219ab0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219ab0 : public Traits {
    virtual ~TraitsSub_142219ab0();
};

TraitsSub_142219ab0::~TraitsSub_142219ab0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219ab0

// @f4 0x142219c30
// Scaleform::GFx::AS3::ClassTraits::fl_events::StageOrientation::~StageOrientation
namespace f4m_142219c40 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219c40 : public Traits {
    virtual ~TraitsSub_142219c40();
};

TraitsSub_142219c40::~TraitsSub_142219c40() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219c40

// @f4 0x142219f40
// Scaleform::GFx::AS3::Instances::fl_events::TextEvent::~TextEvent
namespace f4m_142219f50 {
extern "C" void GFx_ASStringNode_ReleaseNode(void* node);
extern "C" void fl_events_Event_dtor(void* self);

// A reference-counted string node: the count at +0x18.
struct TextEventStringNode {
    void* unk00;
    void* unk08;
    void* unk10;
    int m_refCount;  // 18
};

// A text event: the string node pointer at +0x60.
struct TextEventBody {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    TextEventStringNode* m_stringNode;  // 60
};

// Drops the event's string node reference (freeing the node at zero), then runs the base destructor.
void fl_events_TextEvent_dtor(TextEventBody* self) {
    TextEventStringNode* node = self->m_stringNode;
    if (--node->m_refCount == 0) {
        GFx_ASStringNode_ReleaseNode(node);
    }
    fl_events_Event_dtor(self);
}
}   // namespace f4m_142219f50

// @f4 0x14221a000
// Scaleform::GFx::AS3::ClassTraits::fl_events::TouchEvent::~TouchEvent
namespace f4m_14221a010 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14221a010 : public Traits {
    virtual ~TraitsSub_14221a010();
};

TraitsSub_14221a010::~TraitsSub_14221a010() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14221a010

// @f4 0x14221a0d0
// Scaleform::GFx::AS3::ClassTraits::fl_events::TransformGestureEvent::~TransformGestureEvent
namespace f4m_14221a0e0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14221a0e0 : public Traits {
    virtual ~TraitsSub_14221a0e0();
};

TraitsSub_14221a0e0::~TraitsSub_14221a0e0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14221a0e0

// @f4 0x14221a6e0
// Scaleform::GFx::AS3::ClassTraits::fl_events::AccelerometerEvent::`scalar deleting destructor'
namespace f4m_14221a6f0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221a6f0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221a6f0

// @f4 0x14221a750
// Scaleform::GFx::AS3::Classes::fl_events::AccelerometerEvent::`scalar deleting destructor'
namespace f4m_14221a760 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_AccelerometerEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221a760

// @f4 0x14221a880
// Scaleform::GFx::AS3::Classes::fl_events::ActivityEvent::`scalar deleting destructor'
namespace f4m_14221a890 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_ActivityEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221a890

// @f4 0x14221a930
// Scaleform::GFx::AS3::Classes::fl_events::AppLifecycleEvent::`scalar deleting destructor'
namespace f4m_14221a940 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_AppLifecycleEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221a940

// @f4 0x14221aa90
// Scaleform::GFx::AS3::Classes::fl_events::AsyncErrorEvent::`scalar deleting destructor'
namespace f4m_14221aaa0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_AsyncErrorEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221aaa0

// @f4 0x14221ab10
// Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent::`scalar deleting destructor'
namespace f4m_14221ab20 {
struct Holder_142218d10;
struct Manager_14221b0b0;
struct RefCounted_1422190e0;
struct RefCounted_14221eb10;

struct Object_14221ab20;

struct RefCounted_14221ab20
{
    uint8_t unk00[0x20];
    uint32_t flags;              
};

struct Owner_14221ab20
{
    uint8_t unk00[0x18];
    int refCount;                
};

struct Allocator_14221ab20
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(Object_14221ab20* object);
};

struct Object_14221ab20
{
    void* vtable;                
    uint8_t unk08[0x58];
    Owner_14221ab20* owner;      
    uint8_t unk68[0x08];
    RefCounted_14221ab20* ref;   
};

extern void* DAT_142ed14d0;
extern Manager_14221b0b0* Scaleform_Memory_pGlobalHeap;
void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_1422190e0*);
void GFx_ASStringNode_ReleaseNode(RefCounted_14221eb10*);
void fl_events_Event_dtor(Holder_142218d10*);

Object_14221ab20* fl_events_AsyncErrorEvent_scalar_deleting_destructor_3(Object_14221ab20* object, int deleteFlag)
{
    object->vtable = &DAT_142ed14d0;

    RefCounted_14221ab20* ref = object->ref;
    if (ref != 0)
    {
        if ((reinterpret_cast<uintptr_t>(ref) & 1) != 0)
        {
            object->ref = reinterpret_cast<RefCounted_14221ab20*>(reinterpret_cast<uintptr_t>(ref) - 1);
        }
        else
        {
            uint32_t flags = ref->flags;
            if ((flags & 0x3fffff) != 0)
            {
                ref->flags = flags - 1;
                AS3_RefCountBaseGC_ReleaseInternal(reinterpret_cast<RefCounted_1422190e0*>(ref));
            }
        }
    }

    Owner_14221ab20* owner = object->owner;
    if (--owner->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_14221eb10*>(owner));

    fl_events_Event_dtor(reinterpret_cast<Holder_142218d10*>(object));

    if ((deleteFlag & 1) != 0)
    {
        Allocator_14221ab20* allocator = (*reinterpret_cast<Allocator_14221ab20**>(&Scaleform_Memory_pGlobalHeap));
        allocator->Free(object);
    }

    return object;
}
}   // namespace f4m_14221ab20

// @f4 0x14221ac00
// Scaleform::GFx::AS3::Classes::fl_events::ContextMenuEvent::`scalar deleting destructor'
namespace f4m_14221ac10 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_ContextMenuEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221ac10

// @f4 0x14221acb0
// Scaleform::GFx::AS3::Classes::fl_events::DataEvent::`scalar deleting destructor'
namespace f4m_14221acc0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_DataEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221acc0

// @f4 0x14221ad60
// Scaleform::GFx::AS3::Classes::fl_events::ErrorEvent::`scalar deleting destructor'
namespace f4m_14221ad70 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_ErrorEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221ad70

// @f4 0x14221ade0
// Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent::`scalar deleting destructor'
namespace f4m_14221adf0 {
struct Heap_14221adf0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // slot 12 (+0x60)  src: reasoned
};

struct ASStringNode_14221adf0 {
    char pad[0x18];
    int RefCount;
    void GFx_ASStringNode_ReleaseNode();   // ReleaseNode  src: PDB
};

struct ErrorEvent_14221adf0 {
    char pad[0x60];
    ASStringNode_14221adf0* pText;   // src: reasoned
    void fl_events_Event_dtor();   // Event::~Event  src: PDB
};

extern Heap_14221adf0* Scaleform_Memory_pGlobalHeap;   // src: reasoned

// src: PC_PDB_2019 0x14221adf0
ErrorEvent_14221adf0* fl_events_ErrorEvent_scalar_deleting_destructor_3(ErrorEvent_14221adf0* self, unsigned flags) {
    ASStringNode_14221adf0* node = self->pText;
    if (--node->RefCount == 0) {
        node->GFx_ASStringNode_ReleaseNode();
    }
    self->fl_events_Event_dtor();
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221adf0

// @f4 0x14221ae30
// Scaleform::GFx::AS3::ClassTraits::fl_events::Event::`scalar deleting destructor'
namespace f4m_14221ae40 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221ae40(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221ae40

// @f4 0x14221aee0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::Event::`scalar deleting destructor'
namespace f4m_14221aef0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_Event_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221aef0

// @f4 0x14221af60
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher::`scalar deleting destructor'
namespace f4m_14221af70 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221af70(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221af70

// @f4 0x14221afd0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::`scalar deleting destructor'
namespace f4m_14221afe0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_events_EventDispatcher_dtor(void*, int);

void* fl_events_EventDispatcher_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    fl_events_EventDispatcher_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221afe0

// @f4 0x14221b010
// Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher::`scalar deleting destructor'
namespace f4m_14221b020 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_EventDispatcher_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b020

// @f4 0x14221b050
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::`scalar deleting destructor'
namespace f4m_14221b060 {
struct Manager_14221b0b0;

extern void* DAT_142ed0c60;
extern Manager_14221b0b0* Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_dtor(void* object);
void AS3_Instance_dtor(void* object);

struct Object_14221b060
{
    void* vtable;              
    char unk08[0x40];
    void* unk48;               
};

Object_14221b060* fl_events_EventDispatcher_scalar_deleting_destructor_3(Object_14221b060* self, int flags)
{
    self->vtable = &DAT_142ed0c60;
    Scaleform_AutoPtr_dtor(&self->unk48);
    AS3_Instance_dtor(self);

    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *(void***)manager;
        typedef void (*FreeFn_14221b060)(void*, void*);
        ((FreeFn_14221b060)vtbl[0x60 / 8])(manager, self);
    }

    return self;
}
}   // namespace f4m_14221b060

// @f4 0x14221b0f0
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventPhase::`scalar deleting destructor'
namespace f4m_14221b100 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b100(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b100

// @f4 0x14221b160
// Scaleform::GFx::AS3::Classes::fl_events::EventPhase::`scalar deleting destructor'
namespace f4m_14221b170 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_EventPhase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b170

// @f4 0x14221b1a0
// Scaleform::GFx::AS3::ClassTraits::fl_events::FocusEvent::`scalar deleting destructor'
namespace f4m_14221b1b0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b1b0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b1b0

// @f4 0x14221b210
// Scaleform::GFx::AS3::Classes::fl_events::FocusEvent::`scalar deleting destructor'
namespace f4m_14221b220 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_FocusEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b220

// @f4 0x14221b250
// Scaleform::GFx::AS3::InstanceTraits::fl_events::FocusEvent::`scalar deleting destructor'
namespace f4m_14221b260 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_FocusEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b260

// @f4 0x14221b370
// Scaleform::GFx::AS3::Classes::fl_events::FullScreenEvent::`scalar deleting destructor'
namespace f4m_14221b380 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_FullScreenEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b380

// @f4 0x14221b3b0
// Scaleform::GFx::AS3::ClassTraits::fl_events::GeolocationEvent::`scalar deleting destructor'
namespace f4m_14221b3c0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b3c0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b3c0

// @f4 0x14221b420
// Scaleform::GFx::AS3::Classes::fl_events::GeolocationEvent::`scalar deleting destructor'
namespace f4m_14221b430 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_GeolocationEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b430

// @f4 0x14221b460
// Scaleform::GFx::AS3::InstanceTraits::fl_events::GeolocationEvent::`scalar deleting destructor'
namespace f4m_14221b470 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_GeolocationEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b470

// @f4 0x14221b4e0
// Scaleform::GFx::AS3::ClassTraits::fl_events::GestureEvent::`scalar deleting destructor'
namespace f4m_14221b4f0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b4f0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b4f0

// @f4 0x14221b550
// Scaleform::GFx::AS3::Classes::fl_events::GestureEvent::`scalar deleting destructor'
namespace f4m_14221b560 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_GestureEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b560

// @f4 0x14221b590
// Scaleform::GFx::AS3::InstanceTraits::fl_events::GestureEvent::`scalar deleting destructor'
namespace f4m_14221b5a0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_GestureEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b5a0

// @f4 0x14221b610
// Scaleform::GFx::AS3::ClassTraits::fl_events::GesturePhase::`scalar deleting destructor'
namespace f4m_14221b620 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b620(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b620

// @f4 0x14221b680
// Scaleform::GFx::AS3::Classes::fl_events::GesturePhase::`scalar deleting destructor'
namespace f4m_14221b690 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_GesturePhase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b690

// @f4 0x14221b730
// Scaleform::GFx::AS3::Classes::fl_events::HTTPStatusEvent::`scalar deleting destructor'
namespace f4m_14221b740 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_HTTPStatusEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b740

// @f4 0x14221b770
// Scaleform::GFx::AS3::ClassTraits::fl_events::IEventDispatcher::`scalar deleting destructor'
namespace f4m_14221b780 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b780(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b780

// @f4 0x14221b850
// Scaleform::GFx::AS3::Classes::fl_events::IMEEvent::`scalar deleting destructor'
namespace f4m_14221b860 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_IMEEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b860

// @f4 0x14221b8d0
// Scaleform::GFx::AS3::Instances::fl_events::IMEEvent::`scalar deleting destructor'
namespace f4m_14221b8e0 {
class Allocator_14221b8e0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_14221b8e0* Scaleform_Memory_pGlobalHeap;
inline Allocator_14221b8e0& GetAllocator_14221b8e0() { return *Scaleform_Memory_pGlobalHeap; }

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    int RefCount;
    void ReleaseNode();
};

class ASString
{
public:
    ~ASString() { ASStringNode* node = pNode; if (--node->RefCount == 0) node->ReleaseNode(); }
    ASStringNode* pNode;
};

namespace AS3 { namespace Instances { namespace fl {

class Object_FUN_142219050
{
public:
    virtual ~Object_FUN_142219050() throw();
    char pad08[0x60 - 8];
};

class __declspec(novtable) IMEEvent : public Object_FUN_142219050
{
public:
    virtual ~IMEEvent() throw() {}

    static void operator delete(void* p) { GetAllocator_14221b8e0().Free(p); }

    void* fl_events_IMEEvent_scalar_deleting_destructor_3(uint32_t flags);

    ASString text;      // 0x60
};

// src: PC_PDB_2019 0x14221b8e0
void* IMEEvent::fl_events_IMEEvent_scalar_deleting_destructor_3(uint32_t flags)
{
    this->IMEEvent::~IMEEvent();
    if (flags & 1)
        operator delete(this);
    return this;
}

}}}}}
}   // namespace f4m_14221b8e0

// @f4 0x14221b990
// Scaleform::GFx::AS3::Classes::fl_events::IOErrorEvent::`scalar deleting destructor'
namespace f4m_14221b9a0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_IOErrorEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b9a0

// @f4 0x14221ba70
// Scaleform::GFx::AS3::ClassTraits::fl_events::KeyboardEvent::`scalar deleting destructor'
namespace f4m_14221ba80 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221ba80(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221ba80

// @f4 0x14221bae0
// Scaleform::GFx::AS3::Classes::fl_events::KeyboardEvent::`scalar deleting destructor'
namespace f4m_14221baf0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_KeyboardEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221baf0

// @f4 0x14221bb20
// Scaleform::GFx::AS3::InstanceTraits::fl_events::KeyboardEvent::`scalar deleting destructor'
namespace f4m_14221bb30 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_KeyboardEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bb30

// @f4 0x14221bc00
// Scaleform::GFx::AS3::ClassTraits::fl_events::MouseEvent::`scalar deleting destructor'
namespace f4m_14221bc10 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221bc10(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221bc10

// @f4 0x14221bcb0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::MouseEvent::`scalar deleting destructor'
namespace f4m_14221bcc0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_MouseEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bcc0

// @f4 0x14221bdd0
// Scaleform::GFx::AS3::Classes::fl_events::NetStatusEvent::`scalar deleting destructor'
namespace f4m_14221bde0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_NetStatusEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bde0

// @f4 0x14221beb0
// Scaleform::GFx::AS3::ClassTraits::fl_events::PressAndTapGestureEvent::`scalar deleting destructor'
namespace f4m_14221bec0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221bec0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221bec0

// @f4 0x14221bf20
// Scaleform::GFx::AS3::Classes::fl_events::PressAndTapGestureEvent::`scalar deleting destructor'
namespace f4m_14221bf30 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_PressAndTapGestureEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bf30

// @f4 0x14221bf60
// Scaleform::GFx::AS3::InstanceTraits::fl_events::PressAndTapGestureEvent::`scalar deleting destructor'
namespace f4m_14221bf70 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_PressAndTapGestureEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bf70

// @f4 0x14221c050
// Scaleform::GFx::AS3::Classes::fl_events::ProgressEvent::`scalar deleting destructor'
namespace f4m_14221c060 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_ProgressEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c060

// @f4 0x14221c180
// Scaleform::GFx::AS3::Classes::fl_events::SecurityErrorEvent::`scalar deleting destructor'
namespace f4m_14221c190 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_SecurityErrorEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c190

// @f4 0x14221c1c0
// Scaleform::GFx::AS3::ClassTraits::fl_events::StageOrientation::`scalar deleting destructor'
namespace f4m_14221c1d0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221c1d0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c1d0

// @f4 0x14221c230
// Scaleform::GFx::AS3::Classes::fl_events::StageOrientation::`scalar deleting destructor'
namespace f4m_14221c240 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_StageOrientation_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c240

// @f4 0x14221c2e0
// Scaleform::GFx::AS3::Classes::fl_events::StageOrientationEvent::`scalar deleting destructor'
namespace f4m_14221c2f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_StageOrientationEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c2f0

// @f4 0x14221c410
// Scaleform::GFx::AS3::Classes::fl_events::StatusEvent::`scalar deleting destructor'
namespace f4m_14221c420 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_StatusEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c420

// @f4 0x14221c560
// Scaleform::GFx::AS3::Classes::fl_events::SyncEvent::`scalar deleting destructor'
namespace f4m_14221c570 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_SyncEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c570

// @f4 0x14221c610
// Scaleform::GFx::AS3::Classes::fl_events::TextEvent::`scalar deleting destructor'
namespace f4m_14221c620 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_TextEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c620

// @f4 0x14221c750
// Scaleform::GFx::AS3::Classes::fl_events::TimerEvent::`scalar deleting destructor'
namespace f4m_14221c760 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_TimerEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c760

// @f4 0x14221c810
// Scaleform::GFx::AS3::ClassTraits::fl_events::TouchEvent::`scalar deleting destructor'
namespace f4m_14221c820 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221c820(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c820

// @f4 0x14221c880
// Scaleform::GFx::AS3::Classes::fl_events::TouchEvent::`scalar deleting destructor'
namespace f4m_14221c890 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_TouchEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c890

// @f4 0x14221c8c0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TouchEvent::`scalar deleting destructor'
namespace f4m_14221c8d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_TouchEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c8d0

// @f4 0x14221c970
// Scaleform::GFx::AS3::ClassTraits::fl_events::TransformGestureEvent::`scalar deleting destructor'
namespace f4m_14221c980 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221c980(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c980

// @f4 0x14221c9e0
// Scaleform::GFx::AS3::Classes::fl_events::TransformGestureEvent::`scalar deleting destructor'
namespace f4m_14221c9f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_TransformGestureEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c9f0

// @f4 0x14221ca20
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TransformGestureEvent::`scalar deleting destructor'
namespace f4m_14221ca30 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_TransformGestureEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221ca30

// @f4 0x14221ce90
// Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent::AS3Constructor   as3_obj_events_ioerrorevent.cpp:114
namespace f4m_14221cea0 {
struct SourceObject_14221cea0
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    void* unk28;                     
    void* unk30;                     
    void* unk38;                     
    void* unk40;                     
    void* unk48;                     
    void* unk50;                     
    void* unk58;                     
    void* unk60;                     
    void* unk68;                     
    void* unk70;                     
};

struct TargetObject_14221cea0
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    void* unk28;                     
    void* unk30;                     
    void* unk38;                     
    void* unk40;                     
    void* unk48;                     
    void* unk50;                     
    void* unk58;                     
    void* unk60;                     
};

void fl_events_Event_AS3Constructor(SourceObject_14221cea0* source, uint32_t count, TargetObject_14221cea0* target);
void AS3_Value_Convert2String(void* targetData, uint32_t* result, void* sourceData);

void fl_events_IOErrorEvent_AS3Constructor(SourceObject_14221cea0* source, uint32_t count, TargetObject_14221cea0* target)
{
    fl_events_Event_AS3Constructor(source, count, target);

    if (count >= 4)
    {
        uint32_t result;
        AS3_Value_Convert2String(&target->unk60, &result, &source->unk70);
    }
}
}   // namespace f4m_14221cea0

// @f4 0x14221d090
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::AS3Constructor   as3_obj_events_netstatusevent.cpp:112
namespace f4m_14221d0a0 {
namespace Scaleform {
namespace GFx {

class ASString {
public:
    void* node;
};

namespace AS3 {

class CheckResult {
public:
    CheckResult(const CheckResult& other);
    bool result;
};

class Value {
public:
    class Extra {
    public:
        uint64_t bits;
    };

    class VU {
    public:
        uint64_t bits[2];
    };

    CheckResult Convert2String(ASString& out) const;

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances {
namespace fl_events {

class Event {
protected:
    virtual void AS3Constructor(unsigned int argc, Value const* argv);
};

class NetStatusEvent : public Event {
protected:
    virtual void AS3Constructor(unsigned int argc, Value const* argv);
};

// src: PC_PDB_2019 0x14221d0a0
void NetStatusEvent::AS3Constructor(unsigned int argc, Value const* argv)
{
    Event::AS3Constructor(argc, argv);
    if (argc >= 4) {
        argv[3].Convert2String(*reinterpret_cast<ASString*>(reinterpret_cast<char*>(this) + 0x60));
    }
    if (argc >= 5) {
        argv[4].Convert2String(*reinterpret_cast<ASString*>(reinterpret_cast<char*>(this) + 0x68));
    }
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14221d0a0

// @f4 0x1422218d0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::ForEachChild_GC   as3_obj_events_eventdispatcher.cpp:435
namespace f4m_1422218e0 {
struct Context_1422218e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    void* unk48;
};

void AS3_Object_ForEachChild_GC(Context_1422218e0* context);
void EventDispatcher_ListenersHash_ForEachChild_GC(void* list, void* a, void* b, void* c, Context_1422218e0* context, bool flag);

void fl_events_EventDispatcher_ForEachChild_GC_2(Context_1422218e0* context, void* a, void* b)
{
    AS3_Object_ForEachChild_GC(context);

    if (context->unk48 != 0)
    {
        EventDispatcher_ListenersHash_ForEachChild_GC(context->unk48, a, b, context->unk40, context, true);
        EventDispatcher_ListenersHash_ForEachChild_GC((char*)context->unk48 + 8, a, b, context->unk40, context, false);
    }
}
}   // namespace f4m_1422218e0

// @f4 0x142221e70
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::GetEventClass   as3_obj_events_gestureevent.cpp:332
namespace f4m_142221e80 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int fl_events_GestureEvent_GetEventClass();
};

int BGSActionData::fl_events_GestureEvent_GetEventClass() {
    return 0;
}
}   // namespace f4m_142221e80

// @f4 0x142221f40
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::GetEventClass   as3_obj_events_pressandtapgestureevent.cpp:204
namespace f4m_142221f50 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int fl_events_PressAndTapGestureEvent_GetEventClass();
};

int BGSActionData::fl_events_PressAndTapGestureEvent_GetEventClass() {
    return 0;
}
}   // namespace f4m_142221f50

// @f4 0x142221ff0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::GetEventClass   as3_obj_events_touchevent.cpp:481
namespace f4m_142222000 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int fl_events_TouchEvent_GetEventClass();
};

int BGSActionData::fl_events_TouchEvent_GetEventClass() {
    return 0;
}
}   // namespace f4m_142222000

// @f4 0x142222000
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::GetEventClass   as3_obj_events_transformgestureevent.cpp:269
namespace f4m_142222010 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int fl_events_TransformGestureEvent_GetEventClass();
};

int BGSActionData::fl_events_TransformGestureEvent_GetEventClass() {
    return 0;
}
}   // namespace f4m_142222010

// @f4 0x142222020
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::GetEventName   as3_obj_events_netstatusevent.cpp:129
namespace f4m_142222030 {
const char* fl_events_NetStatusEvent_GetEventName()
{
    return "NetStatusEvent";
}
}   // namespace f4m_142222030

// @f4 0x142224d90
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::RemoveListenersForMovieDef   as3_obj_events_eventdispatcher.cpp:1135
namespace f4m_142224da0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void fl_events_EventDispatcher_RemoveListenersForMovieDef(Object*, void*, void*);

void fl_events_EventDispatcher_RemoveListenersForMovieDef_2(Object* apArg1, void* apArg2)
{
    if (apArg1->m48 != 0)
    {
        fl_events_EventDispatcher_RemoveListenersForMovieDef(apArg1, apArg2, apArg1->m48);
        fl_events_EventDispatcher_RemoveListenersForMovieDef(apArg1, apArg2, &apArg1->m48->m8);
    }
}
}   // namespace f4m_142224da0

// @f4 0x1422257f0
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::accelerationXGet   as3_obj_events_accelerometerevent.cpp:65
namespace f4m_142225800 {
struct Record_142225800
{
    unsigned char unknown[0x60];
    unsigned __int64 value;
};

void fl_events_AccelerometerEvent_accelerationXGet(const Record_142225800* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142225800

// @f4 0x142225800
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::accelerationXSet   as3_obj_events_accelerometerevent.cpp:72
namespace f4m_142225810 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class AccelerometerEvent
{
public:
    void accelerationXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    double accelerationX;
};

// src: STRING "accelerationX" (property setter of the ActionScript class flash.events.AccelerometerEvent)
void AccelerometerEvent::accelerationXSet(const Value&, double value)
{
    accelerationX = value;
}

}
}
}
}
}
}   // namespace f4m_142225810

// @f4 0x142225810
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::accelerationYGet   as3_obj_events_accelerometerevent.cpp:79
namespace f4m_142225820 {
struct Record_142225820
{
    unsigned char unknown[0x68];
    unsigned __int64 value;
};

void fl_events_AccelerometerEvent_accelerationYGet(const Record_142225820* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142225820

// @f4 0x142225820
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::accelerationYSet   as3_obj_events_accelerometerevent.cpp:86
namespace f4m_142225830 {
struct Record_142225830
{
    unsigned char unknown[0x68];
    double value;
};

void fl_events_AccelerometerEvent_accelerationYSet(Record_142225830* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_142225830

// @f4 0x142225830
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::accelerationZGet   as3_obj_events_accelerometerevent.cpp:93
namespace f4m_142225840 {
struct Record_142225840
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
};

void fl_events_AccelerometerEvent_accelerationZGet(const Record_142225840* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142225840

// @f4 0x142225840
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::accelerationZSet   as3_obj_events_accelerometerevent.cpp:100
namespace f4m_142225850 {
struct Record_142225850
{
    unsigned char unknown[0x70];
    double value;
};

void fl_events_AccelerometerEvent_accelerationZSet(Record_142225850* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_142225850

// @f4 0x142225d80
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::altKeyGet   as3_obj_events_gestureevent.cpp:92
namespace f4m_142225d90 {
struct Record_142225d90
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void fl_events_GestureEvent_altKeyGet(const Record_142225d90* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142225d90

// @f4 0x142225d90
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::altKeyGet   as3_obj_events_keyboardevent.cpp:84
namespace f4m_142225da0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_AltKey = 0x04 };

    void altKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "altKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::altKeyGet(bool& result)
{
    result = (flags & Flag_AltKey) != 0;
}

}
}
}
}
}
}   // namespace f4m_142225da0

// @f4 0x142225da0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::altKeyGet   as3_obj_events_mouseevent.cpp:102
namespace f4m_142225db0 {
struct Record_142225db0
{
    unsigned char unknown[0x84];
    unsigned char value;
};

void fl_events_MouseEvent_altKeyGet(const Record_142225db0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142225db0

// @f4 0x142225db0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::altKeyGet   as3_obj_events_touchevent.cpp:120
namespace f4m_142225dc0 {
struct Record_142225dc0
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void fl_events_TouchEvent_altKeyGet(const Record_142225dc0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142225dc0

// @f4 0x142225dc0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::altKeySet   as3_obj_events_gestureevent.cpp:99
namespace f4m_142225dd0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class GestureEvent
{
public:
    void altKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    bool altKey;
};

// src: STRING "altKey" (property setter of the ActionScript class flash.events.GestureEvent)
void GestureEvent::altKeySet(const Value&, bool value)
{
    altKey = value;
}

}
}
}
}
}
}   // namespace f4m_142225dd0

// @f4 0x142225dd0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::altKeySet   as3_obj_events_keyboardevent.cpp:90
namespace f4m_142225de0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_AltKey = 0x04 };

    void altKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "altKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::altKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_AltKey;
    else
        flags &= ~Flag_AltKey;
}

}
}
}
}
}
}   // namespace f4m_142225de0

// @f4 0x142225de0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::altKeySet   as3_obj_events_mouseevent.cpp:109
namespace f4m_142225df0 {
struct Record_142225df0
{
    unsigned char unknown[0x84];
    unsigned char value;
};

void fl_events_MouseEvent_altKeySet(Record_142225df0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142225df0

// @f4 0x142225df0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::altKeySet   as3_obj_events_touchevent.cpp:127
namespace f4m_142225e00 {
struct Record_142225e00
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void fl_events_TouchEvent_altKeySet(Record_142225e00* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142225e00

// @f4 0x142225e00
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::altitudeGet   as3_obj_events_geolocationevent.cpp:81
namespace f4m_142225e10 {
struct Record_142225e10
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_altitudeGet(const Record_142225e10* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142225e10

// @f4 0x142225e80
// Scaleform::GFx::AS3::Instances::fl_events::Event::bubblesGet   as3_obj_events_event.cpp:79
namespace f4m_142225e90 {
struct Record_142225e90
{
    unsigned char unknown[0x5c];
    unsigned char value;
};

void fl_events_Event_bubblesGet(const Record_142225e90* self, unsigned char* result)
{
    *result = self->value & 1;
}
}   // namespace f4m_142225e90

// @f4 0x142225e90
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::buttonDownGet   as3_obj_events_mouseevent.cpp:116
namespace f4m_142225ea0 {
struct Record_142225ea0
{
    unsigned char unknown[0x80];
    unsigned char value;
};

void fl_events_MouseEvent_buttonDownGet(const Record_142225ea0* self, unsigned char* result)
{
    *result = self->value & 1;
}
}   // namespace f4m_142225ea0

// @f4 0x142225ea0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::buttonDownSet   as3_obj_events_mouseevent.cpp:123
namespace f4m_142225eb0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    enum { Flag_ButtonDown = 0x01 };

    void buttonDownSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint32_t flags;
};

// src: STRING "buttonDown" (property setter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::buttonDownSet(const Value&, bool value)
{
    if (value)
        flags |= Flag_ButtonDown;
    else
        flags &= ~Flag_ButtonDown;
}

}
}
}
}
}
}   // namespace f4m_142225eb0

// @f4 0x142225f80
// Scaleform::GFx::AS3::Instances::fl_events::Event::cancelableGet   as3_obj_events_event.cpp:85
namespace f4m_142225f90 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class Event
{
public:
    enum { Flag_Cancelable = 0x02 };

    void cancelableGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    uint32_t unk58;
    uint8_t flags;
};

// src: STRING "cancelable" (property getter of the ActionScript class flash.events.Event)
void Event::cancelableGet(bool& result)
{
    result = (flags & Flag_Cancelable) != 0;
}

}
}
}
}
}
}   // namespace f4m_142225f90

// @f4 0x142225f90
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::charCodeGet   as3_obj_events_keyboardevent.cpp:97
namespace f4m_142225fa0 {
struct Record_142225fa0
{
    unsigned char unknown[0x6c];
    unsigned char value;
};

void fl_events_KeyboardEvent_charCodeGet(const Record_142225fa0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_142225fa0

// @f4 0x142225fa0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::charCodeSet   as3_obj_events_keyboardevent.cpp:103
namespace f4m_142225fb0 {
struct Record_142225fb0
{
    unsigned char unknown[0x6c];
    unsigned char value;
};

void fl_events_KeyboardEvent_charCodeSet(Record_142225fb0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142225fb0

// @f4 0x1422264d0
// Scaleform::GFx::AS3::Instances::fl_events::IMEEvent::clone   as3_obj_events_imeevent.cpp:48
namespace f4m_1422264e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_events_IMEEvent_clone()
{
}
}   // namespace f4m_1422264e0

// @f4 0x142226b30
// Scaleform::GFx::AS3::Instances::fl_events::TimerEvent::clone   as3_obj_events_timerevent.cpp:51
namespace f4m_142226b40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_events_Event_clone();

void fl_events_TimerEvent_clone_2(void)
{
    fl_events_Event_clone();
    return;
}
}   // namespace f4m_142226b40

// @f4 0x142226d10
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::commandKeyGet   as3_obj_events_gestureevent.cpp:106
namespace f4m_142226d20 {
struct Record_142226d20
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void fl_events_GestureEvent_commandKeyGet(const Record_142226d20* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226d20

// @f4 0x142226d20
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::commandKeyGet   as3_obj_events_keyboardevent.cpp:110
namespace f4m_142226d30 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CommandKey = 0x02 };

    void commandKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "commandKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::commandKeyGet(bool& result)
{
    result = (flags & Flag_CommandKey) != 0;
}

}
}
}
}
}
}   // namespace f4m_142226d30

// @f4 0x142226d30
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::commandKeyGet   as3_obj_events_mouseevent.cpp:140
namespace f4m_142226d40 {
struct Record_142226d40
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void fl_events_MouseEvent_commandKeyGet(const Record_142226d40* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226d40

// @f4 0x142226d40
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::commandKeyGet   as3_obj_events_touchevent.cpp:134
namespace f4m_142226d50 {
struct Record_142226d50
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void fl_events_TouchEvent_commandKeyGet(const Record_142226d50* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226d50

// @f4 0x142226d50
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::commandKeySet   as3_obj_events_gestureevent.cpp:113
namespace f4m_142226d60 {
struct Record_142226d60
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void fl_events_GestureEvent_commandKeySet(Record_142226d60* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226d60

// @f4 0x142226d60
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::commandKeySet   as3_obj_events_keyboardevent.cpp:116
namespace f4m_142226d70 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CommandKey = 0x02 };

    void commandKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "commandKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::commandKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_CommandKey;
    else
        flags &= ~Flag_CommandKey;
}

}
}
}
}
}
}   // namespace f4m_142226d70

// @f4 0x142226d70
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::commandKeySet   as3_obj_events_mouseevent.cpp:147
namespace f4m_142226d80 {
struct Record_142226d80
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void fl_events_MouseEvent_commandKeySet(Record_142226d80* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226d80

// @f4 0x142226d80
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::commandKeySet   as3_obj_events_touchevent.cpp:141
namespace f4m_142226d90 {
struct Record_142226d90
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void fl_events_TouchEvent_commandKeySet(Record_142226d90* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226d90

// @f4 0x142226d90
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::controlKeyGet   as3_obj_events_gestureevent.cpp:120
namespace f4m_142226da0 {
struct Record_142226da0
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void fl_events_GestureEvent_controlKeyGet(const Record_142226da0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226da0

// @f4 0x142226da0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::controlKeyGet   as3_obj_events_keyboardevent.cpp:123
namespace f4m_142226db0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_ControlKey = 0x02 };

    void controlKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "controlKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::controlKeyGet(bool& result)
{
    result = (flags & Flag_ControlKey) != 0;
}

}
}
}
}
}
}   // namespace f4m_142226db0

// @f4 0x142226db0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::controlKeyGet   as3_obj_events_mouseevent.cpp:154
namespace f4m_142226dc0 {
struct Record_142226dc0
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void fl_events_MouseEvent_controlKeyGet(const Record_142226dc0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226dc0

// @f4 0x142226dc0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::controlKeyGet   as3_obj_events_touchevent.cpp:148
namespace f4m_142226dd0 {
struct Record_142226dd0
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void fl_events_TouchEvent_controlKeyGet(const Record_142226dd0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226dd0

// @f4 0x142226dd0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::controlKeySet   as3_obj_events_gestureevent.cpp:127
namespace f4m_142226de0 {
struct Record_142226de0
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void fl_events_GestureEvent_controlKeySet(Record_142226de0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226de0

// @f4 0x142226de0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::controlKeySet   as3_obj_events_keyboardevent.cpp:129
namespace f4m_142226df0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_ControlKey = 0x02 };

    void controlKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "controlKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::controlKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_ControlKey;
    else
        flags &= ~Flag_ControlKey;
}

}
}
}
}
}
}   // namespace f4m_142226df0

// @f4 0x142226df0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::controlKeySet   as3_obj_events_mouseevent.cpp:161
namespace f4m_142226e00 {
struct Record_142226e00
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void fl_events_MouseEvent_controlKeySet(Record_142226e00* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e00

// @f4 0x142226e00
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::controlKeySet   as3_obj_events_touchevent.cpp:155
namespace f4m_142226e10 {
struct Record_142226e10
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void fl_events_TouchEvent_controlKeySet(Record_142226e10* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e10

// @f4 0x142226e10
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::ctrlKeyGet   as3_obj_events_gestureevent.cpp:134
namespace f4m_142226e20 {
struct Record_142226e20
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void fl_events_GestureEvent_ctrlKeyGet(const Record_142226e20* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226e20

// @f4 0x142226e20
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::ctrlKeyGet   as3_obj_events_keyboardevent.cpp:136
namespace f4m_142226e30 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CtrlKey = 0x02 };

    void ctrlKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "ctrlKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::ctrlKeyGet(bool& result)
{
    result = (flags & Flag_CtrlKey) != 0;
}

}
}
}
}
}
}   // namespace f4m_142226e30

// @f4 0x142226e30
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::ctrlKeyGet   as3_obj_events_mouseevent.cpp:168
namespace f4m_142226e40 {
struct Record_142226e40
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void fl_events_MouseEvent_ctrlKeyGet(const Record_142226e40* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226e40

// @f4 0x142226e40
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::ctrlKeyGet   as3_obj_events_touchevent.cpp:162
namespace f4m_142226e50 {
struct Record_142226e50
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void fl_events_TouchEvent_ctrlKeyGet(const Record_142226e50* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226e50

// @f4 0x142226e50
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::ctrlKeySet   as3_obj_events_gestureevent.cpp:141
namespace f4m_142226e60 {
struct Record_142226e60
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void fl_events_GestureEvent_ctrlKeySet(Record_142226e60* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e60

// @f4 0x142226e60
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::ctrlKeySet   as3_obj_events_keyboardevent.cpp:142
namespace f4m_142226e70 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CtrlKey = 0x02 };

    void ctrlKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "ctrlKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::ctrlKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_CtrlKey;
    else
        flags &= ~Flag_CtrlKey;
}

}
}
}
}
}
}   // namespace f4m_142226e70

// @f4 0x142226e70
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::ctrlKeySet   as3_obj_events_mouseevent.cpp:175
namespace f4m_142226e80 {
struct Record_142226e80
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void fl_events_MouseEvent_ctrlKeySet(Record_142226e80* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e80

// @f4 0x142226e80
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::ctrlKeySet   as3_obj_events_touchevent.cpp:169
namespace f4m_142226e90 {
struct Record_142226e90
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void fl_events_TouchEvent_ctrlKeySet(Record_142226e90* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e90

// @f4 0x142226e90
// Scaleform::GFx::AS3::Instances::fl_events::Event::currentTargetGet   as3_obj_events_event.cpp:91
namespace f4m_142226ea0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_events {

class Event
{
public:
    void currentTargetGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    fl::Object* currentTarget;
};

// src: STRING "currentTarget" (property getter of the ActionScript class flash.events.Event)
void Event::currentTargetGet(SPtr<fl::Object>& result)
{
    result.SetPtr(currentTarget);
}

}
}
}
}
}
}   // namespace f4m_142226ea0

// @f4 0x142226ea0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::deltaGet   as3_obj_events_mouseevent.cpp:182
namespace f4m_142226eb0 {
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
    void fl_events_MouseEvent_deltaGet(unsigned long& result);
};

void Vector_uint::fl_events_MouseEvent_deltaGet(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace f4m_142226eb0

// @f4 0x142226eb0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::deltaSet   as3_obj_events_mouseevent.cpp:189
namespace f4m_142226ec0 {
struct Record_142226ec0
{
    unsigned char unknown[0x60];
    unsigned value;
};

void fl_events_MouseEvent_deltaSet(Record_142226ec0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142226ec0

// @f4 0x1422273c0
// Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent::errorIDGet   as3_obj_events_errorevent.cpp:51
namespace f4m_1422273d0 {
struct Record_1422273d0
{
    unsigned char unknown[0x68];
    unsigned value;
};

void fl_events_ErrorEvent_errorIDGet(const Record_1422273d0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422273d0

// @f4 0x1422273d0
// Scaleform::GFx::AS3::Instances::fl_events::Event::eventPhaseGet   as3_obj_events_event.cpp:97
namespace f4m_1422273e0 {
struct Record_1422273e0
{
    unsigned char unknown[0x58];
    unsigned value;
};

void fl_events_Event_eventPhaseGet(const Record_1422273e0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422273e0

// @f4 0x142227a70
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::headingGet   as3_obj_events_geolocationevent.cpp:95
namespace f4m_142227a80 {
struct Record_142227a80
{
    unsigned char unknown[0x90];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_headingGet(const Record_142227a80* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142227a80

// @f4 0x142227a90
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::horizontalAccuracyGet   as3_obj_events_geolocationevent.cpp:109
namespace f4m_142227aa0 {
struct Record_142227aa0
{
    unsigned char unknown[0x78];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_horizontalAccuracyGet(const Record_142227aa0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142227aa0

// @f4 0x142227ec0
// Scaleform::GFx::AS3::Instances::fl_events::Event::isDefaultPrevented   as3_obj_events_event.cpp:182
namespace f4m_142227ed0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class Event
{
public:
    enum { Flag_IsDefaultPreventedValue = 0x04 };

    void isDefaultPrevented(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    uint32_t unk58;
    uint8_t flags;
};

// src: STRING "isDefaultPrevented" (method of the ActionScript class flash.events.Event)
void Event::isDefaultPrevented(bool& result)
{
    result = (flags & Flag_IsDefaultPreventedValue) != 0;
}

}
}
}
}
}
}   // namespace f4m_142227ed0

// @f4 0x142227ed0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::isPrimaryTouchPointGet   as3_obj_events_touchevent.cpp:176
namespace f4m_142227ee0 {
struct Record_142227ee0
{
    unsigned char unknown[0xac];
    unsigned char value;
};

void fl_events_TouchEvent_isPrimaryTouchPointGet(const Record_142227ee0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142227ee0

// @f4 0x142227ee0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::isPrimaryTouchPointSet   as3_obj_events_touchevent.cpp:183
namespace f4m_142227ef0 {
struct Record_142227ef0
{
    unsigned char unknown[0xac];
    unsigned char value;
};

void fl_events_TouchEvent_isPrimaryTouchPointSet(Record_142227ef0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142227ef0

// @f4 0x142227ef0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::isRelatedObjectInaccessibleGet   as3_obj_events_touchevent.cpp:190
namespace f4m_142227f00 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class TouchEvent
{
public:
    void isRelatedObjectInaccessibleGet(bool& result);
};

// src: STRING "isRelatedObjectInaccessible" (property getter of the ActionScript class flash.events.TouchEvent)
void TouchEvent::isRelatedObjectInaccessibleGet(bool& result)
{
    result = false;
}

}
}
}
}
}
}   // namespace f4m_142227f00

// @f4 0x142227f00
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::isRelatedObjectInaccessibleSet   as3_obj_events_touchevent.cpp:197
namespace f4m_142227f10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_events_TouchEvent_isRelatedObjectInaccessibleSet()
{
}
}   // namespace f4m_142227f10

// @f4 0x142227f10
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::keyCodeGet   as3_obj_events_focusevent.cpp:82
namespace f4m_142227f20 {
struct Record_142227f20
{
    unsigned char unknown[0x64];
    unsigned value;
};

void fl_events_FocusEvent_keyCodeGet(const Record_142227f20* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_142227f20

// @f4 0x142227f20
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::keyCodeGet   as3_obj_events_keyboardevent.cpp:149
namespace f4m_142227f30 {
struct Record_142227f30
{
    unsigned char unknown[0x68];
    unsigned value;
};

void fl_events_KeyboardEvent_keyCodeGet(const Record_142227f30* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_142227f30

// @f4 0x142227f30
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::keyCodeSet   as3_obj_events_focusevent.cpp:89
namespace f4m_142227f40 {
struct Record_142227f40
{
    unsigned char unknown[0x64];
    unsigned value;
};

void fl_events_FocusEvent_keyCodeSet(Record_142227f40* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142227f40

// @f4 0x142227f40
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::keyCodeSet   as3_obj_events_keyboardevent.cpp:155
namespace f4m_142227f50 {
struct Record_142227f50
{
    unsigned char unknown[0x68];
    unsigned value;
};

void fl_events_KeyboardEvent_keyCodeSet(Record_142227f50* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142227f50

// @f4 0x142227f80
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::keyLocationSet   as3_obj_events_keyboardevent.cpp:176
namespace f4m_142227f90 {
struct Record_142227f90
{
    unsigned char unknown[0x74];
    unsigned value;
};

void fl_events_KeyboardEvent_keyLocationSet(Record_142227f90* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142227f90

// @f4 0x142227f90
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::latitudeGet   as3_obj_events_geolocationevent.cpp:123
namespace f4m_142227fa0 {
struct Record_142227fa0
{
    unsigned char unknown[0x60];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_latitudeGet(const Record_142227fa0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142227fa0

// @f4 0x142228020
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::localXGet   as3_obj_events_gestureevent.cpp:148
namespace f4m_142228030 {
namespace Scaleform {
template <class T> inline T TwipsToPixels(T x) { return T(x * 0.05); }
namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
class GestureEvent {
public:
    char pad[0x68];
    double LocalX;
    void localXGet(double& result);
    void InitLocalCoords();
};
// src: PC_PDB_2019 0x142228030
void GestureEvent::localXGet(double& result)
{
    InitLocalCoords();
    result = TwipsToPixels(LocalX);
}
}}}}}
}   // namespace f4m_142228030

// @f4 0x142228060
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::localXGet   as3_obj_events_mouseevent.cpp:196
namespace f4m_142228070 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void localXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    double localX;
};

// src: STRING "localX" (property getter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::localXGet(double& result)
{
    result = localX * 0.05;   // twips to pixels
}

}
}
}
}
}
}   // namespace f4m_142228070

// @f4 0x142228080
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::localXGet   as3_obj_events_touchevent.cpp:204
namespace f4m_142228090 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl_events
				{
					class TouchEvent
					{
					public:
						void localXGet(double& result);

					protected:
						void InitLocalCoords();

					public:
						uint8_t unk00[0x70];
						double LocalX;  // 70
					};

					// src: PC_PDB_2019 0x142228090
					void TouchEvent::localXGet(double& result)
					{
						InitLocalCoords();
						result = LocalX * 0.05;
					}
				}
			}
		}
	}
}
}   // namespace f4m_142228090

// @f4 0x1422280c0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::localXSet   as3_obj_events_gestureevent.cpp:156
namespace f4m_1422280d0 {
// src: PC_PDB_2019 0x1422280d0
// GFx AS3 GestureEvent: setter for the local X coordinate, which the event stores in twips.
// The 2019 PDB names the twin TouchEvent::localXSet; this build's function is GestureEvent's
// (it calls GestureEvent::InitLocalCoords and writes LocalX at +0x68).

namespace Scaleform { namespace GFx { namespace AS3 {

// AS3 value; only passed by reference here.
class Value
{
public:
    unsigned long Flags;        // +0x00
    unsigned long long Bonus;   // +0x08
    void* Data;                 // +0x10
};

namespace Instances { namespace fl_events {

// Event state shared by the AS3 event classes.
class Event
{
public:
    unsigned char State[0x60];
};

class GestureEvent : public Event
{
public:
    void InitLocalCoords();
    void localXSet(Value const& result, double value);

    bool AltKey;        // +0x60
    bool CtrlKey;       // +0x61
    bool ShiftKey;      // +0x62
    bool CommandKey;    // +0x63
    bool ControlKey;    // +0x64
    double LocalX;      // +0x68
};

void GestureEvent::localXSet(Value const& result, double value)
{
    InitLocalCoords();
    LocalX = value * 20.0;
}

}}}}}
}   // namespace f4m_1422280d0

// @f4 0x1422280f0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::localXSet   as3_obj_events_mouseevent.cpp:203
namespace f4m_142228100 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void localXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    double localX;
};

// src: STRING "localX" (property setter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::localXSet(const Value&, double value)
{
    localX = value * 20.0;   // pixels to twips
}

}
}
}
}
}
}   // namespace f4m_142228100

// @f4 0x142228100
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::localXSet   as3_obj_events_touchevent.cpp:212
namespace f4m_142228110 {
// src: PC_PDB_2019 0x142228110
// TouchEvent::localXSet: refresh the local coordinates, then store the value scaled to twips.
void fl_events_TouchEvent_InitLocalCoords(void *self);

void fl_events_TouchEvent_localXSet(char *self, const void *result, double value)
{
	fl_events_TouchEvent_InitLocalCoords(self);
	*reinterpret_cast<double *>(self + 0x70) = value * 20.0;
}
}   // namespace f4m_142228110

// @f4 0x142228130
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::localYGet   as3_obj_events_gestureevent.cpp:164
namespace f4m_142228140 {
// src: PC_PDB_2019 0x142228140 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class GestureEvent
                    {
                    public:
                        void localYGet(double& result);
                        // src: PC_PDB_2019 0x142222370
                        void InitLocalCoords();

                        uint8_t unknown000[0x70];
                        double LocalY;
                    };

                    void GestureEvent::localYGet(double& result)
                    {
                        InitLocalCoords();
                        result = LocalY * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142228140

// @f4 0x142228170
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::localYGet   as3_obj_events_mouseevent.cpp:210
namespace f4m_142228180 {
struct Record_142228180 { unsigned char unknown[0x78]; double value; };

void fl_events_MouseEvent_localYGet(const Record_142228180* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228180

// @f4 0x142228190
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::localYGet   as3_obj_events_touchevent.cpp:220
namespace f4m_1422281a0 {
// src: PC_PDB_2019 0x1422281a0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class TouchEvent
                    {
                    public:
                        void localYGet(double& result);

                    protected:
                        // src: PC_PDB_2019 0x142222850
                        void InitLocalCoords();

                        uint8_t unknown000[0x78];
                        double LocalY;
                    };

                    void TouchEvent::localYGet(double& result)
                    {
                        InitLocalCoords();
                        result = LocalY * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422281a0

// @f4 0x1422281d0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::localYSet   as3_obj_events_gestureevent.cpp:172
namespace f4m_1422281e0 {
// Scaleform AS3 event objects live in the player's action-script object heap.
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An action-script value: a flag word, an 8-byte bonus slot and an 8-byte payload.
class Value
{
public:
    unsigned Flags;             // 0x00
    unsigned unk04;             // 0x04
    unsigned long long Bonus;   // 0x08
    unsigned long long v;       // 0x10
};

namespace Instances {
namespace fl_events {

// Gesture events own the helper that fills in the local coordinates from the
// stage coordinates; touch events call it instead of duplicating the maths.
class GestureEvent
{
public:
    void InitLocalCoords();
};

// src: PC_PDB_2019 0x1422281e0
class TouchEvent
{
public:
    unsigned long long unk00;   // 0x00
    unsigned long long unk08;   // 0x08
    unsigned long long unk10;   // 0x10
    unsigned long long unk18;   // 0x18
    unsigned long long unk20;   // 0x20
    unsigned long long unk28;   // 0x28
    unsigned long long unk30;   // 0x30
    unsigned long long unk38;   // 0x38
    unsigned long long unk40;   // 0x40
    unsigned long long unk48;   // 0x48
    unsigned long long unk50;   // 0x50
    unsigned long long unk58;   // 0x58
    unsigned long long unk60;   // 0x60
    unsigned long long unk68;   // 0x68
    double LocalY;              // 0x70
    double unk78;               // 0x78
    double unk80;               // 0x80
    double unk88;               // 0x88
    double unk90;               // 0x90
    double unk98;               // 0x98
    unsigned long long unkA0;   // 0xA0
    long TouchPointID;          // 0xA8
    bool PrimaryPoint;          // 0xAC
    bool LocalInitialized;      // 0xAD

    void localYSet(Value const& result, double value);
};

void TouchEvent::localYSet(Value const& result, double value)
{
    // Both classes derive from Event, so the shared helper operates on this object.
    reinterpret_cast<GestureEvent*>(this)->InitLocalCoords();

    // Action script works in pixels, the event records twips.
    LocalY = value * 20.0;
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422281e0

// @f4 0x142228200
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::localYSet   as3_obj_events_mouseevent.cpp:217
namespace f4m_142228210 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void localYSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    double localY;
};

// src: STRING "localY" (property setter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::localYSet(const Value&, double value)
{
    localY = value * 20.0;   // pixels to twips
}

}
}
}
}
}
}   // namespace f4m_142228210

// @f4 0x142228210
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::localYSet   as3_obj_events_touchevent.cpp:228
namespace f4m_142228220 {
// src: PC_PDB_2019 0x142228220
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::fl_events_TouchEvent_localYSet
// The setter refreshes the cached local coordinates, then stores the Y value
// converted to twips (20 twips per pixel).

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    uint8_t pad[32];
};

namespace Instances {
namespace fl_events {

class TouchEvent
{
public:
    void fl_events_TouchEvent_localYSet(Value const& result, double value);

protected:
    void InitLocalCoords();

private:
    uint8_t pad[0x78];
    double LocalY;
};

void TouchEvent::fl_events_TouchEvent_localYSet(Value const& result, double value)
{
    InitLocalCoords();
    LocalY = value * 20.0;
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142228220

// @f4 0x142228240
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::longitudeGet   as3_obj_events_geolocationevent.cpp:137
namespace f4m_142228250 {
struct Record_142228250
{
    unsigned char unknown[0x68];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_longitudeGet(const Record_142228250* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142228250

// @f4 0x142228260
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::offsetXGet   as3_obj_events_transformgestureevent.cpp:73
namespace f4m_142228270 {
// src: PC_PDB_2019 0x142228270 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class TransformGestureEvent
                    {
                    public:
                        void offsetXGet(double& result);

                    protected:
                        // src: PC_PDB_2019 0x142222c50
                        void InitLocalCoords();

                        uint8_t unknown000[0xa0];
                        double LocalOffsetX;
                    };

                    void TransformGestureEvent::offsetXGet(double& result)
                    {
                        InitLocalCoords();
                        result = LocalOffsetX * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142228270

// @f4 0x1422282a0
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::offsetXSet   as3_obj_events_transformgestureevent.cpp:81
namespace f4m_1422282b0 {
struct Object_1422282b0
{
    uint8_t unk00[0xa0];             
    double unkA0;                    
};

void fl_events_TransformGestureEvent_InitLocalCoords(Object_1422282b0* object, double x, double y);

void fl_events_TransformGestureEvent_offsetXSet(Object_1422282b0* object, double x, double y)
{
    fl_events_TransformGestureEvent_InitLocalCoords(object, x, y);
    object->unkA0 = y * 20.0;
}
}   // namespace f4m_1422282b0

// @f4 0x1422282e0
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::offsetYGet   as3_obj_events_transformgestureevent.cpp:89
namespace f4m_1422282f0 {
struct AnimationState_1422282f0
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
    uint64_t unka0;  
    double value;    
};

void fl_events_TransformGestureEvent_InitLocalCoords(AnimationState_1422282f0* state, double* out);

void fl_events_TransformGestureEvent_offsetYGet(AnimationState_1422282f0* state, double* out)
{
    fl_events_TransformGestureEvent_InitLocalCoords(state, out);
    *out = state->value * 0.05;
}
}   // namespace f4m_1422282f0

// @f4 0x142228320
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::offsetYSet   as3_obj_events_transformgestureevent.cpp:97
namespace f4m_142228330 {
struct State_142228330
{
    uint8_t unk00[0xa8];         
    double unkA8;                
};

void fl_events_TransformGestureEvent_InitLocalCoords(State_142228330* state, float weight, double seconds);

void fl_events_TransformGestureEvent_offsetYSet(State_142228330* state, float weight, double seconds)
{
    fl_events_TransformGestureEvent_InitLocalCoords(state, weight, seconds);
    state->unkA8 = seconds * 20.0;
}
}   // namespace f4m_142228330

// @f4 0x142228500
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::pressureGet   as3_obj_events_touchevent.cpp:236
namespace f4m_142228510 {
// src: PC_PDB_2019 0x142228510
//
// TouchEvent::pressureGet: hands the event's pressure value to the caller's
// out parameter. The event's base classes are not modelled here, so the value is
// reached by the offset it sits at.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_events
{
class TouchEvent
{
public:
	void pressureGet(double& result);
};

void TouchEvent::pressureGet(double& result)
{
	double* pPressure = (double*)((char*)this + 0xa0);
	result = *pPressure;
}
}
}
}
}
}
}   // namespace f4m_142228510

// @f4 0x142228510
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::pressureSet   as3_obj_events_touchevent.cpp:243
namespace f4m_142228520 {
struct Transform_142228520
{
    uint8_t unk00[0xa0];   
    double value;          
};

void fl_events_TouchEvent_pressureSet(Transform_142228520* self, double unused, double value)
{
    self->value = value;
}
}   // namespace f4m_142228520

// @f4 0x142228520
// Scaleform::GFx::AS3::Instances::fl_events::Event::preventDefault   as3_obj_events_event.cpp:189
namespace f4m_142228530 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value;

namespace Instances { namespace fl_events {

struct Event
{
    uint8_t unknown000[0x5c];
    uint8_t flags;
};

}}}}}

void fl_events_Event_preventDefault(Scaleform::GFx::AS3::Instances::fl_events::Event* object, const Scaleform::GFx::AS3::Value& result)
{
    if ((object->flags & 2) != 0)
        object->flags |= 4;
}
}   // namespace f4m_142228530

// @f4 0x142228860
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::rotationGet   as3_obj_events_transformgestureevent.cpp:105
namespace f4m_142228870 {
struct Record_142228870
{
    unsigned char unknown[0xc0];
    unsigned __int64 value;
};

void fl_events_TransformGestureEvent_rotationGet(const Record_142228870* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142228870

// @f4 0x142228870
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::rotationSet   as3_obj_events_transformgestureevent.cpp:112
namespace f4m_142228880 {
struct Record_142228880
{
    unsigned char unknown[0xc0];
    double value;
};

void fl_events_TransformGestureEvent_rotationSet(Record_142228880* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_142228880

// @f4 0x142228880
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::scaleXGet   as3_obj_events_transformgestureevent.cpp:119
namespace f4m_142228890 {
struct Record_142228890
{
    unsigned char unknown[0xb0];
    unsigned __int64 value;
};

void fl_events_TransformGestureEvent_scaleXGet(const Record_142228890* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142228890

// @f4 0x142228890
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::scaleXSet   as3_obj_events_transformgestureevent.cpp:126
namespace f4m_1422288a0 {
struct Record_1422288a0
{
    unsigned char unknown[0xb0];
    double value;
};

void fl_events_TransformGestureEvent_scaleXSet(Record_1422288a0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1422288a0

// @f4 0x1422288a0
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::scaleYGet   as3_obj_events_transformgestureevent.cpp:133
namespace f4m_1422288b0 {
struct Record_1422288b0
{
    unsigned char unknown[0xb8];
    unsigned __int64 value;
};

void fl_events_TransformGestureEvent_scaleYGet(const Record_1422288b0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1422288b0

// @f4 0x1422288b0
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::scaleYSet   as3_obj_events_transformgestureevent.cpp:140
namespace f4m_1422288c0 {
struct Record_1422288c0
{
    unsigned char unknown[0xb8];
    double value;
};

void fl_events_TransformGestureEvent_scaleYSet(Record_1422288c0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1422288c0

// @f4 0x142228a10
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::shiftKeyGet   as3_obj_events_focusevent.cpp:110
namespace f4m_142228a20 {
struct Record_142228a20
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void fl_events_FocusEvent_shiftKeyGet(const Record_142228a20* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142228a20

// @f4 0x142228a20
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::shiftKeyGet   as3_obj_events_gestureevent.cpp:211
namespace f4m_142228a30 {
struct Record_142228a30
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void fl_events_GestureEvent_shiftKeyGet(const Record_142228a30* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142228a30

// @f4 0x142228a30
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::shiftKeyGet   as3_obj_events_keyboardevent.cpp:183
namespace f4m_142228a40 {
struct Record_142228a40
{
    unsigned char unknown[0x72];
    unsigned char value;
};

void fl_events_KeyboardEvent_shiftKeyGet(const Record_142228a40* self, unsigned char* result)
{
    *result = self->value & 1;
}
}   // namespace f4m_142228a40

// @f4 0x142228a40
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::shiftKeyGet   as3_obj_events_mouseevent.cpp:237
namespace f4m_142228a50 {
struct Record_142228a50
{
    unsigned char unknown[0x86];
    unsigned char value;
};

void fl_events_MouseEvent_shiftKeyGet(const Record_142228a50* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142228a50

// @f4 0x142228a50
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::shiftKeyGet   as3_obj_events_touchevent.cpp:264
namespace f4m_142228a60 {
struct Record_142228a60
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void fl_events_TouchEvent_shiftKeyGet(const Record_142228a60* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142228a60

// @f4 0x142228a60
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::shiftKeySet   as3_obj_events_focusevent.cpp:117
namespace f4m_142228a70 {
struct Record_142228a70
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void fl_events_FocusEvent_shiftKeySet(Record_142228a70* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142228a70

// @f4 0x142228a70
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::shiftKeySet   as3_obj_events_gestureevent.cpp:218
namespace f4m_142228a80 {
struct Record_142228a80
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void fl_events_GestureEvent_shiftKeySet(Record_142228a80* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142228a80

// @f4 0x142228a80
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::shiftKeySet   as3_obj_events_keyboardevent.cpp:189
namespace f4m_142228a90 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_ShiftKey = 0x01 };

    void shiftKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "shiftKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::shiftKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_ShiftKey;
    else
        flags &= ~Flag_ShiftKey;
}

}
}
}
}
}
}   // namespace f4m_142228a90

// @f4 0x142228a90
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::shiftKeySet   as3_obj_events_mouseevent.cpp:244
namespace f4m_142228aa0 {
struct Record_142228aa0
{
    unsigned char unknown[0x86];
    unsigned char value;
};

void fl_events_MouseEvent_shiftKeySet(Record_142228aa0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142228aa0

// @f4 0x142228aa0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::shiftKeySet   as3_obj_events_touchevent.cpp:271
namespace f4m_142228ab0 {
struct Record_142228ab0
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void fl_events_TouchEvent_shiftKeySet(Record_142228ab0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142228ab0

// @f4 0x142228ab0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::sizeXGet   as3_obj_events_touchevent.cpp:278
namespace f4m_142228ac0 {
struct Object_142228ac0 {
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
    double value;     
};

void fl_events_TouchEvent_InitLocalCoords(Object_142228ac0* self);

void fl_events_TouchEvent_sizeXGet(Object_142228ac0* self, double* out)
{
    fl_events_TouchEvent_InitLocalCoords(self);
    double value = self->value;
    value *= 0.05;
    *out = value;
}
}   // namespace f4m_142228ac0

// @f4 0x142228af0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::sizeXSet   as3_obj_events_touchevent.cpp:286
namespace f4m_142228b00 {
// src: PC_PDB_2019 0x142228b00 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_events
                {
                    class TouchEvent
                    {
                    public:
                        void sizeXSet(const Value& result, double value);

                    protected:
                        // src: PC_PDB_2019 0x142222850
                        void InitLocalCoords();

                        uint8_t unknown000[0x80];
                        double SizeX;
                    };

                    void TouchEvent::sizeXSet(const Value& result, double value)
                    {
                        InitLocalCoords();
                        SizeX = value * 20.0;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142228b00

// @f4 0x142228b30
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::sizeYGet   as3_obj_events_touchevent.cpp:294
namespace f4m_142228b40 {
struct StatValueHolder_142228b40 {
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
    double value;   
};

void fl_events_TouchEvent_InitLocalCoords(StatValueHolder_142228b40* self, double* out);

void fl_events_TouchEvent_sizeYGet(StatValueHolder_142228b40* self, double* out)
{
    fl_events_TouchEvent_InitLocalCoords(self, out);
    *out = self->value * 0.05;
}
}   // namespace f4m_142228b40

// @f4 0x142228b70
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::sizeYSet   as3_obj_events_touchevent.cpp:302
namespace f4m_142228b80 {
namespace Scaleform {
template <class T> inline T PixelsToTwips(T x) { return T(x * 20); }
namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl_events {
class TouchEvent {
public:
    char pad[0x88];
    double SizeY;
    void sizeYSet(const Value& result, double value);
protected:
    void InitLocalCoords();
};
// src: PC_PDB_2019 0x142228b80
void TouchEvent::sizeYSet(const Value& result, double value)
{
    InitLocalCoords();
    SizeY = PixelsToTwips(value);
}
}}}}}
}   // namespace f4m_142228b80

// @f4 0x142228bb0
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::speedGet   as3_obj_events_geolocationevent.cpp:151
namespace f4m_142228bc0 {
struct Record_142228bc0
{
    unsigned char unknown[0x88];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_speedGet(const Record_142228bc0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142228bc0

// @f4 0x142228bd0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::stageXGet   as3_obj_events_gestureevent.cpp:225
namespace f4m_142228be0 {
struct Record_142228be0 { unsigned char unknown[0x78]; double value; };

void fl_events_GestureEvent_stageXGet(const Record_142228be0* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228be0

// @f4 0x142228d40
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::stageXGet   as3_obj_events_touchevent.cpp:310
namespace f4m_142228d50 {
struct Record_142228d50 { unsigned char unknown[0x90]; double value; };

void fl_events_TouchEvent_stageXGet(const Record_142228d50* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228d50

// @f4 0x142228d60
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::stageYGet   as3_obj_events_gestureevent.cpp:232
namespace f4m_142228d70 {
struct Record_142228d70 { unsigned char unknown[0x80]; double value; };

void fl_events_GestureEvent_stageYGet(const Record_142228d70* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228d70

// @f4 0x142228ed0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::stageYGet   as3_obj_events_touchevent.cpp:317
namespace f4m_142228ee0 {
struct Record_142228ee0 { unsigned char unknown[0x98]; double value; };

void fl_events_TouchEvent_stageYGet(const Record_142228ee0* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228ee0

// @f4 0x142228f10
// Scaleform::GFx::AS3::Instances::fl_events::Event::stopImmediatePropagation   as3_obj_events_event.cpp:197
namespace f4m_142228f20 {
struct Record_142228f20
{
    unsigned char unknown[0x5c];
    unsigned char value;
};

void fl_events_Event_stopImmediatePropagation(Record_142228f20* self)
{
    self->value |= 0x10;
}
}   // namespace f4m_142228f20

// @f4 0x142228f20
// Scaleform::GFx::AS3::Instances::fl_events::Event::stopPropagation   as3_obj_events_event.cpp:204
namespace f4m_142228f30 {
struct Record_142228f30
{
    unsigned char unknown[0x5c];
    unsigned char value;
};

void fl_events_Event_stopPropagation(Record_142228f30* self)
{
    self->value |= 8;
}
}   // namespace f4m_142228f30

// @f4 0x142228f30
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::tapLocalXGet   as3_obj_events_pressandtapgestureevent.cpp:65
namespace f4m_142228f40 {
void fl_events_PressAndTapGestureEvent_InitLocalCoords(void* object, double* out);

struct DoubleValueObject_142228f40 {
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
    double value;     
};

void fl_events_PressAndTapGestureEvent_tapLocalXGet(DoubleValueObject_142228f40* object, double* out)
{
    fl_events_PressAndTapGestureEvent_InitLocalCoords(object, out);
    *out = object->value * 0.05;
}
}   // namespace f4m_142228f40

// @f4 0x142228f70
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::tapLocalXSet   as3_obj_events_pressandtapgestureevent.cpp:73
namespace f4m_142228f80 {
struct Object_142228f80 {
    uint8_t unk00[0x90];                      
    double unk90;                             
};

void fl_events_PressAndTapGestureEvent_InitLocalCoords(Object_142228f80* obj, uint32_t arg2, double value);

void fl_events_PressAndTapGestureEvent_tapLocalXSet(Object_142228f80* obj, uint32_t arg2, double value)
{
    fl_events_PressAndTapGestureEvent_InitLocalCoords(obj, arg2, value);
    obj->unk90 = value * 20.0;
}
}   // namespace f4m_142228f80

// @f4 0x142228fb0
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::tapLocalYGet   as3_obj_events_pressandtapgestureevent.cpp:81
namespace f4m_142228fc0 {
// src: PC_PDB_2019 0x142228fc0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class PressAndTapGestureEvent
                    {
                    public:
                        void tapLocalYGet(double& result);

                    protected:
                        // src: PC_PDB_2019 0x1422225d0
                        void InitLocalCoords();

                        uint8_t unknown000[0x98];
                        double TapLocalY;
                    };

                    void PressAndTapGestureEvent::tapLocalYGet(double& result)
                    {
                        InitLocalCoords();
                        result = TapLocalY * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142228fc0

// @f4 0x142228ff0
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::tapLocalYSet   as3_obj_events_pressandtapgestureevent.cpp:89
namespace f4m_142229000 {
extern double DAT_142eb4330;

struct Object_142229000 {
    uint8_t unk00[0x98]; 
    double value;        
};

void fl_events_PressAndTapGestureEvent_InitLocalCoords(Object_142229000* self, double first, double second);

void fl_events_PressAndTapGestureEvent_tapLocalYSet(Object_142229000* self, double first, double second)
{
    fl_events_PressAndTapGestureEvent_InitLocalCoords(self, first, second);
    self->value = second * 20.0;
}
}   // namespace f4m_142229000

// @f4 0x142229030
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::tapStageXGet   as3_obj_events_pressandtapgestureevent.cpp:97
namespace f4m_142229040 {
struct Record_142229040 { unsigned char unknown[0xa0]; double value; };

void fl_events_PressAndTapGestureEvent_tapStageXGet(const Record_142229040* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142229040

// @f4 0x142229050
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::tapStageYGet   as3_obj_events_pressandtapgestureevent.cpp:104
namespace f4m_142229060 {
struct Record_142229060 { unsigned char unknown[0xa8]; double value; };

void fl_events_PressAndTapGestureEvent_tapStageYGet(const Record_142229060* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142229060

// @f4 0x142229070
// Scaleform::GFx::AS3::Instances::fl_events::Event::targetGet   as3_obj_events_event.cpp:103
namespace f4m_142229080 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_events {

class Event
{
public:
    void targetGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48;
    fl::Object* target;
};

// src: STRING "target" (property getter of the ActionScript class flash.events.Event)
void Event::targetGet(SPtr<fl::Object>& result)
{
    result.SetPtr(target);
}

}
}
}
}
}
}   // namespace f4m_142229080

// @f4 0x142229160
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::timestampGet   as3_obj_events_accelerometerevent.cpp:107
namespace f4m_142229170 {
struct Record_142229170
{
    unsigned char unknown[0x78];
    unsigned __int64 value;
};

void fl_events_AccelerometerEvent_timestampGet(const Record_142229170* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142229170

// @f4 0x142229170
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::timestampGet   as3_obj_events_geolocationevent.cpp:165
namespace f4m_142229180 {
struct Record_142229180
{
    unsigned char unknown[0x98];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_timestampGet(const Record_142229180* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142229180

// @f4 0x142229180
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::timestampSet   as3_obj_events_accelerometerevent.cpp:114
namespace f4m_142229190 {
struct Record_142229190
{
    unsigned char unknown[0x78];
    double value;
};

void fl_events_AccelerometerEvent_timestampSet(Record_142229190* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_142229190

// @f4 0x14222a800
// Scaleform::GFx::AS3::Instances::fl_events::IMEEvent::toString   as3_obj_events_imeevent.cpp:55
namespace f4m_14222a810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_events_IMEEvent_toString()
{
}
}   // namespace f4m_14222a810

// @f4 0x14222c450
// Scaleform::GFx::AS3::Instances::fl_events::TimerEvent::toString   as3_obj_events_timerevent.cpp:59
namespace f4m_14222c460 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_events_Event_toString();

void fl_events_TimerEvent_toString(void)
{
    fl_events_Event_toString();
    return;
}
}   // namespace f4m_14222c460

// @f4 0x14222d080
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::touchPointIDGet   as3_obj_events_touchevent.cpp:324
namespace f4m_14222d090 {
struct Record_14222d090
{
    unsigned char unknown[0xa8];
    unsigned value;
};

void fl_events_TouchEvent_touchPointIDGet(const Record_14222d090* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_14222d090

// @f4 0x14222d090
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::touchPointIDSet   as3_obj_events_touchevent.cpp:331
namespace f4m_14222d0a0 {
struct Record_14222d0a0
{
    unsigned char unknown[0xa8];
    unsigned value;
};

void fl_events_TouchEvent_touchPointIDSet(Record_14222d0a0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_14222d0a0

// @f4 0x14222d1d0
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::verticalAccuracyGet   as3_obj_events_geolocationevent.cpp:179
namespace f4m_14222d1e0 {
struct Record_14222d1e0
{
    unsigned char unknown[0x80];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_verticalAccuracyGet(const Record_14222d1e0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_14222d1e0
