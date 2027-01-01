#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/terminalmenu.h"
#include "game/interface/uimessagedata.h"
#include "shared/tesforms/objects/bgsterminal.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

class BGSNote;
class BSCriticalSection;
class BSFixedString;
class BSFixedStringCS;
class BSStorage;
class BSTArrayHeapAllocator;
class TerminalRunResultsCallback;

class HolotapeMenuItemHandler {
public:
    HolotapeMenuItemHandler();
    ~HolotapeMenuItemHandler();
    void SetActiveHolotape(BGSNote * apHolotape);
    bool IsItemActive() const;
    void SetItemText(const char * apText);
    bool CheckActivateOptionText();
    static unsigned int AddMenuItem(BGSTerminal &, const BGSTerminal::MenuItem &);
private:
    BGSTerminal::MenuItem HolotapeMenuItem;  // 0x0
};

class TerminalRunResultsCallback : public REFREventCallbacks::IEventCallback {
    TerminalRunResultsCallback(const TerminalRunResultsCallback &);
public:
    TerminalRunResultsCallback();
    void Activate(TerminalMenu::Mode aeMode);
    void Deactivate();
    bool QActive() const;
    bool QExpired() const;
    virtual bool Save(BSStorage & arkStorage) const;
    void Run();
    virtual void operator()();
protected:
    virtual const BSFixedString & GetType() const;
    virtual bool Load(const BSStorage & akStorage);
private:
    TerminalRunResultsCallback & operator=(const TerminalRunResultsCallback &);
public:
    static const BSFixedString sCallbackTypeC;
private:
    static BSCriticalSection RunCallbackCS;
    unsigned int uiMode;  // 0x10
    unsigned __int64 uiTimeout;  // 0x18
};

namespace TerminalMenuUtils {

enum SWF_CODE_FUNCS {
    SCF_REGISTER_ELEMENTS,
    SCF_PLAY_SOUND,
    SCF_ACTIVATE_SCROLL_SOUND,
    SCF_ON_MENU_ITEM_PRESS,
    SCF_GET_HACKING_BOARD_CHAR_WIDTH,
    SCF_GET_HACKING_BOARD_CHAR_HEIGHT,
    SCF_GET_DISPLAY_IMAGE_TEXTURE_NAME,
    SCF_HACKING_SELECT_WORD,
    SCF_HACKING_VALIDATE_WORD,
    SCF_GET_STARTING_LIST_POSITION,
    SCF_BACK_LEVEL,
    SCF_GET_NUM_HACKING_GUESSES,
    SCF_GET_DISPLAY_RATE,
    SCF_HOLOTAPE_ACTIVATE,
};

class HolotapeSelectionCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char acButtonPressed);
    BSTArray<unsigned int, BSTArrayHeapAllocator> HolotapeObjectsA;  // 0x10
};

}  // namespace TerminalMenuUtils

namespace HackingGame {

struct WordMapping {
    WordMapping(const BSFixedStringCS & arWord, unsigned int auiPosition);
    BSFixedStringCS strWord;  // 0x0
    unsigned int uiPosition;  // 0x8
    bool bRemoved;  // 0xc
};

class WordBucket {
public:
    WordBucket(unsigned __int64 auiID);
    void AddWord(const BSFixedStringCS & arWord);
    unsigned __int64 QGroupID() const;
    unsigned int QWordCount() const;
    const BSFixedStringCS & QWord(unsigned int auiIndex) const;
    void Flush();
    bool operator==(unsigned __int64 auiCompVal) const;
    void Shuffle();
private:
    unsigned __int64 uiID;  // 0x0
    BSTArray<BSFixedStringCS, BSTArrayHeapAllocator> DataA;  // 0x8
};

}  // namespace HackingGame
