#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_media { class SoundTransform; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media { class SoundTransform; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media { class SoundTransform; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media { class SoundTransform; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_media {

extern const Scaleform::GFx::AS3::TypeInfo SoundTransformTI;
extern const Scaleform::GFx::AS3::ClassInfo SoundTransformCI;

}  // namespace fl_media

namespace Instances {

namespace fl_media {

class SoundTransform : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_leftToLeftGet,
        mid_leftToLeftSet,
        mid_leftToRightGet,
        mid_leftToRightSet,
        mid_panGet,
        mid_panSet,
        mid_rightToLeftGet,
        mid_rightToLeftSet,
        mid_rightToRightGet,
        mid_rightToRightSet,
        mid_volumeGet,
        mid_volumeSet,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_media::SoundTransform SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_media::SoundTransform ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundTransform TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundTransform;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_media::SoundTransformTI; }
protected:
    SoundTransform(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    double leftToLeftGet();
    void leftToLeftGet(double &);
    void leftToLeftSet(double);
    void leftToLeftSet(const Scaleform::GFx::AS3::Value &, double);
    double leftToRightGet();
    void leftToRightGet(double &);
    void leftToRightSet(double);
    void leftToRightSet(const Scaleform::GFx::AS3::Value &, double);
    double panGet();
    void panGet(double &);
    void panSet(double);
    void panSet(const Scaleform::GFx::AS3::Value &, double);
    double rightToLeftGet();
    void rightToLeftGet(double &);
    void rightToLeftSet(double);
    void rightToLeftSet(const Scaleform::GFx::AS3::Value &, double);
    double rightToRightGet();
    void rightToRightGet(double &);
    void rightToRightSet(double);
    void rightToRightSet(const Scaleform::GFx::AS3::Value &, double);
    double volumeGet();
    void volumeGet(double &);
    void volumeSet(double);
    void volumeSet(const Scaleform::GFx::AS3::Value &, double);
};

}  // namespace fl_media

}  // namespace Instances

namespace InstanceTraits {

namespace fl_media {

class SoundTransform : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_media::SoundTransform InstanceType;
    SoundTransform(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundTransform &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundTransform &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[12];
    static const Scaleform::GFx::AS3::TypeInfo * tit[18];
};

}  // namespace fl_media

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_media {

class SoundTransform : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundTransform InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_media::SoundTransform InstanceType;
    SoundTransform(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_media

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
