#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class DisplayObject; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AvmButton; class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class SimpleButton; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class SimpleButton; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; class SimpleButton; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media { class SoundTransform; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class SimpleButton; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo SimpleButtonTI;
extern const Scaleform::GFx::AS3::ClassInfo SimpleButtonCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class SimpleButton : public Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject {
public:
    enum MethodID {
        mid_downStateGet,
        mid_downStateSet,
        mid_enabledGet,
        mid_enabledSet,
        mid_hitTestStateGet,
        mid_hitTestStateSet,
        mid_overStateGet,
        mid_overStateSet,
        mid_soundTransformGet,
        mid_soundTransformSet,
        mid_trackAsMenuGet,
        mid_trackAsMenuSet,
        mid_upStateGet,
        mid_upStateSet,
        mid_useHandCursorGet,
        mid_useHandCursorSet,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::SimpleButton SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::SimpleButton ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::SimpleButton TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::SimpleButton;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::SimpleButtonTI; }
protected:
    SimpleButton(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    Scaleform::GFx::AS3::AvmButton * GetAvmButton() const;
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void InitInstance(bool);
    virtual Scaleform::GFx::DisplayObject * CreateStageObject();
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> downStateGet();
    void downStateGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &);
    void downStateSet(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void downStateSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    bool enabledGet();
    void enabledGet(bool &);
    void enabledSet(bool);
    void enabledSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> hitTestStateGet();
    void hitTestStateGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &);
    void hitTestStateSet(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void hitTestStateSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> overStateGet();
    void overStateGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &);
    void overStateSet(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void overStateSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> soundTransformGet();
    void soundTransformGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> &);
    void soundTransformSet(Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *);
    void soundTransformSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *);
    bool trackAsMenuGet();
    void trackAsMenuGet(bool &);
    void trackAsMenuSet(bool);
    void trackAsMenuSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> upStateGet();
    void upStateGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &);
    void upStateSet(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void upStateSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    bool useHandCursorGet();
    void useHandCursorGet(bool &);
    void useHandCursorSet(bool);
    void useHandCursorSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> OverStateObject;  // 0x78
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> UpStateObject;  // 0x80
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> DownStateObject;  // 0x88
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> HitTestStateObject;  // 0x90
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class SimpleButton : public Scaleform::GFx::AS3::InstanceTraits::fl_display::InteractiveObject {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::SimpleButton InstanceType;
    SimpleButton(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::SimpleButton &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::SimpleButton &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[16];
    static const Scaleform::GFx::AS3::TypeInfo * tit[24];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class SimpleButton : public Scaleform::GFx::AS3::ClassTraits::fl_display::InteractiveObject {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::SimpleButton InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::SimpleButton InstanceType;
    SimpleButton(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
