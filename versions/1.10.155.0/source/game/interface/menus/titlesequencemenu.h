#pragma once
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"

class BSFixedString;
class UIMessage;

extern char g_pTitleSequenceMenuNameA[];

class TitleSequenceMenu : public GameMenuBase {
public:
    TitleSequenceMenu(const UIMessage &);
    virtual ~TitleSequenceMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    static void ShowTitleSequenceMenu();
    static void HideTitleSequenceMenu();
    static void StartSequence(const BSFixedString &arSequenceName);
};
