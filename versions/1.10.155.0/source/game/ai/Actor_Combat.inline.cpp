// The inline functions and templates of headers that the original's compiler wrote out for Actor_Combat.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/animationstancedata.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"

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
template bool hkFlags<void, int>::allAreSet(int) const;
