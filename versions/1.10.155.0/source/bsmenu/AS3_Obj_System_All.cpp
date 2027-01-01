#include "scaleform/gfx/as3/obj/system/as3_obj_system_applicationdomain.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_capabilities.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_ime.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_imeconversionmode.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_loadercontext.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_security.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_securitydomain.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_securitypanel.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_system.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

Capabilities::Capabilities(ClassTraits::Traits &arTraits) : Class(arTraits) {}

IME::IME(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_system {

SecurityDomain::SecurityDomain(InstanceTraits::Traits &arTraits) : fl::Object(arTraits) {}

LoaderContext::LoaderContext(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), allowLoadBytesCodeExecution(false),
                             checkPolicyFile(false) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

SecurityPanel::SecurityPanel(ClassTraits::Traits &arTraits) : Class(arTraits), CAMERA("camera"), DEFAULT("default"), DISPLAY("display"),
                             LOCAL_STORAGE("localStorage"), MICROPHONE("microphone"), PRIVACY("privacy"),
                             SETTINGS_MANAGER("settingsManager") {}

IMEConversionMode::IMEConversionMode(ClassTraits::Traits &arTraits) : Class(arTraits), ALPHANUMERIC_FULL("ALPHANUMERIC_FULL"),
                                     ALPHANUMERIC_HALF("ALPHANUMERIC_HALF"), CHINESE("CHINESE"), JAPANESE_HIRAGANA("JAPANESE_HIRAGANA"),
                                     JAPANESE_KATAKANA_FULL("JAPANESE_KATAKANA_FULL"), JAPANESE_KATAKANA_HALF("JAPANESE_KATAKANA_HALF"),
                                     KOREAN("KOREAN"), UNKNOWN("UNKNOWN") {}

void Capabilities::hasAccessibilityGet(bool &arValue) {
    arValue = false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_system {

SecurityDomain::SecurityDomain(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

Security::Security(ClassTraits::Traits &arTraits) : Class(arTraits), APPLICATION("application"), LOCAL_TRUSTED("localTrusted"),
                   LOCAL_WITH_FILE("localWithFile"), LOCAL_WITH_NETWORK("localWithNetwork"), REMOTE("remote") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

SecurityPanel::SecurityPanel(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

IMEConversionMode::IMEConversionMode(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

SecurityDomain::SecurityDomain(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_system {

LoaderContext::LoaderContext(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

Security::Security(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

void Capabilities::hasPrintingGet(bool &arValue) {
    arValue = false;
}

System::System(ClassTraits::Traits &arTraits) : Class(arTraits), useCodePage(false) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

LoaderContext::LoaderContext(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

void Capabilities::hasScreenBroadcastGet(bool &arValue) {
    arValue = false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

SecurityDomain::SecurityDomain(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

void Capabilities::hasScreenPlaybackGet(bool &arValue) {
    arValue = false;
}

void System::totalMemoryGet(unsigned long &arValue) {
    arValue = Memory::pGlobalHeap->GetTotalFootprint();
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_system {

ApplicationDomain::ApplicationDomain(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

void Capabilities::isDebuggerGet(bool &arValue) {
    arValue = false;
}

ApplicationDomain::ApplicationDomain(ClassTraits::Traits &arTraits) : Class(arTraits) {}

void Capabilities::localFileReadDisableGet(bool &arValue) {
    arValue = false;
}

void Capabilities::osGet(ASString &arASString) {
    arASString = "Windows";
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

ApplicationDomain::ApplicationDomain(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

IME::IME(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

System::System(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

void Capabilities::versionGet(ASString &arASString) {
    arASString = "WIN 10,1,0,0";
}

void Capabilities::getOSName(ASString &arASString) {
    arASString = "Windows";
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

Capabilities::Capabilities(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system
