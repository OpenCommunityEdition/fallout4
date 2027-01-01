#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsscript/bsscriptiobjectprocessor.h"
#include "bsscript/bsscriptlinkerprocessor.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

#undef BS_FILE
#define BS_FILE "BSScriptLinkerProcessor.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace BSScript { namespace {

BSFixedString sNoneTypeC("NONE");
BSFixedString sStringTypeC("STRING");
BSFixedString sIntTypeC("INT");
BSFixedString sFloatTypeC("FLOAT");
BSFixedString sBoolTypeC("BOOL");
BSFixedString sVarTypeC("VAR");
BSFixedString sPropertyAutoArg1C("arg1");

}}  // namespace BSScript

namespace BSScript {

LinkerProcessor::LinkerProcessor(ErrorLogger &arErrorHandler, BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo,
                                 BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> &arClassMap,
                                 BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>,
                                 BSTDefaultScatterTable> &arStructMap) : pVM(0), rErrorHandler(arErrorHandler), pLoader(0),
                                 pTypeLinkedCallback(0), bForceReload(false), rClassMap(arClassMap), rStructMap(arStructMap) {}

IObjectProcessor *LinkerProcessor::Clone() const {
    AutoMemContext memContext(MC_VM_SYSTEM, true, BS_FILE, 75);
    LinkerProcessor *pLinkerProcessor = new LinkerProcessor(rErrorHandler, rClassMap, rStructMap);
    pLinkerProcessor->pLoader = pLoader;
    return pLinkerProcessor;
}

void LinkerProcessor::SetLoader(ILoader *apNewLoader) {
    pLoader = apNewLoader;
}

}  // namespace BSScript
