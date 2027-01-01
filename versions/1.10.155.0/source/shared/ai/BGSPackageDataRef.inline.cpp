// The inline functions and templates of headers that the original's compiler wrote out for BGSPackageDataRef.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AIWorldLocationContext;
class __declspec(dllexport) BGSPackageDataValidationContext;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgspackagedataref.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/ipackagedata.h"

template AutoRegisterCreator<BGSPackageDataRef, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSPackageDataRef, IPackageData>::BSTDerivedCreator();
template AutoRegisterCreator<BGSPackageDataRef, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSPackageDataRef, IPackageData>::~BSTDerivedCreator();
template IPackageData * BSTDerivedCreator<BGSPackageDataRef, IPackageData>::Create() const;
template void BSTDerivedCreator<BGSPackageDataRef, IPackageData>::Destroy(IPackageData const *) const;
