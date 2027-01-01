#pragma once
#include "shared/formcomponents/tesform.h"

class ActorValueInfo;
class MagicItem;
class TESFile;
namespace BSStreamer { class ScrapStreamer; }

class BGSDamageType : public TESForm {
public:
    struct Data {
        Data();
        void Initialize();
        void Endian();
        void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
        ActorValueInfo * pResistance;  // 0x0
        MagicItem * pSpell;  // 0x8
    };
    BGSDamageType();
    virtual ~BGSDamageType();
    const ActorValueInfo * QResistance() const;
    const MagicItem * QSpell() const;
    void SetSpell(MagicItem *);
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    static const unsigned int uiTypeID;
private:
    BGSDamageType::Data kData;  // 0x20
};
