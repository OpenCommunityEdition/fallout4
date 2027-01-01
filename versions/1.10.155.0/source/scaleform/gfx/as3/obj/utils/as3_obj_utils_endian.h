#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_utils { class Endian; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils { class Endian; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_utils {

extern const Scaleform::GFx::AS3::TypeInfo EndianTI;
extern const Scaleform::GFx::AS3::ClassInfo EndianCI;

}  // namespace fl_utils

namespace ClassTraits {

namespace fl_utils {

class Endian : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_utils::Endian ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    Endian(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
};

}  // namespace fl_utils

}  // namespace ClassTraits

namespace Classes {

namespace fl_utils {

class Endian : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_utils::Endian SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_utils::Endian ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_utils::Endian;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_utils::EndianTI; }
    Endian(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_utils::Endian & GetSelf();
public:
    const char * BIG_ENDIAN;  // 0x50
    const char * LITTLE_ENDIAN;  // 0x58
};

}  // namespace fl_utils

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
