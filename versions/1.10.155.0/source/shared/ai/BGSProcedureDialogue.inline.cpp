// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureDialogue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureDialogue;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) BSFadeNode;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "shared/ai/bgspackagedatatopic.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsproceduredialogue.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/misc/lipsynchanimdb.h"

template AutoRegisterCreator<BGSProcedureDialogue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogue, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSPackageDataTypeCheck<BGSPackageDataTopic, BGSPackageDataTopic>::BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureDialogue, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureDialogue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogue, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSPackageDataTypeCheck<BGSPackageDataTopic, BGSPackageDataTopic>::~BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureDialogue, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureDialogue, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureDialogue, IProcedure>::Destroy(IProcedure const *) const;
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataTopic, BGSPackageDataTopic>::GetDefaultTypeName() const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::GetParamRequired(unsigned int) const;
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataTopic, BGSPackageDataTopic>::GetTypeName() const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BGSPackageDataTypeCheck<BGSPackageDataTopic, BGSPackageDataTopic> const * BGSPackageDataTypeCheck<BGSPackageDataTopic, BGSPackageDataTopic>::QInstanceS();
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::QTypeS();
