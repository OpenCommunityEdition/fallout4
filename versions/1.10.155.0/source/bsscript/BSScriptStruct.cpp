#include "bscore/bsspinlock.h"
#include "bsscript/bsscriptstruct.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript {

Struct::Struct(const BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> &apType) : pType(apType), bConstructed(false),
               bValid(true) {}

}  // namespace BSScript
