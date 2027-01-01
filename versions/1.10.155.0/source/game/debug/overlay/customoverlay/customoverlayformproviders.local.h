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
    ID,
    Name,
    Type,
};

class FormBoolProvider : public IBoolProvider {
    FormBoolProvider(const FormBoolProvider &);
public:
    FormBoolProvider();
    virtual bool Convert(TESForm *, const ICustomOverlay *, const BSFixedString &, bool &,
                         const std::function<void __cdecl(char const *)> &) const;
private:
    FormBoolProvider &operator=(const FormBoolProvider &);
};

class FormDisplayProvider : public IDisplayProvider {
    FormDisplayProvider(const FormDisplayProvider &);
public:
    FormDisplayProvider();
    virtual bool GetDisplayString(TESForm *, const ICustomOverlay *, const BSFixedString &, BSFixedStringCS &) const;
private:
    FormDisplayProvider &operator=(const FormDisplayProvider &);
};

class FormFormProvider : public IFormProvider {
    FormFormProvider(const FormFormProvider &);
public:
    FormFormProvider();
    virtual bool GetForm(TESForm *, const ICustomOverlay *, const BSFixedString &, TESForm *&,
                         const std::function<void __cdecl(char const *)> &) const;
private:
    FormFormProvider &operator=(const FormFormProvider &);
};

}}  // namespace CustomOverlay
