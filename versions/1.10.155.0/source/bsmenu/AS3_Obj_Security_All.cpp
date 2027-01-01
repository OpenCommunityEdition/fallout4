#include <stddef.h>
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_xml.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/security/as3_obj_security_iuridereferencer.h"
#include "scaleform/gfx/as3/obj/security/as3_obj_security_xmlsignaturevalidator.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_idatainput.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_security {

IURIDereferencer::IURIDereferencer(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> IURIDereferencer::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IURIDereferencer(vm, AS3::fl_security::IURIDereferencerCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_security::IURIDereferencerCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_security

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_security {

const TypeInfo *IURIDereferencer_tit[2] = {
    &AS3::fl_utils::IDataInputTI, &AS3::fl::StringTI,
};

const ThunkInfo IURIDereferencer_ti[1] = {
    {&ThunkInfo::EmptyFunc, &IURIDereferencer_tit[0], "dereference", "flash.security:IURIDereferencer", Abc::NS_Public, CT_Method, 1, 1,
     0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_security

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_security {

const TypeInfo IURIDereferencerTI = {
    TypeInfo::CompileTime | TypeInfo::TypeInterface | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_security::IURIDereferencer::InstanceType),
    0, 0, 1, 0,
    "IURIDereferencer", "flash.security", NULL,
    TypeInfo::None
};

const ClassInfo IURIDereferencerCI = {
    &IURIDereferencerTI,
    ClassTraits::fl_security::IURIDereferencer::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_security::IURIDereferencer_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_security

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_security {

XMLSignatureValidator::XMLSignatureValidator(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> XMLSignatureValidator::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) XMLSignatureValidator(vm, AS3::fl_security::XMLSignatureValidatorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_security::XMLSignatureValidatorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_security

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_security {

const TypeInfo *XMLSignatureValidator_tit[21] = {
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::ArrayTI,
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl_security::IURIDereferencerTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl_utils::ByteArrayTI, &AS3::fl::BooleanTI,
    NULL, &AS3::fl::XMLTI,
};

const ThunkInfo XMLSignatureValidator_ti[15] = {
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[0], "digestStatus", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[1], "identityStatus", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[2], "referencesStatus", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[3], "revocationCheckSetting", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[4], "revocationCheckSetting", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[6], "signerCN", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[7], "signerDN", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[8], "signerExtendedKeyUsages", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[9], "signerTrustSettings", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[10], "uriDereferencer", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[12], "useSystemTrustStore", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[13], "useSystemTrustStore", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[15], "validityStatus", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[16], "addCertificate", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &XMLSignatureValidator_tit[19], "verify", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_security

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_security {

const TypeInfo XMLSignatureValidatorTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_security::XMLSignatureValidator::InstanceType),
    0, 0, 15, 0,
    "XMLSignatureValidator", "flash.security", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo XMLSignatureValidatorCI = {
    &XMLSignatureValidatorTI,
    ClassTraits::fl_security::XMLSignatureValidator::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_security::XMLSignatureValidator_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_security
