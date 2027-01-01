#pragma once
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsfeatureditemmessage.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesicon.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/tesforms/objects/tesobject.h"

class ActorValueInfo;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSPerk;
class BGSSaveFormBuffer;
class SpellItem;
class TESFile;
class TESObjectBOOK;
class TESObjectREFR;
class TESObjectSTAT;
struct OBJ_BOOK;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
namespace BSStreamer { class ScrapStreamer; }

namespace BooksRead {

struct Event {
    Event(TESObjectBOOK *apBook, bool abAdvancedActorValue, bool abAddedPerk)
        : pBook(apBook), bAdvancedActorValue(abAdvancedActorValue), bAddedPerk(abAddedPerk) {}
    const TESObjectBOOK *pBook;
    bool bAdvancedActorValue;
    bool bAddedPerk;
};

}  // namespace BooksRead

struct OBJ_BOOK {
    union Teaches {
        union {
            ActorValueInfo *pActorValueToAdvance;
            SpellItem *pSpell;
            BGSPerk *pPerk;
        };
    };
    enum Flag {
        BOOKFLAG_ADVANCES_ACTOR_VALUE,
        BOOKFLAG_CANTTAKE,
        BOOKFLAG_TEACHES_SPELL,
        BOOKFLAG_HASBEENREAD,
        BOOKFLAG_ADDS_PERK,
        BOOKFLAG_COUNT,
    };
    bool IsFlagSet(OBJ_BOOK::Flag aeFlag) const { return cFlags & (1 << aeFlag); }
    void SetFlag(OBJ_BOOK::Flag aeFlag, bool abVal) {
        if (abVal) {
            cFlags |= 1 << aeFlag;
            if (IsTeachingFlag(aeFlag))
                TurnOffTeachingFlagsExcept(aeFlag);
        } else {
            cFlags &= ~(1 << aeFlag);
        }
    }
    static bool IsTeachingFlag(OBJ_BOOK::Flag aeFlag) {
        bool bres = false;
        switch (aeFlag) {
        case 0:
        case 2:
        case 4:
            bres = true;
            break;
        }
        return bres;
    }
    void TurnOffTeachingFlagsExcept(OBJ_BOOK::Flag aeException) {
        for (int eflag = 0; eflag < BOOKFLAG_COUNT; ++eflag) {
            if (IsTeachingFlag(static_cast<Flag>(eflag)) && eflag != aeException)
                SetFlag(static_cast<Flag>(eflag), false);
        }
    }
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    unsigned char cFlags;
    OBJ_BOOK::Teaches uTeaches;
    unsigned int uiTextOffsetX;
    unsigned int uiTextOffsetY;
};

class TESObjectBOOK : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon, public TESValueForm, public TESWeightForm, public TESDescription, public BGSDestructibleObjectForm, public BGSMessageIcon, public BGSPickupPutdownSounds, public BGSKeywordForm, public BGSFeaturedItemMessage {
public:
    TESObjectBOOK();
    virtual ~TESObjectBOOK();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual BGSKeyword *GetDefaultKeyword() const;
    const ActorValueInfo *GetActorValueToAdvance() const;
    void SetActorValueToAdvance(ActorValueInfo *apVal);
    SpellItem *GetSpellTaught() const;
    void SetTeaches(SpellItem *apSpell);
    BGSPerk *GetPerkToAdd() const;
    void SetPerkToAdd(BGSPerk *apPerk);
    bool GetCantTake() const { return (Data.cFlags >> 1) & 1; }
    void SetCantTake(bool);
    bool GetAdvancesActorValue() const { return Data.cFlags & 1; }
    void SetAdvancesActorValue(bool abVal) { Data.SetFlag(OBJ_BOOK::BOOKFLAG_ADVANCES_ACTOR_VALUE, abVal); }
    bool GetTeachesSpell() const { return (Data.cFlags >> 2) & 1; }
    void SetTeachesSpell(bool abVal) { Data.SetFlag(OBJ_BOOK::BOOKFLAG_TEACHES_SPELL, abVal); }
    bool GetAddsPerk() const { return (Data.cFlags >> 4) & 1; }
    void SetAddsPerk(bool abVal) { Data.SetFlag(OBJ_BOOK::BOOKFLAG_ADDS_PERK, abVal); }
    bool GetHasBeenRead() const { return (Data.cFlags >> 3) & 1; }
    void SetHasBeenRead(bool abVal) {
        if (abVal)
            Data.cFlags |= 0x8;
        else
            Data.cFlags &= ~0x8;
    }
    void SetDoesNotTeach() { Data.TurnOffTeachingFlagsExcept(OBJ_BOOK::BOOKFLAG_COUNT); }
    bool CanBeOpened() const { return !((Data.cFlags >> 2) & 1); }
    TESObjectSTAT *QInventoryModel() const { return pInventoryModel; }
    unsigned int GetTextOffsetX() { return Data.uiTextOffsetX; }
    unsigned int GetTextOffsetY() { return Data.uiTextOffsetY; }
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    virtual bool GetActivateText(TESObjectREFR *apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> &arstrResultString);
    bool Read(TESObjectREFR *apActionRef);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void GetItemCardDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &) const;
    void GetText(BSStringT<char, -1, DynamicMemoryManagementPol> &arOutString) const { GetDescription(arOutString, 0); }
protected:
    OBJ_BOOK *GetData();
public:
    static const unsigned int uiTypeID = BOOK_ID;
private:
    OBJ_BOOK Data;
    TESObjectSTAT *pInventoryModel;
    TESDescription ItemCardDescription;
};

inline OBJ_BOOK::Flag &operator++(OBJ_BOOK::Flag &areFlag) {
    areFlag = static_cast<OBJ_BOOK::Flag>(areFlag + 1);
    return areFlag;
}
