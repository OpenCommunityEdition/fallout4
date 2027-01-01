#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_gc.h"
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_activation.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_catch.h"
#include "scaleform/gfx/as3/obj/as3_obj_classclass.h"
#include "scaleform/gfx/as3/obj/as3_obj_date.h"
#include "scaleform/gfx/as3/obj/as3_obj_domain.h"
#include "scaleform/gfx/as3/obj/as3_obj_error.h"
#include "scaleform/gfx/as3/obj/as3_obj_function.h"
#include "scaleform/gfx/as3/obj/as3_obj_global.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_namespace.h"
#include "scaleform/gfx/as3/obj/as3_obj_namespace.local.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_qname.h"
#include "scaleform/gfx/as3/obj/as3_obj_regexp.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/as3_obj_userdefined.h"
#include "scaleform/gfx/as3/obj/as3_obj_xml.h"
#include "scaleform/gfx/as3/obj/as3_obj_xml.local.h"
#include "scaleform/gfx/as3/obj/as3_obj_xmllist.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/misc/date.h"
#include "shared/tesforms/gameplay/tesscript.h"

namespace Scaleform { namespace GFx { namespace AS3 { CheckResult GetArrayInd(const Multiname &, unsigned long &); } } }
namespace Scaleform { namespace GFx { namespace AS3 { bool StrictEqual(const Value &, const Value &); } } }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes {

ClassClass::ClassClass(ClassTraits::Traits &arTraits) : Class(arTraits) {}

ClassClass::~ClassClass() {}

}}}}  // namespace Scaleform::GFx::AS3::Classes

namespace Scaleform { namespace GFx { namespace AS3 {

NamespaceArray::~NamespaceArray() {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

Catch::Catch(InstanceTraits::Traits &arTraits) : Object(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes {

UserDefined::~UserDefined() {}

}}}}  // namespace Scaleform::GFx::AS3::Classes

namespace Scaleform { namespace GFx { namespace AS3 {

bool NamespaceArray::Find(const Instances::fl::Namespace &arNamespace) const {
    unsigned __int64 uiSize = Namespaces.GetSize();
    for (unsigned __int64 i = 0; i < uiSize; ++i) {
        if (Namespaces[i]->GetUri().GetNode() == arNamespace.GetUri().GetNode() &&
            StrictEqual(Namespaces[i]->GetPrefix(), arNamespace.GetPrefix()))
            return true;
    }
    return false;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

void Boolean::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

Object::Object(InstanceTraits::Traits &arTraits) : Instance(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {

bool ClassClass::Coerce(const Value &arValue, Value &arValue2) const {
    arValue2.Assign(arValue);
    return true;
}

}}}}  // namespace Scaleform::GFx::AS3::ClassTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

void Activation::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

void int_::MakeObject(Value &arValue, Traits &arTraits) {}

void uint::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Error::errorIDGet(long &arValue) {
    arValue = ID;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

void Number::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

RegExp::RegExp(InstanceTraits::Traits &arTraits) : Object(arTraits), CompRegExp(0), MatchOffset(-1), MatchLength(0), IsGlobal(false),
               LastIndex(0), OptionFlags(2048), HasNamedGroups(false) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

unsigned int Activation::GetFixedMemSize() const {
    return 64;
}

void ClassClass::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void QName::AS3valueOf(SPtr<QName> &arSPtr) {
    arSPtr.SetPtr(this);
}

void RegExp::globalGet(bool &arValue) {
    arValue = IsGlobal;
}

void RegExp::ignoreCaseGet(bool &arValue) {
    arValue = (OptionFlags & 1) != 0;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

void String::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void RegExp::multilineGet(bool &arValue) {
    arValue = (static_cast<unsigned int>(OptionFlags) & 2) ? true : false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 {

NamespaceInstanceFactory::NamespaceInstanceFactory(InstanceTraits::fl::Namespace *apNamespace) : pNamespaceInstanceTraits(apNamespace) {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Catch::Catch(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 {

NamespaceInstanceFactory::~NamespaceInstanceFactory() {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

GlobalObject::GlobalObject(InstanceTraits::Traits &arTraits) : Object(arTraits) {}

void RegExp::lastIndexGet(long &arValue) {
    arValue = LastIndex;
}

XMLList::XMLList(InstanceTraits::Traits &arTraits) : Object(arTraits), TargetProperty(0) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Boolean::Boolean(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void RegExp::lastIndexSet(const Value &arValue, long aiValue) {
    LastIndex = aiValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {

UserDefined::~UserDefined() {}

}}}}  // namespace Scaleform::GFx::AS3::ClassTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

GlobalObject::~GlobalObject() {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {

CheckResult UserDefined::RegisterSlots() {
    if (!AddSlots(class_info.GetStaticInfo(), *File, GetFixedMemSize()))
        return CheckResult(false);
    return CheckResult(true);
}

}}}}  // namespace Scaleform::GFx::AS3::ClassTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void XMLList::prototypeSet(const Value &arValue, const Value &arValue2) {}

void GlobalObject::Execute() {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances {

FunctionBase::~FunctionBase() {}

}}}}  // namespace Scaleform::GFx::AS3::Instances

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void RegExp::dotallGet(bool &arValue) {
    arValue = (static_cast<unsigned int>(OptionFlags) & 4) ? true : false;
}

GlobalObjectScript::GlobalObjectScript(InstanceTraits::fl::GlobalObjectScript &arGlobalObjectScript) : GlobalObject(arGlobalObjectScript),
                                       Initialized(false) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {

unsigned int UserDefined::GetFixedMemSize() const {
    return 80;
}

}}}}  // namespace Scaleform::GFx::AS3::ClassTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

Error::Error(VM &arVM, const ClassInfo &arClassInfo) : Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

GlobalObjectScript::~GlobalObjectScript() {}

void RegExp::extendedGet(bool &arValue) {
    arValue = (static_cast<unsigned int>(OptionFlags) & 8) ? true : false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 {

void NamespaceInstanceFactory::onNamespaceTraitsDestroy() {
    pNamespaceInstanceTraits = 0;
}

unsigned __int64 NamespaceInstanceFactory::NamespaceHashFunc::operator()(const NamespaceKey &arNamespaceKey) const {
    return (arNamespaceKey.URI.GetNode()->HashFlags & 0xFFFFFF) << 2 ^ arNamespaceKey.Kind;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void XMLList::AS3valueOf(SPtr<XMLList> &arSPtr) {
    arSPtr.SetPtr(this);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

void Number::AS3toLocaleString(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                               const Value *apValue) {
    AS3toString(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Error::Error(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

void int_::toLocaleStringProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                               const Value *apValue) {
    toStringProto(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

void uint::toLocaleStringProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                               const Value *apValue) {
    toStringProto(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances {

void FunctionBase::ExecuteUnsafe(const Value &arValue, Value &arValue2, unsigned int auiValue, const Value *apValue) {}

void FunctionBase::Execute(const Value &arValue, unsigned int auiValue, const Value *apValue, bool abValue) {}

}}}}  // namespace Scaleform::GFx::AS3::Instances

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Object::hasOwnPropertyProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                                 const Value *apValue) {
    AS3hasOwnProperty(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

void Object::propertyIsEnumerableProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2,
                                       unsigned int auiValue, const Value *apValue) {
    AS3propertyIsEnumerable(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

void Number::toLocaleStringProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                                 const Value *apValue) {
    toStringProto(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

Date::Date(InstanceTraits::Traits &arTraits) : Object(arTraits), LocalTZA(0), UseDST(false), TimeValue(0.0) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

Domain::Domain(VM &arVM, const ClassInfo &arClassInfo) : Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::AS3valueOf(double &arValue) {
    arValue = TimeValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {

CheckResult UserDefined::SetupSlotValues(Object &arObject) const {
    return Traits::SetupSlotValues(*File, class_info.GetStaticInfo(), arObject);
}

}}}}  // namespace Scaleform::GFx::AS3::ClassTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Domain::Domain(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Object::isPrototypeOfProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                                const Value *apValue) {
    AS3isPrototypeOf(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

void Date::AS3toLocaleString(ASString &arASString) {
    AS3toString(arASString);
}

void Date::AS3toLocaleDateString(ASString &arASString) {
    AS3toDateString(arASString);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {

VMAbcFile *UserDefined::GetFilePtr() const {
    return File;
}

}}}}  // namespace Scaleform::GFx::AS3::ClassTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

int_::int_(ClassTraits::Traits &arTraits) : Class(arTraits), MIN_VALUE(-2147483648), MAX_VALUE(0x7FFFFFFF) {}

uint::uint(ClassTraits::Traits &arTraits) : Class(arTraits), MIN_VALUE(0), MAX_VALUE(0xFFFFFFFF) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::AS3toLocaleTimeString(ASString &arASString) {
    AS3toTimeString(arASString);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances {

unsigned long FunctionBase::GetMaxParamNum() const {
    return 0;
}

void FunctionBase::lengthGet(unsigned long &arValue) {
    arValue = GetMaxParamNum();
}

}}}}  // namespace Scaleform::GFx::AS3::Instances

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

void SparseArray::AppendN(unsigned __int64 aiValue) {
    Length += aiValue;
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

bool RegExp::hasOption(int aiValue) {
    return (OptionFlags & aiValue) != 0;
}

void Object::toLocaleStringProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                                 const Value *apValue) {
    toStringProto(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

void Object::valueOfProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                          const Value *apValue) {
    arValue2.Assign(arValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

bool int_::Coerce(const Value &arValue, Value &arValue2) const {
    return CoerceValue(arValue, arValue2);
}

bool uint::Coerce(const Value &arValue, Value &arValue2) const {
    return CoerceValue(arValue, arValue2);
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void XMLList::AS3hasComplexContent(bool &arValue) {
    AS3hasSimpleContent(arValue);
    arValue = !arValue;
}

void XMLList::AS3hasSimpleContent(bool &arValue) {
    unsigned __int64 uiSize = List.GetSize();
    switch (uiSize) {
    case 1:
        arValue = List[0]->HasSimpleContent();
        break;
    case 0:
        arValue = true;
        break;
    default:
        arValue = true;
        for (unsigned __int64 i = 0; i < uiSize; ++i) {
            if (List[i]->GetKind() == XML::kElement) {
                arValue = false;
                break;
            }
        }
        break;
    }
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

Object::Object(VM &arVM, const ClassInfo &arClassInfo) : CTraits(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

bool Number::Coerce(const Value &arValue, Value &arValue2) const {
    return CoerceValue(arValue, arValue2);
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances {

Function::~Function() {}

}}}}  // namespace Scaleform::GFx::AS3::Instances

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

QName::QName(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::AS3getTime(double &arValue) {
    arValue = TimeValue;
}

void Date::AS3setFullYear(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyDateArgs(arValue, auiValue, aValueconstconst, Date_Year, static_cast<double>(GetLocalTZA()));
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

RegExp::RegExp(VM &arVM, const ClassInfo &arClassInfo) : Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void XMLList::AS3normalize(SPtr<XMLList> &arSPtr) {
    arSPtr.SetPtr(this);
    unsigned __int64 uiSize = List.GetSize();
    for (unsigned __int64 i = 0; i < uiSize; ++i)
        List[i]->Normalize();
}

void Date::AS3setMonth(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyDateArgs(arValue, auiValue, aValueconstconst, Date_Month, static_cast<double>(GetLocalTZA()));
}

void Date::AS3setDate(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyDateArgs(arValue, auiValue, aValueconstconst, Date_Day, static_cast<double>(GetLocalTZA()));
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Object::Object(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::AS3setHours(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyTimeArgs(arValue, auiValue, aValueconstconst, Time_Hour, static_cast<double>(GetLocalTZA()));
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

RegExp::RegExp(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

void Namespace::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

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

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

void Object::SetupSlotValues(Object &arObject) const {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

void UserDefined::SetScript(Instances::fl::GlobalObjectScript &arGlobalObjectScript) {
    Script.SetPtr(&arGlobalObjectScript);
}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::AS3setUTCSeconds(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyTimeArgs(arValue, auiValue, aValueconstconst, Time_Second, 0.0);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

RegExp::RegExp(VM &arVM, const ClassInfo &arClassInfo) : Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

void Namespace::valueOfProto(const ThunkInfo &arThunkInfo, VM &arVM, const Value &arValue, Value &arValue2, unsigned int auiValue,
                             const Value *apValue) {
    toStringProto(arThunkInfo, arVM, arValue, arValue2, auiValue, apValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::AS3setUTCMilliseconds(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    applyTimeArgs(arValue, auiValue, aValueconstconst, Time_Ms, 0.0);
}

void Date::fullYearGet(double &arValue) {
    AS3getFullYear(arValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {

Object::Object(VM &arVM, const ClassInfo &arClassInfo) : Traits(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

GlobalObjectCPP::~GlobalObjectCPP() {}

void Date::fullYearSet(const Value &arValue, double adValue) {
    applyDateArg(Date_Year, adValue, static_cast<double>(GetLocalTZA()));
}

void Date::monthGet(double &arValue) {
    AS3getMonth(arValue);
}

void Date::monthSet(const Value &arValue, double adValue) {
    applyDateArg(Date_Month, adValue, static_cast<double>(GetLocalTZA()));
}

void Date::dateGet(double &arValue) {
    AS3getDate(arValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

Pickable<Instances::fl::Namespace> Namespace::MakeInternedInstance(Abc::NamespaceKind aeNamespaceKind, const ASString &arASString,
                                                                   const Value &arValue) {
    return pNamespaceFactory->MakeNamespace(aeNamespaceKind, arASString, arValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::dateSet(const Value &arValue, double adValue) {
    applyDateArg(Date_Day, adValue, static_cast<double>(GetLocalTZA()));
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

Instances::fl::Namespace &Namespace::GetInternedInstance(Abc::NamespaceKind aeNamespaceKind, const ASString &arASString,
                                                         const Value &arValue) {
    return pNamespaceFactory->GetNamespace(aeNamespaceKind, arASString, arValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::hoursGet(double &arValue) {
    AS3getHours(arValue);
}

void Date::hoursSet(const Value &arValue, double adValue) {
    applyTimeArg(Time_Hour, adValue, static_cast<double>(GetLocalTZA()));
}

void Date::minutesGet(double &arValue) {
    AS3getMinutes(arValue);
}

void Date::minutesSet(const Value &arValue, double adValue) {
    applyTimeArg(Time_Minute, adValue, static_cast<double>(GetLocalTZA()));
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Namespace::Namespace(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::secondsGet(double &arValue) {
    AS3getSeconds(arValue);
}

void Date::secondsSet(const Value &arValue, double adValue) {
    applyTimeArg(Time_Second, adValue, static_cast<double>(GetLocalTZA()));
}

void Date::millisecondsGet(double &arValue) {
    AS3getMilliseconds(arValue);
}

void Date::millisecondsSet(const Value &arValue, double adValue) {
    applyTimeArg(Time_Ms, adValue, static_cast<double>(GetLocalTZA()));
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

void Thunk::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::fullYearUTCSet(const Value &arValue, double adValue) {
    applyDateArg(Date_Year, adValue, 0.0);
}

void Date::monthUTCSet(const Value &arValue, double adValue) {
    applyDateArg(Date_Month, adValue, 0.0);
}

void Date::dateUTCSet(const Value &arValue, double adValue) {
    applyDateArg(Date_Day, adValue, 0.0);
}

void Date::hoursUTCGet(double &arValue) {
    AS3getUTCHours(arValue);
}

void Date::hoursUTCSet(const Value &arValue, double adValue) {
    applyTimeArg(Time_Hour, adValue, 0.0);
}

void Date::minutesUTCGet(double &arValue) {
    AS3getUTCMinutes(arValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

void MethodInd::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::minutesUTCSet(const Value &arValue, double adValue) {
    applyTimeArg(Time_Minute, adValue, 0.0);
}

void Date::secondsUTCGet(double &arValue) {
    AS3getUTCSeconds(arValue);
}

void Date::secondsUTCSet(const Value &arValue, double adValue) {
    applyTimeArg(Time_Second, adValue, 0.0);
}

void Date::millisecondsUTCSet(const Value &arValue, double adValue) {
    applyTimeArg(Time_Ms, adValue, 0.0);
}

void Date::timeGet(double &arValue) {
    arValue = TimeValue;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

void VTableInd::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::timezoneOffsetGet(double &arValue) {
    AS3getTimezoneOffset(arValue);
}

void Date::dayGet(double &arValue) {
    AS3getDay(arValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 {

void XMLParser::DeclExpatCallback(void *apBuffer, const char *apString, const char *apString2, int aiValue) {
    static_cast<XMLParser *>(apBuffer)->SetNodeKind(kDecl);
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

void Date::dayUTCGet(double &arValue) {
    AS3getUTCDay(arValue);
}

int Date::WeekDay(double adValue) {
    double dFmod = fmod(floor(adValue / 86400000.0) + 4.0, 7.0);
    if (static_cast<int>(dFmod) < 0)
        return static_cast<int>(dFmod) + 7;
    return static_cast<int>(dFmod);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

void ThunkFunction::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

double Date::DayFromYear(double adValue) {
    return floor((adValue - 1969.0) * 0.25) + (adValue - 1970.0) * 365.0 - floor((adValue - 1901.0) / 100.0) + floor((adValue - 1601.0) / 400.0);
}

void XMLList::GetDescendants(XMLList &arXMLList, const Multiname &arMultiname) {
    unsigned __int64 uiSize = List.GetSize();
    for (unsigned __int64 i = 0; i < uiSize; ++i)
        List[i]->GetDescendants(arXMLList, arMultiname);
}

int Date::MonthFromTime(double adValue) {
    double dYearFromTime = YearFromTime(adValue);
    return MonthFromYearDay(static_cast<int>(dYearFromTime),
        static_cast<int>(floor(adValue / 86400000.0) - (floor((dYearFromTime - 1969.0) * 0.25) + (dYearFromTime - 1970.0) * 365.0 - floor((dYearFromTime - 1901.0) / 100.0) + floor((dYearFromTime - 1601.0) / 400.0))));
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

unsigned int Function::GetFixedMemSize() const {
    return 104;
}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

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

void GlobalObjectCPP::print(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    trace(arValue, auiValue, aValueconstconst);
}

const SPtr<XML> &AttrGetFirst::GetFirst() const {
    return First;
}

ChildGetFirst::~ChildGetFirst() {}

double Date::HourFromTime(double adValue) {
    double dFmod = fmod(floor(adValue / 3600000.0), 24.0);
    if (0.0f > dFmod)
        return dFmod + 24.0;
    return dFmod;
}

ChildGetFirst::ChildGetFirst(XMLElement &arXMLElement) : XMLElement::CallBack(arXMLElement) {}

bool ChildGetFirst::Call(unsigned __int64 aiValue) {
    if (!First)
        First.SetPtr(Element.GetElementChildren()[aiValue]);
    return true;
}

double Date::MinFromTime(double adValue) {
    double dFmod = fmod(floor(adValue / 60000.0), 60.0);
    if (0.0f > dFmod)
        return dFmod + 60.0;
    return dFmod;
}

const SPtr<XML> &ChildGetFirst::GetFirst() const {
    return First;
}

double Date::SecFromTime(double adValue) {
    double dFmod = fmod(floor(adValue / 1000.0), 60.0);
    if (0.0f > dFmod)
        return dFmod + 60.0;
    return dFmod;
}

double Date::MsFromTime(double adValue) {
    double dFmod = fmod(adValue, 1000.0);
    if (0.0f > dFmod)
        return dFmod + 1000.0;
    return dFmod;
}

ChildGet::~ChildGet() {}

AttrGet::~AttrGet() {}

XML::Kind XMLElement::GetKind() const {
    return XML::kElement;
}

Namespace &XMLElement::GetCurrNamespace() const {
    return *Ns;
}

const ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> *XMLElement::GetInScopeNamespaces() const {
    return &Namespaces;
}

CheckResult XMLElement::AppendChild(const Value &arValue) {
    return InsertChildAt(Children.GetSize(), arValue);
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

void Array::lengthSet(const Value &arValue, unsigned long aiValue) {
    SA.Resize(aiValue);
}

void Array::AS3pop(Value &arValue) {
    if (SA.GetSize() != 0) {
        arValue.Assign(SA.At(SA.GetSize() - 1));
        if (SA.GetSize() != 0)
            SA.RemoveMultipleAt(SA.GetSize() - 1, 1, Impl::SparseArray::opCut);
    }
}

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

void Array::AS3reverse(SPtr<Array> &arSPtr) {
    SA.Reverse();
    arSPtr.SetPtr(this);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

void GlobalObject::MakeObject(Value &arValue, Traits &arTraits) {}

bool GlobalObject::IsGlobal() const {
    return true;
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

String::String(ClassTraits::Traits &arTraits) : Class(arTraits) {}

void String::fromCharCode(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    AS3fromCharCode(arValue, auiValue, aValueconstconst);
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl {

unsigned int GlobalObjectScript::GetFixedMemSize() const {
    return 72;
}

VMAbcFile *GlobalObjectScript::GetFilePtr() const {
    return File;
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Date::Date(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

bool XMLElement::HasSimpleContent() const {
    unsigned __int64 uiSize = Children.GetSize();
    for (unsigned __int64 i = 0; i < uiSize; ++i) {
        if (Children[i]->GetKind() == XML::kElement)
            return false;
    }
    return true;
}

void Array::ForEachChild_GC(RefCountCollector<328> *apRefCountCollector,
                            void (*apValue)(RefCountCollector<328> *, const RefCountBaseGC<328> **)) const {
    Object::ForEachChild_GC(apRefCountCollector, apValue);
    SA.ForEachChild_GC(apRefCountCollector, apValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

XMLList::XMLList(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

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

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

Array::Array(ClassTraits::Traits &arTraits) : Class(arTraits), CASEINSENSITIVE(1), DESCENDING(2), UNIQUESORT(4), RETURNINDEXEDARRAY(8),
             NUMERIC(16) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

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

void XML::prototypeSet(const Value &arValue, const Value &arValue2) {}

void XML::AS3hasOwnProperty(bool &arValue, const ASString &arASString) {
    arValue = HasOwnProperty(arASString);
}

void XML::AS3appendChild(SPtr<XML> &arSPtr, const Value &arValue) {
    AppendChild(arValue);
}

void XML::AS3hasComplexContent(bool &arValue) {
    arValue = !HasSimpleContent();
}

void XML::AS3hasSimpleContent(bool &arValue) {
    arValue = HasSimpleContent();
}

void XML::AS3length(long &arValue) {
    arValue = 1;
}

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

XML::~XML() {}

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

CheckResult XML::InsertChildAfter(const Value &arValue, const Value &arValue2) {
    return CheckResult(false);
}

CheckResult XML::InsertChildBefore(const Value &arValue, const Value &arValue2) {
    return CheckResult(false);
}

void XML::DeleteChildren(XML *apXML) {}

void XML::DeleteByIndex(unsigned __int64 aiValue) {}

const ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> *XML::GetInScopeNamespaces() const {
    return 0;
}

void XML::AddInScopeNamespace(const Namespace &arNamespace) {}

void XML::AppendChild(const SPtr<XML> &arSPtr) {}

CheckResult XML::AppendChild(const Value &arValue) {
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

XML *XML::RemoveNamespace(const Value &arValue) {
    return this;
}

CheckResult XML::Replace(const Multiname &arMultiname, const Value &arValue) {
    return CheckResult(true);
}

CheckResult XML::AS3Replace(const Multiname &arMultiname, const Value &arValue) {
    return CheckResult(true);
}

void XML::SetChildren(const Value &arValue) {}

CheckResult XML::DeleteProperty(const Multiname &arMultiname) {
    return Object::DeleteProperty(arMultiname);
}

void XML::SetNamespace(Namespace &arNamespace) {}

void XML::SetNamespace2(Namespace &arNamespace) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

XML::XML(ClassTraits::Traits &arTraits) : Class(arTraits), ignoreComments(true), ignoreProcessingInstructions(true),
         ignoreWhitespace(true), prettyPrinting(true), prettyIndent(2) {}

void XML::settings(SPtr<Instances::fl::Object> &arSPtr) {
    AS3settings(arSPtr);
}

void XML::setSettings(const Value &arValue, const Value &arValue2) {
    AS3setSettings(arValue, arValue2);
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
