#pragma once

class BSFixedString;
namespace BSScript { class IObjectProcessor; struct ILoader; }

namespace BSScript {

class IObjectProcessor {
public:
    virtual ~IObjectProcessor();
    virtual BSScript::IObjectProcessor * Clone() const = 0;
    virtual void SetLoader(BSScript::ILoader *) = 0;
    virtual bool Process(const BSFixedString &) = 0;
};

}  // namespace BSScript
