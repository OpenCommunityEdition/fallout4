#pragma once
#include "scaleform/gfx/gfx_player.h"

namespace Scaleform { namespace GFx { class Movie; class Value; }}

class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler {
public:
    virtual void MapCodeObjectFunctions();
    SWFToCodeFunctionHandler() {}
    virtual ~SWFToCodeFunctionHandler();
    void RegisterCodeObject(Scaleform::GFx::Movie & arMovie, Scaleform::GFx::Value & arMenuObj);
    void UnregisterCodeObject(Scaleform::GFx::Value & arMenuObj);
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &);
    void MapCodeMethodToASFunction(const char * astrFuncName, int aiFuncID);
};
