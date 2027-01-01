#pragma once
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/bgsmenudisplayobject.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"

class BGSEquipSlot;
class SpellItem;
class TBO_InstanceData;
class TESFile;
class TESWordOfPower;
namespace BSStreamer { class ScrapStreamer; }

class TESShout : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSEquipType, public TESDescription {
public:
    enum VariationID {
        SHOUT_VARIATION_NONE = -1,
        SHOUT_VARIATION_ONE,
        SHOUT_VARIATION_TWO,
        SHOUT_VARIATION_THREE,
        SHOUT_VARIATION_COUNT,
    };
    struct Variation {
        Variation() : pWord(0), pSpell(0), fRecoveryTime(0.0f) {}
        void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
        bool IsValid() const { return pWord && pSpell; }
        TESWordOfPower *pWord;
        SpellItem *pSpell;
        float fRecoveryTime;
    };
    TESShout();
    virtual ~TESShout();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    TESShout::VariationID GetHighestKnownVariation() const;
    TESShout::VariationID GetHighestUnlockedVariation() const;
    TESShout::VariationID GetHighestVariation() const;
    TESShout::VariationID GetLowestVariation() const;
    virtual bool GetKnown() const;
    bool BuildWordDisplayString(char *apDisplayString, unsigned int uiLength);
    SpellItem *GetSpell(TESShout::VariationID apWord) const;
    SpellItem *GetSpell(TESWordOfPower *apWord) const;
    bool UsesWord(TESWordOfPower *) const;
    SpellItem *QSpell(TESShout::VariationID aeVariant) const { return pVariationsA[aeVariant].pSpell; }
    TESWordOfPower *QWord(TESShout::VariationID) const;
    SpellItem *GetHighestVariationSpell() const { return pVariationsA[GetHighestVariation()].pSpell; }
    bool HasSpell(SpellItem *apSpell) const;
    float GetRecoveryTime(TESShout::VariationID aeVariant) const {
        if (static_cast<unsigned int>(aeVariant) <= 3)
            return pVariationsA[aeVariant].fRecoveryTime;
        return 0.0f;
    }
    float QRecoveryTime(TESShout::VariationID aeVariant) const { return pVariationsA[aeVariant].fRecoveryTime; }
    virtual BGSEquipSlot *GetEquipSlot(const TBO_InstanceData *) const;
    virtual void SetEquipSlot(BGSEquipSlot *);
    void Preload();
    void Unload();
    static void Rumble(TESShout::VariationID aeVariation);
    const char *GetWordText(TESShout::VariationID aeVariation, unsigned int *apStringLength) const;
    static const unsigned int uiTypeID = SHOU_ID;
protected:
    TESShout::Variation pVariationsA[3];
};

inline TESShout::VariationID &operator++(TESShout::VariationID &areVariationID) {
    areVariationID = static_cast<TESShout::VariationID>(areVariationID + 1);
    return areVariationID;
}

inline TESShout::VariationID &operator--(TESShout::VariationID &areVariationID) {
    areVariationID = static_cast<TESShout::VariationID>(areVariationID - 1);
    return areVariationID;
}
