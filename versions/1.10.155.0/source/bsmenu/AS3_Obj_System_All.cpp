#include <stddef.h>
#include "scaleform/gfx/as3/as3_flashui.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_applicationdomain.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_capabilities.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_ime.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_imeconversionmode.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_loadercontext.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_security.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_securitydomain.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_securitypanel.h"
#include "scaleform/gfx/as3/obj/system/as3_obj_system_system.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_system::ApplicationDomain, Instances::fl_system::ApplicationDomain::mid_parentDomainGet,
                    SPtr<Instances::fl_system::ApplicationDomain>> TFunc_Instances_ApplicationDomain_parentDomainGet;
typedef ThunkFunc1<Instances::fl_system::ApplicationDomain, Instances::fl_system::ApplicationDomain::mid_getDefinition, Value,
                    const ASString &> TFunc_Instances_ApplicationDomain_getDefinition;
typedef ThunkFunc1<Instances::fl_system::ApplicationDomain, Instances::fl_system::ApplicationDomain::mid_hasDefinition, bool,
                    const ASString &> TFunc_Instances_ApplicationDomain_hasDefinition;

template <> const TFunc_Instances_ApplicationDomain_parentDomainGet::TMethod TFunc_Instances_ApplicationDomain_parentDomainGet::Method
    = &Instances::fl_system::ApplicationDomain::parentDomainGet;
template <> const TFunc_Instances_ApplicationDomain_getDefinition::TMethod TFunc_Instances_ApplicationDomain_getDefinition::Method
    = &Instances::fl_system::ApplicationDomain::getDefinition;
template <> const TFunc_Instances_ApplicationDomain_hasDefinition::TMethod TFunc_Instances_ApplicationDomain_hasDefinition::Method
    = &Instances::fl_system::ApplicationDomain::hasDefinition;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_system {

void ApplicationDomain::SetAppDomain(VMAppDomain &arVMAppDomain) {
    VMDomain.SetPtr(&arVMAppDomain);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_system {

const TypeInfo *ApplicationDomain::tit[5] = {
    &AS3::fl_system::ApplicationDomainTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI, &AS3::fl::StringTI,
};

const ThunkInfo ApplicationDomain::ti[3] = {
    {TFunc_Instances_ApplicationDomain_parentDomainGet::Func, &ApplicationDomain::tit[0], "parentDomain", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
    {TFunc_Instances_ApplicationDomain_getDefinition::Func, &ApplicationDomain::tit[1], "getDefinition", NULL, Abc::NS_Public, CT_Method,
     1, 1, 0, 0, NULL},
    {TFunc_Instances_ApplicationDomain_hasDefinition::Func, &ApplicationDomain::tit[3], "hasDefinition", NULL, Abc::NS_Public, CT_Method,
     1, 1, 0, 0, NULL},
};

ApplicationDomain::ApplicationDomain(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

ApplicationDomain::ApplicationDomain(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Classes::fl_system::ApplicationDomain, Classes::fl_system::ApplicationDomain::mid_currentDomainGet,
                    SPtr<Instances::fl_system::ApplicationDomain>> TFunc_Classes_ApplicationDomain_currentDomainGet;

template <> const TFunc_Classes_ApplicationDomain_currentDomainGet::TMethod TFunc_Classes_ApplicationDomain_currentDomainGet::Method
    = &Classes::fl_system::ApplicationDomain::currentDomainGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

const TypeInfo *ApplicationDomain::tit[1] = {
    &AS3::fl_system::ApplicationDomainTI,
};

const ThunkInfo ApplicationDomain::ti[1] = {
    {TFunc_Classes_ApplicationDomain_currentDomainGet::Func, &ApplicationDomain::tit[0], "currentDomain", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
};

ApplicationDomain::ApplicationDomain(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> ApplicationDomain::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ApplicationDomain(vm, AS3::fl_system::ApplicationDomainCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_system::ApplicationDomainCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_system {

const TypeInfo ApplicationDomainTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_system::ApplicationDomain::InstanceType),
    1, 0, 3, 0,
    "ApplicationDomain", "flash.system", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ApplicationDomainCI = {
    &ApplicationDomainTI,
    ClassTraits::fl_system::ApplicationDomain::MakeClassTraits,
    ClassTraits::fl_system::ApplicationDomain::ti,
    NULL,
    InstanceTraits::fl_system::ApplicationDomain::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

Capabilities::Capabilities(ClassTraits::Traits &t) : Class(t) {}

void Capabilities::avHardwareDisableGet(bool &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::avHardwareDisableGet");
}

void Capabilities::hasAccessibilityGet(bool &result) {
    result = false;
}

void Capabilities::hasAudioGet(bool &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::hasAudioGet");
}

void Capabilities::hasAudioEncoderGet(bool &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::hasAudioEncoderGet");
}

void Capabilities::hasEmbeddedVideoGet(bool &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::hasEmbeddedVideoGet");
}

void Capabilities::hasMP3Get(bool &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::hasMP3Get");
}

void Capabilities::hasPrintingGet(bool &result) {
    result = false;
}

void Capabilities::hasScreenBroadcastGet(bool &result) {
    result = false;
}

void Capabilities::hasScreenPlaybackGet(bool &result) {
    result = false;
}

void Capabilities::hasStreamingAudioGet(bool &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::hasStreamingAudioGet");
}

void Capabilities::hasStreamingVideoGet(bool &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::hasStreamingVideoGet");
}

void Capabilities::hasTLSGet(bool &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::hasTLSGet");
}

void Capabilities::hasVideoEncoderGet(bool &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::hasVideoEncoderGet");
}

void Capabilities::isDebuggerGet(bool &result) {
    result = false;
}

void Capabilities::languageGet(ASString &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::languageGet");
}

void Capabilities::localFileReadDisableGet(bool &result) {
    result = false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

void Scaleform::GFx::AS3::Classes::fl_system::Capabilities::manufacturerGet(Scaleform::GFx::ASString &result) {
    result = "Scaleform ";
    ASString os = GetVM().GetStringManager().CreateEmptyString();
    os = "Windows";
    result.Append(os);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

void Capabilities::osGet(ASString &result) {
    result = "Windows";
}

void Capabilities::pixelAspectRatioGet(double &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::pixelAspectRatioGet");
}

void Capabilities::screenColorGet(ASString &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::screenColorGet");
}

void Capabilities::screenDPIGet(double &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::screenDPIGet");
}

void Capabilities::screenResolutionXGet(double &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::screenResolutionXGet");
}

void Capabilities::screenResolutionYGet(double &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::screenResolutionYGet");
}

void Capabilities::serverStringGet(ASString &) {
    WARN_NOT_IMPLEMENTED("class_::Capabilities::serverStringGet");
}

void Capabilities::versionGet(ASString &result) {
    result = "WIN 10,1,0,0";
}

void Capabilities::getOSName(ASString &result) {
    result = "Windows";
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_avHardwareDisableGet, bool>
    TFunc_Classes_Capabilities_avHardwareDisableGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_hasAccessibilityGet, bool>
    TFunc_Classes_Capabilities_hasAccessibilityGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_hasAudioGet, bool>
    TFunc_Classes_Capabilities_hasAudioGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_hasAudioEncoderGet, bool>
    TFunc_Classes_Capabilities_hasAudioEncoderGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_hasEmbeddedVideoGet, bool>
    TFunc_Classes_Capabilities_hasEmbeddedVideoGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_hasIMEGet, bool>
    TFunc_Classes_Capabilities_hasIMEGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_hasMP3Get, bool>
    TFunc_Classes_Capabilities_hasMP3Get;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_hasPrintingGet, bool>
    TFunc_Classes_Capabilities_hasPrintingGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_hasScreenBroadcastGet, bool>
    TFunc_Classes_Capabilities_hasScreenBroadcastGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_hasScreenPlaybackGet, bool>
    TFunc_Classes_Capabilities_hasScreenPlaybackGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_hasStreamingAudioGet, bool>
    TFunc_Classes_Capabilities_hasStreamingAudioGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_hasStreamingVideoGet, bool>
    TFunc_Classes_Capabilities_hasStreamingVideoGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_hasTLSGet, bool>
    TFunc_Classes_Capabilities_hasTLSGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_hasVideoEncoderGet, bool>
    TFunc_Classes_Capabilities_hasVideoEncoderGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_isDebuggerGet, bool>
    TFunc_Classes_Capabilities_isDebuggerGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_languageGet, ASString>
    TFunc_Classes_Capabilities_languageGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_localFileReadDisableGet, bool>
    TFunc_Classes_Capabilities_localFileReadDisableGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_manufacturerGet, ASString>
    TFunc_Classes_Capabilities_manufacturerGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_osGet, ASString>
    TFunc_Classes_Capabilities_osGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_pixelAspectRatioGet, double>
    TFunc_Classes_Capabilities_pixelAspectRatioGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_playerTypeGet, ASString>
    TFunc_Classes_Capabilities_playerTypeGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_screenColorGet, ASString>
    TFunc_Classes_Capabilities_screenColorGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_screenDPIGet, double>
    TFunc_Classes_Capabilities_screenDPIGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_screenResolutionXGet, double>
    TFunc_Classes_Capabilities_screenResolutionXGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_screenResolutionYGet, double>
    TFunc_Classes_Capabilities_screenResolutionYGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_serverStringGet, ASString>
    TFunc_Classes_Capabilities_serverStringGet;
typedef ThunkFunc0<Classes::fl_system::Capabilities, Classes::fl_system::Capabilities::mid_versionGet, ASString>
    TFunc_Classes_Capabilities_versionGet;

template <> const TFunc_Classes_Capabilities_avHardwareDisableGet::TMethod TFunc_Classes_Capabilities_avHardwareDisableGet::Method
    = &Classes::fl_system::Capabilities::avHardwareDisableGet;
template <> const TFunc_Classes_Capabilities_hasAccessibilityGet::TMethod TFunc_Classes_Capabilities_hasAccessibilityGet::Method
    = &Classes::fl_system::Capabilities::hasAccessibilityGet;
template <> const TFunc_Classes_Capabilities_hasAudioGet::TMethod TFunc_Classes_Capabilities_hasAudioGet::Method
    = &Classes::fl_system::Capabilities::hasAudioGet;
template <> const TFunc_Classes_Capabilities_hasAudioEncoderGet::TMethod TFunc_Classes_Capabilities_hasAudioEncoderGet::Method
    = &Classes::fl_system::Capabilities::hasAudioEncoderGet;
template <> const TFunc_Classes_Capabilities_hasEmbeddedVideoGet::TMethod TFunc_Classes_Capabilities_hasEmbeddedVideoGet::Method
    = &Classes::fl_system::Capabilities::hasEmbeddedVideoGet;
template <> const TFunc_Classes_Capabilities_hasIMEGet::TMethod TFunc_Classes_Capabilities_hasIMEGet::Method
    = &Classes::fl_system::Capabilities::hasIMEGet;
template <> const TFunc_Classes_Capabilities_hasMP3Get::TMethod TFunc_Classes_Capabilities_hasMP3Get::Method
    = &Classes::fl_system::Capabilities::hasMP3Get;
template <> const TFunc_Classes_Capabilities_hasPrintingGet::TMethod TFunc_Classes_Capabilities_hasPrintingGet::Method
    = &Classes::fl_system::Capabilities::hasPrintingGet;
template <> const TFunc_Classes_Capabilities_hasScreenBroadcastGet::TMethod TFunc_Classes_Capabilities_hasScreenBroadcastGet::Method
    = &Classes::fl_system::Capabilities::hasScreenBroadcastGet;
template <> const TFunc_Classes_Capabilities_hasScreenPlaybackGet::TMethod TFunc_Classes_Capabilities_hasScreenPlaybackGet::Method
    = &Classes::fl_system::Capabilities::hasScreenPlaybackGet;
template <> const TFunc_Classes_Capabilities_hasStreamingAudioGet::TMethod TFunc_Classes_Capabilities_hasStreamingAudioGet::Method
    = &Classes::fl_system::Capabilities::hasStreamingAudioGet;
template <> const TFunc_Classes_Capabilities_hasStreamingVideoGet::TMethod TFunc_Classes_Capabilities_hasStreamingVideoGet::Method
    = &Classes::fl_system::Capabilities::hasStreamingVideoGet;
template <> const TFunc_Classes_Capabilities_hasTLSGet::TMethod TFunc_Classes_Capabilities_hasTLSGet::Method
    = &Classes::fl_system::Capabilities::hasTLSGet;
template <> const TFunc_Classes_Capabilities_hasVideoEncoderGet::TMethod TFunc_Classes_Capabilities_hasVideoEncoderGet::Method
    = &Classes::fl_system::Capabilities::hasVideoEncoderGet;
template <> const TFunc_Classes_Capabilities_isDebuggerGet::TMethod TFunc_Classes_Capabilities_isDebuggerGet::Method
    = &Classes::fl_system::Capabilities::isDebuggerGet;
template <> const TFunc_Classes_Capabilities_languageGet::TMethod TFunc_Classes_Capabilities_languageGet::Method
    = &Classes::fl_system::Capabilities::languageGet;
template <> const TFunc_Classes_Capabilities_localFileReadDisableGet::TMethod TFunc_Classes_Capabilities_localFileReadDisableGet::Method
    = &Classes::fl_system::Capabilities::localFileReadDisableGet;
template <> const TFunc_Classes_Capabilities_manufacturerGet::TMethod TFunc_Classes_Capabilities_manufacturerGet::Method
    = &Classes::fl_system::Capabilities::manufacturerGet;
template <> const TFunc_Classes_Capabilities_osGet::TMethod TFunc_Classes_Capabilities_osGet::Method
    = &Classes::fl_system::Capabilities::osGet;
template <> const TFunc_Classes_Capabilities_pixelAspectRatioGet::TMethod TFunc_Classes_Capabilities_pixelAspectRatioGet::Method
    = &Classes::fl_system::Capabilities::pixelAspectRatioGet;
template <> const TFunc_Classes_Capabilities_playerTypeGet::TMethod TFunc_Classes_Capabilities_playerTypeGet::Method
    = &Classes::fl_system::Capabilities::playerTypeGet;
template <> const TFunc_Classes_Capabilities_screenColorGet::TMethod TFunc_Classes_Capabilities_screenColorGet::Method
    = &Classes::fl_system::Capabilities::screenColorGet;
template <> const TFunc_Classes_Capabilities_screenDPIGet::TMethod TFunc_Classes_Capabilities_screenDPIGet::Method
    = &Classes::fl_system::Capabilities::screenDPIGet;
template <> const TFunc_Classes_Capabilities_screenResolutionXGet::TMethod TFunc_Classes_Capabilities_screenResolutionXGet::Method
    = &Classes::fl_system::Capabilities::screenResolutionXGet;
template <> const TFunc_Classes_Capabilities_screenResolutionYGet::TMethod TFunc_Classes_Capabilities_screenResolutionYGet::Method
    = &Classes::fl_system::Capabilities::screenResolutionYGet;
template <> const TFunc_Classes_Capabilities_serverStringGet::TMethod TFunc_Classes_Capabilities_serverStringGet::Method
    = &Classes::fl_system::Capabilities::serverStringGet;
template <> const TFunc_Classes_Capabilities_versionGet::TMethod TFunc_Classes_Capabilities_versionGet::Method
    = &Classes::fl_system::Capabilities::versionGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

const TypeInfo *Capabilities::tit[27] = {
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
};

const ThunkInfo Capabilities::ti[27] = {
    {TFunc_Classes_Capabilities_avHardwareDisableGet::Func, &Capabilities::tit[0], "avHardwareDisable", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_hasAccessibilityGet::Func, &Capabilities::tit[1], "hasAccessibility", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Classes_Capabilities_hasAudioGet::Func, &Capabilities::tit[2], "hasAudio", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_hasAudioEncoderGet::Func, &Capabilities::tit[3], "hasAudioEncoder", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Classes_Capabilities_hasEmbeddedVideoGet::Func, &Capabilities::tit[4], "hasEmbeddedVideo", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Classes_Capabilities_hasIMEGet::Func, &Capabilities::tit[5], "hasIME", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_hasMP3Get::Func, &Capabilities::tit[6], "hasMP3", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_hasPrintingGet::Func, &Capabilities::tit[7], "hasPrinting", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_hasScreenBroadcastGet::Func, &Capabilities::tit[8], "hasScreenBroadcast", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_hasScreenPlaybackGet::Func, &Capabilities::tit[9], "hasScreenPlayback", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_hasStreamingAudioGet::Func, &Capabilities::tit[10], "hasStreamingAudio", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_hasStreamingVideoGet::Func, &Capabilities::tit[11], "hasStreamingVideo", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_hasTLSGet::Func, &Capabilities::tit[12], "hasTLS", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_hasVideoEncoderGet::Func, &Capabilities::tit[13], "hasVideoEncoder", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Classes_Capabilities_isDebuggerGet::Func, &Capabilities::tit[14], "isDebugger", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_languageGet::Func, &Capabilities::tit[15], "language", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_localFileReadDisableGet::Func, &Capabilities::tit[16], "localFileReadDisable", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_manufacturerGet::Func, &Capabilities::tit[17], "manufacturer", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Classes_Capabilities_osGet::Func, &Capabilities::tit[18], "os", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_pixelAspectRatioGet::Func, &Capabilities::tit[19], "pixelAspectRatio", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_playerTypeGet::Func, &Capabilities::tit[20], "playerType", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_screenColorGet::Func, &Capabilities::tit[21], "screenColor", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Classes_Capabilities_screenDPIGet::Func, &Capabilities::tit[22], "screenDPI", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_screenResolutionXGet::Func, &Capabilities::tit[23], "screenResolutionX", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_screenResolutionYGet::Func, &Capabilities::tit[24], "screenResolutionY", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Classes_Capabilities_serverStringGet::Func, &Capabilities::tit[25], "serverString", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Classes_Capabilities_versionGet::Func, &Capabilities::tit[26], "version", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
};

Capabilities::Capabilities(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Capabilities::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Capabilities(vm, AS3::fl_system::CapabilitiesCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_system::CapabilitiesCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_system {

const TypeInfo CapabilitiesTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_system::Capabilities::InstanceType),
    27, 0, 0, 0,
    "Capabilities", "flash.system", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo CapabilitiesCI = {
    &CapabilitiesTI,
    ClassTraits::fl_system::Capabilities::MakeClassTraits,
    ClassTraits::fl_system::Capabilities::ti,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

IME::IME(ClassTraits::Traits &t) : Class(t) {}

void IME::doConversion(const Value &) {
    WARN_NOT_IMPLEMENTED("class_::IME::doConversion");
}

void IME::setCompositionString(const Value &, const ASString &) {
    WARN_NOT_IMPLEMENTED("class_::IME::setCompositionString");
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Classes::fl_system::IME, Classes::fl_system::IME::mid_conversionModeSet, const Value, const ASString &>
    TFunc_Classes_IME_conversionModeSet;
typedef ThunkFunc0<Classes::fl_system::IME, Classes::fl_system::IME::mid_conversionModeGet, ASString> TFunc_Classes_IME_conversionModeGet;
typedef ThunkFunc0<Classes::fl_system::IME, Classes::fl_system::IME::mid_enabledGet, bool> TFunc_Classes_IME_enabledGet;
typedef ThunkFunc1<Classes::fl_system::IME, Classes::fl_system::IME::mid_enabledSet, const Value, bool> TFunc_Classes_IME_enabledSet;
typedef ThunkFunc0<Classes::fl_system::IME, Classes::fl_system::IME::mid_doConversion, const Value> TFunc_Classes_IME_doConversion;
typedef ThunkFunc1<Classes::fl_system::IME, Classes::fl_system::IME::mid_setCompositionString, const Value, const ASString &>
    TFunc_Classes_IME_setCompositionString;

template <> const TFunc_Classes_IME_conversionModeSet::TMethod TFunc_Classes_IME_conversionModeSet::Method
    = &Classes::fl_system::IME::conversionModeSet;
template <> const TFunc_Classes_IME_conversionModeGet::TMethod TFunc_Classes_IME_conversionModeGet::Method
    = &Classes::fl_system::IME::conversionModeGet;
template <> const TFunc_Classes_IME_enabledGet::TMethod TFunc_Classes_IME_enabledGet::Method = &Classes::fl_system::IME::enabledGet;
template <> const TFunc_Classes_IME_enabledSet::TMethod TFunc_Classes_IME_enabledSet::Method = &Classes::fl_system::IME::enabledSet;
template <> const TFunc_Classes_IME_doConversion::TMethod TFunc_Classes_IME_doConversion::Method = &Classes::fl_system::IME::doConversion;
template <> const TFunc_Classes_IME_setCompositionString::TMethod TFunc_Classes_IME_setCompositionString::Method
    = &Classes::fl_system::IME::setCompositionString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

const TypeInfo *IME::tit[9] = {
    NULL, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    NULL,
    NULL, &AS3::fl::StringTI,
};

const ThunkInfo IME::ti[6] = {
    {TFunc_Classes_IME_conversionModeSet::Func, &IME::tit[0], "conversionMode", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Classes_IME_conversionModeGet::Func, &IME::tit[2], "conversionMode", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_IME_enabledGet::Func, &IME::tit[3], "enabled", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_IME_enabledSet::Func, &IME::tit[4], "enabled", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Classes_IME_doConversion::Func, &IME::tit[6], "doConversion", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Classes_IME_setCompositionString::Func, &IME::tit[7], "setCompositionString", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

IME::IME(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> IME::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IME(vm, AS3::fl_system::IMECI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_system::IMECI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_system {

const TypeInfo IMETI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_system::IME::InstanceType),
    6, 0, 0, 0,
    "IME", "flash.system", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo IMECI = {
    &IMETI,
    ClassTraits::fl_system::IME::MakeClassTraits,
    ClassTraits::fl_system::IME::ti,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

IMEConversionMode::IMEConversionMode(ClassTraits::Traits &t) :
    Class(t), ALPHANUMERIC_FULL("ALPHANUMERIC_FULL"), ALPHANUMERIC_HALF("ALPHANUMERIC_HALF"), CHINESE("CHINESE"),
    JAPANESE_HIRAGANA("JAPANESE_HIRAGANA"), JAPANESE_KATAKANA_FULL("JAPANESE_KATAKANA_FULL"),
    JAPANESE_KATAKANA_HALF("JAPANESE_KATAKANA_HALF"), KOREAN("KOREAN"), UNKNOWN("UNKNOWN") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

const MemberInfo IMEConversionMode::mi[8] = {
    {"ALPHANUMERIC_FULL", NULL, offsetof(Classes::fl_system::IMEConversionMode, ALPHANUMERIC_FULL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ALPHANUMERIC_HALF", NULL, offsetof(Classes::fl_system::IMEConversionMode, ALPHANUMERIC_HALF), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"CHINESE", NULL, offsetof(Classes::fl_system::IMEConversionMode, CHINESE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"JAPANESE_HIRAGANA", NULL, offsetof(Classes::fl_system::IMEConversionMode, JAPANESE_HIRAGANA), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"JAPANESE_KATAKANA_FULL", NULL, offsetof(Classes::fl_system::IMEConversionMode, JAPANESE_KATAKANA_FULL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"JAPANESE_KATAKANA_HALF", NULL, offsetof(Classes::fl_system::IMEConversionMode, JAPANESE_KATAKANA_HALF), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"KOREAN", NULL, offsetof(Classes::fl_system::IMEConversionMode, KOREAN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"UNKNOWN", NULL, offsetof(Classes::fl_system::IMEConversionMode, UNKNOWN), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

IMEConversionMode::IMEConversionMode(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> IMEConversionMode::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IMEConversionMode(vm, AS3::fl_system::IMEConversionModeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_system::IMEConversionModeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_system {

const TypeInfo IMEConversionModeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_system::IMEConversionMode::InstanceType),
    0, 8, 0, 0,
    "IMEConversionMode", "flash.system", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo IMEConversionModeCI = {
    &IMEConversionModeTI,
    ClassTraits::fl_system::IMEConversionMode::MakeClassTraits,
    NULL,
    ClassTraits::fl_system::IMEConversionMode::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_system {

LoaderContext::LoaderContext(InstanceTraits::Traits &t) :
    Object(t), allowLoadBytesCodeExecution(false), checkPolicyFile(false) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_system {

const MemberInfo LoaderContext::mi[4] = {
    {"allowLoadBytesCodeExecution", NULL, offsetof(Instances::fl_system::LoaderContext, allowLoadBytesCodeExecution), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"applicationDomain", NULL, offsetof(Instances::fl_system::LoaderContext, applicationDomain), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 0},
    {"checkPolicyFile", NULL, offsetof(Instances::fl_system::LoaderContext, checkPolicyFile), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"securityDomain", NULL, offsetof(Instances::fl_system::LoaderContext, securityDomain), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 0},
};

LoaderContext::LoaderContext(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void LoaderContext::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<LoaderContext &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

LoaderContext::LoaderContext(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> LoaderContext::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) LoaderContext(vm, AS3::fl_system::LoaderContextCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_system::LoaderContextCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_system {

const TypeInfo LoaderContextTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_system::LoaderContext::InstanceType),
    0, 0, 0, 4,
    "LoaderContext", "flash.system", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo LoaderContextCI = {
    &LoaderContextTI,
    ClassTraits::fl_system::LoaderContext::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    InstanceTraits::fl_system::LoaderContext::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

Security::Security(ClassTraits::Traits &t) :
    Class(t), APPLICATION("application"), LOCAL_TRUSTED("localTrusted"), LOCAL_WITH_FILE("localWithFile"),
    LOCAL_WITH_NETWORK("localWithNetwork"), REMOTE("remote") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

const TypeInfo *Security::tit[6] = {
    NULL,
    NULL,
    NULL, &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
};

const Abc::ConstValue Security::dva[1] = {
    {Abc::CONSTANT_Utf8, 11},
};

const ThunkInfo Security::ti[4] = {
    {&ThunkInfo::EmptyFunc, &Security::tit[0], "allowDomain", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Security::tit[1], "allowInsecureDomain", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Security::tit[2], "loadPolicyFile", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Security::tit[4], "showSettings", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 1, &Security::dva[0]},
};

const MemberInfo Security::mi[5] = {
    {"APPLICATION", NULL, offsetof(Classes::fl_system::Security, APPLICATION), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LOCAL_TRUSTED", NULL, offsetof(Classes::fl_system::Security, LOCAL_TRUSTED), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LOCAL_WITH_FILE", NULL, offsetof(Classes::fl_system::Security, LOCAL_WITH_FILE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LOCAL_WITH_NETWORK", NULL, offsetof(Classes::fl_system::Security, LOCAL_WITH_NETWORK), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"REMOTE", NULL, offsetof(Classes::fl_system::Security, REMOTE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

Security::Security(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Security::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Security(vm, AS3::fl_system::SecurityCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_system::SecurityCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_system {

const TypeInfo *Security_tit[2] = {
    NULL, &AS3::fl::BooleanTI,
};

const ThunkInfo Security_ti[1] = {
    {&ThunkInfo::EmptyFunc, &Security_tit[0], "exactSettings", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_system {

const TypeInfo SecurityTI = {
    TypeInfo::CompileTime | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_system::Security::InstanceType),
    4, 5, 1, 0,
    "Security", "flash.system", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo SecurityCI = {
    &SecurityTI,
    ClassTraits::fl_system::Security::MakeClassTraits,
    ClassTraits::fl_system::Security::ti,
    ClassTraits::fl_system::Security::mi,
    InstanceTraits::fl_system::Security_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_system {

SecurityDomain::SecurityDomain(InstanceTraits::Traits &t) : Object(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_system {

SecurityDomain::SecurityDomain(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void SecurityDomain::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<SecurityDomain &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

SecurityDomain::SecurityDomain(ClassTraits::Traits &t) : Class(t) {}

void SecurityDomain::currentDomainGet(SPtr<Instances::fl_system::SecurityDomain> &) {
    WARN_NOT_IMPLEMENTED("class_::SecurityDomain::currentDomainGet");
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Classes::fl_system::SecurityDomain, Classes::fl_system::SecurityDomain::mid_currentDomainGet,
                    SPtr<Instances::fl_system::SecurityDomain>> TFunc_Classes_SecurityDomain_currentDomainGet;

template <> const TFunc_Classes_SecurityDomain_currentDomainGet::TMethod TFunc_Classes_SecurityDomain_currentDomainGet::Method
    = &Classes::fl_system::SecurityDomain::currentDomainGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

const TypeInfo *SecurityDomain::tit[1] = {
    &AS3::fl_system::SecurityDomainTI,
};

const ThunkInfo SecurityDomain::ti[1] = {
    {TFunc_Classes_SecurityDomain_currentDomainGet::Func, &SecurityDomain::tit[0], "currentDomain", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
};

SecurityDomain::SecurityDomain(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> SecurityDomain::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SecurityDomain(vm, AS3::fl_system::SecurityDomainCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_system::SecurityDomainCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_system {

const TypeInfo SecurityDomainTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_system::SecurityDomain::InstanceType),
    1, 0, 0, 0,
    "SecurityDomain", "flash.system", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo SecurityDomainCI = {
    &SecurityDomainTI,
    ClassTraits::fl_system::SecurityDomain::MakeClassTraits,
    ClassTraits::fl_system::SecurityDomain::ti,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

SecurityPanel::SecurityPanel(ClassTraits::Traits &t) :
    Class(t), CAMERA("camera"), DEFAULT("default"), DISPLAY("display"), LOCAL_STORAGE("localStorage"), MICROPHONE("microphone"),
    PRIVACY("privacy"), SETTINGS_MANAGER("settingsManager") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

const MemberInfo SecurityPanel::mi[7] = {
    {"CAMERA", NULL, offsetof(Classes::fl_system::SecurityPanel, CAMERA), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"DEFAULT", NULL, offsetof(Classes::fl_system::SecurityPanel, DEFAULT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"DISPLAY", NULL, offsetof(Classes::fl_system::SecurityPanel, DISPLAY), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LOCAL_STORAGE", NULL, offsetof(Classes::fl_system::SecurityPanel, LOCAL_STORAGE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"MICROPHONE", NULL, offsetof(Classes::fl_system::SecurityPanel, MICROPHONE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"PRIVACY", NULL, offsetof(Classes::fl_system::SecurityPanel, PRIVACY), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SETTINGS_MANAGER", NULL, offsetof(Classes::fl_system::SecurityPanel, SETTINGS_MANAGER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

SecurityPanel::SecurityPanel(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> SecurityPanel::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SecurityPanel(vm, AS3::fl_system::SecurityPanelCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_system::SecurityPanelCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_system {

const TypeInfo SecurityPanelTI = {
    TypeInfo::CompileTime | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_system::SecurityPanel::InstanceType),
    0, 7, 0, 0,
    "SecurityPanel", "flash.system", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo SecurityPanelCI = {
    &SecurityPanelTI,
    ClassTraits::fl_system::SecurityPanel::MakeClassTraits,
    NULL,
    ClassTraits::fl_system::SecurityPanel::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system {

System::System(ClassTraits::Traits &arTraits) : Class(arTraits), useCodePage(false) {}

void System::imeGet(Value &) {
    WARN_NOT_IMPLEMENTED("class_::System::imeGet");
}

void System::totalMemoryGet(unsigned long &result) {
    result = Memory::pGlobalHeap->GetTotalFootprint();
}

void System::pause(const Value &) {
    WARN_NOT_IMPLEMENTED("class_::System::pause");
}

void System::resume(const Value &) {
    WARN_NOT_IMPLEMENTED("class_::System::resume");
}

void System::setClipboard(const Value &, const ASString &) {
    WARN_NOT_IMPLEMENTED("class_::System::setClipboard");
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_system

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Classes::fl_system::System, Classes::fl_system::System::mid_imeGet, Value> TFunc_Classes_System_imeGet;
typedef ThunkFunc0<Classes::fl_system::System, Classes::fl_system::System::mid_totalMemoryGet, unsigned long>
    TFunc_Classes_System_totalMemoryGet;
typedef ThunkFunc1<Classes::fl_system::System, Classes::fl_system::System::mid_exit, const Value, unsigned long> TFunc_Classes_System_exit;
typedef ThunkFunc0<Classes::fl_system::System, Classes::fl_system::System::mid_gc, const Value> TFunc_Classes_System_gc;
typedef ThunkFunc0<Classes::fl_system::System, Classes::fl_system::System::mid_pause, const Value> TFunc_Classes_System_pause;
typedef ThunkFunc0<Classes::fl_system::System, Classes::fl_system::System::mid_resume, const Value> TFunc_Classes_System_resume;
typedef ThunkFunc1<Classes::fl_system::System, Classes::fl_system::System::mid_setClipboard, const Value, const ASString &>
    TFunc_Classes_System_setClipboard;

template <> const TFunc_Classes_System_imeGet::TMethod TFunc_Classes_System_imeGet::Method = &Classes::fl_system::System::imeGet;
template <> const TFunc_Classes_System_totalMemoryGet::TMethod TFunc_Classes_System_totalMemoryGet::Method
    = &Classes::fl_system::System::totalMemoryGet;
template <> const TFunc_Classes_System_exit::TMethod TFunc_Classes_System_exit::Method = &Classes::fl_system::System::exit;
template <> const TFunc_Classes_System_gc::TMethod TFunc_Classes_System_gc::Method = &Classes::fl_system::System::gc;
template <> const TFunc_Classes_System_pause::TMethod TFunc_Classes_System_pause::Method = &Classes::fl_system::System::pause;
template <> const TFunc_Classes_System_resume::TMethod TFunc_Classes_System_resume::Method = &Classes::fl_system::System::resume;
template <> const TFunc_Classes_System_setClipboard::TMethod TFunc_Classes_System_setClipboard::Method
    = &Classes::fl_system::System::setClipboard;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system {

const TypeInfo *System::tit[9] = {
    NULL,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    NULL,
    NULL,
    NULL,
    NULL, &AS3::fl::StringTI,
};

const ThunkInfo System::ti[7] = {
    {TFunc_Classes_System_imeGet::Func, &System::tit[0], "ime", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_System_totalMemoryGet::Func, &System::tit[1], "totalMemory", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_System_exit::Func, &System::tit[2], "exit", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_System_gc::Func, &System::tit[4], "gc", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Classes_System_pause::Func, &System::tit[5], "pause", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Classes_System_resume::Func, &System::tit[6], "resume", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Classes_System_setClipboard::Func, &System::tit[7], "setClipboard", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

const MemberInfo System::mi[1] = {
    {"useCodePage", NULL, offsetof(Classes::fl_system::System, useCodePage), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
};

System::System(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> System::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) System(vm, AS3::fl_system::SystemCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_system::SystemCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_system

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_system {

const TypeInfo SystemTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_system::System::InstanceType),
    7, 1, 0, 0,
    "System", "flash.system", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo SystemCI = {
    &SystemTI,
    ClassTraits::fl_system::System::MakeClassTraits,
    ClassTraits::fl_system::System::ti,
    ClassTraits::fl_system::System::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_system
