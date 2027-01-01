#pragma once
#include "game/interface/menus/examineconfirmmenu.h"

class ExamineMenu;

namespace `anonymous-namespace' {

class RepairFailureCallback : public ExamineConfirmMenu::ICallback {
public:
    RepairFailureCallback(ExamineMenu *);
    virtual void OnAccept();
};

}  // namespace `anonymous-namespace'
