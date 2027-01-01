#pragma once
#include "gamebryo/gamebryoenums.h"

class BSFlattenedBoneRef;
class NiAVObject;
class NiTransform;

namespace `anonymous-namespace' {

class FindFlattenedBoneReferenceFromWorldPointer {
public:
    FindFlattenedBoneReferenceFromWorldPointer(const NiTransform *, const NiAVObject *, BSFlattenedBoneRef &);
    BSVisit::BSVisitControl operator()(NiAVObject *);
private:
    `anonymous-namespace'::FindFlattenedBoneReferenceFromWorldPointer & operator=(const `anonymous-namespace'::FindFlattenedBoneReferenceFromWorldPointer &);
    const NiTransform * pWorldTransform;  // 0x0
    const NiAVObject * pFromChild;  // 0x8
    BSFlattenedBoneRef & rOutBoneRef;  // 0x10
};

}  // namespace `anonymous-namespace'
