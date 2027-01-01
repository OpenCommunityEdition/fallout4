#pragma once
#include "bscore/bstsingleton.h"
#include "bsmain/bsattachtechniques.h"
#include "bssystem/bsfixedstring.h"

class BGSAttachTechniques;
class NiAVObject;
class TESObjectREFR;
class TESRace;
class bhkWorld;
struct RefAttachTechniqueInput;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

struct RefAttachTechniqueInput : public BSAttachTechniques::AttachTechniqueInput {
    RefAttachTechniqueInput();
    virtual void Clear();
    void SetObject(TESObjectREFR *);
    TESObjectREFR * QObject() const;
    void SetRace(TESRace * apRace);
    TESRace * QRace() const;
    void SetHavokWorld(bhkWorld * apWorld);
    bhkWorld * QHavokWorld() const;
    void SetCollisionGroup(unsigned int auiGroup);
    unsigned int QCollisionGroup() const;
    void SetTechniqueSuffix(const BSFixedString & arSuffix);
    const BSFixedString & QTechniqueSuffix() const;
protected:
    TESObjectREFR * pObject;  // 0x20
    TESRace * pRace;  // 0x28
    bhkWorld * pHavokWorld;  // 0x30
    unsigned int uiCollisionGroup;  // 0x38
    BSFixedString TechniqueSuffix;  // 0x40
};

class BGSAttachTechniques : public BSTSingletonSDM<BGSAttachTechniques, BSTSingletonSDMOpStaticBuffer> {
public:
    static void InitSDM();
    static void KillSDM();
    static bool AttachItem(RefAttachTechniqueInput & arData);
    static bool DetachItem(RefAttachTechniqueInput & arData);
    static void AddLightsAndAddonNodes(NiAVObject * apAttaching);
};
