// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureEat.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureEat;
class __declspec(dllexport) AIProcess;

#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedureeat.h"
#include "shared/ai/iprocedure.h"

template AutoRegisterCreator<BGSProcedureEat, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEat, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSProcedureEat, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureEat, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEat, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSProcedureEat, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureEat, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureEat, IProcedure>::Destroy(IProcedure const *) const;
