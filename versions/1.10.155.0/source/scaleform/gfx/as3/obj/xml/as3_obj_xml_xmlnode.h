#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_xml { class XMLNode; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_xml { class XMLNode; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_xml { class XMLNode; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_xml { class XMLNode; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_xml {

extern const Scaleform::GFx::AS3::TypeInfo XMLNodeTI;
extern const Scaleform::GFx::AS3::ClassInfo XMLNodeCI;

}  // namespace fl_xml

namespace Instances {

namespace fl_xml {

class XMLNode : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_xml::XMLNode SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_xml::XMLNode ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLNode TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLNode;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_xml::XMLNodeTI; }
protected:
    XMLNode(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode> firstChild;  // 0x40
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode> lastChild;  // 0x48
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode> nextSibling;  // 0x50
    Scaleform::GFx::ASString nodeName;  // 0x58
    unsigned long nodeType;  // 0x60
    Scaleform::GFx::ASString nodeValue;  // 0x68
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode> parentNode;  // 0x70
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode> previousSibling;  // 0x78
};

}  // namespace fl_xml

}  // namespace Instances

namespace InstanceTraits {

namespace fl_xml {

class XMLNode : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_xml::XMLNode InstanceType;
    XMLNode(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLNode &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLNode &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[8];
    static const Scaleform::GFx::AS3::ThunkInfo ti[14];
    static const Scaleform::GFx::AS3::TypeInfo * tit[21];
};

}  // namespace fl_xml

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_xml {

class XMLNode : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLNode InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_xml::XMLNode InstanceType;
    XMLNode(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_xml

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
