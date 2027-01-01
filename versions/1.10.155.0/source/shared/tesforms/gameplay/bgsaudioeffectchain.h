#pragma once
#include "bsaudio/bsiaudioeffect.h"
#include "bscore/bstarray.h"
#include "shared/formcomponents/tesform.h"

class BSIAudioEffectParameters;
class BSIAudioEffectVisitorBase;
class BSTArrayHeapAllocator;
class TESFile;

class BGSAudioEffectChain : public TESForm, public BSIAudioEffectChain {
public:
    BGSAudioEffectChain();
    virtual ~BGSAudioEffectChain();
    virtual unsigned int QEffectCount() const;
    virtual const char * GetDebugID() const;
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
protected:
    virtual void ForEachEffectImpl(const BSIAudioEffectVisitorBase & arVisitor) const;
    BSTArray<BSIAudioEffectParameters *, BSTArrayHeapAllocator> EffectA;  // 0x28
};
