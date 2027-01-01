#pragma once
#include <functional>
#include "game/debug/overlay/customoverlay/customoverlay.h"

class BSFixedString;
class BSFixedStringCS;
class TESForm;

namespace CustomOverlay {

class IBoolProvider {
public:
    virtual bool Convert(TESForm *, const ICustomOverlay *, const BSFixedString &, bool &,
                         const std::function<void(const char *)> &) const = 0;
private:
    IBoolProvider(const IBoolProvider &);
public:
    IBoolProvider() {}
protected:
    ~IBoolProvider() {}
private:
    IBoolProvider &operator=(const IBoolProvider &);
};

class IFormProvider {
public:
    virtual bool GetForm(TESForm *, const ICustomOverlay *, const BSFixedString &, TESForm *&,
                         const std::function<void(const char *)> &) const = 0;
private:
    IFormProvider(const IFormProvider &);
public:
    IFormProvider() {}
protected:
    ~IFormProvider() {}
private:
    IFormProvider &operator=(const IFormProvider &);
};

class IDisplayProvider {
public:
    virtual bool GetDisplayString(TESForm *, const ICustomOverlay *, const BSFixedString &, BSFixedStringCS &) const = 0;
private:
    IDisplayProvider(const IDisplayProvider &);
public:
    IDisplayProvider() {}
protected:
    ~IDisplayProvider() {}
private:
    IDisplayProvider &operator=(const IDisplayProvider &);
};

class IActionProvider {
public:
    virtual void ExecuteAction(TESForm *, const ICustomOverlay *, const BSFixedString &,
                               const std::function<void(const char *)> &) const = 0;
private:
    IActionProvider(const IActionProvider &);
public:
    IActionProvider() {}
protected:
    ~IActionProvider() {}
private:
    IActionProvider &operator=(const IActionProvider &);
};

// The providers are known by their names, a list for each kind of them.
void RegisterProvider(const BSFixedString &asName, IBoolProvider *apProvider);
void RegisterProvider(const BSFixedString &asName, IFormProvider *apProvider);
void RegisterProvider(const BSFixedString &asName, IDisplayProvider *apProvider);
void RegisterProvider(const BSFixedString &asName, IActionProvider *apProvider);

void RemoveBoolProvider(const BSFixedString &asName);
void RemoveFormProvider(const BSFixedString &asName);
void RemoveDisplayProvider(const BSFixedString &asName);
void RemoveActionProvider(const BSFixedString &asName);

IBoolProvider *GetBoolProvider(const BSFixedString &asName);
IFormProvider *GetFormProvider(const BSFixedString &asName);
IDisplayProvider *GetDisplayProvider(const BSFixedString &asName);
IActionProvider *GetActionProvider(const BSFixedString &asName);

template <class T>
struct AutoRegisterProvider {
    AutoRegisterProvider(const char *asName) { RegisterProvider(BSFixedString(asName), &provider); }

    T provider;
};

}  // namespace CustomOverlay
