#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_media { class SoundMixer; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media { class SoundMixer; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_media {

extern const Scaleform::GFx::AS3::TypeInfo SoundMixerTI;
extern const Scaleform::GFx::AS3::ClassInfo SoundMixerCI;

}  // namespace fl_media

namespace ClassTraits {

namespace fl_media {

class SoundMixer : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_media::SoundMixer ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    SoundMixer(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_media

}  // namespace ClassTraits

namespace Classes {

namespace fl_media {

class SoundMixer : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_media::SoundMixer SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_media::SoundMixer ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_media::SoundMixer;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_media::SoundMixerTI; }
    SoundMixer(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_media::SoundMixer & GetSelf();
};

}  // namespace fl_media

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
