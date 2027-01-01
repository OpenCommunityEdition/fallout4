#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"

class PackageList;
class TESForm;
class TESPackage;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

struct PackageDating {
    int iHour;  // 0x0
    int iDay;  // 0x4
    int iMonth;  // 0x8
    int iYear;  // 0xc
};

class PackageList {
public:
    struct IPackageVisitor {
        virtual BSContainer::ForEachResult VisitPackage(TESPackage *) = 0;
    };
    PackageList();
    ~PackageList();
    bool HasPackage(TESPackage * apPack);
    void AddPackage(TESPackage * apPack);
    bool MovePackage(TESPackage * apPack, bool abDown);
    void InsertPackageAt(TESPackage * apPack, TESPackage * apInsertAt, bool abAfter);
    void RemovePackage(TESPackage * apPack);
    void FreePackageList();
    void InitItem(TESForm * apOwner);
    void Copy(PackageList * apPackList);
    static bool GetIsValidPackage(TESPackage * apPackage, BSStringT<char, -1, DynamicMemoryManagementPol> & arcReason, TESForm * apOwner);
    void VisitPackages(PackageList::IPackageVisitor & arVisitor) const;
    bool IsEmpty() const;
    unsigned int GetPackageCount() const;
protected:
    const BSSimpleList<TESPackage *> * GetListOfPackages() const;
    BSSimpleList<TESPackage *> * GetListOfPackages();
private:
    BSSimpleList<TESPackage *> listPackages;  // 0x0
};
