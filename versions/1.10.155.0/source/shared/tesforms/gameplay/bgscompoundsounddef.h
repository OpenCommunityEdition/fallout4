#pragma once
#include "bsaudio/bsisounddescriptor.h"
#include "bscore/bstset.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"
#ifdef BETAVERSION
namespace Json { class Value; }
#endif

class BGSSoundDescriptorForm;
class TESFile;
class TESForm;
template <class T> class BSScrapArray;
template <class T> struct BSTScatterTableDefaultHashPolicy;

class BGSCompoundSoundDef : public BGSSoundDescriptor {
public:
    BGSCompoundSoundDef();
    virtual ~BGSCompoundSoundDef();
    virtual void InitItem(TESForm *apOwner);
    virtual void Load(TESFile *apFile);
#ifdef BETAVERSION
    virtual void SetFromJSON(const Json::Value &);
    virtual void GetJSON(Json::Value &) const;
#endif
    static unsigned int GetTypeS();
protected:
    virtual float DoGetMaxAudibleDistance() const;
    virtual bool DoGetIsLoop() const;
    virtual unsigned int DoGetType() const;
    virtual bool DoAudibilityTest(float afDistance) const;
    virtual bool DoResolve(BSISoundDescriptor::Resolution &arkResolution, float afDistance, BSISoundDescriptor::ExtraResolutionData *apData) const;
    virtual bool DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution> &arResolutionA, BSISoundDescriptor::ExtraResolutionData *apData) const;
    virtual bool DoGetMultiResolves() const;
    virtual bool DoHasChildForm(const TESForm *apFormToCheckFor, unsigned int auiRecurseLimit) const;
private:
    BSTSet<BGSSoundDescriptorForm *, BSTScatterTableDefaultHashPolicy> kChildDescriptors;
};
