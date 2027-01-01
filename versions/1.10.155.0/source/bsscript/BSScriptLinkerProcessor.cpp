#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsscript/bsscriptlinkerprocessor.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript {

LinkerProcessor::LinkerProcessor(ErrorLogger &arErrorHandler, BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo,
                                 BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> &arClassMap,
                                 BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>,
                                 BSTDefaultScatterTable> &arStructMap) : pVM(0), rErrorHandler(arErrorHandler), pLoader(0),
                                 pTypeLinkedCallback(0), bForceReload(false), rClassMap(arClassMap), rStructMap(arStructMap) {}

void LinkerProcessor::SetLoader(ILoader *apNewLoader) {
    pLoader = apNewLoader;
}

}  // namespace BSScript
