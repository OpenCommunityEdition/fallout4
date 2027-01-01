#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui { class ContextMenuClipboardItems; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_ui { class ContextMenuClipboardItems; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_ui { class ContextMenuClipboardItems; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui { class ContextMenuClipboardItems; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_ui {

extern const Scaleform::GFx::AS3::TypeInfo ContextMenuClipboardItemsTI;
extern const Scaleform::GFx::AS3::ClassInfo ContextMenuClipboardItemsCI;

}  // namespace fl_ui

namespace Instances {

namespace fl_ui {

class ContextMenuClipboardItems : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_ui::ContextMenuClipboardItems ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuClipboardItems TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuClipboardItems;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_ui::ContextMenuClipboardItemsTI; }
protected:
    ContextMenuClipboardItems(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    bool clear;  // 0x40
    bool copy;  // 0x41
    bool cut;  // 0x42
    bool paste;  // 0x43
    bool selectAll;  // 0x44
};

}  // namespace fl_ui

}  // namespace Instances

namespace InstanceTraits {

namespace fl_ui {

class ContextMenuClipboardItems : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems InstanceType;
    ContextMenuClipboardItems(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuClipboardItems &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuClipboardItems &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[5];
};

}  // namespace fl_ui

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_ui {

class ContextMenuClipboardItems : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuClipboardItems InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems InstanceType;
    ContextMenuClipboardItems(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_ui

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
