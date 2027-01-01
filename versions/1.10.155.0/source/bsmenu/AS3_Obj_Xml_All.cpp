#include <stddef.h>
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/xml/as3_obj_xml_xmldocument.h"
#include "scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnode.h"
#include "scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnodetype.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_xml {

XMLDocument::XMLDocument(InstanceTraits::Traits &t) : XMLNode(t), ignoreWhite(false) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_xml {

const TypeInfo *XMLDocument::tit[7] = {
    &AS3::fl_xml::XMLNodeTI, &AS3::fl::StringTI,
    &AS3::fl_xml::XMLNodeTI, &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
};

const ThunkInfo XMLDocument::ti[4] = {
    {&ThunkInfo::EmptyFunc, &XMLDocument::tit[0], "createElement", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLDocument::tit[2], "createTextNode", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLDocument::tit[4], "parseXML", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLDocument::tit[6], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

const MemberInfo XMLDocument::mi[4] = {
    {"docTypeDecl", NULL, offsetof(Instances::fl_xml::XMLDocument, docTypeDecl), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 0},
    {"idMap", NULL, offsetof(Instances::fl_xml::XMLDocument, idMap), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 0},
    {"ignoreWhite", NULL, offsetof(Instances::fl_xml::XMLDocument, ignoreWhite), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"xmlDecl", NULL, offsetof(Instances::fl_xml::XMLDocument, xmlDecl), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 0},
};

XMLDocument::XMLDocument(VM &vm, const ClassInfo &ci) : fl_xml::XMLNode(vm, ci) {}

void XMLDocument::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<XMLDocument &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_xml {

XMLDocument::XMLDocument(VM &vm, const ClassInfo &ci) : fl_xml::XMLNode(vm, ci) {}

Pickable<Traits> XMLDocument::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) XMLDocument(vm, AS3::fl_xml::XMLDocumentCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_xml::XMLDocumentCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_xml {

const TypeInfo XMLDocumentTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_xml::XMLDocument::InstanceType),
    0, 0, 4, 4,
    "XMLDocument", "flash.xml", &AS3::fl_xml::XMLNodeTI,
    TypeInfo::None
};

const ClassInfo XMLDocumentCI = {
    &XMLDocumentTI,
    ClassTraits::fl_xml::XMLDocument::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_xml::XMLDocument::ti,
    InstanceTraits::fl_xml::XMLDocument::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_xml {

const TypeInfo *XMLNode::tit[21] = {
    &AS3::fl::ObjectTI,
    NULL, &AS3::fl::ObjectTI,
    &AS3::fl::ArrayTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl_xml::XMLNodeTI,
    &AS3::fl_xml::XMLNodeTI, &AS3::fl::BooleanTI,
    &AS3::fl::StringTI, &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl_xml::XMLNodeTI, &AS3::fl_xml::XMLNodeTI,
    NULL,
    &AS3::fl::StringTI,
};

const ThunkInfo XMLNode::ti[14] = {
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[0], "attributes", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[1], "attributes", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[3], "childNodes", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[4], "localName", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[5], "namespaceURI", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[6], "prefix", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[7], "appendChild", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[9], "cloneNode", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[11], "getNamespaceForPrefix", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[13], "getPrefixForNamespace", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[15], "hasChildNodes", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[16], "insertBefore", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[19], "removeNode", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLNode::tit[20], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

const MemberInfo XMLNode::mi[8] = {
    {"firstChild", NULL, offsetof(Instances::fl_xml::XMLNode, firstChild), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 0},
    {"lastChild", NULL, offsetof(Instances::fl_xml::XMLNode, lastChild), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 0},
    {"nextSibling", NULL, offsetof(Instances::fl_xml::XMLNode, nextSibling), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 0},
    {"nodeName", NULL, offsetof(Instances::fl_xml::XMLNode, nodeName), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"nodeType", NULL, offsetof(Instances::fl_xml::XMLNode, nodeType), Abc::NS_Public, SlotInfo::BT_UInt, 0},
    {"nodeValue", NULL, offsetof(Instances::fl_xml::XMLNode, nodeValue), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"parentNode", NULL, offsetof(Instances::fl_xml::XMLNode, parentNode), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 0},
    {"previousSibling", NULL, offsetof(Instances::fl_xml::XMLNode, previousSibling), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 0},
};

XMLNode::XMLNode(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void XMLNode::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<XMLNode &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_xml {

XMLNode::XMLNode(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> XMLNode::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) XMLNode(vm, AS3::fl_xml::XMLNodeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_xml::XMLNodeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_xml {

const TypeInfo XMLNodeTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_xml::XMLNode::InstanceType),
    0, 0, 14, 8,
    "XMLNode", "flash.xml", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo XMLNodeCI = {
    &XMLNodeTI,
    ClassTraits::fl_xml::XMLNode::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_xml::XMLNode::ti,
    InstanceTraits::fl_xml::XMLNode::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_xml {

XMLNodeType::XMLNodeType(ClassTraits::Traits &t) :
    Class(t), ELEMENT_NODE(1), TEXT_NODE(3) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_xml {

const MemberInfo XMLNodeType::mi[2] = {
    {"ELEMENT_NODE", NULL, offsetof(Classes::fl_xml::XMLNodeType, ELEMENT_NODE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"TEXT_NODE", NULL, offsetof(Classes::fl_xml::XMLNodeType, TEXT_NODE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
};

XMLNodeType::XMLNodeType(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> XMLNodeType::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) XMLNodeType(vm, AS3::fl_xml::XMLNodeTypeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_xml::XMLNodeTypeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_xml {

const TypeInfo XMLNodeTypeTI = {
    TypeInfo::CompileTime | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_xml::XMLNodeType::InstanceType),
    0, 2, 0, 0,
    "XMLNodeType", "flash.xml", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo XMLNodeTypeCI = {
    &XMLNodeTypeTI,
    ClassTraits::fl_xml::XMLNodeType::MakeClassTraits,
    NULL,
    ClassTraits::fl_xml::XMLNodeType::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_xml
