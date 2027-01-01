#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_media { class SoundLoaderContext; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media { class SoundLoaderContext; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media { class SoundLoaderContext; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media { class SoundLoaderContext; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_media {

extern const Scaleform::GFx::AS3::TypeInfo SoundLoaderContextTI;
extern const Scaleform::GFx::AS3::ClassInfo SoundLoaderContextCI;

}  // namespace fl_media

namespace Instances {

namespace fl_media {

class SoundLoaderContext : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_media::SoundLoaderContext ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundLoaderContext TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundLoaderContext;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_media::SoundLoaderContextTI; }
protected:
    SoundLoaderContext(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    double bufferTime;  // 0x40
    bool checkPolicyFile;  // 0x48
};

}  // namespace fl_media

}  // namespace Instances

namespace InstanceTraits {

namespace fl_media {

class SoundLoaderContext : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext InstanceType;
    SoundLoaderContext(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundLoaderContext &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundLoaderContext &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
};

}  // namespace fl_media

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_media {

class SoundLoaderContext : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundLoaderContext InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext InstanceType;
    SoundLoaderContext(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_media

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
