#pragma once

class BSFixedStringCS;
class PipboyCommandResult;
namespace Json { class Value; }

class PipboyCommandResult {
public:
    virtual ~PipboyCommandResult() {}
    virtual void Serialize(Json::Value &serializedResult) const;
private:
    PipboyCommandResult(const PipboyCommandResult &);
public:
    PipboyCommandResult(unsigned int auiCommandId, bool abSucceeded, bool abShouldReply);
    bool Succeeded() const { return bSucceeded; }
    bool ShouldReply() const { return bShouldReply; }
private:
    PipboyCommandResult &operator=(const PipboyCommandResult &);
    static const BSFixedStringCS CommandIdKeySC;
    static const BSFixedStringCS CommandSuccessKeySC;
    const unsigned int uiCommandId;
    const bool bSucceeded;
    const bool bShouldReply;
};
