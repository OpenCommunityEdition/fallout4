#pragma once
#include "shared/formcomponents/tesform.h"

class ActorValueInfo;
class MagicItem;
class TESFile;
namespace BSStreamer { class ScrapStreamer; }

class BGSDamageType : public TESForm {
public:
    struct Data {
        Data() : pResistance(0), pSpell(0) {}
        void Initialize();
        void Endian();
        void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
        ActorValueInfo *pResistance;
        MagicItem *pSpell;
    };
    BGSDamageType();
    virtual ~BGSDamageType();
    const ActorValueInfo *QResistance() const { return kData.pResistance; }
    const MagicItem *QSpell() const { return kData.pSpell; }
    void SetSpell(MagicItem *);
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    static const unsigned int uiTypeID = DMGT_ID;
private:
    BGSDamageType::Data kData;
};
