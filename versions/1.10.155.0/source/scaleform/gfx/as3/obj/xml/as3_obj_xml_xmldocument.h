#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnode.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_xml { class XMLDocument; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_xml { class XMLDocument; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_xml { class XMLDocument; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_xml { class XMLDocument; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_xml {

extern const Scaleform::GFx::AS3::TypeInfo XMLDocumentTI;
extern const Scaleform::GFx::AS3::ClassInfo XMLDocumentCI;

}  // namespace fl_xml

namespace Instances {

namespace fl_xml {

class XMLDocument : public Scaleform::GFx::AS3::Instances::fl_xml::XMLNode {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_xml::XMLDocument ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLDocument TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLDocument;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_xml::XMLDocumentTI; }
protected:
    XMLDocument(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> docTypeDecl;  // 0x80
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> idMap;  // 0x88
    bool ignoreWhite;  // 0x90
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> xmlDecl;  // 0x98
};

}  // namespace fl_xml

}  // namespace Instances

namespace InstanceTraits {

namespace fl_xml {

class XMLDocument : public Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLNode {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument InstanceType;
    XMLDocument(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLDocument &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLDocument &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[4];
    static const Scaleform::GFx::AS3::ThunkInfo ti[4];
    static const Scaleform::GFx::AS3::TypeInfo * tit[7];
};

}  // namespace fl_xml

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_xml {

class XMLDocument : public Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLNode {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLDocument InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument InstanceType;
    XMLDocument(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_xml

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
