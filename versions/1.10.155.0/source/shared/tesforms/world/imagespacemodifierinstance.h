#pragma once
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
    virtual bool IsExpired();
    virtual void Apply() = 0;
    virtual void PrintInfo(char *) = 0;
    virtual ImageSpaceModifierInstanceForm * IsForm();
    ImageSpaceModifierInstance(float afStrength, NiAVObject * apTarget);
    virtual ~ImageSpaceModifierInstance();
    void SetStrength(float afStrength);
    float QStrength() const;
    void SetAge(float afAge);
    float QAge() const;
    void UpdateAge();
    void SetTarget(NiAVObject * apTarget);
    NiAVObject * QTarget() const;
    void SetPermanent(bool abValue);
    bool QPermanent();
    bool QStopped();
    unsigned int QFlags() const;
    bool QFlagSet(ImageSpaceModifierInstance::FLAGS aeFlag) const;
    void SetFlags(unsigned int auiFlags);
    void SetFlag(ImageSpaceModifierInstance::FLAGS aeFlag, bool abSet);
    static void Stop(ImageSpaceModifierInstance * apInstance);
protected:
    float fStrength;  // 0x10
    NiPointer<NiAVObject> spTarget;  // 0x18
    float fAge;  // 0x20
    unsigned int uiFlags;  // 0x24
};

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
    ImageSpaceModifierInstanceForm(TESImageSpaceModifier * apMod, float afStrength, NiAVObject * apTarget);
    ImageSpaceModifierInstanceForm();
    virtual ~ImageSpaceModifierInstanceForm();
    virtual bool IsExpired();
    virtual void Apply();
    virtual ImageSpaceModifierInstanceForm * IsForm();
    virtual void PrintInfo(char * apBuffer);
    void SetImageSpaceModifier(TESImageSpaceModifier *);
    TESImageSpaceModifier * GetImageSpaceModifier();
    bool StartTransition(TESImageSpaceModifier * apMod, float afTransitionTime, float afStrength, NiAVObject * apTarget);
    static ImageSpaceModifierInstanceForm * CreateInstance(const BSFixedString & arIModName);
    static ImageSpaceModifierInstanceForm * Trigger(const BSFixedString & arIModName);
    static ImageSpaceModifierInstanceForm * Trigger(TESImageSpaceModifier * apMod, float afStrength, NiAVObject * apTarget);
    static ImageSpaceModifierInstanceForm * TriggerIfNotActive(TESImageSpaceModifier * apMod, float afStrength, NiAVObject * apTarget);
    static void Stop(const BSFixedString & apMod);
    static void Stop(TESImageSpaceModifier * apMod);
    static void SetCrossFadeFromSaveGame(ImageSpaceModifierInstanceForm * apCF);
    static void SetPreviousCrossFadeFromSaveGame(ImageSpaceModifierInstanceForm * apCF);
    static ImageSpaceModifierInstanceForm * TriggerCrossFade(TESImageSpaceModifier * apMod, float afFadeDuration);
    static void UpdateCrossFade();
    static void StopCrossFade(float afDuration);
    static ImageSpaceModifierInstanceForm * pCurrentCrossFadeInstance;
    static ImageSpaceModifierInstanceForm * pPreviousCrossFadeInstance;
    static float fCrossFadeDuration;
    static float fCrossFadeAge;
protected:
    TESImageSpaceModifier * pImageSpaceMod;  // 0x28
    TESImageSpaceModifier * pLastImageSpaceMod;  // 0x30
    float fLastStrength;  // 0x38
    NiPointer<NiAVObject> spLastTarget;  // 0x40
    float fTransitionTime;  // 0x48
};

class ImageSpaceModifierInstanceTemp : public ImageSpaceModifierInstance {
public:
    ImageSpaceModifierInstanceTemp(float afStrength, NiAVObject * apTarget, float afDuration);
    virtual bool IsExpired();
    virtual void Apply() = 0;
    virtual void PrintInfo(char * apBuffer);
protected:
    float fDuration;  // 0x28
};

class ImageSpaceModifierInstanceDOF : public ImageSpaceModifierInstanceTemp {
public:
    enum DepthOfFieldMode {
        DOF_FRONT_BACK,
        DOF_FRONT,
        DOF_BACK,
        DOF_NONE,
    };
    ImageSpaceModifierInstanceDOF(float afStrength, ImageSpaceModifierInstanceDOF::DepthOfFieldMode aMode, float afDistance, float afRange, float afVignetteRadius, float afVignetteStrength, NiAVObject * apTarget, float afDuration);
    virtual void Apply();
    virtual void PrintInfo(char * apBuffer);
    void SetDistance(float afDistance);
    float GetDistance() const;
    void SetFocalRange(float);
    float GetFocalRange() const;
    void SetVignetteStr(float);
    void SetVignetteRad(float);
    static ImageSpaceModifierInstanceDOF * Trigger(NiAVObject * apTarget, ImageSpaceModifierInstanceDOF::DepthOfFieldMode aMode, float afStrength, float afDuration);
    static ImageSpaceModifierInstanceDOF * Trigger(float afDistance, float afRange, float afVignetteRadius, float afVignetteStrength, ImageSpaceModifierInstanceDOF::DepthOfFieldMode aMode, float afStrength, float afDuration);
protected:
    ImageSpaceModData kData;  // 0x30
};

class ImageSpaceModifierInstanceRB : public ImageSpaceModifierInstanceTemp {
public:
    ImageSpaceModifierInstanceRB(float afStrength, NiAVObject * apTarget, float afDuration, float afRampup, float afStart, float afRampdown, float afDownStart, const NiPoint2 & aCenter);
    virtual void Apply();
    virtual void PrintInfo(char * apBuffer);
    static ImageSpaceModifierInstanceRB * Trigger(float afStrength, float afRampup, float afStart, float afRampdown, float afDownStart, const NiPoint2 & apTarget, float afDuration);
    static ImageSpaceModifierInstanceRB * Trigger(float afStrength, float afRampup, float afStart, float afRampdown, float afDownStart, NiAVObject * apTarget, float afDuration);
protected:
    ImageSpaceModData kData;  // 0x30
};
