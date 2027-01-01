// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedure.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSPackageFlagOverrides;
class __declspec(dllexport) BGSProcedureDone;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/fileio/tesfile.h"
#include "shared/misc/lipsynchanimdb.h"

template bool TESFile::GetChunkDataStruct<BGSPackageFlagOverrides::PACKAGE_FLAG_OVERRIDE_DATA2>(BGSPackageFlagOverrides::PACKAGE_FLAG_OVERRIDE_DATA2 &);
template bool TESFile::GetChunkDataStruct<BGSPackageFlagOverrides::PACKAGE_FLAG_OVERRIDE_DATA>(BGSPackageFlagOverrides::PACKAGE_FLAG_OVERRIDE_DATA &);
template bool TESFile::GetChunkDataStruct<BGSProcedureBase::ParameterArray::PROCEDURE_PARAMETER_DATA>(BGSProcedureBase::ParameterArray::PROCEDURE_PARAMETER_DATA &);
template bool TESFile::GetChunkDataStruct<BGSProcedureBase::ParameterArray::PROCEDURE_PARAMETER_DATA_OLD>(BGSProcedureBase::ParameterArray::PROCEDURE_PARAMETER_DATA_OLD &);
template AutoRegisterCreator<BGSProcedureDone, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDone, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::BGSProcedureTyped();
template BSTArrayConstIterator<BGSProcedureBase::ParameterArray::Parameter>::BSTArrayConstIterator(BGSProcedureBase::ParameterArray::Parameter const *);
template BSTArrayIterator<BGSProcedureBase::ParameterArray::Parameter>::BSTArrayIterator(BGSProcedureBase::ParameterArray::Parameter *);
template BSTDerivedCreator<BGSProcedureDone, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureDone, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDone, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::~BGSProcedureTyped();
template BSTArrayConstIterator<BGSProcedureBase::ParameterArray::Parameter>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSProcedureBase::ParameterArray::Parameter>::~BSTArrayIterator();
template BSTDerivedCreator<BGSProcedureDone, IProcedure>::~BSTDerivedCreator();
template bool BSTArrayConstIterator<BGSProcedureBase::ParameterArray::Parameter>::operator!=(BSTArrayConstIterator<BGSProcedureBase::ParameterArray::Parameter> const &) const;
template BGSProcedureBase::ParameterArray::Parameter & BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSProcedureBase::ParameterArray::Parameter const & BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSProcedureBase::ParameterArray::Parameter & BSTArrayIterator<BGSProcedureBase::ParameterArray::Parameter>::operator*() const;
template BSTArrayIterator<BGSProcedureBase::ParameterArray::Parameter> & BSTArrayIterator<BGSProcedureBase::ParameterArray::Parameter>::operator++();
template void BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template IProcedureTreeExecState * BSTCreateFactoryManager<BSFixedString, IProcedureTreeExecState, 256>::Create(BSFixedString const &);
template IProcedure * BSTDerivedCreator<BGSProcedureDone, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureDone, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::GetParamRequired(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::QTypeS();
template bool BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<BGSProcedureBase::ParameterArray::Parameter> BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSProcedureBase::ParameterArray::Parameter> BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>::end();
