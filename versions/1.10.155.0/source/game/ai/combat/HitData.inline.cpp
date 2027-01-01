// The inline functions and templates of headers that the original's compiler wrote out for HitData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) TESObjectARMO;
class __declspec(dllexport) ActorValue;

#include "bscore/bsweightedrandom.h"
#include "shared/ai/actorvalue.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template BSWeightedRandom<BGSBodyPart *, 26>::BSWeightedRandom();
template BSWeightedRandom<BGSBodyPart *, 26>::~BSWeightedRandom();
template bool BSWeightedRandom<BGSBodyPart *, 26>::AddWeightedResult(BGSBodyPart *, unsigned int);
