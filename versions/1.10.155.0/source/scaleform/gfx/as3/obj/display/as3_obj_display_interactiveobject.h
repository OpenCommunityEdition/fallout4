#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/gfx_interactiveobject.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class InteractiveObject; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class InteractiveObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class InteractiveObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class InteractiveObject; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo InteractiveObjectTI;
extern const Scaleform::GFx::AS3::ClassInfo InteractiveObjectCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class InteractiveObject : public Scaleform::GFx::AS3::Instances::fl_display::DisplayObject {
public:
    enum MethodID {
        mid_contextMenuGet,
        mid_contextMenuSet,
        mid_doubleClickEnabledGet,
        mid_doubleClickEnabledSet,
        mid_focusRectGet,
        mid_focusRectSet,
        mid_mouseEnabledGet,
        mid_mouseEnabledSet,
        mid_tabEnabledGet,
        mid_tabEnabledSet,
        mid_tabIndexGet,
        mid_tabIndexSet,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::InteractiveObject ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::InteractiveObject TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::InteractiveObject;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::InteractiveObjectTI; }
protected:
    InteractiveObject(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
public:
    Scaleform::GFx::InteractiveObject * GetIntObj() { return static_cast<GFx::InteractiveObject *>(pDispObj.GetPtr()); }
    virtual ~InteractiveObject();
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> contextMenuGet();
    void contextMenuGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    void contextMenuSet(const Scaleform::GFx::AS3::Value &);
    void contextMenuSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    bool doubleClickEnabledGet();
    void doubleClickEnabledGet(bool &);
    void doubleClickEnabledSet(bool);
    void doubleClickEnabledSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::AS3::Value focusRectGet();
    void focusRectGet(Scaleform::GFx::AS3::Value &);
    void focusRectSet(const Scaleform::GFx::AS3::Value &);
    void focusRectSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    bool mouseEnabledGet();
    void mouseEnabledGet(bool &);
    void mouseEnabledSet(bool);
    void mouseEnabledSet(const Scaleform::GFx::AS3::Value &, bool);
    bool tabEnabledGet();
    void tabEnabledGet(bool &);
    void tabEnabledSet(bool);
    void tabEnabledSet(const Scaleform::GFx::AS3::Value &, bool);
    long tabIndexGet();
    void tabIndexGet(long &);
    void tabIndexSet(long);
    void tabIndexSet(const Scaleform::GFx::AS3::Value &, long);
protected:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> pContextMenu;  // 0x70
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class InteractiveObject : public Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObject {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject InstanceType;
    InteractiveObject(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::InteractiveObject &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::InteractiveObject &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[12];
    static const Scaleform::GFx::AS3::TypeInfo * tit[18];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class InteractiveObject : public Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObject {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::InteractiveObject InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject InstanceType;
    InteractiveObject(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
