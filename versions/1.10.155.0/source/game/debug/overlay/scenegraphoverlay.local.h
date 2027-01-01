#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsmain/setting.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/listbox.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

class IBSTextWidget;
class NiObject;

namespace {

class RangedListBox : public ListBox {
public:
    RangedListBox(BasicOverlay *apOverlay, unsigned int auiLines, unsigned int auiMaxSize, unsigned int auiGrowBy);
    virtual ~RangedListBox();
    void Clear();
    unsigned int QStart();
    unsigned int QNumStrings();
    unsigned int QNumLines();
    void AddString(BSStringT<char, 72, FixedLengthMemoryManagementPol> &arString);
    NiTPrimitiveArray<char const *> *QStrings();
    void Update();
    void AdjustStart(int aiAdjust);
    void SetStart(int aiStart);
    void PageDownOrReset();
protected:
    NiTPrimitiveArray<char const *> Strings;
    int iStartIndex;
    unsigned int uiNumLines;
};

}  // namespace

class SceneGraphOverlay : public BasicOverlay {
public:
    enum OBJECT_TYPE {
        OT_PARENT,
        OT_OBJECT,
        OT_SHADERPROPERTY,
        OT_CONTROLLER,
        OT_COLLISION,
        OT_COUNT,
    };
    SceneGraphOverlay();
    virtual ~SceneGraphOverlay();
    virtual void SetUserData(void *apData);
    void SetRootObject(NiAVObject *apObject);
    static const BSFixedString NameS;
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiLEFTX;
    static const unsigned int uiDESCLINES;
    static const unsigned int uiCHILDLINES;
    static const char *pButtonNameA[5];
    static const BSTPoint2<unsigned int> ButtonPositionA[5];
    static const BSTPoint2<unsigned int> ButtonSizeA[5];
    static const BSTPoint2<unsigned int> TextSizeA[5];
    virtual void ShowHide();
    virtual void DoSetPosition();
    virtual void ProcessInput(const BSFixedString &arEvent);
    void SetCurrentObject(NiAVObject *apObject);
    void SetDisplayType(OBJECT_TYPE aeType, bool abRefresh);
    NiObject *GetObjectForType(OBJECT_TYPE aeType);
    void FillAWidget(OBJECT_TYPE aeType);
    void FillData();
    void FillChildren();
    void FillDescription();
    BSStringT<char, 72, FixedLengthMemoryManagementPol> &MakeName(BSStringT<char, 72, FixedLengthMemoryManagementPol> &arString,
                                                                  NiObject *apObject);
    void MakeName(IBSTextWidget *, NiObject *);
    void GotoParent();
    void GotoChild();
    static void ButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void ChildButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void DescriptionButtonCallback(const IBSButtonBar::PressResult &arResult);
    IBSButtonBar *pButtonBarA[5];
    BSTArray<IBSButtonBar::ButtonDefinition> ButtonA[5];
    IBSTextWidget *pTextA[5];
    RangedListBox *pDescription;
    RangedListBox *pChildren;
    NiPointer<NiAVObject> spRoot;
    NiAVObject *pCurrent;
    OBJECT_TYPE eSelection;
};
