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

namespace `anonymous-namespace' {

struct FindPackageFunctor {
    FindPackageFunctor(Actor *);
    BSContainer::ForEachResult operator()(TESForm *);
    TESPackage * pFound;  // 0x0
    Actor * pActor;  // 0x8
};

}  // namespace `anonymous-namespace'

struct NPC_DATA_PERSIST {
    NPC_DATA_PERSIST();
    unsigned char cSkill[18];  // 0x0
    unsigned char cSpecial[7];  // 0x12
    short sAutoCalcHealth;  // 0x1a
    short sAutoCalcActionPoints;  // 0x1c
    short sAutoCalcStamina;  // 0x1e
    float fFarDistance;  // 0x20
    unsigned char cGearedUpWeapons;  // 0x24
};

namespace `anonymous-namespace' {

struct AddNpcsToListFunctor {
private:
    AddNpcsToListFunctor(const `anonymous-namespace'::AddNpcsToListFunctor &);
public:
    AddNpcsToListFunctor(bool, SEX, BSScrapArray<TESNPC *> &, TESRace *);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::AddNpcsToListFunctor & operator=(const `anonymous-namespace'::AddNpcsToListFunctor &);
public:
    TESRace * pRace;  // 0x0
    SEX eSex;  // 0x8
    bool bCheckFlag;  // 0xc
    BSScrapArray<TESNPC *> & rOutA;  // 0x10
};

}  // namespace `anonymous-namespace'

namespace NPCAutoCalc {

struct AVWeightPair {
    AVWeightPair();
    const ActorValueInfo * pInfo;  // 0x0
    int iWeight;  // 0x8
    NPCAutoCalc::AVWeightPair * pPrev;  // 0x10
    NPCAutoCalc::AVWeightPair * pNext;  // 0x18
};

class AVWeightPairList {
public:
    AVWeightPairList();
    NPCAutoCalc::AVWeightPair * pHead;  // 0x0
};

class AVWeightPairPool {
public:
    AVWeightPairPool();
    NPCAutoCalc::AVWeightPair healthPair;  // 0x0
    NPCAutoCalc::AVWeightPair actionPointsPair;  // 0x20
    NPCAutoCalc::AVWeightPair staminaPair;  // 0x40
};

class ThreadLocalStorage {
public:
    ThreadLocalStorage();
    NPCAutoCalc::ThreadLocalStorage * pNext;  // 0x0
    NPCAutoCalc::AVWeightPairPool Pool;  // 0x8
};

}  // namespace NPCAutoCalc

namespace `anonymous-namespace' {

struct RemovePartsFromList {
    RemovePartsFromList(BSScrapArray<BGSHeadPart *> *);
    BSContainer::ForEachResult operator()(BGSHeadPart *);
    bool QPartsChanged() const;
private:
    BSScrapArray<BGSHeadPart *> * pScrap;  // 0x0
    bool bHeadPartsChanged;  // 0x8
};

}  // namespace `anonymous-namespace'

struct FindAssociationType {
    FindAssociationType(BGSAssociationType * apType);
    BSContainer::ForEachResult operator()(const BGSRelationship * apRel);
    BGSAssociationType * pSearchType;  // 0x0
    bool bFound;  // 0x8
};

struct FindFamilyType {
    FindFamilyType();
    BSContainer::ForEachResult operator()(const BGSRelationship * apRel);
    bool bFound;  // 0x0
};

struct FindMinMaxRelationships {
    FindMinMaxRelationships();
    BSContainer::ForEachResult operator()(const BGSRelationship * apRel);
    const BGSRelationship * pBest;  // 0x0
    int iBest;  // 0x8
    const BGSRelationship * pWorst;  // 0x10
    int iWorst;  // 0x18
};

struct MakeFriendanEnemyofPlayerfunctor {
    MakeFriendanEnemyofPlayerfunctor();
    BSContainer::ForEachResult operator()(const BGSRelationship * apRel);
};

namespace `anonymous-namespace' {

struct WriteHeadPartsFunctor {
    WriteHeadPartsFunctor(BSFile &);
    BSContainer::ForEachResult operator()(BGSHeadPart *);
    BSFile * pOut;  // 0x0
};

}  // namespace `anonymous-namespace'
