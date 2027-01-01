#pragma once
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class Actor;
class DEBUGTEXT_JUSTIFY;
class DEBUGTEXT_LOCATION;
class IDebugText;
class TESForm;

enum SUB_PAGES_MODS {
    SUB_PAGE_MODS_WEAPON,
    SUB_PAGE_MODS_WEAPON_DEV,
    SUB_PAGE_MODS_ARMOR,
    SUB_PAGE_MODS_ARMOR_DEV,
    SUB_PAGE_MODS_COUNT,
};

namespace {

class ColumnInfo {
public:
    ColumnInfo();
    void GetColumnInfo(DEBUGTEXT_LOCATION &arLoc, DEBUGTEXT_JUSTIFY &arJust);
    void NextColumn();
    void NextLine(IDebugText *apDebugText);
private:
    unsigned int uiColumn;
};

}  // namespace

class DebugTextMods : public IDebugTextPage {
public:
    struct _DTPFactory {
        _DTPFactory();
        static IDebugTextPage *_FactoryNew(TESObjectREFR *apRefr);
    };
private:
    static _DTPFactory _TheFactory;
public:
    DebugTextMods(TESObjectREFR *apSelectedReference);
    virtual int GetNumSubPages();
    virtual void RenderPage(IDebugText *, int);
    void OutputProperties(TESForm &arForm, const TBO_InstanceData &arInstanceData, IDebugText *apDebugText, int aiSubPage);
    void HandleRenderPage(IDebugText *, int, const Actor *, const TESObjectREFR *);
private:
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
    BSTSmartPointer<TBO_InstanceData> spLooseObjectInstanceData;
};
