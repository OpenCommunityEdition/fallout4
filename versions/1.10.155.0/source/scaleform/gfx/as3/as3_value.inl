#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_value.h"

// What the sources of the combined object for ActionScript 3 define of Value, and what the compiler puts inline there.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline void Value::AddRefInternal() const {
    switch (GetKind()) {
    case kString:
        AddRefString();
        break;
    case kNamespace:
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction:
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        if (value.VS._2.VObj)
            value.VS._2.VObj->AddRef();
        break;
    default:
        break;
    }
}

inline void Value::AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }

inline void Value::ReleaseWeakRef() {
    Bonus.pWeakProxy->Release();
    Flags &= ~(kindMask | weakRefMask);
    Bonus.pWeakProxy = NULL;
    value.VS._1.VStr = NULL;
    value.VS._2.VObj = NULL;
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
