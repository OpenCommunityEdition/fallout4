#pragma once
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui { class ContextMenu; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_ui { class ContextMenu; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class NativeMenu; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_ui { class ContextMenu; class ContextMenuBuiltInItems; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui { class ContextMenu; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_ui {

extern const Scaleform::GFx::AS3::TypeInfo ContextMenuTI;
extern const Scaleform::GFx::AS3::ClassInfo ContextMenuCI;

}  // namespace fl_ui

namespace Instances {

namespace fl_ui {

class ContextMenu : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum MethodID {
        mid_builtInItemsGet,
        mid_builtInItemsSet,
        mid_customItemsGet,
        mid_customItemsSet,
        mid_clone,
        mid_hideBuiltInItems,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_ui::ContextMenu ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenu TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenu;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_ui::ContextMenuTI; }
protected:
    ContextMenu(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems> builtInItemsGet();
    void builtInItemsGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems> &);
    void builtInItemsSet(Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *);
    void builtInItemsSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> customItemsGet();
    void customItemsGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    void customItemsSet(Scaleform::GFx::AS3::Instances::fl::Array *);
    void customItemsSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl::Array *);
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::NativeMenu> &);
    void hideBuiltInItems();
    void hideBuiltInItems(const Scaleform::GFx::AS3::Value &);
};

}  // namespace fl_ui

}  // namespace Instances

namespace InstanceTraits {

namespace fl_ui {

class ContextMenu : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu InstanceType;
    ContextMenu(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenu &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenu &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[5];
    static const Scaleform::GFx::AS3::TypeInfo * tit[7];
};

}  // namespace fl_ui

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_ui {

class ContextMenu : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenu InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu InstanceType;
    ContextMenu(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_ui

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
