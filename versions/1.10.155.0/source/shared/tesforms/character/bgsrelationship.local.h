#pragma once
#include "bscore/bscoretypes.h"

class BGSRelationship;
class TESForm;

namespace `anonymous-namespace' {

struct RELATIONSHIP_DATA {
    unsigned int uiNPC1ID;  // 0x0
    unsigned int uiNPC2ID;  // 0x4
    unsigned int uiPackedData;  // 0x8
    unsigned int uiAssocTypeID;  // 0xc
};

struct GetRelationshipFunctor {
    GetRelationshipFunctor(unsigned __int64);
    BSContainer::ForEachResult operator()(TESForm *);
    unsigned __int64 uiKey;  // 0x0
    BGSRelationship * pRelation;  // 0x8
};

}  // namespace `anonymous-namespace'
