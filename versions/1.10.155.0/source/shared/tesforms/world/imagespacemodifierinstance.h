#pragma once
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "bsshader/imagespacedata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFixedString;
class ImageSpaceModifierInstance;
class ImageSpaceModifierInstanceDOF;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstanceRB;
class NiAVObject;
class NiPoint2;
class TESImageSpaceModifier;

class ImageSpaceModifierInstance : public NiObject {
public:
    enum FLAGS {
        PERMANENT = 1,
        CROSSFADE,
        PREVIOUS_CROSSFADE = 4,
        MENU_IMOD = 8,
        STOPPED = 16,
    };
    virtual bool IsExpired() { return false; }
    virtual void Apply() = 0;
    virtual void PrintInfo(char *) = 0;
    virtual ImageSpaceModifierInstanceForm *IsForm() { return 0; }
    ImageSpaceModifierInstance(float afStrength, NiAVObject *apTarget)
        : fStrength(afStrength), spTarget(apTarget), fAge(0.0f), uiFlags(0) {}
    virtual ~ImageSpaceModifierInstance() { spTarget = 0; }
    void SetStrength(float afStrength) { fStrength = afStrength; }
    float QStrength() const { return fStrength; }
    void SetAge(float afAge) { fAge = afAge; }
    float QAge() const { return fAge; }
    void UpdateAge();
    void SetTarget(NiAVObject *apTarget) { spTarget = apTarget; }
    NiAVObject *QTarget() const;
    void SetPermanent(bool abValue) {
        if (abValue)
            uiFlags |= 0x1;
        else
            uiFlags &= ~0x1;
    }
    bool QPermanent() { return (uiFlags & 0x1) ? true : false; }
    bool QStopped() { return (uiFlags & 0x10) ? true : false; }
    unsigned int QFlags() const { return uiFlags; }
    bool QFlagSet(ImageSpaceModifierInstance::FLAGS aeFlag) const { return (uiFlags & aeFlag) != 0; }
    void SetFlags(unsigned int auiFlags) { uiFlags = auiFlags; }
    void SetFlag(ImageSpaceModifierInstance::FLAGS aeFlag, bool abSet) {
        if (abSet)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }
    static void Stop(ImageSpaceModifierInstance *apInstance);
protected:
    float fStrength;
    NiPointer<NiAVObject> spTarget;
    float fAge;
    unsigned int uiFlags;
};

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
    ImageSpaceModifierInstanceForm(TESImageSpaceModifier *apMod, float afStrength, NiAVObject *apTarget);
    ImageSpaceModifierInstanceForm();
    virtual ~ImageSpaceModifierInstanceForm();
    virtual bool IsExpired();
    virtual void Apply();
    virtual ImageSpaceModifierInstanceForm *IsForm() { return this; }
    virtual void PrintInfo(char *apBuffer);
    void SetImageSpaceModifier(TESImageSpaceModifier *);
    TESImageSpaceModifier *GetImageSpaceModifier() { return pImageSpaceMod; }
    bool StartTransition(TESImageSpaceModifier *apMod, float afTransitionTime, float afStrength, NiAVObject *apTarget);
    static ImageSpaceModifierInstanceForm *CreateInstance(const BSFixedString &arIModName);
    static ImageSpaceModifierInstanceForm *Trigger(const BSFixedString &arIModName);
    static ImageSpaceModifierInstanceForm *Trigger(TESImageSpaceModifier *apMod, float afStrength, NiAVObject *apTarget);
    static ImageSpaceModifierInstanceForm *TriggerIfNotActive(TESImageSpaceModifier *apMod, float afStrength, NiAVObject *apTarget);
    static void Stop(const BSFixedString &apMod);
    static void Stop(TESImageSpaceModifier *apMod);
    static void SetCrossFadeFromSaveGame(ImageSpaceModifierInstanceForm *apCF);
    static void SetPreviousCrossFadeFromSaveGame(ImageSpaceModifierInstanceForm *apCF);
    static ImageSpaceModifierInstanceForm *TriggerCrossFade(TESImageSpaceModifier *apMod, float afFadeDuration);
    static void UpdateCrossFade();
    static void StopCrossFade(float afDuration);
    static ImageSpaceModifierInstanceForm *pCurrentCrossFadeInstance;
    static ImageSpaceModifierInstanceForm *pPreviousCrossFadeInstance;
    static float fCrossFadeDuration;
    static float fCrossFadeAge;
protected:
    TESImageSpaceModifier *pImageSpaceMod;
    TESImageSpaceModifier *pLastImageSpaceMod;
    float fLastStrength;
    NiPointer<NiAVObject> spLastTarget;
    float fTransitionTime;
};

class ImageSpaceModifierInstanceTemp : public ImageSpaceModifierInstance {
public:
    ImageSpaceModifierInstanceTemp(float afStrength, NiAVObject *apTarget, float afDuration);
    virtual bool IsExpired();
    virtual void Apply() = 0;
    virtual void PrintInfo(char *apBuffer);
protected:
    float fDuration;
};

class ImageSpaceModifierInstanceDOF : public ImageSpaceModifierInstanceTemp {
public:
    enum DepthOfFieldMode {
        DOF_FRONT_BACK,
        DOF_FRONT,
        DOF_BACK,
        DOF_NONE,
    };
    ImageSpaceModifierInstanceDOF(float afStrength, ImageSpaceModifierInstanceDOF::DepthOfFieldMode aMode, float afDistance, float afRange,
                                  float afVignetteRadius, float afVignetteStrength, NiAVObject *apTarget, float afDuration);
    virtual void Apply();
    virtual void PrintInfo(char *apBuffer);
    void SetDistance(float afDistance) { kData.fDataA[14] = afDistance; }
    float GetDistance() const { return kData.fDataA[14]; }
    void SetFocalRange(float);
    float GetFocalRange() const;
    void SetVignetteStr(float);
    void SetVignetteRad(float);
    static ImageSpaceModifierInstanceDOF *Trigger(NiAVObject *apTarget, ImageSpaceModifierInstanceDOF::DepthOfFieldMode aMode,
                                                  float afStrength, float afDuration);
    static ImageSpaceModifierInstanceDOF *Trigger(float afDistance, float afRange, float afVignetteRadius, float afVignetteStrength,
                                                  ImageSpaceModifierInstanceDOF::DepthOfFieldMode aMode, float afStrength,
                                                  float afDuration);
protected:
    ImageSpaceModData kData;
};

class ImageSpaceModifierInstanceRB : public ImageSpaceModifierInstanceTemp {
public:
    ImageSpaceModifierInstanceRB(float afStrength, NiAVObject *apTarget, float afDuration, float afRampup, float afStart, float afRampdown,
                                 float afDownStart, const NiPoint2 &aCenter);
    virtual void Apply();
    virtual void PrintInfo(char *apBuffer);
    static ImageSpaceModifierInstanceRB *Trigger(float afStrength, float afRampup, float afStart, float afRampdown, float afDownStart,
                                                 const NiPoint2 &apTarget, float afDuration);
    static ImageSpaceModifierInstanceRB *Trigger(float afStrength, float afRampup, float afStart, float afRampdown, float afDownStart,
                                                 NiAVObject *apTarget, float afDuration);
protected:
    ImageSpaceModData kData;
};
