#pragma once
#include "bscore/bscoretypes.h"
#include "shared/tesforms/character/tesnpcdef.h"

class Actor;
class ActorValueInfo;
class BGSAssociationType;
class BGSHeadPart;
class BGSRelationship;
class BSFile;
class TESForm;
class TESNPC;
class TESPackage;
class TESRace;
template <class T> class BSScrapArray;
namespace NPCAutoCalc { class ThreadLocalStorage; struct AVWeightPair; }

namespace {

struct FindPackageFunctor {
    FindPackageFunctor(Actor *);
    BSContainer::ForEachResult operator()(TESForm *);
    TESPackage *pFound;
    Actor *pActor;
};

}

struct NPC_DATA_PERSIST {
    NPC_DATA_PERSIST();
    unsigned char cSkill[18];
    unsigned char cSpecial[7];
    short sAutoCalcHealth;
    short sAutoCalcActionPoints;
    short sAutoCalcStamina;
    float fFarDistance;
    unsigned char cGearedUpWeapons;
};

namespace {

struct AddNpcsToListFunctor {
private:
    AddNpcsToListFunctor(const AddNpcsToListFunctor &);
public:
    AddNpcsToListFunctor(bool, SEX, BSScrapArray<TESNPC *> &, TESRace *);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    AddNpcsToListFunctor &operator=(const AddNpcsToListFunctor &);
public:
    TESRace *pRace;
    SEX eSex;
    bool bCheckFlag;
    BSScrapArray<TESNPC *> &rOutA;
};

}

namespace NPCAutoCalc {

struct AVWeightPair {
    AVWeightPair();
    const ActorValueInfo *pInfo;
    int iWeight;
    NPCAutoCalc::AVWeightPair *pPrev;
    NPCAutoCalc::AVWeightPair *pNext;
};

class AVWeightPairList {
public:
    AVWeightPairList();
    NPCAutoCalc::AVWeightPair *pHead;
};

class AVWeightPairPool {
public:
    AVWeightPairPool();
    NPCAutoCalc::AVWeightPair healthPair;
    NPCAutoCalc::AVWeightPair actionPointsPair;
    NPCAutoCalc::AVWeightPair staminaPair;
};

class ThreadLocalStorage {
public:
    ThreadLocalStorage();
    NPCAutoCalc::ThreadLocalStorage *pNext;
    NPCAutoCalc::AVWeightPairPool Pool;
};

}  // namespace NPCAutoCalc

namespace {

struct RemovePartsFromList {
    RemovePartsFromList(BSScrapArray<BGSHeadPart *> *);
    BSContainer::ForEachResult operator()(BGSHeadPart *);
    bool QPartsChanged() const;
private:
    BSScrapArray<BGSHeadPart *> *pScrap;
    bool bHeadPartsChanged;
};

}

struct FindAssociationType {
    FindAssociationType(BGSAssociationType *apType);
    BSContainer::ForEachResult operator()(const BGSRelationship *apRel);
    BGSAssociationType *pSearchType;
    bool bFound;
};

struct FindFamilyType {
    FindFamilyType();
    BSContainer::ForEachResult operator()(const BGSRelationship *apRel);
    bool bFound;
};

struct FindMinMaxRelationships {
    FindMinMaxRelationships();
    BSContainer::ForEachResult operator()(const BGSRelationship *apRel);
    const BGSRelationship *pBest;
    int iBest;
    const BGSRelationship *pWorst;
    int iWorst;
};

struct MakeFriendanEnemyofPlayerfunctor {
    MakeFriendanEnemyofPlayerfunctor();
    BSContainer::ForEachResult operator()(const BGSRelationship *apRel);
};

namespace {

struct WriteHeadPartsFunctor {
    WriteHeadPartsFunctor(BSFile &);
    BSContainer::ForEachResult operator()(BGSHeadPart *);
    BSFile *pOut;
};

}
