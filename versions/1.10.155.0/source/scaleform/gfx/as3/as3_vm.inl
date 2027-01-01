#pragma once
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_namespace.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"

// What the sources of the combined object for ActionScript 3 define of VM and Traits, and what the compiler puts inline there.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline const Class &Traits::GetConstructor() const {
    if (!HasConstructorSetup())
        InitOnDemand();
    return *pConstructor;
}

inline Class &Traits::GetConstructor() {
    if (!HasConstructorSetup())
        InitOnDemand();
    return *pConstructor;
}

inline Instances::fl::Namespace &Multiname::GetNamespace() const { return *static_cast<Instances::fl::Namespace *>(Obj.GetPtr()); }

inline void *Traits::Alloc() const {
    const AllocInfo info(337, 0, 0);
    return GetVM().GetMemoryHeap()->Alloc(MemSize, &info);
}

inline InstanceTraits::Traits &VM::GetITraitsBoolean() const { return TraitsBoolean->GetInstanceTraits(); }

inline InstanceTraits::Traits &VM::GetITraitsNumber() const { return TraitsNumber->GetInstanceTraits(); }

inline InstanceTraits::Traits &VM::GetITraitsSInt() const { return TraitsInt->GetInstanceTraits(); }

inline InstanceTraits::Traits &VM::GetITraitsUInt() const { return TraitsUint->GetInstanceTraits(); }

inline InstanceTraits::Traits &VM::GetITraitsString() const { return TraitsString->GetInstanceTraits(); }

inline InstanceTraits::Traits &VM::GetITraitsArray() const { return TraitsArray->GetInstanceTraits(); }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
