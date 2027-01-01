#pragma once
#include "bscore/bstarray.h"
#include "game/interface/menus/examineconfirmmenu.h"

class BSTArrayHeapAllocator;
class RobotModMenu;
class TESBoundObject;
template <class T, class U> struct BSTTuple;

namespace `anonymous-namespace' {

class BaseBotConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    BaseBotConfirmCallback(RobotModMenu *);
    virtual void OnAccept();
};

class FavoriteMissingComponentsConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    FavoriteMissingComponentsConfirmCallback(RobotModMenu *, BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> &);
    virtual void OnAccept();
    BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> RequiredItems;  // 0x10
};

}  // namespace `anonymous-namespace'
