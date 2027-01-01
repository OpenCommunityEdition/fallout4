#include "bsscript/bsscriptcompiledscriptloader.h"
#include "bsscript/bsscriptistore.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript {

CompiledScriptLoader::CompiledScriptLoader(ErrorLogger &arErrorHandler, bool abLoadDebugInfo, bool abLoadDocStrings) :
                                           rErrorHandler(arErrorHandler), ucFileMajorVersion(0), ucFileMinorVersion(0), ucLoadFlags(0) {
    if (abLoadDebugInfo)
        ucLoadFlags = 1;
    if (abLoadDocStrings)
        ucLoadFlags |= 2;
}

void CompiledScriptLoader::SetScriptStore(const BSTSmartPointer<IStore, BSTSmartPointerIntrusiveRefCount> &apNewStore) {
    pScriptStore = apNewStore;
}

}  // namespace BSScript
