#include "bscore/bssimplelist.h"
#include "shared/ai/package.h"
#include "shared/ai/packagelist.h"

BSSimpleList<TESPackage *> *PackageList::GetListOfPackages() {
    return &listPackages;
}
