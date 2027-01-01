#include "bscore/bsassert.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"

#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\CustomOverlay\\CustomOverlayProviders.cpp"

namespace CustomOverlay {

template <class T>
class ProviderMap : public BSTSingletonImplicit<ProviderMap<T> > {
public:
    ProviderMap() {}
    void Register(const BSFixedString &asName, T *apProvider) {
        if (apProvider && asName.QLength() > 0) {
            BSASSERT(34, !GetProvider(asName), "Attempted to register duplicate provider with custom overlay");
            Providers.SetAt(asName, apProvider);
        }
    }
    void Unregister(const BSFixedString &asName) { Providers.Remove(asName); }
    T *GetProvider(const BSFixedString &asName) const {
        T *pprovider = nullptr;
        Providers.GetAt(asName, pprovider);
        return pprovider;
    }
private:
    BSTHashMap<BSFixedString, T *> Providers;
};

void RegisterProvider(const BSFixedString &asName, IBoolProvider *apSource) {
    ProviderMap<IBoolProvider>::QInstance().Register(asName, apSource);
}

void RegisterProvider(const BSFixedString &asName, IFormProvider *apSource) {
    ProviderMap<IFormProvider>::QInstance().Register(asName, apSource);
}

void RegisterProvider(const BSFixedString &asName, IDisplayProvider *apSource) {
    ProviderMap<IDisplayProvider>::QInstance().Register(asName, apSource);
}

void RegisterProvider(const BSFixedString &asName, IActionProvider *apSource) {
    ProviderMap<IActionProvider>::QInstance().Register(asName, apSource);
}

void RemoveBoolProvider(const BSFixedString &asName) {
    ProviderMap<IBoolProvider>::QInstance().Unregister(asName);
}

void RemoveFormProvider(const BSFixedString &asName) {
    ProviderMap<IFormProvider>::QInstance().Unregister(asName);
}

void RemoveDisplayProvider(const BSFixedString &asName) {
    ProviderMap<IDisplayProvider>::QInstance().Unregister(asName);
}

void RemoveActionProvider(const BSFixedString &asName) {
    ProviderMap<IActionProvider>::QInstance().Unregister(asName);
}

IBoolProvider *GetBoolProvider(const BSFixedString &asName) {
    return ProviderMap<IBoolProvider>::QInstance().GetProvider(asName);
}

IFormProvider *GetFormProvider(const BSFixedString &asName) {
    return ProviderMap<IFormProvider>::QInstance().GetProvider(asName);
}

IDisplayProvider *GetDisplayProvider(const BSFixedString &asName) {
    return ProviderMap<IDisplayProvider>::QInstance().GetProvider(asName);
}

IActionProvider *GetActionProvider(const BSFixedString &asName) {
    return ProviderMap<IActionProvider>::QInstance().GetProvider(asName);
}

}  // namespace CustomOverlay
