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
class BSTArrayHeapAllocator;
class TESBoundObject;
class TESFile;
class TESObjectREFR;
class TESTexture;

struct TERMINAL_DATA {
    void Endian();
    unsigned char cFlags;  // 0x0
};

class BGSTerminal : public TESFurniture {
public:
    class BodyTextItem {
    public:
        BodyTextItem(const BGSTerminal::BodyTextItem & arSourceItem);
        BodyTextItem();
        const BGSLocalizedString & QItemText() const;
        const TESCondition & QConditions() const;
    private:
        BGSLocalizedString ItemText;  // 0x0
        TESCondition Conditions;  // 0x8
    };
    class MenuItem {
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
                BGSTerminal * pSubMenu;  // 0x0
                BGSLocalizedString * pDisplayText;  // 0x0
                TESTexture * pDisplayImage;  // 0x0
                BGSNote * pHolotape;  // 0x0
            };
        };
        MenuItem(const BGSTerminal::MenuItem & arSourceItem);
        MenuItem();
        ~MenuItem();
        bool IsFlagSet(BGSTerminal::MenuItem::Flag aeFlag) const;
        bool ReturnsToTopLevel() const;
        void SetReturnsToTopLevel(bool);
        bool ForcesRedraw() const;
        void SetForceRedraw(bool);
        bool QResultIsSubmenu() const;
        bool QResultIsText() const;
        bool QResultIsImage() const;
        bool QResultIsHolotape() const;
        BGSTerminal * GetSubMenu() const;
        const char * GetDisplayText() const;
        BGSLocalizedString * GetDisplayText_BGSLS() const;
        TESTexture * GetDisplayImage() const;
        BGSNote * GetHolotape() const;
        BGSTerminal::MenuItem::Flag GetResultType(bool abSilent) const;
        void ClearExistingResult();
        void SetDisplayResult(BGSNote * apTerminal);
        void SetDisplayResult(const TESTexture * apTerminal);
        void SetDisplayResult(BGSTerminal * apTerminal);
        const BGSLocalizedString & QItemText() const;
        const BGSLocalizedString & QResponseText() const;
        const TESCondition & QConditions() const;
        unsigned short QPapyrusID() const;
    protected:
        void SetFlag(BGSTerminal::MenuItem::Flag aeFlag, bool abSetting);
    private:
        void LoadDisplayResultString(TESFile & arFile);
    public:
        static const unsigned short usInvalidIDC;
        static const CHUNK_ID eDisplayTextChunkID;
    private:
        BGSLocalizedString ItemText;  // 0x0
        BGSLocalizedString ResponseText;  // 0x8
        BGSTerminal::MenuItem::USelectionResult unSelectionResult;  // 0x10
        TESCondition Conditions;  // 0x18
        unsigned short usID;  // 0x20
        unsigned char ucFlags;  // 0x22
    };
    BGSTerminal();
    virtual ~BGSTerminal();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor * apActor, bool abOwned, TESObjectREFR * apItemActivated, float afMoralityMult) const;
    void Show(TESObjectREFR * apTerminalRef);
    LOCK_LEVEL GetHackDifficultyLockLevel(TESObjectREFR * apRef);
    virtual bool Activate(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef, TESBoundObject * apObjectToGet, int aiCount);
    static bool IsTerminalRefInUse(TESObjectREFR * apRef);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    unsigned int QNumBodyTextItems() const;
    const BGSTerminal::BodyTextItem & GetBodyTextItemAt(unsigned int) const;
    unsigned int QNumMenuItems() const;
    const BGSTerminal::MenuItem & GetMenuItemAt(unsigned int) const;
    const char * QHeaderTextOverride() const;
    const char * QWelcomeText() const;
    static const unsigned int uiTypeID;
protected:
    BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator> BodyTextItemA;  // 0x1a0
    BSTArray<BGSTerminal::MenuItem, BSTArrayHeapAllocator> MenuItemA;  // 0x1b8
    BGSLocalizedString HeaderTextOverride;  // 0x1d0
    BGSLocalizedString WelcomeText;  // 0x1d8
};
