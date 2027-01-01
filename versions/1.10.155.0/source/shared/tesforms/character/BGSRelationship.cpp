#include "bsmain/setting.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsassociationtype.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/tesnpc.h"

static SettingT<GameSettingCollection> *FavorPointsValue[9];
extern SettingT<GameSettingCollection> *RelationshipValue[9];
extern SettingT<GameSettingCollection> *FavorPointsValue[9];

void BGSRelationship::InitializeData() {
    uiPackedData = 3;
    pNPC1 = 0;
    pNPC2 = 0;
    pAssocType = 0;
}

BGSRelationship::RELATIONSHIP_LEVEL BGSRelationship::GetRelationshipLevel() const {
    return static_cast<RELATIONSHIP_LEVEL>(uiPackedData & 0x7FFFFFFF);
}

void BGSRelationship::SetRelationshipLevel(BGSRelationship::RELATIONSHIP_LEVEL aeLevel) {
    uiPackedData &= ~0x7FFFFFFF;
    uiPackedData |= aeLevel;
    AddChange(2);
}

bool BGSRelationship::GetSecret() const {
    return uiPackedData >> 31 != 0;
}

void BGSRelationship::SetSecret(bool abVal) {
    if (abVal)
        uiPackedData |= 0x80000000;
    else
        uiPackedData &= ~0x80000000;
    AddChange(2);
}

const char *BGSRelationship::GetParentAssociationLabel() const {
    if (pNPC1 && pAssocType)
        return pAssocType->GetAssociationLabel(BGSAssociationType::PARENT, pNPC1->GetSex());
    return 0;
}

const char *BGSRelationship::GetChildAssociationLabel() const {
    if (pNPC2 && pAssocType)
        return pAssocType->GetAssociationLabel(BGSAssociationType::CHILD, pNPC2->GetSex());
    return 0;
}

unsigned __int64 BGSRelationship::GetRelationshipKey(const TESNPC *apNPC1, const TESNPC *apNPC2) {
    return GetRelationshipKey(apNPC1->GetFormID(), apNPC2->GetFormID());
}

BGSRelationship::RELATIONSHIP_LEVEL BGSRelationship::NumericValueToRelationship(int aiLevel) {
    bool bfound = false;
    RELATIONSHIP_LEVEL eretVal = ACQUAINTANCE;
    int *current = iNumericValueForRelationShip;
    unsigned int uiindex = 0;
    do {
        if (bfound)
            break;
        if (*current == aiLevel) {
            eretVal = static_cast<RELATIONSHIP_LEVEL>(uiindex);
            bfound = true;
        }
        ++uiindex;
        ++current;
    } while (uiindex < 9);
    return eretVal;
}

BGSRelationship::RELATIONSHIP_LEVEL BGSRelationship::GetRelationshipLevel(const TESNPC *apNPC1, const TESNPC *apNPC2) {
    const BGSRelationship *prelation = GetRelationship(apNPC1, apNPC2);
    if (prelation)
        return static_cast<RELATIONSHIP_LEVEL>(prelation->uiPackedData & 0x7FFFFFFF);
    return ACQUAINTANCE;
}

int BGSRelationship::GetRelationshipValue(BGSRelationship::RELATIONSHIP_LEVEL aeLevel) {
    return RelationshipValue[aeLevel]->UInt();
}

int BGSRelationship::GetRelationshipFavorPointsValue(const TESNPC *apNPC1, const TESNPC *apNPC2) {
    SettingT<GameSettingCollection> *pfavorSetting = FavorPointsValue[4];
    int ivalue = pfavorSetting ? pfavorSetting->Int() : 0;
    const BGSRelationship *prelation = GetRelationship(apNPC1, apNPC2);
    if (prelation) {
        SettingT<GameSettingCollection> *entry = FavorPointsValue[prelation->uiPackedData & 0x7FFFFFFF];
        return entry ? entry->Int() : 0;
    }
    return ivalue;
}

int BGSRelationship::GetFavorPointsValue(BGSRelationship::RELATIONSHIP_LEVEL aeLevel) {
    if (FavorPointsValue[aeLevel])
        return FavorPointsValue[aeLevel]->UInt();
    return 0;
}
