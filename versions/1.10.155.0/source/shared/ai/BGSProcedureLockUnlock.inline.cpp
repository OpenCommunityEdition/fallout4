// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureLockUnlock.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace LockUtils { struct __declspec(dllexport) FindActorToWarn; }
class __declspec(dllexport) BGSVisitProceduresInitActorLocation;

#include "game/ai/aiprocess.h"
#include "shared/ai/bgsailockutils.h"
#include "shared/ai/bgsprocesscontext.h"

template void AIProcess::ForEachActorKnowledge<LockUtils::FindActorToWarn>(LockUtils::FindActorToWarn &);
