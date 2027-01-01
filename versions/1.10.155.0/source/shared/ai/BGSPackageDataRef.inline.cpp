// The inline functions and templates of headers that the original's compiler wrote out for BGSPackageDataRef.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AIWorldLocationContext;
class __declspec(dllexport) BGSPackageDataValidationContext;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgspackagedataref.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/packagetarget.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/lipsynchanimdb.h"

template AutoRegisterCreator<BGSPackageDataRef, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>::BGSPackageDataPointerTemplate();
template BSTDerivedCreator<BGSPackageDataRef, IPackageData>::BSTDerivedCreator();
template AutoRegisterCreator<BGSPackageDataRef, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRef, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>::~AutoRegisterFactory();
template BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>::~BGSPackageDataPointerTemplate();
template BSTDerivedCreator<BGSPackageDataRef, IPackageData>::~BSTDerivedCreator();
template void BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>::Copy(IPackageData const *);
template IPackageData * BSTDerivedCreator<BGSPackageDataRef, IPackageData>::Create() const;
template void BSTDerivedCreator<BGSPackageDataRef, IPackageData>::Destroy(IPackageData const *) const;
template void BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>::InitItem(TESForm *);
template void BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>::Load(TESFile *);
template PackageTarget * BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>::QData() const;
template BSFixedString const & BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>::QType() const;
template bool BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>::Validate(BGSPackageDataValidationContext &) const;
