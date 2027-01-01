#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_media { class ID3Info; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media { class ID3Info; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media { class ID3Info; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media { class ID3Info; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_media {

extern const Scaleform::GFx::AS3::TypeInfo ID3InfoTI;
extern const Scaleform::GFx::AS3::ClassInfo ID3InfoCI;

}  // namespace fl_media

namespace Instances {

namespace fl_media {

class ID3Info : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_media::ID3Info SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_media::ID3Info ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_media::ID3Info TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_media::ID3Info;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_media::ID3InfoTI; }
protected:
    ID3Info(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    Scaleform::GFx::ASString album;  // 0x40
    Scaleform::GFx::ASString artist;  // 0x48
    Scaleform::GFx::ASString comment;  // 0x50
    Scaleform::GFx::ASString genre;  // 0x58
    Scaleform::GFx::ASString songName;  // 0x60
    Scaleform::GFx::ASString track;  // 0x68
    Scaleform::GFx::ASString year;  // 0x70
};

}  // namespace fl_media

}  // namespace Instances

namespace InstanceTraits {

namespace fl_media {

class ID3Info : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_media::ID3Info InstanceType;
    ID3Info(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::ID3Info> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_media::ID3Info &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_media::ID3Info &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[7];
};

}  // namespace fl_media

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_media {

class ID3Info : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_media::ID3Info InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_media::ID3Info InstanceType;
    ID3Info(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_media

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
