// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureGuard.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace GuardUtils { struct __declspec(dllexport) FindActorToWarn; }

#include "game/ai/aiprocess.h"
#include "shared/ai/bgsaiguardutils.h"

template void AIProcess::ForEachActorKnowledge<GuardUtils::FindActorToWarn>(GuardUtils::FindActorToWarn &);
