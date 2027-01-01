#include "bsmain/setting.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsassociationtype.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/tesnpc.h"

extern SettingT<GameSettingCollection> *RelationshipValue[9];
extern SettingT<GameSettingCollection> *FavorPointsValue[9];

void BGSRelationship::InitializeData() {
    uiPackedData = 3;
    pNPC1 = 0;
    pNPC2 = 0;
    pAssocType = 0;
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

int BGSRelationship::GetRelationshipValue(BGSRelationship::RELATIONSHIP_LEVEL aeLevel) {
    return RelationshipValue[aeLevel]->UInt();
}

int BGSRelationship::GetFavorPointsValue(BGSRelationship::RELATIONSHIP_LEVEL aeLevel) {
    if (FavorPointsValue[aeLevel])
        return FavorPointsValue[aeLevel]->UInt();
    return 0;
}
