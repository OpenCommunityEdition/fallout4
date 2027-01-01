#include <string.h>
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstobjectarena.h"
#include "bssystem/bsfixedstring.h"
#include "shared/animation/dynamicidledatasingleton.h"
#include "shared/animation/dynamicidledatasingleton.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

static BSFixedString DefaultArchetypePathDefaultSC;
static BSFixedString DefaultFlavorArchetypeNameSC;
static BSFixedString FlavorArchetypeSymbolSC;
extern const char ClipGeneratorDataRelativePathSC[37];
extern BSFixedString VersionStringSC;
extern BSFixedString ArchetypeSymbolSC;
extern BSFixedString SubgraphSymbolSC;
extern BSFixedString FlavorArchetypeSymbolSC;
extern BSFixedString DefaultArchetypeNameSC;
extern BSFixedString DefaultArchetypePrefixSC;
extern BSFixedString DefaultArchetypeFacePrefixSC;
extern BSFixedString DefaultArchetypeFlavorPrefixSC;
extern BSFixedString DefaultFlavorArchetypeNameSC;

IForEachDynamicIdleInDir::IForEachDynamicIdleInDir() {}

DynamicIdleDataSingletonHelper::FileInfo::FileInfo(const BSFixedString &arFilePath, const char *apFilename) : FilePath(arFilePath),
                                                   Filename(apFilename) {}

bool operator==(const DynamicIdleDataSingletonHelper::FileInfo &apLhs, const DynamicIdleDataSingletonHelper::FileInfo &aRhs) {
    return apLhs.FilePath == aRhs.FilePath;
}

namespace DynamicIdleDataSingleton {

const char *QDynamicIdleDataRelativePath() {
    return ClipGeneratorDataRelativePathSC;
}

void AddFilesToLookup(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arFileA) {
    DynamicIdleDataSingletonHelper::QInstance().AddFilesToLookup(arFileA);
}

const char QReplaceSymbol() {
    return 36;
}

const char QWildcardSymbol() {
    return 42;
}

const BSFixedString &QVersionString() {
    return VersionStringSC;
}

const BSFixedString &QArchetypeString() {
    return ArchetypeSymbolSC;
}

const BSFixedString &QSubgraphString() {
    return SubgraphSymbolSC;
}

const BSFixedString &QFlavorString() {
    return FlavorArchetypeSymbolSC;
}

const BSFixedString &QDefaultArchetype() {
    return DefaultArchetypeNameSC;
}

const BSFixedString &QArchetypePrefix() {
    return DefaultArchetypePrefixSC;
}

const BSFixedString &QFaceArchetypePrefix() {
    return DefaultArchetypeFacePrefixSC;
}

const BSFixedString &QFlavorPrefix() {
    return DefaultArchetypeFlavorPrefixSC;
}

const BSFixedString &QDefaultFlavorArchetypeName() {
    return DefaultFlavorArchetypeNameSC;
}

const BSFixedString &GetDefaultFlavor(const char *apSymbolReplace) {
    if (FlavorArchetypeSymbolSC.QLength() < BSstrlen(apSymbolReplace)) {
        if (apSymbolReplace[FlavorArchetypeSymbolSC.QLength()] == '\\')
            return DefaultArchetypePathDefaultSC;
        return DefaultFlavorArchetypeNameSC;
    }
    return DefaultArchetypePathDefaultSC;
}

bool GetFilePath(const char *apDirectory, TESObjectREFR &arActor, BSStaticStringT<260> &arOutPath) {
    return DynamicIdleDataSingletonHelper::QInstance().GetFilePath(apDirectory, arActor, arOutPath);
}

bool GetWildcardFilePath(const BSFixedString &arDirectory, BSScrapArray<BSFixedString> &arAnimPathListA,
                         const BSStaticStringT<260> &arWildCard, unsigned __int64 aWildcardCharacter) {
    return DynamicIdleDataSingletonHelper::QInstance().GetWildcardFilePath(arDirectory, arAnimPathListA, arWildCard, aWildcardCharacter);
}

}  // namespace DynamicIdleDataSingleton
