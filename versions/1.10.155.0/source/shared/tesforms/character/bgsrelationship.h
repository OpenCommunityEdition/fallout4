#pragma once
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "shared/formcomponents/tesform.h"

class BGSAssociationType;
class BGSLoadFormBuffer;
class BGSRelationship;
class BGSSaveFormBuffer;
class TESFile;
class TESNPC;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;

class BGSRelationship : public TESForm {
public:
    enum RELATIONSHIP_LEVEL {
        LOVER,
        ALLY,
        CONFIDANT,
        FRIEND,
        ACQUAINTANCE,
        RIVAL,
        FOE,
        ENEMY,
        ARCHNEMESIS,
        RELATIONSHIP_COUNT,
    };
    BGSRelationship(TESNPC *apParentNPC);
    BGSRelationship();
    virtual ~BGSRelationship();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    static BGSRelationship::RELATIONSHIP_LEVEL GetRelationshipLevel(const TESNPC *apNPC1, const TESNPC *apNPC2);
    BGSRelationship::RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static BGSRelationship *SetRelationshipLevel(TESNPC *apNPC1, TESNPC *apNPC2, BGSRelationship::RELATIONSHIP_LEVEL aeLevel);
    void SetRelationshipLevel(BGSRelationship::RELATIONSHIP_LEVEL aeLevel);
    bool GetSecret() const;
    void SetSecret(bool abVal);
    const char *GetParentAssociationLabel() const;
    const char *GetChildAssociationLabel() const;
    bool GetFamilyRelationship() const;
    bool IsNPCParent(TESNPC *apNpc) const { return pNPC1 == apNpc; }
    bool IsNPCChild(TESNPC *) const;
    TESNPC *QNPC2() const { return pNPC2; }
    TESNPC *QNPC1() const;
    const BGSAssociationType *QAssociationType() const { return pAssocType; }
    static BGSRelationship::RELATIONSHIP_LEVEL NumericValueToRelationship(int aiLevel);
    static int GetRelationshipLevelValue(const TESNPC *apNPC1, const TESNPC *apNPC2);
    static int GetRelationshipFavorPointsValue(const TESNPC *apNPC1, const TESNPC *apNPC2);
    static int GetRelationshipValue(BGSRelationship::RELATIONSHIP_LEVEL aeLevel);
    static int GetFavorPointsValue(BGSRelationship::RELATIONSHIP_LEVEL aeLevel);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    static const BGSRelationship *GetRelationship(const TESNPC *apNPC1, const TESNPC *apNPC2);
    static unsigned __int64 GetRelationshipKey(unsigned int apNPC1, unsigned int apNPC2) {
        if (apNPC1 < apNPC2)
            BSSwap(apNPC1, apNPC2);
        return (static_cast<unsigned __int64>(apNPC1) << 32) | apNPC2;
    }
    static unsigned __int64 GetRelationshipKey(const TESNPC *apNPC1, const TESNPC *apNPC2);
    static void ClearRelationshipMap() { RelationshipMap.Clear(false); }
    static const char *pRelationshipText[9];
    static int iNumericValueForRelationShip[9];
protected:
    static BSTHashMap<unsigned __int64, BGSRelationship *, BSTDefaultScatterTable> RelationshipMap;
    TESNPC *pNPC1;
    TESNPC *pNPC2;
    BGSAssociationType *pAssocType;
    unsigned int uiPackedData;
};
