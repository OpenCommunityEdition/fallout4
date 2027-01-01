// The inline functions and templates of headers that the original's compiler wrote out for BGSPackageDataTopic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSPackageDataTopic;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/ai/bgspackagedatatopic.h"
#include "shared/ai/ipackagedata.h"

template AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSPackageDataTopic, IPackageData>::BSTDerivedCreator();
template AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSPackageDataTopic, IPackageData>::~BSTDerivedCreator();
template IPackageData * BSTDerivedCreator<BGSPackageDataTopic, IPackageData>::Create() const;
template void BSTDerivedCreator<BGSPackageDataTopic, IPackageData>::Destroy(IPackageData const *) const;
