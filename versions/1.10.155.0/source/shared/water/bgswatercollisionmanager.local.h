#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bspointerhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

class TESObjectREFR;
class TESWaterForm;
template <class T, class U> class BSTSet;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSWaterCollisionManager { class RefInWater; }
namespace BSCurrent { class ActionArray; }

namespace BGSWaterCollisionManager {

class RefInWater {
public:
    RefInWater(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & ahRef, hknpBodyId aBodyId, bool aIsCamera);
    bool AddIfNew(hknpBodyId aBodyId, bool aIsCamera);
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & QRefHandle() const;
    bool operator==(const BGSWaterCollisionManager::RefInWater &) const;
    bool ContainsBody(hknpBodyId aBodyId) const;
    unsigned int Remove(hknpBodyId aBodyId);
    bool Update(float afDeltaTime, float afWaterHeight, TESWaterForm * apWaterType, const BSCurrent::ActionArray * apCurrents, bool abSwimmable, BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> & arBodyToRemoveSet) const;
    void UpdateCurrents(float afDeltaTime, const BSCurrent::ActionArray * apCurrents) const;
    bool IsCameraBody(hknpBodyId aBodyId) const;
    bool HasValidCameraBody() const;
protected:
    BSTSmallArray<hknpBodyId, 1> BodyIdA;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x18
    hknpBodyId CameraBodyId;  // 0x1c
};

namespace `anonymous-namespace' {

struct CollidableCollector {
    CollidableCollector(unsigned int, bool);
    BSContainer::ForEachResult operator()(hknpBodyId);
    BSScrapArray<hknpBodyId> BodyIdA;  // 0x0
    bool bFound;  // 0x20
    bool bCameraOnly;  // 0x21
    hknpBodyId PlayerCameraBodyId;  // 0x24
};

}  // namespace `anonymous-namespace'

}  // namespace BGSWaterCollisionManager
