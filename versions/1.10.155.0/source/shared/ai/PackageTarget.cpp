#include "shared/ai/packagedefs.h"
#include "shared/ai/packagetarget.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgskeyword.h"

PackageTarget::PackageTarget() {
    eTargType = 2;
    iRefHandle = 0;
    iValue = 0;
}

PackageTarget::~PackageTarget() {
}

PACK_TARG_TYPE PackageTarget::GetTargType() const {
    return static_cast<PACK_TARG_TYPE>(eTargType);
}

TESForm *PackageTarget::GetTargObject() const {
    return eTargType == 1 ? pObject : 0;
}

PACKAGE_OBJECT_TYPE PackageTarget::GetTargObjectType() const {
    return static_cast<PACKAGE_OBJECT_TYPE>(eTargType == 2 ? iRefHandle : 0);
}

unsigned int PackageTarget::GetTargRefAlias() const {
    return eTargType == 4 ? iRefHandle : -1;
}

unsigned int PackageTarget::GetTargRefCollectionAlias() const {
    return eTargType == 8 ? iRefHandle : -1;
}

PACK_INTERRUPT_TARGET PackageTarget::GetTargInterruptData() const {
    return static_cast<PACK_INTERRUPT_TARGET>(eTargType == 5 ? iRefHandle : -1);
}

int PackageTarget::GetTargValue() const {
    return iValue;
}

BGSKeyword *PackageTarget::GetTargLinkedRefKeyword() const {
    return static_cast<BGSKeyword *>(eTargType == 3 ? pObject : 0);
}

BGSKeyword *PackageTarget::GetTargKeyword() const {
    return static_cast<BGSKeyword *>(eTargType == 7 ? pObject : 0);
}

void PackageTarget::SetTargObject(TESForm *apObj) {
    if (eTargType == 1)
        pObject = apObj;
}

void PackageTarget::SetTargObjectType(PACKAGE_OBJECT_TYPE aeType) {
    if (eTargType == 2)
        iRefHandle = aeType;
}

void PackageTarget::SetTargRefAlias(unsigned int auiAliasID) {
    if (eTargType == 4)
        iRefHandle = auiAliasID;
}

void PackageTarget::SetTargRefCollectionAlias(unsigned int auiAliasID, int aiAliasCollectionIndex) {
    if (eTargType == 8) {
        iRefHandle = auiAliasID;
        iValue = aiAliasCollectionIndex;
    }
}

void PackageTarget::SetTargInterruptData(PACK_INTERRUPT_TARGET aeTarg) {
    if (eTargType == 5)
        iRefHandle = aeTarg;
}

void PackageTarget::SetTargValue(int aiValue) {
    iValue = aiValue;
}

void PackageTarget::SetTargLinkedRefKeyword(BGSKeyword *apKeyword) {
    if (eTargType == 3)
        pObject = apKeyword;
}

void PackageTarget::SetTargKeyword(BGSKeyword *apKeyword) {
    if (eTargType == 7)
        pObject = apKeyword;
}
