// The inline functions and templates of headers that the original's compiler wrote out for BGSPackageDataTopic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSPackageDataTopic;

#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/ai/bgspackagedatatopic.h"
#include "shared/ai/ipackagedata.h"

template AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>(BSFixedString const &);
template BSTDerivedCreator<BGSPackageDataTopic, IPackageData>::BSTDerivedCreator();
template AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>();
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>();
template BSTDerivedCreator<BGSPackageDataTopic, IPackageData>::~BSTDerivedCreator();
template IPackageData * BSTDerivedCreator<BGSPackageDataTopic, IPackageData>::Create() const;
template void BSTDerivedCreator<BGSPackageDataTopic, IPackageData>::Destroy(IPackageData const *) const;
