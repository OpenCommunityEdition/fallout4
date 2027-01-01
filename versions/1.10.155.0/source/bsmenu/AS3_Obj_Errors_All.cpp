#include <stddef.h>
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_error.h"
#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_eoferror.h"
#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_illegaloperationerror.h"
#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_invalidswferror.h"
#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_ioerror.h"
#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_memoryerror.h"
#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_scripttimeouterror.h"
#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_stackoverflowerror.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_errors {

EOFError::EOFError(VM &vm, const ClassInfo &ci) : fl_errors::IOError(vm, ci) {}

Pickable<Traits> EOFError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) EOFError(vm, AS3::fl_errors::EOFErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_errors::EOFErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_errors

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_errors {

const TypeInfo EOFErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl_errors::EOFError::InstanceType),
    0, 0, 0, 0,
    "EOFError", "flash.errors", &AS3::fl_errors::IOErrorTI,
    TypeInfo::None
};

const ClassInfo EOFErrorCI = {
    &EOFErrorTI,
    ClassTraits::fl_errors::EOFError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_errors

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_errors {

IllegalOperationError::IllegalOperationError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> IllegalOperationError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IllegalOperationError(vm, AS3::fl_errors::IllegalOperationErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_errors::IllegalOperationErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_errors

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_errors {

const TypeInfo IllegalOperationErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl_errors::IllegalOperationError::InstanceType),
    0, 0, 0, 0,
    "IllegalOperationError", "flash.errors", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo IllegalOperationErrorCI = {
    &IllegalOperationErrorTI,
    ClassTraits::fl_errors::IllegalOperationError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_errors

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_errors {

InvalidSWFError::InvalidSWFError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> InvalidSWFError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) InvalidSWFError(vm, AS3::fl_errors::InvalidSWFErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_errors::InvalidSWFErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_errors

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_errors {

const TypeInfo InvalidSWFErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl_errors::InvalidSWFError::InstanceType),
    0, 0, 0, 0,
    "InvalidSWFError", "flash.errors", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo InvalidSWFErrorCI = {
    &InvalidSWFErrorTI,
    ClassTraits::fl_errors::InvalidSWFError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_errors

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_errors {

IOError::IOError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> IOError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) IOError(vm, AS3::fl_errors::IOErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_errors::IOErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_errors

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_errors {

const TypeInfo IOErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl_errors::IOError::InstanceType),
    0, 0, 0, 0,
    "IOError", "flash.errors", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo IOErrorCI = {
    &IOErrorTI,
    ClassTraits::fl_errors::IOError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_errors

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_errors {

MemoryError::MemoryError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> MemoryError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) MemoryError(vm, AS3::fl_errors::MemoryErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_errors::MemoryErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_errors

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_errors {

const TypeInfo MemoryErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl_errors::MemoryError::InstanceType),
    0, 0, 0, 0,
    "MemoryError", "flash.errors", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo MemoryErrorCI = {
    &MemoryErrorTI,
    ClassTraits::fl_errors::MemoryError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_errors

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_errors {

ScriptTimeoutError::ScriptTimeoutError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> ScriptTimeoutError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ScriptTimeoutError(vm, AS3::fl_errors::ScriptTimeoutErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_errors::ScriptTimeoutErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_errors

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_errors {

const TypeInfo ScriptTimeoutErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl_errors::ScriptTimeoutError::InstanceType),
    0, 0, 0, 0,
    "ScriptTimeoutError", "flash.errors", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo ScriptTimeoutErrorCI = {
    &ScriptTimeoutErrorTI,
    ClassTraits::fl_errors::ScriptTimeoutError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_errors

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_errors {

StackOverflowError::StackOverflowError(VM &vm, const ClassInfo &ci) : fl::Error(vm, ci) {}

Pickable<Traits> StackOverflowError::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) StackOverflowError(vm, AS3::fl_errors::StackOverflowErrorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_errors::StackOverflowErrorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_errors

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_errors {

const TypeInfo StackOverflowErrorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl_errors::StackOverflowError::InstanceType),
    0, 0, 0, 0,
    "StackOverflowError", "flash.errors", &AS3::fl::ErrorTI,
    TypeInfo::None
};

const ClassInfo StackOverflowErrorCI = {
    &StackOverflowErrorTI,
    ClassTraits::fl_errors::StackOverflowError::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_errors
