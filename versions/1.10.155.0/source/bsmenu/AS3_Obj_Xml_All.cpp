#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/xml/as3_obj_xml_xmldocument.h"
#include "scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnode.h"
#include "scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnodetype.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_xml {

XMLNodeType::XMLNodeType(ClassTraits::Traits &arTraits) : Class(arTraits), ELEMENT_NODE(1), TEXT_NODE(3) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_xml {

XMLDocument::XMLDocument(InstanceTraits::Traits &arTraits) : XMLNode(arTraits), ignoreWhite(false) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_xml {

XMLNodeType::XMLNodeType(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_xml {

XMLDocument::XMLDocument(VM &arVM, const ClassInfo &arClassInfo) : XMLNode(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_xml {

XMLDocument::XMLDocument(VM &arVM, const ClassInfo &arClassInfo) : XMLNode(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_xml {

XMLNode::XMLNode(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_xml

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_xml {

XMLNode::XMLNode(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_xml
