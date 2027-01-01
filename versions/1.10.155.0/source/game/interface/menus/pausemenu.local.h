#pragma once
#include "bscore/bscoretypes.h"
#include "game/interface/uimessagedata.h"
#include "shared/ai/actorvalue.h"

class TESForm;
namespace Scaleform { namespace GFx { class Movie; class Value; }}
namespace nsPauseMenu { struct PopulateHelpFunctor; }

namespace nsPauseMenu {

struct PopulateHelpFunctor {
private:
    PopulateHelpFunctor(const nsPauseMenu::PopulateHelpFunctor &);
public:
    PopulateHelpFunctor(Scaleform::GFx::Movie &arMovie, Scaleform::GFx::Value &arHelpTopicList);
    BSContainer::ForEachResult operator()(TESForm *apForm);
private:
    nsPauseMenu::PopulateHelpFunctor & operator=(const nsPauseMenu::PopulateHelpFunctor &);
public:
    Scaleform::GFx::Movie &rMovie;
    Scaleform::GFx::Value &rHelpTopicList;
    unsigned int uiHelpIndex;
};

class UserDisengagedCallback : public IMessageBoxCallback {
public:
    UserDisengagedCallback();
    virtual void operator()(char);
};

}  // namespace nsPauseMenu

namespace {

class NoExitSaveQuitConfirmCallBack : public IMessageBoxCallback {
public:
    virtual void operator()(char);
};

class NoExitSaveQuitToDesktopConfirmCallBack : public IMessageBoxCallback {
public:
    virtual void operator()(char);
};

enum HC_CONFIRM_BUTTON_INDEX : char {
    HC_CBI_NO,
    HC_CBI_YES,
};

class ExitSurvivalModeCallback : public IMessageBoxCallback {
public:
    ExitSurvivalModeCallback(DifficultyLevel);
    virtual void operator()(char);
private:
    DifficultyLevel eNewDifficulty;
};

}  // namespace
