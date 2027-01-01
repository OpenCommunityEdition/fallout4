#pragma once
#include "scaleform/gfx/as3/as3_avmdisplayobj.h"
#include "scaleform/gfx/as3/as3_avminteractiveobj.h"

// What the sources of the combined object for ActionScript 3 define of the display objects, and what the compiler puts inline there.

namespace Scaleform {

namespace GFx {

namespace AS3 {

inline void AvmDisplayObj::ReleaseAS3Obj() {
    pAS3CollectiblePtr = NULL;
    pAS3RawPtr = NULL;
}

inline void AvmDisplayObj::ForceShutdown() { ReleaseAS3Obj(); }

// From now on the object may be collected.
inline void AvmDisplayObj::OnEventLoad() { SetAS3ObjCollectible(GetAS3Obj()); }

inline void AvmInteractiveObj::OnEventLoad() { AvmDisplayObj::OnEventLoad(); }

inline AvmInteractiveObj::AvmInteractiveObj(InteractiveObject *pdispObj) : AvmDisplayObj(pdispObj), MouseOverCnt(0), Flags(0) {
    pdispObj->SetTabIndex(-1);
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
