// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureSay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureSay;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsproceduresay.h"
#include "shared/ai/iprocedure.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template AutoRegisterCreator<BGSProcedureSay, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSay, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSProcedureSay, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureSay, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSay, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSProcedureSay, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureSay, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureSay, IProcedure>::Destroy(IProcedure const *) const;
template struct Emit<TESTopic * (TESObjectREFR::*)(), &TESObjectREFR::GetSayToTopic>;
