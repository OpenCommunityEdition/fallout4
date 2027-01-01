#include "bscore/bsspinlock.h"
#include "bsscript/bsscriptstruct.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bssystem/bstsmartpointer.h"

extern const unsigned __int64 uiEllipsisLenC;

namespace BSScript { namespace {

const unsigned __int64 uiTerminatorLenC = uiEllipsisLenC + 2;

}}  // namespace BSScript

namespace BSScript {

Struct::Struct(const BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> &apType) : pType(apType), bConstructed(false),
               bValid(true) {}

}  // namespace BSScript
