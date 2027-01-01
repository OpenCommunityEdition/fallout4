#include <float.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/timeb.h>
#include <time.h>
#include <windows.h>
#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_flashui.h"
#include "scaleform/gfx/as3/as3_gc.h"
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_activation.h"
#include "scaleform/gfx/as3/obj/as3_obj_argumenterror.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_catch.h"
#include "scaleform/gfx/as3/obj/as3_obj_classclass.h"
#include "scaleform/gfx/as3/obj/as3_obj_date.h"
#include "scaleform/gfx/as3/obj/as3_obj_definitionerror.h"
#include "scaleform/gfx/as3/obj/as3_obj_domain.h"
#include "scaleform/gfx/as3/obj/as3_obj_error.h"
#include "scaleform/gfx/as3/obj/as3_obj_evalerror.h"
#include "scaleform/gfx/as3/obj/as3_obj_function.h"
#include "scaleform/gfx/as3/obj/as3_obj_global.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_math.h"
#include "scaleform/gfx/as3/obj/as3_obj_namespace.h"
#include "scaleform/gfx/as3/obj/as3_obj_namespace.local.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_qname.h"
#include "scaleform/gfx/as3/obj/as3_obj_rangeerror.h"
#include "scaleform/gfx/as3/obj/as3_obj_referenceerror.h"
#include "scaleform/gfx/as3/obj/as3_obj_regexp.h"
#include "scaleform/gfx/as3/obj/as3_obj_securityerror.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_syntaxerror.h"
#include "scaleform/gfx/as3/obj/as3_obj_typeerror.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/as3_obj_uninitializederror.h"
#include "scaleform/gfx/as3/obj/as3_obj_urierror.h"
#include "scaleform/gfx/as3/obj/as3_obj_userdefined.h"
#include "scaleform/gfx/as3/obj/as3_obj_verifyerror.h"
#include "scaleform/gfx/as3/obj/as3_obj_xml.h"
#include "scaleform/gfx/as3/obj/as3_obj_xml.local.h"
#include "scaleform/gfx/as3/obj/as3_obj_xmllist.h"
#include "scaleform/gfx/as3/obj/as3_obj_xmllist.local.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_asutils.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_msgformat.h"
#include "scaleform/kernel/sf_random.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "shared/misc/date.h"
#include "shared/tesforms/gameplay/tesscript.h"

static const char *offsets[11];
namespace Scaleform { namespace GFx { namespace AS3 { CheckResult GetArrayInd(const Multiname &, unsigned long &); } } }
namespace Scaleform { namespace GFx { namespace AS3 { bool StrictEqual(const Value &, const Value &); } } }
namespace Scaleform { namespace GFx { namespace AS3 { void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)); } } }
namespace Scaleform { namespace GFx { namespace AS3 { Scaleform::GFx::AS3::CheckResult GetArrayInd(Scaleform::GFx::ASStringNode *, unsigned long &); } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace fl { extern const ClassInfo ClassCI; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { void escapeMultiByteInternal(Scaleform::GFx::AS3::VM &, Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &); } } }
namespace Scaleform { namespace GFx { namespace AS3 { void unescapeMultiByteInternal(Scaleform::GFx::AS3::VM &, Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &); } } }

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

Activation::Activation(VMAbcFile &file, VM &vm, const Abc::MethodBodyInfo &mbi) :
    RTraits(vm, vm.GetStringManager().CreateConstString("activation@"), vm.MakePublicNamespace(), NULL, true, true) {
    SetTraitsType(Traits_Activation);
    AddSlots(mbi, file, sizeof(Instances::fl::Object)).DoNotCheck();
}

Activation::Activation(VM &vm) :
    RTraits(vm, vm.GetStringManager().CreateEmptyString(), vm.MakePublicNamespace(), NULL, true, true) {
    SetTraitsType(Traits_Activation);
    SetMemSize(sizeof(Instances::fl::Object));
}

void Activation::MakeObject(Value &arValue, Traits &arTraits) {}

unsigned int Activation::GetFixedMemSize() const {
    return 64;
}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

ArgumentError::ArgumentError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> ArgumentError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ArgumentError(vm, AS3::fl::ArgumentErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::ArgumentErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo ArgumentErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::ArgumentError::InstanceType),
    0, 0, 0, 0,
    "ArgumentError", "", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo ArgumentErrorCI = {
    &ArgumentErrorTI,
    ClassTraits::fl::ArgumentError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

Catch::Catch(InstanceTraits::Traits &t) : Object(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

Catch::Catch(VMAbcFile &file, VM &vm, const Abc::MethodBodyInfo::ExceptionInfo &info) : CTraits(vm, AS3::fl::CatchCI) {
    SetTraitsType(Traits_Catch);

    StringManager &sm = vm.GetStringManager();
    ASString name = sm.CreateEmptyString();
    const UInt32 name_ind = info.GetVariableNameInd();

    if (name_ind != 0) {
        const Abc::Multiname &mn = file.GetConstPool().GetMultiname(name_ind);
        const StringDataPtr str = file.GetConstPool().GetString(AbsoluteIndex(static_cast<UInt32>(mn.GetNameInd())));
        name = sm.CreateString(str.ToCStr(), str.GetSize());
    }

    const SInt32 type_ind = info.GetExceptionTypeInd();
    SlotInfo::BindingType bt = SlotInfo::BT_Value;

    if (type_ind != 0) {
        const Abc::Multiname &mn = file.GetConstPool().GetMultiname(type_ind);
        bt = GetBindingType(file, mn);
    }

    AddSlot(name, GetVM().MakePublicNamespace(), bt, AbsoluteIndex(0), false);
    CalculateMemSize(sizeof(Instances::fl::Catch));
}

void Catch::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Catch &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Catch::Catch(ClassTraits::Traits &t) : Class(t) {}

SPtr<InstanceTraits::fl::Catch> Catch::MakeInstanceTraits(VMAbcFile &file, const Abc::MethodBodyInfo::ExceptionInfo &info) {
    return Pickable<InstanceTraits::fl::Catch>(SF_HEAP_AUTO_NEW(this) InstanceTraits::fl::Catch(file, GetVM(), info));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

Catch::Catch(VM &vm, const ClassInfo &ci) : Traits(vm, ci) {
    SetTraitsType(Traits_Catch);
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo CatchTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl::Catch::InstanceType),
    0, 0, 0, 0,
    "Catch", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo CatchCI = {
    &CatchTI,
    ClassTraits::fl::Catch::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes {

ClassClass::ClassClass(ClassTraits::Traits &t) : Class(t) {}

ClassClass::~ClassClass() {}

void ClassClass::SetupPrototype() {
    SetPrototype(GetVM().MakeObject());
    InitPrototype(GetPrototype());
}

}}}}  // namespace Scaleform::GFx::AS3::Classes

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {

ClassClass::ClassClass(VM &vm) : Traits(vm, AS3::fl::ClassCI) {
    MemoryHeap *mh = vm.GetMemoryHeap();

    Pickable<InstanceTraits::Traits> it(SF_HEAP_NEW(mh) InstanceTraits::ClassClass(vm, AS3::fl::ClassCI));
    SetInstanceTraits(it);

    Pickable<Class> cl(SF_HEAP_NEW(mh) Classes::ClassClass(*this));
    SetConstructor(*cl);
}

bool ClassClass::Coerce(const Value &result, Value &arValue2) const {
    arValue2.Assign(result);
    return true;
}

}}}}  // namespace Scaleform::GFx::AS3::ClassTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

void ClassClass::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

DefinitionError::DefinitionError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> DefinitionError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) DefinitionError(vm, AS3::fl::DefinitionErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::DefinitionErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo DefinitionErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::DefinitionError::InstanceType),
    0, 0, 0, 0,
    "DefinitionError", "", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo DefinitionErrorCI = {
    &DefinitionErrorTI,
    ClassTraits::fl::DefinitionError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

EvalError::EvalError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> EvalError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) EvalError(vm, AS3::fl::EvalErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::EvalErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo EvalErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::EvalError::InstanceType),
    0, 0, 0, 0,
    "EvalError", "", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo EvalErrorCI = {
    &EvalErrorTI,
    ClassTraits::fl::EvalError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

Interface::Interface(VM &vm, const ClassInfo &ci) : CTraits(vm, ci) {
    SetMemSize(sizeof(Instances::fl::Object));
    SetIsInterface(true);
}

Pickable<Instances::fl::Object> Interface::MakeInstance(InstanceTraits::Traits &t) {
    return InstanceTraits::fl::Object::MakeInstance(static_cast<InstanceTraits::fl::Object &>(t));
}

void Interface::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(t);
}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

Object::Object(InstanceTraits::Traits &t) : Instance(t) {}

void Object::AS3isPrototypeOf(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (_this.IsNullOrUndefined())
        vm.ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, vm));
    else if (argc < 1)
        vm.ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, vm));
    else {
        if (argv[0].IsNullOrUndefined())
            result.SetBool(false);
        else {
            const AS3::Object *obj = _this.GetObject();
            const Traits *tr = &vm.GetValueTraits(argv[0]);

            while (tr) {
                if (&const_cast<Class &>(tr->GetConstructor()).GetPrototype() == obj) {
                    result.SetBool(true);
                    return;
                }

                tr = tr->GetParent();
            }

            result.SetBool(false);
        }
    }
}

void Object::AS3hasOwnProperty(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (_this.IsNullOrUndefined()) {
        vm.ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, vm));
        return;
    }

    if (argc < 1)
        vm.ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, vm));
    else if (_this.IsObject()) {
        const Multiname prop_name(vm.GetPublicNamespace(), argv[0]);

        result.SetBool(_this.GetObject()->HasProperty(prop_name, false));
    } else {
        ASString name = vm.GetStringManager().CreateEmptyString();
        if (!argv[0].Convert2String(name))
            return;

        UPInt index = 0;
        const SlotInfo *si = AS3::FindFixedSlot(vm.GetValueTraits(_this), name, vm.GetPublicNamespace(), index, NULL);
        result.SetBool(si != NULL);
    }
}

void Object::AS3propertyIsEnumerable(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (argc < 1) {
        vm.ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, vm));
        return;
    }

    if (_this.IsObject() && !_this.IsNull()) {
        UInt32 ind = 0;
        const Traits &tr = vm.GetValueTraits(_this);
        if (tr.GetTraitsType() == Traits_Array && tr.IsInstanceTraits() &&
            (argv[0].IsNumeric() || (argv[0].IsString() && GetArrayInd(argv[0].AsStringNode(), ind)))) {
            result.SetBool(true);
            return;
        }

        ASString name = vm.GetStringManager().CreateEmptyString();
        if (!argv[0].Convert2String(name))
            return;

        UPInt index;
        AS3::Object *obj = _this.GetObject();
        const SlotInfo *si = AS3::FindFixedSlot(obj->GetTraits(), name, vm.GetPublicNamespace(), index, obj);
        if (si) {
            result.SetBool(!si->IsDontEnum());
            return;
        }

        const DynAttrsType *attrs = _this.GetObject()->GetDynamicAttrs();
        if (attrs) {
            DynAttrsType::ConstIterator it = attrs->Find(DynAttrsKey(name, 0));
            if (!it.IsEnd()) {
                result.SetBool(!it->First.IsDoNotEnum());
                return;
            }
        }
    } else if (_this.IsNamespace() && argv[0].IsString()) {
        ASString name = argv[0].AsString();
        if (name == "prefix" || name == "uri") {
            result.SetBool(true);
            return;
        }
    }

    result.SetBool(false);
}

void Object::hasOwnPropertyProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                                 const Value *apValue) {
    AS3hasOwnProperty(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

void Object::propertyIsEnumerableProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2,
                                       unsigned int auiValue, const Value *apValue) {
    AS3propertyIsEnumerable(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

void Object::setPropertyIsEnumerableProto(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (argc < 1)
        vm.ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, vm));
    else if (_this.IsObject() && !_this.IsNull()) {
        bool isEnum = true;
        ASString name = vm.GetStringManager().CreateEmptyString();

        if (argv[0].Convert2String(name)) {
            if (argc > 1)
                isEnum = argv[1].Convert2Boolean();

            const DynAttrsType *attrs = _this.GetObject()->GetDynamicAttrs();
            if (attrs) {
                DynAttrsType::ConstIterator it = attrs->Find(DynAttrsKey(name, 0));
                if (it.IsEnd())
                    vm.ThrowReferenceError(VM::Error(VM::eWriteSealedError, vm));
                else
                    it->First.SetDoNotEnum(!isEnum);
            }
        }
    } else
        vm.ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, vm));
}

void Object::isPrototypeOfProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                                const Value *apValue) {
    AS3isPrototypeOf(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

void Object::toStringProto(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    const Traits &tr = vm.GetValueTraits(_this);
    const ClassTraits::Function &ctf = vm.GetClassTraitsFunction();
    ASString str = vm.GetStringManager().GetBuiltin(AS3Builtin_objPrefix);

    if (tr.GetTraitsType() == Traits_Function && tr.IsInstanceTraits()) {
        if (&tr == &ctf.GetThunkTraits())
            str += static_cast<const InstanceTraits::Thunk &>(tr).GetThunkName(_this);
        else if (&tr == &ctf.GetThunkFunctionTraits())
            str += static_cast<const InstanceTraits::ThunkFunction &>(tr).GetThunkName(_this);
        else if (&tr == &ctf.GetMethodIndTraits())
            str += static_cast<const InstanceTraits::MethodInd &>(tr).GetMethodIndName(_this);
        else
            str += static_cast<const InstanceTraits::Function &>(tr).GetFunctionName(_this);
    } else
        str += tr.GetName();

    str += vm.GetStringManager().GetBuiltin(AS3Builtin_squareBracketClose);
    result.Assign(str);
}

void Object::toLocaleStringProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                                 const Value *apValue) {
    toStringProto(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

void Object::valueOfProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                          const Value *apValue) {
    arValue2.Assign(arValue);
}

Object::Object(VM &vm) : Instance(vm) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *Object::tit[5] = {
    &AS3::fl::BooleanTI, &AS3::fl::ObjectTI,
    &AS3::fl::BooleanTI, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
};

const ThunkInfo Object::ti[3] = {
    {&Instances::fl::Object::AS3isPrototypeOf, &Object::tit[0], "isPrototypeOf", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&Instances::fl::Object::AS3hasOwnProperty, &Object::tit[2], "hasOwnProperty", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&Instances::fl::Object::AS3propertyIsEnumerable, &Object::tit[4], "propertyIsEnumerable", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
};

Object::Object(VM &vm, const ClassInfo &ci) : CTraits(vm, ci) {}

void Object::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Object &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Object::Object(ClassTraits::Traits &t) : Class(t) {}

void Object::InitPrototype(AS3::Object &obj) const {
    if (GetParentClass())
        GetParentClass()->InitPrototype(obj);
    for (unsigned i = 0; i < 7; ++i)
        AddDynamicFunc(obj, ti[i]);
    AddConstructor(obj);
}

void Object::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    Construct(result, argc, argv, false);
}

void Object::Construct(Value &result, unsigned argc, const Value *argv, bool extCall) {
    InstanceTraits::Traits &itr = GetClassTraits().GetInstanceTraits();

    if (argc > 0) {
        if (argv[0].IsThunk())
            result = GetVM().GetClassFunction().MakeThunkFunction(argv[0].AsThunk());
        else if (!argv[0].IsNullOrUndefined())
            result.Assign(argv[0]);
        else
            itr.MakeObject(result, itr);
    } else
        itr.MakeObject(result, itr);
}

void Object::SetupSlotValues(Object &arObject) const {}

void Object::toStringProto(ASString &result) {
    const ClassTraits::Traits &tr = GetClassTraits();
    result = GetVM().GetStringManager().CreateConstString("[class ") + tr.GetName() + "]";
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

Object::Object(VM &vm, const ClassInfo &ci) : Traits(vm, ci) {}

Pickable<Traits> Object::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Object(vm, AS3::fl::ObjectCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::ObjectCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo ObjectTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::Object::InstanceType),
    0, 0, 3, 0,
    "Object", "", NULL,
    TypeInfo::None
};

const ClassInfo ObjectCI = {
    &ObjectTI,
    ClassTraits::fl::Object::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl::Object::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 {

Value::Value(Instances::fl::Namespace *v) : Flags(kNamespace), value(v) {
    if (v)
        v->AddRef();
}

void Value::Assign(Instances::fl::Namespace *v) {
    Release();

    SetKind(kNamespace);
    value = v;
    if (v)
        v->AddRef();
}

void Value::AssignUnsafe(Instances::fl::Namespace *v) {
    SetKind(kNamespace);
    value = v;
    if (v)
        v->AddRef();
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Instances::fl::Namespace *v) {
    if (IsRefCounted())
        Release();
    Flags = Flags & 0xFFFFFFE0 | 0xB;
    VU t;
    t.VS._1.VStr = reinterpret_cast<ASStringNode *>(v);
    value = t;
}

void Scaleform::GFx::AS3::Value::PickUnsafe(Scaleform::GFx::AS3::Instances::fl::Namespace *v) {
    SetKind(kNamespace);
    value = VU(v);
}

namespace Scaleform { namespace GFx { namespace AS3 {

NamespaceKey::NamespaceKey(Abc::NamespaceKind kind, const ASString &uri) : Kind(kind), URI(uri) {
}

bool operator==(Instances::fl::Namespace *const &l, const NamespaceKey &r) {
    return l->GetKind() == r.Kind && l->GetUri() == r.URI;
}

NamespaceInstanceFactory::NamespaceInstanceFactory(InstanceTraits::fl::Namespace *apNamespace) : pNamespaceInstanceTraits(apNamespace) {}

NamespaceInstanceFactory::~NamespaceInstanceFactory() {}

Pickable<Instances::fl::Namespace> NamespaceInstanceFactory::MakeNamespace(Abc::NamespaceKind kind, const ASString &uri, const Value &prefix) {
    const NamespaceKey key(kind, uri);

    Instances::fl::Namespace *found;
    if (NamespaceSet.GetAlt(key, &found))
        return Pickable<Instances::fl::Namespace>(found, PickValue);

    Pickable<Instances::fl::Namespace> ns = pNamespaceInstanceTraits->MakeInstance(kind, uri, prefix);
    AddNamespace(*ns);
    return ns;
}

Instances::fl::Namespace &NamespaceInstanceFactory::GetNamespace(Abc::NamespaceKind kind, const ASString &uri, const Value &prefix) {
    const NamespaceKey key(kind, uri);
    Instances::fl::Namespace *ns = NULL;

    if (!NamespaceSet.GetAlt(key, &ns) && pNamespaceInstanceTraits)
        ns = &pNamespaceInstanceTraits->GetVM().GetPublicNamespace();

    return *ns;
}

void NamespaceInstanceFactory::AddNamespace(Instances::fl::Namespace &ns) {
    NamespaceSet.Add(&ns);
}

void NamespaceInstanceFactory::RemoveNamespace(Instances::fl::Namespace &ns) {
    NamespaceSet.Remove(&ns);
}

void NamespaceInstanceFactory::onNamespaceTraitsDestroy() {
    pNamespaceInstanceTraits = 0;
}

UPInt NamespaceInstanceFactory::NamespaceHashFunc::operator()(const Instances::fl::Namespace *const &ns) const {
    return ns->GetHash();
}

unsigned __int64 NamespaceInstanceFactory::NamespaceHashFunc::operator()(const NamespaceKey &arNamespaceKey) const {
    return (arNamespaceKey.URI.GetNode()->HashFlags & 0xFFFFFF) << 2 ^ arNamespaceKey.Kind;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

Namespace::Namespace(VM &vm, Abc::NamespaceKind kind, const char *uri) :
    GASRefCountBase(&vm.GetGC()), Kind(kind), IsInterface(false), VMRef(vm), Uri(vm.GetStringManager().CreateConstString(uri)) {
}

Namespace::Namespace(VM &vm, NamespaceInstanceFactory *factory, Abc::NamespaceKind kind, const ASString &uri, const Value &prefix) :
    GASRefCountBase(&vm.GetGC()), Kind(kind), IsInterface(false), VMRef(vm), Uri(uri), pFactory(factory), Prefix(prefix) {
}

Namespace::~Namespace() {
    if (pFactory)
        pFactory->RemoveNamespace(*this);
}

void Namespace::SetUri(const Value &value) {
    VM &vm = GetVM();

    const Traits &tr = vm.GetValueTraits(value);
    if (tr.GetTraitsType() == Traits_QName && tr.IsInstanceTraits()) {
        const QName *qn = static_cast<const QName *>(value.GetObject());
        if (qn) {
            const Namespace *ns = qn->GetNamespace();
            if (ns == NULL)
                Uri = vm.GetStringManager().CreateConstString("*");
            else
                Uri = ns->GetUri();
        }
    } else
        value.Convert2String(Uri).DoNotCheck();
}

void Namespace::AS3Constructor(unsigned argc, const Value *argv) {
    VM &vm = GetVM();
    StringManager &sm = vm.GetStringManager();

    switch (argc) {
    case 0:
        SetPrefix(Value(sm.CreateEmptyString()));
        break;
    case 1:
        if (argv[0].IsNamespace())
            *this = argv[0].AsNamespace();
        else if (IsQNameObject(argv[0])) {
            const QName *qn = static_cast<const QName *>(argv[0].GetObject());
            const Namespace *ns = qn->GetNamespace();
            if (ns == NULL)
                Uri = sm.CreateConstString("*");
            else
                SetUri(ns->GetUri());
        } else {
            SetUri(argv[0]);

            if (argv[0].IsString() && argv[0].AsString().IsEmpty())
                SetPrefix(argv[0]);
            else
                SetPrefix(Value::GetUndefined());
        }
        break;
    default: {
        ASString prefix = sm.CreateEmptyString();
        ASString uri = sm.CreateEmptyString();

        if (argv[0].Convert2String(prefix)) {
            if (argv[1].Convert2String(uri)) {
                if (!prefix.IsEmpty() && uri.IsEmpty())
                    vm.ThrowTypeError(VM::Error(VM::eXMLNamespaceWithPrefixAndNoURI, vm));
                else {
                    SetPrefix(argv[0]);
                    SetUri(argv[1]);
                }
            }
        }
    } break;
    }
}

Namespace &Namespace::operator=(const Namespace &other) {
    if (this != &other) {
        Prefix = other.Prefix;
        Uri = other.Uri;
        Kind = other.Kind;
        pFactory = other.pFactory;
    }

    return *this;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

bool Scaleform::GFx::AS3::Instances::fl::Namespace::IsVMPublic() const {
    return this == &VMRef.GetPublicNamespace();
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Namespace::ForEachChild_GC(Collector *prcc, GcOp op) const {
    AS3::ForEachChild_GC(prcc, Prefix, op);
}

void Namespace::GetNextPropertyName(Value &name, GlobalSlotIndex ind) const {
    VM &vm = GetVM();

    switch (ind.Get()) {
    case 1:
        name.Assign(vm.GetStringManager().CreateConstString("uri"));
        break;
    case 2:
        name.Assign(vm.GetStringManager().CreateConstString("prefix"));
        break;
    }
}

void Namespace::GetNextPropertyValue(Value &value, GlobalSlotIndex ind) {
    switch (ind.Get()) {
    case 1:
        value.Assign(Uri);
        break;
    case 2:
        value.Assign(Prefix);
        break;
    }
}

GlobalSlotIndex Namespace::GetNextPropIndex(GlobalSlotIndex ind) const {
    switch (ind.Get()) {
    case 0:
    case 1:
        return ind.Get() + 1;
    }

    return GlobalSlotIndex(0);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *Namespace::tit[4] = {
    NULL,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
};

const ThunkInfo Namespace::ti[4] = {
    {&InstanceTraits::fl::Namespace::prefixGet, &Namespace::tit[0], "prefix", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&InstanceTraits::fl::Namespace::uriGet, &Namespace::tit[1], "uri", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&InstanceTraits::fl::Namespace::AS3valueOf, &Namespace::tit[2], "valueOf", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&InstanceTraits::fl::Namespace::AS3toString, &Namespace::tit[3], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

Namespace::Namespace(VM &vm, const ClassInfo &ci) : Object(vm, ci) {
    SetTraitsType(Traits_Namespace);
    pNamespaceFactory = *SF_HEAP_NEW(vm.GetMemoryHeap()) NamespaceInstanceFactory(this);
}

void Namespace::MakeObject(Value &arValue, Traits &arTraits) {}

void Namespace::prefixGet(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (!_this.IsNamespace())
        vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
    else
        result.Assign(_this.AsNamespace().GetPrefix());
}

void Namespace::uriGet(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (!_this.IsNamespace())
        vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
    else
        result.Assign(_this.AsNamespace().GetUri());
}

void Namespace::AS3valueOf(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (!_this.IsNamespace())
        vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
    else
        result.Assign(_this.AsNamespace().GetUri());
}

void Namespace::AS3toString(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (!_this.IsNamespace())
        vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
    else
        result.Assign(_this.AsNamespace().GetUri());
}

void Namespace::valueOfProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                             const Value *apValue) {
    toStringProto(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

void Namespace::toStringProto(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (_this.IsObject() && _this.GetObject()) {
        if (_this.GetObject() == &vm.GetClassNamespace().GetPrototype()) {
            result.Assign(vm.GetStringManager().GetBuiltin(AS3Builtin_empty_));
            return;
        }
    } else if (_this.IsNamespace()) {
        result.Assign(_this.AsNamespace().GetUri());
        return;
    }

    vm.ThrowTypeError(VM::Error(VM::eUndefinedVarError, vm));
}

Namespace::~Namespace() {
    pNamespaceFactory->onNamespaceTraitsDestroy();
}

Pickable<Instances::fl::Namespace> Namespace::MakeInternedInstance(Abc::NamespaceKind aeNamespaceKind, const ASString &arASString,
                                                                   const Value &arValue) {
    return pNamespaceFactory->MakeNamespace(aeNamespaceKind, arASString, arValue);
}

Instances::fl::Namespace &Namespace::GetInternedInstance(Abc::NamespaceKind aeNamespaceKind, const ASString &arASString,
                                                         const Value &arValue) {
    return pNamespaceFactory->GetNamespace(aeNamespaceKind, arASString, arValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Namespace::Namespace(ClassTraits::Traits &t) : Class(t) {}

void Namespace::InitPrototype(Object &obj) const {
    if (GetParentClass())
        GetParentClass()->InitPrototype(obj);
    for (unsigned i = 0; i < 2; ++i)
        AddDynamicFunc(obj, ti[i]);
    AddConstructor(obj);
}

void Namespace::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    Construct(result, argc, argv, false);
}

void Namespace::Construct(Value &result, unsigned argc, const Value *argv, bool extCall) {
    VM &vm = GetVM();

    if (argc == 1) {
        const Traits &tr = vm.GetValueTraits(argv[0]);
        if (tr.GetTraitsType() == Traits_Namespace && tr.IsInstanceTraits()) {
            result.Assign(argv[0]);
            return;
        }
    }

    InstanceTraits::fl::Namespace &itr = static_cast<InstanceTraits::fl::Namespace &>(GetClassTraits().GetInstanceTraits());
    Pickable<Instances::fl::Namespace> ns =
        itr.MakeInstance(Abc::NS_Public, GetVM().GetStringManager().CreateEmptyString(), Value::GetUndefined());

    result.Pick(ns);
    ns->AS3Constructor(argc, argv);

    if (!vm.IsException())
        itr.pNamespaceFactory->AddNamespace(*ns);
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

Namespace::Namespace(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_Namespace);
}

Pickable<Traits> Namespace::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Namespace(vm, AS3::fl::NamespaceCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::NamespaceCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

bool Namespace::Coerce(const Value &value, Value &result) const {
    GetInstanceTraits().GetConstructor().Construct(result, 1, &value, false);
    return !GetVM().IsException();
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo NamespaceTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl::Namespace::InstanceType),
    0, 0, 4, 0,
    "Namespace", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo NamespaceCI = {
    &NamespaceTI,
    ClassTraits::fl::Namespace::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl::Namespace::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *Number::tit[11] = {
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::StringTI, &AS3::fl::NumberTI,
    &AS3::fl::StringTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
};

const Abc::ConstValue Number::dva[2] = {
    {Abc::CONSTANT_Double, 1}, {Abc::CONSTANT_Double, 1},
};

const ThunkInfo Number::ti[6] = {
    {&InstanceTraits::fl::Number::AS3toExponential, &Number::tit[0], "toExponential", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {&InstanceTraits::fl::Number::AS3toFixed, &Number::tit[2], "toFixed", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {&InstanceTraits::fl::Number::AS3toPrecision, &Number::tit[4], "toPrecision", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {&InstanceTraits::fl::Number::AS3toString, &Number::tit[6], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 1, &Number::dva[0]},
    {&InstanceTraits::fl::Number::AS3toLocaleString, &Number::tit[8], "toLocaleString", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 1,
     &Number::dva[1]},
    {&InstanceTraits::fl::Number::AS3valueOf, &Number::tit[10], "valueOf", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

Number::Number(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_Number);
}

void Number::MakeObject(Value &arValue, Traits &arTraits) {}

void Number::AS3toExponential(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    UInt32 precision = 0;
    if (argc > 0) {
        if (!argv[0].Convert2UInt32(precision))
            return;
        if (precision > 20) {
            vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
            return;
        }
    }

    DoubleFormatter f(_this.AsNumber());
    f.SetType(DoubleFormatter::FmtScientific).SetPrecision(precision).Convert();
    result.Assign(vm.GetStringManager().CreateString(f.GetResult().ToCStr(), f.GetSize()));
}

void Number::AS3toFixed(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    UInt32 precision = 0;
    if (argc > 0) {
        if (!argv[0].Convert2UInt32(precision))
            return;
        if (precision > 20) {
            vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
            return;
        }
    }

    DoubleFormatter f(_this.AsNumber());
    f.SetType(DoubleFormatter::FmtDecimal).SetPrecision(precision).Convert();
    result.Assign(vm.GetStringManager().CreateString(f.GetResult().ToCStr(), f.GetSize()));
}

void Number::AS3toPrecision(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    UInt32 precision = 0;
    if (argc > 0) {
        if (!argv[0].Convert2UInt32(precision))
            return;
        if (precision >= 1 && precision <= 21) {
            DoubleFormatter f(_this.AsNumber());
            f.SetType(DoubleFormatter::FmtSignificant).SetPrecision(precision).Convert();
            result.Assign(vm.GetStringManager().CreateString(f.GetResult().ToCStr(), f.GetSize()));
            return;
        }
    }
    vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
}

void Number::AS3toString(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    UInt32 radix = 10;
    if (!_this.IsNumber()) {
        vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }

    if (argc > 0 && !argv[0].IsUndefined()) {
        if (!argv[0].Convert2UInt32(radix))
            return;
        if (radix < 2 || radix > 36) {
            vm.ThrowRangeError(VM::Error(VM::eInvalidRadixError, vm));
            return;
        }
    }

    const double number = _this.AsNumber();
    if (radix != 10 && !NumberUtil::IsNaNOrInfinity(number)) {
        SInt32 value;
        if (!_this.Convert2Int32(value))
            return;
        LongFormatter f(value);
        f.SetBase(radix).SetBigLetters(false).Convert();
        const StringDataPtr str = f.GetResult();
        result.Assign(vm.GetStringManager().CreateString(str.ToCStr(), str.GetSize()));
    } else {
        char buff[40];
        const UPInt length = SF_ECMA_dtostr(buff, sizeof(buff), number);
        result.Assign(vm.GetStringManager().CreateString(buff, length));
    }
}

void Number::AS3toLocaleString(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                               const Value *apValue) {
    AS3toString(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

void Number::AS3valueOf(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (!_this.IsNumber()) {
        vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }
    result.Assign(_this);
}

void Number::toStringProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (_this.IsObject() && _this.GetObject() == &vm.GetClassNumber().GetPrototype())
        result.Assign(vm.GetStringManager().GetBuiltin(AS3Builtin_zero));
    else
        AS3toString(ti, vm, _this, result, argc, argv);
}

void Number::toLocaleStringProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                                 const Value *apValue) {
    toStringProto(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

void Number::valueOfProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (_this.IsObject() && _this.GetObject() == &vm.GetClassNumber().GetPrototype())
        result.SetNumber(0);
    else
        AS3valueOf(ti, vm, _this, result, argc, argv);
}

// The number that a value stands for, as a value
static inline CheckResult Convert2Number(const Value &value, Value &result) {
    double number;
    if (!value.Convert2Number(number))
        return false;
    result.SetNumber(number);
    return true;
}

void Number::toExponentialProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    Value value;
    if (!Convert2Number(_this, value)) {
        vm.ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm));
        return;
    }
    AS3toExponential(ti, vm, value, result, argc, argv);
}

void Number::toFixedProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    Value value;
    if (!Convert2Number(_this, value)) {
        vm.ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm));
        return;
    }
    AS3toFixed(ti, vm, value, result, argc, argv);
}

void Number::toPrecisionProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    Value value;
    if (!Convert2Number(_this, value)) {
        vm.ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm));
        return;
    }
    AS3toPrecision(ti, vm, value, result, argc, argv);
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Number::Number(ClassTraits::Traits &t) :
    Class(t), NaN(NumberUtil::NaN()), NEGATIVE_INFINITY(NumberUtil::NEGATIVE_INFINITY()), POSITIVE_INFINITY(NumberUtil::POSITIVE_INFINITY()),
    MIN_VALUE(DBL_MIN), MAX_VALUE(DBL_MAX) {
}

void Number::InitPrototype(Object &obj) const {
    if (GetParentClass())
        GetParentClass()->InitPrototype(obj);
    for (unsigned i = 0; i < 6; ++i)
        AddDynamicFunc(obj, ti[i]);
    AddConstructor(obj);
}

void Number::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    Construct(result, argc, argv, false);
}

void Number::Construct(Value &result, unsigned argc, const Value *argv, bool extCall) {
    if (argc == 0) {
        result.SetNumber(0.0);
    } else if (argc == 1) {
        double value;
        if (!argv[0].Convert2Number(value))
            return;
        result.SetNumber(value);
    } else {
        GetVM().ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, GetVM()));
    }
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

const MemberInfo Number::mi[5] = {
    {"NaN", NULL, offsetof(Classes::fl::Number, NaN), Abc::NS_Public, SlotInfo::BT_Number, 1},
    {"NEGATIVE_INFINITY", NULL, offsetof(Classes::fl::Number, NEGATIVE_INFINITY), Abc::NS_Public, SlotInfo::BT_Number, 1},
    {"POSITIVE_INFINITY", NULL, offsetof(Classes::fl::Number, POSITIVE_INFINITY), Abc::NS_Public, SlotInfo::BT_Number, 1},
    {"MIN_VALUE", NULL, offsetof(Classes::fl::Number, MIN_VALUE), Abc::NS_Public, SlotInfo::BT_Number, 1},
    {"MAX_VALUE", NULL, offsetof(Classes::fl::Number, MAX_VALUE), Abc::NS_Public, SlotInfo::BT_Number, 1},
};

Number::Number(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_Number);
}

Pickable<Traits> Number::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Number(vm, AS3::fl::NumberCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::NumberCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

bool Number::Coerce(const Value &result, Value &arValue2) const {
    return CoerceValue(result, arValue2);
}

bool Number::CoerceValue(const Value &value, Value &result) const {
    double number;
    if (value.Convert2Number(number)) {
        result.SetNumber(number);
        return true;
    }
    return false;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo NumberTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl::Number::InstanceType),
    0, 5, 6, 0,
    "Number", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo NumberCI = {
    &NumberTI,
    ClassTraits::fl::Number::MakeClassTraits,
    NULL,
    ClassTraits::fl::Number::mi,
    InstanceTraits::fl::Number::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *int_::tit[9] = {
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::int_TI,
};

const Abc::ConstValue int_::dva[1] = {
    {Abc::CONSTANT_UInt, 1},
};

const ThunkInfo int_::ti[5] = {
    {&InstanceTraits::fl::int_::AS3toExponential, &int_::tit[0], "toExponential", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {&InstanceTraits::fl::int_::AS3toFixed, &int_::tit[2], "toFixed", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {&InstanceTraits::fl::int_::AS3toPrecision, &int_::tit[4], "toPrecision", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {&InstanceTraits::fl::int_::AS3toString, &int_::tit[6], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 1, &int_::dva[0]},
    {&InstanceTraits::fl::int_::AS3valueOf, &int_::tit[8], "valueOf", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

int_::int_(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_SInt);
}

void int_::MakeObject(Value &arValue, Traits &arTraits) {}

void int_::AS3toExponential(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    UInt32 precision = 0;
    if (argc > 0) {
        if (!argv[0].Convert2UInt32(precision))
            return;
        if (precision > 20) {
            vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
            return;
        }
    }

    DoubleFormatter f(static_cast<double>(_this.AsInt()));
    f.SetType(DoubleFormatter::FmtScientific).SetPrecision(precision).Convert();
    result.Assign(vm.GetStringManager().CreateString(f.GetResult().ToCStr(), f.GetSize()));
}

void int_::AS3toFixed(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    UInt32 precision = 0;
    if (argc > 0) {
        if (!argv[0].Convert2UInt32(precision))
            return;
        if (precision > 20) {
            vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
            return;
        }
    }

    DoubleFormatter f(static_cast<double>(_this.AsInt()));
    f.SetType(DoubleFormatter::FmtDecimal).SetPrecision(precision).Convert();
    result.Assign(vm.GetStringManager().CreateString(f.GetResult().ToCStr(), f.GetSize()));
}

void int_::AS3toPrecision(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    UInt32 precision = 0;
    if (argc > 0) {
        if (!argv[0].Convert2UInt32(precision))
            return;
        if (precision >= 1 && precision <= 21) {
            DoubleFormatter f(static_cast<double>(_this.AsInt()));
            f.SetType(DoubleFormatter::FmtSignificant).SetPrecision(precision).Convert();
            result.Assign(vm.GetStringManager().CreateString(f.GetResult().ToCStr(), f.GetSize()));
            return;
        }
    }
    vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
}

void int_::AS3toString(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (!_this.IsInt()) {
        vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }

    UInt32 radix = 10;
    if (argc > 0 && !argv[0].IsUndefined()) {
        if (!argv[0].Convert2UInt32(radix))
            return;
        if (radix < 2 || radix > 16) {
            vm.ThrowRangeError(VM::Error(VM::eInvalidRadixError, vm));
            return;
        }
    }

    LongFormatter f(_this.AsInt());
    f.SetBase(radix).SetBigLetters(false).Convert();
    const StringDataPtr str = f.GetResult();
    result.Assign(vm.GetStringManager().CreateString(str.ToCStr(), str.GetSize()));
}

void int_::AS3valueOf(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (!_this.IsInt()) {
        vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }
    result.SetSInt32(_this.AsInt());
}

void int_::toStringProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (_this.IsObject() && _this.GetObject() == &vm.GetClassSInt().GetPrototype())
        result.Assign(vm.GetStringManager().GetBuiltin(AS3Builtin_zero));
    else
        AS3toString(ti, vm, _this, result, argc, argv);
}

void int_::toLocaleStringProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                               const Value *apValue) {
    toStringProto(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

void int_::valueOfProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (_this.IsObject() && _this.GetObject() == &vm.GetClassSInt().GetPrototype())
        result.SetSInt32(0);
    else
        AS3valueOf(ti, vm, _this, result, argc, argv);
}

// The number that a value stands for, as a value
static inline CheckResult Convert2Int32(const Value &value, Value &result) {
    SInt32 number;
    if (!value.Convert2Int32(number))
        return false;
    result.SetSInt32(number);
    return true;
}

void int_::toExponentialProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    Value value;
    if (!Convert2Int32(_this, value)) {
        vm.ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm));
        return;
    }
    AS3toExponential(ti, vm, value, result, argc, argv);
}

void int_::toFixedProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    Value value;
    if (!Convert2Int32(_this, value)) {
        vm.ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm));
        return;
    }
    AS3toFixed(ti, vm, value, result, argc, argv);
}

void int_::toPrecisionProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    Value value;
    if (!Convert2Int32(_this, value)) {
        vm.ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm));
        return;
    }
    AS3toPrecision(ti, vm, value, result, argc, argv);
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

int_::int_(ClassTraits::Traits &t) :
    Class(t), MIN_VALUE(-2147483648), MAX_VALUE(2147483647) {
}

void int_::InitPrototype(Object &obj) const {
    if (GetParentClass())
        GetParentClass()->InitPrototype(obj);
    for (unsigned i = 0; i < 6; ++i)
        AddDynamicFunc(obj, ti[i]);
    AddConstructor(obj);
}

void int_::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    Construct(result, argc, argv, false);
}

void int_::Construct(Value &result, unsigned argc, const Value *argv, bool extCall) {
    if (argc > 0) {
        SInt32 value;
        if (!argv[0].Convert2Int32(value))
            return;
        result.SetSInt32(value);
    } else {
        result.SetSInt32(0);
    }
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

const MemberInfo int_::mi[2] = {
    {"MIN_VALUE", NULL, offsetof(Classes::fl::int_, MIN_VALUE), Abc::NS_Public, SlotInfo::BT_Int, 1},
    {"MAX_VALUE", NULL, offsetof(Classes::fl::int_, MAX_VALUE), Abc::NS_Public, SlotInfo::BT_Int, 1},
};

int_::int_(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_SInt);
}

Pickable<Traits> int_::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) int_(vm, AS3::fl::int_CI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::int_CI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

bool int_::Coerce(const Value &result, Value &arValue2) const {
    return CoerceValue(result, arValue2);
}

bool int_::CoerceValue(const Value &value, Value &result) const {
    SInt32 number;
    if (value.Convert2Int32(number)) {
        result.SetSInt32(number);
        return true;
    }
    return false;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo int_TI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl::int_::InstanceType),
    0, 2, 5, 0,
    "int", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo int_CI = {
    &int_TI,
    ClassTraits::fl::int_::MakeClassTraits,
    NULL,
    ClassTraits::fl::int_::mi,
    InstanceTraits::fl::int_::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

RangeError::RangeError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> RangeError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) RangeError(vm, AS3::fl::RangeErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::RangeErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo RangeErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::RangeError::InstanceType),
    0, 0, 0, 0,
    "RangeError", "", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo RangeErrorCI = {
    &RangeErrorTI,
    ClassTraits::fl::RangeError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

ReferenceError::ReferenceError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> ReferenceError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ReferenceError(vm, AS3::fl::ReferenceErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::ReferenceErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo ReferenceErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::ReferenceError::InstanceType),
    0, 0, 0, 0,
    "ReferenceError", "", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo ReferenceErrorCI = {
    &ReferenceErrorTI,
    ClassTraits::fl::ReferenceError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

SecurityError::SecurityError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> SecurityError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SecurityError(vm, AS3::fl::SecurityErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::SecurityErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo SecurityErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::SecurityError::InstanceType),
    0, 0, 0, 0,
    "SecurityError", "", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo SecurityErrorCI = {
    &SecurityErrorTI,
    ClassTraits::fl::SecurityError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

SyntaxError::SyntaxError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> SyntaxError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SyntaxError(vm, AS3::fl::SyntaxErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::SyntaxErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo SyntaxErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::SyntaxError::InstanceType),
    0, 0, 0, 0,
    "SyntaxError", "", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo SyntaxErrorCI = {
    &SyntaxErrorTI,
    ClassTraits::fl::SyntaxError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

TypeError::TypeError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> TypeError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TypeError(vm, AS3::fl::TypeErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::TypeErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo TypeErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::TypeError::InstanceType),
    0, 0, 0, 0,
    "TypeError", "", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo TypeErrorCI = {
    &TypeErrorTI,
    ClassTraits::fl::TypeError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *uint::tit[9] = {
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::StringTI, &AS3::fl::uintTI,
    &AS3::fl::uintTI,
};

const Abc::ConstValue uint::dva[1] = {
    {Abc::CONSTANT_UInt, 1},
};

const ThunkInfo uint::ti[5] = {
    {&InstanceTraits::fl::uint::AS3toExponential, &uint::tit[0], "toExponential", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {&InstanceTraits::fl::uint::AS3toFixed, &uint::tit[2], "toFixed", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {&InstanceTraits::fl::uint::AS3toPrecision, &uint::tit[4], "toPrecision", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {&InstanceTraits::fl::uint::AS3toString, &uint::tit[6], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 1, &uint::dva[0]},
    {&InstanceTraits::fl::uint::AS3valueOf, &uint::tit[8], "valueOf", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

uint::uint(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_UInt);
}

void uint::MakeObject(Value &arValue, Traits &arTraits) {}

void uint::AS3toExponential(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    UInt32 precision = 0;
    if (argc > 0) {
        if (!argv[0].Convert2UInt32(precision))
            return;
        if (precision > 20) {
            vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
            return;
        }
    }

    DoubleFormatter f(static_cast<double>(_this.AsUInt()));
    f.SetType(DoubleFormatter::FmtScientific).SetPrecision(precision).Convert();
    result.Assign(vm.GetStringManager().CreateString(f.GetResult().ToCStr(), f.GetSize()));
}

void uint::AS3toFixed(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    UInt32 precision = 0;
    if (argc > 0) {
        if (!argv[0].Convert2UInt32(precision))
            return;
        if (precision > 20) {
            vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
            return;
        }
    }

    DoubleFormatter f(static_cast<double>(_this.AsUInt()));
    f.SetType(DoubleFormatter::FmtDecimal).SetPrecision(precision).Convert();
    result.Assign(vm.GetStringManager().CreateString(f.GetResult().ToCStr(), f.GetSize()));
}

void uint::AS3toPrecision(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    UInt32 precision = 0;
    if (argc > 0) {
        if (!argv[0].Convert2UInt32(precision))
            return;
        if (precision >= 1 && precision <= 21) {
            DoubleFormatter f(static_cast<double>(_this.AsUInt()));
            f.SetType(DoubleFormatter::FmtSignificant).SetPrecision(precision).Convert();
            result.Assign(vm.GetStringManager().CreateString(f.GetResult().ToCStr(), f.GetSize()));
            return;
        }
    }
    vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
}

void uint::AS3toString(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (!_this.IsUInt()) {
        vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }

    UInt32 radix = 10;
    if (argc > 0 && !argv[0].IsUndefined()) {
        if (!argv[0].Convert2UInt32(radix))
            return;
        if (radix < 2 || radix > 16) {
            vm.ThrowRangeError(VM::Error(VM::eInvalidRadixError, vm));
            return;
        }
    }

    LongFormatter f(_this.AsUInt());
    f.SetBase(radix).SetBigLetters(false).Convert();
    const StringDataPtr str = f.GetResult();
    result.Assign(vm.GetStringManager().CreateString(str.ToCStr(), str.GetSize()));
}

void uint::AS3valueOf(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (!_this.IsUInt()) {
        vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }
    result.SetUInt32(_this.AsUInt());
}

void uint::toStringProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (_this.IsObject() && _this.GetObject() == &vm.GetClassUInt().GetPrototype())
        result.Assign(vm.GetStringManager().GetBuiltin(AS3Builtin_zero));
    else
        AS3toString(ti, vm, _this, result, argc, argv);
}

void uint::toLocaleStringProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                               const Value *apValue) {
    toStringProto(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

void uint::valueOfProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (_this.IsObject() && _this.GetObject() == &vm.GetClassUInt().GetPrototype())
        result.SetUInt32(0);
    else
        AS3valueOf(ti, vm, _this, result, argc, argv);
}

// The number that a value stands for, as a value
static inline CheckResult Convert2UInt32(const Value &value, Value &result) {
    UInt32 number;
    if (!value.Convert2UInt32(number))
        return false;
    result.SetUInt32(number);
    return true;
}

void uint::toExponentialProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    Value value;
    if (!Convert2UInt32(_this, value)) {
        vm.ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm));
        return;
    }
    AS3toExponential(ti, vm, value, result, argc, argv);
}

void uint::toFixedProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    Value value;
    if (!Convert2UInt32(_this, value)) {
        vm.ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm));
        return;
    }
    AS3toFixed(ti, vm, value, result, argc, argv);
}

void uint::toPrecisionProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    Value value;
    if (!Convert2UInt32(_this, value)) {
        vm.ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm));
        return;
    }
    AS3toPrecision(ti, vm, value, result, argc, argv);
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

uint::uint(ClassTraits::Traits &t) :
    Class(t), MIN_VALUE(0), MAX_VALUE(4294967295) {
}

void uint::InitPrototype(Object &obj) const {
    if (GetParentClass())
        GetParentClass()->InitPrototype(obj);
    for (unsigned i = 0; i < 6; ++i)
        AddDynamicFunc(obj, ti[i]);
    AddConstructor(obj);
}

void uint::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    Construct(result, argc, argv, false);
}

void uint::Construct(Value &result, unsigned argc, const Value *argv, bool extCall) {
    if (argc > 0) {
        UInt32 value;
        if (!argv[0].Convert2UInt32(value))
            return;
        result.SetUInt32(value);
    } else {
        result.SetUInt32(0);
    }
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

const MemberInfo uint::mi[2] = {
    {"MIN_VALUE", NULL, offsetof(Classes::fl::uint, MIN_VALUE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"MAX_VALUE", NULL, offsetof(Classes::fl::uint, MAX_VALUE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
};

uint::uint(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_UInt);
}

Pickable<Traits> uint::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) uint(vm, AS3::fl::uintCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::uintCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

bool uint::Coerce(const Value &result, Value &arValue2) const {
    return CoerceValue(result, arValue2);
}

bool uint::CoerceValue(const Value &value, Value &result) const {
    UInt32 number;
    if (value.Convert2UInt32(number)) {
        result.SetUInt32(number);
        return true;
    }
    return false;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo uintTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl::uint::InstanceType),
    0, 2, 5, 0,
    "uint", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo uintCI = {
    &uintTI,
    ClassTraits::fl::uint::MakeClassTraits,
    NULL,
    ClassTraits::fl::uint::mi,
    InstanceTraits::fl::uint::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *Boolean::tit[2] = {
    &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
};

const ThunkInfo Boolean::ti[2] = {
    {&InstanceTraits::fl::Boolean::AS3toString, &Boolean::tit[0], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&InstanceTraits::fl::Boolean::AS3valueOf, &Boolean::tit[1], "valueOf", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

Boolean::Boolean(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_Boolean);
}

void Boolean::MakeObject(Value &arValue, Traits &arTraits) {}

void Boolean::AS3toString(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (!_this.IsBool()) {
        vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }
    result.Assign(vm.GetStringManager().GetBuiltin(_this.AsBool() ? AS3Builtin_true : AS3Builtin_false));
}

void Boolean::AS3valueOf(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (!_this.IsBool()) {
        vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }
    result.Assign(_this);
}

void Boolean::toStringProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (_this.IsObject() && _this.GetObject() == &vm.GetClassBoolean().GetPrototype())
        result.Assign(vm.GetStringManager().GetBuiltin(AS3Builtin_false));
    else
        AS3toString(ti, vm, _this, result, argc, argv);
}

void Boolean::valueOfProto(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (_this.IsObject() && _this.GetObject() == &vm.GetClassBoolean().GetPrototype())
        result.SetBool(false);
    else
        AS3valueOf(ti, vm, _this, result, argc, argv);
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Boolean::Boolean(ClassTraits::Traits &t) : Class(t) {}

void Boolean::InitPrototype(Object &obj) const {
    if (GetParentClass())
        GetParentClass()->InitPrototype(obj);
    for (unsigned i = 0; i < 2; ++i)
        AddDynamicFunc(obj, ti[i]);
    AddConstructor(obj);
}

void Boolean::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    Construct(result, argc, argv, false);
}

void Boolean::Construct(Value &result, unsigned argc, const Value *argv, bool extCall) {
    if (argc > 0)
        result.SetBool(argv[0].Convert2Boolean());
    else
        result.SetBool(false);
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

Boolean::Boolean(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_Boolean);
}

Pickable<Traits> Boolean::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Boolean(vm, AS3::fl::BooleanCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::BooleanCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

bool Boolean::Coerce(const Value &value, Value &result) const {
    result.SetBool(value.Convert2Boolean());
    return true;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo BooleanTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl::Boolean::InstanceType),
    0, 0, 2, 0,
    "Boolean", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo BooleanCI = {
    &BooleanTI,
    ClassTraits::fl::Boolean::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl::Boolean::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *String::tit[33] = {
    &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    &AS3::fl::int_TI, &AS3::fl::StringTI, &AS3::fl::NumberTI,
    &AS3::fl::StringTI, &AS3::fl::int_TI,
    &AS3::fl::NumberTI, &AS3::fl::int_TI,
    &AS3::fl::StringTI,
    &AS3::fl::int_TI, &AS3::fl::StringTI,
    &AS3::fl::ArrayTI, NULL,
    &AS3::fl::StringTI, NULL, &AS3::fl::ObjectTI,
    &AS3::fl::int_TI, NULL,
    &AS3::fl::StringTI,
    &AS3::fl::ArrayTI,
    &AS3::fl::StringTI, &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl::StringTI, &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
};

const Abc::ConstValue String::dva[6] = {
    {Abc::CONSTANT_Double, 2}, {Abc::CONSTANT_Undefined, 0}, {Abc::CONSTANT_Int, 1}, {Abc::CONSTANT_Undefined, 0}, {Abc::CONSTANT_Int, 1},
    {Abc::CONSTANT_Undefined, 0},
};

const ThunkInfo String::ti[20] = {
    {&InstanceTraits::fl::String::lengthGet, &String::tit[0], "length", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&InstanceTraits::fl::String::AS3indexOf, &String::tit[1], "indexOf", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 0, NULL},
    {&InstanceTraits::fl::String::AS3lastIndexOf, &String::tit[2], "lastIndexOf", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 2,
     &String::dva[0]},
    {&InstanceTraits::fl::String::AS3charAt, &String::tit[5], "charAt", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {&InstanceTraits::fl::String::AS3charCodeAt, &String::tit[7], "charCodeAt", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {&InstanceTraits::fl::String::AS3concat, &String::tit[9], "concat", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0, NULL},
    {&InstanceTraits::fl::String::AS3localeCompare, &String::tit[10], "localeCompare", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {&InstanceTraits::fl::String::AS3match, &String::tit[12], "match", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&InstanceTraits::fl::String::AS3replace, &String::tit[14], "replace", NS_AS3, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {&InstanceTraits::fl::String::AS3search, &String::tit[17], "search", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&InstanceTraits::fl::String::AS3slice, &String::tit[19], "slice", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 0, NULL},
    {&InstanceTraits::fl::String::AS3split, &String::tit[20], "split", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 0, NULL},
    {&InstanceTraits::fl::String::AS3substr, &String::tit[21], "substr", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 2, &String::dva[2]},
    {&InstanceTraits::fl::String::AS3substring, &String::tit[24], "substring", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 2,
     &String::dva[4]},
    {&InstanceTraits::fl::String::AS3toLocaleLowerCase, &String::tit[27], "toLocaleLowerCase", NS_AS3, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
    {&InstanceTraits::fl::String::AS3toLocaleUpperCase, &String::tit[28], "toLocaleUpperCase", NS_AS3, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
    {&InstanceTraits::fl::String::AS3toLowerCase, &String::tit[29], "toLowerCase", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&InstanceTraits::fl::String::AS3toUpperCase, &String::tit[30], "toUpperCase", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&InstanceTraits::fl::String::AS3toString, &String::tit[31], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&InstanceTraits::fl::String::AS3valueOf, &String::tit[32], "valueOf", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

String::String(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_String);
}

void String::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

String::String(ClassTraits::Traits &t) : Class(t) {}

void String::fromCharCode(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    AS3fromCharCode(arValue, auiValue, aValueconstconst);
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc2<Classes::fl::String, Classes::fl::String::mid_AS3fromCharCode, Value, unsigned int, const Value *>
    TFunc_Classes_String_AS3fromCharCode;
typedef ThunkFunc2<Classes::fl::String, Classes::fl::String::mid_fromCharCode, Value, unsigned int, const Value *>
    TFunc_Classes_String_fromCharCode;

template <> const TFunc_Classes_String_AS3fromCharCode::TMethod TFunc_Classes_String_AS3fromCharCode::Method
    = &Classes::fl::String::AS3fromCharCode;
template <> const TFunc_Classes_String_fromCharCode::TMethod TFunc_Classes_String_fromCharCode::Method = &Classes::fl::String::fromCharCode;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

const TypeInfo *String::tit[2] = {
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
};

const ThunkInfo String::ti[2] = {
    {TFunc_Classes_String_AS3fromCharCode::Func, &String::tit[0], "fromCharCode", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM,
     1, 0, NULL},
    {TFunc_Classes_String_fromCharCode::Func, &String::tit[1], "fromCharCode", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1,
     0, NULL},
};

String::String(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_String);
}

Pickable<Traits> String::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) String(vm, AS3::fl::StringCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::StringCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo StringTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl::String::InstanceType),
    2, 0, 20, 0,
    "String", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo StringCI = {
    &StringTI,
    ClassTraits::fl::String::MakeClassTraits,
    ClassTraits::fl::String::ti,
    NULL,
    InstanceTraits::fl::String::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl::Error, Instances::fl::Error::mid_errorIDGet, long> TFunc_Instances_Error_errorIDGet;
typedef ThunkFunc0<Instances::fl::Error, Instances::fl::Error::mid_getStackTrace, ASString> TFunc_Instances_Error_getStackTrace;
typedef ThunkFunc0<Instances::fl::Error, Instances::fl::Error::mid_toStringProto, ASString>
    TFunc_Instances_Error_toStringProto;

template <> const TFunc_Instances_Error_errorIDGet::TMethod TFunc_Instances_Error_errorIDGet::Method = &Instances::fl::Error::errorIDGet;
template <> const TFunc_Instances_Error_getStackTrace::TMethod TFunc_Instances_Error_getStackTrace::Method
    = &Instances::fl::Error::getStackTrace;
template <> const TFunc_Instances_Error_toStringProto::TMethod TFunc_Instances_Error_toStringProto::Method = &Instances::fl::Error::toStringProto;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

Error::Error(InstanceTraits::Traits &t) :
    Object(t), message(GetStringManager().CreateEmptyString()), name(GetStringManager().CreateEmptyString()), ID(0) {
    name = t.GetName();
}

void Error::errorIDGet(long &result) {
    result = ID;
}

void Error::getStackTrace(ASString &result) {
    result = GetStringManager().GetBuiltin(AS3Builtin_null);
}

void Error::AS3Constructor(unsigned argc, const Value *argv) {
    if (argc > 0) {
        if (argv[0].IsNull())
            message.SetNull();
        else
            argv[0].Convert2String(message);
    }
    if (argc > 1) {
        SInt32 id;
        if (argv[1].Convert2Int32(id))
            ID = id;
    }
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *Error::tit[2] = {
    &AS3::fl::int_TI,
    &AS3::fl::StringTI,
};

const ThunkInfo Error::ti[2] = {
    {TFunc_Instances_Error_errorIDGet::Func, &Error::tit[0], "errorID", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Error_getStackTrace::Func, &Error::tit[1], "getStackTrace", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

const MemberInfo Error::mi[2] = {
    {"message", NULL, offsetof(Instances::fl::Error, message), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"name", NULL, offsetof(Instances::fl::Error, name), Abc::NS_Public, SlotInfo::BT_String, 0},
};

Error::Error(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void Error::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Error &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Error::Error(ClassTraits::Traits &t) : Class(t) {}

void Error::getErrorMessage(ASString &result, long index) {
    GetVM().ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
}

void Error::throwError(Value &result, unsigned argc, const Value *const argv) {
    GetVM().ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
}

void Error::InitPrototype(Object &obj) const {
    if (GetParentClass())
        GetParentClass()->InitPrototype(obj);
    AddDynamicFunc(obj, ti[0]);
    AddConstructor(obj);
}

Pickable<AS3::Object> Error::MakePrototype() const {
    InstanceTraits::Traits &itr = GetClassTraits().GetInstanceTraits();
    return InstanceTraits::fl::Error::MakeInstance(static_cast<InstanceTraits::fl::Error &>(itr));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Classes::fl::Error, Classes::fl::Error::mid_getErrorMessage, ASString, long> TFunc_Classes_Error_getErrorMessage;
typedef ThunkFunc2<Classes::fl::Error, Classes::fl::Error::mid_throwError, Value, unsigned int, const Value *>
    TFunc_Classes_Error_throwError;

template <> const TFunc_Classes_Error_getErrorMessage::TMethod TFunc_Classes_Error_getErrorMessage::Method
    = &Classes::fl::Error::getErrorMessage;
template <> const TFunc_Classes_Error_throwError::TMethod TFunc_Classes_Error_throwError::Method = &Classes::fl::Error::throwError;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

const TypeInfo *Error::tit[5] = {
    &AS3::fl::StringTI, &AS3::fl::int_TI,
    NULL, &AS3::fl::ClassTI, &AS3::fl::uintTI,
};

const ThunkInfo Error::ti[2] = {
    {TFunc_Classes_Error_getErrorMessage::Func, &Error::tit[0], "getErrorMessage", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Error_throwError::Func, &Error::tit[2], "throwError", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0, NULL},
};

Error::Error(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Error::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Error(vm, AS3::fl::ErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::ErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo ErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::Error::InstanceType),
    2, 0, 2, 2,
    "Error", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ErrorCI = {
    &ErrorTI,
    ClassTraits::fl::Error::MakeClassTraits,
    ClassTraits::fl::Error::ti,
    NULL,
    InstanceTraits::fl::Error::ti,
    InstanceTraits::fl::Error::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3valueOf, double> TFunc_Instances_Date_AS3valueOf;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_AS3setTime, double, double> TFunc_Instances_Date_AS3setTime;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3toString, ASString> TFunc_Instances_Date_AS3toString;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3toDateString, ASString> TFunc_Instances_Date_AS3toDateString;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3toTimeString, ASString> TFunc_Instances_Date_AS3toTimeString;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3toLocaleString, ASString> TFunc_Instances_Date_AS3toLocaleString;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3toLocaleDateString, ASString>
    TFunc_Instances_Date_AS3toLocaleDateString;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3toLocaleTimeString, ASString>
    TFunc_Instances_Date_AS3toLocaleTimeString;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3toUTCString, ASString> TFunc_Instances_Date_AS3toUTCString;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getUTCFullYear, double> TFunc_Instances_Date_AS3getUTCFullYear;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getUTCMonth, double> TFunc_Instances_Date_AS3getUTCMonth;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getUTCDate, double> TFunc_Instances_Date_AS3getUTCDate;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getUTCDay, double> TFunc_Instances_Date_AS3getUTCDay;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getUTCHours, double> TFunc_Instances_Date_AS3getUTCHours;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getUTCMinutes, double> TFunc_Instances_Date_AS3getUTCMinutes;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getUTCSeconds, double> TFunc_Instances_Date_AS3getUTCSeconds;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getUTCMilliseconds, double> TFunc_Instances_Date_AS3getUTCMilliseconds;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getFullYear, double> TFunc_Instances_Date_AS3getFullYear;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getMonth, double> TFunc_Instances_Date_AS3getMonth;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getDate, double> TFunc_Instances_Date_AS3getDate;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getDay, double> TFunc_Instances_Date_AS3getDay;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getHours, double> TFunc_Instances_Date_AS3getHours;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getMinutes, double> TFunc_Instances_Date_AS3getMinutes;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getSeconds, double> TFunc_Instances_Date_AS3getSeconds;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getMilliseconds, double> TFunc_Instances_Date_AS3getMilliseconds;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getTimezoneOffset, double> TFunc_Instances_Date_AS3getTimezoneOffset;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_AS3getTime, double> TFunc_Instances_Date_AS3getTime;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setFullYear, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setFullYear;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setMonth, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setMonth;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setDate, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setDate;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setHours, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setHours;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setMinutes, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setMinutes;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setSeconds, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setSeconds;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setMilliseconds, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setMilliseconds;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setUTCFullYear, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setUTCFullYear;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setUTCMonth, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setUTCMonth;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setUTCDate, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setUTCDate;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setUTCHours, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setUTCHours;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setUTCMinutes, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setUTCMinutes;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setUTCSeconds, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setUTCSeconds;
typedef ThunkFunc2<Instances::fl::Date, Instances::fl::Date::mid_AS3setUTCMilliseconds, Value, unsigned int, const Value *>
    TFunc_Instances_Date_AS3setUTCMilliseconds;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_fullYearGet, double> TFunc_Instances_Date_fullYearGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_fullYearSet, const Value, double> TFunc_Instances_Date_fullYearSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_monthGet, double> TFunc_Instances_Date_monthGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_monthSet, const Value, double> TFunc_Instances_Date_monthSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_dateGet, double> TFunc_Instances_Date_dateGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_dateSet, const Value, double> TFunc_Instances_Date_dateSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_hoursGet, double> TFunc_Instances_Date_hoursGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_hoursSet, const Value, double> TFunc_Instances_Date_hoursSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_minutesGet, double> TFunc_Instances_Date_minutesGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_minutesSet, const Value, double> TFunc_Instances_Date_minutesSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_secondsGet, double> TFunc_Instances_Date_secondsGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_secondsSet, const Value, double> TFunc_Instances_Date_secondsSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_millisecondsGet, double> TFunc_Instances_Date_millisecondsGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_millisecondsSet, const Value, double> TFunc_Instances_Date_millisecondsSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_fullYearUTCGet, double> TFunc_Instances_Date_fullYearUTCGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_fullYearUTCSet, const Value, double> TFunc_Instances_Date_fullYearUTCSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_monthUTCGet, double> TFunc_Instances_Date_monthUTCGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_monthUTCSet, const Value, double> TFunc_Instances_Date_monthUTCSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_dateUTCGet, double> TFunc_Instances_Date_dateUTCGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_dateUTCSet, const Value, double> TFunc_Instances_Date_dateUTCSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_hoursUTCGet, double> TFunc_Instances_Date_hoursUTCGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_hoursUTCSet, const Value, double> TFunc_Instances_Date_hoursUTCSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_minutesUTCGet, double> TFunc_Instances_Date_minutesUTCGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_minutesUTCSet, const Value, double> TFunc_Instances_Date_minutesUTCSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_secondsUTCGet, double> TFunc_Instances_Date_secondsUTCGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_secondsUTCSet, const Value, double> TFunc_Instances_Date_secondsUTCSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_millisecondsUTCGet, double> TFunc_Instances_Date_millisecondsUTCGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_millisecondsUTCSet, const Value, double>
    TFunc_Instances_Date_millisecondsUTCSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_timeGet, double> TFunc_Instances_Date_timeGet;
typedef ThunkFunc1<Instances::fl::Date, Instances::fl::Date::mid_timeSet, const Value, double> TFunc_Instances_Date_timeSet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_timezoneOffsetGet, double> TFunc_Instances_Date_timezoneOffsetGet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_dayGet, double> TFunc_Instances_Date_dayGet;
typedef ThunkFunc0<Instances::fl::Date, Instances::fl::Date::mid_dayUTCGet, double> TFunc_Instances_Date_dayUTCGet;

template <> const TFunc_Instances_Date_AS3valueOf::TMethod TFunc_Instances_Date_AS3valueOf::Method = &Instances::fl::Date::AS3valueOf;
template <> const TFunc_Instances_Date_AS3setTime::TMethod TFunc_Instances_Date_AS3setTime::Method = &Instances::fl::Date::AS3setTime;
template <> const TFunc_Instances_Date_AS3toString::TMethod TFunc_Instances_Date_AS3toString::Method = &Instances::fl::Date::AS3toString;
template <> const TFunc_Instances_Date_AS3toDateString::TMethod TFunc_Instances_Date_AS3toDateString::Method
    = &Instances::fl::Date::AS3toDateString;
template <> const TFunc_Instances_Date_AS3toTimeString::TMethod TFunc_Instances_Date_AS3toTimeString::Method
    = &Instances::fl::Date::AS3toTimeString;
template <> const TFunc_Instances_Date_AS3toLocaleString::TMethod TFunc_Instances_Date_AS3toLocaleString::Method
    = &Instances::fl::Date::AS3toLocaleString;
template <> const TFunc_Instances_Date_AS3toLocaleDateString::TMethod TFunc_Instances_Date_AS3toLocaleDateString::Method
    = &Instances::fl::Date::AS3toLocaleDateString;
template <> const TFunc_Instances_Date_AS3toLocaleTimeString::TMethod TFunc_Instances_Date_AS3toLocaleTimeString::Method
    = &Instances::fl::Date::AS3toLocaleTimeString;
template <> const TFunc_Instances_Date_AS3toUTCString::TMethod TFunc_Instances_Date_AS3toUTCString::Method
    = &Instances::fl::Date::AS3toUTCString;
template <> const TFunc_Instances_Date_AS3getUTCFullYear::TMethod TFunc_Instances_Date_AS3getUTCFullYear::Method
    = &Instances::fl::Date::AS3getUTCFullYear;
template <> const TFunc_Instances_Date_AS3getUTCMonth::TMethod TFunc_Instances_Date_AS3getUTCMonth::Method
    = &Instances::fl::Date::AS3getUTCMonth;
template <> const TFunc_Instances_Date_AS3getUTCDate::TMethod TFunc_Instances_Date_AS3getUTCDate::Method
    = &Instances::fl::Date::AS3getUTCDate;
template <> const TFunc_Instances_Date_AS3getUTCDay::TMethod TFunc_Instances_Date_AS3getUTCDay::Method = &Instances::fl::Date::AS3getUTCDay;
template <> const TFunc_Instances_Date_AS3getUTCHours::TMethod TFunc_Instances_Date_AS3getUTCHours::Method
    = &Instances::fl::Date::AS3getUTCHours;
template <> const TFunc_Instances_Date_AS3getUTCMinutes::TMethod TFunc_Instances_Date_AS3getUTCMinutes::Method
    = &Instances::fl::Date::AS3getUTCMinutes;
template <> const TFunc_Instances_Date_AS3getUTCSeconds::TMethod TFunc_Instances_Date_AS3getUTCSeconds::Method
    = &Instances::fl::Date::AS3getUTCSeconds;
template <> const TFunc_Instances_Date_AS3getUTCMilliseconds::TMethod TFunc_Instances_Date_AS3getUTCMilliseconds::Method
    = &Instances::fl::Date::AS3getUTCMilliseconds;
template <> const TFunc_Instances_Date_AS3getFullYear::TMethod TFunc_Instances_Date_AS3getFullYear::Method
    = &Instances::fl::Date::AS3getFullYear;
template <> const TFunc_Instances_Date_AS3getMonth::TMethod TFunc_Instances_Date_AS3getMonth::Method = &Instances::fl::Date::AS3getMonth;
template <> const TFunc_Instances_Date_AS3getDate::TMethod TFunc_Instances_Date_AS3getDate::Method = &Instances::fl::Date::AS3getDate;
template <> const TFunc_Instances_Date_AS3getDay::TMethod TFunc_Instances_Date_AS3getDay::Method = &Instances::fl::Date::AS3getDay;
template <> const TFunc_Instances_Date_AS3getHours::TMethod TFunc_Instances_Date_AS3getHours::Method = &Instances::fl::Date::AS3getHours;
template <> const TFunc_Instances_Date_AS3getMinutes::TMethod TFunc_Instances_Date_AS3getMinutes::Method
    = &Instances::fl::Date::AS3getMinutes;
template <> const TFunc_Instances_Date_AS3getSeconds::TMethod TFunc_Instances_Date_AS3getSeconds::Method
    = &Instances::fl::Date::AS3getSeconds;
template <> const TFunc_Instances_Date_AS3getMilliseconds::TMethod TFunc_Instances_Date_AS3getMilliseconds::Method
    = &Instances::fl::Date::AS3getMilliseconds;
template <> const TFunc_Instances_Date_AS3getTimezoneOffset::TMethod TFunc_Instances_Date_AS3getTimezoneOffset::Method
    = &Instances::fl::Date::AS3getTimezoneOffset;
template <> const TFunc_Instances_Date_AS3getTime::TMethod TFunc_Instances_Date_AS3getTime::Method = &Instances::fl::Date::AS3getTime;
template <> const TFunc_Instances_Date_AS3setFullYear::TMethod TFunc_Instances_Date_AS3setFullYear::Method
    = &Instances::fl::Date::AS3setFullYear;
template <> const TFunc_Instances_Date_AS3setMonth::TMethod TFunc_Instances_Date_AS3setMonth::Method = &Instances::fl::Date::AS3setMonth;
template <> const TFunc_Instances_Date_AS3setDate::TMethod TFunc_Instances_Date_AS3setDate::Method = &Instances::fl::Date::AS3setDate;
template <> const TFunc_Instances_Date_AS3setHours::TMethod TFunc_Instances_Date_AS3setHours::Method = &Instances::fl::Date::AS3setHours;
template <> const TFunc_Instances_Date_AS3setMinutes::TMethod TFunc_Instances_Date_AS3setMinutes::Method
    = &Instances::fl::Date::AS3setMinutes;
template <> const TFunc_Instances_Date_AS3setSeconds::TMethod TFunc_Instances_Date_AS3setSeconds::Method
    = &Instances::fl::Date::AS3setSeconds;
template <> const TFunc_Instances_Date_AS3setMilliseconds::TMethod TFunc_Instances_Date_AS3setMilliseconds::Method
    = &Instances::fl::Date::AS3setMilliseconds;
template <> const TFunc_Instances_Date_AS3setUTCFullYear::TMethod TFunc_Instances_Date_AS3setUTCFullYear::Method
    = &Instances::fl::Date::AS3setUTCFullYear;
template <> const TFunc_Instances_Date_AS3setUTCMonth::TMethod TFunc_Instances_Date_AS3setUTCMonth::Method
    = &Instances::fl::Date::AS3setUTCMonth;
template <> const TFunc_Instances_Date_AS3setUTCDate::TMethod TFunc_Instances_Date_AS3setUTCDate::Method
    = &Instances::fl::Date::AS3setUTCDate;
template <> const TFunc_Instances_Date_AS3setUTCHours::TMethod TFunc_Instances_Date_AS3setUTCHours::Method
    = &Instances::fl::Date::AS3setUTCHours;
template <> const TFunc_Instances_Date_AS3setUTCMinutes::TMethod TFunc_Instances_Date_AS3setUTCMinutes::Method
    = &Instances::fl::Date::AS3setUTCMinutes;
template <> const TFunc_Instances_Date_AS3setUTCSeconds::TMethod TFunc_Instances_Date_AS3setUTCSeconds::Method
    = &Instances::fl::Date::AS3setUTCSeconds;
template <> const TFunc_Instances_Date_AS3setUTCMilliseconds::TMethod TFunc_Instances_Date_AS3setUTCMilliseconds::Method
    = &Instances::fl::Date::AS3setUTCMilliseconds;
template <> const TFunc_Instances_Date_fullYearGet::TMethod TFunc_Instances_Date_fullYearGet::Method = &Instances::fl::Date::fullYearGet;
template <> const TFunc_Instances_Date_fullYearSet::TMethod TFunc_Instances_Date_fullYearSet::Method = &Instances::fl::Date::fullYearSet;
template <> const TFunc_Instances_Date_monthGet::TMethod TFunc_Instances_Date_monthGet::Method = &Instances::fl::Date::monthGet;
template <> const TFunc_Instances_Date_monthSet::TMethod TFunc_Instances_Date_monthSet::Method = &Instances::fl::Date::monthSet;
template <> const TFunc_Instances_Date_dateGet::TMethod TFunc_Instances_Date_dateGet::Method = &Instances::fl::Date::dateGet;
template <> const TFunc_Instances_Date_dateSet::TMethod TFunc_Instances_Date_dateSet::Method = &Instances::fl::Date::dateSet;
template <> const TFunc_Instances_Date_hoursGet::TMethod TFunc_Instances_Date_hoursGet::Method = &Instances::fl::Date::hoursGet;
template <> const TFunc_Instances_Date_hoursSet::TMethod TFunc_Instances_Date_hoursSet::Method = &Instances::fl::Date::hoursSet;
template <> const TFunc_Instances_Date_minutesGet::TMethod TFunc_Instances_Date_minutesGet::Method = &Instances::fl::Date::minutesGet;
template <> const TFunc_Instances_Date_minutesSet::TMethod TFunc_Instances_Date_minutesSet::Method = &Instances::fl::Date::minutesSet;
template <> const TFunc_Instances_Date_secondsGet::TMethod TFunc_Instances_Date_secondsGet::Method = &Instances::fl::Date::secondsGet;
template <> const TFunc_Instances_Date_secondsSet::TMethod TFunc_Instances_Date_secondsSet::Method = &Instances::fl::Date::secondsSet;
template <> const TFunc_Instances_Date_millisecondsGet::TMethod TFunc_Instances_Date_millisecondsGet::Method
    = &Instances::fl::Date::millisecondsGet;
template <> const TFunc_Instances_Date_millisecondsSet::TMethod TFunc_Instances_Date_millisecondsSet::Method
    = &Instances::fl::Date::millisecondsSet;
template <> const TFunc_Instances_Date_fullYearUTCGet::TMethod TFunc_Instances_Date_fullYearUTCGet::Method
    = &Instances::fl::Date::fullYearUTCGet;
template <> const TFunc_Instances_Date_fullYearUTCSet::TMethod TFunc_Instances_Date_fullYearUTCSet::Method
    = &Instances::fl::Date::fullYearUTCSet;
template <> const TFunc_Instances_Date_monthUTCGet::TMethod TFunc_Instances_Date_monthUTCGet::Method = &Instances::fl::Date::monthUTCGet;
template <> const TFunc_Instances_Date_monthUTCSet::TMethod TFunc_Instances_Date_monthUTCSet::Method = &Instances::fl::Date::monthUTCSet;
template <> const TFunc_Instances_Date_dateUTCGet::TMethod TFunc_Instances_Date_dateUTCGet::Method = &Instances::fl::Date::dateUTCGet;
template <> const TFunc_Instances_Date_dateUTCSet::TMethod TFunc_Instances_Date_dateUTCSet::Method = &Instances::fl::Date::dateUTCSet;
template <> const TFunc_Instances_Date_hoursUTCGet::TMethod TFunc_Instances_Date_hoursUTCGet::Method = &Instances::fl::Date::hoursUTCGet;
template <> const TFunc_Instances_Date_hoursUTCSet::TMethod TFunc_Instances_Date_hoursUTCSet::Method = &Instances::fl::Date::hoursUTCSet;
template <> const TFunc_Instances_Date_minutesUTCGet::TMethod TFunc_Instances_Date_minutesUTCGet::Method
    = &Instances::fl::Date::minutesUTCGet;
template <> const TFunc_Instances_Date_minutesUTCSet::TMethod TFunc_Instances_Date_minutesUTCSet::Method
    = &Instances::fl::Date::minutesUTCSet;
template <> const TFunc_Instances_Date_secondsUTCGet::TMethod TFunc_Instances_Date_secondsUTCGet::Method
    = &Instances::fl::Date::secondsUTCGet;
template <> const TFunc_Instances_Date_secondsUTCSet::TMethod TFunc_Instances_Date_secondsUTCSet::Method
    = &Instances::fl::Date::secondsUTCSet;
template <> const TFunc_Instances_Date_millisecondsUTCGet::TMethod TFunc_Instances_Date_millisecondsUTCGet::Method
    = &Instances::fl::Date::millisecondsUTCGet;
template <> const TFunc_Instances_Date_millisecondsUTCSet::TMethod TFunc_Instances_Date_millisecondsUTCSet::Method
    = &Instances::fl::Date::millisecondsUTCSet;
template <> const TFunc_Instances_Date_timeGet::TMethod TFunc_Instances_Date_timeGet::Method = &Instances::fl::Date::timeGet;
template <> const TFunc_Instances_Date_timeSet::TMethod TFunc_Instances_Date_timeSet::Method = &Instances::fl::Date::timeSet;
template <> const TFunc_Instances_Date_timezoneOffsetGet::TMethod TFunc_Instances_Date_timezoneOffsetGet::Method
    = &Instances::fl::Date::timezoneOffsetGet;
template <> const TFunc_Instances_Date_dayGet::TMethod TFunc_Instances_Date_dayGet::Method = &Instances::fl::Date::dayGet;
template <> const TFunc_Instances_Date_dayUTCGet::TMethod TFunc_Instances_Date_dayUTCGet::Method = &Instances::fl::Date::dayUTCGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

Date::Date(InstanceTraits::Traits &t) : Object(t), LocalTZA(0), UseDST(false), TimeValue(0) {}

void Date::AS3valueOf(double &result) {
    result = TimeValue;
}

static const double MsPerDay = 86400000.0;
static const double MsPerHour = 3600000.0;
static const double MsPerMinute = 60000.0;
static const double MsPerSecond = 1000.0;

static inline double PositiveModulo(double x, double y) {
    const double result = ::fmod(x, y);
    return result < 0.0 ? result + y : result;
}

void Date::AS3setTime(double &result, double value) {
    TimeValue = TimeClip(value);
    UseDST = false;
    result = TimeValue;
}

void Date::AS3toString(ASString &result) {
    StringManager &sm = GetStringManager();
    if (this == &GetTraits().GetConstructor().GetPrototype()) {
        result = sm.CreateConstString("Invalid Date");
    } else {
        char buffer[128];
        const UPInt length = formatDateTimeString(buffer, sizeof(buffer), TimeValue, GetLocalTZA(), true, true, false);
        result = sm.CreateString(buffer, length);
    }
}

void Date::AS3toDateString(ASString &result) {
    char buffer[128];
    const UPInt length = formatDateTimeString(buffer, sizeof(buffer), TimeValue, GetLocalTZA(), true, false, false);
    result = GetStringManager().CreateString(buffer, length);
}

void Date::AS3toTimeString(ASString &result) {
    char buffer[128];
    const UPInt length = formatDateTimeString(buffer, sizeof(buffer), TimeValue, GetLocalTZA(), false, true, false);
    result = GetStringManager().CreateString(buffer, length);
}

void Date::AS3toLocaleString(ASString &result) {
    AS3toString(result);
}

void Date::AS3toLocaleDateString(ASString &result) {
    AS3toDateString(result);
}

void Date::AS3toLocaleTimeString(ASString &result) {
    AS3toTimeString(result);
}

void Date::AS3toUTCString(ASString &result) {
    char buffer[128];
    const UPInt length = formatDateTimeString(buffer, sizeof(buffer), TimeValue, 0, true, true, true);
    result = GetStringManager().CreateString(buffer, length);
}

void Date::AS3getUTCFullYear(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : YearFromTime(TimeValue);
}

void Date::AS3getUTCMonth(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : MonthFromTime(TimeValue);
}

void Date::AS3getUTCDate(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : DateFromTime(TimeValue);
}

void Date::AS3getUTCDay(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : WeekDay(TimeValue);
}

void Date::AS3getUTCHours(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : HourFromTime(TimeValue);
}

void Date::AS3getUTCMinutes(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : MinFromTime(TimeValue);
}

void Date::AS3getUTCSeconds(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : SecFromTime(TimeValue);
}

void Date::AS3getUTCMilliseconds(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : MsFromTime(TimeValue);
}

void Date::AS3getFullYear(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : YearFromTime(LocalTime());
}

void Date::AS3getMonth(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : MonthFromTime(LocalTime());
}

void Date::AS3getDate(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : DateFromTime(LocalTime());
}

void Date::AS3getDay(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : WeekDay(LocalTime());
}

void Date::AS3getHours(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : HourFromTime(LocalTime());
}

void Date::AS3getMinutes(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : MinFromTime(LocalTime());
}

void Date::AS3getSeconds(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : SecFromTime(LocalTime());
}

void Date::AS3getMilliseconds(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : MsFromTime(LocalTime());
}

void Date::AS3getTimezoneOffset(double &result) {
    if (NumberUtil::IsNaN(TimeValue))
        result = TimeValue;
    else
        result = (TimeValue - LocalTime()) / MsPerMinute;
}

void Date::AS3getTime(double &result) {
    result = TimeValue;
}

void Date::AS3setFullYear(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyDateArgs(arValue, auiValue, aValueconstconst, Date_Year, static_cast<double>(GetLocalTZA()));
}

void Date::AS3setMonth(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyDateArgs(arValue, auiValue, aValueconstconst, Date_Month, static_cast<double>(GetLocalTZA()));
}

void Date::AS3setDate(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyDateArgs(arValue, auiValue, aValueconstconst, Date_Day, static_cast<double>(GetLocalTZA()));
}

void Date::AS3setHours(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyTimeArgs(arValue, auiValue, aValueconstconst, Time_Hour, static_cast<double>(GetLocalTZA()));
}

void Date::AS3setMinutes(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyTimeArgs(arValue, auiValue, aValueconstconst, Time_Minute, static_cast<double>(GetLocalTZA()));
}

void Date::AS3setSeconds(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyTimeArgs(arValue, auiValue, aValueconstconst, Time_Second, static_cast<double>(GetLocalTZA()));
}

void Date::AS3setMilliseconds(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyTimeArgs(arValue, auiValue, aValueconstconst, Time_Ms, static_cast<double>(GetLocalTZA()));
}

void Date::AS3setUTCFullYear(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyDateArgs(arValue, auiValue, aValueconstconst, Date_Year, 0.0);
}

void Date::AS3setUTCMonth(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyDateArgs(arValue, auiValue, aValueconstconst, Date_Month, 0.0);
}

void Date::AS3setUTCDate(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyDateArgs(arValue, auiValue, aValueconstconst, Date_Day, 0.0);
}

void Date::AS3setUTCHours(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyTimeArgs(arValue, auiValue, aValueconstconst, Time_Hour, 0.0);
}

void Date::AS3setUTCMinutes(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyTimeArgs(arValue, auiValue, aValueconstconst, Time_Minute, 0.0);
}

void Date::AS3setUTCSeconds(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyTimeArgs(arValue, auiValue, aValueconstconst, Time_Second, 0.0);
}

void Date::AS3setUTCMilliseconds(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyTimeArgs(arValue, auiValue, aValueconstconst, Time_Ms, 0.0);
}

void Date::fullYearGet(double &result) {
    AS3getFullYear(result);
}

void Date::fullYearSet(const Value &result, double value) {
    applyDateArg(Date_Year, value, static_cast<double>(GetLocalTZA()));
}

void Date::monthGet(double &result) {
    AS3getMonth(result);
}

void Date::monthSet(const Value &result, double value) {
    applyDateArg(Date_Month, value, static_cast<double>(GetLocalTZA()));
}

void Date::dateGet(double &result) {
    AS3getDate(result);
}

void Date::dateSet(const Value &result, double value) {
    applyDateArg(Date_Day, value, static_cast<double>(GetLocalTZA()));
}

void Date::hoursGet(double &result) {
    AS3getHours(result);
}

void Date::hoursSet(const Value &result, double value) {
    applyTimeArg(Time_Hour, value, static_cast<double>(GetLocalTZA()));
}

void Date::minutesGet(double &result) {
    AS3getMinutes(result);
}

void Date::minutesSet(const Value &result, double value) {
    applyTimeArg(Time_Minute, value, static_cast<double>(GetLocalTZA()));
}

void Date::secondsGet(double &result) {
    AS3getSeconds(result);
}

void Date::secondsSet(const Value &result, double value) {
    applyTimeArg(Time_Second, value, static_cast<double>(GetLocalTZA()));
}

void Date::millisecondsGet(double &result) {
    AS3getMilliseconds(result);
}

void Date::millisecondsSet(const Value &result, double value) {
    applyTimeArg(Time_Ms, value, static_cast<double>(GetLocalTZA()));
}

void Date::fullYearUTCGet(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : YearFromTime(TimeValue);
}

void Date::fullYearUTCSet(const Value &result, double value) {
    applyDateArg(Date_Year, value, 0.0);
}

void Date::monthUTCGet(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : MonthFromTime(TimeValue);
}

void Date::monthUTCSet(const Value &result, double value) {
    applyDateArg(Date_Month, value, 0.0);
}

void Date::dateUTCGet(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : DateFromTime(TimeValue);
}

void Date::dateUTCSet(const Value &result, double value) {
    applyDateArg(Date_Day, value, 0.0);
}

void Date::hoursUTCGet(double &result) {
    AS3getUTCHours(result);
}

void Date::hoursUTCSet(const Value &result, double value) {
    applyTimeArg(Time_Hour, value, 0.0);
}

void Date::minutesUTCGet(double &result) {
    AS3getUTCMinutes(result);
}

void Date::minutesUTCSet(const Value &result, double value) {
    applyTimeArg(Time_Minute, value, 0.0);
}

void Date::secondsUTCGet(double &result) {
    AS3getUTCSeconds(result);
}

void Date::secondsUTCSet(const Value &result, double value) {
    applyTimeArg(Time_Second, value, 0.0);
}

void Date::millisecondsUTCGet(double &result) {
    result = NumberUtil::IsNaN(TimeValue) ? TimeValue : MsFromTime(TimeValue);
}

void Date::millisecondsUTCSet(const Value &result, double value) {
    applyTimeArg(Time_Ms, value, 0.0);
}

void Date::timeGet(double &result) {
    result = TimeValue;
}

void Date::timeSet(const Value &result, double value) {
    TimeValue = TimeClip(value);
    UseDST = false;
}

void Date::timezoneOffsetGet(double &result) {
    AS3getTimezoneOffset(result);
}

void Date::dayGet(double &result) {
    AS3getDay(result);
}

void Date::dayUTCGet(double &result) {
    AS3getUTCDay(result);
}

int Date::WeekDay(double time) {
    int result = static_cast<int>(::fmod(::floor(time / MsPerDay) + 4.0, 7.0));
    if (result < 0)
        result += 7;
    return result;
}

bool Date::IsLeapYear(int year) {
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

double Date::DayFromYear(double adValue) {
    return floor((adValue - 1969.0) * 0.25) + (adValue - 1970.0) * 365.0 - floor((adValue - 1901.0) / 100.0) + floor((adValue - 1601.0) / 400.0);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

double Scaleform::GFx::AS3::Instances::fl::Date::YearFromTime(double time) {
    int hi = static_cast<int>(floor(time / 3.1536e+10)) + 1970;
    int lo = static_cast<int>(floor(time / 3.16224e+10)) + 1970;
    if (hi < lo) {
        int t = hi;
        hi = lo;
        lo = t;
    }
    while (hi > lo) {
        int mid = (lo + hi) / 2;
        if ((365.0 * (mid - 1970.0) + floor((mid - 1969.0) / 4.0) - floor((mid - 1901.0) / 100.0)) * 86400000.0 + floor((mid - 1601.0) / 400.0) * 86400000.0 > time) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
            if ((365.0 * (lo - 1970.0) + floor((lo - 1969.0) / 4.0) - floor((lo - 1901.0) / 100.0)) * 86400000.0 + floor((lo - 1601.0) / 400.0) * 86400000.0 > time) {
                --lo;
                break;
            }
        }
    }
    return lo;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

int Date::MonthFromTime(double adValue) {
    double dYearFromTime = YearFromTime(adValue);
    return MonthFromYearDay(static_cast<int>(dYearFromTime),
        static_cast<int>(floor(adValue / 86400000.0) - (floor((dYearFromTime - 1969.0) * 0.25) + (dYearFromTime - 1970.0) * 365.0 - floor((dYearFromTime - 1901.0) / 100.0) + floor((dYearFromTime - 1601.0) / 400.0))));
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

int Scaleform::GFx::AS3::Instances::fl::Date::DateFromTime(double time) {
    double year = YearFromTime(time);
    double day = floor(time / 86400000.0);
    double dayFromYear = 365.0 * (year - 1970.0) + floor((year - 1969.0) * 0.25) - floor((year - 1901.0) / 100.0) + floor((year - 1601.0) / 400.0);
    int dayInYear = static_cast<int>(day - dayFromYear);
    int y = static_cast<int>(year);
    int leap = IsLeapYear(y);
    int month = MonthFromYearDay(y, dayInYear);
    ++dayInYear;
    if (month > 0)
        dayInYear -= Months[(leap != 0) - 1][month + 11];
    return dayInYear;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

double toInt(double value) {
    return value > 0.0 ? ::floor(value) : -::floor(-value);
}

double Date::TimeClip(double time) {
    if (NumberUtil::IsNaNOrInfinity(time) || ::fabs(time) > 8.64e15)
        return NumberUtil::NaN();
    return time > 0.0 ? ::floor(time) : ::ceil(time);
}

double Date::HourFromTime(double time) {
    return PositiveModulo(::floor(time / MsPerHour), 24.0);
}

double Date::MinFromTime(double time) {
    return PositiveModulo(::floor(time / MsPerMinute), 60.0);
}

double Date::SecFromTime(double time) {
    return PositiveModulo(::floor(time / MsPerSecond), 60.0);
}

double Date::MsFromTime(double time) {
    return PositiveModulo(time, MsPerSecond);
}

int Date::GetLocalTZA() const {
    if (UseDST)
        return LocalTZA;

    TIME_ZONE_INFORMATION info;
    const DWORD id = ::GetTimeZoneInformation(&info);
    long bias = info.Bias;
    if (id == TIME_ZONE_ID_STANDARD)
        bias += info.StandardBias;
    else if (id == TIME_ZONE_ID_DAYLIGHT)
        bias += info.DaylightBias;
    return bias * -60000;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

Scaleform::GFx::AS3::Instances::fl::Date::Parser::StringType Scaleform::GFx::AS3::Instances::fl::Date::Parser::interpretDateString(const char *str, __int64 length, int *index) {
    if (length == 2) {
        if (str[1] == 'M') {
            if (*str == 'A')
                return String_AM;
            if (*str == 'P')
                return String_PM;
        }
    }
    if (length != 3)
        return String_Invalid;
    if (!memcmp(str, "GMT", 3))
        return String_GMT;
    if (!memcmp(str, "UTC", 3))
        return String_UTC;
    int i;
    for (i = 0; i < 7; ++i) {
        if (!memcmp(str, DayNames[i], 3)) {
            *index = i;
            return String_WeekDay;
        }
    }
    for (i = 0; i < 12; ++i) {
        if (!memcmp(str, MonthNames[i], 3)) {
            *index = i;
            return String_Month;
        }
    }
    return String_Invalid;
}

double Scaleform::GFx::AS3::Instances::fl::Date::Parser::MakeDate(int localTZA) const {
    if (!Valid)
        return GFx::NumberUtil::NaN();
    int tza = localTZA;
    if (HasTZA)
        tza = TZA;
    double time = MakeTime(Hour, Minute, Sec, 0.0);
    double day = MakeDay(Year, Month, Day);
    double t = day * 86400000.0 + time - tza;
    unsigned __int64 bits;
    memcpy(&bits, &t, 8);
    if ((bits & 0x7FF0000000000000) == 0x7ff0000000000000 || fabs(t) > 8.64e+15)
        return GFx::NumberUtil::NaN();
    if (t > 0.0)
        return floor(t);
    return ceil(t);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::GetCurrentTimeValue(double *time, int *tza) {
    struct __timeb64 now;
    ::_ftime64(&now);
    TIME_ZONE_INFORMATION info;
    ::GetTimeZoneInformation(&info);
    *tza = info.Bias * -60000;
    *time = now.time * 1000.0 + now.millitm;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *Date::tit[90] = {
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
};

const ThunkInfo Date::ti[74] = {
    {TFunc_Instances_Date_AS3valueOf::Func, &Date::tit[0], "valueOf", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3setTime::Func, &Date::tit[1], "setTime", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {TFunc_Instances_Date_AS3toString::Func, &Date::tit[3], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3toDateString::Func, &Date::tit[4], "toDateString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3toTimeString::Func, &Date::tit[5], "toTimeString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3toLocaleString::Func, &Date::tit[6], "toLocaleString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3toLocaleDateString::Func, &Date::tit[7], "toLocaleDateString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_Date_AS3toLocaleTimeString::Func, &Date::tit[8], "toLocaleTimeString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_Date_AS3toUTCString::Func, &Date::tit[9], "toUTCString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getUTCFullYear::Func, &Date::tit[10], "getUTCFullYear", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getUTCMonth::Func, &Date::tit[11], "getUTCMonth", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getUTCDate::Func, &Date::tit[12], "getUTCDate", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getUTCDay::Func, &Date::tit[13], "getUTCDay", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getUTCHours::Func, &Date::tit[14], "getUTCHours", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getUTCMinutes::Func, &Date::tit[15], "getUTCMinutes", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getUTCSeconds::Func, &Date::tit[16], "getUTCSeconds", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getUTCMilliseconds::Func, &Date::tit[17], "getUTCMilliseconds", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_Date_AS3getFullYear::Func, &Date::tit[18], "getFullYear", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getMonth::Func, &Date::tit[19], "getMonth", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getDate::Func, &Date::tit[20], "getDate", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getDay::Func, &Date::tit[21], "getDay", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getHours::Func, &Date::tit[22], "getHours", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getMinutes::Func, &Date::tit[23], "getMinutes", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getSeconds::Func, &Date::tit[24], "getSeconds", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getMilliseconds::Func, &Date::tit[25], "getMilliseconds", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3getTimezoneOffset::Func, &Date::tit[26], "getTimezoneOffset", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_Date_AS3getTime::Func, &Date::tit[27], "getTime", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_AS3setFullYear::Func, &Date::tit[28], "setFullYear", NS_AS3, Abc::NS_Public, CT_Method, 0, 3, 1, 0, NULL},
    {TFunc_Instances_Date_AS3setMonth::Func, &Date::tit[29], "setMonth", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 0, NULL},
    {TFunc_Instances_Date_AS3setDate::Func, &Date::tit[30], "setDate", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 1, 0, NULL},
    {TFunc_Instances_Date_AS3setHours::Func, &Date::tit[31], "setHours", NS_AS3, Abc::NS_Public, CT_Method, 0, 4, 1, 0, NULL},
    {TFunc_Instances_Date_AS3setMinutes::Func, &Date::tit[32], "setMinutes", NS_AS3, Abc::NS_Public, CT_Method, 0, 3, 1, 0, NULL},
    {TFunc_Instances_Date_AS3setSeconds::Func, &Date::tit[33], "setSeconds", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 0, NULL},
    {TFunc_Instances_Date_AS3setMilliseconds::Func, &Date::tit[34], "setMilliseconds", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 1, 0, NULL},
    {TFunc_Instances_Date_AS3setUTCFullYear::Func, &Date::tit[35], "setUTCFullYear", NS_AS3, Abc::NS_Public, CT_Method, 0, 3, 1, 0, NULL},
    {TFunc_Instances_Date_AS3setUTCMonth::Func, &Date::tit[36], "setUTCMonth", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 0, NULL},
    {TFunc_Instances_Date_AS3setUTCDate::Func, &Date::tit[37], "setUTCDate", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 1, 0, NULL},
    {TFunc_Instances_Date_AS3setUTCHours::Func, &Date::tit[38], "setUTCHours", NS_AS3, Abc::NS_Public, CT_Method, 0, 4, 1, 0, NULL},
    {TFunc_Instances_Date_AS3setUTCMinutes::Func, &Date::tit[39], "setUTCMinutes", NS_AS3, Abc::NS_Public, CT_Method, 0, 3, 1, 0, NULL},
    {TFunc_Instances_Date_AS3setUTCSeconds::Func, &Date::tit[40], "setUTCSeconds", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 0, NULL},
    {TFunc_Instances_Date_AS3setUTCMilliseconds::Func, &Date::tit[41], "setUTCMilliseconds", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 1,
     0, NULL},
    {TFunc_Instances_Date_fullYearGet::Func, &Date::tit[42], "fullYear", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_fullYearSet::Func, &Date::tit[43], "fullYear", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_monthGet::Func, &Date::tit[45], "month", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_monthSet::Func, &Date::tit[46], "month", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_dateGet::Func, &Date::tit[48], "date", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_dateSet::Func, &Date::tit[49], "date", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_hoursGet::Func, &Date::tit[51], "hours", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_hoursSet::Func, &Date::tit[52], "hours", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_minutesGet::Func, &Date::tit[54], "minutes", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_minutesSet::Func, &Date::tit[55], "minutes", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_secondsGet::Func, &Date::tit[57], "seconds", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_secondsSet::Func, &Date::tit[58], "seconds", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_millisecondsGet::Func, &Date::tit[60], "milliseconds", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_millisecondsSet::Func, &Date::tit[61], "milliseconds", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_fullYearUTCGet::Func, &Date::tit[63], "fullYearUTC", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_fullYearUTCSet::Func, &Date::tit[64], "fullYearUTC", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_monthUTCGet::Func, &Date::tit[66], "monthUTC", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_monthUTCSet::Func, &Date::tit[67], "monthUTC", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_dateUTCGet::Func, &Date::tit[69], "dateUTC", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_dateUTCSet::Func, &Date::tit[70], "dateUTC", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_hoursUTCGet::Func, &Date::tit[72], "hoursUTC", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_hoursUTCSet::Func, &Date::tit[73], "hoursUTC", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_minutesUTCGet::Func, &Date::tit[75], "minutesUTC", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_minutesUTCSet::Func, &Date::tit[76], "minutesUTC", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_secondsUTCGet::Func, &Date::tit[78], "secondsUTC", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_secondsUTCSet::Func, &Date::tit[79], "secondsUTC", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_millisecondsUTCGet::Func, &Date::tit[81], "millisecondsUTC", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_millisecondsUTCSet::Func, &Date::tit[82], "millisecondsUTC", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_timeGet::Func, &Date::tit[84], "time", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_timeSet::Func, &Date::tit[85], "time", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Date_timezoneOffsetGet::Func, &Date::tit[87], "timezoneOffset", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_dayGet::Func, &Date::tit[88], "day", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Date_dayUTCGet::Func, &Date::tit[89], "dayUTC", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
};

Date::Date(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_Date);
}

void Date::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Date &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Date::Date(ClassTraits::Traits &t) : Class(t) {}

void Date::parse(double &result, const Value &value) {
    ASString str = GetStringManager().CreateEmptyString();
    if (value.Convert2String(str)) {
        Instances::fl::Date::Parser parser(str.ToCStr());
        result = parser.MakeDate(0);
    }
}

void Date::UTC(Value &result, unsigned argc, const Value *const argv) {
    const double time = Instances::fl::Date::decodeUTCArgs(argc, argv, 0.0);
    result.SetNumber(time);
}

void Date::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    double time;
    int tza;
    char buffer[128];
    Instances::fl::Date::GetCurrentTimeValue(&time, &tza);
    const UPInt length = Instances::fl::Date::formatDateTimeString(buffer, sizeof(buffer), time, tza, true, true, false);
    result.Assign(GetStringManager().CreateString(buffer, length));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Classes::fl::Date, Classes::fl::Date::mid_parse, double, const Value &> TFunc_Classes_Date_parse;
typedef ThunkFunc2<Classes::fl::Date, Classes::fl::Date::mid_UTC, Value, unsigned int, const Value *> TFunc_Classes_Date_UTC;

template <> const TFunc_Classes_Date_parse::TMethod TFunc_Classes_Date_parse::Method = &Classes::fl::Date::parse;
template <> const TFunc_Classes_Date_UTC::TMethod TFunc_Classes_Date_UTC::Method = &Classes::fl::Date::UTC;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

const TypeInfo *Date::tit[10] = {
    &AS3::fl::NumberTI, NULL,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
};

const Abc::ConstValue Date::dva[6] = {
    {Abc::CONSTANT_Double, 3}, {Abc::CONSTANT_Double, 0}, {Abc::CONSTANT_Double, 0}, {Abc::CONSTANT_Double, 0}, {Abc::CONSTANT_Double, 0},
    {Abc::CONSTANT_Undefined, 0},
};

const ThunkInfo Date::ti[2] = {
    {TFunc_Classes_Date_parse::Func, &Date::tit[0], "parse", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Date_UTC::Func, &Date::tit[2], "UTC", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 6, &Date::dva[0]},
};

Date::Date(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_Date);
}

Pickable<Traits> Date::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Date(vm, AS3::fl::DateCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::DateCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo DateTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject | TypeInfo::Final,
    sizeof(ClassTraits::fl::Date::InstanceType),
    2, 0, 74, 0,
    "Date", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo DateCI = {
    &DateTI,
    ClassTraits::fl::Date::MakeClassTraits,
    ClassTraits::fl::Date::ti,
    NULL,
    InstanceTraits::fl::Date::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Math::Math(ClassTraits::Traits &t) :
    Class(t), LN10(2.302585092994046), E(2.718281828459045), LN2(0.6931471805599453), LOG10E(0.4342944819032518),
    LOG2E(1.4426950408889634), PI(3.141592653589793), SQRT1_2(0.7071067811865476), SQRT2(1.4142135623730951) {
}

void Math::abs(double &result, double x) {
    if (NumberUtil::IsNEGATIVE_ZERO(x))
        result = 0.0;
    else
        result = ::fabs(x);
}

void Math::acos(double &result, double x) {
    result = ::acos(x);
}

void Math::asin(double &result, double x) {
    result = ::asin(x);
}

void Math::atan(double &result, double x) {
    result = ::atan(x);
}

void Math::atan2(double &result, double y, double x) {
    if (NumberUtil::IsPOSITIVE_INFINITY(y)) {
        if (NumberUtil::IsPOSITIVE_INFINITY(x))
            result = PI * 0.25;
        else if (NumberUtil::IsNEGATIVE_INFINITY(x))
            result = PI * 0.75;
        else
            result = PI * 0.5;
    } else if (NumberUtil::IsNEGATIVE_INFINITY(y)) {
        if (NumberUtil::IsPOSITIVE_INFINITY(x))
            result = PI * -0.25;
        else if (NumberUtil::IsNEGATIVE_INFINITY(x))
            result = PI * -0.75;
        else
            result = PI * -0.5;
    } else {
        result = ::atan2(y, x);
    }
}

void Math::ceil(double &result, double x) {
    result = ::ceil(x);
}

void Math::cos(double &result, double x) {
    result = ::cos(x);
}

void Math::exp(double &result, double x) {
    result = ::exp(x);
}

void Math::floor(double &result, double x) {
    result = ::floor(x);
}

void Math::log(double &result, double x) {
    result = ::log(x);
}

void Math::round(double &result, double x) {
    if (NumberUtil::IsNaNOrInfinity(x))
        result = x;
    else
        result = ::floor(x + 0.5);
}

void Math::sin(double &result, double x) {
    result = ::sin(x);
}

void Math::sqrt(double &result, double x) {
    result = ::sqrt(x);
}

void Math::tan(double &result, double x) {
    result = ::tan(x);
}

void Math::pow(double &result, double base, double exponent) {
    if (exponent == 0.0)
        result = 1.0;
    else if ((base == 1.0 || base == -1.0) && NumberUtil::IsNaNOrInfinity(exponent))
        result = NumberUtil::NaN();
    else
        result = ::pow(base, exponent);
}

void Math::max(Value &result, unsigned argc, const Value *const argv) {
    if (argc > 0) {
        result.Assign(argv[0]);
        for (unsigned i = 1; i < argc; ++i) {
            Boolean3 less;
            if (!AbstractLessThan(less, argv[i], result))
                return;

            switch (less) {
            case undefined3:
                result.SetNumber(NumberUtil::NaN());
                return;
            case false3:
                result.Assign(argv[i]);
                break;
            default:
                break;
            }
        }
        result.ToNumberValue();
    } else {
        result.SetNumber(NumberUtil::NEGATIVE_INFINITY());
    }
}

void Math::min(Value &result, unsigned argc, const Value *const argv) {
    if (argc > 0) {
        result.Assign(argv[0]);
        for (unsigned i = 1; i < argc; ++i) {
            Boolean3 less;
            if (!AbstractLessThan(less, result, argv[i]))
                return;

            switch (less) {
            case undefined3:
                result.SetNumber(NumberUtil::NaN());
                return;
            case false3:
                result.Assign(argv[i]);
                break;
            default:
                break;
            }
        }
        result.ToNumberValue();
    } else {
        result.SetNumber(NumberUtil::POSITIVE_INFINITY());
    }
}

void Math::random(double &result) {
    result = Alg::Random::NextRandom() / 4294967295.0;
}

void Math::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    GetVM().ThrowTypeError(VM::Error(VM::eMathNotFunctionError, GetVM()));
}

void Math::Construct(Value &result, unsigned argc, const Value *argv, bool extCall) {
    GetVM().ThrowTypeError(VM::Error(VM::eMathNotConstructorError, GetVM()));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Classes::fl::Math, Classes::fl::Math::mid_abs, double, double> TFunc_Classes_Math_abs;
typedef ThunkFunc1<Classes::fl::Math, Classes::fl::Math::mid_acos, double, double> TFunc_Classes_Math_acos;
typedef ThunkFunc1<Classes::fl::Math, Classes::fl::Math::mid_asin, double, double> TFunc_Classes_Math_asin;
typedef ThunkFunc1<Classes::fl::Math, Classes::fl::Math::mid_atan, double, double> TFunc_Classes_Math_atan;
typedef ThunkFunc2<Classes::fl::Math, Classes::fl::Math::mid_atan2, double, double, double> TFunc_Classes_Math_atan2;
typedef ThunkFunc1<Classes::fl::Math, Classes::fl::Math::mid_ceil, double, double> TFunc_Classes_Math_ceil;
typedef ThunkFunc1<Classes::fl::Math, Classes::fl::Math::mid_cos, double, double> TFunc_Classes_Math_cos;
typedef ThunkFunc1<Classes::fl::Math, Classes::fl::Math::mid_exp, double, double> TFunc_Classes_Math_exp;
typedef ThunkFunc1<Classes::fl::Math, Classes::fl::Math::mid_floor, double, double> TFunc_Classes_Math_floor;
typedef ThunkFunc1<Classes::fl::Math, Classes::fl::Math::mid_log, double, double> TFunc_Classes_Math_log;
typedef ThunkFunc1<Classes::fl::Math, Classes::fl::Math::mid_round, double, double> TFunc_Classes_Math_round;
typedef ThunkFunc1<Classes::fl::Math, Classes::fl::Math::mid_sin, double, double> TFunc_Classes_Math_sin;
typedef ThunkFunc1<Classes::fl::Math, Classes::fl::Math::mid_sqrt, double, double> TFunc_Classes_Math_sqrt;
typedef ThunkFunc1<Classes::fl::Math, Classes::fl::Math::mid_tan, double, double> TFunc_Classes_Math_tan;
typedef ThunkFunc2<Classes::fl::Math, Classes::fl::Math::mid_pow, double, double, double> TFunc_Classes_Math_pow;
typedef ThunkFunc2<Classes::fl::Math, Classes::fl::Math::mid_max, Value, unsigned int, const Value *> TFunc_Classes_Math_max;
typedef ThunkFunc2<Classes::fl::Math, Classes::fl::Math::mid_min, Value, unsigned int, const Value *> TFunc_Classes_Math_min;
typedef ThunkFunc0<Classes::fl::Math, Classes::fl::Math::mid_random, double> TFunc_Classes_Math_random;

template <> const TFunc_Classes_Math_abs::TMethod TFunc_Classes_Math_abs::Method = &Classes::fl::Math::abs;
template <> const TFunc_Classes_Math_acos::TMethod TFunc_Classes_Math_acos::Method = &Classes::fl::Math::acos;
template <> const TFunc_Classes_Math_asin::TMethod TFunc_Classes_Math_asin::Method = &Classes::fl::Math::asin;
template <> const TFunc_Classes_Math_atan::TMethod TFunc_Classes_Math_atan::Method = &Classes::fl::Math::atan;
template <> const TFunc_Classes_Math_atan2::TMethod TFunc_Classes_Math_atan2::Method = &Classes::fl::Math::atan2;
template <> const TFunc_Classes_Math_ceil::TMethod TFunc_Classes_Math_ceil::Method = &Classes::fl::Math::ceil;
template <> const TFunc_Classes_Math_cos::TMethod TFunc_Classes_Math_cos::Method = &Classes::fl::Math::cos;
template <> const TFunc_Classes_Math_exp::TMethod TFunc_Classes_Math_exp::Method = &Classes::fl::Math::exp;
template <> const TFunc_Classes_Math_floor::TMethod TFunc_Classes_Math_floor::Method = &Classes::fl::Math::floor;
template <> const TFunc_Classes_Math_log::TMethod TFunc_Classes_Math_log::Method = &Classes::fl::Math::log;
template <> const TFunc_Classes_Math_round::TMethod TFunc_Classes_Math_round::Method = &Classes::fl::Math::round;
template <> const TFunc_Classes_Math_sin::TMethod TFunc_Classes_Math_sin::Method = &Classes::fl::Math::sin;
template <> const TFunc_Classes_Math_sqrt::TMethod TFunc_Classes_Math_sqrt::Method = &Classes::fl::Math::sqrt;
template <> const TFunc_Classes_Math_tan::TMethod TFunc_Classes_Math_tan::Method = &Classes::fl::Math::tan;
template <> const TFunc_Classes_Math_pow::TMethod TFunc_Classes_Math_pow::Method = &Classes::fl::Math::pow;
template <> const TFunc_Classes_Math_max::TMethod TFunc_Classes_Math_max::Method = &Classes::fl::Math::max;
template <> const TFunc_Classes_Math_min::TMethod TFunc_Classes_Math_min::Method = &Classes::fl::Math::min;
template <> const TFunc_Classes_Math_random::TMethod TFunc_Classes_Math_random::Method = &Classes::fl::Math::random;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

const TypeInfo *Math::tit[39] = {
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
};

const Abc::ConstValue Math::dva[6] = {
    {Abc::CONSTANT_Double, 5}, {Abc::CONSTANT_Double, 5}, {Abc::CONSTANT_Undefined, 0}, {Abc::CONSTANT_Double, 6},
    {Abc::CONSTANT_Double, 6}, {Abc::CONSTANT_Undefined, 0},
};

const ThunkInfo Math::ti[18] = {
    {TFunc_Classes_Math_abs::Func, &Math::tit[0], "abs", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Math_acos::Func, &Math::tit[2], "acos", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Math_asin::Func, &Math::tit[4], "asin", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Math_atan::Func, &Math::tit[6], "atan", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Math_atan2::Func, &Math::tit[8], "atan2", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_Math_ceil::Func, &Math::tit[11], "ceil", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Math_cos::Func, &Math::tit[13], "cos", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Math_exp::Func, &Math::tit[15], "exp", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Math_floor::Func, &Math::tit[17], "floor", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Math_log::Func, &Math::tit[19], "log", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Math_round::Func, &Math::tit[21], "round", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Math_sin::Func, &Math::tit[23], "sin", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Math_sqrt::Func, &Math::tit[25], "sqrt", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Math_tan::Func, &Math::tit[27], "tan", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Classes_Math_pow::Func, &Math::tit[29], "pow", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_Math_max::Func, &Math::tit[32], "max", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 3, &Math::dva[0]},
    {TFunc_Classes_Math_min::Func, &Math::tit[35], "min", NULL, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 3, &Math::dva[3]},
    {TFunc_Classes_Math_random::Func, &Math::tit[38], "random", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

const MemberInfo Math::mi[8] = {
    {"LN10", NULL, offsetof(Classes::fl::Math, LN10), Abc::NS_Public, SlotInfo::BT_Number, 1},
    {"E", NULL, offsetof(Classes::fl::Math, E), Abc::NS_Public, SlotInfo::BT_Number, 1},
    {"LN2", NULL, offsetof(Classes::fl::Math, LN2), Abc::NS_Public, SlotInfo::BT_Number, 1},
    {"LOG10E", NULL, offsetof(Classes::fl::Math, LOG10E), Abc::NS_Public, SlotInfo::BT_Number, 1},
    {"LOG2E", NULL, offsetof(Classes::fl::Math, LOG2E), Abc::NS_Public, SlotInfo::BT_Number, 1},
    {"PI", NULL, offsetof(Classes::fl::Math, PI), Abc::NS_Public, SlotInfo::BT_Number, 1},
    {"SQRT1_2", NULL, offsetof(Classes::fl::Math, SQRT1_2), Abc::NS_Public, SlotInfo::BT_Number, 1},
    {"SQRT2", NULL, offsetof(Classes::fl::Math, SQRT2), Abc::NS_Public, SlotInfo::BT_Number, 1},
};

Math::Math(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Math::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Math(vm, AS3::fl::MathCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::MathCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo MathTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl::Math::InstanceType),
    18, 8, 0, 0,
    "Math", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo MathCI = {
    &MathTI,
    ClassTraits::fl::Math::MakeClassTraits,
    ClassTraits::fl::Math::ti,
    ClassTraits::fl::Math::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

int Scaleform::GFx::AS3::Impl::CompareAsString::Compare(const Scaleform::GFx::ASString &a, const Scaleform::GFx::ASString &b) const {
    if (UseLocale) {
        if (Desc)
            return b.LocaleCompare_CaseCheck(a, !CaseInsensitive);
        return a.LocaleCompare_CaseCheck(b, !CaseInsensitive);
    }
    int iValue;
    if (CaseInsensitive)
        iValue = String::CompareNoCase(a.ToCStr(), b.ToCStr());
    else
        iValue = strcmp(a.ToCStr(), b.ToCStr());
    return Desc ? -iValue : iValue;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

int CompareValuePtr::Compare(const Value &l, const Value &r) const {
    Value result;
    const Value argv[2] = { l, r };

    GetVM().ExecuteUnsafe(Func, Value::GetUndefined(), result, 2, argv);

    if (GetVM().IsException())
        return 0;

    double num;
    if (!result.Convert2Number(num))
        return 0;

    if (NumberUtil::IsNEGATIVE_INFINITY(num))
        return -1;
    else if (NumberUtil::IsPOSITIVE_INFINITY(num))
        return 1;
    else if (NumberUtil::IsNEGATIVE_ZERO(num))
        return -1;
    else if (NumberUtil::IsPOSITIVE_ZERO(num))
        return 1;

    return num == 0 ? 0 : (num < 0 ? -1 : 1);
}

double CompareOn::Compare(const Value &l, const Value &r) const {
    double result = 0;

    const UPInt size = Fields.GetSize();
    for (UPInt i = 0; i < size && result == 0; ++i) {
        const Multiname prop_name(GetVM().GetPublicNamespace(), Fields[i]);
        PropRef l_prop;
        PropRef r_prop;

        FindObjProperty(l_prop, GetVM(), l, prop_name, FindGet);
        FindObjProperty(r_prop, GetVM(), r, prop_name, FindGet);

        if (l_prop && r_prop) {
            Value l_value;
            Value r_value;

            if (!l_prop.GetSlotValueUnsafe(GetVM(), l_value, SlotInfo::valGet) || !r_prop.GetSlotValueUnsafe(GetVM(), r_value, SlotInfo::valGet))
                return result;

            const UInt32 flags = Flags[i];
            const bool descending = (flags & Instances::fl::Array::SortFlags_Descending) ? true : false;

            if (flags & Instances::fl::Array::SortFlags_Numeric) {
                Value::Number l_num = 0;
                Value::Number r_num = 0;

                if (!l_value.Convert2Number(l_num) || !r_value.Convert2Number(r_num))
                    return result;

                result = l_num - r_num;
            } else {
                ASString l_str = GetVM().GetStringManager().CreateEmptyString();
                ASString r_str = l_str;

                if (!l_value.Convert2String(l_str) || !r_value.Convert2String(r_str))
                    return result;

                const bool case_sensitive = (flags & Instances::fl::Array::SortFlags_CaseInsensitive) == 0;
                if (flags & Instances::fl::Array::SortFlags_Locale)
                    result = l_str.LocaleCompare_CaseCheck(r_str, case_sensitive);
                else if (case_sensitive)
                    result = strcmp(l_str.ToCStr(), r_str.ToCStr());
                else
                    result = String::CompareNoCase(l_str.ToCStr(), r_str.ToCStr());
            }

            if (descending)
                result = -result;
        }
    }

    return result;
}

SparseArray::SparseArray(MemoryHeap *heap) : Length(0), ValueHLowInd(0), ValueHHighInd(0), ValueA(heap), ValueH(heap) {
}

void SparseArray::MoveHashRight(UPInt start_ind, UPInt size) {
    Value v;

    for (UPInt i = ValueHHighInd + 1; i > start_ind; --i) {
        const UPInt ind = i - 1;

        if (ValueH.Get(ind, &v)) {
            ValueH.Remove(ind);
            ValueH.Set(ind + size, v);
        }
    }
}

void SparseArray::CutHash(UPInt pos, UPInt num, SparseArray *array) {
    if (num == 0)
        return;

    const UPInt low_ind = Alg::Max(pos, ValueHLowInd);
    const UPInt high_ind = Alg::Min(pos + num - 1, ValueHHighInd);

    Value v;

    for (UPInt i = low_ind; i <= ValueHHighInd; ++i) {
        if (ValueH.Get(i, &v)) {
            ValueH.Remove(i);

            if (i > high_ind) {
                if (!v.IsUndefined())
                    ValueH.Set(i - num, v);
            } else if (array)
                array->PushBack(v);
        }
    }

    ValueHLowInd = Alg::Min(ValueHLowInd, low_ind);
    ValueHLowInd = ValueHLowInd > num ? ValueHLowInd - num : 0;

    ValueHHighInd = Alg::Max(ValueHHighInd, high_ind);
    ValueHHighInd = ValueHHighInd > num ? ValueHHighInd - num : 0;
}

void SparseArray::RemoveHash(UPInt start_ind, UPInt num) {
    for (unsigned i = 0; i < num; ++i) {
        const UPInt ind = start_ind + i;

        if (ValueH.Get(ind, NULL))
            ValueH.Remove(ind);
    }
}

void SparseArray::Resize(UPInt new_size) {
    if (new_size == 0) {
        ValueA.Clear();
        ValueH.Clear();
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    } else if (new_size <= ValueA.GetSize() && ValueA.GetSize() > 0) {
        ValueA.Resize(new_size);
        ValueH.Clear();
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    } else if (new_size < ValueHLowInd) {
        ValueH.Clear();
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    } else if (new_size < ValueHHighInd)
        CutHash(new_size, ValueHHighInd - new_size + 1, NULL);

    Length = new_size;
}

void SparseArray::Assign(const SparseArray &other) {
    if (this != &other) {
        Length = other.Length;
        ValueHLowInd = other.ValueHLowInd;
        ValueHHighInd = other.ValueHHighInd;
        ValueH = other.ValueH;
        ValueA = other.ValueA;
    }
}

void SparseArray::PushBack(const Value &v) {
    if (Length == ValueA.GetSize())
        ValueA.PushBack(v);
    else {
        ValueHHighInd = Length;
        ValueH.Set(ValueHHighInd, v);
    }

    ++Length;
}

void SparseArray::AppendN(unsigned __int64 aiValue) {
    Length += aiValue;
}

void SparseArray::Append(const ArrayDH<Value> &other) {
    if (Length == ValueA.GetSize()) {
        ValueA.Append(other);
        Length = ValueA.GetSize();
    } else {
        const UPInt size = other.GetSize();
        for (UPInt i = 0; i < size; ++i) {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, other[i]);
            ++Length;
        }
    }
}

void SparseArray::Append(const ArrayLH<Value> &other, UPInt start_pos, UPInt num) {
    const UPInt size = other.GetSize();
    if (Length == ValueA.GetSize()) {
        for (UPInt i = 0; i < num && i + start_pos < size; ++i)
            ValueA.PushBack(other[i + start_pos]);

        Length = ValueA.GetSize();
    } else {
        for (UPInt i = 0; i < num && i + start_pos < size; ++i) {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, other[i + start_pos]);
            ++Length;
        }
    }
}

void SparseArray::Pick(ValueStack &other, UPInt num) {
    if (num > 0) {
        const UPInt old_size = ValueA.GetSize();
        if (Length == old_size) {
            ValueA.Resize(old_size + num);
            memcpy(&ValueA[old_size], &other.TopN(static_cast<UInt16>(num - 1)), num * sizeof(Value));
            other.ReleaseN(num);
            Length = ValueA.GetSize();
        } else {
            UPInt ind = ValueHHighInd + num;
            for (UPInt i = num; i > 0; --i, --ind) {
                ValueH.Set(ind, other.Top0());
                other.PopBack();
            }

            ValueHHighInd += num;
            Length += num;
        }
    }
}

void SparseArray::Append(const SparseArray &other, UPInt start_pos, UPInt num) {
    const UPInt size = other.GetSize();
    if (Length == ValueA.GetSize()) {
        for (UPInt i = start_pos; i - start_pos < num && i < size; ++i)
            ValueA.PushBack(other.At(i));

        Length = ValueA.GetSize();
    } else {
        for (UPInt i = start_pos; i - start_pos < num && i < size; ++i) {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, other.At(i));
            ++Length;
        }
    }
}

void SparseArray::Append(unsigned num, const Value *argv) {
    if (Length == ValueA.GetSize()) {
        for (unsigned i = 0; i < num; ++i)
            ValueA.PushBack(argv[i]);

        Length = ValueA.GetSize();
    } else {
        for (unsigned i = 0; i < num; ++i) {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, argv[i]);
            ++Length;
        }
    }
}

void SparseArray::Insert(UPInt pos, unsigned num, const Value *argv) {
    if (pos < ValueA.GetSize()) {
        for (unsigned i = 0; i < num; ++i)
            ValueA.InsertAt(pos + i, argv[i]);

        if (ValueHLowInd > 0) {
            MoveHashRight(ValueHLowInd, num);
            ValueHLowInd += num;
            ValueHHighInd += num;
        }
    } else if (pos == ValueA.GetSize()) {
        for (unsigned i = 0; i < num; ++i)
            ValueA.PushBack(argv[i]);

        if (!ValueH.IsEmpty()) {
            MoveHashRight(ValueHLowInd, num);
            ValueHLowInd += num;
            ValueHHighInd += num;
        }
    } else {
        if (pos < ValueHLowInd) {
            MoveHashRight(ValueHLowInd, num);
            ValueHLowInd = pos;
            ValueHHighInd += num;
        } else if (pos <= ValueHHighInd) {
            MoveHashRight(pos, num);
            ValueHHighInd += num;
        } else
            ValueHHighInd = pos + num - 1;

        for (unsigned i = 0; i < num; ++i)
            ValueH.Set(pos + i, argv[i]);
    }

    Length += num;
}

void SparseArray::RemoveMultipleAt(UPInt pos, UPInt num, OP op) {
    if (num == 0)
        return;

    if (pos < ValueA.GetSize()) {
        const UPInt size = ValueA.GetSize();
        const UPInt num_cut = size - pos;

        if (pos + num < size) {
            for (UPInt i = pos + num; i < size; ++i) {
                if (ValueHLowInd == 0)
                    ValueHLowInd = i;

                ValueH.Set(i, ValueA[i]);

                if (ValueHHighInd < i)
                    ValueHHighInd = i;
            }
        }

        ValueA.RemoveMultipleAt(pos, num_cut);
    } else if (!ValueH.IsEmpty() && ValueHLowInd < pos + num && ValueHHighInd >= pos) {
        if (ValueHLowInd >= pos && ValueHHighInd < pos + num) {
            ValueH.Clear();
            ValueHLowInd = 0;
            ValueHHighInd = 0;
        } else {
            RemoveHash(Alg::Max(pos, ValueHLowInd), num);

            if (ValueHHighInd < pos + num)
                ValueHHighInd = GetLeftEqualInd(pos);

            if (ValueHLowInd >= pos)
                ValueHLowInd = GetRightEqualInd(pos + num, ValueHHighInd);
        }
    }

    if (op == opCut && pos + num >= Length)
        Length = pos;
}

UPInt SparseArray::GetLeftEqualInd(UPInt pos) const {
    SPInt ind = pos;
    for (; ind >= 0; --ind) {
        if (ValueH.Get(ind, NULL))
            break;
    }

    return ind;
}

UPInt SparseArray::GetRightEqualInd(UPInt pos, UPInt max_ind) const {
    UPInt ind = pos;
    for (; ind <= max_ind; ++ind) {
        if (ValueH.Get(ind, NULL))
            break;
    }

    return ind;
}

void SparseArray::CutMultipleAt(UPInt pos, UPInt num, SparseArray *other) {
    if (num == 0)
        return;

    if (pos < ValueA.GetSize()) {
        const UPInt n = Alg::Min(num, ValueA.GetSize() - pos);

        if (other) {
            for (UPInt i = pos; i < pos + n; ++i)
                other->PushBack(ValueA[i]);
        }

        ValueA.RemoveMultipleAt(pos, n);
    }

    CutHash(pos, num, other);

    Length = ValueHHighInd > 0 ? ValueHHighInd + 1 : ValueA.GetSize();
}

const Value &SparseArray::At(UPInt ind) const {
    if (ind < ValueA.GetSize())
        return ValueA[ind];
    else if (ind < ValueHLowInd || ind > ValueHHighInd)
        return DefaultValue;

    const Value *v = ValueH.GetAlt(ind);
    if (v)
        return *v;

    return DefaultValue;
}

void SparseArray::Set(UPInt ind, const Value &v) {
    if (ind >= Length)
        Resize(ind + 1);

    if (ind < ValueA.GetSize())
        ValueA[ind] = v;
    else if (ind == ValueA.GetSize()) {
        ValueA.PushBack(v);
        Optimize();
    } else {
        ValueH.Set(ind, v);

        if (ind < ValueHLowInd || ValueH.GetSize() == 1)
            ValueHLowInd = ind;

        if (ind > ValueHHighInd)
            ValueHHighInd = ind;
    }
}

void SparseArray::AdjustValueHLowInd() {
    Value v;

    while (ValueHLowInd <= ValueHHighInd) {
        if (!ValueH.Get(ValueHLowInd, &v)) {
            ++ValueHLowInd;
            continue;
        }

        if (!v.IsUndefined())
            break;

        ValueH.Remove(ValueHLowInd);
        ++ValueHLowInd;
    }
}

void SparseArray::Optimize() {
    Value v;

    while (ValueA.GetSize() == ValueHLowInd && ValueHLowInd <= ValueHHighInd) {
        if (ValueH.Get(ValueHLowInd, &v)) {
            ValueH.Remove(ValueHLowInd);
            ++ValueHLowInd;

            if (v.IsUndefined()) {
                AdjustValueHLowInd();
                break;
            }

            ValueA.PushBack(v);
        } else {
            ++ValueHLowInd;
            AdjustValueHLowInd();
        }
    }

    if (ValueHLowInd > ValueHHighInd) {
        ValueH.Clear();
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    }
}

void SparseArray::Reverse() {
    if (Length == ValueA.GetSize()) {
        for (SPInt i = 0, j = ValueA.GetSize() - 1; i < j; ++i, --j)
            ValueA[i].Swap(ValueA[j]);
    } else {
        unsigned i = 0;
        UPInt j = Length - 1;
        const UPInt size = ValueA.GetSize();

        for (; i < size; ++i, --j) {
            const Value v = ValueA[i];
            Set(i, At(j));
            Set(j, v);
        }

        Value left;
        Value right;
        bool adjust = false;

        while (i < j) {
            if (ValueH.Get(i, &left)) {
                if (ValueH.Get(j, &right)) {
                    ValueH.Set(j, left);
                    ValueH.Set(i, right);
                } else {
                    adjust = true;
                    ValueH.Remove(i);
                    ValueH.Set(j, left);
                }
            } else if (ValueH.Get(j, &right)) {
                adjust = true;
                ValueH.Remove(j);
                ValueH.Set(i, right);
            }

            ++i;
            --j;
        }

        if (adjust) {
            ValueHHighInd = GetLeftEqualInd(ValueHHighInd);
            ValueHLowInd = GetRightEqualInd(0, ValueHHighInd);
        }
    }
}

void SparseArray::ForEachChild_GC(Collector *prcc, GASRefCountBase::GcOp op) const {
    AS3::ForEachChild_GC(prcc, ValueA, op);

    ValueHashDH::ConstIterator it = ValueH.Begin();
    while (!it.IsEnd()) {
        AS3::ForEachChild_GC(prcc, it->Second, op);
        ++it;
    }
}

AbsoluteIndex SparseArray::GetNextArrayIndex(AbsoluteIndex ind) const {
    if (!ind.IsValid()) {
        if (ValueA.GetSize() > 0)
            return AbsoluteIndex(0);
        else if (ValueH.GetSize() > 0)
            return AbsoluteIndex(ValueHLowInd);
    } else {
        if (ind < ValueA.GetSize()) {
            if (ind.Get() == ValueA.GetSize() - 1) {
                if (ValueH.GetSize() > 0)
                    return AbsoluteIndex(ValueHLowInd);
            } else
                return ++ind;
        }

        if (ind.Get() >= ValueHLowInd && ind.Get() <= ValueHHighInd) {
            for (UPInt i = ind.Get() + 1; i <= ValueHHighInd; ++i) {
                if (ValueH.Get(i, NULL))
                    return AbsoluteIndex(i);
            }
        }
    }

    return AbsoluteIndex(-1);
}

void SparseArray::ForEach(ArrayFunc &f) const {
    const UPInt size = ValueA.GetSize();
    for (UInt32 i = 0; i < size; ++i)
        f(i, ValueA[i]);

    ValueHashDH::ConstIterator it = ValueH.Begin();
    while (!it.IsEnd()) {
        f(static_cast<UInt32>(it->First), it->Second);
        ++it;
    }
}

void Value2StrCollector::operator()(UInt32 ind, const Value &v) {
    ASString str = GetVM().GetStringManager().CreateEmptyString();
    if (!v.Convert2String(str))
        return;

    Pairs.PushBack(Triple<ASString, const Value *, UInt32>(str, &v, ind));
}

void ValuePtrCollector::operator()(UInt32 ind, const Value &v) {
    Pairs.PushBack(Pair<const Value *, UInt32>(&v, ind));
}

void Value2NumberCollector::operator()(UInt32 ind, const Value &v) {
    Value::Number num;
    if (!v.Convert2Number(num))
        return;

    Pairs.PushBack(Triple<Value::Number, const Value *, UInt32>(num, &v, ind));
}

template <>
long GetMethodDefArg<Instances::fl::Array, 8, 1, long>(StringManager &) {
    return 0xFFFFFF;
}

template <>
Value GetMethodDefArg<Instances::fl::Array, 12, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
long GetMethodDefArg<Instances::fl::Array, 14, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

template <>
Value GetMethodDefArg<Instances::fl::Array, 15, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl::Array, 16, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl::Array, 17, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl::Array, 18, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl::Array, 19, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl::Array, Instances::fl::Array::mid_lengthGet, unsigned long> TFunc_Instances_Array_lengthGet;
typedef ThunkFunc1<Instances::fl::Array, Instances::fl::Array::mid_lengthSet, const Value, unsigned long> TFunc_Instances_Array_lengthSet;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3join, Value, unsigned int, const Value *>
    TFunc_Instances_Array_AS3join;
typedef ThunkFunc0<Instances::fl::Array, Instances::fl::Array::mid_AS3pop, Value> TFunc_Instances_Array_AS3pop;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3push, Value, unsigned int, const Value *>
    TFunc_Instances_Array_AS3push;
typedef ThunkFunc0<Instances::fl::Array, Instances::fl::Array::mid_AS3reverse, SPtr<Instances::fl::Array>> TFunc_Instances_Array_AS3reverse;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3concat, Value, unsigned int, const Value *>
    TFunc_Instances_Array_AS3concat;
typedef ThunkFunc0<Instances::fl::Array, Instances::fl::Array::mid_AS3shift, Value> TFunc_Instances_Array_AS3shift;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3slice, SPtr<Instances::fl::Array>, long, long>
    TFunc_Instances_Array_AS3slice;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3unshift, Value, unsigned int, const Value *>
    TFunc_Instances_Array_AS3unshift;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3splice, Value, unsigned int, const Value *>
    TFunc_Instances_Array_AS3splice;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3sort, Value, unsigned int, const Value *>
    TFunc_Instances_Array_AS3sort;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3sortOn, SPtr<Instances::fl::Array>, const Value &, const Value &>
    TFunc_Instances_Array_AS3sortOn;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3indexOf, long, const Value &, long> TFunc_Instances_Array_AS3indexOf;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3lastIndexOf, long, const Value &, long>
    TFunc_Instances_Array_AS3lastIndexOf;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3every, bool, const Value &, const Value &>
    TFunc_Instances_Array_AS3every;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3filter, SPtr<Instances::fl::Array>, const Value &, const Value &>
    TFunc_Instances_Array_AS3filter;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3forEach, const Value, const Value &, const Value &>
    TFunc_Instances_Array_AS3forEach;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3map, SPtr<Instances::fl::Array>, const Value &, const Value &>
    TFunc_Instances_Array_AS3map;
typedef ThunkFunc2<Instances::fl::Array, Instances::fl::Array::mid_AS3some, bool, const Value &, const Value &>
    TFunc_Instances_Array_AS3some;

template <> const TFunc_Instances_Array_lengthGet::TMethod TFunc_Instances_Array_lengthGet::Method = &Instances::fl::Array::lengthGet;
template <> const TFunc_Instances_Array_lengthSet::TMethod TFunc_Instances_Array_lengthSet::Method = &Instances::fl::Array::lengthSet;
template <> const TFunc_Instances_Array_AS3join::TMethod TFunc_Instances_Array_AS3join::Method = &Instances::fl::Array::AS3join;
template <> const TFunc_Instances_Array_AS3pop::TMethod TFunc_Instances_Array_AS3pop::Method = &Instances::fl::Array::AS3pop;
template <> const TFunc_Instances_Array_AS3push::TMethod TFunc_Instances_Array_AS3push::Method = &Instances::fl::Array::AS3push;
template <> const TFunc_Instances_Array_AS3reverse::TMethod TFunc_Instances_Array_AS3reverse::Method = &Instances::fl::Array::AS3reverse;
template <> const TFunc_Instances_Array_AS3concat::TMethod TFunc_Instances_Array_AS3concat::Method = &Instances::fl::Array::AS3concat;
template <> const TFunc_Instances_Array_AS3shift::TMethod TFunc_Instances_Array_AS3shift::Method = &Instances::fl::Array::AS3shift;
template <> const TFunc_Instances_Array_AS3slice::TMethod TFunc_Instances_Array_AS3slice::Method = &Instances::fl::Array::AS3slice;
template <> const TFunc_Instances_Array_AS3unshift::TMethod TFunc_Instances_Array_AS3unshift::Method = &Instances::fl::Array::AS3unshift;
template <> const TFunc_Instances_Array_AS3splice::TMethod TFunc_Instances_Array_AS3splice::Method = &Instances::fl::Array::AS3splice;
template <> const TFunc_Instances_Array_AS3sort::TMethod TFunc_Instances_Array_AS3sort::Method = &Instances::fl::Array::AS3sort;
template <> const TFunc_Instances_Array_AS3sortOn::TMethod TFunc_Instances_Array_AS3sortOn::Method = &Instances::fl::Array::AS3sortOn;
template <> const TFunc_Instances_Array_AS3indexOf::TMethod TFunc_Instances_Array_AS3indexOf::Method = &Instances::fl::Array::AS3indexOf;
template <> const TFunc_Instances_Array_AS3lastIndexOf::TMethod TFunc_Instances_Array_AS3lastIndexOf::Method
    = &Instances::fl::Array::AS3lastIndexOf;
template <> const TFunc_Instances_Array_AS3every::TMethod TFunc_Instances_Array_AS3every::Method = &Instances::fl::Array::AS3every;
template <> const TFunc_Instances_Array_AS3filter::TMethod TFunc_Instances_Array_AS3filter::Method = &Instances::fl::Array::AS3filter;
template <> const TFunc_Instances_Array_AS3forEach::TMethod TFunc_Instances_Array_AS3forEach::Method = &Instances::fl::Array::AS3forEach;
template <> const TFunc_Instances_Array_AS3map::TMethod TFunc_Instances_Array_AS3map::Method = &Instances::fl::Array::AS3map;
template <> const TFunc_Instances_Array_AS3some::TMethod TFunc_Instances_Array_AS3some::Method = &Instances::fl::Array::AS3some;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

Array::Array(InstanceTraits::Traits &t) : Object(t), SA(t.GetVM().GetMemoryHeap()) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

void Scaleform::GFx::AS3::Instances::fl::Array::lengthGet(unsigned long &result) {
    result = SA.GetSize();
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Array::lengthSet(const Value &result, unsigned long value) {
    SA.Resize(value);
}

void Array::AS3join(Value &result, unsigned argc, const Value *const argv) {
    ASString sep = GetStringManager().GetBuiltin(AS3Builtin_comma);

    if (argc > 0) {
        if (!argv[0].Convert2String(sep))
            return;
    }

    result.Assign(ToStringInternal(sep));
}

void Array::AS3pop(Value &result) {
    if (SA.GetSize() != 0) {
        result.Assign(SA.At(SA.GetSize() - 1));
        if (SA.GetSize() != 0)
            SA.RemoveMultipleAt(SA.GetSize() - 1, 1, Impl::SparseArray::opCut);
    }
}

void Array::AS3push(Value &result, unsigned argc, const Value *const argv) {
    SA.Append(argc, argv);
    result.SetUInt32(static_cast<UInt32>(SA.GetSize()));
}

void Array::AS3reverse(SPtr<Array> &arSPtr) {
    SA.Reverse();
    arSPtr.SetPtr(this);
}

void Array::AS3concat(Value &result, unsigned argc, const Value *const argv) {
    InstanceTraits::fl::Array &tr = static_cast<InstanceTraits::fl::Array &>(GetInstanceTraits());
    Pickable<Array> pav = tr.MakeInstance(tr);

    result.Pick(pav);
    pav->Assign(*this);

    const Traits &arg_tr = GetVM().GetValueTraits(argv[0]);
    if (argc == 1 && arg_tr.GetTraitsType() == Traits_Array && arg_tr.IsInstanceTraits())
        pav->Append(static_cast<const Array &>(*argv[0].GetObject()));
    else
        pav->Append(argc, argv);
}

void Array::AS3shift(Value &result) {
    if (SA.GetSize() == 0)
        result.SetUndefined();
    else {
        result.Assign(SA.At(0));
        SA.ShiftLeft();
    }
}

void Array::AS3slice(SPtr<Array> &result, SInt32 startIndex, SInt32 endIndex) {
    InstanceTraits::fl::Array &tr = static_cast<InstanceTraits::fl::Array &>(GetInstanceTraits());
    Pickable<Array> pav = tr.MakeInstance(tr);

    result = pav;

    if (startIndex < 0)
        startIndex += static_cast<SInt32>(SA.GetSize());
    startIndex = Alg::Max<SInt32>(0, startIndex);

    if (endIndex < 0)
        endIndex += static_cast<SInt32>(SA.GetSize());
    endIndex = Alg::Min<SInt32>(static_cast<SInt32>(SA.GetSize()), endIndex);

    for (SInt32 i = startIndex; i < endIndex; ++i)
        pav->PushBack(SA.At(i));
}

void Array::AS3unshift(Value &result, unsigned argc, const Value *const argv) {
    SA.Insert(0, argc, argv);
    result.SetUInt32(static_cast<UInt32>(SA.GetSize()));
}

void Array::AS3splice(Value &result, unsigned argc, const Value *const argv) {
    SInt32 start = 0;
    if (argc > 0) {
        if (!argv[0].Convert2Int32(start))
            return;

        if (start < 0)
            start += static_cast<SInt32>(SA.GetSize());
    }
    start = Alg::Max<SInt32>(0, start);

    UInt32 delete_count = static_cast<UInt32>(SA.GetSize());

    if (argc > 1) {
        if (!argv[1].Convert2UInt32(delete_count))
            return;
    } else
        delete_count -= start;

    InstanceTraits::fl::Array &tr = static_cast<InstanceTraits::fl::Array &>(GetInstanceTraits());
    Pickable<Array> pav = tr.MakeInstance(tr);

    result.Pick(pav);

    CutMultipleAt(start, delete_count, pav.GetPtr());

    if (argc > 2) {
        start = Alg::Min<SInt32>(static_cast<SInt32>(SA.GetSize()), start);
        SA.Insert(start, argc - 2, argv + 2);
    }
}

void Array::AS3sort(Value &result, unsigned argc, const Value *const argv) {
    Value sort_func;
    SInt32 sort_options = 0;

    if (argc > 0) {
        if (argv[0].IsFunction() || argv[0].IsCallable())
            sort_func.Assign(argv[0]);
        else if (!argv[0].Convert2Int32(sort_options))
            return;
    }

    if (argc > 1 && !argv[1].Convert2Int32(sort_options))
        return;

    Impl::SparseArray sa(GetVM().GetMemoryHeap());

    if (sort_func.IsNullOrUndefined()) {
        if (sort_options & SortFlags_Numeric) {
            ArrayDH<Impl::CompareAsNumber::DataType> pairs(GetVM().GetMemoryHeap());
            Impl::Value2NumberCollector value2number(pairs);
            SA.ForEach(value2number);

            Alg::QuickSortSafe(pairs, Impl::CompareAsNumber((sort_options & SortFlags_Descending) ? true : false));

            const UPInt size = pairs.GetSize();
            if (sort_options & SortFlags_UniqueSort) {
                for (UInt32 i = 1; i < size; ++i) {
                    if (pairs[i - 1].First == pairs[i].First) {
                        result.SetNull();
                        return;
                    }
                }
            }

            if (sort_options & SortFlags_ReturnIndexedArray) {
                for (UPInt i = 0; i < size; ++i)
                    sa.PushBack(Value(pairs[i].Third));
            } else {
                for (UPInt i = 0; i < size; ++i)
                    sa.PushBack(*pairs[i].Second);
            }
        } else {
            ArrayDH<Impl::CompareAsString::DataType> pairs(GetVM().GetMemoryHeap());
            Impl::Value2StrCollector value2str(GetVM(), pairs);
            SA.ForEach(value2str);

            Impl::CompareAsString sorter((sort_options & SortFlags_Descending) ? true : false,
                (sort_options & SortFlags_CaseInsensitive) ? true : false, (sort_options & SortFlags_Locale) ? true : false);
            Alg::QuickSortSafe(pairs, sorter);

            const UPInt size = pairs.GetSize();
            if (sort_options & SortFlags_UniqueSort) {
                for (UInt32 i = 1; i < size; ++i) {
                    if (sorter.Equal(pairs[i - 1], pairs[i])) {
                        result.SetNull();
                        return;
                    }
                }
            }

            if (sort_options & SortFlags_ReturnIndexedArray) {
                for (UPInt i = 0; i < size; ++i)
                    sa.PushBack(Value(pairs[i].Third));
            } else {
                for (UPInt i = 0; i < size; ++i)
                    sa.PushBack(*pairs[i].Second);
            }

            if (size < SA.GetSize())
                sa.Resize(SA.GetSize());
        }
    } else {
        ArrayDH<Impl::CompareValuePtr::DataType> pairs(GetVM().GetMemoryHeap());
        Impl::ValuePtrCollector valuePtr(pairs);
        SA.ForEach(valuePtr);

        Impl::CompareValuePtr sorter(GetVM(), sort_func, (sort_options & SortFlags_Descending) ? true : false);
        Alg::QuickSortSafe(pairs, sorter);

        const UPInt size = pairs.GetSize();
        if (sort_options & SortFlags_UniqueSort) {
            for (UInt32 i = 1; i < size; ++i) {
                if (sorter.Equal(pairs[i - 1], pairs[i])) {
                    result.SetNull();
                    return;
                }
            }
        }

        if (sort_options & SortFlags_ReturnIndexedArray) {
            for (UPInt i = 0; i < size; ++i)
                sa.PushBack(Value(pairs[i].Second));
        } else {
            for (UPInt i = 0; i < size; ++i)
                sa.PushBack(*pairs[i].First);
        }

        if (size < SA.GetSize())
            sa.Resize(SA.GetSize());
    }

    if (sort_options & SortFlags_ReturnIndexedArray) {
        Pickable<Array> a = GetVM().MakeArray();

        result.Pick(a);
        a->SA = sa;
    } else {
        SA = sa;
        result.Assign(this);
    }
}

void Array::AS3sortOn(SPtr<Array> &result, const Value &fieldName, const Value &options) {
    MemoryHeap *heap = GetVM().GetMemoryHeap();
    ASString str = GetVM().GetStringManager().CreateEmptyString();

    ArrayDH<Value> fields(heap);
    ArrayDH<UInt32> flags(heap);

    const Traits &tr = GetVM().GetValueTraits(fieldName);
    if (tr.GetTraitsType() == Traits_Array && tr.IsInstanceTraits()) {
        const Array &a = static_cast<const Array &>(*fieldName.GetObject());

        for (UInt32 i = 0; i < a.GetSize(); ++i) {
            if (!a.At(i).Convert2String(str))
                return;

            fields.PushBack(str);
        }
    } else {
        if (!fieldName.Convert2String(str))
            return;

        fields.PushBack(str);
    }

    flags.Resize(fields.GetSize());
    for (UPInt i = 0; i < flags.GetSize(); ++i)
        flags[i] = 0;

    if (!options.IsNullOrUndefined()) {
        UInt32 f;
        const Traits &opt_tr = GetVM().GetValueTraits(options);
        if (opt_tr.GetTraitsType() == Traits_Array && opt_tr.IsInstanceTraits()) {
            const Array &a = static_cast<const Array &>(*options.GetObject());

            if (a.GetSize() == fields.GetSize()) {
                for (UPInt i = 0; i < a.GetSize() && i < flags.GetSize(); ++i) {
                    if (!a.At(i).Convert2UInt32(f))
                        return;

                    flags[i] = f;
                }
            }
        } else {
            if (!options.Convert2UInt32(f))
                return;

            for (UPInt i = 0; i < flags.GetSize(); ++i)
                flags[i] = f;
        }
    }

    Impl::SparseArray sa(heap);

    ArrayDH<Impl::CompareOn::DataType> pairs(GetVM().GetMemoryHeap());
    Impl::ValuePtrCollector valuePtr(pairs);
    SA.ForEach(valuePtr);

    Impl::CompareOn sorter(GetVM(), fields, flags);
    Alg::QuickSortSafe(pairs, sorter);

    const UInt32 sort_options = flags[0];
    const UPInt size = pairs.GetSize();

    if (sort_options & SortFlags_UniqueSort) {
        for (UInt32 i = 1; i < size; ++i) {
            if (sorter.Equal(pairs[i - 1], pairs[i])) {
                result = NULL;
                return;
            }
        }
    }

    if (sort_options & SortFlags_ReturnIndexedArray) {
        for (UPInt i = 0; i < size; ++i)
            sa.PushBack(Value(pairs[i].Second));
    } else {
        for (UPInt i = 0; i < size; ++i)
            sa.PushBack(*pairs[i].First);
    }

    if (size < SA.GetSize())
        sa.Resize(SA.GetSize());

    if (sort_options & SortFlags_ReturnIndexedArray) {
        Pickable<Array> a = GetVM().MakeArray();

        result = a;
        a->SA = sa;
    } else {
        SA = sa;
        result = this;
    }
}

void Array::AS3indexOf(SInt32 &result, const Value &searchElement, SInt32 fromIndex) {
    if (fromIndex < 0)
        fromIndex += static_cast<SInt32>(SA.GetSize());

    for (UPInt i = fromIndex; i < SA.GetSize(); ++i) {
        if (StrictEqual(SA.At(i), searchElement)) {
            result = static_cast<SInt32>(i);
            return;
        }
    }

    result = -1;
}

void Array::AS3lastIndexOf(SInt32 &result, const Value &searchElement, SInt32 fromIndex) {
    if (fromIndex < 0)
        fromIndex += static_cast<SInt32>(SA.GetSize());

    for (SPInt i = Alg::Min<SPInt>(fromIndex, SA.GetSize() - 1); i >= 0; --i) {
        if (StrictEqual(SA.At(i), searchElement)) {
            result = static_cast<SInt32>(i);
            return;
        }
    }

    result = -1;
}

void Array::AS3every(bool &result, const Value &callback, const Value &thisObject) {
    if (!callback.IsNullOrUndefined()) {
        const Value _this(thisObject.IsNullOrUndefined() ? callback : thisObject);

        for (UPInt i = 0; i < SA.GetSize(); ++i) {
            Value argv[3] = { SA.At(i), Value(static_cast<UInt32>(i)), Value(this) };

            if (!callback.IsCallable())
                break;

            Value r;
            GetVM().ExecuteUnsafe(callback, _this, r, 3, argv);

            if (GetVM().IsException())
                break;

            if (!r.IsBool() || !r.AsBool())
                break;
        }
    }

    result = false;
}

void Array::AS3filter(SPtr<Array> &result, const Value &callback, const Value &thisObject) {
    InstanceTraits::fl::Array &tr = static_cast<InstanceTraits::fl::Array &>(GetInstanceTraits());
    Pickable<Array> pav = tr.MakeInstance(tr);

    result = pav;

    if (!callback.IsNullOrUndefined()) {
        const Value _this(thisObject.IsNullOrUndefined() ? callback : thisObject);

        for (UPInt i = 0; i < SA.GetSize(); ++i) {
            Value argv[3] = { SA.At(i), Value(static_cast<UInt32>(i)), Value(this) };

            if (!callback.IsCallable())
                break;

            Value r;
            GetVM().ExecuteUnsafe(callback, _this, r, 3, argv);

            if (GetVM().IsException())
                break;

            if (!r.IsBool() || !r.AsBool())
                continue;

            pav->PushBack(SA.At(i));
        }
    }
}

void Array::AS3forEach(const Value &result, const Value &callback, const Value &thisObject) {
    if (!callback.IsNullOrUndefined()) {
        const Value _this(thisObject.IsNullOrUndefined() ? callback : thisObject);

        for (UPInt i = 0; i < SA.GetSize(); ++i) {
            Value argv[3] = { SA.At(i), Value(static_cast<UInt32>(i)), Value(this) };

            if (!callback.IsCallable())
                break;

            Value r;
            GetVM().ExecuteUnsafe(callback, _this, r, 3, argv);

            if (GetVM().IsException())
                break;
        }
    }
}

void Array::AS3map(SPtr<Array> &result, const Value &callback, const Value &thisObject) {
    InstanceTraits::fl::Array &tr = static_cast<InstanceTraits::fl::Array &>(GetInstanceTraits());
    Pickable<Array> pav = tr.MakeInstance(tr);

    result = pav;

    if (!callback.IsNullOrUndefined()) {
        const Value _this(thisObject.IsNullOrUndefined() ? callback : thisObject);

        for (UPInt i = 0; i < SA.GetSize(); ++i) {
            Value argv[3] = { SA.At(i), Value(static_cast<UInt32>(i)), Value(this) };

            if (!callback.IsCallable())
                break;

            Value r;
            GetVM().ExecuteUnsafe(callback, _this, r, 3, argv);

            if (GetVM().IsException())
                break;

            pav->PushBack(r);
        }
    }
}

void Array::AS3some(bool &result, const Value &callback, const Value &thisObject) {
    if (!callback.IsNullOrUndefined()) {
        const Value _this(thisObject.IsNullOrUndefined() ? callback : thisObject);

        for (UPInt i = 0; i < SA.GetSize(); ++i) {
            Value argv[3] = { SA.At(i), Value(static_cast<UInt32>(i)), Value(this) };

            if (!callback.IsCallable())
                break;

            Value r;
            GetVM().ExecuteUnsafe(callback, _this, r, 3, argv);

            if (GetVM().IsException())
                break;

            if (!r.IsBool() || r.AsBool() == true) {
                result = true;
                return;
            }
        }
    }

    result = false;
}

void Array::toLocaleStringProto(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    result = static_cast<Array *>(_this.GetObject())->ToLocaleStringInternal();
}

void Array::toStringProto(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    result = static_cast<Array *>(_this.GetObject())->ToStringInternal(vm.GetStringManager().GetBuiltin(AS3Builtin_comma));
}

void Array::ForEachChild_GC(RefCountCollector<328> *apRefCountCollector,
                            void (*apValue)(RefCountCollector<328> *, const RefCountBaseGC<328> **)) const {
    Object::ForEachChild_GC(apRefCountCollector, apValue);
    SA.ForEachChild_GC(apRefCountCollector, apValue);
}

void Array::AS3Constructor(unsigned argc, const Value *argv) {
    if (argc == 1 && argv[0].IsNumeric()) {
        Value::Number num;

        if (argv[0].IsNumber()) {
            Value::Number int_part;
            if (modf(argv[0].AsNumber(), &int_part) != 0) {
                GetVM().ThrowRangeError(VM::Error(VM::eArrayIndexNotIntegerError, GetVM()));
                return;
            }
        }

        if (!argv[0].Convert2Number(num))
            return;

        if (num < 0) {
            GetVM().ThrowRangeError(VM::Error(VM::eArrayIndexNotIntegerError, GetVM()));
            return;
        }

        SA.Resize(static_cast<UInt32>(num));
    } else
        SA.Append(argc, argv);
}

ASString Array::ToStringInternal(const ASString &sep) const {
    StringBuffer buf(GetVM().GetMemoryHeap());

    for (UPInt i = 0; i < SA.GetSize(); ++i) {
        if (i > 0)
            buf.AppendString(sep.ToCStr());

        const Value &v = SA.At(i);

        if (!v.IsNullOrUndefined()) {
            if (!v.Convert2String(buf))
                break;
        }
    }

    return GetVM().GetStringManager().CreateString(buf.ToCStr(), buf.GetSize());
}

ASString Array::ToLocaleStringInternal() const {
    StringBuffer buf(GetVM().GetMemoryHeap());

    for (UPInt i = 0; i < SA.GetSize(); ++i) {
        if (i > 0)
            buf.AppendString(",");

        const Value &v = SA.At(i);

        if (!v.IsNullOrUndefined()) {
            const Multiname prop_name(GetVM().GetPublicNamespace(), Value(GetVM().GetStringManager().CreateConstString("toLocaleString")));

            Value r;
            if (!AS3::ExecutePropertyUnsafe(GetVM(), prop_name, v, r, 0, NULL))
                break;

            if (r.IsString())
                buf.AppendString(r.AsString().ToCStr());
            else
                buf.AppendString(AS3::AsString(r, GetVM().GetStringManager()).ToCStr());
        }
    }

    return GetVM().GetStringManager().CreateString(buf.ToCStr(), buf.GetSize());
}

void Array::GetNextPropertyName(Value &name, GlobalSlotIndex ind) const {
    if (!ind.IsValid())
        name.SetUndefined();
    else if (ind.Get() <= SA.GetSize())
        name.SetUInt32(ind.Get() - 1);
    else
        Object::GetNextPropertyName(name, ind - static_cast<UInt32>(SA.GetSize()));
}

GlobalSlotIndex Array::GetNextDynPropIndex(GlobalSlotIndex ind) const {
    GlobalSlotIndex result(0);

    if (ind.Get() <= SA.GetSize()) {
        const AbsoluteIndex next = SA.GetNextArrayIndex(AbsoluteIndex(ind.Get()) - 1);

        if (next.IsValid()) {
            result = GlobalSlotIndex(next.Get() + 1);
            return result;
        }
    }

    const UInt32 size = static_cast<UInt32>(SA.GetSize());
    result = Object::GetNextDynPropIndex(ind < size ? ind : ind - size);
    if (result.IsValid())
        result += static_cast<UInt32>(SA.GetSize());

    return result;
}

void Array::GetNextPropertyValue(Value &value, GlobalSlotIndex ind) {
    if (!ind.IsValid())
        value.SetUndefined();
    else if (ind.Get() <= SA.GetSize())
        value.Assign(SA.At(ind.Get() - 1));
    else
        Object::GetNextPropertyValue(value, ind - static_cast<UInt32>(SA.GetSize()));
}

CheckResult Array::SetProperty(const Multiname &arMultiname, const Value &arValue) {
    unsigned long ulValue;
    if (GetArrayInd(arMultiname, ulValue)) {
        SA.Set(ulValue, arValue);
        return CheckResult(true);
    }
    return Object::SetProperty(arMultiname, arValue);
}

CheckResult Array::GetProperty(const Multiname &arMultiname, Value &arValue) {
    unsigned long ulValue;
    if (GetArrayInd(arMultiname, ulValue)) {
        arValue.Assign(SA.At(ulValue));
        return CheckResult(true);
    }
    return Object::GetProperty(arMultiname, arValue);
}

void Array::GetDynamicProperty(AbsoluteIndex ind, Value &value) {
    value.Assign(SA.At(ind.Get()));
}

CheckResult Array::DeleteProperty(const Multiname &arMultiname) {
    unsigned long ulValue;
    if (GetArrayInd(arMultiname, ulValue)) {
        if (ulValue >= SA.GetSize())
            return CheckResult(false);
        SA.RemoveMultipleAt(ulValue, 1, Impl::SparseArray::opRemove);
        return CheckResult(true);
    }
    return Object::DeleteProperty(arMultiname);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

bool Scaleform::GFx::AS3::Instances::fl::Array::HasProperty(const Scaleform::GFx::AS3::Multiname &prop_name, bool check_prototype) {
    const Value &name = prop_name.GetName();
    bool bResult = name.GetKind() == Value::kInt || name.GetKind() == Value::kUInt;
    if (bResult) {
        long ind = name.AsInt();
        return ind >= 0 && ind < SA.GetSize();
    }
    if (name.IsString()) {
        unsigned long uiValue = 0;
        if (AS3::GetArrayInd(name.GetStringNode(), uiValue))
            return uiValue < SA.GetSize();
    }
    return Object::HasProperty(prop_name, check_prototype);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *Array::tit[39] = {
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::StringTI,
    NULL,
    &AS3::fl::uintTI,
    &AS3::fl::ArrayTI,
    &AS3::fl::ArrayTI,
    NULL,
    &AS3::fl::ArrayTI, &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl::uintTI,
    &AS3::fl::ArrayTI,
    &AS3::fl::ArrayTI,
    &AS3::fl::ArrayTI, &AS3::fl::ObjectTI, &AS3::fl::ObjectTI,
    &AS3::fl::int_TI, NULL, &AS3::fl::int_TI,
    &AS3::fl::int_TI, NULL, &AS3::fl::int_TI,
    &AS3::fl::BooleanTI, &AS3::fl::FunctionTI, NULL,
    &AS3::fl::ArrayTI, &AS3::fl::FunctionTI, NULL,
    NULL, &AS3::fl::FunctionTI, NULL,
    &AS3::fl::ArrayTI, &AS3::fl::FunctionTI, NULL,
    &AS3::fl::BooleanTI, &AS3::fl::FunctionTI, NULL,
};

const Abc::ConstValue Array::dva[7] = {
    {Abc::CONSTANT_Int, 2}, {Abc::CONSTANT_Int, 1}, {Abc::CONSTANT_Null, 0}, {Abc::CONSTANT_Null, 0}, {Abc::CONSTANT_Null, 0},
    {Abc::CONSTANT_Null, 0}, {Abc::CONSTANT_Null, 0},
};

const ThunkInfo Array::ti[20] = {
    {TFunc_Instances_Array_lengthGet::Func, &Array::tit[0], "length", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Array_lengthSet::Func, &Array::tit[1], "length", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Array_AS3join::Func, &Array::tit[3], "join", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 1, 0, NULL},
    {TFunc_Instances_Array_AS3pop::Func, &Array::tit[4], "pop", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Array_AS3push::Func, &Array::tit[5], "push", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Array_AS3reverse::Func, &Array::tit[6], "reverse", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Array_AS3concat::Func, &Array::tit[7], "concat", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Array_AS3shift::Func, &Array::tit[8], "shift", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Array_AS3slice::Func, &Array::tit[9], "slice", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 0, 1, &Array::dva[0]},
    {TFunc_Instances_Array_AS3unshift::Func, &Array::tit[12], "unshift", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0,
     NULL},
    {TFunc_Instances_Array_AS3splice::Func, &Array::tit[13], "splice", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Array_AS3sort::Func, &Array::tit[14], "sort", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Array_AS3sortOn::Func, &Array::tit[15], "sortOn", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Array_AS3indexOf::Func, &Array::tit[18], "indexOf", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Array_AS3lastIndexOf::Func, &Array::tit[21], "lastIndexOf", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 1,
     &Array::dva[1]},
    {TFunc_Instances_Array_AS3every::Func, &Array::tit[24], "every", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 1, &Array::dva[2]},
    {TFunc_Instances_Array_AS3filter::Func, &Array::tit[27], "filter", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 1, &Array::dva[3]},
    {TFunc_Instances_Array_AS3forEach::Func, &Array::tit[30], "forEach", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 1, &Array::dva[4]},
    {TFunc_Instances_Array_AS3map::Func, &Array::tit[33], "map", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 1, &Array::dva[5]},
    {TFunc_Instances_Array_AS3some::Func, &Array::tit[36], "some", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 1, &Array::dva[6]},
};

Array::Array(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetArrayLike(true);
    SetTraitsType(Traits_Array);
}

void Array::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Array &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Array::Array(ClassTraits::Traits &t) :
    Class(t), CASEINSENSITIVE(1), DESCENDING(2), UNIQUESORT(4), RETURNINDEXEDARRAY(8), NUMERIC(16) {
}

void Array::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    Construct(result, argc, argv, false);
}

Pickable<AS3::Object> Array::MakePrototype() const {
    InstanceTraits::Traits &itr = GetClassTraits().GetInstanceTraits();
    return InstanceTraits::fl::Array::MakeInstance(static_cast<InstanceTraits::fl::Array &>(itr));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

const MemberInfo Array::mi[5] = {
    {"CASEINSENSITIVE", NULL, offsetof(Classes::fl::Array, CASEINSENSITIVE), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"DESCENDING", NULL, offsetof(Classes::fl::Array, DESCENDING), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"UNIQUESORT", NULL, offsetof(Classes::fl::Array, UNIQUESORT), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"RETURNINDEXEDARRAY", NULL, offsetof(Classes::fl::Array, RETURNINDEXEDARRAY), Abc::NS_Public, SlotInfo::BT_UInt, 1},
    {"NUMERIC", NULL, offsetof(Classes::fl::Array, NUMERIC), Abc::NS_Public, SlotInfo::BT_UInt, 1},
};

Array::Array(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_Array);
}

Pickable<Traits> Array::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Array(vm, AS3::fl::ArrayCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::ArrayCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo ArrayTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::Array::InstanceType),
    0, 5, 20, 0,
    "Array", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ArrayCI = {
    &ArrayTI,
    ClassTraits::fl::Array::MakeClassTraits,
    NULL,
    ClassTraits::fl::Array::mi,
    InstanceTraits::fl::Array::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl::RegExp, Instances::fl::RegExp::mid_sourceGet, ASString> TFunc_Instances_RegExp_sourceGet;
typedef ThunkFunc0<Instances::fl::RegExp, Instances::fl::RegExp::mid_globalGet, bool> TFunc_Instances_RegExp_globalGet;
typedef ThunkFunc0<Instances::fl::RegExp, Instances::fl::RegExp::mid_ignoreCaseGet, bool> TFunc_Instances_RegExp_ignoreCaseGet;
typedef ThunkFunc0<Instances::fl::RegExp, Instances::fl::RegExp::mid_multilineGet, bool> TFunc_Instances_RegExp_multilineGet;
typedef ThunkFunc0<Instances::fl::RegExp, Instances::fl::RegExp::mid_lastIndexGet, long> TFunc_Instances_RegExp_lastIndexGet;
typedef ThunkFunc1<Instances::fl::RegExp, Instances::fl::RegExp::mid_lastIndexSet, const Value, long> TFunc_Instances_RegExp_lastIndexSet;
typedef ThunkFunc0<Instances::fl::RegExp, Instances::fl::RegExp::mid_dotallGet, bool> TFunc_Instances_RegExp_dotallGet;
typedef ThunkFunc0<Instances::fl::RegExp, Instances::fl::RegExp::mid_extendedGet, bool> TFunc_Instances_RegExp_extendedGet;
typedef ThunkFunc1<Instances::fl::RegExp, Instances::fl::RegExp::mid_AS3exec, SPtr<Instances::fl::Object>, const ASString &>
    TFunc_Instances_RegExp_AS3exec;
typedef ThunkFunc1<Instances::fl::RegExp, Instances::fl::RegExp::mid_AS3test, bool, const ASString &> TFunc_Instances_RegExp_AS3test;

template <> const TFunc_Instances_RegExp_sourceGet::TMethod TFunc_Instances_RegExp_sourceGet::Method = &Instances::fl::RegExp::sourceGet;
template <> const TFunc_Instances_RegExp_globalGet::TMethod TFunc_Instances_RegExp_globalGet::Method = &Instances::fl::RegExp::globalGet;
template <> const TFunc_Instances_RegExp_ignoreCaseGet::TMethod TFunc_Instances_RegExp_ignoreCaseGet::Method
    = &Instances::fl::RegExp::ignoreCaseGet;
template <> const TFunc_Instances_RegExp_multilineGet::TMethod TFunc_Instances_RegExp_multilineGet::Method
    = &Instances::fl::RegExp::multilineGet;
template <> const TFunc_Instances_RegExp_lastIndexGet::TMethod TFunc_Instances_RegExp_lastIndexGet::Method
    = &Instances::fl::RegExp::lastIndexGet;
template <> const TFunc_Instances_RegExp_lastIndexSet::TMethod TFunc_Instances_RegExp_lastIndexSet::Method
    = &Instances::fl::RegExp::lastIndexSet;
template <> const TFunc_Instances_RegExp_dotallGet::TMethod TFunc_Instances_RegExp_dotallGet::Method = &Instances::fl::RegExp::dotallGet;
template <> const TFunc_Instances_RegExp_extendedGet::TMethod TFunc_Instances_RegExp_extendedGet::Method
    = &Instances::fl::RegExp::extendedGet;
template <> const TFunc_Instances_RegExp_AS3exec::TMethod TFunc_Instances_RegExp_AS3exec::Method = &Instances::fl::RegExp::AS3exec;
template <> const TFunc_Instances_RegExp_AS3test::TMethod TFunc_Instances_RegExp_AS3test::Method = &Instances::fl::RegExp::AS3test;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

RegExp::RegExp(InstanceTraits::Traits &t) :
    Object(t), CompRegExp(NULL), MatchOffset(-1), MatchLength(0), IsGlobal(false), LastIndex(0), OptionFlags(0x800),
    HasNamedGroups(false) {
}

void RegExp::globalGet(bool &result) {
    result = IsGlobal;
}

void RegExp::ignoreCaseGet(bool &result) {
    result = (OptionFlags & 1) != 0;
}

void RegExp::multilineGet(bool &result) {
    result = (static_cast<unsigned int>(OptionFlags) & 2) ? true : false;
}

void RegExp::lastIndexGet(long &result) {
    result = LastIndex;
}

void RegExp::lastIndexSet(const Value &result, long value) {
    LastIndex = value;
}

void RegExp::dotallGet(bool &result) {
    result = (static_cast<unsigned int>(OptionFlags) & 4) ? true : false;
}

void RegExp::extendedGet(bool &result) {
    result = (static_cast<unsigned int>(OptionFlags) & 8) ? true : false;
}

bool RegExp::hasOption(int aiValue) {
    return (OptionFlags & aiValue) != 0;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *RegExp::tit[13] = {
    &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::ObjectTI, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI, &AS3::fl::StringTI,
};

const ThunkInfo RegExp::ti[10] = {
    {TFunc_Instances_RegExp_sourceGet::Func, &RegExp::tit[0], "source", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_RegExp_globalGet::Func, &RegExp::tit[1], "global", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_RegExp_ignoreCaseGet::Func, &RegExp::tit[2], "ignoreCase", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_RegExp_multilineGet::Func, &RegExp::tit[3], "multiline", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_RegExp_lastIndexGet::Func, &RegExp::tit[4], "lastIndex", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_RegExp_lastIndexSet::Func, &RegExp::tit[5], "lastIndex", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_RegExp_dotallGet::Func, &RegExp::tit[7], "dotall", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_RegExp_extendedGet::Func, &RegExp::tit[8], "extended", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_RegExp_AS3exec::Func, &RegExp::tit[9], "exec", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_RegExp_AS3test::Func, &RegExp::tit[11], "test", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

RegExp::RegExp(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void RegExp::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<RegExp &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

RegExp::RegExp(ClassTraits::Traits &t) : Class(t) {}

void RegExp::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    Construct(result, argc, argv, false);
    result.Assign(static_cast<Instances::fl::RegExp *>(result.GetObject())->ToString());
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

RegExp::RegExp(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> RegExp::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) RegExp(vm, AS3::fl::RegExpCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::RegExpCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo RegExpTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::RegExp::InstanceType),
    0, 0, 10, 0,
    "RegExp", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo RegExpCI = {
    &RegExpTI,
    ClassTraits::fl::RegExp::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl::RegExp::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

UninitializedError::UninitializedError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> UninitializedError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) UninitializedError(vm, AS3::fl::UninitializedErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::UninitializedErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo UninitializedErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::UninitializedError::InstanceType),
    0, 0, 0, 0,
    "UninitializedError", "", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo UninitializedErrorCI = {
    &UninitializedErrorTI,
    ClassTraits::fl::UninitializedError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

URIError::URIError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> URIError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) URIError(vm, AS3::fl::URIErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::URIErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo URIErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::URIError::InstanceType),
    0, 0, 0, 0,
    "URIError", "", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo URIErrorCI = {
    &URIErrorTI,
    ClassTraits::fl::URIError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes {

UserDefined::~UserDefined() {}

}}}}  // namespace Scaleform::GFx::AS3::Classes

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {

UserDefined::~UserDefined() {}

CheckResult UserDefined::RegisterSlots() {
    if (!AddSlots(class_info.GetStaticInfo(), *File, GetFixedMemSize()))
        return CheckResult(false);
    return CheckResult(true);
}

unsigned int UserDefined::GetFixedMemSize() const {
    return 80;
}

CheckResult UserDefined::SetupSlotValues(Object &arObject) const {
    return Traits::SetupSlotValues(*File, class_info.GetStaticInfo(), arObject);
}

}}}}  // namespace Scaleform::GFx::AS3::ClassTraits

Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript *Scaleform::GFx::AS3::ClassTraits::UserDefined::GetGlobalObjectScript() const {
    return GetInstanceTraits().GetGlobalObjectScript();
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {

VMAbcFile *UserDefined::GetFilePtr() const {
    return File;
}

}}}}  // namespace Scaleform::GFx::AS3::ClassTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

void UserDefined::SetScript(Instances::fl::GlobalObjectScript &arGlobalObjectScript) {
    Script.SetPtr(&arGlobalObjectScript);
}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

VerifyError::VerifyError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> VerifyError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) VerifyError(vm, AS3::fl::VerifyErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::VerifyErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo VerifyErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl::VerifyError::InstanceType),
    0, 0, 0, 0,
    "VerifyError", "", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo VerifyErrorCI = {
    &VerifyErrorTI,
    ClassTraits::fl::VerifyError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 {

NamespaceArray::~NamespaceArray() {}

bool NamespaceArray::Find(const Instances::fl::Namespace &arNamespace) const {
    unsigned __int64 uiSize = Namespaces.GetSize();
    for (unsigned __int64 i = 0; i < uiSize; ++i) {
        if (Namespaces[i]->GetUri().GetNode() == arNamespace.GetUri().GetNode() &&
            StrictEqual(Namespaces[i]->GetPrefix(), arNamespace.GetPrefix()))
            return true;
    }
    return false;
}

void XMLParser::DeclExpatCallback(void *apBuffer, const char *apString, const char *apString2, int aiValue) {
    static_cast<XMLParser *>(apBuffer)->SetNodeKind(kDecl);
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::XMLParser::EndDoctypeDeclExpatCallback(void *userData) {
    static_cast<XMLParser *>(userData)->KindStack.PopBack(1);
}

namespace Scaleform { namespace GFx { namespace AS3 {

void XMLParser::DefaultExpatCallback(void *apBuffer, const char *apString, int aiValue) {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

EmptyCallBack::~EmptyCallBack() {}

EmptyCallBack::EmptyCallBack(XMLElement &arXMLElement) : XMLElement::CallBack(arXMLElement) {}

bool EmptyCallBack::Call(unsigned __int64 aiValue) {
    return false;
}

AttrGetFirst::~AttrGetFirst() {}

AttrGetFirst::AttrGetFirst(XMLElement &arXMLElement) : XMLElement::CallBack(arXMLElement) {}

const SPtr<XML> &AttrGetFirst::GetFirst() const {
    return First;
}

ChildGetFirst::~ChildGetFirst() {}

ChildGetFirst::ChildGetFirst(XMLElement &arXMLElement) : XMLElement::CallBack(arXMLElement) {}

bool ChildGetFirst::Call(unsigned __int64 aiValue) {
    if (!First)
        First.SetPtr(Element.GetElementChildren()[aiValue]);
    return true;
}

const SPtr<XML> &ChildGetFirst::GetFirst() const {
    return First;
}

ChildGet::~ChildGet() {}

ChildGet::ChildGet(XMLElement &arXMLElement, XMLList &arXMLList) : XMLElement::CallBack(arXMLElement), List(arXMLList) {}

AttrGet::~AttrGet() {}

AttrGet::AttrGet(XMLElement &arXMLElement, XMLList &arXMLList) : XMLElement::CallBack(arXMLElement), List(arXMLList) {}

XMLElement::~XMLElement() {}

XML::Kind XMLElement::GetKind() const {
    return XML::kElement;
}

Namespace &XMLElement::GetCurrNamespace() const {
    return *Ns;
}

const ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> *XMLElement::GetInScopeNamespaces() const {
    return &Namespaces;
}

CheckResult XMLElement::AppendChild(const Value &result) {
    return InsertChildAt(Children.GetSize(), result);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

void Scaleform::GFx::AS3::Instances::fl::XMLElement::GetAttributes(Scaleform::GFx::AS3::Instances::fl::XMLList &list) {
    unsigned __int64 count = Attrs.GetSize();
    for (unsigned __int64 i = 0; i < count; ++i)
        list.List.PushBack(AS3::SPtr<XML>(Attrs.GetDataPtr()[i]));
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void XMLElement::ToString(StringBuffer &arStringBuffer, long aiValue) {
    if (XMLElement::HasSimpleContent()) {
        unsigned __int64 uiSize = Children.GetSize();
        for (unsigned __int64 i = 0; i < uiSize; ++i) {
            XML *pXML = Children[i];
            if (pXML->GetKind() == XML::kText)
                pXML->ToString(arStringBuffer, aiValue);
        }
    } else {
        ToXMLString(arStringBuffer, aiValue, 0, 0);
    }
}

bool XMLElement::HasSimpleContent() const {
    unsigned __int64 uiSize = Children.GetSize();
    for (unsigned __int64 i = 0; i < uiSize; ++i) {
        if (Children[i]->GetKind() == XML::kElement)
            return false;
    }
    return true;
}

const Namespace &XMLElement::GetNamespace() const {
    return *Ns;
}

void XMLElement::SetNamespace(Namespace &arNamespace) {
    Ns.SetPtr(&arNamespace);
    unsigned __int64 uiSize = Attrs.GetSize();
    for (unsigned __int64 i = 0; i < uiSize; ++i)
        Attrs[i]->SetNamespace(arNamespace);
}

void XMLElement::SetNamespace2(Namespace &arNamespace) {
    Ns.SetPtr(&arNamespace);
}

XML::Kind XMLText::GetKind() const {
    return XML::kText;
}

bool XMLText::HasSimpleContent() const {
    return true;
}

XMLAttr::~XMLAttr() {}

XML::Kind XMLAttr::GetKind() const {
    return XML::kAttr;
}

Namespace &XMLAttr::GetCurrNamespace() const {
    return *Ns;
}

void XMLAttr::SetNamespace(Namespace &arNamespace) {
    Ns.SetPtr(&arNamespace);
}

void XMLAttr::SetNamespace2(Namespace &arNamespace) {
    Ns.SetPtr(&arNamespace);
}

void XMLAttr::ToXMLString(StringBuffer &arStringBuffer, long aiValue, const NamespaceArray *apNamespaceArray,
                          const NamespaceArray *apNamespaceArray2) {
    XML::EscapeAttributeValue(arStringBuffer, Data);
}

bool XMLAttr::HasSimpleContent() const {
    return true;
}

const Namespace &XMLAttr::GetNamespace() const {
    return *Ns;
}

XML::Kind XMLProcInstr::GetKind() const {
    return XML::kInstruction;
}

XML::Kind XMLComment::GetKind() const {
    return XML::kComment;
}

void XMLComment::ToString(StringBuffer &arStringBuffer, long aiValue) {
    ToXMLString(arStringBuffer, aiValue, 0, 0);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
Value GetMethodDefArg<Classes::fl::XML, 2, 0, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Classes::fl::XML, 3, 0, const Value &>(StringManager &) {
    return Value::GetNull();
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_prototypeGet, SPtr<Instances::fl::XMLList>> TFunc_Instances_XML_prototypeGet;
typedef ThunkFunc1<Instances::fl::XML, Instances::fl::XML::mid_prototypeSet, const Value, const Value &> TFunc_Instances_XML_prototypeSet;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3toString, ASString> TFunc_Instances_XML_AS3toString;
typedef ThunkFunc1<Instances::fl::XML, Instances::fl::XML::mid_AS3hasOwnProperty, bool, const ASString &>
    TFunc_Instances_XML_AS3hasOwnProperty;
typedef ThunkFunc2<Instances::fl::XML, Instances::fl::XML::mid_AS3propertyIsEnumerable, Value, unsigned int, const Value *>
    TFunc_Instances_XML_AS3propertyIsEnumerable;
typedef ThunkFunc1<Instances::fl::XML, Instances::fl::XML::mid_AS3addNamespace, SPtr<Instances::fl::XML>, const Value &>
    TFunc_Instances_XML_AS3addNamespace;
typedef ThunkFunc1<Instances::fl::XML, Instances::fl::XML::mid_AS3appendChild, SPtr<Instances::fl::XML>, const Value &>
    TFunc_Instances_XML_AS3appendChild;
typedef ThunkFunc1<Instances::fl::XML, Instances::fl::XML::mid_AS3attribute, SPtr<Instances::fl::XMLList>, const Value &>
    TFunc_Instances_XML_AS3attribute;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3attributes, SPtr<Instances::fl::XMLList>>
    TFunc_Instances_XML_AS3attributes;
typedef ThunkFunc1<Instances::fl::XML, Instances::fl::XML::mid_AS3child, SPtr<Instances::fl::XMLList>, const Value &>
    TFunc_Instances_XML_AS3child;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3childIndex, long> TFunc_Instances_XML_AS3childIndex;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3children, SPtr<Instances::fl::XMLList>> TFunc_Instances_XML_AS3children;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3comments, SPtr<Instances::fl::XMLList>> TFunc_Instances_XML_AS3comments;
typedef ThunkFunc1<Instances::fl::XML, Instances::fl::XML::mid_AS3contains, bool, const Value &> TFunc_Instances_XML_AS3contains;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3copy, SPtr<Instances::fl::XML>> TFunc_Instances_XML_AS3copy;
typedef ThunkFunc2<Instances::fl::XML, Instances::fl::XML::mid_AS3descendants, Value, unsigned int, const Value *>
    TFunc_Instances_XML_AS3descendants;
typedef ThunkFunc2<Instances::fl::XML, Instances::fl::XML::mid_AS3elements, Value, unsigned int, const Value *>
    TFunc_Instances_XML_AS3elements;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3hasComplexContent, bool> TFunc_Instances_XML_AS3hasComplexContent;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3hasSimpleContent, bool> TFunc_Instances_XML_AS3hasSimpleContent;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3inScopeNamespaces, SPtr<Instances::fl::Array>>
    TFunc_Instances_XML_AS3inScopeNamespaces;
typedef ThunkFunc2<Instances::fl::XML, Instances::fl::XML::mid_AS3insertChildAfter, Value, const Value &, const Value &>
    TFunc_Instances_XML_AS3insertChildAfter;
typedef ThunkFunc2<Instances::fl::XML, Instances::fl::XML::mid_AS3insertChildBefore, Value, const Value &, const Value &>
    TFunc_Instances_XML_AS3insertChildBefore;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3length, long> TFunc_Instances_XML_AS3length;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3localName, ASString> TFunc_Instances_XML_AS3localName;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3name, SPtr<Instances::fl::QName>> TFunc_Instances_XML_AS3name;
typedef ThunkFunc2<Instances::fl::XML, Instances::fl::XML::mid_AS3namespace_, Value, unsigned int, const Value *>
    TFunc_Instances_XML_AS3namespace_;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3namespaceDeclarations, SPtr<Instances::fl::Array>>
    TFunc_Instances_XML_AS3namespaceDeclarations;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3nodeKind, ASString> TFunc_Instances_XML_AS3nodeKind;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3normalize, SPtr<Instances::fl::XML>> TFunc_Instances_XML_AS3normalize;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3parent, Value> TFunc_Instances_XML_AS3parent;
typedef ThunkFunc2<Instances::fl::XML, Instances::fl::XML::mid_AS3processingInstructions, Value, unsigned int, const Value *>
    TFunc_Instances_XML_AS3processingInstructions;
typedef ThunkFunc1<Instances::fl::XML, Instances::fl::XML::mid_AS3prependChild, SPtr<Instances::fl::XML>, const Value &>
    TFunc_Instances_XML_AS3prependChild;
typedef ThunkFunc1<Instances::fl::XML, Instances::fl::XML::mid_AS3removeNamespace, SPtr<Instances::fl::XML>, const Value &>
    TFunc_Instances_XML_AS3removeNamespace;
typedef ThunkFunc2<Instances::fl::XML, Instances::fl::XML::mid_AS3replace, SPtr<Instances::fl::XML>, const Value &, const Value &>
    TFunc_Instances_XML_AS3replace;
typedef ThunkFunc1<Instances::fl::XML, Instances::fl::XML::mid_AS3setChildren, SPtr<Instances::fl::XML>, const Value &>
    TFunc_Instances_XML_AS3setChildren;
typedef ThunkFunc1<Instances::fl::XML, Instances::fl::XML::mid_AS3setLocalName, const Value, const Value &>
    TFunc_Instances_XML_AS3setLocalName;
typedef ThunkFunc1<Instances::fl::XML, Instances::fl::XML::mid_AS3setName, const Value, const Value &> TFunc_Instances_XML_AS3setName;
typedef ThunkFunc1<Instances::fl::XML, Instances::fl::XML::mid_AS3setNamespace, const Value, const Value &>
    TFunc_Instances_XML_AS3setNamespace;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3text, SPtr<Instances::fl::XMLList>> TFunc_Instances_XML_AS3text;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3toXMLString, ASString> TFunc_Instances_XML_AS3toXMLString;
typedef ThunkFunc0<Instances::fl::XML, Instances::fl::XML::mid_AS3valueOf, SPtr<Instances::fl::XML>> TFunc_Instances_XML_AS3valueOf;

template <> const TFunc_Instances_XML_prototypeGet::TMethod TFunc_Instances_XML_prototypeGet::Method = &Instances::fl::XML::prototypeGet;
template <> const TFunc_Instances_XML_prototypeSet::TMethod TFunc_Instances_XML_prototypeSet::Method = &Instances::fl::XML::prototypeSet;
template <> const TFunc_Instances_XML_AS3toString::TMethod TFunc_Instances_XML_AS3toString::Method = &Instances::fl::XML::AS3toString;
template <> const TFunc_Instances_XML_AS3hasOwnProperty::TMethod TFunc_Instances_XML_AS3hasOwnProperty::Method
    = &Instances::fl::XML::AS3hasOwnProperty;
template <> const TFunc_Instances_XML_AS3propertyIsEnumerable::TMethod TFunc_Instances_XML_AS3propertyIsEnumerable::Method
    = &Instances::fl::XML::AS3propertyIsEnumerable;
template <> const TFunc_Instances_XML_AS3addNamespace::TMethod TFunc_Instances_XML_AS3addNamespace::Method
    = &Instances::fl::XML::AS3addNamespace;
template <> const TFunc_Instances_XML_AS3appendChild::TMethod TFunc_Instances_XML_AS3appendChild::Method
    = &Instances::fl::XML::AS3appendChild;
template <> const TFunc_Instances_XML_AS3attribute::TMethod TFunc_Instances_XML_AS3attribute::Method = &Instances::fl::XML::AS3attribute;
template <> const TFunc_Instances_XML_AS3attributes::TMethod TFunc_Instances_XML_AS3attributes::Method = &Instances::fl::XML::AS3attributes;
template <> const TFunc_Instances_XML_AS3child::TMethod TFunc_Instances_XML_AS3child::Method = &Instances::fl::XML::AS3child;
template <> const TFunc_Instances_XML_AS3childIndex::TMethod TFunc_Instances_XML_AS3childIndex::Method = &Instances::fl::XML::AS3childIndex;
template <> const TFunc_Instances_XML_AS3children::TMethod TFunc_Instances_XML_AS3children::Method = &Instances::fl::XML::AS3children;
template <> const TFunc_Instances_XML_AS3comments::TMethod TFunc_Instances_XML_AS3comments::Method = &Instances::fl::XML::AS3comments;
template <> const TFunc_Instances_XML_AS3contains::TMethod TFunc_Instances_XML_AS3contains::Method = &Instances::fl::XML::AS3contains;
template <> const TFunc_Instances_XML_AS3copy::TMethod TFunc_Instances_XML_AS3copy::Method = &Instances::fl::XML::AS3copy;
template <> const TFunc_Instances_XML_AS3descendants::TMethod TFunc_Instances_XML_AS3descendants::Method
    = &Instances::fl::XML::AS3descendants;
template <> const TFunc_Instances_XML_AS3elements::TMethod TFunc_Instances_XML_AS3elements::Method = &Instances::fl::XML::AS3elements;
template <> const TFunc_Instances_XML_AS3hasComplexContent::TMethod TFunc_Instances_XML_AS3hasComplexContent::Method
    = &Instances::fl::XML::AS3hasComplexContent;
template <> const TFunc_Instances_XML_AS3hasSimpleContent::TMethod TFunc_Instances_XML_AS3hasSimpleContent::Method
    = &Instances::fl::XML::AS3hasSimpleContent;
template <> const TFunc_Instances_XML_AS3inScopeNamespaces::TMethod TFunc_Instances_XML_AS3inScopeNamespaces::Method
    = &Instances::fl::XML::AS3inScopeNamespaces;
template <> const TFunc_Instances_XML_AS3insertChildAfter::TMethod TFunc_Instances_XML_AS3insertChildAfter::Method
    = &Instances::fl::XML::AS3insertChildAfter;
template <> const TFunc_Instances_XML_AS3insertChildBefore::TMethod TFunc_Instances_XML_AS3insertChildBefore::Method
    = &Instances::fl::XML::AS3insertChildBefore;
template <> const TFunc_Instances_XML_AS3length::TMethod TFunc_Instances_XML_AS3length::Method = &Instances::fl::XML::AS3length;
template <> const TFunc_Instances_XML_AS3localName::TMethod TFunc_Instances_XML_AS3localName::Method = &Instances::fl::XML::AS3localName;
template <> const TFunc_Instances_XML_AS3name::TMethod TFunc_Instances_XML_AS3name::Method = &Instances::fl::XML::AS3name;
template <> const TFunc_Instances_XML_AS3namespace_::TMethod TFunc_Instances_XML_AS3namespace_::Method = &Instances::fl::XML::AS3namespace_;
template <> const TFunc_Instances_XML_AS3namespaceDeclarations::TMethod TFunc_Instances_XML_AS3namespaceDeclarations::Method
    = &Instances::fl::XML::AS3namespaceDeclarations;
template <> const TFunc_Instances_XML_AS3nodeKind::TMethod TFunc_Instances_XML_AS3nodeKind::Method = &Instances::fl::XML::AS3nodeKind;
template <> const TFunc_Instances_XML_AS3normalize::TMethod TFunc_Instances_XML_AS3normalize::Method = &Instances::fl::XML::AS3normalize;
template <> const TFunc_Instances_XML_AS3parent::TMethod TFunc_Instances_XML_AS3parent::Method = &Instances::fl::XML::AS3parent;
template <> const TFunc_Instances_XML_AS3processingInstructions::TMethod TFunc_Instances_XML_AS3processingInstructions::Method
    = &Instances::fl::XML::AS3processingInstructions;
template <> const TFunc_Instances_XML_AS3prependChild::TMethod TFunc_Instances_XML_AS3prependChild::Method
    = &Instances::fl::XML::AS3prependChild;
template <> const TFunc_Instances_XML_AS3removeNamespace::TMethod TFunc_Instances_XML_AS3removeNamespace::Method
    = &Instances::fl::XML::AS3removeNamespace;
template <> const TFunc_Instances_XML_AS3replace::TMethod TFunc_Instances_XML_AS3replace::Method = &Instances::fl::XML::AS3replace;
template <> const TFunc_Instances_XML_AS3setChildren::TMethod TFunc_Instances_XML_AS3setChildren::Method
    = &Instances::fl::XML::AS3setChildren;
template <> const TFunc_Instances_XML_AS3setLocalName::TMethod TFunc_Instances_XML_AS3setLocalName::Method
    = &Instances::fl::XML::AS3setLocalName;
template <> const TFunc_Instances_XML_AS3setName::TMethod TFunc_Instances_XML_AS3setName::Method = &Instances::fl::XML::AS3setName;
template <> const TFunc_Instances_XML_AS3setNamespace::TMethod TFunc_Instances_XML_AS3setNamespace::Method
    = &Instances::fl::XML::AS3setNamespace;
template <> const TFunc_Instances_XML_AS3text::TMethod TFunc_Instances_XML_AS3text::Method = &Instances::fl::XML::AS3text;
template <> const TFunc_Instances_XML_AS3toXMLString::TMethod TFunc_Instances_XML_AS3toXMLString::Method
    = &Instances::fl::XML::AS3toXMLString;
template <> const TFunc_Instances_XML_AS3valueOf::TMethod TFunc_Instances_XML_AS3valueOf::Method = &Instances::fl::XML::AS3valueOf;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void XML::prototypeSet(const Value &result, const Value &value) {}

void XML::AS3hasOwnProperty(bool &arValue, const ASString &arASString) {
    arValue = HasOwnProperty(arASString);
}

void XML::AS3appendChild(SPtr<XML> &arSPtr, const Value &arValue) {
    AppendChild(arValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

void Scaleform::GFx::AS3::Instances::fl::XML::AS3childIndex(long &result) {
    result = -1;
    int iValue;
    if (GetChildIndex(*reinterpret_cast<unsigned __int64 *>(&iValue)))
        result = iValue;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void XML::AS3hasComplexContent(bool &result) {
    result = !HasSimpleContent();
}

void XML::AS3hasSimpleContent(bool &result) {
    result = HasSimpleContent();
}

void XML::AS3length(long &result) {
    result = 1;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

void Scaleform::GFx::AS3::Instances::fl::XML::AS3name(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::QName> &result) {
    result = GetQName();
}

void Scaleform::GFx::AS3::Instances::fl::XML::AS3nodeKind(Scaleform::GFx::ASString &out) {
    const char *name = 0;
    switch (GetKind()) {
    case kElement:
        name = "element";
        break;
    case kText:
        name = "text";
        break;
    case kComment:
        name = "comment";
        break;
    case kInstruction:
        name = "processing-instruction";
        break;
    case kAttr:
        name = "attribute";
        break;
    }
    out = name;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void XML::AS3normalize(SPtr<XML> &arSPtr) {
    Normalize();
    arSPtr.SetPtr(this);
}

void XML::AS3removeNamespace(SPtr<XML> &arSPtr, const Value &arValue) {
    arSPtr.SetPtr(RemoveNamespace(arValue));
}

void XML::AS3setChildren(SPtr<XML> &arSPtr, const Value &arValue) {
    SetChildren(arValue);
    arSPtr.SetPtr(this);
}

void XML::AS3valueOf(SPtr<XML> &arSPtr) {
    arSPtr.SetPtr(this);
}

SPtr<XMLList> XML::prototypeGet() {
    SPtr<XMLList> result;
    prototypeGet(result);
    return result;
}

SPtr<XMLList> XML::AS3attribute(const Value &value) {
    SPtr<XMLList> result;
    AS3attribute(result, value);
    return result;
}

SPtr<XMLList> XML::AS3attributes() {
    SPtr<XMLList> result;
    AS3attributes(result);
    return result;
}

SPtr<XMLList> XML::AS3child(const Value &value) {
    SPtr<XMLList> result;
    AS3child(result, value);
    return result;
}

SPtr<XMLList> XML::AS3children() {
    SPtr<XMLList> result;
    AS3children(result);
    return result;
}

SPtr<XMLList> XML::AS3comments() {
    SPtr<XMLList> result;
    AS3comments(result);
    return result;
}

SPtr<Array> XML::AS3inScopeNamespaces() {
    SPtr<Array> result;
    AS3inScopeNamespaces(result);
    return result;
}

SPtr<QName> XML::AS3name() {
    SPtr<QName> result;
    AS3name(result);
    return result;
}

SPtr<Array> XML::AS3namespaceDeclarations() {
    SPtr<Array> result;
    AS3namespaceDeclarations(result);
    return result;
}

SPtr<XMLList> XML::AS3text() {
    SPtr<XMLList> result;
    AS3text(result);
    return result;
}

XML::~XML() {}

void XML::ForEachChild_GC(Collector *prcc, GcOp op) const {
    Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, Parent, op);
}

XML::Kind XML::GetKind() const {
    return kNone;
}

Boolean3 XML::EqualsInternal(const XML &arXML) {
    if (this == &arXML)
        return true3;
    XML::Kind eKind = arXML.GetKind();
    if (GetKind() != eKind)
        return false3;
    return Text.GetNode() != arXML.Text.GetNode() ? false3 : undefined3;
}

bool XML::HasSimpleContent() const {
    return false;
}

bool XML::HasOwnProperty(const ASString &arASString) {
    return false;
}

const ASString &XML::GetName() const {
    return Text;
}

void XML::GetChildren(XMLList &arXMLList, const Multiname &arMultiname) {}

CheckResult XML::GetChildIndex(unsigned __int64 &arValue) const {
    return CheckResult(false);
}

void XML::GetDescendants(XMLList &arXMLList, const Multiname &arMultiname) {}

CheckResult XML::InsertChildAt(unsigned __int64 aiValue, const Value &arValue) {
    return CheckResult(false);
}

CheckResult XML::InsertChildAfter(const Value &result, const Value &arValue2) {
    return CheckResult(false);
}

CheckResult XML::InsertChildBefore(const Value &result, const Value &arValue2) {
    return CheckResult(false);
}

void XML::DeleteChildren(XML *apXML) {}

void XML::DeleteByIndex(unsigned __int64 aiValue) {}

const ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> *XML::GetInScopeNamespaces() const {
    return 0;
}

void XML::AddInScopeNamespace(const Namespace &arNamespace) {}

void XML::AppendChild(const SPtr<XML> &arSPtr) {}

CheckResult XML::AppendChild(const Value &result) {
    return CheckResult(true);
}

void XML::GetAttributes(XMLList &arXMLList) {}

void XML::GetChildren(XMLList &arXMLList, XML::Kind aeKind, const ASString *apASString) {}

SPtr<QName> XML::GetQName() {
    return SPtr<QName>(0);
}

void XML::Normalize() {}

void XML::ResolveNamespaces(HashSetDH<ASString, FixedSizeHash<ASString>, FixedSizeHash<ASString>, 2,
                            HashsetCachedEntry<ASString, FixedSizeHash<ASString> > > &arHashSetDH, XML *apXML) const {}

XML *XML::RemoveNamespace(const Value &result) {
    return this;
}

CheckResult XML::Replace(const Multiname &arMultiname, const Value &arValue) {
    return CheckResult(true);
}

CheckResult XML::AS3Replace(const Multiname &arMultiname, const Value &arValue) {
    return CheckResult(true);
}

void XML::SetChildren(const Value &result) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

void Scaleform::GFx::AS3::Instances::fl::XML::AppendIdent(Scaleform::StringBuffer &buf, long ident) {
    while (ident) {
        long n = ident < 10 ? ident : 10;
        buf.AppendString(offsets[n], n);
        ident -= n;
    }
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

CheckResult XML::DeleteProperty(const Multiname &arMultiname) {
    return Object::DeleteProperty(arMultiname);
}

void XML::SetNamespace(Namespace &arNamespace) {}

void XML::SetNamespace2(Namespace &arNamespace) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *XML::tit[60] = {
    &AS3::fl::XMLListTI,
    NULL, &AS3::fl::ObjectTI,
    &AS3::fl::StringTI,
    &AS3::fl::BooleanTI, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::XMLTI, NULL,
    &AS3::fl::XMLTI, NULL,
    &AS3::fl::XMLListTI, NULL,
    &AS3::fl::XMLListTI,
    &AS3::fl::XMLListTI, NULL,
    &AS3::fl::int_TI,
    &AS3::fl::XMLListTI,
    &AS3::fl::XMLListTI,
    &AS3::fl::BooleanTI, NULL,
    &AS3::fl::XMLTI,
    &AS3::fl::XMLListTI,
    &AS3::fl::XMLListTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::ArrayTI,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    &AS3::fl::int_TI,
    &AS3::fl::StringTI,
    &AS3::fl::QNameTI,
    NULL,
    &AS3::fl::ArrayTI,
    &AS3::fl::StringTI,
    &AS3::fl::XMLTI,
    NULL,
    &AS3::fl::XMLListTI,
    &AS3::fl::XMLTI, NULL,
    &AS3::fl::XMLTI, NULL,
    &AS3::fl::XMLTI, NULL, NULL,
    &AS3::fl::XMLTI, NULL,
    NULL, NULL,
    NULL, NULL,
    NULL, NULL,
    &AS3::fl::XMLListTI,
    &AS3::fl::StringTI,
    &AS3::fl::XMLTI,
};

const ThunkInfo XML::ti[41] = {
    {TFunc_Instances_XML_prototypeGet::Func, &XML::tit[0], "prototype", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_prototypeSet::Func, &XML::tit[1], "prototype", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XML_AS3toString::Func, &XML::tit[3], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3hasOwnProperty::Func, &XML::tit[4], "hasOwnProperty", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XML_AS3propertyIsEnumerable::Func, &XML::tit[6], "propertyIsEnumerable", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_XML_AS3addNamespace::Func, &XML::tit[7], "addNamespace", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XML_AS3appendChild::Func, &XML::tit[9], "appendChild", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XML_AS3attribute::Func, &XML::tit[11], "attribute", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XML_AS3attributes::Func, &XML::tit[13], "attributes", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3child::Func, &XML::tit[14], "child", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XML_AS3childIndex::Func, &XML::tit[16], "childIndex", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3children::Func, &XML::tit[17], "children", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3comments::Func, &XML::tit[18], "comments", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3contains::Func, &XML::tit[19], "contains", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XML_AS3copy::Func, &XML::tit[21], "copy", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3descendants::Func, &XML::tit[22], "descendants", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1,
     0, NULL},
    {TFunc_Instances_XML_AS3elements::Func, &XML::tit[23], "elements", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_XML_AS3hasComplexContent::Func, &XML::tit[24], "hasComplexContent", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_XML_AS3hasSimpleContent::Func, &XML::tit[25], "hasSimpleContent", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3inScopeNamespaces::Func, &XML::tit[26], "inScopeNamespaces", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_XML_AS3insertChildAfter::Func, &XML::tit[27], "insertChildAfter", NS_AS3, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_XML_AS3insertChildBefore::Func, &XML::tit[30], "insertChildBefore", NS_AS3, Abc::NS_Public, CT_Method, 2, 2, 0, 0,
     NULL},
    {TFunc_Instances_XML_AS3length::Func, &XML::tit[33], "length", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3localName::Func, &XML::tit[34], "localName", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3name::Func, &XML::tit[35], "name", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3namespace_::Func, &XML::tit[36], "namespace", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1, 0,
     NULL},
    {TFunc_Instances_XML_AS3namespaceDeclarations::Func, &XML::tit[37], "namespaceDeclarations", NS_AS3, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_XML_AS3nodeKind::Func, &XML::tit[38], "nodeKind", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3normalize::Func, &XML::tit[39], "normalize", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3parent::Func, &XML::tit[40], "parent", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3processingInstructions::Func, &XML::tit[41], "processingInstructions", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_XML_AS3prependChild::Func, &XML::tit[42], "prependChild", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XML_AS3removeNamespace::Func, &XML::tit[44], "removeNamespace", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XML_AS3replace::Func, &XML::tit[46], "replace", NS_AS3, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_XML_AS3setChildren::Func, &XML::tit[49], "setChildren", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XML_AS3setLocalName::Func, &XML::tit[51], "setLocalName", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XML_AS3setName::Func, &XML::tit[53], "setName", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XML_AS3setNamespace::Func, &XML::tit[55], "setNamespace", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XML_AS3text::Func, &XML::tit[57], "text", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3toXMLString::Func, &XML::tit[58], "toXMLString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XML_AS3valueOf::Func, &XML::tit[59], "valueOf", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

XML::XML(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_XML);
}

void XML::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<XML &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

XML::XML(ClassTraits::Traits &arTraits) : Class(arTraits), ignoreComments(true), ignoreProcessingInstructions(true),
         ignoreWhitespace(true), prettyPrinting(true), prettyIndent(2) {}

void XML::settings(SPtr<Instances::fl::Object> &arSPtr) {
    AS3settings(arSPtr);
}

void XML::setSettings(const Value &result, const Value &arValue2) {
    AS3setSettings(result, arValue2);
}

void XML::defaultSettings(SPtr<Instances::fl::Object> &arSPtr) {
    AS3defaultSettings(arSPtr);
}

void XML::SetDefaultValues() {
    ignoreComments = true;
    ignoreProcessingInstructions = true;
    ignoreWhitespace = true;
    prettyPrinting = true;
    prettyIndent = 2;
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Classes::fl::XML, Classes::fl::XML::mid_AS3settings, SPtr<Instances::fl::Object>> TFunc_Classes_XML_AS3settings;
typedef ThunkFunc0<Classes::fl::XML, Classes::fl::XML::mid_settings, SPtr<Instances::fl::Object>> TFunc_Classes_XML_settings;
typedef ThunkFunc1<Classes::fl::XML, Classes::fl::XML::mid_AS3setSettings, const Value, const Value &> TFunc_Classes_XML_AS3setSettings;
typedef ThunkFunc1<Classes::fl::XML, Classes::fl::XML::mid_setSettings, const Value, const Value &> TFunc_Classes_XML_setSettings;
typedef ThunkFunc0<Classes::fl::XML, Classes::fl::XML::mid_AS3defaultSettings, SPtr<Instances::fl::Object>>
    TFunc_Classes_XML_AS3defaultSettings;
typedef ThunkFunc0<Classes::fl::XML, Classes::fl::XML::mid_defaultSettings, SPtr<Instances::fl::Object>> TFunc_Classes_XML_defaultSettings;

template <> const TFunc_Classes_XML_AS3settings::TMethod TFunc_Classes_XML_AS3settings::Method = &Classes::fl::XML::AS3settings;
template <> const TFunc_Classes_XML_settings::TMethod TFunc_Classes_XML_settings::Method = &Classes::fl::XML::settings;
template <> const TFunc_Classes_XML_AS3setSettings::TMethod TFunc_Classes_XML_AS3setSettings::Method = &Classes::fl::XML::AS3setSettings;
template <> const TFunc_Classes_XML_setSettings::TMethod TFunc_Classes_XML_setSettings::Method = &Classes::fl::XML::setSettings;
template <> const TFunc_Classes_XML_AS3defaultSettings::TMethod TFunc_Classes_XML_AS3defaultSettings::Method
    = &Classes::fl::XML::AS3defaultSettings;
template <> const TFunc_Classes_XML_defaultSettings::TMethod TFunc_Classes_XML_defaultSettings::Method = &Classes::fl::XML::defaultSettings;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

const TypeInfo *XML::tit[8] = {
    &AS3::fl::ObjectTI,
    &AS3::fl::ObjectTI,
    NULL, &AS3::fl::ObjectTI,
    NULL, &AS3::fl::ObjectTI,
    &AS3::fl::ObjectTI,
    &AS3::fl::ObjectTI,
};

const ThunkInfo XML::ti[6] = {
    {TFunc_Classes_XML_AS3settings::Func, &XML::tit[0], "settings", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Classes_XML_settings::Func, &XML::tit[1], "settings", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Classes_XML_AS3setSettings::Func, &XML::tit[2], "setSettings", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {TFunc_Classes_XML_setSettings::Func, &XML::tit[4], "setSettings", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {TFunc_Classes_XML_AS3defaultSettings::Func, &XML::tit[6], "defaultSettings", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Classes_XML_defaultSettings::Func, &XML::tit[7], "defaultSettings", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

const MemberInfo XML::mi[5] = {
    {"ignoreComments", NULL, offsetof(Classes::fl::XML, ignoreComments), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"ignoreProcessingInstructions", NULL, offsetof(Classes::fl::XML, ignoreProcessingInstructions), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"ignoreWhitespace", NULL, offsetof(Classes::fl::XML, ignoreWhitespace), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"prettyPrinting", NULL, offsetof(Classes::fl::XML, prettyPrinting), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
    {"prettyIndent", NULL, offsetof(Classes::fl::XML, prettyIndent), Abc::NS_Public, SlotInfo::BT_Int, 0},
};

XML::XML(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_XML);
}

Pickable<Traits> XML::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) XML(vm, AS3::fl::XMLCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::XMLCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo XMLTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject | TypeInfo::Final,
    sizeof(ClassTraits::fl::XML::InstanceType),
    6, 5, 41, 0,
    "XML", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo XMLCI = {
    &XMLTI,
    ClassTraits::fl::XML::MakeClassTraits,
    ClassTraits::fl::XML::ti,
    ClassTraits::fl::XML::mi,
    InstanceTraits::fl::XML::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_prototypeGet, SPtr<Instances::fl::XMLList>>
    TFunc_Instances_XMLList_prototypeGet;
typedef ThunkFunc1<Instances::fl::XMLList, Instances::fl::XMLList::mid_prototypeSet, const Value, const Value &>
    TFunc_Instances_XMLList_prototypeSet;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3length, long> TFunc_Instances_XMLList_AS3length;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3toString, ASString> TFunc_Instances_XMLList_AS3toString;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3valueOf, SPtr<Instances::fl::XMLList>>
    TFunc_Instances_XMLList_AS3valueOf;
typedef ThunkFunc2<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3propertyIsEnumerable, Value, unsigned int, const Value *>
    TFunc_Instances_XMLList_AS3propertyIsEnumerable;
typedef ThunkFunc1<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3attribute, SPtr<Instances::fl::XMLList>, const Value &>
    TFunc_Instances_XMLList_AS3attribute;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3attributes, SPtr<Instances::fl::XMLList>>
    TFunc_Instances_XMLList_AS3attributes;
typedef ThunkFunc1<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3child, SPtr<Instances::fl::XMLList>, const Value &>
    TFunc_Instances_XMLList_AS3child;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3children, SPtr<Instances::fl::XMLList>>
    TFunc_Instances_XMLList_AS3children;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3comments, SPtr<Instances::fl::XMLList>>
    TFunc_Instances_XMLList_AS3comments;
typedef ThunkFunc1<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3contains, bool, const Value &>
    TFunc_Instances_XMLList_AS3contains;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3copy, SPtr<Instances::fl::XMLList>>
    TFunc_Instances_XMLList_AS3copy;
typedef ThunkFunc2<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3descendants, Value, unsigned int, const Value *>
    TFunc_Instances_XMLList_AS3descendants;
typedef ThunkFunc2<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3elements, Value, unsigned int, const Value *>
    TFunc_Instances_XMLList_AS3elements;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3hasComplexContent, bool>
    TFunc_Instances_XMLList_AS3hasComplexContent;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3hasSimpleContent, bool>
    TFunc_Instances_XMLList_AS3hasSimpleContent;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3name, SPtr<Instances::fl::QName>> TFunc_Instances_XMLList_AS3name;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3normalize, SPtr<Instances::fl::XMLList>>
    TFunc_Instances_XMLList_AS3normalize;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3parent, Value> TFunc_Instances_XMLList_AS3parent;
typedef ThunkFunc2<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3processingInstructions, Value, unsigned int, const Value *>
    TFunc_Instances_XMLList_AS3processingInstructions;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3text, SPtr<Instances::fl::XMLList>>
    TFunc_Instances_XMLList_AS3text;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3toXMLString, ASString> TFunc_Instances_XMLList_AS3toXMLString;
typedef ThunkFunc1<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3addNamespace, SPtr<Instances::fl::XML>, const Value &>
    TFunc_Instances_XMLList_AS3addNamespace;
typedef ThunkFunc1<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3appendChild, SPtr<Instances::fl::XML>, const Value &>
    TFunc_Instances_XMLList_AS3appendChild;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3childIndex, long> TFunc_Instances_XMLList_AS3childIndex;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3inScopeNamespaces, SPtr<Instances::fl::Array>>
    TFunc_Instances_XMLList_AS3inScopeNamespaces;
typedef ThunkFunc2<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3insertChildAfter, Value, const Value &, const Value &>
    TFunc_Instances_XMLList_AS3insertChildAfter;
typedef ThunkFunc2<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3insertChildBefore, Value, const Value &, const Value &>
    TFunc_Instances_XMLList_AS3insertChildBefore;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3nodeKind, ASString> TFunc_Instances_XMLList_AS3nodeKind;
typedef ThunkFunc2<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3namespace_, Value, unsigned int, const Value *>
    TFunc_Instances_XMLList_AS3namespace_;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3localName, ASString> TFunc_Instances_XMLList_AS3localName;
typedef ThunkFunc0<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3namespaceDeclarations, SPtr<Instances::fl::Array>>
    TFunc_Instances_XMLList_AS3namespaceDeclarations;
typedef ThunkFunc1<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3prependChild, SPtr<Instances::fl::XML>, const Value &>
    TFunc_Instances_XMLList_AS3prependChild;
typedef ThunkFunc1<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3removeNamespace, SPtr<Instances::fl::XML>, const Value &>
    TFunc_Instances_XMLList_AS3removeNamespace;
typedef ThunkFunc2<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3replace, SPtr<Instances::fl::XML>, const Value &,
                    const Value &> TFunc_Instances_XMLList_AS3replace;
typedef ThunkFunc1<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3setChildren, SPtr<Instances::fl::XML>, const Value &>
    TFunc_Instances_XMLList_AS3setChildren;
typedef ThunkFunc1<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3setLocalName, const Value, const Value &>
    TFunc_Instances_XMLList_AS3setLocalName;
typedef ThunkFunc1<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3setName, const Value, const Value &>
    TFunc_Instances_XMLList_AS3setName;
typedef ThunkFunc1<Instances::fl::XMLList, Instances::fl::XMLList::mid_AS3setNamespace, const Value, const Value &>
    TFunc_Instances_XMLList_AS3setNamespace;

template <> const TFunc_Instances_XMLList_prototypeGet::TMethod TFunc_Instances_XMLList_prototypeGet::Method
    = &Instances::fl::XMLList::prototypeGet;
template <> const TFunc_Instances_XMLList_prototypeSet::TMethod TFunc_Instances_XMLList_prototypeSet::Method
    = &Instances::fl::XMLList::prototypeSet;
template <> const TFunc_Instances_XMLList_AS3length::TMethod TFunc_Instances_XMLList_AS3length::Method = &Instances::fl::XMLList::AS3length;
template <> const TFunc_Instances_XMLList_AS3toString::TMethod TFunc_Instances_XMLList_AS3toString::Method
    = &Instances::fl::XMLList::AS3toString;
template <> const TFunc_Instances_XMLList_AS3valueOf::TMethod TFunc_Instances_XMLList_AS3valueOf::Method
    = &Instances::fl::XMLList::AS3valueOf;
template <> const TFunc_Instances_XMLList_AS3propertyIsEnumerable::TMethod TFunc_Instances_XMLList_AS3propertyIsEnumerable::Method
    = &Instances::fl::XMLList::AS3propertyIsEnumerable;
template <> const TFunc_Instances_XMLList_AS3attribute::TMethod TFunc_Instances_XMLList_AS3attribute::Method
    = &Instances::fl::XMLList::AS3attribute;
template <> const TFunc_Instances_XMLList_AS3attributes::TMethod TFunc_Instances_XMLList_AS3attributes::Method
    = &Instances::fl::XMLList::AS3attributes;
template <> const TFunc_Instances_XMLList_AS3child::TMethod TFunc_Instances_XMLList_AS3child::Method = &Instances::fl::XMLList::AS3child;
template <> const TFunc_Instances_XMLList_AS3children::TMethod TFunc_Instances_XMLList_AS3children::Method
    = &Instances::fl::XMLList::AS3children;
template <> const TFunc_Instances_XMLList_AS3comments::TMethod TFunc_Instances_XMLList_AS3comments::Method
    = &Instances::fl::XMLList::AS3comments;
template <> const TFunc_Instances_XMLList_AS3contains::TMethod TFunc_Instances_XMLList_AS3contains::Method
    = &Instances::fl::XMLList::AS3contains;
template <> const TFunc_Instances_XMLList_AS3copy::TMethod TFunc_Instances_XMLList_AS3copy::Method = &Instances::fl::XMLList::AS3copy;
template <> const TFunc_Instances_XMLList_AS3descendants::TMethod TFunc_Instances_XMLList_AS3descendants::Method
    = &Instances::fl::XMLList::AS3descendants;
template <> const TFunc_Instances_XMLList_AS3elements::TMethod TFunc_Instances_XMLList_AS3elements::Method
    = &Instances::fl::XMLList::AS3elements;
template <> const TFunc_Instances_XMLList_AS3hasComplexContent::TMethod TFunc_Instances_XMLList_AS3hasComplexContent::Method
    = &Instances::fl::XMLList::AS3hasComplexContent;
template <> const TFunc_Instances_XMLList_AS3hasSimpleContent::TMethod TFunc_Instances_XMLList_AS3hasSimpleContent::Method
    = &Instances::fl::XMLList::AS3hasSimpleContent;
template <> const TFunc_Instances_XMLList_AS3name::TMethod TFunc_Instances_XMLList_AS3name::Method = &Instances::fl::XMLList::AS3name;
template <> const TFunc_Instances_XMLList_AS3normalize::TMethod TFunc_Instances_XMLList_AS3normalize::Method
    = &Instances::fl::XMLList::AS3normalize;
template <> const TFunc_Instances_XMLList_AS3parent::TMethod TFunc_Instances_XMLList_AS3parent::Method = &Instances::fl::XMLList::AS3parent;
template <> const TFunc_Instances_XMLList_AS3processingInstructions::TMethod TFunc_Instances_XMLList_AS3processingInstructions::Method
    = &Instances::fl::XMLList::AS3processingInstructions;
template <> const TFunc_Instances_XMLList_AS3text::TMethod TFunc_Instances_XMLList_AS3text::Method = &Instances::fl::XMLList::AS3text;
template <> const TFunc_Instances_XMLList_AS3toXMLString::TMethod TFunc_Instances_XMLList_AS3toXMLString::Method
    = &Instances::fl::XMLList::AS3toXMLString;
template <> const TFunc_Instances_XMLList_AS3addNamespace::TMethod TFunc_Instances_XMLList_AS3addNamespace::Method
    = &Instances::fl::XMLList::AS3addNamespace;
template <> const TFunc_Instances_XMLList_AS3appendChild::TMethod TFunc_Instances_XMLList_AS3appendChild::Method
    = &Instances::fl::XMLList::AS3appendChild;
template <> const TFunc_Instances_XMLList_AS3childIndex::TMethod TFunc_Instances_XMLList_AS3childIndex::Method
    = &Instances::fl::XMLList::AS3childIndex;
template <> const TFunc_Instances_XMLList_AS3inScopeNamespaces::TMethod TFunc_Instances_XMLList_AS3inScopeNamespaces::Method
    = &Instances::fl::XMLList::AS3inScopeNamespaces;
template <> const TFunc_Instances_XMLList_AS3insertChildAfter::TMethod TFunc_Instances_XMLList_AS3insertChildAfter::Method
    = &Instances::fl::XMLList::AS3insertChildAfter;
template <> const TFunc_Instances_XMLList_AS3insertChildBefore::TMethod TFunc_Instances_XMLList_AS3insertChildBefore::Method
    = &Instances::fl::XMLList::AS3insertChildBefore;
template <> const TFunc_Instances_XMLList_AS3nodeKind::TMethod TFunc_Instances_XMLList_AS3nodeKind::Method
    = &Instances::fl::XMLList::AS3nodeKind;
template <> const TFunc_Instances_XMLList_AS3namespace_::TMethod TFunc_Instances_XMLList_AS3namespace_::Method
    = &Instances::fl::XMLList::AS3namespace_;
template <> const TFunc_Instances_XMLList_AS3localName::TMethod TFunc_Instances_XMLList_AS3localName::Method
    = &Instances::fl::XMLList::AS3localName;
template <> const TFunc_Instances_XMLList_AS3namespaceDeclarations::TMethod TFunc_Instances_XMLList_AS3namespaceDeclarations::Method
    = &Instances::fl::XMLList::AS3namespaceDeclarations;
template <> const TFunc_Instances_XMLList_AS3prependChild::TMethod TFunc_Instances_XMLList_AS3prependChild::Method
    = &Instances::fl::XMLList::AS3prependChild;
template <> const TFunc_Instances_XMLList_AS3removeNamespace::TMethod TFunc_Instances_XMLList_AS3removeNamespace::Method
    = &Instances::fl::XMLList::AS3removeNamespace;
template <> const TFunc_Instances_XMLList_AS3replace::TMethod TFunc_Instances_XMLList_AS3replace::Method
    = &Instances::fl::XMLList::AS3replace;
template <> const TFunc_Instances_XMLList_AS3setChildren::TMethod TFunc_Instances_XMLList_AS3setChildren::Method
    = &Instances::fl::XMLList::AS3setChildren;
template <> const TFunc_Instances_XMLList_AS3setLocalName::TMethod TFunc_Instances_XMLList_AS3setLocalName::Method
    = &Instances::fl::XMLList::AS3setLocalName;
template <> const TFunc_Instances_XMLList_AS3setName::TMethod TFunc_Instances_XMLList_AS3setName::Method
    = &Instances::fl::XMLList::AS3setName;
template <> const TFunc_Instances_XMLList_AS3setNamespace::TMethod TFunc_Instances_XMLList_AS3setNamespace::Method
    = &Instances::fl::XMLList::AS3setNamespace;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

XMLList::XMLList(InstanceTraits::Traits &arTraits) : Object(arTraits), TargetProperty(0) {}

void XMLList::prototypeSet(const Value &result, const Value &value) {}

void XMLList::AS3length(long &result) {
    result = static_cast<long>(List.GetSize());
}

void XMLList::AS3valueOf(SPtr<XMLList> &arSPtr) {
    arSPtr.SetPtr(this);
}

void XMLList::AS3contains(bool &result, const Value &value) {
    result = false;
    if (value.IsObject() && IsXMLObject(value.GetObject())) {
        const XML &xml = *static_cast<XML *>(value.GetObject());
        const UPInt size = List.GetSize();
        for (UPInt i = 0; i < size && !result; ++i) {
            if (List[i]->Equals(xml))
                result = true;
        }
    }
}

void XMLList::AS3copy(SPtr<XMLList> &result) {
    result = DeepCopy(NULL);
}

void XMLList::AS3hasComplexContent(bool &result) {
    AS3hasSimpleContent(result);
    result = !result;
}

void XMLList::AS3hasSimpleContent(bool &result) {
    unsigned __int64 uiSize = List.GetSize();
    switch (uiSize) {
    case 1:
        result = List[0]->HasSimpleContent();
        break;
    case 0:
        result = true;
        break;
    default:
        result = true;
        for (unsigned __int64 i = 0; i < uiSize; ++i) {
            if (List[i]->GetKind() == XML::kElement) {
                result = false;
                break;
            }
        }
        break;
    }
}

void XMLList::AS3name(SPtr<QName> &result) {
    if (HasOneItem())
        List[0]->AS3name(result);
}

void XMLList::AS3normalize(SPtr<XMLList> &arSPtr) {
    arSPtr.SetPtr(this);
    unsigned __int64 uiSize = List.GetSize();
    for (unsigned __int64 i = 0; i < uiSize; ++i)
        List[i]->Normalize();
}

void XMLList::AS3parent(Value &result) {
    const UPInt size = List.GetSize();
    if (size == 0) {
        result.SetUndefined();
        return;
    }

    XML *parent = List[0]->GetParent();
    for (UPInt i = 1; i < size; ++i) {
        if (parent != List[i]->GetParent()) {
            result.SetUndefined();
            return;
        }
    }
    if (parent)
        result.Assign(parent);
    else
        result.SetUndefined();
}

void XMLList::AS3addNamespace(SPtr<XML> &result, const Value &value) {
    if (HasOneItem())
        List[0]->AS3addNamespace(result, value);
}

void XMLList::AS3appendChild(SPtr<XML> &result, const Value &value) {
    if (HasOneItem())
        List[0]->AppendChild(value);
}

void XMLList::AS3childIndex(long &result) {
    if (HasOneItem()) {
        XML &xml = *List[0];
        result = -1;
        UPInt index;
        if (xml.GetChildIndex(index))
            result = static_cast<long>(index);
    }
}

void XMLList::AS3inScopeNamespaces(SPtr<Array> &result) {
    if (HasOneItem())
        List[0]->AS3inScopeNamespaces(result);
}

void XMLList::AS3insertChildAfter(Value &result, const Value &a1, const Value &a2) {
    if (HasOneItem())
        List[0]->AS3insertChildAfter(result, a1, a2);
}

void XMLList::AS3insertChildBefore(Value &result, const Value &a1, const Value &a2) {
    if (HasOneItem())
        List[0]->AS3insertChildBefore(result, a1, a2);
}

void XMLList::AS3nodeKind(ASString &result) {
    if (HasOneItem())
        List[0]->AS3nodeKind(result);
}

void XMLList::AS3namespace_(Value &result, unsigned int argc, const Value *const argv) {
    if (HasOneItem())
        List[0]->AS3namespace_(result, argc, argv);
}

void XMLList::AS3localName(ASString &result) {
    if (HasOneItem())
        result = List[0]->GetText();
}

void XMLList::AS3namespaceDeclarations(SPtr<Array> &result) {
    if (HasOneItem())
        List[0]->AS3namespaceDeclarations(result);
}

void XMLList::AS3prependChild(SPtr<XML> &result, const Value &value) {
    if (HasOneItem())
        List[0]->AS3prependChild(result, value);
}

void XMLList::AS3removeNamespace(SPtr<XML> &result, const Value &value) {
    if (HasOneItem())
        result = List[0]->RemoveNamespace(value);
}

void XMLList::AS3replace(SPtr<XML> &result, const Value &a1, const Value &a2) {
    if (HasOneItem())
        List[0]->AS3replace(result, a1, a2);
}

void XMLList::AS3setChildren(SPtr<XML> &result, const Value &value) {
    if (HasOneItem()) {
        XML *xml = List[0];
        xml->SetChildren(value);
        result = xml;
    }
}

void XMLList::AS3setLocalName(const Value &result, const Value &value) {
    if (HasOneItem())
        List[0]->AS3setLocalName(result, value);
}

void XMLList::AS3setName(const Value &result, const Value &value) {
    if (HasOneItem())
        List[0]->AS3setName(result, value);
}

void XMLList::AS3setNamespace(const Value &result, const Value &value) {
    if (HasOneItem())
        List[0]->AS3setNamespace(result, value);
}

SPtr<QName> XMLList::AS3name() {
    SPtr<QName> result;
    AS3name(result);
    return result;
}

SPtr<XML> XMLList::AS3addNamespace(const Value &value) {
    SPtr<XML> result;
    AS3addNamespace(result, value);
    return result;
}

SPtr<XML> XMLList::AS3appendChild(const Value &value) {
    SPtr<XML> result;
    AS3appendChild(result, value);
    return result;
}

SPtr<Array> XMLList::AS3inScopeNamespaces() {
    SPtr<Array> result;
    AS3inScopeNamespaces(result);
    return result;
}

SPtr<Array> XMLList::AS3namespaceDeclarations() {
    SPtr<Array> result;
    AS3namespaceDeclarations(result);
    return result;
}

SPtr<XML> XMLList::AS3prependChild(const Value &value) {
    SPtr<XML> result;
    AS3prependChild(result, value);
    return result;
}

SPtr<XML> XMLList::AS3removeNamespace(const Value &value) {
    SPtr<XML> result;
    AS3removeNamespace(result, value);
    return result;
}

SPtr<XML> XMLList::AS3replace(const Value &a1, const Value &a2) {
    SPtr<XML> result;
    AS3replace(result, a1, a2);
    return result;
}

SPtr<XML> XMLList::AS3setChildren(const Value &value) {
    SPtr<XML> result;
    AS3setChildren(result, value);
    return result;
}

void XMLList::GetDescendants(XMLList &arXMLList, const Multiname &arMultiname) {
    unsigned __int64 uiSize = List.GetSize();
    for (unsigned __int64 i = 0; i < uiSize; ++i)
        List[i]->GetDescendants(arXMLList, arMultiname);
}

void XMLList::ForEachChild_GC(Collector *prcc, GcOp op) const {
    fl::Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, TargetObject, op);
    AS3::ForEachChild_GC(prcc, TargetNamespace, op);
    const UPInt size = List.GetSize();
    for (UPInt i = 0; i < size; ++i)
        AS3::ForEachChild_GC(prcc, List[i], op);
}

CheckResult XMLList::HasOneItem() const {
    if (List.GetSize() != 1) {
        GetVM().ThrowTypeError(VM::Error(VM::eXMLOnlyWorksWithOneItemLists, GetVM()));
        return false;
    }
    return true;
}

Pickable<XMLList> XMLList::DeepCopy(XML *parent) {
    Pickable<XMLList> copy = MakeInstance();
    const UPInt size = List.GetSize();
    for (UPInt i = 0; i < size; ++i)
        copy->List.PushBack(List[i]->DeepCopy(parent));
    return copy;
}

Pickable<XMLList> XMLList::ShallowCopy() {
    Pickable<XMLList> copy = MakeInstance();
    const UPInt size = List.GetSize();
    for (UPInt i = 0; i < size; ++i)
        copy->List.PushBack(List[i]);
    return copy;
}

void XMLList::SetTargetProperty(ASStringNode *apASStringNode) {
    ASStringNode *pTargetProperty = TargetProperty;
    if (pTargetProperty) {
        --pTargetProperty->RefCount;
        if (pTargetProperty->RefCount == 0)
            pTargetProperty->ReleaseNode();
    }
    TargetProperty = apASStringNode;
    if (apASStringNode)
        ++apASStringNode->RefCount;
}

ListGet::~ListGet() {}

ListGet::ListGet(XMLList &arXMLList, XMLList &arXMLList2) : XMLList::CallBack(arXMLList), NewList(arXMLList2) {}

void XMLList::GetDynamicProperty(AbsoluteIndex ind, Value &value) {
    value.Assign(List[ind.Get()]);
}

GlobalSlotIndex XMLList::GetNextDynPropIndex(GlobalSlotIndex ind) const {
    if (ind.Get() < static_cast<UInt32>(List.GetSize()))
        return GlobalSlotIndex(ind.Get() + 1);
    return GlobalSlotIndex(0);
}

void XMLList::GetNextPropertyValue(Value &value, GlobalSlotIndex ind) {
    if (ind.Get() <= static_cast<UInt32>(List.GetSize()))
        value.Assign(List[ind.Get() - 1]);
    else
        value.SetUndefined();
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *XMLList::tit[60] = {
    &AS3::fl::XMLListTI,
    NULL, &AS3::fl::ObjectTI,
    &AS3::fl::int_TI,
    &AS3::fl::StringTI,
    &AS3::fl::XMLListTI,
    &AS3::fl::BooleanTI, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::XMLListTI, NULL,
    &AS3::fl::XMLListTI,
    &AS3::fl::XMLListTI, NULL,
    &AS3::fl::XMLListTI,
    &AS3::fl::XMLListTI,
    &AS3::fl::BooleanTI, NULL,
    &AS3::fl::XMLListTI,
    &AS3::fl::XMLListTI,
    &AS3::fl::XMLListTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::QNameTI,
    &AS3::fl::XMLListTI,
    NULL,
    &AS3::fl::XMLListTI,
    &AS3::fl::XMLListTI,
    &AS3::fl::StringTI,
    &AS3::fl::XMLTI, NULL,
    &AS3::fl::XMLTI, NULL,
    &AS3::fl::int_TI,
    &AS3::fl::ArrayTI,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    &AS3::fl::StringTI,
    NULL,
    &AS3::fl::StringTI,
    &AS3::fl::ArrayTI,
    &AS3::fl::XMLTI, NULL,
    &AS3::fl::XMLTI, NULL,
    &AS3::fl::XMLTI, NULL, NULL,
    &AS3::fl::XMLTI, NULL,
    NULL, NULL,
    NULL, NULL,
    NULL, NULL,
};

const ThunkInfo XMLList::ti[41] = {
    {TFunc_Instances_XMLList_prototypeGet::Func, &XMLList::tit[0], "prototype", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_prototypeSet::Func, &XMLList::tit[1], "prototype", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3length::Func, &XMLList::tit[3], "length", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3toString::Func, &XMLList::tit[4], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3valueOf::Func, &XMLList::tit[5], "valueOf", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&Instances::fl::XMLList::AS3hasOwnProperty, &XMLList::tit[6], "hasOwnProperty", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3propertyIsEnumerable::Func, &XMLList::tit[8], "propertyIsEnumerable", NS_AS3, Abc::NS_Public, CT_Method,
     0, SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_XMLList_AS3attribute::Func, &XMLList::tit[9], "attribute", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3attributes::Func, &XMLList::tit[11], "attributes", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3child::Func, &XMLList::tit[12], "child", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3children::Func, &XMLList::tit[14], "children", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3comments::Func, &XMLList::tit[15], "comments", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3contains::Func, &XMLList::tit[16], "contains", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3copy::Func, &XMLList::tit[18], "copy", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3descendants::Func, &XMLList::tit[19], "descendants", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_XMLList_AS3elements::Func, &XMLList::tit[20], "elements", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1,
     0, NULL},
    {TFunc_Instances_XMLList_AS3hasComplexContent::Func, &XMLList::tit[21], "hasComplexContent", NS_AS3, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_XMLList_AS3hasSimpleContent::Func, &XMLList::tit[22], "hasSimpleContent", NS_AS3, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_XMLList_AS3name::Func, &XMLList::tit[23], "name", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3normalize::Func, &XMLList::tit[24], "normalize", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3parent::Func, &XMLList::tit[25], "parent", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3processingInstructions::Func, &XMLList::tit[26], "processingInstructions", NS_AS3, Abc::NS_Public,
     CT_Method, 0, SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_XMLList_AS3text::Func, &XMLList::tit[27], "text", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3toXMLString::Func, &XMLList::tit[28], "toXMLString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3addNamespace::Func, &XMLList::tit[29], "addNamespace", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3appendChild::Func, &XMLList::tit[31], "appendChild", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3childIndex::Func, &XMLList::tit[33], "childIndex", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3inScopeNamespaces::Func, &XMLList::tit[34], "inScopeNamespaces", NS_AS3, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_XMLList_AS3insertChildAfter::Func, &XMLList::tit[35], "insertChildAfter", NS_AS3, Abc::NS_Public, CT_Method, 2, 2,
     0, 0, NULL},
    {TFunc_Instances_XMLList_AS3insertChildBefore::Func, &XMLList::tit[38], "insertChildBefore", NS_AS3, Abc::NS_Public, CT_Method, 2, 2,
     0, 0, NULL},
    {TFunc_Instances_XMLList_AS3nodeKind::Func, &XMLList::tit[41], "nodeKind", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3namespace_::Func, &XMLList::tit[42], "namespace", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM,
     1, 0, NULL},
    {TFunc_Instances_XMLList_AS3localName::Func, &XMLList::tit[43], "localName", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3namespaceDeclarations::Func, &XMLList::tit[44], "namespaceDeclarations", NS_AS3, Abc::NS_Public,
     CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3prependChild::Func, &XMLList::tit[45], "prependChild", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3removeNamespace::Func, &XMLList::tit[47], "removeNamespace", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_XMLList_AS3replace::Func, &XMLList::tit[49], "replace", NS_AS3, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3setChildren::Func, &XMLList::tit[52], "setChildren", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3setLocalName::Func, &XMLList::tit[54], "setLocalName", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3setName::Func, &XMLList::tit[56], "setName", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_XMLList_AS3setNamespace::Func, &XMLList::tit[58], "setNamespace", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

XMLList::XMLList(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetArrayLike(true);
    SetTraitsType(Traits_XMLList);
}

void XMLList::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<XMLList &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

XMLList::XMLList(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

XMLList::XMLList(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_XMLList);
}

Pickable<Traits> XMLList::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) XMLList(vm, AS3::fl::XMLListCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::XMLListCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo XMLListTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject | TypeInfo::Final,
    sizeof(ClassTraits::fl::XMLList::InstanceType),
    0, 0, 41, 0,
    "XMLList", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo XMLListCI = {
    &XMLListTI,
    ClassTraits::fl::XMLList::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl::XMLList::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl::QName, Instances::fl::QName::mid_localNameGet, ASString> TFunc_Instances_QName_localNameGet;
typedef ThunkFunc0<Instances::fl::QName, Instances::fl::QName::mid_uriGet, Value> TFunc_Instances_QName_uriGet;
typedef ThunkFunc0<Instances::fl::QName, Instances::fl::QName::mid_AS3valueOf, SPtr<Instances::fl::QName>> TFunc_Instances_QName_AS3valueOf;
typedef ThunkFunc0<Instances::fl::QName, Instances::fl::QName::mid_AS3toString, ASString> TFunc_Instances_QName_AS3toString;

template <> const TFunc_Instances_QName_localNameGet::TMethod TFunc_Instances_QName_localNameGet::Method
    = &Instances::fl::QName::localNameGet;
template <> const TFunc_Instances_QName_uriGet::TMethod TFunc_Instances_QName_uriGet::Method = &Instances::fl::QName::uriGet;
template <> const TFunc_Instances_QName_AS3valueOf::TMethod TFunc_Instances_QName_AS3valueOf::Method = &Instances::fl::QName::AS3valueOf;
template <> const TFunc_Instances_QName_AS3toString::TMethod TFunc_Instances_QName_AS3toString::Method = &Instances::fl::QName::AS3toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

QName::QName(InstanceTraits::Traits &t) :
    Object(t), LocalName(GetVM().GetStringManager().CreateEmptyString()), Ns(&t.GetVM().GetPublicNamespace()) {
}

void QName::localNameGet(ASString &result) {
    result = LocalName;
}

void QName::uriGet(Value &result) {
    if (Ns)
        result.Assign(Ns->GetUri());
    else
        result.SetNull();
}

void QName::AS3valueOf(SPtr<QName> &arSPtr) {
    arSPtr.SetPtr(this);
}

void QName::AS3toString(ASString &result) {
    if (!Ns) {
        const String str = String("*::") + String(LocalName.ToCStr(), LocalName.GetSize());
        result = str;
    } else if (Ns->GetUri().IsEmpty())
        result = LocalName;
    else {
        result = Ns->GetUri();
        result.Append("::", 2);
        result.Append(LocalName);
    }
}

void QName::toStringProto(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
    if (_this.IsObject() && _this.GetObject() == &vm.GetClassQName().GetPrototype()) {
        result.Assign(vm.GetStringManager().GetBuiltin(AS3Builtin_empty_));
        return;
    }

    const Traits &tr = vm.GetValueTraits(_this);
    if (tr.GetTraitsType() != Traits_QName || !tr.IsInstanceTraits())
        vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
    else {
        QName *qn = static_cast<QName *>(_this.GetObject());
        ASString str = vm.GetStringManager().CreateEmptyString();

        qn->AS3toString(str);
        result.Assign(str);
    }
}

QName::QName(InstanceTraits::Traits &t, const ASString &name, Namespace *ns) : Object(t), LocalName(name), Ns(ns) {
}

void QName::ForEachChild_GC(Collector *prcc, GcOp op) const {
    Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, Ns, op);
}

void QName::AS3Constructor(unsigned argc, const Value *argv) {
    StringManager &sm = GetVM().GetStringManager();

    if (argc == 0)
        LocalName = sm.CreateEmptyString();
    else if (argc == 1) {
        if (!argv[0].IsUndefined()) {
            if (!argv[0].Convert2String(LocalName))
                return;
        }

        if (LocalName == "*")
            Ns = NULL;
    } else {
        Ns = NULL;

        if (!argv[0].IsNull()) {
            if (argv[0].IsNamespace())
                Ns = argv[0].GetNamespace();
            else if (IsQNameObject(argv[0]))
                Ns = static_cast<const QName *>(argv[0].GetObject())->Ns;
            else {
                ASString uri = sm.CreateEmptyString();
                if (argv[0].Convert2String(uri)) {
                    InstanceTraits::fl::Namespace &itr = static_cast<InstanceTraits::fl::Namespace &>(GetVM().GetITraitsNamespace());
                    Ns = itr.MakeInternedInstance(Abc::NS_Public, uri, Value::GetUndefined());
                }
            }
        }

        if (argv[1].IsNamespace())
            argv[1].AsNamespace().GetPrefix().Convert2String(LocalName).DoNotCheck();
        else if (IsQNameObject(argv[1]))
            LocalName = static_cast<const QName *>(argv[1].GetObject())->LocalName;
        else if (argv[1].IsUndefined())
            LocalName = sm.CreateEmptyString();
        else
            argv[1].Convert2String(LocalName).DoNotCheck();
    }
}

void QName::GetNextPropertyName(Value &name, GlobalSlotIndex ind) const {
    StringManager &sm = GetVM().GetStringManager();

    switch (ind.Get()) {
    case 1:
        name.Assign(sm.CreateConstString("uri"));
        break;
    case 2:
        name.Assign(sm.CreateConstString("localName"));
        break;
    }
}

GlobalSlotIndex QName::GetNextDynPropIndex(GlobalSlotIndex ind) const {
    switch (ind.Get()) {
    case 0:
    case 1:
        return ind.Get() + 1;
    }

    return GlobalSlotIndex(0);
}

void QName::GetNextPropertyValue(Value &value, GlobalSlotIndex ind) {
    switch (ind.Get()) {
    case 1:
        if (Ns)
            value.Assign(Ns->GetUri());
        else
            value.SetNull();
        break;
    case 2:
        value.Assign(LocalName);
        break;
    }
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *QName::tit[4] = {
    &AS3::fl::StringTI,
    NULL,
    &AS3::fl::QNameTI,
    &AS3::fl::StringTI,
};

const ThunkInfo QName::ti[4] = {
    {TFunc_Instances_QName_localNameGet::Func, &QName::tit[0], "localName", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_QName_uriGet::Func, &QName::tit[1], "uri", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_QName_AS3valueOf::Func, &QName::tit[2], "valueOf", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_QName_AS3toString::Func, &QName::tit[3], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

QName::QName(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_QName);
}

void QName::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<QName &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

QName::QName(ClassTraits::Traits &t) : Class(t) {}

void QName::InitPrototype(Object &obj) const {
    if (GetParentClass())
        GetParentClass()->InitPrototype(obj);
    AddDynamicFunc(obj, ti[0]);
    AddConstructor(obj);
}

void QName::Construct(Value &result, unsigned argc, const Value *argv, bool extCall) {
    if (argc == 1) {
        const Traits &tr = GetVM().GetValueTraits(argv[0]);
        if (tr.GetTraitsType() == Traits_QName && tr.IsInstanceTraits()) {
            result.Assign(argv[0]);
            return;
        }
    }
    Class::Construct(result, argc, argv, extCall);
}

void QName::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    Construct(result, argc, argv, false);
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

QName::QName(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetTraitsType(Traits_QName);
}

Pickable<Traits> QName::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) QName(vm, AS3::fl::QNameCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::QNameCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo QNameTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl::QName::InstanceType),
    0, 0, 4, 0,
    "QName", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo QNameCI = {
    &QNameTI,
    ClassTraits::fl::QName::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl::QName::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Instances::fl::Domain, Instances::fl::Domain::mid_loadBytes, const Value, Instances::fl_utils::ByteArray *>
    TFunc_Instances_Domain_loadBytes;
typedef ThunkFunc0<Instances::fl::Domain, Instances::fl::Domain::mid_parentDomainGet, SPtr<Instances::fl::Domain>>
    TFunc_Instances_Domain_parentDomainGet;
typedef ThunkFunc1<Instances::fl::Domain, Instances::fl::Domain::mid_getClass, Value, const ASString &> TFunc_Instances_Domain_getClass;
typedef ThunkFunc1<Instances::fl::Domain, Instances::fl::Domain::mid_load, bool, const ASString &> TFunc_Instances_Domain_load;

template <> const TFunc_Instances_Domain_loadBytes::TMethod TFunc_Instances_Domain_loadBytes::Method = &Instances::fl::Domain::loadBytes;
template <> const TFunc_Instances_Domain_parentDomainGet::TMethod TFunc_Instances_Domain_parentDomainGet::Method
    = &Instances::fl::Domain::parentDomainGet;
template <> const TFunc_Instances_Domain_getClass::TMethod TFunc_Instances_Domain_getClass::Method = &Instances::fl::Domain::getClass;
template <> const TFunc_Instances_Domain_load::TMethod TFunc_Instances_Domain_load::Method = &Instances::fl::Domain::load;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

Domain::Domain(InstanceTraits::Traits &t) : Object(t), VMDomain(&GetVM().GetFrameAppDomain()) {}

void Domain::ForEachChild_GC(Collector *prcc, GcOp op) const {
    Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, VMDomain, op);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

const TypeInfo *Domain::tit[7] = {
    NULL, &AS3::fl_utils::ByteArrayTI,
    &AS3::fl::DomainTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI, &AS3::fl::StringTI,
};

const ThunkInfo Domain::ti[4] = {
    {TFunc_Instances_Domain_loadBytes::Func, &Domain::tit[0], "loadBytes", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Domain_parentDomainGet::Func, &Domain::tit[2], "parentDomain", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Domain_getClass::Func, &Domain::tit[3], "getClass", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Domain_load::Func, &Domain::tit[5], "load", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

Domain::Domain(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void Domain::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Domain &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Domain::Domain(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Classes::fl::Domain, Classes::fl::Domain::mid_currentDomainGet, SPtr<Instances::fl::Domain>>
    TFunc_Classes_Domain_currentDomainGet;

template <> const TFunc_Classes_Domain_currentDomainGet::TMethod TFunc_Classes_Domain_currentDomainGet::Method
    = &Classes::fl::Domain::currentDomainGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

const TypeInfo *Domain::tit[1] = {
    &AS3::fl::DomainTI,
};

const ThunkInfo Domain::ti[1] = {
    {TFunc_Classes_Domain_currentDomainGet::Func, &Domain::tit[0], "currentDomain", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
};

Domain::Domain(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Domain::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Domain(vm, AS3::fl::DomainCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl::DomainCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl {

const TypeInfo DomainTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl::Domain::InstanceType),
    1, 0, 4, 0,
    "Domain", "", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo DomainCI = {
    &DomainTI,
    ClassTraits::fl::Domain::MakeClassTraits,
    ClassTraits::fl::Domain::ti,
    NULL,
    InstanceTraits::fl::Domain::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 46, ASString, const ASString &> TFunc_Instances_GlobalObjectCPP_decodeURI;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 47, ASString, const ASString &> TFunc_Instances_GlobalObjectCPP_decodeURIComponent;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 48, ASString, const ASString &> TFunc_Instances_GlobalObjectCPP_encodeURI;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 49, ASString, const ASString &> TFunc_Instances_GlobalObjectCPP_encodeURIComponent;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 50, bool, double> TFunc_Instances_GlobalObjectCPP_isNaN;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 51, bool, double> TFunc_Instances_GlobalObjectCPP_isFinite;
typedef ThunkFunc2<Instances::fl::GlobalObjectCPP, 52, Value, unsigned int, const Value *> TFunc_Instances_GlobalObjectCPP_parseInt;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 53, double, const ASString &> TFunc_Instances_GlobalObjectCPP_parseFloat;
typedef ThunkFunc2<Instances::fl::GlobalObjectCPP, 54, Value, unsigned int, const Value *> TFunc_Instances_GlobalObjectCPP_escape;
typedef ThunkFunc2<Instances::fl::GlobalObjectCPP, 55, Value, unsigned int, const Value *> TFunc_Instances_GlobalObjectCPP_unescape;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 56, bool, const Value &> TFunc_Instances_GlobalObjectCPP_isXMLName;
typedef ThunkFunc2<Instances::fl::GlobalObjectCPP, 57, Value, unsigned int, const Value *> TFunc_Instances_GlobalObjectCPP_trace;
typedef ThunkFunc2<Instances::fl::GlobalObjectCPP, 58, Value, unsigned int, const Value *> TFunc_Instances_GlobalObjectCPP_print;
typedef ThunkFunc2<Instances::fl::GlobalObjectCPP, 73, const Value, Instances::fl_net::URLRequest *, const ASString &>
    TFunc_Instances_GlobalObjectCPP_navigateToURL;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 74, SPtr<Class>, const ASString &> TFunc_Instances_GlobalObjectCPP_getClassByAlias;
typedef ThunkFunc2<Instances::fl::GlobalObjectCPP, 75, const Value, const ASString &, Class *>
    TFunc_Instances_GlobalObjectCPP_registerClassAlias;
typedef ThunkFunc2<Instances::fl::GlobalObjectCPP, 80, Value, unsigned int, const Value *> TFunc_Instances_GlobalObjectCPP_fscommand;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 83, const Value, unsigned long> TFunc_Instances_GlobalObjectCPP_clearInterval;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 84, const Value, unsigned long> TFunc_Instances_GlobalObjectCPP_clearTimeout;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 85, SPtr<Instances::fl::XML>, const Value &>
    TFunc_Instances_GlobalObjectCPP_describeType;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 86, ASString, const ASString &> TFunc_Instances_GlobalObjectCPP_escapeMultiByte;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 87, Value, const ASString &> TFunc_Instances_GlobalObjectCPP_getDefinitionByName;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 88, ASString, const Value &> TFunc_Instances_GlobalObjectCPP_getQualifiedClassName;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 89, Value, const Value &> TFunc_Instances_GlobalObjectCPP_getQualifiedSuperclassName;
typedef ThunkFunc0<Instances::fl::GlobalObjectCPP, 90, long> TFunc_Instances_GlobalObjectCPP_getTimer;
typedef ThunkFunc2<Instances::fl::GlobalObjectCPP, 91, Value, unsigned int, const Value *> TFunc_Instances_GlobalObjectCPP_setInterval;
typedef ThunkFunc2<Instances::fl::GlobalObjectCPP, 92, Value, unsigned int, const Value *> TFunc_Instances_GlobalObjectCPP_setTimeout;
typedef ThunkFunc1<Instances::fl::GlobalObjectCPP, 93, ASString, const ASString &> TFunc_Instances_GlobalObjectCPP_unescapeMultiByte;

template <> const TFunc_Instances_GlobalObjectCPP_decodeURI::TMethod TFunc_Instances_GlobalObjectCPP_decodeURI::Method
    = &Instances::fl::GlobalObjectCPP::decodeURI;
template <> const TFunc_Instances_GlobalObjectCPP_decodeURIComponent::TMethod TFunc_Instances_GlobalObjectCPP_decodeURIComponent::Method
    = &Instances::fl::GlobalObjectCPP::decodeURIComponent;
template <> const TFunc_Instances_GlobalObjectCPP_encodeURI::TMethod TFunc_Instances_GlobalObjectCPP_encodeURI::Method
    = &Instances::fl::GlobalObjectCPP::encodeURI;
template <> const TFunc_Instances_GlobalObjectCPP_encodeURIComponent::TMethod TFunc_Instances_GlobalObjectCPP_encodeURIComponent::Method
    = &Instances::fl::GlobalObjectCPP::encodeURIComponent;
template <> const TFunc_Instances_GlobalObjectCPP_isNaN::TMethod TFunc_Instances_GlobalObjectCPP_isNaN::Method
    = &Instances::fl::GlobalObjectCPP::isNaN;
template <> const TFunc_Instances_GlobalObjectCPP_isFinite::TMethod TFunc_Instances_GlobalObjectCPP_isFinite::Method
    = &Instances::fl::GlobalObjectCPP::isFinite;
template <> const TFunc_Instances_GlobalObjectCPP_parseInt::TMethod TFunc_Instances_GlobalObjectCPP_parseInt::Method
    = &Instances::fl::GlobalObjectCPP::parseInt;
template <> const TFunc_Instances_GlobalObjectCPP_parseFloat::TMethod TFunc_Instances_GlobalObjectCPP_parseFloat::Method
    = &Instances::fl::GlobalObjectCPP::parseFloat;
template <> const TFunc_Instances_GlobalObjectCPP_escape::TMethod TFunc_Instances_GlobalObjectCPP_escape::Method
    = &Instances::fl::GlobalObjectCPP::escape;
template <> const TFunc_Instances_GlobalObjectCPP_unescape::TMethod TFunc_Instances_GlobalObjectCPP_unescape::Method
    = &Instances::fl::GlobalObjectCPP::unescape;
template <> const TFunc_Instances_GlobalObjectCPP_isXMLName::TMethod TFunc_Instances_GlobalObjectCPP_isXMLName::Method
    = &Instances::fl::GlobalObjectCPP::isXMLName;
template <> const TFunc_Instances_GlobalObjectCPP_trace::TMethod TFunc_Instances_GlobalObjectCPP_trace::Method
    = &Instances::fl::GlobalObjectCPP::trace;
template <> const TFunc_Instances_GlobalObjectCPP_print::TMethod TFunc_Instances_GlobalObjectCPP_print::Method
    = &Instances::fl::GlobalObjectCPP::print;
template <> const TFunc_Instances_GlobalObjectCPP_navigateToURL::TMethod TFunc_Instances_GlobalObjectCPP_navigateToURL::Method
    = &Instances::fl::GlobalObjectCPP::navigateToURL;
template <> const TFunc_Instances_GlobalObjectCPP_getClassByAlias::TMethod TFunc_Instances_GlobalObjectCPP_getClassByAlias::Method
    = &Instances::fl::GlobalObjectCPP::getClassByAlias;
template <> const TFunc_Instances_GlobalObjectCPP_registerClassAlias::TMethod TFunc_Instances_GlobalObjectCPP_registerClassAlias::Method
    = &Instances::fl::GlobalObjectCPP::registerClassAlias;
template <> const TFunc_Instances_GlobalObjectCPP_fscommand::TMethod TFunc_Instances_GlobalObjectCPP_fscommand::Method
    = &Instances::fl::GlobalObjectCPP::fscommand;
template <> const TFunc_Instances_GlobalObjectCPP_clearInterval::TMethod TFunc_Instances_GlobalObjectCPP_clearInterval::Method
    = &Instances::fl::GlobalObjectCPP::clearInterval;
template <> const TFunc_Instances_GlobalObjectCPP_clearTimeout::TMethod TFunc_Instances_GlobalObjectCPP_clearTimeout::Method
    = &Instances::fl::GlobalObjectCPP::clearTimeout;
template <> const TFunc_Instances_GlobalObjectCPP_describeType::TMethod TFunc_Instances_GlobalObjectCPP_describeType::Method
    = &Instances::fl::GlobalObjectCPP::describeType;
template <> const TFunc_Instances_GlobalObjectCPP_escapeMultiByte::TMethod TFunc_Instances_GlobalObjectCPP_escapeMultiByte::Method
    = &Instances::fl::GlobalObjectCPP::escapeMultiByte;
template <> const TFunc_Instances_GlobalObjectCPP_getDefinitionByName::TMethod TFunc_Instances_GlobalObjectCPP_getDefinitionByName::Method
    = &Instances::fl::GlobalObjectCPP::getDefinitionByName;
template <> const TFunc_Instances_GlobalObjectCPP_getQualifiedClassName::TMethod TFunc_Instances_GlobalObjectCPP_getQualifiedClassName::Method
    = &Instances::fl::GlobalObjectCPP::getQualifiedClassName;
template <> const TFunc_Instances_GlobalObjectCPP_getQualifiedSuperclassName::TMethod TFunc_Instances_GlobalObjectCPP_getQualifiedSuperclassName::Method
    = &Instances::fl::GlobalObjectCPP::getQualifiedSuperclassName;
template <> const TFunc_Instances_GlobalObjectCPP_getTimer::TMethod TFunc_Instances_GlobalObjectCPP_getTimer::Method
    = &Instances::fl::GlobalObjectCPP::getTimer;
template <> const TFunc_Instances_GlobalObjectCPP_setInterval::TMethod TFunc_Instances_GlobalObjectCPP_setInterval::Method
    = &Instances::fl::GlobalObjectCPP::setInterval;
template <> const TFunc_Instances_GlobalObjectCPP_setTimeout::TMethod TFunc_Instances_GlobalObjectCPP_setTimeout::Method
    = &Instances::fl::GlobalObjectCPP::setTimeout;
template <> const TFunc_Instances_GlobalObjectCPP_unescapeMultiByte::TMethod TFunc_Instances_GlobalObjectCPP_unescapeMultiByte::Method
    = &Instances::fl::GlobalObjectCPP::unescapeMultiByte;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

GlobalObject::GlobalObject(InstanceTraits::Traits &t) : Object(t) {}

GlobalObject::~GlobalObject() {}

void GlobalObject::Execute() {}

GlobalObjectScript::GlobalObjectScript(InstanceTraits::fl::GlobalObjectScript &arGlobalObjectScript) : GlobalObject(arGlobalObjectScript),
                                       Initialized(false) {}

GlobalObjectScript::~GlobalObjectScript() {}

GlobalObjectCPP::~GlobalObjectCPP() {}

void GlobalObjectCPP::print(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    trace(arValue, auiValue, aValueconstconst);
}

void GlobalObjectCPP::registerClassAlias(const Value &, const ASString &, Class *) {
    WARN_NOT_IMPLEMENTED("instance::registerClassAlias");
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

void Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::clearInterval(const Scaleform::GFx::AS3::Value &apArg2, unsigned long apArg3) {
    static_cast<ASVM *>(&GetTraits().GetVM())->GetMovieImpl()->ClearIntervalTimer(apArg3);
}

void Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::clearTimeout(const Scaleform::GFx::AS3::Value &apArg2, unsigned long apArg3) {
    static_cast<ASVM *>(&GetTraits().GetVM())->GetMovieImpl()->ClearIntervalTimer(apArg3);
}

void Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::escapeMultiByte(Scaleform::GFx::ASString &result,
    const Scaleform::GFx::ASString &source) {
    AS3::escapeMultiByteInternal(GetTraits().GetVM(), result, source);
}

void Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::getDefinitionByName(Scaleform::GFx::AS3::Value &result,
    const Scaleform::GFx::ASString &name) {
    Value kValue;
    StringDataPtr sname(name.ToCStr());
    if (GetTraits().GetVM().GetClassUnsafe(sname, GetTraits().GetVM().GetFrameAppDomain(), kValue))
        kValue.Swap(result);
}

void Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::unescapeMultiByte(Scaleform::GFx::ASString &result,
    const Scaleform::GFx::ASString &source) {
    AS3::unescapeMultiByteInternal(GetTraits().GetVM(), result, source);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

void GlobalObject::MakeObject(Value &arValue, Traits &arTraits) {}

bool GlobalObject::IsGlobal() const {
    return true;
}

unsigned int GlobalObjectScript::GetFixedMemSize() const {
    return 72;
}

VMAbcFile *GlobalObjectScript::GetFilePtr() const {
    return File;
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes {

void Function::InitPrototype(Object &obj) const {
    if (GetParentClass())
        GetParentClass()->InitPrototype(obj);
    for (unsigned i = 0; i < 4; ++i)
        AddDynamicFunc(obj, f[i]);
    AddConstructor(obj);
}

}}}}  // namespace Scaleform::GFx::AS3::Classes

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances {

FunctionBase::~FunctionBase() {}

void FunctionBase::ExecuteUnsafe(const Value &result, Value &arValue2, unsigned int auiValue, const Value *apValue) {}

void FunctionBase::Execute(const Value &result, unsigned int auiValue, const Value *apValue, bool abValue) {}

unsigned long FunctionBase::GetMaxParamNum() const {
    return 0;
}

void FunctionBase::lengthGet(unsigned long &result) {
    result = GetMaxParamNum();
}

}}}}  // namespace Scaleform::GFx::AS3::Instances

void Scaleform::GFx::AS3::Instances::FunctionAOT::ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *apArg2,
    void (*apArg3)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const {
    const_cast<FunctionAOT *>(this)->Object::ForEachChild_GC(apArg2, apArg3);
    AS3::ForEachChild_GC(apArg2, StoredScopeStack, apArg3);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances {

Function::~Function() {}

}}}}  // namespace Scaleform::GFx::AS3::Instances

void Scaleform::GFx::AS3::Instances::Function::ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *apArg2,
    void (*apArg3)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const {
    const_cast<Function *>(this)->Object::ForEachChild_GC(apArg2, apArg3);
    AS3::ForEachChild_GC(apArg2, StoredScopeStack, apArg3);
}

void Scaleform::GFx::AS3::Instances::Function::StoreScopeStack(unsigned __int64 baseSSInd,
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &ss) {
    StoredScopeStack.Clear();
    unsigned __int64 size = ss.GetSize();
    for (unsigned __int64 i = baseSSInd; i < size; ++i)
        StoredScopeStack.PushBack(ss[i]);
}

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc2<Instances::ThunkFunction, 534, Value, unsigned int, const Value *> TFunc_Instances_ThunkFunction_length;

template <> const TFunc_Instances_ThunkFunction_length::TMethod TFunc_Instances_ThunkFunction_length::Method
    = &Instances::ThunkFunction::length;

typedef ThunkFunc0<Instances::FunctionBase, 535, unsigned long> TFunc_Instances_FunctionBase_lengthGet;

template <> const TFunc_Instances_FunctionBase_lengthGet::TMethod TFunc_Instances_FunctionBase_lengthGet::Method
    = &Instances::FunctionBase::lengthGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

void Thunk::MakeObject(Value &arValue, Traits &arTraits) {}

void MethodInd::MakeObject(Value &arValue, Traits &arTraits) {}

void VTableInd::MakeObject(Value &arValue, Traits &arTraits) {}

void ThunkFunction::MakeObject(Value &arValue, Traits &arTraits) {}

unsigned int Function::GetFixedMemSize() const {
    return 104;
}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

Scaleform::GFx::AS3::Abc::MbiInd Scaleform::GFx::AS3::InstanceTraits::Function::GetMethodBodyInfoInd() const {
    return GetFile().GetMethodBodyInfoInd(const_cast<Function *>(this)->GetMethodInfoInd());
}

void Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Instances::Function *v) {
    if (static_cast<int>(Flags & 0x1F) > 9) {
        bool bWeak = (Flags & 0x200) != 0;
        if (bWeak)
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    Flags &= ~0x11;
    Flags |= 0xE;
    VU kVU;
    kVU.VS._1.VStr = reinterpret_cast<ASStringNode *>(v);
    value = kVU;
}

void Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Instances::FunctionBase *v) {
    if (static_cast<int>(Flags & 0x1F) > 9) {
        bool bWeak = (Flags & 0x200) != 0;
        if (bWeak)
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    Flags &= ~0x11;
    Flags |= 0xE;
    VU kVU;
    kVU.VS._1.VStr = reinterpret_cast<ASStringNode *>(v);
    value = kVU;
}

void Scaleform::GFx::AS3::Value::PickUnsafe(Scaleform::GFx::AS3::Instances::Function *v) {
    Flags = Flags & 0xFFFFFFEE | 0xE;
    VU kVU;
    kVU.VS._1.VStr = reinterpret_cast<ASStringNode *>(v);
    value = kVU;
}

void Scaleform::GFx::AS3::Value::PickUnsafe(Scaleform::GFx::AS3::Instances::FunctionBase *v) {
    Flags = Flags & 0xFFFFFFEE | 0xE;
    VU kVU;
    kVU.VS._1.VStr = reinterpret_cast<ASStringNode *>(v);
    value = kVU;
}

void Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Instances::ThunkFunction *v) {
    if (static_cast<int>(Flags & 0x1F) > 9) {
        bool bWeak = (Flags & 0x200) != 0;
        if (bWeak)
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    Flags &= ~0x10;
    Flags |= 0xF;
    VU kVU;
    kVU.VS._1.VStr = reinterpret_cast<ASStringNode *>(v);
    value = kVU;
}

bool Scaleform::GFx::AS3::ClassTraits::Function::CoerceValue(const Scaleform::GFx::AS3::Value &input,
    Scaleform::GFx::AS3::Value &result) const {
    switch (input.GetKind()) {
    case Value::kObject: {
        Object *object = input.GetObjectA();
        if (!object || object->GetTraits().GetTraitsType() != Traits_Function || !object->GetTraits().IsInstanceTraits())
            break;
    }
    case Value::kThunk:
    case Value::kVTableInd:
    case Value::kFunction:
    case Value::kThunkFunction:
    case Value::kThunkClosure:
    case Value::kVTableIndClosure:
        result.Assign(input);
        return true;
    }
    return Traits::CoerceValue(input, result);
}
