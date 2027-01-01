#pragma once

class BSFixedStringCS;
class PipboyCommandResult;
namespace Json { class Value; }

class PipboyCommandResult {
public:
    virtual ~PipboyCommandResult();
    virtual void Serialize(Json::Value & serializedResult) const;
private:
    PipboyCommandResult(const PipboyCommandResult &);
public:
    PipboyCommandResult(unsigned int auiCommandId, bool abSucceeded, bool abShouldReply);
    bool Succeeded() const;
    bool ShouldReply() const;
private:
    PipboyCommandResult & operator=(const PipboyCommandResult &);
    static const BSFixedStringCS CommandIdKeySC;
    static const BSFixedStringCS CommandSuccessKeySC;
    const unsigned int uiCommandId;  // 0x8
    const bool bSucceeded;  // 0xc
    const bool bShouldReply;  // 0xd
};
