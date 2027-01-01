#pragma once
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_csmsettings.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_statictext.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_stylesheet.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textfield.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textlinemetrics.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textsnapshot.h"

// What the combined source of the package fl_text has inline: the default arguments of its methods and the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Impl {

template <>
inline long GetMethodDefArg<Instances::fl_text::TextField, 79, 0, long>(StringManager &) {
    return -1;
}

template <>
inline long GetMethodDefArg<Instances::fl_text::TextField, 79, 1, long>(StringManager &) {
    return -1;
}

template <>
inline long GetMethodDefArg<Instances::fl_text::TextField, 83, 1, long>(StringManager &) {
    return -1;
}

template <>
inline long GetMethodDefArg<Instances::fl_text::TextField, 83, 2, long>(StringManager &) {
    return -1;
}

template <>
inline double GetMethodDefArg<Instances::fl_text::TextSnapshot, 6, 2, double>(StringManager &) {
    return 0;
}

template <>
inline unsigned long GetMethodDefArg<Instances::fl_text::TextSnapshot, 7, 0, unsigned long>(StringManager &) {
    return 0xFFFF00;
}

}  // namespace Impl

inline Instances::fl_text::CSMSettings::CSMSettings(InstanceTraits::Traits &t) :
    Object(t), fontSize(0), insideCutoff(0), outsideCutoff(0) {
}

inline Instances::fl_text::StaticText::StaticText(InstanceTraits::Traits &t) : DisplayObject(t) { }

inline Instances::fl_text::StyleSheet::StyleSheet(InstanceTraits::Traits &t) : EventDispatcher(t) { }

inline Instances::fl_text::TextField::TextField(InstanceTraits::Traits &t) : InteractiveObject(t) { }

inline Instances::fl_text::TextLineMetrics::TextLineMetrics(InstanceTraits::Traits &t) :
    Object(t), ascent(0), descent(0), height(0), leading(0), width(0), x(0) {
}

inline Instances::fl_text::TextSnapshot::TextSnapshot(InstanceTraits::Traits &t) : Object(t) { }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
