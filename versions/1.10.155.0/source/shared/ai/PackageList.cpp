#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "shared/ai/package.h"
#include "shared/ai/packagelist.h"

PackageList::PackageList() {
}

PackageList::~PackageList() {
    FreePackageList();
}

void PackageList::RemovePackage(TESPackage *apPack) {
    listPackages.Remove(*reinterpret_cast<TESPackage *const *>(&apPack), 0, 0);
}

BSSimpleList<TESPackage *> *PackageList::GetListOfPackages() {
    return &listPackages;
}

void PackageList::Copy(PackageList *apPackList) {
    FreePackageList();
    if (apPackList->listPackages.GetNext() || apPackList->listPackages.GetItem()) {
        do {
            AddPackage(apPackList->listPackages.GetItem());
            apPackList = reinterpret_cast<PackageList *>(apPackList->listPackages.GetNext());
        } while (apPackList);
    }
}

void PackageList::VisitPackages(PackageList::IPackageVisitor &arVisitor) const {
    const PackageList *node = this;
    TESPackage *ppack;
    do {
        if (!node || !(ppack = node->listPackages.GetItem()))
            return;
        node = reinterpret_cast<const PackageList *>(node->listPackages.GetNext());
    } while (arVisitor.VisitPackage(ppack) == BSContainer::Continue);
}
