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
    Event(TESObjectBOOK * apBook, bool abAdvancedActorValue, bool abAddedPerk);
    const TESObjectBOOK * pBook;  // 0x0
    bool bAdvancedActorValue;  // 0x8
    bool bAddedPerk;  // 0x9
};

}  // namespace BooksRead

struct OBJ_BOOK {
    union Teaches {
        union {
            ActorValueInfo * pActorValueToAdvance;  // 0x0
            SpellItem * pSpell;  // 0x0
            BGSPerk * pPerk;  // 0x0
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
    bool IsFlagSet(OBJ_BOOK::Flag aeFlag) const;
    void SetFlag(OBJ_BOOK::Flag aeFlag, bool abVal);
    static bool IsTeachingFlag(OBJ_BOOK::Flag aeFlag);
    void TurnOffTeachingFlagsExcept(OBJ_BOOK::Flag aeException);
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    unsigned char cFlags;  // 0x0
    OBJ_BOOK::Teaches uTeaches;  // 0x8
    unsigned int uiTextOffsetX;  // 0x10
    unsigned int uiTextOffsetY;  // 0x14
};

class TESObjectBOOK : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon, public TESValueForm, public TESWeightForm, public TESDescription, public BGSDestructibleObjectForm, public BGSMessageIcon, public BGSPickupPutdownSounds, public BGSKeywordForm, public BGSFeaturedItemMessage {
public:
    TESObjectBOOK();
    virtual ~TESObjectBOOK();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual BGSKeyword * GetDefaultKeyword() const;
    const ActorValueInfo * GetActorValueToAdvance() const;
    void SetActorValueToAdvance(ActorValueInfo * apVal);
    SpellItem * GetSpellTaught() const;
    void SetTeaches(SpellItem * apSpell);
    BGSPerk * GetPerkToAdd() const;
    void SetPerkToAdd(BGSPerk * apPerk);
    bool GetCantTake() const;
    void SetCantTake(bool);
    bool GetAdvancesActorValue() const;
    void SetAdvancesActorValue(bool abVal);
    bool GetTeachesSpell() const;
    void SetTeachesSpell(bool abVal);
    bool GetAddsPerk() const;
    void SetAddsPerk(bool abVal);
    bool GetHasBeenRead() const;
    void SetHasBeenRead(bool abVal);
    void SetDoesNotTeach();
    bool CanBeOpened() const;
    TESObjectSTAT * QInventoryModel() const;
    unsigned int GetTextOffsetX();
    unsigned int GetTextOffsetY();
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    virtual bool GetActivateText(TESObjectREFR * apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> & arstrResultString);
    bool Read(TESObjectREFR * apActionRef);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void GetItemCardDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &) const;
    void GetText(BSStringT<char, -1, DynamicMemoryManagementPol> & arOutString) const;
protected:
    OBJ_BOOK * GetData();
public:
    static const unsigned int uiTypeID;
private:
    OBJ_BOOK Data;  // 0x170
    TESObjectSTAT * pInventoryModel;  // 0x188
    TESDescription ItemCardDescription;  // 0x190
};
