#pragma once
#include <functional>
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"

class BSFixedString;
class BSFixedStringCS;
class TESForm;

namespace CustomOverlay { namespace {

enum Command {
    Invalid,
    Value,
};

class GlobalBoolProvider : public IBoolProvider {
    GlobalBoolProvider(const GlobalBoolProvider &);
public:
    GlobalBoolProvider();
    virtual bool Convert(TESForm *, const ICustomOverlay *, const BSFixedString &, bool &,
                         const std::function<void __cdecl(char const *)> &) const;
private:
    GlobalBoolProvider &operator=(const GlobalBoolProvider &);
};

class GlobalDisplayProvider : public IDisplayProvider {
    GlobalDisplayProvider(const GlobalDisplayProvider &);
public:
    GlobalDisplayProvider();
    virtual bool GetDisplayString(TESForm *, const ICustomOverlay *, const BSFixedString &, BSFixedStringCS &) const;
private:
    GlobalDisplayProvider &operator=(const GlobalDisplayProvider &);
};

}}  // namespace CustomOverlay
