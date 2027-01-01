#pragma once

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
    virtual ~FlashUI();
    virtual void Output(Scaleform::GFx::AS3::FlashUI::OutputMessageType, const char *) = 0;
    virtual bool OnOpCode(unsigned __int64) = 0;
    FlashUI();
    void SetHandleBreakpoint();
    void SetHandleStep();
    void SetHandleError();
    Scaleform::GFx::AS3::FlashUI::StateType GetState();
    bool NeedToCheckOpCode() const;
protected:
    void SetState(Scaleform::GFx::AS3::FlashUI::StateType);
public:
    void SetNeedToCheckOpCode(bool);
protected:
    Scaleform::GFx::AS3::FlashUI::StateType State;  // 0x8
    bool NeedToCheck;  // 0xc
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
