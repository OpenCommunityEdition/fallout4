#pragma once
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSArtObject;
class BGSExplosion;
class BGSImpactDataSet;
class BGSProjectile;
class TESEffectShader;
class TESFile;
struct BGSDualCastDataDEF;
namespace BSStreamer { class ScrapStreamer; }

struct BGSDualCastDataDEF {
    BGSDualCastDataDEF() : pProjectile(0), pExplosion(0), pEffectShader(0), pHitEffectArt(0), pImpactDataSet(0), uiFlags(0) {}
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    BGSProjectile * pProjectile;  // 0x0
    BGSExplosion * pExplosion;  // 0x8
    TESEffectShader * pEffectShader;  // 0x10
    BGSArtObject * pHitEffectArt;  // 0x18
    BGSImpactDataSet * pImpactDataSet;  // 0x20
    unsigned int uiFlags;  // 0x28
};

class BGSDualCastData : public TESBoundObject {
public:
    enum Flags {
        HITEFFECT_INHERIT_SCALE = 1,
        PROJECTILE_INHERIT_SCALE,
        EXPLOSION_INHERIT_SCALE = 4,
    };
    BGSDualCastData();
    virtual ~BGSDualCastData();
    BGSDualCastDataDEF * GetData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    BGSProjectile *QProjectile() const { return Data.pProjectile; }
    BGSExplosion *QExplosion() const { return Data.pExplosion; }
    BGSArtObject *QHitEffectArt() const { return Data.pHitEffectArt; }
    BGSImpactDataSet *QImpactDataSet() const { return Data.pImpactDataSet; }
    TESEffectShader *QEffectShader() const { return Data.pEffectShader; }
    void SetProjectile(BGSProjectile *);
    void SetExplosion(BGSExplosion *);
    void SetHitEffectArt(BGSArtObject *);
    void SetImpactDataSet(BGSImpactDataSet *);
    void SetEffectShader(TESEffectShader *);
    bool IsFlagSet(BGSDualCastData::Flags aeFlag) const { return (Data.uiFlags & aeFlag) != 0; }
    void SetFlag(BGSDualCastData::Flags, bool);
    static const unsigned int uiTypeID = DUAL_ID;
private:
    BGSDualCastDataDEF Data;  // 0x68
};
