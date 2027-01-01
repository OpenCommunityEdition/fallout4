#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/xml/as3_obj_xml_xmldocument.h"

// What the combined source of the package fl_xml has inline: the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline Instances::fl_xml::XMLDocument::XMLDocument(InstanceTraits::Traits &t) : XMLNode(t), ignoreWhite(false) { }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
