#include "bsscript/bsscriptcompiledscriptloader.h"
#include "bsscript/bsscriptistore.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript {

void CompiledScriptLoader::SetScriptStore(const BSTSmartPointer<IStore, BSTSmartPointerIntrusiveRefCount> &apNewStore) {
    pScriptStore = apNewStore;
}

}  // namespace BSScript
