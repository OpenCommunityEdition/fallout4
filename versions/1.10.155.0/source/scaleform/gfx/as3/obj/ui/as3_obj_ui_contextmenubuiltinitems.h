#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui { class ContextMenuBuiltInItems; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_ui { class ContextMenuBuiltInItems; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_ui { class ContextMenuBuiltInItems; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui { class ContextMenuBuiltInItems; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_ui {

extern const Scaleform::GFx::AS3::TypeInfo ContextMenuBuiltInItemsTI;
extern const Scaleform::GFx::AS3::ClassInfo ContextMenuBuiltInItemsCI;

}  // namespace fl_ui

namespace Instances {

namespace fl_ui {

class ContextMenuBuiltInItems : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_ui::ContextMenuBuiltInItems ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuBuiltInItems TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuBuiltInItems;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_ui::ContextMenuBuiltInItemsTI; }
protected:
    ContextMenuBuiltInItems(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    bool forwardAndBack;  // 0x40
    bool loop;  // 0x41
    bool play;  // 0x42
    bool print;  // 0x43
    bool quality;  // 0x44
    bool rewind;  // 0x45
    bool save;  // 0x46
    bool zoom;  // 0x47
};

}  // namespace fl_ui

}  // namespace Instances

namespace InstanceTraits {

namespace fl_ui {

class ContextMenuBuiltInItems : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems InstanceType;
    ContextMenuBuiltInItems(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuBuiltInItems &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuBuiltInItems &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[8];
};

}  // namespace fl_ui

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_ui {

class ContextMenuBuiltInItems : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuBuiltInItems InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems InstanceType;
    ContextMenuBuiltInItems(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_ui

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
