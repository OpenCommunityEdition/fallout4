#pragma once
#include <functional>
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"

class BSFixedString;
class TESForm;

namespace CustomOverlay { namespace {

class ConsoleActionProvider : public IActionProvider {
    ConsoleActionProvider(const ConsoleActionProvider &);
public:
    ConsoleActionProvider();
    virtual void ExecuteAction(TESForm *, const ICustomOverlay *, const BSFixedString &,
                               const std::function<void __cdecl(char const *)> &) const;
private:
    ConsoleActionProvider &operator=(const ConsoleActionProvider &);
};

class ConsoleFormProvider : public IFormProvider {
    ConsoleFormProvider(const ConsoleFormProvider &);
public:
    ConsoleFormProvider();
    virtual bool GetForm(TESForm *, const ICustomOverlay *, const BSFixedString &, TESForm *&,
                         const std::function<void __cdecl(char const *)> &) const;
private:
    ConsoleFormProvider &operator=(const ConsoleFormProvider &);
};

}}  // namespace CustomOverlay
