#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_vm.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class CheckResult; class Object; class VM; class VMAbcFile; class Value; class XMLSupportImpl; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class TraitInfo; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class XML; class XMLList; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Namespace; class QName; class XML; class XMLElement; class XMLList; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class XMLSupportImpl : public Scaleform::GFx::AS3::XMLSupport {
public:
    typedef Scaleform::GFx::AS3::XMLSupport Parent;
protected:
    XMLSupportImpl(Scaleform::GFx::AS3::VM &);
public:
    virtual ~XMLSupportImpl();
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual Scaleform::GFx::AS3::CheckResult EqualsXML(bool &, bool &, Scaleform::GFx::AS3::Instances::fl::XML &, const Scaleform::GFx::AS3::Value &) const;
    virtual Scaleform::GFx::AS3::CheckResult EqualsXML(bool &, Scaleform::GFx::AS3::Instances::fl::XML &, Scaleform::GFx::AS3::Instances::fl::XML &) const;
    virtual Scaleform::GFx::AS3::CheckResult EqualsXMLList(bool &, Scaleform::GFx::AS3::Instances::fl::XMLList &, const Scaleform::GFx::AS3::Value &) const;
    virtual Scaleform::GFx::AS3::CheckResult EqualsQName(bool &, Scaleform::GFx::AS3::Instances::fl::QName &, Scaleform::GFx::AS3::Instances::fl::QName &) const;
    virtual bool Add(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object &, Scaleform::GFx::AS3::Object &) const;
    virtual Scaleform::GFx::AS3::CheckResult ToXMLString(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &) const;
    virtual void DescribeType(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &, const Scaleform::GFx::AS3::Value &) const;
    virtual const Scaleform::GFx::AS3::ClassTraits::Traits * GetClassTraitsXML() const;
    virtual Scaleform::GFx::AS3::InstanceTraits::Traits * GetITraitsXML() const;
    virtual const Scaleform::GFx::AS3::ClassTraits::Traits * GetClassTraitsXMLList() const;
    virtual Scaleform::GFx::AS3::InstanceTraits::Traits * GetITraitsXMLList() const;
private:
    Scaleform::GFx::AS3::XMLSupportImpl & operator=(const Scaleform::GFx::AS3::XMLSupportImpl &);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XML> MakeXML() const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> MakeXMLList() const;
    static Scaleform::GFx::ASString GetQualifiedName(const Scaleform::GFx::AS3::Instances::fl::Namespace &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Traits::QNameFormat);
    void DescribeMetaData(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Instances::fl::XMLElement &, const Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::TraitInfo &) const;
    void DescribeTraits(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Instances::fl::XMLElement &, const Scaleform::GFx::AS3::Traits &) const;
    Scaleform::GFx::AS3::VM & GetVM();
    Scaleform::GFx::AS3::VM & VMRef;  // 0x30
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl::XML> TraitsXML;  // 0x38
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl::XMLList> TraitsXMLList;  // 0x40
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
