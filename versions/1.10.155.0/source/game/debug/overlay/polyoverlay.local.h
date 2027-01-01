#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"

class BSShaderAccumulator;
class IBSTextWidget;
class ListBox;

namespace {

struct PolyStatData {
    void Clear();
    PolyStatData operator+(const PolyStatData &arData);
    void Finalize();
    void GetDebugStats(BSShaderAccumulator *apAccum);
    void AddHeaderToString(BSStringT<char, 128, FixedLengthMemoryManagementPol> *);
    unsigned int uiGeometry;
    unsigned int uiTris;
    unsigned int uiPass;
    unsigned int uiPassTri;
    float fTrisPerObj;
    unsigned int uiMemory;
    unsigned int uiSkinnedTri;
    unsigned int uiTreeTri;
    unsigned int uiAlphaTri;
    unsigned int uiLODTri;
    unsigned int uiNormal;
};

}  // namespace

class PolyOverlay : public BasicOverlay {
public:
    PolyOverlay();
    virtual ~PolyOverlay();
    static PolyOverlay *QInstance();
    static const BSFixedString NameS;
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static SettingT<DPageSettingCollection> bMinimizedINI;
    static SettingT<INISettingCollection> uiPolyCountYellowThreshold;
    static SettingT<INISettingCollection> uiPolyCountRedThreshold;
    void SetPolyCounts();
    virtual void SetColor(unsigned int auiPolyCount);
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiLEFTX;
    static void ButtonCallback(const IBSButtonBar::PressResult &arResult);
    virtual void Update();
    virtual void ShowHide();
    virtual void DoSetPosition();
    void Do_SetPolyCounts();
    void SetPolyNames();
    static PolyOverlay *pInstance;
    BSStringT<char, 128, FixedLengthMemoryManagementPol> ColumnStrings[4];
    char SummaryData[64];
    unsigned int uiPolyCount;
    ListBox *pPolyList;
    IBSTextWidget *pPolys;
    BSTArray<IBSButtonBar::ButtonDefinition> Buttons;
    IBSButtonBar *pBar;
};
