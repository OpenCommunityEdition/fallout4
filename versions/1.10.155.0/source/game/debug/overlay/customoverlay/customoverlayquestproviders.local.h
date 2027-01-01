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
    Enabled,
    State,
    CurrentStage,
    StageDone,
    Priority,
    Alias,
};

class QuestBoolProvider : public IBoolProvider {
    QuestBoolProvider(const QuestBoolProvider &);
public:
    QuestBoolProvider();
    virtual bool Convert(TESForm *, const ICustomOverlay *, const BSFixedString &, bool &,
                         const std::function<void __cdecl(char const *)> &) const;
private:
    QuestBoolProvider &operator=(const QuestBoolProvider &);
};

class QuestDisplayProvider : public IDisplayProvider {
    QuestDisplayProvider(const QuestDisplayProvider &);
public:
    QuestDisplayProvider();
    virtual bool GetDisplayString(TESForm *, const ICustomOverlay *, const BSFixedString &, BSFixedStringCS &) const;
private:
    QuestDisplayProvider &operator=(const QuestDisplayProvider &);
};

class QuestFormProvider : public IFormProvider {
    QuestFormProvider(const QuestFormProvider &);
public:
    QuestFormProvider();
    virtual bool GetForm(TESForm *, const ICustomOverlay *, const BSFixedString &, TESForm *&,
                         const std::function<void __cdecl(char const *)> &) const;
private:
    QuestFormProvider &operator=(const QuestFormProvider &);
};

}}  // namespace CustomOverlay
