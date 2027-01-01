#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class DisplayObject; class MovieDefImpl; struct CharacterCreateInfo; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; template <int T> struct PtrReleaseProxy; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class DisplayObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class DisplayObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_accessibility { class AccessibilityProperties; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; class DisplayObjectContainer; class Loader; class LoaderInfo; class Stage; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Point; class Rectangle; class Transform; class Vector3D; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class DisplayObject; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo DisplayObjectTI;
extern const Scaleform::GFx::AS3::ClassInfo DisplayObjectCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class DisplayObject : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum MethodID {
        mid_accessibilityPropertiesGet,
        mid_accessibilityPropertiesSet,
        mid_alphaGet,
        mid_alphaSet,
        mid_blendModeGet,
        mid_blendModeSet,
        mid_cacheAsBitmapGet,
        mid_cacheAsBitmapSet,
        mid_filtersGet,
        mid_filtersSet,
        mid_heightGet,
        mid_heightSet,
        mid_loaderInfoGet,
        mid_maskGet,
        mid_maskSet,
        mid_mouseXGet,
        mid_mouseYGet,
        mid_nameGet,
        mid_nameSet,
        mid_opaqueBackgroundGet,
        mid_opaqueBackgroundSet,
        mid_parentGet,
        mid_rootGet,
        mid_rotationGet,
        mid_rotationSet,
        mid_rotationXGet,
        mid_rotationXSet,
        mid_rotationYGet,
        mid_rotationYSet,
        mid_rotationZGet,
        mid_rotationZSet,
        mid_scale9GridGet,
        mid_scale9GridSet,
        mid_scaleXGet,
        mid_scaleXSet,
        mid_scaleYGet,
        mid_scaleYSet,
        mid_scaleZGet,
        mid_scaleZSet,
        mid_scrollRectGet,
        mid_scrollRectSet,
        mid_stageGet,
        mid_transformGet,
        mid_transformSet,
        mid_visibleGet,
        mid_visibleSet,
        mid_widthGet,
        mid_widthSet,
        mid_xGet,
        mid_xSet,
        mid_yGet,
        mid_ySet,
        mid_zGet,
        mid_zSet,
        mid_getBounds,
        mid_getRect,
        mid_globalToLocal,
        mid_globalToLocal3D,
        mid_hitTestObject,
        mid_hitTestPoint,
        mid_localToGlobal,
        mid_local3DToGlobal,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::DisplayObject SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::DisplayObject ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObject TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObject;
    virtual Scaleform::GFx::DisplayObject * CreateStageObject();
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::DisplayObjectTI; }
protected:
    DisplayObject(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    virtual ~DisplayObject();
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    bool FindLibarySymbol(Scaleform::GFx::CharacterCreateInfo *, Scaleform::GFx::MovieDefImpl *) const;
    bool HasDisplayObject() const { return pDispObj != 0; }
    void SetLoaderInfo(Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo *);
    void SetLoaderInfo(const Scaleform::GFx::AS3::Instances::fl_display::Loader &);
    bool HasLoaderInfo() const;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties> accessibilityPropertiesGet();
    void accessibilityPropertiesGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties> &);
    void accessibilityPropertiesSet(Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties *);
    void accessibilityPropertiesSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties *);
    double alphaGet();
    void alphaGet(double &);
    void alphaSet(double);
    void alphaSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::ASString blendModeGet();
    void blendModeGet(Scaleform::GFx::ASString &);
    void blendModeSet(const Scaleform::GFx::ASString &);
    void blendModeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    bool cacheAsBitmapGet();
    void cacheAsBitmapGet(bool &);
    void cacheAsBitmapSet(bool);
    void cacheAsBitmapSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> filtersGet();
    void filtersGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    void filtersSet(Scaleform::GFx::AS3::Instances::fl::Array *);
    void filtersSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl::Array *);
    double heightGet();
    void heightGet(double &);
    void heightSet(double);
    void heightSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> loaderInfoGet();
    void loaderInfoGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> maskGet();
    void maskGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &);
    void maskSet(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void maskSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    double mouseXGet();
    void mouseXGet(double &);
    double mouseYGet();
    void mouseYGet(double &);
    Scaleform::GFx::ASString nameGet();
    void nameGet(Scaleform::GFx::ASString &);
    void nameSet(const Scaleform::GFx::ASString &);
    void nameSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> opaqueBackgroundGet();
    void opaqueBackgroundGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    void opaqueBackgroundSet(const Scaleform::GFx::AS3::Value &);
    void opaqueBackgroundSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer> parentGet();
    void parentGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> rootGet();
    void rootGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &);
    double rotationGet();
    void rotationGet(double &);
    void rotationSet(double);
    void rotationSet(const Scaleform::GFx::AS3::Value &, double);
    double rotationXGet();
    void rotationXGet(double &);
    void rotationXSet(double);
    void rotationXSet(const Scaleform::GFx::AS3::Value &, double);
    double rotationYGet();
    void rotationYGet(double &);
    void rotationYSet(double);
    void rotationYSet(const Scaleform::GFx::AS3::Value &, double);
    double rotationZGet();
    void rotationZGet(double &);
    void rotationZSet(double);
    void rotationZSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> scale9GridGet();
    void scale9GridGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &);
    void scale9GridSet(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void scale9GridSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    double scaleXGet();
    void scaleXGet(double &);
    void scaleXSet(double);
    void scaleXSet(const Scaleform::GFx::AS3::Value &, double);
    double scaleYGet();
    void scaleYGet(double &);
    void scaleYSet(double);
    void scaleYSet(const Scaleform::GFx::AS3::Value &, double);
    double scaleZGet();
    void scaleZGet(double &);
    void scaleZSet(double);
    void scaleZSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> scrollRectGet();
    void scrollRectGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &);
    void scrollRectSet(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void scrollRectSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Stage> stageGet();
    void stageGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Stage> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Transform> transformGet();
    void transformGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Transform> &);
    void transformSet(Scaleform::GFx::AS3::Instances::fl_geom::Transform *);
    void transformSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Transform *);
    bool visibleGet();
    void visibleGet(bool &);
    void visibleSet(bool);
    void visibleSet(const Scaleform::GFx::AS3::Value &, bool);
    double widthGet();
    void widthGet(double &);
    void widthSet(double);
    void widthSet(const Scaleform::GFx::AS3::Value &, double);
    double xGet();
    void xGet(double &);
    void xSet(double);
    void xSet(const Scaleform::GFx::AS3::Value &, double);
    double yGet();
    void yGet(double &);
    void ySet(double);
    void ySet(const Scaleform::GFx::AS3::Value &, double);
    double zGet();
    void zGet(double &);
    void zSet(double);
    void zSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> getBounds(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void getBounds(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> getRect(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void getRect(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> globalToLocal(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void globalToLocal(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> globalToLocal3D(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void globalToLocal3D(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    bool hitTestObject(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void hitTestObject(bool &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    bool hitTestPoint(double, double, bool);
    void hitTestPoint(bool &, double, double, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> localToGlobal(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void localToGlobal(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> local3DToGlobal(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void local3DToGlobal(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> pLoaderInfo;  // 0x58
    Scaleform::Ptr<Scaleform::GFx::DisplayObject> pDispObj;  // 0x60
    Scaleform::Ptr<Scaleform::GFx::AS3::PtrReleaseProxy<328> > pReleaseProxy;  // 0x68
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class DisplayObject : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::DisplayObject InstanceType;
    DisplayObject(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObject &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObject &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[62];
    static const Scaleform::GFx::AS3::TypeInfo * tit[96];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class DisplayObject : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObject InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::DisplayObject InstanceType;
    DisplayObject(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
