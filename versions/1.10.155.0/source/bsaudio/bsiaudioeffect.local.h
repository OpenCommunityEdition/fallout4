#pragma once

class BSFixedString;

namespace {

struct EffectIDData {
private:
    EffectIDData(const EffectIDData &);
public:
    EffectIDData(const BSFixedString &, unsigned int);
private:
    EffectIDData & operator=(const EffectIDData &);
public:
    const BSFixedString & rsName;  // 0x0
    unsigned int uiID;  // 0x8
};

}  // namespace
