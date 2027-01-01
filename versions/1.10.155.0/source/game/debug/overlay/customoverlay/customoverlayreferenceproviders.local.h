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
    BaseValue,
    ValuePercentage,
};

class ReferenceBoolProvider : public IBoolProvider {
    ReferenceBoolProvider(const ReferenceBoolProvider &);
public:
    ReferenceBoolProvider();
    virtual bool Convert(TESForm *, const ICustomOverlay *, const BSFixedString &, bool &,
                         const std::function<void __cdecl(char const *)> &) const;
private:
    ReferenceBoolProvider &operator=(const ReferenceBoolProvider &);
};

class ReferenceDisplayProvider : public IDisplayProvider {
    ReferenceDisplayProvider(const ReferenceDisplayProvider &);
public:
    ReferenceDisplayProvider();
    virtual bool GetDisplayString(TESForm *, const ICustomOverlay *, const BSFixedString &, BSFixedStringCS &) const;
private:
    ReferenceDisplayProvider &operator=(const ReferenceDisplayProvider &);
};

}}  // namespace CustomOverlay
