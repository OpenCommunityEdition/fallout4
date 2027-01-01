#pragma once
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSTArrayHeapAllocator;
class UIMessage;
template <class T, class U> class BSTArray;

class TutorialMenu : public GameMenuBase {
public:
    TutorialMenu(const UIMessage &);
    virtual ~TutorialMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    static void OpenTutorialMenu(DEFAULT_OBJECT);
    static void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    static void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static void Revert(BGSLoadGameBuffer *);
protected:
    static BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator> TutorialsShownA;
};
