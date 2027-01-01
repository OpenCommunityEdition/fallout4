#include "scaleform/gfx/as3/obj/security/as3_obj_security_iuridereferencer.h"
#include "scaleform/gfx/as3/obj/security/as3_obj_security_xmlsignaturevalidator.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_security {

IURIDereferencer::IURIDereferencer(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

XMLSignatureValidator::XMLSignatureValidator(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_security
