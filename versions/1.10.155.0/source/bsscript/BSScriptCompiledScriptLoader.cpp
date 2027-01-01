#include "bsscript/bsscriptcompiledscriptloader.h"
#include "bsscript/bsscriptistore.h"
#include "bsscript/bsscriptutilities.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript { namespace {

BSFixedString sEmptyStatePrintableNameC("<empty state>");
BSFixedString sUnknownFilenameC("<unknown file>");
BSFixedString sUnknownUsernameC("<unknown user>");
BSFixedString sUnknownComputerNameC("<unknown computer>");

}}  // namespace BSScript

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

bool BSScript::CompiledScriptLoader::ReadDocString(BSFixedString &arsString) {
    if (QLoadDocStrings())
        return StringTable.ReadString(*pScriptStore, arsString);
    bool bresult = StringTable.SkipString(*pScriptStore);
    arsString = BSFixedString::QEmptyString();
    return bresult;
}
