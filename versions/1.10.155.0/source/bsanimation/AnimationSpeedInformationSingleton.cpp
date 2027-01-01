#include <stdlib.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/animationspeedinformationsingleton.local.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsstring.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"

namespace FilePathUtilities { bool SplitExt(const char *apFilePath, BSStaticStringT<260> &arsRootName, BSStaticStringT<260> &arsExtension); }
namespace FilePathUtilities { bool SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName, BSStaticStringT<260> &arsFileName); }
extern const char AnimationSpeedInformationRelativePathSC[39];
extern BSFixedString AnimationSpeedInformationDBDataNameSC;

namespace {

BSFixedString AnimationSpeedInformationDBDataNameSC("AnimationSpeedInformationDBData");

}  // namespace

AnimationSpeedInformationHelperSingleton::~AnimationSpeedInformationHelperSingleton() {}

AnimationSpeedInformationDBData::~AnimationSpeedInformationDBData() {
    if (&AnimationSpeedInformationHelperSingleton::QInstance() && IdentifierForData != 0)
        AnimationSpeedInformationHelperSingleton::QInstance().RemoveSpeedInformationForSubgraph(IdentifierForData);
}



bool AnimationSpeedInformationDBData::LoadImpl(const char *apAssetName, BSTSmartPointer<BSResource::Stream> &arpStream) {
    bool breturnVal = false;
    BSResourceNiBinaryStream speedInformationDataFile(arpStream, true, false);
    if (LoadBinary(speedInformationDataFile)) {
        BSStaticStringT<260> unusedExt;
        BSStaticStringT<260> unusedPath;
        BSStaticStringT<260> identifier;
        FilePathUtilities::SplitPath(apAssetName, unusedExt, unusedPath);
        FilePathUtilities::SplitExt(unusedPath.QString(), unusedPath, identifier);
        IdentifierForData = SubgraphIdentifier(BSstrtoul(unusedPath.QString(), 0, 10));
        breturnVal = AnimationSpeedInformationHelperSingleton::QInstance().AddSpeedInformationForSubgraph(IdentifierForData, this);
    }
    return breturnVal;
}

namespace AnimationSpeedInformationSingleton {

const char *GetAnimationSpeedInformationDataRelativePath() {
    return AnimationSpeedInformationRelativePathSC;
}



const AnimationSpeedInformation *GetSpeedInformationForSubgraph(const SubgraphIdentifier &arIdentifierC) {
    if (&AnimationSpeedInformationHelperSingleton::QInstance())
        return AnimationSpeedInformationHelperSingleton::QInstance().GetSpeedInformationForSubgraph(arIdentifierC);
    return 0;
}

}  // namespace AnimationSpeedInformationSingleton
