#include "f4_common.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include <algorithm>
#include <string.h>

// @f4 0x1422469a0
// Scaleform::GFx::AS3::Instances::fl_display::AVM1Movie::AVM1Movie   as3_obj_display_avm1movie.cpp:37
namespace f4m_1422469b0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_display_DisplayObject_ctor(ConstructedObject* object);

extern const char DAT_142edb2c0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_display_AVM1Movie_ctor_3(ConstructedObject* object)
{
    fl_display_DisplayObject_ctor(object);
    object->vtable = &DAT_142edb2c0;
    return object;
}
}   // namespace f4m_1422469b0

// @f4 0x1422469d0
// Scaleform::GFx::AS3::ClassTraits::fl_display::ActionScriptVersion::ActionScriptVersion   as3_obj_display_actionscriptversion.cpp:57
namespace f4m_1422469e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edafe0[];
void fl_Object_ctor(void*);

void* fl_display_ActionScriptVersion_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edafe0;
    return apArg1;
}
}   // namespace f4m_1422469e0

// @f4 0x142246a00
// Scaleform::GFx::AS3::Classes::fl_display::ActionScriptVersion::ActionScriptVersion   as3_obj_display_actionscriptversion.cpp:37
namespace f4m_142246a10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
};

extern unsigned char DAT_142edb040[];
void AS3_Class_ctor(void*);

void* fl_display_ActionScriptVersion_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142edb040;
    apArg1->m50 = 2;
    apArg1->m54 = 3;
    return apArg1;
}
}   // namespace f4m_142246a10

// @f4 0x142246a90
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::Bitmap   as3_obj_display_bitmap.cpp:54
namespace f4m_142246aa0 {
extern uint8_t DAT_142edb5d0[];
extern void fl_display_DisplayObject_ctor(void);

uint64_t * fl_display_Bitmap_ctor_3(uint64_t *argument1)
{
  fl_display_DisplayObject_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edb5d0);
  argument1[0xe] = 0;
  *(uint32_t *)(argument1 + 0xf) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x7c) = 1;
  return argument1;
}
}   // namespace f4m_142246aa0

// @f4 0x142246ac0
// Scaleform::GFx::AS3::ClassTraits::fl_display::BitmapData::BitmapData   as3_obj_display_bitmapdata.cpp:1407
namespace f4m_142246ad0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edb570[];
void fl_Object_ctor(void*);

void* fl_display_BitmapData_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edb570;
    return apArg1;
}
}   // namespace f4m_142246ad0

// @f4 0x142246af0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::BitmapData::BitmapData   as3_obj_display_bitmapdata.cpp:1385
namespace f4m_142246b00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edb4f0[];
void fl_Object_ctor_2(void*);

void* fl_display_BitmapData_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142edb4f0;
    return apArg1;
}
}   // namespace f4m_142246b00

// @f4 0x142246b60
// Scaleform::GFx::AS3::ClassTraits::fl_display::BitmapDataChannel::BitmapDataChannel   as3_obj_display_bitmapdatachannel.cpp:61
namespace f4m_142246b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edbba0[];
void fl_Object_ctor(void*);

void* fl_display_BitmapDataChannel_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edbba0;
    return apArg1;
}
}   // namespace f4m_142246b70

// @f4 0x142246bd0
// Scaleform::GFx::AS3::ClassTraits::fl_display::BlendMode::BlendMode   as3_obj_display_blendmode.cpp:115
namespace f4m_142246be0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edb960[];
void fl_Object_ctor(void*);

void* fl_display_BlendMode_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edb960;
    return apArg1;
}
}   // namespace f4m_142246be0

// @f4 0x142246ce0
// Scaleform::GFx::AS3::ClassTraits::fl_display::CapsStyle::CapsStyle   as3_obj_display_capsstyle.cpp:59
namespace f4m_142246cf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edbd30[];
void fl_Object_ctor(void*);

void* fl_display_CapsStyle_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edbd30;
    return apArg1;
}
}   // namespace f4m_142246cf0

// @f4 0x142246fd0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::DisplayObjectContainer   as3_obj_display_displayobjectcontainer.cpp:99
namespace f4m_142246fe0 {
// src: PC_PDB_2019 0x142246fe0
extern void* DAT_142edbe60;
void fl_display_DisplayObject_ctor(void* self, void* traits);

struct DisplayObjectContainer
{
    void* vtable;
    char between[0x68];
    unsigned __int64 field70;
};

DisplayObjectContainer* fl_display_DisplayObjectContainer_ctor_3(DisplayObjectContainer* self, void* traits)
{
    fl_display_DisplayObject_ctor(self, traits);
    void* vtable = &DAT_142edbe60;
    unsigned __int64* field = &self->field70;
    *field = 0;
    self->vtable = vtable;
    return self;
}
}   // namespace f4m_142246fe0

// @f4 0x142247000
// Scaleform::GFx::AS3::ClassTraits::fl_display::FrameLabel::FrameLabel   as3_obj_display_framelabel.cpp:107
namespace f4m_142247010 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edcad0[];
void fl_Object_ctor(void*);

void* fl_display_FrameLabel_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edcad0;
    return apArg1;
}
}   // namespace f4m_142247010

// @f4 0x142247030
// Scaleform::GFx::AS3::InstanceTraits::fl_display::FrameLabel::FrameLabel   as3_obj_display_framelabel.cpp:85
namespace f4m_142247040 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edca50[];
void fl_Object_ctor_2(void*);

void* fl_display_FrameLabel_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142edca50;
    return apArg1;
}
}   // namespace f4m_142247040

// @f4 0x1422470c0
// Scaleform::GFx::AS3::ClassTraits::fl_display::GradientType::GradientType   as3_obj_display_gradienttype.cpp:57
namespace f4m_1422470d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edcb30[];
void fl_Object_ctor(void*);

void* fl_display_GradientType_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edcb30;
    return apArg1;
}
}   // namespace f4m_1422470d0

// @f4 0x1422470f0
// Scaleform::GFx::AS3::Classes::fl_display::GradientType::GradientType   as3_obj_display_gradienttype.cpp:37
namespace f4m_142247100 {
extern uint8_t DAT_142edcb90[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_GradientType_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edcb90);
  argument1[10] = (uint64_t)"linear";
  argument1[0xb] = (uint64_t)"radial";
  return argument1;
}
}   // namespace f4m_142247100

// @f4 0x142247130
// Scaleform::GFx::AS3::ClassTraits::fl_display::Graphics::Graphics   as3_obj_display_graphics.cpp:949
namespace f4m_142247140 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edcd90[];
void fl_Object_ctor(void*);

void* fl_display_Graphics_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edcd90;
    return apArg1;
}
}   // namespace f4m_142247140

// @f4 0x142247160
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Graphics::Graphics   as3_obj_display_graphics.cpp:927
namespace f4m_142247170 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edcd10[];
void fl_Object_ctor_2(void*);

void* fl_display_Graphics_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142edcd10;
    return apArg1;
}
}   // namespace f4m_142247170

// @f4 0x142247190
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::Graphics   as3_obj_display_graphics.cpp:109
namespace f4m_1422471a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char DAT_142edcc70[];
void fl_Object_ctor_3(void*);

void* fl_display_Graphics_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142edcc70;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace f4m_1422471a0

// @f4 0x1422471c0
// Scaleform::GFx::AS3::ClassTraits::fl_display::GraphicsPath::GraphicsPath   as3_obj_display_graphicspath.cpp:226
namespace f4m_1422471d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edd2c0[];
void fl_Object_ctor(void*);

void* fl_display_GraphicsPath_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edd2c0;
    return apArg1;
}
}   // namespace f4m_1422471d0

// @f4 0x1422471f0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::GraphicsPath::GraphicsPath   as3_obj_display_graphicspath.cpp:204
namespace f4m_142247200 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edd240[];
void fl_Object_ctor_2(void*);

void* fl_display_GraphicsPath_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142edd240;
    return apArg1;
}
}   // namespace f4m_142247200

// @f4 0x142247280
// Scaleform::GFx::AS3::ClassTraits::fl_display::GraphicsPathCommand::GraphicsPathCommand   as3_obj_display_graphicspathcommand.cpp:67
namespace f4m_142247290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edcf40[];
void fl_Object_ctor(void*);

void* fl_display_GraphicsPathCommand_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edcf40;
    return apArg1;
}
}   // namespace f4m_142247290

// @f4 0x1422472b0
// Scaleform::GFx::AS3::Classes::fl_display::GraphicsPathCommand::GraphicsPathCommand   as3_obj_display_graphicspathcommand.cpp:42
namespace f4m_1422472c0 {
extern uint8_t DAT_142edcfa0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_GraphicsPathCommand_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edcfa0);
  *(uint32_t *)(argument1 + 10) = 6;
  *(uint32_t *)((int64_t)argument1 + 0x54) = 3;
  *(uint32_t *)(argument1 + 0xb) = 2;
  *(uint64_t *)((int64_t)argument1 + 0x5c) = 1;
  *(uint32_t *)((int64_t)argument1 + 100) = 5;
  *(uint32_t *)(argument1 + 0xd) = 4;
  return argument1;
}
}   // namespace f4m_1422472c0

// @f4 0x142247300
// Scaleform::GFx::AS3::ClassTraits::fl_display::GraphicsPathWinding::GraphicsPathWinding   as3_obj_display_graphicspathwinding.cpp:57
namespace f4m_142247310 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edd070[];
void fl_Object_ctor(void*);

void* fl_display_GraphicsPathWinding_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edd070;
    return apArg1;
}
}   // namespace f4m_142247310

// @f4 0x142247330
// Scaleform::GFx::AS3::Classes::fl_display::GraphicsPathWinding::GraphicsPathWinding   as3_obj_display_graphicspathwinding.cpp:37
namespace f4m_142247340 {
extern uint8_t DAT_142edd0d0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_GraphicsPathWinding_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edd0d0);
  argument1[10] = (uint64_t)"evenOdd";
  argument1[0xb] = (uint64_t)"nonZero";
  return argument1;
}
}   // namespace f4m_142247340

// @f4 0x142247370
// Scaleform::GFx::AS3::ClassTraits::fl_display::IBitmapDrawable::IBitmapDrawable   as3_obj_display_ibitmapdrawable.cpp:37
namespace f4m_142247380 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edb900[];
void fl_Object_ctor(void*);

void* fl_display_IBitmapDrawable_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edb900;
    return apArg1;
}
}   // namespace f4m_142247380

// @f4 0x1422473a0
// Scaleform::GFx::AS3::ClassTraits::fl_display::IGraphicsData::IGraphicsData   as3_obj_display_igraphicsdata.cpp:37
namespace f4m_1422473b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edcee0[];
void fl_Object_ctor(void*);

void* fl_display_IGraphicsData_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edcee0;
    return apArg1;
}
}   // namespace f4m_1422473b0

// @f4 0x1422473d0
// Scaleform::GFx::AS3::ClassTraits::fl_display::IGraphicsPath::IGraphicsPath   as3_obj_display_igraphicspath.cpp:37
namespace f4m_1422473e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edce80[];
void fl_Object_ctor(void*);

void* fl_display_IGraphicsPath_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edce80;
    return apArg1;
}
}   // namespace f4m_1422473e0

// @f4 0x142247540
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::InteractiveObject   as3_obj_display_interactiveobject.cpp:63
namespace f4m_142247550 {
extern uint8_t DAT_142edb760[];
extern void fl_display_DisplayObject_ctor(void);

uint64_t * fl_display_InteractiveObject_ctor_3(uint64_t *argument1)
{
  fl_display_DisplayObject_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edb760);
  argument1[0xe] = 0;
  return argument1;
}
}   // namespace f4m_142247550

// @f4 0x142247570
// Scaleform::GFx::AS3::ClassTraits::fl_display::InterpolationMethod::InterpolationMethod   as3_obj_display_interpolationmethod.cpp:57
namespace f4m_142247580 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edd340[];
void fl_Object_ctor(void*);

void* fl_display_InterpolationMethod_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edd340;
    return apArg1;
}
}   // namespace f4m_142247580

// @f4 0x1422475e0
// Scaleform::GFx::AS3::ClassTraits::fl_display::JointStyle::JointStyle   as3_obj_display_jointstyle.cpp:59
namespace f4m_1422475f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edd470[];
void fl_Object_ctor(void*);

void* fl_display_JointStyle_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edd470;
    return apArg1;
}
}   // namespace f4m_1422475f0

// @f4 0x142247660
// Scaleform::GFx::AS3::ClassTraits::fl_display::LineScaleMode::LineScaleMode   as3_obj_display_linescalemode.cpp:61
namespace f4m_142247670 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edd5a0[];
void fl_Object_ctor(void*);

void* fl_display_LineScaleMode_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edd5a0;
    return apArg1;
}
}   // namespace f4m_142247670

// @f4 0x142247740
// Scaleform::GFx::AS3::Instances::fl_display::Loader::Loader   as3_obj_display_loader.cpp:73
namespace f4m_142247750 {
struct ConstructedObject;
void fl_display_DisplayObject_ctor(ConstructedObject*);

extern const char DAT_142edbff0;

struct Object_142247750;

struct VtableSlot_142247750 {
    const void* value;
};

struct Object_142247750 {
    const void* vtable;
    uint8_t unk08[0x70 - 0x08];
    uint64_t unk70;
    uint64_t unk78;
};

Object_142247750* fl_display_Loader_ctor_3(Object_142247750* object)
{
    fl_display_DisplayObject_ctor((ConstructedObject*)object);
    uint64_t zero = 0;
    const void** vtableSlot = &object->vtable;
    object->unk70 = zero;
    *vtableSlot = &DAT_142edbff0;
    object->unk78 = zero;
    return object;
}
}   // namespace f4m_142247750

// @f4 0x1422477a0
// Scaleform::GFx::AS3::Classes::fl_display::LoaderInfo::LoaderInfo   as3_obj_display_loaderinfo.cpp:519
namespace f4m_1422477b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edc560[];
void AS3_Class_ctor(void*);

void* fl_display_LoaderInfo_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142edc560;
    return apArg1;
}
}   // namespace f4m_1422477b0

// @f4 0x1422477d0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::LoaderInfo::LoaderInfo   as3_obj_display_loaderinfo.cpp:499
namespace f4m_1422477e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edc480[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_display_LoaderInfo_ctor_3(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142edc480;
    return apArg1;
}
}   // namespace f4m_1422477e0

// @f4 0x142247990
// Scaleform::GFx::AS3::ClassTraits::fl_display::PixelSnapping::PixelSnapping   as3_obj_display_pixelsnapping.cpp:59
namespace f4m_1422479a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ede0a0[];
void fl_Object_ctor(void*);

void* fl_display_PixelSnapping_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ede0a0;
    return apArg1;
}
}   // namespace f4m_1422479a0

// @f4 0x142247a10
// Scaleform::GFx::AS3::ClassTraits::fl_display::SWFVersion::SWFVersion   as3_obj_display_swfversion.cpp:71
namespace f4m_142247a20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edf260[];
void fl_Object_ctor(void*);

void* fl_display_SWFVersion_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edf260;
    return apArg1;
}
}   // namespace f4m_142247a20

// @f4 0x142247a40
// Scaleform::GFx::AS3::Classes::fl_display::SWFVersion::SWFVersion   as3_obj_display_swfversion.cpp:44
namespace f4m_142247a50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
};

extern unsigned char DAT_142edf2c0[];
void AS3_Class_ctor(void*);

void* fl_display_SWFVersion_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142edf2c0;
    apArg1->m50 = 1;
    apArg1->m54 = 2;
    apArg1->m58 = 3;
    apArg1->m5c = 4;
    apArg1->m60 = 5;
    apArg1->m64 = 6;
    apArg1->m68 = 7;
    apArg1->m6c = 8;
    apArg1->m70 = 9;
    return apArg1;
}
}   // namespace f4m_142247a50

// @f4 0x142247aa0
// Scaleform::GFx::AS3::ClassTraits::fl_display::Scene::Scene   as3_obj_display_scene.cpp:192
namespace f4m_142247ab0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ede020[];
void fl_Object_ctor(void*);

void* fl_display_Scene_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ede020;
    return apArg1;
}
}   // namespace f4m_142247ab0

// @f4 0x142247ad0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Scene::Scene   as3_obj_display_scene.cpp:170
namespace f4m_142247ae0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eddfa0[];
void fl_Object_ctor_2(void*);

void* fl_display_Scene_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142eddfa0;
    return apArg1;
}
}   // namespace f4m_142247ae0

// @f4 0x142247b00
// Scaleform::GFx::AS3::Instances::fl_display::Scene::Scene   as3_obj_display_scene.cpp:48
namespace f4m_142247b10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char DAT_142eddf00[];
void fl_Object_ctor_3(void*);

void* fl_display_Scene_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142eddf00;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace f4m_142247b10

// @f4 0x142247b30
// Scaleform::GFx::AS3::ClassTraits::fl_display::Shader::Shader   as3_obj_display_shader.cpp:63
namespace f4m_142247b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edf3f0[];
void fl_Object_ctor(void*);

void* fl_display_Shader_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edf3f0;
    return apArg1;
}
}   // namespace f4m_142247b40

// @f4 0x142247bf0
// Scaleform::GFx::AS3::Instances::fl_display::Shape::Shape   as3_obj_display_shape.cpp:44
namespace f4m_142247c00 {
extern uint8_t DAT_142ede1f0[];
extern void fl_display_DisplayObject_ctor(void);

uint64_t * fl_display_Shape_ctor_3(uint64_t *argument1)
{
  fl_display_DisplayObject_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ede1f0);
  argument1[0xe] = 0;
  return argument1;
}
}   // namespace f4m_142247c00

// @f4 0x142247c80
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::SimpleButton   as3_obj_display_simplebutton.cpp:75
namespace f4m_142247c90 {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    char pad8[0x68];
    void* m70; // +0x70
    void* __restrict m78; // +0x78
    void* __restrict m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
};

extern bool DAT_142ede380[];
void fl_display_DisplayObject_ctor(void*);

void* fl_display_SimpleButton_ctor_3(Object* apArg1)
{
    fl_display_DisplayObject_ctor(apArg1);
    apArg1->m70 = 0;
    (&apArg1->m0)[0] = DAT_142ede380;
    apArg1->m78 = 0;
    (&apArg1->m80)[0] = 0;
    apArg1->m88 = 0;
    (&apArg1->m90)[0] = 0;
    return apArg1;
}
}   // namespace f4m_142247c90

// @f4 0x142247cc0
// Scaleform::GFx::AS3::ClassTraits::fl_display::SpreadMethod::SpreadMethod   as3_obj_display_spreadmethod.cpp:59
namespace f4m_142247cd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ede5b0[];
void fl_Object_ctor(void*);

void* fl_display_SpreadMethod_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ede5b0;
    return apArg1;
}
}   // namespace f4m_142247cd0

// @f4 0x142247da0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::Sprite   as3_obj_display_sprite.cpp:75
namespace f4m_142247db0 {
struct ConstructedObject;
void fl_display_DisplayObject_ctor(ConstructedObject*);

extern const char DAT_142eddbc0;

struct Object_142247db0;

struct VtableSlot_142247db0 {
    const void* value;
};

struct Object_142247db0 {
    const void* vtable;
    uint8_t unk08[0x70 - 0x08];
    uint64_t unk70;
    uint64_t unk78;
};

Object_142247db0* fl_display_Sprite_ctor_3(Object_142247db0* object)
{
    fl_display_DisplayObject_ctor((ConstructedObject*)object);
    uint64_t zero = 0;
    const void** vtableSlot = &object->vtable;
    object->unk70 = zero;
    *vtableSlot = &DAT_142eddbc0;
    object->unk78 = zero;
    return object;
}
}   // namespace f4m_142247db0

// @f4 0x142247e00
// Scaleform::GFx::AS3::Classes::fl_display::Stage::Stage   as3_obj_display_stage.cpp:808
namespace f4m_142247e10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edc310[];
void AS3_Class_ctor(void*);

void* fl_display_Stage_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142edc310;
    return apArg1;
}
}   // namespace f4m_142247e10

// @f4 0x142247e60
// Scaleform::GFx::AS3::Instances::fl_display::Stage::Stage   as3_obj_display_stage.cpp:151
namespace f4m_142247e70 {
// src: PC_PDB_2019 0x142247e70
// Constructs the AS3 Stage object over the given instance traits.

extern void* DAT_142edc180;
void fl_display_DisplayObject_ctor(void* self, void* traits);

struct Stage
{
    void* vtable;
    char between[0x68];
    unsigned __int64 field70;
};

Stage* fl_display_Stage_ctor_4(Stage* self, void* traits)
{
    fl_display_DisplayObject_ctor(self, traits);
    void* vtable = &DAT_142edc180;
    unsigned __int64* field = &self->field70;
    *field = 0;
    self->vtable = vtable;
    return self;
}
}   // namespace f4m_142247e70

// @f4 0x142247e90
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageAlign::StageAlign   as3_obj_display_stagealign.cpp:69
namespace f4m_142247ea0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eded60[];
void fl_Object_ctor(void*);

void* fl_display_StageAlign_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142eded60;
    return apArg1;
}
}   // namespace f4m_142247ea0

// @f4 0x142247ec0
// Scaleform::GFx::AS3::Classes::fl_display::StageAlign::StageAlign   as3_obj_display_stagealign.cpp:43
namespace f4m_142247ed0 {
extern uint8_t DAT_142c5f424[];
extern uint8_t DAT_142c5f428[];
extern uint8_t DAT_142c5f438[];
extern uint8_t DAT_142c5f44c[];
extern uint8_t DAT_142ede818[];
extern uint8_t DAT_142ededc0[];
extern uint8_t DAT_142edee88[];
extern uint8_t DAT_142edee8c[];
extern uint8_t DAT_142edee90[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_StageAlign_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ededc0);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142c5f438);
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142edee88);
  argument1[0xc] = reinterpret_cast<uint64_t>(DAT_142edee8c);
  argument1[0xd] = reinterpret_cast<uint64_t>(DAT_142c5f424);
  argument1[0xe] = reinterpret_cast<uint64_t>(DAT_142c5f428);
  argument1[0xf] = reinterpret_cast<uint64_t>(DAT_142c5f44c);
  argument1[0x10] = reinterpret_cast<uint64_t>(DAT_142edee90);
  argument1[0x11] = reinterpret_cast<uint64_t>(DAT_142ede818);
  return argument1;
}
}   // namespace f4m_142247ed0

// @f4 0x142247f40
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageDisplayState::StageDisplayState   as3_obj_display_stagedisplaystate.cpp:59
namespace f4m_142247f50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edeea0[];
void fl_Object_ctor(void*);

void* fl_display_StageDisplayState_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edeea0;
    return apArg1;
}
}   // namespace f4m_142247f50

// @f4 0x142247fc0
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageQuality::StageQuality   as3_obj_display_stagequality.cpp:61
namespace f4m_142247fd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edefe0[];
void fl_Object_ctor(void*);

void* fl_display_StageQuality_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edefe0;
    return apArg1;
}
}   // namespace f4m_142247fd0

// @f4 0x142248040
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageScaleMode::StageScaleMode   as3_obj_display_stagescalemode.cpp:61
namespace f4m_142248050 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edf130[];
void fl_Object_ctor(void*);

void* fl_display_StageScaleMode_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edf130;
    return apArg1;
}
}   // namespace f4m_142248050

// @f4 0x14224a530
// Scaleform::GFx::AS3::UnboxArgV5<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long>::
namespace f4m_14224a540 {
// src: PC_PDB_2019 0x14224a540
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void AS3_UnboxArgV5_dtor_2(Scaleform::GFx::AS3::UnboxArgV5<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long>* p)
{
    p->~UnboxArgV5();
}
}   // namespace f4m_14224a540

// @f4 0x14224a680
// Scaleform::GFx::AS3::ClassTraits::fl_display::ActionScriptVersion::~ActionScriptVersion
namespace f4m_14224a690 {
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

struct __declspec(novtable) TraitsSub_14224a690 : public Traits {
    virtual ~TraitsSub_14224a690();
};

TraitsSub_14224a690::~TraitsSub_14224a690() {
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
}   // namespace f4m_14224a690

// @f4 0x14224a7b0
// Scaleform::GFx::AS3::ClassTraits::fl_display::BitmapData::~BitmapData
namespace f4m_14224a7c0 {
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

struct __declspec(novtable) TraitsSub_14224a7c0 : public Traits {
    virtual ~TraitsSub_14224a7c0();
};

TraitsSub_14224a7c0::~TraitsSub_14224a7c0() {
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
}   // namespace f4m_14224a7c0

// @f4 0x14224a820
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::~BitmapData   as3_obj_display_bitmapdata.cpp:1122
namespace f4m_14224a830 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    Object2* m48; // +0x48
    void* m50; // +0x50
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

extern unsigned char DAT_142edb450[];
void AS3_Instance_dtor(void*);
void GFx_Resource_Release(void*);

void fl_display_BitmapData_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142edb450;
    if (apArg1->m50 != 0)
    {
        GFx_Resource_Release(apArg1->m50);
    }
    if (apArg1->m48 != 0)
    {
        apArg1->m48->vf2();
    }
    if (apArg1->m40 != 0)
    {
        GFx_Resource_Release(apArg1->m40);
    }
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_14224a830

// @f4 0x14224a870
// Scaleform::GFx::AS3::ClassTraits::fl_display::BitmapDataChannel::~BitmapDataChannel
namespace f4m_14224a880 {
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

struct __declspec(novtable) TraitsSub_14224a880 : public Traits {
    virtual ~TraitsSub_14224a880();
};

TraitsSub_14224a880::~TraitsSub_14224a880() {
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
}   // namespace f4m_14224a880

// @f4 0x14224a8e0
// Scaleform::GFx::AS3::ClassTraits::fl_display::BlendMode::~BlendMode
namespace f4m_14224a8f0 {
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

struct __declspec(novtable) TraitsSub_14224a8f0 : public Traits {
    virtual ~TraitsSub_14224a8f0();
};

TraitsSub_14224a8f0::~TraitsSub_14224a8f0() {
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
}   // namespace f4m_14224a8f0

// @f4 0x14224ac30
// Scaleform::GFx::AS3::ClassTraits::fl_display::FrameLabel::~FrameLabel
namespace f4m_14224ac40 {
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

struct __declspec(novtable) TraitsSub_14224ac40 : public Traits {
    virtual ~TraitsSub_14224ac40();
};

TraitsSub_14224ac40::~TraitsSub_14224ac40() {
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
}   // namespace f4m_14224ac40

// @f4 0x14224ace0
// Scaleform::GFx::AS3::ClassTraits::fl_display::GradientType::~GradientType
namespace f4m_14224acf0 {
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

struct __declspec(novtable) TraitsSub_14224acf0 : public Traits {
    virtual ~TraitsSub_14224acf0();
};

TraitsSub_14224acf0::~TraitsSub_14224acf0() {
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
}   // namespace f4m_14224acf0

// @f4 0x14224ad50
// Scaleform::GFx::AS3::ClassTraits::fl_display::Graphics::~Graphics
namespace f4m_14224ad60 {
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

struct __declspec(novtable) TraitsSub_14224ad60 : public Traits {
    virtual ~TraitsSub_14224ad60();
};

TraitsSub_14224ad60::~TraitsSub_14224ad60() {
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
}   // namespace f4m_14224ad60

// @f4 0x14224adf0
// Scaleform::GFx::AS3::ClassTraits::fl_display::GraphicsPath::~GraphicsPath
namespace f4m_14224ae00 {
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

struct __declspec(novtable) TraitsSub_14224ae00 : public Traits {
    virtual ~TraitsSub_14224ae00();
};

TraitsSub_14224ae00::~TraitsSub_14224ae00() {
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
}   // namespace f4m_14224ae00

// @f4 0x14224aef0
// Scaleform::GFx::AS3::ClassTraits::fl_display::GraphicsPathCommand::~GraphicsPathCommand
namespace f4m_14224af00 {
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

struct __declspec(novtable) TraitsSub_14224af00 : public Traits {
    virtual ~TraitsSub_14224af00();
};

TraitsSub_14224af00::~TraitsSub_14224af00() {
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
}   // namespace f4m_14224af00

// @f4 0x14224af60
// Scaleform::GFx::AS3::ClassTraits::fl_display::GraphicsPathWinding::~GraphicsPathWinding
namespace f4m_14224af70 {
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

struct __declspec(novtable) TraitsSub_14224af70 : public Traits {
    virtual ~TraitsSub_14224af70();
};

TraitsSub_14224af70::~TraitsSub_14224af70() {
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
}   // namespace f4m_14224af70

// @f4 0x14224afd0
// Scaleform::GFx::AS3::ClassTraits::fl_display::IBitmapDrawable::~IBitmapDrawable
namespace f4m_14224afe0 {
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

struct __declspec(novtable) TraitsSub_14224afe0 : public Traits {
    virtual ~TraitsSub_14224afe0();
};

TraitsSub_14224afe0::~TraitsSub_14224afe0() {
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
}   // namespace f4m_14224afe0

// @f4 0x14224b030
// Scaleform::GFx::AS3::ClassTraits::fl_display::IGraphicsData::~IGraphicsData
namespace f4m_14224b040 {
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

struct __declspec(novtable) TraitsSub_14224b040 : public Traits {
    virtual ~TraitsSub_14224b040();
};

TraitsSub_14224b040::~TraitsSub_14224b040() {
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
}   // namespace f4m_14224b040

// @f4 0x14224b090
// Scaleform::GFx::AS3::ClassTraits::fl_display::IGraphicsPath::~IGraphicsPath
namespace f4m_14224b0a0 {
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

struct __declspec(novtable) TraitsSub_14224b0a0 : public Traits {
    virtual ~TraitsSub_14224b0a0();
};

TraitsSub_14224b0a0::~TraitsSub_14224b0a0() {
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
}   // namespace f4m_14224b0a0

// @f4 0x14224b160
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::~InteractiveObject   as3_obj_display_interactiveobject.cpp:198
namespace f4m_14224b170 {
extern void* DAT_142edb760;

void fl_display_DisplayObject_dtor(void* object);
void AS3_RefCountBaseGC_ReleaseInternal(void* object);

struct RefCounted_14224b170
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;     
    uint32_t unk24;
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
};

void fl_display_InteractiveObject_dtor(RefCounted_14224b170* object)
{
    *(void**)object = &DAT_142edb760;

    uint64_t handle = object->unk70;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk70 = handle - 1;
            fl_display_DisplayObject_dtor(object);
            return;
        }

        RefCounted_14224b170* inner = (RefCounted_14224b170*)handle;
        uint32_t count = inner->flags;
        if ((count & 0x3fffff) != 0)
        {
            inner->flags = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(inner);
        }
    }

    fl_display_DisplayObject_dtor(object);
}
}   // namespace f4m_14224b170

// @f4 0x14224b1c0
// Scaleform::GFx::AS3::ClassTraits::fl_display::InterpolationMethod::~InterpolationMethod
namespace f4m_14224b1d0 {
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

struct __declspec(novtable) TraitsSub_14224b1d0 : public Traits {
    virtual ~TraitsSub_14224b1d0();
};

TraitsSub_14224b1d0::~TraitsSub_14224b1d0() {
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
}   // namespace f4m_14224b1d0

// @f4 0x14224b230
// Scaleform::GFx::AS3::ClassTraits::fl_display::JointStyle::~JointStyle
namespace f4m_14224b240 {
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

struct __declspec(novtable) TraitsSub_14224b240 : public Traits {
    virtual ~TraitsSub_14224b240();
};

TraitsSub_14224b240::~TraitsSub_14224b240() {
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
}   // namespace f4m_14224b240

// @f4 0x14224b2a0
// Scaleform::GFx::AS3::ClassTraits::fl_display::LineScaleMode::~LineScaleMode
namespace f4m_14224b2b0 {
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

struct __declspec(novtable) TraitsSub_14224b2b0 : public Traits {
    virtual ~TraitsSub_14224b2b0();
};

TraitsSub_14224b2b0::~TraitsSub_14224b2b0() {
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
}   // namespace f4m_14224b2b0

// @f4 0x14224b650
// Scaleform::GFx::AS3::ClassTraits::fl_display::PixelSnapping::~PixelSnapping
namespace f4m_14224b660 {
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

struct __declspec(novtable) TraitsSub_14224b660 : public Traits {
    virtual ~TraitsSub_14224b660();
};

TraitsSub_14224b660::~TraitsSub_14224b660() {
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
}   // namespace f4m_14224b660

// @f4 0x14224b730
// Scaleform::GFx::AS3::ClassTraits::fl_display::Scene::~Scene
namespace f4m_14224b740 {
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

struct __declspec(novtable) TraitsSub_14224b740 : public Traits {
    virtual ~TraitsSub_14224b740();
};

TraitsSub_14224b740::~TraitsSub_14224b740() {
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
}   // namespace f4m_14224b740

// @f4 0x14224b7a0
// Scaleform::GFx::AS3::Instances::fl_display::Scene::~Scene
namespace f4m_14224b7b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

void AS3_Instance_dtor(void*);
void Scaleform_RefCountNTSImpl_Release(void*);

void fl_display_Scene_dtor(Object* apArg1)
{
    if (apArg1->m48 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m48);
    }
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_14224b7b0

// @f4 0x14224b7d0
// Scaleform::GFx::AS3::ClassTraits::fl_display::Shader::~Shader
namespace f4m_14224b7e0 {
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

struct __declspec(novtable) TraitsSub_14224b7e0 : public Traits {
    virtual ~TraitsSub_14224b7e0();
};

TraitsSub_14224b7e0::~TraitsSub_14224b7e0() {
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
}   // namespace f4m_14224b7e0

// @f4 0x14224b900
// Scaleform::GFx::AS3::Instances::fl_display::Shape::~Shape   as3_obj_display_shape.cpp:75
namespace f4m_14224b910 {
extern void* DAT_142ede1f0;

void fl_display_DisplayObject_dtor(void* object);
void AS3_RefCountBaseGC_ReleaseInternal(void* object);

struct RefCounted_14224b910
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;     
    uint32_t unk24;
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
};

void fl_display_Shape_dtor(RefCounted_14224b910* object)
{
    *(void**)object = &DAT_142ede1f0;

    uint64_t handle = object->unk70;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk70 = handle - 1;
            fl_display_DisplayObject_dtor(object);
            return;
        }

        RefCounted_14224b910* inner = (RefCounted_14224b910*)handle;
        uint32_t count = inner->flags;
        if ((count & 0x3fffff) != 0)
        {
            inner->flags = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(inner);
        }
    }

    fl_display_DisplayObject_dtor(object);
}
}   // namespace f4m_14224b910

// @f4 0x14224b9d0
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::~SimpleButton
namespace f4m_14224b9e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x70];
    Object6* m70;
    Object5* m78;
    Object4* m80;
    Object3* m88;
    Object2* m90;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object6
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char DAT_142edb760[];
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void fl_display_DisplayObject_dtor(void*);

void fl_display_SimpleButton_dtor(Object* apArg1)
{
    if (apArg1->m90 != 0)
    {
        if ((((unsigned __int64)apArg1->m90) & 1) != 0)
        {
            apArg1->m90 = (Object2*)((uint8_t*)apArg1->m90 - 1);
        }
        else
        {
            if ((apArg1->m90->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m90;
                apArg1->m90->m20 = apArg1->m90->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    if (apArg1->m88 != 0)
    {
        if ((((unsigned __int64)apArg1->m88) & 1) != 0)
        {
            apArg1->m88 = (Object3*)((uint8_t*)apArg1->m88 - 1);
        }
        else
        {
            if ((apArg1->m88->m20 & 0x3fffff) != 0)
            {
                void* value5 = apArg1->m88;
                apArg1->m88->m20 = apArg1->m88->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value5);
            }
        }
    }
    if (apArg1->m80 != 0)
    {
        if ((((unsigned __int64)apArg1->m80) & 1) != 0)
        {
            apArg1->m80 = (Object4*)((uint8_t*)apArg1->m80 - 1);
        }
        else
        {
            if ((apArg1->m80->m20 & 0x3fffff) != 0)
            {
                void* value8 = apArg1->m80;
                apArg1->m80->m20 = apArg1->m80->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value8);
            }
        }
    }
    if (apArg1->m78 != 0)
    {
        if ((((unsigned __int64)apArg1->m78) & 1) != 0)
        {
            apArg1->m78 = (Object5*)((uint8_t*)apArg1->m78 - 1);
        }
        else
        {
            if ((apArg1->m78->m20 & 0x3fffff) != 0)
            {
                void* value11 = apArg1->m78;
                apArg1->m78->m20 = apArg1->m78->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value11);
            }
        }
    }
    ((void**)apArg1)[0] = DAT_142edb760;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object6*)((uint8_t*)apArg1->m70 - 1);
            fl_display_DisplayObject_dtor(apArg1);
            return;
        }
        if ((apArg1->m70->m20 & 0x3fffff) != 0)
        {
            void* value13 = apArg1->m70;
            apArg1->m70->m20 = apArg1->m70->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value13);
        }
    }
    fl_display_DisplayObject_dtor(apArg1);
}
}   // namespace f4m_14224b9e0

// @f4 0x14224baf0
// Scaleform::GFx::AS3::ClassTraits::fl_display::SpreadMethod::~SpreadMethod
namespace f4m_14224bb00 {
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

struct __declspec(novtable) TraitsSub_14224bb00 : public Traits {
    virtual ~TraitsSub_14224bb00();
};

TraitsSub_14224bb00::~TraitsSub_14224bb00() {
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
}   // namespace f4m_14224bb00

// @f4 0x14224bd40
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageAlign::~StageAlign
namespace f4m_14224bd50 {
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

struct __declspec(novtable) TraitsSub_14224bd50 : public Traits {
    virtual ~TraitsSub_14224bd50();
};

TraitsSub_14224bd50::~TraitsSub_14224bd50() {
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
}   // namespace f4m_14224bd50

// @f4 0x14224bdb0
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageDisplayState::~StageDisplayState
namespace f4m_14224bdc0 {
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

struct __declspec(novtable) TraitsSub_14224bdc0 : public Traits {
    virtual ~TraitsSub_14224bdc0();
};

TraitsSub_14224bdc0::~TraitsSub_14224bdc0() {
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
}   // namespace f4m_14224bdc0

// @f4 0x14224be20
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageQuality::~StageQuality
namespace f4m_14224be30 {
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

struct __declspec(novtable) TraitsSub_14224be30 : public Traits {
    virtual ~TraitsSub_14224be30();
};

TraitsSub_14224be30::~TraitsSub_14224be30() {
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
}   // namespace f4m_14224be30

// @f4 0x14224be90
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageScaleMode::~StageScaleMode
namespace f4m_14224bea0 {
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

struct __declspec(novtable) TraitsSub_14224bea0 : public Traits {
    virtual ~TraitsSub_14224bea0();
};

TraitsSub_14224bea0::~TraitsSub_14224bea0() {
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
}   // namespace f4m_14224bea0

// @f4 0x14224c9a0
// Scaleform::GFx::AS3::AS3ByteArray_DIPixelProvider::`scalar deleting destructor'
namespace f4m_14224c9b0 {
void op_delete(void *object);

extern void *DAT_142edb108;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *AS3_AS3ByteArray_DIPixelProvider_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142edb108;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_14224c9b0

// @f4 0x14224c9d0
// Scaleform::GFx::AS3::AS3Vectoruint_DIPixelProvider::`scalar deleting destructor'
namespace f4m_14224c9e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edb108[];
void op_delete(Object*, unsigned char);

void* AS3_AS3Vectoruint_DIPixelProvider_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142edb108;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14224c9e0

// @f4 0x14224cab0
// Scaleform::GFx::AS3::Instances::fl_display::AVM1Movie::`scalar deleting destructor'
namespace f4m_14224cac0 {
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
void fl_display_DisplayObject_dtor(void*, int);

void* fl_display_AVM1Movie_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    fl_display_DisplayObject_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224cac0

// @f4 0x14224caf0
// Scaleform::GFx::AS3::ClassTraits::fl_display::ActionScriptVersion::`scalar deleting destructor'
namespace f4m_14224cb00 {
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

Traits* target_14224cb00(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224cb00

// @f4 0x14224cb60
// Scaleform::GFx::AS3::Classes::fl_display::ActionScriptVersion::`scalar deleting destructor'
namespace f4m_14224cb70 {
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

void* fl_display_ActionScriptVersion_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224cb70

// @f4 0x14224ccc0
// Scaleform::GFx::AS3::ClassTraits::fl_display::BitmapData::`scalar deleting destructor'
namespace f4m_14224ccd0 {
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

Traits* target_14224ccd0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224ccd0

// @f4 0x14224cd30
// Scaleform::GFx::AS3::InstanceTraits::fl_display::BitmapData::`scalar deleting destructor'
namespace f4m_14224cd40 {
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

void* fl_display_BitmapData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224cd40

// @f4 0x14224cd70
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::`scalar deleting destructor'
namespace f4m_14224cd80 {
struct Resource
{
};

struct VThing
{
    virtual void first();
    virtual void second();
    virtual void third();
};

struct GlobalVTable
{
    char m_pad[0x60];
    void (*m_method)(void* self, void* arg);
};

struct GlobalObj
{
    GlobalVTable* m_vtable;
};

extern char DAT_142edb450[];
extern GlobalObj* Scaleform_Memory_pGlobalHeap;
extern "C" void GFx_Resource_Release(Resource* resource);
extern "C" void AS3_Instance_dtor(void* value);

class BitmapData
{
public:
    void* destroy(unsigned int flags);

    void** m_vtable;
    char m_pad8[0x38];
    Resource* m_40;
    Resource* m_48;
    Resource* m_50;
};

// src: PC_PDB_2019 0x14224cd80
void* BitmapData::destroy(unsigned int flags)
{
    m_vtable = (void**)DAT_142edb450;
    if (m_50)
        GFx_Resource_Release(m_50);
    if (m_48)
        ((VThing*)m_48)->third();
    if (m_40)
        GFx_Resource_Release(m_40);
    AS3_Instance_dtor(this);
    if (flags & 1)
    {
        GlobalObj* global = Scaleform_Memory_pGlobalHeap;
        global->m_vtable->m_method(global, this);
    }
    return this;
}
}   // namespace f4m_14224cd80

// @f4 0x14224cde0
// Scaleform::GFx::AS3::ClassTraits::fl_display::BitmapDataChannel::`scalar deleting destructor'
namespace f4m_14224cdf0 {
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

Traits* target_14224cdf0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224cdf0

// @f4 0x14224ce90
// Scaleform::GFx::AS3::ClassTraits::fl_display::BlendMode::`scalar deleting destructor'
namespace f4m_14224cea0 {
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

Traits* target_14224cea0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224cea0

// @f4 0x14224cf40
// Scaleform::GFx::AS3::ClassTraits::fl_display::CapsStyle::`scalar deleting destructor'
namespace f4m_14224cf50 {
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

Traits* target_14224cf50(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224cf50

// @f4 0x14224d290
// Scaleform::GFx::AS3::ClassTraits::fl_display::FrameLabel::`scalar deleting destructor'
namespace f4m_14224d2a0 {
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

Traits* target_14224d2a0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d2a0

// @f4 0x14224d300
// Scaleform::GFx::AS3::InstanceTraits::fl_display::FrameLabel::`scalar deleting destructor'
namespace f4m_14224d310 {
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

void* fl_display_FrameLabel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d310

// @f4 0x14224d390
// Scaleform::GFx::AS3::ClassTraits::fl_display::GradientType::`scalar deleting destructor'
namespace f4m_14224d3a0 {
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

Traits* target_14224d3a0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d3a0

// @f4 0x14224d400
// Scaleform::GFx::AS3::Classes::fl_display::GradientType::`scalar deleting destructor'
namespace f4m_14224d410 {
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

void* fl_display_GradientType_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d410

// @f4 0x14224d440
// Scaleform::GFx::AS3::ClassTraits::fl_display::Graphics::`scalar deleting destructor'
namespace f4m_14224d450 {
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

Traits* target_14224d450(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d450

// @f4 0x14224d4b0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Graphics::`scalar deleting destructor'
namespace f4m_14224d4c0 {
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

void* fl_display_Graphics_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d4c0

// @f4 0x14224d540
// Scaleform::GFx::AS3::ClassTraits::fl_display::GraphicsPath::`scalar deleting destructor'
namespace f4m_14224d550 {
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

Traits* target_14224d550(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d550

// @f4 0x14224d5b0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::GraphicsPath::`scalar deleting destructor'
namespace f4m_14224d5c0 {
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

void* fl_display_GraphicsPath_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d5c0

// @f4 0x14224d630
// Scaleform::GFx::AS3::ClassTraits::fl_display::GraphicsPathCommand::`scalar deleting destructor'
namespace f4m_14224d640 {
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

Traits* target_14224d640(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d640

// @f4 0x14224d6a0
// Scaleform::GFx::AS3::Classes::fl_display::GraphicsPathCommand::`scalar deleting destructor'
namespace f4m_14224d6b0 {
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

void* fl_display_GraphicsPathCommand_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d6b0

// @f4 0x14224d6e0
// Scaleform::GFx::AS3::ClassTraits::fl_display::GraphicsPathWinding::`scalar deleting destructor'
namespace f4m_14224d6f0 {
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

Traits* target_14224d6f0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d6f0

// @f4 0x14224d750
// Scaleform::GFx::AS3::Classes::fl_display::GraphicsPathWinding::`scalar deleting destructor'
namespace f4m_14224d760 {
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

void* fl_display_GraphicsPathWinding_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d760

// @f4 0x14224d790
// Scaleform::GFx::AS3::ClassTraits::fl_display::IBitmapDrawable::`scalar deleting destructor'
namespace f4m_14224d7a0 {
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

Traits* target_14224d7a0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d7a0

// @f4 0x14224d800
// Scaleform::GFx::AS3::ClassTraits::fl_display::IGraphicsData::`scalar deleting destructor'
namespace f4m_14224d810 {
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

Traits* target_14224d810(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d810

// @f4 0x14224d870
// Scaleform::GFx::AS3::ClassTraits::fl_display::IGraphicsPath::`scalar deleting destructor'
namespace f4m_14224d880 {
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

Traits* target_14224d880(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d880

// @f4 0x14224d990
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::`scalar deleting destructor'
namespace f4m_14224d9a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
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

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142edb760[];
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);
void fl_display_DisplayObject_dtor(void*);

void* fl_display_InteractiveObject_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142edb760;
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
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    fl_display_DisplayObject_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d9a0

// @f4 0x14224da10
// Scaleform::GFx::AS3::ClassTraits::fl_display::InterpolationMethod::`scalar deleting destructor'
namespace f4m_14224da20 {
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

Traits* target_14224da20(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224da20

// @f4 0x14224dac0
// Scaleform::GFx::AS3::ClassTraits::fl_display::JointStyle::`scalar deleting destructor'
namespace f4m_14224dad0 {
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

Traits* target_14224dad0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224dad0

// @f4 0x14224db70
// Scaleform::GFx::AS3::ClassTraits::fl_display::LineScaleMode::`scalar deleting destructor'
namespace f4m_14224db80 {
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

Traits* target_14224db80(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224db80

// @f4 0x14224dcd0
// Scaleform::GFx::AS3::Instances::fl_display::Loader::`scalar deleting destructor'
namespace f4m_14224dce0 {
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
void fl_display_Loader_dtor(void*, int);

void* fl_display_Loader_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    fl_display_Loader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224dce0

// @f4 0x14224dd80
// Scaleform::GFx::AS3::Classes::fl_display::LoaderInfo::`scalar deleting destructor'
namespace f4m_14224dd90 {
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

void* fl_display_LoaderInfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224dd90

// @f4 0x14224ddc0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::LoaderInfo::`scalar deleting destructor'
namespace f4m_14224ddd0 {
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

void* fl_display_LoaderInfo_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224ddd0

// @f4 0x14224e030
// Scaleform::GFx::AS3::ClassTraits::fl_display::PixelSnapping::`scalar deleting destructor'
namespace f4m_14224e040 {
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

Traits* target_14224e040(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e040

// @f4 0x14224e0e0
// Scaleform::GFx::AS3::ClassTraits::fl_display::SWFVersion::`scalar deleting destructor'
namespace f4m_14224e0f0 {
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

Traits* target_14224e0f0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e0f0

// @f4 0x14224e150
// Scaleform::GFx::AS3::Classes::fl_display::SWFVersion::`scalar deleting destructor'
namespace f4m_14224e160 {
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

void* fl_display_SWFVersion_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e160

// @f4 0x14224e190
// Scaleform::GFx::AS3::ClassTraits::fl_display::Scene::`scalar deleting destructor'
namespace f4m_14224e1a0 {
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

Traits* target_14224e1a0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e1a0

// @f4 0x14224e200
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Scene::`scalar deleting destructor'
namespace f4m_14224e210 {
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

void* fl_display_Scene_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e210

// @f4 0x14224e240
// Scaleform::GFx::AS3::Instances::fl_display::Scene::`scalar deleting destructor'
namespace f4m_14224e250 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

struct Object2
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

extern Object2* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void*);
void Scaleform_RefCountNTSImpl_Release(void*, int);

void* fl_display_Scene_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    if (apArg1->m48 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m48, apArg2);
    }
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e250

// @f4 0x14224e290
// Scaleform::GFx::AS3::ClassTraits::fl_display::Shader::`scalar deleting destructor'
namespace f4m_14224e2a0 {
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

Traits* target_14224e2a0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e2a0

// @f4 0x14224e420
// Scaleform::GFx::AS3::Instances::fl_display::Shape::`scalar deleting destructor'
namespace f4m_14224e430 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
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

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ede1f0[];
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);
void fl_display_DisplayObject_dtor(void*);

void* fl_display_Shape_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ede1f0;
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
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    fl_display_DisplayObject_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e430

// @f4 0x14224e550
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::`scalar deleting destructor'
namespace f4m_14224e560 {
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
void fl_display_SimpleButton_dtor(void*, int);

void* fl_display_SimpleButton_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    fl_display_SimpleButton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e560

// @f4 0x14224e590
// Scaleform::GFx::AS3::ClassTraits::fl_display::SpreadMethod::`scalar deleting destructor'
namespace f4m_14224e5a0 {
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

Traits* target_14224e5a0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e5a0

// @f4 0x14224e7a0
// Scaleform::GFx::AS3::Classes::fl_display::Stage::`scalar deleting destructor'
namespace f4m_14224e7b0 {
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

void* fl_display_Stage_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e7b0

// @f4 0x14224e8a0
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageAlign::`scalar deleting destructor'
namespace f4m_14224e8b0 {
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

Traits* target_14224e8b0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e8b0

// @f4 0x14224e910
// Scaleform::GFx::AS3::Classes::fl_display::StageAlign::`scalar deleting destructor'
namespace f4m_14224e920 {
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

void* fl_display_StageAlign_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e920

// @f4 0x14224e950
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageDisplayState::`scalar deleting destructor'
namespace f4m_14224e960 {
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

Traits* target_14224e960(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e960

// @f4 0x14224ea00
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageQuality::`scalar deleting destructor'
namespace f4m_14224ea10 {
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

Traits* target_14224ea10(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224ea10

// @f4 0x14224eab0
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageScaleMode::`scalar deleting destructor'
namespace f4m_14224eac0 {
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

Traits* target_14224eac0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224eac0

// @f4 0x14224f0b0
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::AcquirePath   as3_obj_display_graphics.cpp:741
namespace f4m_14224f0c0 {
void GFx_DisplayObjectBase_SetDirtyFlag(void* self);
void GFx_DisplayObjectBase_InvalidateHitResult(void* self);
void GFx_DrawingContext_AcquirePath(void* self, uint8_t flag);

struct Controller_14224f0c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* target;               
    void* state;                
};

void fl_display_Graphics_AcquirePath(Controller_14224f0c0* controller, uint8_t flag)
{
    void* state = controller->state;
    uint8_t savedFlag = flag;
    GFx_DisplayObjectBase_SetDirtyFlag(state);
    GFx_DisplayObjectBase_InvalidateHitResult(controller->state);
    GFx_DrawingContext_AcquirePath(controller->target, savedFlag);
}
}   // namespace f4m_14224f0c0

// @f4 0x142250da0
// Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteProgressEvent   as3_obj_display_loader.cpp:265
namespace f4m_142250db0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{

class LoaderInfo
{
public:
    void ExecuteProgressEvent(unsigned __int64 ullBytesLoaded, unsigned __int64 ullTotalBytes);
};

class LoaderPrefix
{
public:
    void* m_unknown00; // 0x00
    void* m_unknown08; // 0x08
    void* m_unknown10; // 0x10
    void* m_unknown18; // 0x18
    void* m_unknown20; // 0x20
    void* m_unknown28; // 0x28
    void* m_unknown30; // 0x30
    void* m_unknown38; // 0x38
    void* m_unknown40; // 0x40
    void* m_unknown48; // 0x48
    void* m_unknown50; // 0x50
    void* m_unknown58; // 0x58
    void* m_unknown60; // 0x60
    void* m_unknown68; // 0x68
    void* m_unknown70; // 0x70
};

class Loader : public LoaderPrefix
{
public:
    // src: PC_PDB_2019 0x142250db0
    void ExecuteProgressEvent(unsigned __int64 ullBytesLoaded, unsigned __int64 ullTotalBytes);

private:
    LoaderInfo* m_pContentLoaderInfo; // 0x78
};

}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteProgressEvent(unsigned __int64 ullBytesLoaded, unsigned __int64 ullTotalBytes)
{
    if (m_pContentLoaderInfo != 0)
        m_pContentLoaderInfo->ExecuteProgressEvent(ullBytesLoaded, ullTotalBytes);
}
}   // namespace f4m_142250db0

// @f4 0x142251b60
// Scaleform::GFx::AS3::Instances::fl_display::Loader::GetContentLoaderInfo   as3_obj_display_loader.cpp:340
namespace f4m_142251b70 {
// Stand-in for the class that owns fl_display_Loader_GetContentLoaderInfo; its layout is not yet in the
// shared headers. Only the slot this getter reads is meaningful here.
class Unk142325120 {
public:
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
    void* unk78;

    void* fl_display_Loader_GetContentLoaderInfo();
};

// Returns the pointer stored at offset 0x78.
void* Unk142325120::fl_display_Loader_GetContentLoaderInfo()
{
    return unk78;
}
}   // namespace f4m_142251b70

// @f4 0x142251cc0
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::GetImageResource   as3_obj_display_bitmap.cpp:135
namespace f4m_142251cd0 {
struct Object_142251cd0
{
    uint8_t unk00[0x70];   
    void* unk70;           
};

uint32_t fl_display_BitmapData_GetImageResource(void* ptr);

uint32_t fl_display_Bitmap_GetImageResource(Object_142251cd0* obj)
{
    void* ptr = obj->unk70;
    if (ptr != 0)
        return fl_display_BitmapData_GetImageResource(ptr);
    return 0;
}
}   // namespace f4m_142251cd0

// @f4 0x142251f20
// Scaleform::GFx::AS3::AS3ByteArray_DIPixelProvider::GetLength   as3_obj_display_bitmapdata.cpp:62
namespace f4m_142251f30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x48];
    int m48; // +0x48
};


int AS3_AS3ByteArray_DIPixelProvider_GetLength(Object* apArg1)
{
    return apArg1->m8->m48;
}
}   // namespace f4m_142251f30

// @f4 0x1422528c0
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::InitInstance   as3_obj_display_bitmap.cpp:183
namespace f4m_1422528d0 {
void fl_display_Bitmap_CreateStageObject(void* self);

void fl_display_Bitmap_InitInstance(void* self, uint8_t flag)
{
    if (flag)
        return;
    fl_display_Bitmap_CreateStageObject(self);
}
}   // namespace f4m_1422528d0

// @f4 0x1422528d0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::InitInstance   as3_obj_display_bitmapdata.cpp:1127
namespace f4m_1422528e0 {
void fl_display_BitmapData_CreateLibraryObject(void* object, int value, int flags);

void fl_display_BitmapData_InitInstance(void* object, uint8_t flag)
{
    if (!flag)
        fl_display_BitmapData_CreateLibraryObject(object, 0, 0);
}
}   // namespace f4m_1422528e0

// @f4 0x142252a00
// Scaleform::GFx::AS3::Instances::fl_display::Shape::InitInstance   as3_obj_display_shape.cpp:86
namespace f4m_142252a10 {
void fl_display_Shape_CreateStageObject(void* self);

void fl_display_Shape_InitInstance(void* self, uint8_t flag)
{
    if (flag)
        return;
    fl_display_Shape_CreateStageObject(self);
}
}   // namespace f4m_142252a10

// @f4 0x142254320
// Scaleform::GFx::AS3::AS3ByteArray_DIPixelProvider::ReadNextPixel   as3_obj_display_bitmapdata.cpp:53
namespace f4m_142254330 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void fl_utils_ByteArray_readUnsignedInt(void*, void*);

int AS3_AS3ByteArray_DIPixelProvider_ReadNextPixel(Object* apArg1)
{
    int tmp;
    fl_utils_ByteArray_readUnsignedInt(apArg1->m8, &tmp);
    return tmp;
}
}   // namespace f4m_142254330

// @f4 0x142256540
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::actionScriptVersionGet   as3_obj_display_loaderinfo.cpp:105
namespace f4m_142256550 {
void fl_display_LoaderInfo_actionScriptVersionGet(void*, unsigned* result)
{
    *result = 3;
}
}   // namespace f4m_142256550

// @f4 0x142256dc0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::alphaGet   as3_obj_display_displayobject.cpp:205
namespace f4m_142256dd0 {
extern double DAT_142c68008;

struct Holder_142256dd0 {
    uint8_t unk00[0x60];
    void* unk60;
};

double GFx_DisplayObjectBase_GetAlpha(void* obj);

void fl_display_DisplayObject_alphaGet(Holder_142256dd0* self, double* out)
{
    double value = GFx_DisplayObjectBase_GetAlpha(self->unk60);
    *out = value / DAT_142c68008;
}
}   // namespace f4m_142256dd0

// @f4 0x142256df0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::alphaSet   as3_obj_display_displayobject.cpp:212
namespace f4m_142256e00 {
namespace Scaleform { namespace GFx { class DisplayObjectBase { public: void SetAlpha(double); }; }}
struct Binding_142256e00 { unsigned char unknown[0x60]; Scaleform::GFx::DisplayObjectBase* target; };

void fl_display_DisplayObject_alphaSet(Binding_142256e00* self, void*, double alpha)
{
    self->target->SetAlpha(alpha * 100.0);
}
}   // namespace f4m_142256e00

// @f4 0x142257340
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::beginFill   as3_obj_display_graphics.cpp:149
namespace f4m_142257350 {
// src: PC_PDB_2019 0x142257350 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base class, Ptr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            // src: PC_PDB_2019 0x1421e84a0
            void SetDirtyFlag();
            // src: PC_PDB_2019 0x1421e71b0
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class DrawingContext
        {
        public:
            // src: PC_PDB_2019 0x142265e10
            void BeginSolidFill(unsigned int);
            // src: PC_PDB_2019 0x1422658b0
            bool AcquirePath(bool);
        };
    }

    template <class> class Ptr;

    template <>
    class Ptr<GFx::DrawingContext>
    {
    public:
        GFx::DrawingContext* operator->() const { return pObject; }

        GFx::DrawingContext* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_display
                {
                    class Graphics
                    {
                    public:
                        void beginFill(const Value& result, unsigned long color, double alpha);

                        uint8_t unknown000[0x40];
                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };

                    void Graphics::beginFill(const Value& result, unsigned long color, double alpha)
                    {
                        pDispObj->SetDirtyFlag();
                        pDispObj->InvalidateHitResult();
                        pDrawing->AcquirePath(true);
                        pDrawing->BeginSolidFill(((unsigned int)(alpha * 255.0) << 24) | color);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142257350

// @f4 0x1422573a0
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::beginGradientFill   as3_obj_display_graphics.cpp:158
namespace f4m_1422573b0 {
extern void fl_display_Graphics_CreateGradientHelper(uint64_t, uint32_t, uint64_t, uint64_t);
extern void GFx_DrawingContext_BeginFill(uint64_t);
extern uint64_t GFx_DrawingContext_CreateNewComplexFill(uint64_t);

void fl_display_Graphics_beginGradientFill(int64_t argument1,uint64_t argument2,uint32_t argument3,uint64_t argument4)
{
  uint64_t value1;

  value1 = GFx_DrawingContext_CreateNewComplexFill((uint64_t)(*(uint64_t *)(argument1 + 0x40)));
  fl_display_Graphics_CreateGradientHelper((uint64_t)(argument1), (uint32_t)(argument3), (uint64_t)(argument4), (uint64_t)(value1));
  GFx_DrawingContext_BeginFill((uint64_t)(*(uint64_t *)(argument1 + 0x40)));
  return;
}
}   // namespace f4m_1422573b0

// @f4 0x142257850
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::cacheAsBitmapGet   as3_obj_display_displayobject.cpp:285
namespace f4m_142257860 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void* unknown1c8();
};

struct DisplayObject
{
    uint8_t unknown000[0x60];
    SubObject* unknown060;
};

void fl_display_DisplayObject_cacheAsBitmapGet(DisplayObject* object, bool& result)
{
    result = object->unknown060->unknown1c8() != nullptr;
}
}   // namespace f4m_142257860

// @f4 0x142257880
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::cacheAsBitmapSet   as3_obj_display_displayobject.cpp:294
namespace f4m_142257890 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E(); virtual void unkSlot1F();
    virtual void unkSlot20(); virtual void unkSlot21(); virtual void unkSlot22(); virtual void unkSlot23();
    virtual void unkSlot24(); virtual void unkSlot25(); virtual void unkSlot26(); virtual void unkSlot27();
    virtual void unkSlot28(); virtual void unkSlot29(); virtual void unkSlot2A(); virtual void unkSlot2B();
    virtual void unkSlot2C(); virtual void unkSlot2D(); virtual void unkSlot2E(); virtual void unkSlot2F();
    virtual void unkSlot30(); virtual void unkSlot31(); virtual void unkSlot32(); virtual void unkSlot33();
    virtual void unkSlot34(); virtual void unkSlot35(); virtual void unkSlot36();
    virtual void SetCacheAsBitmap(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void cacheAsBitmapSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "cacheAsBitmap" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::cacheAsBitmapSet(const Value&, bool value)
{
    pDispObj->SetCacheAsBitmap(value);
}

}
}
}
}
}
}   // namespace f4m_142257890

// @f4 0x142257930
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::clear   as3_obj_display_graphics.cpp:173
namespace f4m_142257940 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    void* m48; // +0x48
};

void GFx_DisplayObjectBase_InvalidateHitResult(void*);
void GFx_DisplayObjectBase_SetDirtyFlag(void*);
void GFx_DrawingContext_Clear(void*);

void fl_display_Graphics_clear(Object* apArg1)
{
    GFx_DrawingContext_Clear(apArg1->m40);
    GFx_DisplayObjectBase_InvalidateHitResult(apArg1->m48);
    GFx_DisplayObjectBase_SetDirtyFlag(apArg1->m48);
}
}   // namespace f4m_142257940

// @f4 0x1422585d0
// Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath::cubicCurveTo   as3_obj_display_graphicspath.cpp:79
namespace f4m_1422585e0 {
// src: PC_PDB_2019 0x1422585e0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, SPtr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_vec
                {
                    class Vector_double
                    {
                    public:
                        // src: PC_PDB_2019 0x142253fe0
                        void PushBack(double);
                    };

                    class Vector_int
                    {
                    public:
                        // src: PC_PDB_2019 0x142254070
                        void PushBack(long);
                    };
                }
            }

            template <class> class SPtr;

            template <>
            class SPtr<Instances::fl_vec::Vector_int>
            {
            public:
                Instances::fl_vec::Vector_int* operator->() const { return pObject; }

                Instances::fl_vec::Vector_int* pObject;
            };

            template <>
            class SPtr<Instances::fl_vec::Vector_double>
            {
            public:
                Instances::fl_vec::Vector_double* operator->() const { return pObject; }

                Instances::fl_vec::Vector_double* pObject;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class GraphicsPath
                    {
                    public:
                        void cubicCurveTo(const Value& result, double controlX1, double controlY1, double controlX2,
                                          double controlY2, double anchorX, double anchorY);

                        uint8_t unknown000[0x40];
                        SPtr<fl_vec::Vector_int> commands;
                        SPtr<fl_vec::Vector_double> data;
                    };

                    void GraphicsPath::cubicCurveTo(const Value& result, double controlX1, double controlY1,
                                                    double controlX2, double controlY2, double anchorX, double anchorY)
                    {
                        commands->PushBack(6);
                        data->PushBack(controlX1);
                        data->PushBack(controlX2);
                        data->PushBack(controlY1);
                        data->PushBack(controlY2);
                        data->PushBack(anchorX);
                        data->PushBack(anchorY);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422585e0

// @f4 0x142258b60
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::curveTo   as3_obj_display_graphics.cpp:183
namespace f4m_142258b70 {
// src: PC_PDB_2019 0x142258b70 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base class, Ptr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            // src: PC_PDB_2019 0x1421e71b0
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class DrawingContext
        {
        public:
            // src: PC_PDB_2019 0x142266710
            void CurveTo(float, float, float, float);
        };
    }

    template <class> class Ptr;

    template <>
    class Ptr<GFx::DrawingContext>
    {
    public:
        GFx::DrawingContext* operator->() const { return pObject; }

        GFx::DrawingContext* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_display
                {
                    class Graphics
                    {
                    public:
                        void curveTo(const Value& result, double controlX, double controlY, double anchorX,
                                     double anchorY);

                        uint8_t unknown000[0x40];
                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };

                    void Graphics::curveTo(const Value& result, double controlX, double controlY, double anchorX,
                                           double anchorY)
                    {
                        pDrawing->CurveTo((float)controlX * 20.0f, (float)controlY * 20.0f, (float)anchorX * 20.0f,
                                          (float)anchorY * 20.0f);
                        pDispObj->InvalidateHitResult();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142258b70

// @f4 0x142258c60
// Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath::curveTo   as3_obj_display_graphicspath.cpp:92
namespace f4m_142258c70 {
// src: PC_PDB_2019 0x142258c70 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, SPtr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_vec
                {
                    class Vector_double
                    {
                    public:
                        // src: PC_PDB_2019 0x142253fe0
                        void PushBack(double);
                    };

                    class Vector_int
                    {
                    public:
                        // src: PC_PDB_2019 0x142254070
                        void PushBack(long);
                    };
                }
            }

            template <class> class SPtr;

            template <>
            class SPtr<Instances::fl_vec::Vector_int>
            {
            public:
                Instances::fl_vec::Vector_int* operator->() const { return pObject; }

                Instances::fl_vec::Vector_int* pObject;
            };

            template <>
            class SPtr<Instances::fl_vec::Vector_double>
            {
            public:
                Instances::fl_vec::Vector_double* operator->() const { return pObject; }

                Instances::fl_vec::Vector_double* pObject;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class GraphicsPath
                    {
                    public:
                        void curveTo(const Value& result, double controlX, double controlY, double anchorX,
                                     double anchorY);

                        uint8_t unknown000[0x40];
                        SPtr<fl_vec::Vector_int> commands;
                        SPtr<fl_vec::Vector_double> data;
                    };

                    void GraphicsPath::curveTo(const Value& result, double controlX, double controlY, double anchorX,
                                               double anchorY)
                    {
                        commands->PushBack(3);
                        data->PushBack(controlX);
                        data->PushBack(controlY);
                        data->PushBack(anchorX);
                        data->PushBack(anchorY);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142258c70

// @f4 0x142258e00
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::dispose   as3_obj_display_bitmapdata.cpp:466
namespace f4m_142258e10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
    uint8_t pad50[0x8];
    void* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


int fl_display_BitmapData_dispose(Object* apArg1)
{
    if (apArg1->m48 != 0)
    {
        apArg1->m48->vf2();
    }
    apArg1->m48 = 0;
    apArg1->m58 = 0;
    return 0;
}
}   // namespace f4m_142258e10

// @f4 0x14225b0a0
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::endFill   as3_obj_display_graphics.cpp:611
namespace f4m_14225b0b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    void* m48; // +0x48
};

void GFx_DisplayObjectBase_InvalidateHitResult(void*);
void GFx_DisplayObjectBase_SetDirtyFlag(void*);
void GFx_DrawingContext_AcquirePath(void*, unsigned char);
void GFx_DrawingContext_EndFill(void*);

void fl_display_Graphics_endFill(Object* apArg1)
{
    GFx_DisplayObjectBase_SetDirtyFlag(apArg1->m48);
    GFx_DisplayObjectBase_InvalidateHitResult(apArg1->m48);
    GFx_DrawingContext_AcquirePath(apArg1->m40, 1);
    GFx_DrawingContext_EndFill(apArg1->m40);
}
}   // namespace f4m_14225b0b0

// @f4 0x14225baa0
// Scaleform::GFx::AS3::Instances::fl_display::FrameLabel::frameGet   as3_obj_display_framelabel.cpp:50
namespace f4m_14225bab0 {
// Same code as 0x1421a5df0 (matched). Original name unknown.

void fl_display_FrameLabel_frameGet(char* self, unsigned long& result)
{
    result = *reinterpret_cast<unsigned long*>(self + 0x40);
}
}   // namespace f4m_14225bab0

// @f4 0x14225df40
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::heightGet   as3_obj_display_displayobject.cpp:396
namespace f4m_14225df50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual double unknown180();
};

} }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

struct DisplayObject
{
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
};

} } } } }

void fl_display_DisplayObject_heightGet(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* object, double& result)
{
    result = object->pDispObj->unknown180();
}
}   // namespace f4m_14225df50

// @f4 0x14225e050
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::heightSet   as3_obj_display_displayobject.cpp:403
namespace f4m_14225e060 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E(); virtual void unkSlot1F();
    virtual void unkSlot20(); virtual void unkSlot21(); virtual void unkSlot22(); virtual void unkSlot23();
    virtual void unkSlot24(); virtual void unkSlot25(); virtual void unkSlot26(); virtual void unkSlot27();
    virtual void unkSlot28(); virtual void unkSlot29(); virtual void unkSlot2A(); virtual void unkSlot2B();
    virtual void unkSlot2C(); virtual void unkSlot2D(); virtual void unkSlot2E();
    virtual void SetHeight(double value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void heightSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "height" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::heightSet(const Value&, double value)
{
    pDispObj->SetHeight(value);
}

}
}
}
}
}
}   // namespace f4m_14225e060

// @f4 0x14225f780
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::lineGradientStyle   as3_obj_display_graphics.cpp:620
namespace f4m_14225f790 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Graphics;

struct Graphics
{
    void lineGradientStyle(void* apArg2, int argc, void* argv);
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void fl_display_Graphics_CreateGradientHelper(void*, int, void*, void*);
void* GFx_DrawingContext_CreateLineComplexFill(void*, void*, int, void*);

// src: PC_PDB_2019 0x14225f790
void Graphics::lineGradientStyle(void* apArg2, int argc, void* argv)
{
    void* result = GFx_DrawingContext_CreateLineComplexFill(this->m40, apArg2, argc, argv);
    fl_display_Graphics_CreateGradientHelper(this, argc, argv, result);
}
}   // namespace f4m_14225f790

// @f4 0x14225fbc0
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::lineTo   as3_obj_display_graphics.cpp:716
namespace f4m_14225fbd0 {
// src: PC_PDB_2019 0x14225fbd0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base class, Ptr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            // src: PC_PDB_2019 0x1421e71b0
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class DrawingContext
        {
        public:
            // src: PC_PDB_2019 0x142266e00
            void LineTo(float, float);
        };
    }

    template <class> class Ptr;

    template <>
    class Ptr<GFx::DrawingContext>
    {
    public:
        GFx::DrawingContext* operator->() const { return pObject; }

        GFx::DrawingContext* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_display
                {
                    class Graphics
                    {
                    public:
                        void lineTo(const Value& result, double x, double y);

                        uint8_t unknown000[0x40];
                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };

                    void Graphics::lineTo(const Value& result, double x, double y)
                    {
                        pDrawing->LineTo((float)(x * 20.0), (float)(y * 20.0));
                        pDispObj->InvalidateHitResult();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225fbd0

// @f4 0x14225fc60
// Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath::lineTo   as3_obj_display_graphicspath.cpp:103
namespace f4m_14225fc70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {

class Vector_int
{
public:
    void PushBack(long value);
};

class Vector_double
{
public:
    void PushBack(double value);
};

}}}}}

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

class GraphicsPath
{
public:
    uint8_t unknown000[0x40];
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_int* commands;
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_double* data;
    uint8_t unknown050[0x8];
};

}}}}}

void fl_display_GraphicsPath_lineTo(Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath* object, const Scaleform::GFx::AS3::Value& result, double x, double y)
{
    object->commands->PushBack(2);
    object->data->PushBack(x);
    object->data->PushBack(y);
}
}   // namespace f4m_14225fc70

// @f4 0x142260500
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::lock   as3_obj_display_bitmapdata.cpp:768
namespace f4m_142260510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_display_BitmapData_lock()
{
}
}   // namespace f4m_142260510

// @f4 0x1422605b0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::maskSet   as3_obj_display_displayobject.cpp:449
namespace f4m_1422605c0 {
typedef void (*Callback1V)(uint64_t);
extern void GFx_DisplayObject_SetMask(uint64_t, uint64_t);

void fl_display_DisplayObject_maskSet(int64_t argument1,uint64_t argument2,int64_t *argument3)
{
  if (argument3 == (int64_t *)0x0) {
    GFx_DisplayObject_SetMask((uint64_t)(*(uint64_t *)(argument1 + 0x60)), (uint64_t)(0));
    return;
  }
  if (argument3[0xc] == 0) {
    ((Callback1V)(*(uint64_t *)(*argument3 + 0xa0)))((uint64_t)(argument3));
  }
  GFx_DisplayObject_SetMask((uint64_t)(*(uint64_t *)(argument1 + 0x60)), (uint64_t)(argument3[0xc]));
  return;
}
}   // namespace f4m_1422605c0

// @f4 0x1422608b0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::mouseXGet   as3_obj_display_displayobject.cpp:467
namespace f4m_1422608c0 {
class Unknown
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual double unknown188();
};

struct Holder
{
    uint8_t unknown000[0x60];
    Unknown* object;
};

void fl_display_DisplayObject_mouseXGet(Holder* holder, double& result)
{
    result = holder->object->unknown188();
}
}   // namespace f4m_1422608c0

// @f4 0x1422608d0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::mouseYGet   as3_obj_display_displayobject.cpp:474
namespace f4m_1422608e0 {
class FUN_1422608e0_Task
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual double unknown190();
};

struct FUN_1422608e0_Outer
{
    uint8_t unknown000[0x60];
    FUN_1422608e0_Task* task;
};

void fl_display_DisplayObject_mouseYGet(FUN_1422608e0_Outer* object, double& result)
{
    result = object->task->unknown190();
}
}   // namespace f4m_1422608e0

// @f4 0x1422608f0
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::moveTo   as3_obj_display_graphics.cpp:728
namespace f4m_142260900 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    void SetDirtyFlag() throw();
    void InvalidateHitResult() const throw();
};

class DrawingContext
{
public:
    bool AcquirePath(bool newShapeFlag) throw();
    void MoveTo(float x, float y) throw();
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {

class Graphics
{
public:
    void moveTo(const Value& result, double x, double y);

    char pad00[0x40];
    DrawingContext* pDrawing;       // 0x40
    DisplayObjectBase* pDispObj;    // 0x48
};

// src: PC_PDB_2019 0x142260900
void Graphics::moveTo(const Value& result, double x, double y)
{
    pDispObj->SetDirtyFlag();
    pDispObj->InvalidateHitResult();
    pDrawing->AcquirePath(false);
    pDrawing->MoveTo((float)(x * 20.0), (float)(y * 20.0));
    pDispObj->InvalidateHitResult();
}

}}

} } }
}   // namespace f4m_142260900

// @f4 0x1422609b0
// Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath::moveTo   as3_obj_display_graphicspath.cpp:112
namespace f4m_1422609c0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {

class Vector_int
{
public:
    void PushBack(long value);
};

class Vector_double
{
public:
    void PushBack(double value);
};

}}}}}

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

class GraphicsPath
{
public:
    uint8_t unknown000[0x40];
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_int* commands;
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_double* data;
    uint8_t unknown050[0x8];
};

}}}}}

void fl_display_GraphicsPath_moveTo(Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath* object, const Scaleform::GFx::AS3::Value& result, double x, double y)
{
    object->commands->PushBack(2);
    object->data->PushBack(x);
    object->data->PushBack(y);
}
}   // namespace f4m_1422609c0

// @f4 0x142260e00
// Scaleform::GFx::AS3::Instances::fl_display::Scene::numFramesGet   as3_obj_display_scene.cpp:119
namespace f4m_142260e10 {
struct Inner_142260e10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t value;   
};

struct Sub_142260e10 {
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
    virtual uint32_t unk50();   
};

struct Holder_142260e10 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Inner_142260e10* inner;   
    uint64_t unk48;
};

struct Outer_142260e10 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Inner_142260e10* inner;   
    uint8_t* unk48;           
};

void fl_display_Scene_numFramesGet(Outer_142260e10* obj, uint32_t* out)
{
    if (obj->inner != 0) {
        *out = obj->inner->value;
        return;
    }
    Sub_142260e10* sub = *(Sub_142260e10**)(obj->unk48 + 0x110);
    *out = sub->unk50();
}
}   // namespace f4m_142260e10

// @f4 0x142261af0
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::pixelSnappingGet   as3_obj_display_bitmap.cpp:83
namespace f4m_142261b00 {
namespace Scaleform {
namespace GFx {

class ASString
{
public:
    void operator=(const char* text);

    void* pNode;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class Bitmap
{
public:
    enum { Snapping_Never, Snapping_Always, Snapping_Auto };

    void pixelSnappingGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    uint32_t pixelSnapping;
};

// src: STRING "pixelSnapping" (property getter of the ActionScript class flash.display.Bitmap)
void Bitmap::pixelSnappingGet(ASString& result)
{
    switch (pixelSnapping)
    {
    case Snapping_Never:
        result = "never";
        break;
    case Snapping_Always:
        result = "always";
        break;
    case Snapping_Auto:
        result = "auto";
        break;
    }
}

}
}
}
}
}
}   // namespace f4m_142261b00

// @f4 0x142262360
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rotationGet   as3_obj_display_displayobject.cpp:563
namespace f4m_142262370 {
struct Inner_142262370 {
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual double unk110();
};

struct Outer_142262370 {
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
    Inner_142262370* inner;
};

void fl_display_DisplayObject_rotationGet(Outer_142262370* self, double* out)
{
    Inner_142262370* inner = self->inner;
    *out = inner->unk110();
}
}   // namespace f4m_142262370

// @f4 0x142262380
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rotationSet   as3_obj_display_displayobject.cpp:570
namespace f4m_142262390 {
struct Object_142262390;
struct Operations_142262390
{
    void* preceding[33];
    void (*set)(Object_142262390*, double);
};
struct Object_142262390 { Operations_142262390* operations; };
struct Binding_142262390 { unsigned char unknown[0x60]; Object_142262390* target; };

void fl_display_DisplayObject_rotationSet(Binding_142262390* self, void*, double value)
{
    Object_142262390* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_142262390

// @f4 0x1422623a0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rotationXGet   as3_obj_display_displayobject.cpp:579
namespace f4m_1422623b0 {
namespace Scaleform { namespace GFx {
class DisplayObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual double GetXRotation() const;
};
namespace AS3 { namespace Instances { namespace fl_display {
class DisplayObject {
public:
    void rotationXGet(double& result);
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
    GFx::DisplayObject* pDispObj;   // 60
};
}}}
}}

// src: PC_PDB_2019 0x1422623b0
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rotationXGet(double& result) {
    result = pDispObj->GetXRotation();
}
}   // namespace f4m_1422623b0

// @f4 0x1422623c0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rotationXSet   as3_obj_display_displayobject.cpp:586
namespace f4m_1422623d0 {
struct Object_1422623d0;
struct Operations_1422623d0
{
    void* preceding[35];
    void (*set)(Object_1422623d0*, double);
};
struct Object_1422623d0 { Operations_1422623d0* operations; };
struct Binding_1422623d0 { unsigned char unknown[0x60]; Object_1422623d0* target; };

void fl_display_DisplayObject_rotationXSet(Binding_1422623d0* self, void*, double value)
{
    Object_1422623d0* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_1422623d0

// @f4 0x1422623e0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rotationYGet   as3_obj_display_displayobject.cpp:595
namespace f4m_1422623f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual double unknown130();
};

}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class DisplayObject
{
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
    uint8_t unknown068[0x8];

public:
    void fl_display_DisplayObject_rotationYGet(double& result);
};

}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::fl_display_DisplayObject_rotationYGet(double& result)
{
    result = pDispObj->unknown130();
}
}   // namespace f4m_1422623f0

// @f4 0x142262400
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rotationYSet   as3_obj_display_displayobject.cpp:602
namespace f4m_142262410 {
struct Object_142262410;
struct Operations_142262410
{
    void* preceding[37];
    void (*set)(Object_142262410*, double);
};
struct Object_142262410 { Operations_142262410* operations; };
struct Binding_142262410 { unsigned char unknown[0x60]; Object_142262410* target; };

void fl_display_DisplayObject_rotationYSet(Binding_142262410* self, void*, double value)
{
    Object_142262410* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_142262410

// @f4 0x142262420
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rotationZGet   as3_obj_display_displayobject.cpp:611
namespace f4m_142262430 {
struct Inner_142262430 {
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual double getValue();
};

struct Outer_142262430 {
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
    Inner_142262430* inner;
};

void fl_display_DisplayObject_rotationZGet(Outer_142262430* self, double* out)
{
    Inner_142262430* inner = self->inner;
    *out = inner->getValue();
}
}   // namespace f4m_142262430

// @f4 0x142262440
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rotationZSet   as3_obj_display_displayobject.cpp:618
namespace f4m_142262450 {
struct Object_142262450;
struct Operations_142262450
{
    void* preceding[33];
    void (*set)(Object_142262450*, double);
};
struct Object_142262450 { Operations_142262450* operations; };
struct Binding_142262450 { unsigned char unknown[0x60]; Object_142262450* target; };

void fl_display_DisplayObject_rotationZSet(Binding_142262450* self, void*, double value)
{
    Object_142262450* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_142262450

// @f4 0x1422628a0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scaleXGet   as3_obj_display_displayobject.cpp:670
namespace f4m_1422628b0 {
namespace Scaleform
{
	namespace GFx
	{
		class DisplayObjectBase
		{
		public:
			virtual void Unk00();
			virtual void Unk01();
			virtual void Unk02();
			virtual void Unk03();
			virtual void Unk04();
			virtual void Unk05();
			virtual void Unk06();
			virtual void Unk07();
			virtual void Unk08();
			virtual void Unk09();
			virtual void Unk0A();
			virtual void Unk0B();
			virtual void Unk0C();
			virtual void Unk0D();
			virtual void Unk0E();
			virtual void Unk0F();
			virtual void Unk10();
			virtual void Unk11();
			virtual void Unk12();
			virtual void Unk13();
			virtual void Unk14();
			virtual void Unk15();
			virtual void Unk16();
			virtual void Unk17();
			virtual void Unk18();
			virtual void Unk19();
			virtual void Unk1A();
			virtual void Unk1B();
			virtual double GetXScale() const;  // E0
		};

		namespace AS3
		{
			namespace Instances
			{
				namespace fl_display
				{
					class DisplayObject
					{
					public:
						void scaleXGet(double& result);

						uint8_t unk00[0x60];
						DisplayObjectBase* pDispObj;  // 60
					};

					// src: PC_PDB_2019 0x1422628b0
					void DisplayObject::scaleXGet(double& result)
					{
						result = pDispObj->GetXScale() / 100.0;
					}
				}
			}
		}
	}
}
}   // namespace f4m_1422628b0

// @f4 0x1422628d0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scaleXSet   as3_obj_display_displayobject.cpp:677
namespace f4m_1422628e0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A();
    virtual void SetScaleX(double percent);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void scaleXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "scaleX" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::scaleXSet(const Value&, double value)
{
    pDispObj->SetScaleX(value * 100.0);
}

}
}
}
}
}
}   // namespace f4m_1422628e0

// @f4 0x1422628f0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scaleYGet   as3_obj_display_displayobject.cpp:686
namespace f4m_142262900 {
extern double DAT_142c68008;

class ScaleformGFxAS3InstancesFlDisplayDisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual double unknown0f0();
};

struct DisplayObjectHolder
{
    uint8_t unknown000[0x60];
    ScaleformGFxAS3InstancesFlDisplayDisplayObject* object;
};

void fl_display_DisplayObject_scaleYGet(DisplayObjectHolder* holder, double& result)
{
    ScaleformGFxAS3InstancesFlDisplayDisplayObject* object = holder->object;
    result = object->unknown0f0() / DAT_142c68008;
}
}   // namespace f4m_142262900

// @f4 0x142262920
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scaleYSet   as3_obj_display_displayobject.cpp:693
namespace f4m_142262930 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C();
    virtual void SetScaleY(double percent);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void scaleYSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "scaleY" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::scaleYSet(const Value&, double value)
{
    pDispObj->SetScaleY(value * 100.0);
}

}
}
}
}
}
}   // namespace f4m_142262930

// @f4 0x142262940
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scaleZGet   as3_obj_display_displayobject.cpp:702
namespace f4m_142262950 {
extern double DAT_142c68008;

// Inner Scaleform display object; the getter is vtable slot 32 (byte 0x100).
class InnerDisplayObject {
public:
    virtual double v00();
    virtual double v01();
    virtual double v02();
    virtual double v03();
    virtual double v04();
    virtual double v05();
    virtual double v06();
    virtual double v07();
    virtual double v08();
    virtual double v09();
    virtual double v10();
    virtual double v11();
    virtual double v12();
    virtual double v13();
    virtual double v14();
    virtual double v15();
    virtual double v16();
    virtual double v17();
    virtual double v18();
    virtual double v19();
    virtual double v20();
    virtual double v21();
    virtual double v22();
    virtual double v23();
    virtual double v24();
    virtual double v25();
    virtual double v26();
    virtual double v27();
    virtual double v28();
    virtual double v29();
    virtual double v30();
    virtual double v31();
    virtual double v32();
};

struct DisplayObject {
    unsigned char pad00[0x60];   // +0x00 .. +0x5f
    InnerDisplayObject* m_pDispObj;  // +0x60
};

// src: PC_PDB_2019 0x142262950
void fl_display_DisplayObject_scaleZGet(const DisplayObject* self, double* result)
{
    *result = self->m_pDispObj->v32() / DAT_142c68008;
}
}   // namespace f4m_142262950

// @f4 0x142262970
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scaleZSet   as3_obj_display_displayobject.cpp:709
namespace f4m_142262980 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E();
    virtual void SetScaleZ(double percent);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void scaleZSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "scaleZ" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::scaleZSet(const Value&, double value)
{
    pDispObj->SetScaleZ(value * 100.0);
}

}
}
}
}
}
}   // namespace f4m_142262980

// @f4 0x142263550
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::smoothingGet   as3_obj_display_bitmap.cpp:104
namespace f4m_142263560 {
struct Record_142263560
{
    unsigned char unknown[0x7c];
    unsigned char value;
};

void fl_display_Bitmap_smoothingGet(const Record_142263560* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142263560

// @f4 0x142263ba0
// Scaleform::GFx::AS3::Classes::fl_display::Stage::supportsOrientationChangeGet   as3_obj_display_stage.cpp:813
namespace f4m_142263bb0 {
// fl_display_Stage_supportsOrientationChangeGet: clears the byte pointed to by the second parameter.
void fl_display_Stage_supportsOrientationChangeGet(int unused, uint8_t* value)
{
    (void)unused;
    *value = 0;
}
}   // namespace f4m_142263bb0

// @f4 0x142263d10
// Scaleform::GFx::AS3::Instances::fl_display::Stage::swapChildrenAt   as3_obj_display_stage.cpp:615
namespace f4m_142263d20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_display_DisplayObjectContainer_swapChildrenAt();

void fl_display_Stage_swapChildrenAt(void)
{
    fl_display_DisplayObjectContainer_swapChildrenAt();
    return;
}
}   // namespace f4m_142263d20

// @f4 0x1422649e0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::unlock   as3_obj_display_bitmapdata.cpp:1084
namespace f4m_1422649f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_display_BitmapData_unlock()
{
}
}   // namespace f4m_1422649f0

// @f4 0x142264c50
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::visibleGet   as3_obj_display_displayobject.cpp:807
namespace f4m_142264c60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual unsigned char vf59(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};


void fl_display_DisplayObject_visibleGet(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m60->vf59(apArg2);
}
}   // namespace f4m_142264c60

// @f4 0x142264c70
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::visibleSet   as3_obj_display_displayobject.cpp:815
namespace f4m_142264c80 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E(); virtual void unkSlot1F();
    virtual void unkSlot20(); virtual void unkSlot21(); virtual void unkSlot22(); virtual void unkSlot23();
    virtual void unkSlot24(); virtual void unkSlot25(); virtual void unkSlot26(); virtual void unkSlot27();
    virtual void unkSlot28(); virtual void unkSlot29(); virtual void unkSlot2A(); virtual void unkSlot2B();
    virtual void unkSlot2C(); virtual void unkSlot2D(); virtual void unkSlot2E(); virtual void unkSlot2F();
    virtual void unkSlot30(); virtual void unkSlot31(); virtual void unkSlot32(); virtual void unkSlot33();
    virtual void unkSlot34(); virtual void unkSlot35(); virtual void unkSlot36(); virtual void unkSlot37();
    virtual void unkSlot38(); virtual void unkSlot39();
    virtual void SetVisible(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void visibleSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "visible" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::visibleSet(const Value&, bool value)
{
    pDispObj->SetVisible(value);
}

}
}
}
}
}
}   // namespace f4m_142264c80

// @f4 0x142264c90
// Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath::wideLineTo   as3_obj_display_graphicspath.cpp:121
namespace f4m_142264ca0 {
struct Object_142264ca0 {
    uint8_t unk00[0x40];
    void* field40;   
    void* field48;   
};

void fl_vec_Vector_int_PushBack(void* obj, int mode);
void fl_vec_Vector_double_PushBack(void* obj, float value);

void fl_display_GraphicsPath_wideLineTo(Object_142264ca0* self, float a, float b, float c)
{
    fl_vec_Vector_int_PushBack(self->field40, 5);
    fl_vec_Vector_double_PushBack(self->field48, b);
    fl_vec_Vector_double_PushBack(self->field48, c);
}
}   // namespace f4m_142264ca0

// @f4 0x142264ce0
// Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath::wideMoveTo   as3_obj_display_graphicspath.cpp:130
namespace f4m_142264cf0 {
struct Object_142264cf0 {
    uint8_t unk00[0x40];
    void* field40;
    void* field48;
};

void fl_vec_Vector_int_PushBack(void* target, int mode);
void fl_vec_Vector_double_PushBack(void* target, float value);

void fl_display_GraphicsPath_wideMoveTo(Object_142264cf0* self, float a, float b, float c)
{
    fl_vec_Vector_int_PushBack(self->field40, 4);
    fl_vec_Vector_double_PushBack(self->field48, b);
    fl_vec_Vector_double_PushBack(self->field48, c);
}
}   // namespace f4m_142264cf0

// @f4 0x142264da0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::widthGet   as3_obj_display_displayobject.cpp:824
namespace f4m_142264db0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual double unknown170();
};

}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
};

}
}
}
}
}

void fl_display_DisplayObject_widthGet(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* const object, double& result)
{
    result = object->pDispObj->unknown170();
}
}   // namespace f4m_142264db0

// @f4 0x142264eb0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::widthSet   as3_obj_display_displayobject.cpp:832
namespace f4m_142264ec0 {
struct Object_142264ec0;
struct Operations_142264ec0
{
    void* preceding[45];
    void (*set)(Object_142264ec0*, double);
};
struct Object_142264ec0 { Operations_142264ec0* operations; };
struct Binding_142264ec0 { unsigned char unknown[0x60]; Object_142264ec0* target; };

void fl_display_DisplayObject_widthSet(Binding_142264ec0* self, void*, double value)
{
    Object_142264ec0* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_142264ec0

// @f4 0x142264f00
// Scaleform::GFx::AS3::Instances::fl_display::Stage::willTrigger   as3_obj_display_stage.cpp:621
namespace f4m_142264f10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_events_EventDispatcher_willTrigger();

void fl_display_Stage_willTrigger(void)
{
    fl_events_EventDispatcher_willTrigger();
    return;
}
}   // namespace f4m_142264f10

// @f4 0x142265040
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::xGet   as3_obj_display_displayobject.cpp:841
namespace f4m_142265050 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual double unknown0b0();
};

}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
};

}
}
}
}
}

void fl_display_DisplayObject_xGet(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* const object, double& result)
{
    result = object->pDispObj->unknown0b0();
}
}   // namespace f4m_142265050

// @f4 0x142265060
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::xSet   as3_obj_display_displayobject.cpp:849
namespace f4m_142265070 {
struct Object_142265070;
struct Operations_142265070
{
    void* preceding[21];
    void (*set)(Object_142265070*, double);
};
struct Object_142265070 { Operations_142265070* operations; };
struct Binding_142265070 { unsigned char unknown[0x60]; Object_142265070* target; };

void fl_display_DisplayObject_xSet(Binding_142265070* self, void*, double value)
{
    Object_142265070* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_142265070

// @f4 0x142265080
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::yGet   as3_obj_display_displayobject.cpp:858
namespace f4m_142265090 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual double unknown0c0();
};

}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
};

}
}
}
}
}

void fl_display_DisplayObject_yGet(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* const object, double& result)
{
    result = object->pDispObj->unknown0c0();
}
}   // namespace f4m_142265090

// @f4 0x1422650a0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::ySet   as3_obj_display_displayobject.cpp:866
namespace f4m_1422650b0 {
struct Object_1422650b0;
struct Operations_1422650b0
{
    void* preceding[23];
    void (*set)(Object_1422650b0*, double);
};
struct Object_1422650b0 { Operations_1422650b0* operations; };
struct Binding_1422650b0 { unsigned char unknown[0x60]; Object_1422650b0* target; };

void fl_display_DisplayObject_ySet(Binding_1422650b0* self, void*, double value)
{
    Object_1422650b0* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_1422650b0

// @f4 0x1422650c0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::zGet   as3_obj_display_displayobject.cpp:875
namespace f4m_1422650d0 {
extern double DAT_142d46b20;

// Interface whose slot 26 (0xd0) returns the object's z value.
class DisplayObjectCore {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual double v26();
};

// src: PC_PDB_2019 0x1422650d0 (DisplayObject::zGet)
struct DisplayObject_1422650d0 {
    unsigned char pad00[0x60];
    DisplayObjectCore* pDispObj;
};

void fl_display_DisplayObject_zGet(DisplayObject_1422650d0* self, double& result)
{
    result = self->pDispObj->v26() * DAT_142d46b20;
}
}   // namespace f4m_1422650d0

// @f4 0x1422650f0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::zSet   as3_obj_display_displayobject.cpp:883
namespace f4m_142265100 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18();
    virtual void SetZ(double z);     // slot 25
};

// The renderer counts in twips, 20 to the pixel.
inline double PixelsToTwips(double pixels)
{
    return pixels * 20.0;
}

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void zSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "z" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::zSet(const Value&, double value)
{
    pDispObj->SetZ(PixelsToTwips(value));
}

}
}
}
}
}
}   // namespace f4m_142265100
