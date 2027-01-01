// The inline functions and templates of headers that the original's compiler wrote out for ActorDefShared.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) ActorStance;
#endif

#ifdef BETAVERSION
#include "shared/ai/actordefshared.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template struct Emit<bool (*)(ACTOR_STANCE), &IsCoverStance>;
#endif
