#pragma once

class BSFixedString;

namespace `anonymous-namespace' {

struct EffectIDData {
private:
    EffectIDData(const `anonymous-namespace'::EffectIDData &);
public:
    EffectIDData(const BSFixedString &, unsigned int);
private:
    `anonymous-namespace'::EffectIDData & operator=(const `anonymous-namespace'::EffectIDData &);
public:
    const BSFixedString & rsName;  // 0x0
    unsigned int uiID;  // 0x8
};

}  // namespace `anonymous-namespace'
