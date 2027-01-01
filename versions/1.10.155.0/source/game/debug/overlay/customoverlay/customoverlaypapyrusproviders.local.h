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
    HasScript,
    Var,
    Timer,
    GameTimer,
    State,
};

class PapyrusBoolProvider : public IBoolProvider {
    PapyrusBoolProvider(const PapyrusBoolProvider &);
public:
    PapyrusBoolProvider();
    virtual bool Convert(TESForm *, const ICustomOverlay *, const BSFixedString &, bool &,
                         const std::function<void __cdecl(char const *)> &) const;
private:
    PapyrusBoolProvider &operator=(const PapyrusBoolProvider &);
};

class PapyrusDisplayProvider : public IDisplayProvider {
    PapyrusDisplayProvider(const PapyrusDisplayProvider &);
public:
    PapyrusDisplayProvider();
    virtual bool GetDisplayString(TESForm *, const ICustomOverlay *, const BSFixedString &, BSFixedStringCS &) const;
private:
    PapyrusDisplayProvider &operator=(const PapyrusDisplayProvider &);
};

class PapyrusFormProvider : public IFormProvider {
    PapyrusFormProvider(const PapyrusFormProvider &);
public:
    PapyrusFormProvider();
    virtual bool GetForm(TESForm *, const ICustomOverlay *, const BSFixedString &, TESForm *&,
                         const std::function<void __cdecl(char const *)> &) const;
private:
    PapyrusFormProvider &operator=(const PapyrusFormProvider &);
};

}}  // namespace CustomOverlay
