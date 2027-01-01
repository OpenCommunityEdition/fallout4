#pragma once
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/misc/bgstextureusemap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class BSGeometry;
class IBSTextWidget;
class IBSTextureWidget;
class ListBox;
class NiTexture;

enum TEXTURE_COLS {
    TR_NAME,
    TR_FORMAT,
    TR_DIM,
    TR_SIZE,
    TR_LEVEL,
    TR_REF,
    TR_COUNT,
};

struct InfoStrings;

namespace {

int InsertSortName(const NiTexture *apSource, const NiTexture *apDest);
int InsertSortFormat(const NiTexture *apSource, const NiTexture *apDest);
int InsertSortDims(const NiTexture *apSource, const NiTexture *apDest);
int InsertSortSize(const NiTexture *apSource, const NiTexture *apDest);
int InsertSortLevel(const NiTexture *apSource, const NiTexture *apDest);
int InsertSortRefs(const NiTexture *apSource, const NiTexture *apDest);

}  // namespace

class TextureInfo {
public:
    TextureInfo(unsigned int auiMaxTextures, unsigned int auiMaxDisplay);
    ~TextureInfo();
    void Update(bool);
    void FillNameStrings(InfoStrings &);
    unsigned int QCount(unsigned int auiLevel) const { return uiTextureCount[auiLevel]; }
    unsigned int QMemory(unsigned int auiLevel) const { return uiMemoryUseA[auiLevel]; }
    unsigned int QNumItems() const { return pTextureItemsA.QSize(); }
    static TEXTURE_COLS QSortType() { return static_cast<TEXTURE_COLS>(iSortMethod.Int()); }
    static void SetSortType(TEXTURE_COLS aeType) { iSortMethod.IntR() = aeType; }
    static bool QSortBack() { return bSortBackwards.Bool(); }
    static void SetSortBack(bool abBack) { bSortBackwards.BoolR() = abBack; }
    static bool ToggleSortBack() {
        bSortBackwards.BoolR() = !bSortBackwards.Bool();
        return bSortBackwards.Bool();
    }
    NiTexture *GetTextureAt(unsigned int auiPage, unsigned int auiIndex);
    BSContainer::ForEachResult operator()(void *, NiTexture *apTexture);
protected:
    void ClearCounts() {
        BSmemset(uiTextureCount, 0, sizeof(uiTextureCount));
        BSmemset(uiMemoryUseA, 0, sizeof(uiMemoryUseA));
        pTextureItemsA.Clear();
    }
    unsigned int IncCount(unsigned int auiLevel) { return ++uiTextureCount[auiLevel]; }
    unsigned int AddMemory(unsigned int auiLevel, unsigned int auiMemory) { return uiMemoryUseA[auiLevel] += auiMemory; }
    void AddMemoryTotals(NiTexture *apTexture);
    void ProcessTexture(NiTexture *apTexture);
    static unsigned int uiSizeA[6];
    static int (*pInsertFuncS[6])(const NiTexture *, const NiTexture *);
    static SettingT<DPageSettingCollection> iSortMethod;
    static SettingT<DPageSettingCollection> bSortBackwards;
    char *StringA[6];
    BSTArray<NiTexture *> pTextureItemsA;
    unsigned int uiMaxDisplay;
    unsigned int uiTextureCount[5];
    unsigned int uiMemoryUseA[5];
    bool bFillList;
};

class RefTextureMap : public BSTHashMap<void *, NiTexture *>, private BSShaderProperty::ForEachVisitor {
protected:
    RefTextureMap(const RefTextureMap &);
public:
    RefTextureMap(TESObjectREFR *apRef);
    BSVisit::BSVisitControl operator()(BSGeometry *apGeom);
    virtual int operator()(NiTexture *apTexture);
};

struct InfoStrings {
    unsigned int uiPage;
    unsigned int uiSelect;
    const char *pStringA[6];
};

class TexturesOverlay : public BasicOverlay {
public:
    static const BSFixedString NameS;
    TexturesOverlay();
    virtual ~TexturesOverlay();
    static bool QExtraVisible() { return bExtraVisible.Bool(); }
    virtual void Update();
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int uiMAXDISPLAYTEXTURES;
    static const unsigned int uiNUMPAGES;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiEXPWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiMINHEIGHT;
    static const unsigned int uiLEFTX;
    static const unsigned int uiPADDING;
    static unsigned int uiColWidthA[6];
    static const char *pNameA[6];
    static void (*CallbackA[6])(const IBSButtonBar::PressResult &);
    virtual void DoSetPosition();
    virtual void ProcessInput(const BSFixedString &arEvent);
    virtual void ShowHide();
    virtual void CalcDimensions(BSTPoint2<unsigned int> &arSize);
    bool PrevPage();
    bool NextPage();
private:
    void DoFind();
    void ToggleDebugDisplay();
    void SetSort(TEXTURE_COLS aeSort);
    void ToggleExtra();
    void MakeString(IBSTextWidget *, unsigned int);
    void SetColor(IBSTextWidget *apDest, unsigned int auiLevel);
    void ChangeSelection(int aiDirection);
    NiTexture *GetSelectedTexture() { return MyTextureInfo.GetTextureAt(uiPage, uiSelectIndex); }
    static void NameButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void FormatButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void DimsButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void SizeButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void LevelButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void RefsButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void MainButtonCallback(const IBSButtonBar::PressResult &);
    static void ResizeButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void PageButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void SelectionButtonCallback(const IBSButtonBar::PressResult &arResult);
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static SettingT<DPageSettingCollection> bMinimizedINI;
    static SettingT<DPageSettingCollection> bExtraVisible;
    static SettingT<INISettingCollection> iTextureBudget;
    static SettingT<INISettingCollection> iTextureRedZone;
protected:
    IBSTextWidget *pTexWidgetA[5];
    ListBox *pTextureList;
    IBSTextWidget *pMax;
    IBSTextureWidget *pTextureDisplay;
    IBSTextWidget *pTexWidgetLabelA[5];
    IBSTextWidget *pTextureFullName;
    IBSButtonBar *pPageBar;
    IBSButtonBar *pResizeBar;
    IBSButtonBar *pSelectionBar;
    BSTArray<IBSButtonBar::ButtonDefinition> ResizeButtons;
    BSTArray<IBSButtonBar::ButtonDefinition> PageButtons;
    BSTArray<IBSButtonBar::ButtonDefinition> SelectionButtons;
    TextureInfo MyTextureInfo;
    unsigned int uiSort;
    unsigned int uiPage;
    unsigned int uiSelectIndex;
    bool bDebugDisplay;
};

class FindRefs : public BGSTextureSearch::ForEachRefVisitor {
public:
    FindRefs() {}
    virtual ~FindRefs() {}
    virtual BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR> &, const BSPointerHandle<TESObjectREFR> &);
};
