#include <stddef.h>
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_function.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.h"
#include "scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_external {

ExternalInterface::ExternalInterface(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_external

void Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::addCallback(const Scaleform::GFx::AS3::Value &apArg2,
    const Scaleform::GFx::ASString &apArg3, const Scaleform::GFx::AS3::Value &apArg4) {
    static_cast<ASVM *>(&GetTraits().GetVM())->GetMovieRoot()->AddInvokeAlias(apArg3, apArg4);
}

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Classes::fl_external::ExternalInterface, Classes::fl_external::ExternalInterface::mid_availableGet, bool>
    TFunc_Classes_ExternalInterface_availableGet;
typedef ThunkFunc0<Classes::fl_external::ExternalInterface, Classes::fl_external::ExternalInterface::mid_marshallExceptionsGet, bool>
    TFunc_Classes_ExternalInterface_marshallExceptionsGet;
typedef ThunkFunc1<Classes::fl_external::ExternalInterface, Classes::fl_external::ExternalInterface::mid_marshallExceptionsSet,
                    const Value, bool> TFunc_Classes_ExternalInterface_marshallExceptionsSet;
typedef ThunkFunc0<Classes::fl_external::ExternalInterface, Classes::fl_external::ExternalInterface::mid_objectIDGet, ASString>
    TFunc_Classes_ExternalInterface_objectIDGet;
typedef ThunkFunc2<Classes::fl_external::ExternalInterface, Classes::fl_external::ExternalInterface::mid_addCallback, const Value,
                    const ASString &, const Value &> TFunc_Classes_ExternalInterface_addCallback;
typedef ThunkFunc2<Classes::fl_external::ExternalInterface, Classes::fl_external::ExternalInterface::mid_call, Value, unsigned int,
                    const Value *> TFunc_Classes_ExternalInterface_call;

template <> const TFunc_Classes_ExternalInterface_availableGet::TMethod TFunc_Classes_ExternalInterface_availableGet::Method
    = &Classes::fl_external::ExternalInterface::availableGet;
template <> const TFunc_Classes_ExternalInterface_marshallExceptionsGet::TMethod TFunc_Classes_ExternalInterface_marshallExceptionsGet::Method
    = &Classes::fl_external::ExternalInterface::marshallExceptionsGet;
template <> const TFunc_Classes_ExternalInterface_marshallExceptionsSet::TMethod TFunc_Classes_ExternalInterface_marshallExceptionsSet::Method
    = &Classes::fl_external::ExternalInterface::marshallExceptionsSet;
template <> const TFunc_Classes_ExternalInterface_objectIDGet::TMethod TFunc_Classes_ExternalInterface_objectIDGet::Method
    = &Classes::fl_external::ExternalInterface::objectIDGet;
template <> const TFunc_Classes_ExternalInterface_addCallback::TMethod TFunc_Classes_ExternalInterface_addCallback::Method
    = &Classes::fl_external::ExternalInterface::addCallback;
template <> const TFunc_Classes_ExternalInterface_call::TMethod TFunc_Classes_ExternalInterface_call::Method
    = &Classes::fl_external::ExternalInterface::call;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_external {

const TypeInfo *ExternalInterface::tit[10] = {
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI, &AS3::fl::FunctionTI,
    NULL, &AS3::fl::StringTI,
};

const ThunkInfo ExternalInterface::ti[6] = {
    {TFunc_Classes_ExternalInterface_availableGet::Func, &ExternalInterface::tit[0], "available", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Classes_ExternalInterface_marshallExceptionsGet::Func, &ExternalInterface::tit[1], "marshallExceptions", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Classes_ExternalInterface_marshallExceptionsSet::Func, &ExternalInterface::tit[2], "marshallExceptions", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Classes_ExternalInterface_objectIDGet::Func, &ExternalInterface::tit[4], "objectID", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Classes_ExternalInterface_addCallback::Func, &ExternalInterface::tit[5], "addCallback", NULL, Abc::NS_Public, CT_Method, 2, 2,
     0, 0, NULL},
    {TFunc_Classes_ExternalInterface_call::Func, &ExternalInterface::tit[8], "call", NULL, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
};

ExternalInterface::ExternalInterface(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> ExternalInterface::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ExternalInterface(vm, AS3::fl_external::ExternalInterfaceCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_external::ExternalInterfaceCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_external

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_external {

const TypeInfo ExternalInterfaceTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_external::ExternalInterface::InstanceType),
    6, 0, 0, 0,
    "ExternalInterface", "flash.external", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ExternalInterfaceCI = {
    &ExternalInterfaceTI,
    ClassTraits::fl_external::ExternalInterface::MakeClassTraits,
    ClassTraits::fl_external::ExternalInterface::ti,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_external

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_external::ExtensionContext, Instances::fl_external::ExtensionContext::mid_actionScriptDataGet,
                    SPtr<Instances::fl::Object>> TFunc_Instances_ExtensionContext_actionScriptDataGet;
typedef ThunkFunc1<Instances::fl_external::ExtensionContext, Instances::fl_external::ExtensionContext::mid_actionScriptDataSet,
                    const Value, const Value &> TFunc_Instances_ExtensionContext_actionScriptDataSet;
typedef ThunkFunc2<Instances::fl_external::ExtensionContext, Instances::fl_external::ExtensionContext::mid_call, Value, unsigned int,
                    const Value *> TFunc_Instances_ExtensionContext_call;
typedef ThunkFunc0<Instances::fl_external::ExtensionContext, Instances::fl_external::ExtensionContext::mid_dispose, const Value>
    TFunc_Instances_ExtensionContext_dispose;

template <> const TFunc_Instances_ExtensionContext_actionScriptDataGet::TMethod TFunc_Instances_ExtensionContext_actionScriptDataGet::Method
    = &Instances::fl_external::ExtensionContext::actionScriptDataGet;
template <> const TFunc_Instances_ExtensionContext_actionScriptDataSet::TMethod TFunc_Instances_ExtensionContext_actionScriptDataSet::Method
    = &Instances::fl_external::ExtensionContext::actionScriptDataSet;
template <> const TFunc_Instances_ExtensionContext_call::TMethod TFunc_Instances_ExtensionContext_call::Method
    = &Instances::fl_external::ExtensionContext::call;
template <> const TFunc_Instances_ExtensionContext_dispose::TMethod TFunc_Instances_ExtensionContext_dispose::Method
    = &Instances::fl_external::ExtensionContext::dispose;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_external {

ExtensionContext::ExtensionContext(InstanceTraits::Traits &t) :
    EventDispatcher(t), ExtensionID(GetVM().GetStringManager().GetBuiltin(AS3Builtin_empty_)),
    ContextID(GetVM().GetStringManager().GetBuiltin(AS3Builtin_empty_)) {
}

void ExtensionContext::actionScriptDataGet(SPtr<fl::Object> &result) {}

void ExtensionContext::actionScriptDataSet(const Value &result, const Value &value) {}

void ExtensionContext::call(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {}

void ExtensionContext::dispose(const Value &result) {}

ExtensionContext::~ExtensionContext() {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_external

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_external {

const TypeInfo *ExtensionContext::tit[6] = {
    &AS3::fl::ObjectTI,
    NULL, &AS3::fl::ObjectTI,
    &AS3::fl::ObjectTI, &AS3::fl::StringTI,
    NULL,
};

const ThunkInfo ExtensionContext::ti[4] = {
    {TFunc_Instances_ExtensionContext_actionScriptDataGet::Func, &ExtensionContext::tit[0], "actionScriptData", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ExtensionContext_actionScriptDataSet::Func, &ExtensionContext::tit[1], "actionScriptData", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ExtensionContext_call::Func, &ExtensionContext::tit[3], "call", NULL, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_ExtensionContext_dispose::Func, &ExtensionContext::tit[5], "dispose", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
};

ExtensionContext::ExtensionContext(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

void ExtensionContext::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<ExtensionContext &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_external

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_external {

ExtensionContext::ExtensionContext(ClassTraits::Traits &t) : Class(t) {}

void ExtensionContext::createExtensionContext(SPtr<Instances::fl_external::ExtensionContext> &arSPtr, const ASString &arASString,
                                              const ASString &arASString2) {}

void ExtensionContext::getExtensionDirectory(ASString &arASString, const ASString &arASString2) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_external

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc2<Classes::fl_external::ExtensionContext, Classes::fl_external::ExtensionContext::mid_createExtensionContext,
                    SPtr<Instances::fl_external::ExtensionContext>, const ASString &, const ASString &>
    TFunc_Classes_ExtensionContext_createExtensionContext;
typedef ThunkFunc1<Classes::fl_external::ExtensionContext, Classes::fl_external::ExtensionContext::mid_getExtensionDirectory, ASString,
                    const ASString &> TFunc_Classes_ExtensionContext_getExtensionDirectory;

template <> const TFunc_Classes_ExtensionContext_createExtensionContext::TMethod TFunc_Classes_ExtensionContext_createExtensionContext::Method
    = &Classes::fl_external::ExtensionContext::createExtensionContext;
template <> const TFunc_Classes_ExtensionContext_getExtensionDirectory::TMethod TFunc_Classes_ExtensionContext_getExtensionDirectory::Method
    = &Classes::fl_external::ExtensionContext::getExtensionDirectory;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_external {

const TypeInfo *ExtensionContext::tit[5] = {
    &AS3::fl_external::ExtensionContextTI, &AS3::fl::StringTI, &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl::StringTI,
};

const ThunkInfo ExtensionContext::ti[2] = {
    {TFunc_Classes_ExtensionContext_createExtensionContext::Func, &ExtensionContext::tit[0], "createExtensionContext", NULL,
     Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_ExtensionContext_getExtensionDirectory::Func, &ExtensionContext::tit[3], "getExtensionDirectory", NULL,
     Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

ExtensionContext::ExtensionContext(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> ExtensionContext::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ExtensionContext(vm, AS3::fl_external::ExtensionContextCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_external::ExtensionContextCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_external

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_external {

const TypeInfo ExtensionContextTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_external::ExtensionContext::InstanceType),
    2, 0, 4, 0,
    "ExtensionContext", "flash.external", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo ExtensionContextCI = {
    &ExtensionContextTI,
    ClassTraits::fl_external::ExtensionContext::MakeClassTraits,
    ClassTraits::fl_external::ExtensionContext::ti,
    NULL,
    InstanceTraits::fl_external::ExtensionContext::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_external
