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
    RefAttachTechniqueInput() : pObject(0), pRace(0), pHavokWorld(0), uiCollisionGroup(0) {}
    virtual void Clear();
    void SetObject(TESObjectREFR *);
    TESObjectREFR * QObject() const;
    void SetRace(TESRace *apRace) { pRace = apRace; }
    TESRace *QRace() const { return pRace; }
    void SetHavokWorld(bhkWorld *apWorld) { pHavokWorld = apWorld; }
    bhkWorld *QHavokWorld() const { return pHavokWorld; }
    void SetCollisionGroup(unsigned int auiGroup) { uiCollisionGroup = auiGroup; }
    unsigned int QCollisionGroup() const { return uiCollisionGroup; }
    void SetTechniqueSuffix(const BSFixedString &arSuffix) { TechniqueSuffix = arSuffix; }
    const BSFixedString &QTechniqueSuffix() const { return TechniqueSuffix; }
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
