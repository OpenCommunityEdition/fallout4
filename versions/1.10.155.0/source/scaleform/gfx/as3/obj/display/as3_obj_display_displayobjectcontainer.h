#pragma once
#include "scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class DisplayObjContainer; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class DisplayObjectContainer; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class DisplayObjectContainer; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; class DisplayObjectContainer; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Point; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text { class TextSnapshot; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class DisplayObjectContainer; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo DisplayObjectContainerTI;
extern const Scaleform::GFx::AS3::ClassInfo DisplayObjectContainerCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class DisplayObjectContainer : public Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject {
public:
    enum MethodID {
        mid_mouseChildrenGet,
        mid_mouseChildrenSet,
        mid_numChildrenGet,
        mid_tabChildrenGet,
        mid_tabChildrenSet,
        mid_textSnapshotGet,
        mid_addChild,
        mid_addChildAt,
        mid_areInaccessibleObjectsUnderPoint,
        mid_contains,
        mid_getChildAt,
        mid_getChildByName,
        mid_getChildIndex,
        mid_getObjectsUnderPoint,
        mid_removeChild,
        mid_removeChildAt,
        mid_removeChildren,
        mid_setChildIndex,
        mid_swapChildren,
        mid_swapChildrenAt,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::DisplayObjectContainer ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObjectContainer TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObjectContainer;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::DisplayObjectContainerTI; }
protected:
    DisplayObjectContainer(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual ~DisplayObjectContainer();
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
public:
    bool mouseChildrenGet();
    void mouseChildrenGet(bool &);
    void mouseChildrenSet(bool);
    void mouseChildrenSet(const Scaleform::GFx::AS3::Value &, bool);
    long numChildrenGet();
    void numChildrenGet(long &);
    bool tabChildrenGet();
    void tabChildrenGet(bool &);
    void tabChildrenSet(bool);
    void tabChildrenSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> textSnapshotGet();
    void textSnapshotGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> addChild(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void addChild(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> addChildAt(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, long);
    void addChildAt(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, long);
    bool areInaccessibleObjectsUnderPoint(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void areInaccessibleObjectsUnderPoint(bool &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    bool contains(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void contains(bool &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> getChildAt(long);
    void getChildAt(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &, long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> getChildByName(const Scaleform::GFx::ASString &);
    void getChildByName(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &, const Scaleform::GFx::ASString &);
    long getChildIndex(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void getChildIndex(long &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> getObjectsUnderPoint(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void getObjectsUnderPoint(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void removeChild(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> removeChildAt(long);
    void removeChildAt(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &, long);
    void removeChildren(long, long);
    void removeChildren(const Scaleform::GFx::AS3::Value &, long, long);
    void setChildIndex(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, long);
    void setChildIndex(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, long);
    void swapChildren(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void swapChildren(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void swapChildrenAt(long, long);
    void swapChildrenAt(const Scaleform::GFx::AS3::Value &, long, long);
    Scaleform::GFx::DisplayObjContainer * GetDisplayObjContainer() const { return static_cast<DisplayObjContainer *>(pDispObj.GetPtr()); }
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class DisplayObjectContainer : public Scaleform::GFx::AS3::InstanceTraits::fl_display::InteractiveObject {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer InstanceType;
    DisplayObjectContainer(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObjectContainer &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObjectContainer &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[20];
    static const Scaleform::GFx::AS3::TypeInfo * tit[40];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[1];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class DisplayObjectContainer : public Scaleform::GFx::AS3::ClassTraits::fl_display::InteractiveObject {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObjectContainer InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer InstanceType;
    DisplayObjectContainer(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
