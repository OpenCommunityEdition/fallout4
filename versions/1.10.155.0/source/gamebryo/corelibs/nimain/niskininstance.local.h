#pragma once
#include "gamebryo/gamebryoenums.h"

class BSFlattenedBoneRef;
class NiAVObject;
class NiTransform;

namespace {

class FindFlattenedBoneReferenceFromWorldPointer {
public:
    FindFlattenedBoneReferenceFromWorldPointer(const NiTransform *, const NiAVObject *, BSFlattenedBoneRef &);
    BSVisit::BSVisitControl operator()(NiAVObject *);
private:
    FindFlattenedBoneReferenceFromWorldPointer &operator=(const FindFlattenedBoneReferenceFromWorldPointer &);
    const NiTransform *pWorldTransform;
    const NiAVObject *pFromChild;
    BSFlattenedBoneRef &rOutBoneRef;
};

}
