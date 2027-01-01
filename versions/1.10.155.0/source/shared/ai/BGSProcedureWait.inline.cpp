// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureWait.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureWait;

#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/ai/bgsprocedurewait.h"
#include "shared/ai/iprocedure.h"

template AutoRegisterCreator<BGSProcedureWait, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWait, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSProcedureWait, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureWait, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWait, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSProcedureWait, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureWait, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureWait, IProcedure>::Destroy(IProcedure const *) const;
