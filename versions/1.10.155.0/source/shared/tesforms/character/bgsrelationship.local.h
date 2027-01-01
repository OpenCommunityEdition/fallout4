#pragma once
#include "bscore/bscoretypes.h"

class BGSRelationship;
class TESForm;

namespace {

struct RELATIONSHIP_DATA {
    unsigned int uiNPC1ID;
    unsigned int uiNPC2ID;
    unsigned int uiPackedData;
    unsigned int uiAssocTypeID;
};

struct GetRelationshipFunctor {
    GetRelationshipFunctor(unsigned __int64);
    BSContainer::ForEachResult operator()(TESForm *);
    unsigned __int64 uiKey;
    BGSRelationship *pRelation;
};

}
