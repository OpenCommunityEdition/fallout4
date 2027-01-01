// The inline functions and templates of headers that the original's compiler wrote out for CombatFormulas.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template STAGGER_MAGNITUDE BSLimit<STAGGER_MAGNITUDE>(STAGGER_MAGNITUDE, STAGGER_MAGNITUDE, STAGGER_MAGNITUDE);
template TESObjectWEAP::InstanceData const * BGSObjectInstanceT<TESObjectWEAP>::GetObjectInstanceData(BGSObjectInstanceT<TESObjectWEAP> const &);
