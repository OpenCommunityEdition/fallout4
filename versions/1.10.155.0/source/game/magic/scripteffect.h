#pragma once
#include "game/magic/activeeffect.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class EffectItem;
class MagicItem;
class Script;
class ScriptLocals;

class ScriptEffect : public ActiveEffect {
public:
    ScriptEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual ~ScriptEffect();
    virtual void ClearTargetImpl();
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    Script * GetScript();
    virtual void Start();
    virtual void Finish();
    virtual void Update(float afSecondsElapsed);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    Script * pScript;  // 0x98
    ScriptLocals * pEffectLocals;  // 0xa0
};
