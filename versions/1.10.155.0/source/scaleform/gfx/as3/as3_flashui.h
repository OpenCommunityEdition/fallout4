#pragma once

// What a method that exists only by name tells the one who watches the movie.
#define WARN_NOT_IMPLEMENTED(method) GetVM().GetUI().Output(FlashUI::Output_Warning, "The method " method "() is not implemented\n")

namespace Scaleform {

namespace GFx {

namespace AS3 {

class FlashUI {
public:
    enum OutputMessageType {
        Output_Message,
        Output_Error,
        Output_Warning,
        Output_Action,
    };
    enum StateType {
        sError,
        sBreakpoint,
        sPreStep,
        sStep,
    };
    virtual ~FlashUI() {}
    virtual void Output(Scaleform::GFx::AS3::FlashUI::OutputMessageType, const char *) = 0;
    virtual bool OnOpCode(unsigned __int64) = 0;
    FlashUI() : State(sError), NeedToCheck(false) {}
    void SetHandleBreakpoint();
    void SetHandleStep();
    void SetHandleError();
    Scaleform::GFx::AS3::FlashUI::StateType GetState();
    bool NeedToCheckOpCode() const { return NeedToCheck; }
protected:
    void SetState(Scaleform::GFx::AS3::FlashUI::StateType state) { State = state; }
public:
    void SetNeedToCheckOpCode(bool needToCheck) { NeedToCheck = needToCheck; }
protected:
    Scaleform::GFx::AS3::FlashUI::StateType State;  // 0x8
    bool NeedToCheck;  // 0xc
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
