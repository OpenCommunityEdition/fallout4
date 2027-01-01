#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsmain/setting.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"

class IBSTextWidget;
class ListBox;
class TESFile;

class DataFilesOverlay : public BasicOverlay {
public:
    DataFilesOverlay();
    virtual ~DataFilesOverlay();
    static DataFilesOverlay *QInstance();
    static const BSFixedString NameS;
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiLEFTX;
    static void ButtonCallback(const IBSButtonBar::PressResult &);
    virtual void Update();
    virtual void ProcessInput(const BSFixedString &arEvent);
    virtual void DoSetPosition();
    void UpdateFileText();
    bool TryFileClick();
    static DataFilesOverlay *pInstance;
    BSTArray<TESFile *> FilesA;
    ListBox *pFileList;
    IBSTextWidget *pTitle;
    BSTArray<IBSButtonBar::ButtonDefinition> Buttons;
    IBSButtonBar *pBar;
    BSTPoint2<unsigned int> ListPos;
    BSTPoint2<unsigned int> ListSize;
};
