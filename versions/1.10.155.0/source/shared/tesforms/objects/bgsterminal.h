#pragma once
#include "bscore/bstarray.h"
#include "shared/ai/tescondition.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/tesfurniture.h"

class Actor;
class BGSLoadFormBuffer;
class BGSNote;
class BGSSaveFormBuffer;
class BGSTerminal;
class TESBoundObject;
class TESFile;
class TESObjectREFR;
class TESTexture;

struct TERMINAL_DATA {
    void Endian();
    unsigned char cFlags;
};

class BGSTerminal : public TESFurniture {
public:
    class BodyTextItem {
    public:
        BodyTextItem(const BGSTerminal::BodyTextItem &arSourceItem);
        BodyTextItem() {}
        const BGSLocalizedString &QItemText() const { return ItemText; }
        const TESCondition &QConditions() const { return Conditions; }
    private:
        BGSLocalizedString ItemText;
        TESCondition Conditions;
    };
    class MenuItem {
        friend class HolotapeMenuItemHandler;
    public:
        enum Flag {
            TMIFLAG_BACK_TO_TOP,
            TMIFLAG_REDRAW,
            TMIFLAG_SUBMENU,
            TMIFLAG_TEXT,
            TMIFLAG_IMAGE,
            TMIFLAG_HOLOTAPE,
        };
        union USelectionResult {
            union {
                BGSTerminal *pSubMenu;
                BGSLocalizedString *pDisplayText;
                TESTexture *pDisplayImage;
                BGSNote *pHolotape;
            };
        };
        MenuItem(const BGSTerminal::MenuItem &arSourceItem);
        MenuItem();
        ~MenuItem();
        bool IsFlagSet(BGSTerminal::MenuItem::Flag aeFlag) const { return (1 << aeFlag) & ucFlags; }
        bool ReturnsToTopLevel() const { return ucFlags & (1 << TMIFLAG_BACK_TO_TOP); }
        void SetReturnsToTopLevel(bool);
        bool ForcesRedraw() const { return (ucFlags & (1 << TMIFLAG_REDRAW)) != 0; }
        void SetForceRedraw(bool);
        bool QResultIsSubmenu() const { return (ucFlags & (1 << TMIFLAG_SUBMENU)) != 0; }
        bool QResultIsText() const { return (ucFlags & (1 << TMIFLAG_TEXT)) != 0; }
        bool QResultIsImage() const { return (ucFlags & (1 << TMIFLAG_IMAGE)) != 0; }
        bool QResultIsHolotape() const { return (ucFlags & (1 << TMIFLAG_HOLOTAPE)) != 0; }
        BGSTerminal *GetSubMenu() const { return (ucFlags & (1 << TMIFLAG_SUBMENU)) ? unSelectionResult.pSubMenu : 0; }
        const char *GetDisplayText() const {
            return (ucFlags & (1 << TMIFLAG_TEXT)) != 0 && unSelectionResult.pDisplayText ? unSelectionResult.pDisplayText->QString() : 0;
        }
        BGSLocalizedString *GetDisplayText_BGSLS() const;
        TESTexture *GetDisplayImage() const {
            if ((ucFlags & (1 << TMIFLAG_IMAGE)) != 0)
                return reinterpret_cast<TESTexture *>(unSelectionResult.pSubMenu);
            return 0;
        }
        BGSNote *GetHolotape() const {
            if ((ucFlags & (1 << TMIFLAG_HOLOTAPE)) != 0)
                return reinterpret_cast<BGSNote *>(unSelectionResult.pSubMenu);
            return 0;
        }
        BGSTerminal::MenuItem::Flag GetResultType(bool abSilent) const;
        void ClearExistingResult();
        void SetDisplayResult(BGSNote *apTerminal);
        void SetDisplayResult(const TESTexture *apTerminal);
        void SetDisplayResult(BGSTerminal *apTerminal);
        const BGSLocalizedString &QItemText() const { return ItemText; }
        const BGSLocalizedString &QResponseText() const { return ResponseText; }
        const TESCondition &QConditions() const { return Conditions; }
        unsigned short QPapyrusID() const { return usID; }
    protected:
        void SetFlag(BGSTerminal::MenuItem::Flag aeFlag, bool abSetting) {
            if (abSetting)
                ucFlags |= 1 << aeFlag;
            else
                ucFlags &= ~(1 << aeFlag);
        }
    private:
        void LoadDisplayResultString(TESFile &arFile);
    public:
        static const unsigned short usInvalidIDC = 0xFFFF;
        static const CHUNK_ID eDisplayTextChunkID = UNAM_ID;
    private:
        BGSLocalizedString ItemText;
        BGSLocalizedString ResponseText;
        BGSTerminal::MenuItem::USelectionResult unSelectionResult;
        TESCondition Conditions;
        unsigned short usID;
        unsigned char ucFlags;
    };
    BGSTerminal();
    virtual ~BGSTerminal();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor *apActor, bool abOwned, TESObjectREFR *apItemActivated, float afMoralityMult) const;
    void Show(TESObjectREFR *apTerminalRef);
    LOCK_LEVEL GetHackDifficultyLockLevel(TESObjectREFR *apRef);
    virtual bool Activate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef, TESBoundObject *apObjectToGet, int aiCount);
    static bool IsTerminalRefInUse(TESObjectREFR *apRef);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    unsigned int QNumBodyTextItems() const;
    const BGSTerminal::BodyTextItem &GetBodyTextItemAt(unsigned int) const;
    unsigned int QNumMenuItems() const;
    const BGSTerminal::MenuItem &GetMenuItemAt(unsigned int) const;
    const char *QHeaderTextOverride() const { return HeaderTextOverride.QString(); }
    const char *QWelcomeText() const { return WelcomeText.QString(); }
protected:
    template <class Functor>
    void ForEachMenuItem(const Functor &arFunc) { MenuItemA.ForEach(arFunc); }
public:
    template <class Functor>
    void ForEachBodyTextItem(const Functor &arFunc) { BodyTextItemA.ForEach(arFunc); }
    template <class Functor>
    void ForEachMenuItem(const Functor &arFunc) const { MenuItemA.ForEach(arFunc); }
public:
    static const unsigned int uiTypeID = TERM_ID;
protected:
    BSTArray<BGSTerminal::BodyTextItem> BodyTextItemA;
    BSTArray<BGSTerminal::MenuItem> MenuItemA;
    BGSLocalizedString HeaderTextOverride;
    BGSLocalizedString WelcomeText;
};
