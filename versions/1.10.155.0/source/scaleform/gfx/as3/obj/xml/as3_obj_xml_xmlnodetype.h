#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_xml { class XMLNodeType; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_xml { class XMLNodeType; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_xml {

extern const Scaleform::GFx::AS3::TypeInfo XMLNodeTypeTI;
extern const Scaleform::GFx::AS3::ClassInfo XMLNodeTypeCI;

}  // namespace fl_xml

namespace ClassTraits {

namespace fl_xml {

class XMLNodeType : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_xml::XMLNodeType ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    XMLNodeType(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
};

}  // namespace fl_xml

}  // namespace ClassTraits

namespace Classes {

namespace fl_xml {

class XMLNodeType : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_xml::XMLNodeType SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_xml::XMLNodeType ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLNodeType;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_xml::XMLNodeTypeTI; }
    XMLNodeType(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_xml::XMLNodeType & GetSelf();
public:
    const unsigned long ELEMENT_NODE;  // 0x50
    const unsigned long TEXT_NODE;  // 0x54
};

}  // namespace fl_xml

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
