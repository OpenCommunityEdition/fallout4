#pragma once
#include "bscore/bsstring.h"

template <class T, int U> class DynamicMemoryManagementPol;
namespace bnet { namespace Entitlements { class Item; }}

namespace BSPlatform {

class BSEntitlement {
public:
    enum Status {
        ACTIVE,
        INACTIVE,
        ALL,
        NONE,
    };
    BSEntitlement(const bnet::Entitlements::Item & arItem);
    BSEntitlement();
    int QEntitlementId() const;
    int QMappingId() const;
    BSPlatform::BSEntitlement::Status QStatus() const;
    const char * QName() const;
    const char * QDescription() const;
    void SetEntitlement(const bnet::Entitlements::Item & arItem);
    void Clear();
private:
    int iEntitlementId;  // 0x0
    int iMappingId;  // 0x4
    BSPlatform::BSEntitlement::Status eStatus;  // 0x8
    BSStringT<char, -1, DynamicMemoryManagementPol> sName;  // 0x10
    BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;  // 0x20
};

}  // namespace BSPlatform
