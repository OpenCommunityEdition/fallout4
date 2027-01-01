#include "scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.h"
#include "scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_external {

ExternalInterface::ExternalInterface(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_external

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_external {

void ExtensionContext::actionScriptDataGet(SPtr<fl::Object> &arSPtr) {}

void ExtensionContext::actionScriptDataSet(const Value &arValue, const Value &arValue2) {}

void ExtensionContext::call(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {}

void ExtensionContext::dispose(const Value &arValue) {}

ExtensionContext::~ExtensionContext() {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_external

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_external {

ExtensionContext::ExtensionContext(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_external

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_external {

ExtensionContext::ExtensionContext(ClassTraits::Traits &arTraits) : Class(arTraits) {}

void ExtensionContext::createExtensionContext(SPtr<Instances::fl_external::ExtensionContext> &arSPtr, const ASString &arASString,
                                              const ASString &arASString2) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_external

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_external {

ExternalInterface::ExternalInterface(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_external

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_external {

void ExtensionContext::getExtensionDirectory(ASString &arASString, const ASString &arASString2) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_external

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_external {

ExtensionContext::ExtensionContext(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_external
