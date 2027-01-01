// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureActivate.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) IMovementQueryPathingState;
class __declspec(dllexport) CustomActorPackageData;
class __declspec(dllexport) ActorPackage;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) ActorState;

#include "bscore/bstarray.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementquerypathingstate.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorstate.h"
#include "game/ai/custompackages/custompackage.h"
#include "shared/ai/package.h"

template BSPathingNode const & BSTArray<BSPathingNode, BSTArrayHeapAllocator>::operator[](unsigned int) const;
