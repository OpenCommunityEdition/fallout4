// The inline functions and templates of headers that the original's compiler wrote out for AS3_Obj_Xml_All.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/xml/as3_obj_xml_xmldocument.h"
#include "scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnode.h"
#include "scaleform/kernel/sf_refcount.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode>);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument>::Pickable(Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode>::Pickable(Scaleform::GFx::AS3::Instances::fl_xml::XMLNode *);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode>::SPtr(Scaleform::GFx::AS3::Instances::fl_xml::XMLNode *);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode>::~SPtr();
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode>::AddRef() const;
template Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_xml::XMLNode * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode>::GetPtr() const;
template struct Emit<Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode> (*)(Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLNode &), &Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLNode::MakeInstance>;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode>::Release();
