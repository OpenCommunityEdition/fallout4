#pragma once
#include "scaleform/gfx/as3/as3_avmstage.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Stage; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class Stage; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class Stage; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; class InteractiveObject; class NativeWindow; class Stage; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Rectangle; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text { class TextSnapshot; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class Stage; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo StageTI;
extern const Scaleform::GFx::AS3::ClassInfo StageCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class Stage : public Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer {
public:
    enum MethodID {
        mid_alignGet,
        mid_alignSet,
        mid_autoOrientsGet,
        mid_deviceOrientationGet,
        mid_displayStateGet,
        mid_displayStateSet,
        mid_focusGet,
        mid_focusSet,
        mid_frameRateGet,
        mid_frameRateSet,
        mid_fullScreenHeightGet,
        mid_fullScreenSourceRectGet,
        mid_fullScreenSourceRectSet,
        mid_fullScreenWidthGet,
        mid_heightGet,
        mid_heightSet,
        mid_mouseChildrenGet,
        mid_mouseChildrenSet,
        mid_nativeWindowGet,
        mid_numChildrenGet,
        mid_orientationGet,
        mid_qualityGet,
        mid_qualitySet,
        mid_scaleModeGet,
        mid_scaleModeSet,
        mid_showDefaultContextMenuGet,
        mid_showDefaultContextMenuSet,
        mid_stageFocusRectGet,
        mid_stageFocusRectSet,
        mid_stageHeightGet,
        mid_stageHeightSet,
        mid_stageWidthGet,
        mid_stageWidthSet,
        mid_tabChildrenGet,
        mid_tabChildrenSet,
        mid_textSnapshotGet,
        mid_widthGet,
        mid_widthSet,
        mid_addChild,
        mid_addChildAt,
        mid_addEventListener,
        mid_assignFocus,
        mid_dispatchEvent,
        mid_hasEventListener,
        mid_invalidate,
        mid_isFocusInaccessible,
        mid_removeChildAt,
        mid_removeEventListener,
        mid_setChildIndex,
        mid_setOrientation,
        mid_swapChildrenAt,
        mid_willTrigger,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::Stage SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::Stage ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::Stage TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::Stage;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::StageTI; }
protected:
    Stage(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual ~Stage();
public:
    Scaleform::GFx::AS3::Stage * GetStageObj() { return static_cast<AS3::Stage *>(pDispObj.GetPtr()); }
    Scaleform::GFx::ASString alignGet();
    void alignGet(Scaleform::GFx::ASString &);
    void alignSet(const Scaleform::GFx::ASString &);
    void alignSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    bool autoOrientsGet();
    void autoOrientsGet(bool &);
    Scaleform::GFx::ASString deviceOrientationGet();
    void deviceOrientationGet(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString displayStateGet();
    void displayStateGet(Scaleform::GFx::ASString &);
    void displayStateSet(const Scaleform::GFx::ASString &);
    void displayStateSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> focusGet();
    void focusGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> &);
    void focusSet(Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
    void focusSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
    double frameRateGet();
    void frameRateGet(double &);
    void frameRateSet(double);
    void frameRateSet(const Scaleform::GFx::AS3::Value &, double);
    unsigned long fullScreenHeightGet();
    void fullScreenHeightGet(unsigned long &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> fullScreenSourceRectGet();
    void fullScreenSourceRectGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &);
    void fullScreenSourceRectSet(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void fullScreenSourceRectSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    unsigned long fullScreenWidthGet();
    void fullScreenWidthGet(unsigned long &);
    double heightGet();
    void heightGet(double &);
    void heightSet(double);
    void heightSet(const Scaleform::GFx::AS3::Value &, double);
    bool mouseChildrenGet();
    void mouseChildrenGet(bool &);
    void mouseChildrenSet(bool);
    void mouseChildrenSet(const Scaleform::GFx::AS3::Value &, bool);
    void nativeWindowGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::NativeWindow> &);
    long numChildrenGet();
    void numChildrenGet(long &);
    Scaleform::GFx::ASString orientationGet();
    void orientationGet(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString qualityGet();
    void qualityGet(Scaleform::GFx::ASString &);
    void qualitySet(const Scaleform::GFx::ASString &);
    void qualitySet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString scaleModeGet();
    void scaleModeGet(Scaleform::GFx::ASString &);
    void scaleModeSet(const Scaleform::GFx::ASString &);
    void scaleModeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    bool showDefaultContextMenuGet();
    void showDefaultContextMenuGet(bool &);
    void showDefaultContextMenuSet(bool);
    void showDefaultContextMenuSet(const Scaleform::GFx::AS3::Value &, bool);
    bool stageFocusRectGet();
    void stageFocusRectGet(bool &);
    void stageFocusRectSet(bool);
    void stageFocusRectSet(const Scaleform::GFx::AS3::Value &, bool);
    long stageHeightGet();
    void stageHeightGet(long &);
    void stageHeightSet(long);
    void stageHeightSet(const Scaleform::GFx::AS3::Value &, long);
    long stageWidthGet();
    void stageWidthGet(long &);
    void stageWidthSet(long);
    void stageWidthSet(const Scaleform::GFx::AS3::Value &, long);
    bool tabChildrenGet();
    void tabChildrenGet(bool &);
    void tabChildrenSet(bool);
    void tabChildrenSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> textSnapshotGet();
    void textSnapshotGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> &);
    double widthGet();
    void widthGet(double &);
    void widthSet(double);
    void widthSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> addChild(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void addChild(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> addChildAt(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, long);
    void addChildAt(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, long);
    void addEventListener(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool, long, bool);
    void addEventListener(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool, long, bool);
    void assignFocus(Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, const Scaleform::GFx::ASString &);
    void assignFocus(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, const Scaleform::GFx::ASString &);
    bool dispatchEvent(Scaleform::GFx::AS3::Instances::fl_events::Event *);
    void dispatchEvent(bool &, Scaleform::GFx::AS3::Instances::fl_events::Event *);
    bool hasEventListener(const Scaleform::GFx::ASString &);
    void hasEventListener(bool &, const Scaleform::GFx::ASString &);
    void invalidate();
    void invalidate(const Scaleform::GFx::AS3::Value &);
    bool isFocusInaccessible();
    void isFocusInaccessible(bool &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> removeChildAt(long);
    void removeChildAt(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &, long);
    void removeEventListener(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool);
    void removeEventListener(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool);
    void setChildIndex(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, long);
    void setChildIndex(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, long);
    void setOrientation(const Scaleform::GFx::ASString &);
    void setOrientation(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    void swapChildrenAt(long, long);
    void swapChildrenAt(const Scaleform::GFx::AS3::Value &, long, long);
    bool willTrigger(const Scaleform::GFx::ASString &);
    void willTrigger(bool &, const Scaleform::GFx::ASString &);
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class Stage : public Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObjectContainer {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::Stage InstanceType;
    Stage(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Stage> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::Stage &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Stage> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::Stage &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[51];
    static const Scaleform::GFx::AS3::TypeInfo * tit[88];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class Stage : public Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObjectContainer {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_display::Stage ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::Stage InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::Stage InstanceType;
    Stage(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[1];
    static const Scaleform::GFx::AS3::TypeInfo * tit[1];
};

}  // namespace fl_display

}  // namespace ClassTraits

namespace Classes {

namespace fl_display {

class Stage : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_supportsOrientationChangeGet,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_display::Stage SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::Stage ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_display::Stage;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::StageTI; }
    Stage(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_display::Stage & GetSelf();
public:
    bool supportsOrientationChangeGet();
    void supportsOrientationChangeGet(bool &);
};

}  // namespace fl_display

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
