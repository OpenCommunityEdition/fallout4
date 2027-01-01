// The inline functions and templates of headers that the original's compiler wrote out for Actor_Combat.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatUtilities;
class __declspec(dllexport) ActorKnowledge;
class __declspec(dllexport) BSFlattenedBoneTree;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) BSFlattenedBoneRef;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) BGSBodyPartData;
class __declspec(dllexport) BGSAttackData;
class __declspec(dllexport) ActorStance;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) EquippedItem;

#include "bsanimation/animationstancedata.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectionlistener.h"
#include "game/ai/detection/detectionstate.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "shared/ai/actordefshared.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BGSObjectInstanceT<TESObjectLIGH>::BGSObjectInstanceT(TESObjectLIGH *, TBO_InstanceData *);
template BSTPoint2<char, BSTPointDefaultOps<char>>::BSTPoint2(char, char);
template BSTPoint2Base<char>::BSTPoint2Base(char, char);
template NiPoint3 const & AnimationStanceFireLocationData<NiPoint3>::QFireLocation(BSTPoint2<char, BSTPointDefaultOps<char>> const &) const;
template NiPoint3 const & AnimationStanceFireLocationData<NiPoint3>::QFireLocation() const;
template BSTPoint2<char, BSTPointDefaultOps<char>> const & AnimationStanceFireLocationData<NiPoint3>::QGridExtents() const;
template unsigned int AnimationStanceFireLocationData<NiPoint3>::QGridOffset(BSTPoint2<char, BSTPointDefaultOps<char>> const &) const;
template BSTPoint2<float, BSTPointDefaultOps<float>> const & AnimationStanceFireLocationData<NiPoint3>::QGridSize() const;
template BSTPoint2<float, BSTPointDefaultOps<float>> const & AnimationStanceFireLocationData<NiPoint3>::QGridStart() const;
template bool AnimationStanceFireLocationData<NiPoint3>::QHasGrid() const;
template struct Emit<const NiPointer<BGSAttackData> & (*)(), &BGSAttackData::QNull>;
template bool hkFlags<void, int>::allAreSet(int) const;
