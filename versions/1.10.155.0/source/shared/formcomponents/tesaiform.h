#pragma once
#include "shared/ai/packagelist.h"
#include "shared/formcomponents/baseformcomponent.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESAIForm;
class TESForm;
class TESPackage;
struct AIDATA;

enum ACTOR_MORALITY {
    ACTOR_MORALITY_ANY_CRIME,
    ACTOR_MORALITY_VIOLENCE_AGAINST_ENEMY,
    ACTOR_MORALITY_PROPERTY_CRIME_ONLY,
    ACTOR_MORALITY_NO_CRIME,
    ACTOR_MORALITY_COUNT,
};

enum ACTOR_AGGRO_RADIUS {
    ACTOR_AGGRO_RADIUS_WARN,
    ACTOR_AGGRO_RADIUS_WARN_AND_ATTACK,
    ACTOR_AGGRO_RADIUS_ATTACK,
    ACTOR_AGGRO_RADIUS_COUNT,
};

struct AIDATA {
    unsigned char cAggression;  // 0x0
    unsigned char cConfidence;  // 0x1
    unsigned char cEnergy;  // 0x2
    unsigned char cMorality;  // 0x3
    unsigned char cUnused;  // 0x4
    unsigned char cAssistance;  // 0x5
    bool bAggroRadius;  // 0x6
    unsigned int uiAggroRadius[3];  // 0x8
    bool bNoSlowApproach;  // 0x14
};

struct AIDATA_GAME {
    unsigned int cAggression : 2;  // 0x0
    unsigned int cConfidence : 3;  // 0x0
    unsigned int cEnergy : 8;  // 0x0
    unsigned int cMorality : 2;  // 0x0
    unsigned int cUnused : 3;  // 0x0
    unsigned int cAssistance : 2;  // 0x0
    unsigned int bAggroRadius : 1;  // 0x0
    unsigned short uiAggroRadius[3];  // 0x4
    unsigned int bNoSlowApproach : 1;  // 0xc
};

struct OLD_AIDATA {
    void CopyTo(AIDATA & arNewData);
    unsigned char cAggression;  // 0x0
    unsigned char cConfidence;  // 0x1
    unsigned char cEnergy;  // 0x2
    unsigned char cMorality;  // 0x3
    unsigned char cUnused;  // 0x4
    unsigned char cAssistance;  // 0x5
    bool bAggroRadius;  // 0x6
    unsigned int uiAggroRadius[3];  // 0x8
};

class TESAIForm : public BaseFormComponent {
public:
    TESAIForm();
    virtual ~TESAIForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    virtual void InitComponent(TESForm * apOwner);
    void CopyAIData(TESAIForm * apAIForm);
    void CopyAIPackageList(TESAIForm * apAIForm);
    unsigned char GetAggression() const;
    void SetAggression(unsigned char acAggression, bool abAddChange);
    unsigned char GetAssistance() const;
    void SetAssistance(unsigned char acAssistance);
    static float GetConfidenceLevel(float acConfidence);
    static float GetConfidenceLevel(unsigned char acConfidence);
    float GetConfidenceLevel() const;
    unsigned char GetConfidence() const;
    void SetConfidence(unsigned char acConfidence, bool abAddChange);
    unsigned char GetEnergy() const;
    void SetEnergy(unsigned char acEnergy, bool abAddChange);
    unsigned char QMorality() const;
    void SetMorality(unsigned char acMorality, bool abAddChange);
    void SetAIData(AIDATA * pAIData);
    bool HasAnAggroRadius() const;
    void SetHasAggroRadius(bool abAggro);
    bool GetNoSlowApproachAggroRadius() const;
    void SetNoSlowApproachAggroRadius(bool abSlow);
    unsigned int GetAggroRadius(unsigned int auiType) const;
    void SetAggroRadius(unsigned int auiType, unsigned int auiRadius);
    bool HasPackage(TESPackage * apPack);
    void AddPackage(TESPackage * apPack);
    bool MovePackage(TESPackage * apPack, bool abDown);
    void InsertPackageAt(TESPackage * apPack, TESPackage * apInsertAt, bool abAfter);
    void DeletePackage(TESPackage * apPack);
    void AddFormChange(int aiChangeFlags);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    const PackageList & QPackageList() const;
protected:
    PackageList * GetPackageList();
public:
    static const unsigned int uiComponentType;
private:
    AIDATA_GAME AIData;  // 0x8
    PackageList AIPackList;  // 0x18
};
