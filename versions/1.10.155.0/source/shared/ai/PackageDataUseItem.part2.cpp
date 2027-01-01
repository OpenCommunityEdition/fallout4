#include "f4_common.h"


// @f4 0x140723c30
// TESUseItemPackageData::~TESUseItemPackageData   packagedatauseitem.cpp:35
namespace f4m_140723c40 {
// An object a package data owns and deletes through its virtual destructor.  src: reasoned
class PackageDataOwnedObject {
public:
    virtual ~PackageDataOwnedObject();
};

// src: RTTI (TESPackageData)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (TESUseItemPackageData)
class TESUseItemPackageData : public TESPackageData {
public:
    virtual ~TESUseItemPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESUseItemPackageData vtable, then the TESPackageData base's)
TESUseItemPackageData::~TESUseItemPackageData()
{
    delete owned;
}
}   // namespace f4m_140723c40
