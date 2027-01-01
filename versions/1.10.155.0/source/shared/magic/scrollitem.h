#pragma once
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"

class ActorValueInfo;
class TESFile;

class ScrollItem : public SpellItem, public BGSModelMaterialSwap, public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESWeightForm, public TESValueForm {
public:
    ScrollItem();
    virtual bool GetSkillUsageData(MagicItem::SkillUsageData &) const;
    virtual void InitItemImpl();
    virtual MagicSystem::SpellType GetSpellType() const;
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual const ActorValueInfo * GetAssociatedSkill() const;
    virtual void LoadMagicItemChunk(TESFile * apFile, CHUNK_ID aeChunkID);
    static const unsigned int uiTypeID = SCRL_ID;
};
