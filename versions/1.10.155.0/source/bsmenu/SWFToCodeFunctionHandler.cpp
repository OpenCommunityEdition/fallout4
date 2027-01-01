#include "bsmenu/swftocodefunctionhandler.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/gfx/gfx_player.h"

namespace nsSWFFunctionHandler {

BSFixedString strCodeObjName("BGSCodeObj");
BSFixedString strCreateFuncName("onCodeObjCreate");
BSFixedString strCleanupFuncName("onCodeObjDestruction");

}  // namespace nsSWFFunctionHandler

SWFToCodeFunctionHandler::~SWFToCodeFunctionHandler() {}

void SWFToCodeFunctionHandler::MapCodeObjectFunctions() {}

void SWFToCodeFunctionHandler::Call(const Scaleform::GFx::FunctionHandler::Params &arParams) {}
