#pragma once

class PipboyCommand;
class PipboyCommandResult;
namespace Json { class Value; }

class PipboyCommand {
public:
    virtual ~PipboyCommand();
    virtual void Init(Json::Value &) {}
protected:
    virtual const PipboyCommandResult *DoValidate() const;
    virtual const PipboyCommandResult *DoExecute() = 0;
private:
    PipboyCommand(const PipboyCommand &auiId);
public:
    PipboyCommand(unsigned int auiId);
    const PipboyCommandResult *Validate();
    const PipboyCommandResult *Execute();
    const bool QIsReadonly() const { return IsReadOnly; }
private:
    PipboyCommand &operator=(const PipboyCommand &);
protected:
    const unsigned int uiId;
    const PipboyCommandResult *pValidationResult;
    const PipboyCommandResult *pExecutionResult;
    bool IsReadOnly;
};
