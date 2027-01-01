#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/tesmodeltri.h"
#include "shared/tesforms/character/tesnpcdef.h"

class BGSColorForm;
class BGSHeadPart;
class BGSListForm;
class BGSTextureSet;
class BSTArrayHeapAllocator;
class TESFile;
class TESRace;
template <class T> class BSScrapArray;

class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap {
public:
    enum HeadPartType {
        HeadPartMisc,
        HeadPartFace,
        HeadPartEyes,
        HeadPartHair,
        HeadPartFacialHair,
        HeadPartScar,
        HeadPartEyebrows,
        HeadPartMeatcaps,
        HeadPartTeeth,
        HeadPartHeadRear,
        HeadPartCount,
    };
    enum MorphIndex {
        RaceMorph,
        DefaultMorph,
        ChargenMorph,
        MorphCount,
    };
    typedef BSTArray<BGSHeadPart *, BSTArrayHeapAllocator> HeadPartArray;
    typedef BSScrapArray<BGSHeadPart *> ScrapHeadPartArray;
    BGSHeadPart();
    virtual ~BGSHeadPart();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    bool IsPlayable();
    void SetPlayable(bool abVal);
    TESModelTri * QMorph(BGSHeadPart::MorphIndex aeIndex);
    const TESModelTri * QMorph(BGSHeadPart::MorphIndex aeIndex) const;
    void SetMorph(BGSHeadPart::MorphIndex, const char *);
    const char * GetChargenModel();
    BGSTextureSet * QTextureSet() const;
    void SetTextureSet(BGSTextureSet * apTextureSet);
    BGSColorForm * QColorForm() const;
    void SetColorForm(BGSColorForm * apColorForm);
    BGSListForm * QValidRaceList() const;
    void SetValidRaceList(BGSListForm * apValidRaces);
    bool GetIsValidForRace(TESRace * apRace) const;
    BGSHeadPart::HeadPartType QHeadPartType() const;
    static bool GetMustHeadPartBeUnique(BGSHeadPart::HeadPartType aeType);
    static BGSHeadPart::HeadPartType GetUniqueHeadPartTypeAtIndex(unsigned int auiIndex);
    static const char * QHeadPartTypeName(BGSHeadPart::HeadPartType aeType);
    BGSHeadPart::HeadPartType QType() const;
    bool QCanBeMale() const;
    bool QCanBeFemale() const;
    void SetCanBeMale(bool);
    void SetCanBeFemale(bool);
    bool GetIsValidForSex(SEX aeSex);
    bool QIsExtraPart() const;
    void SetIsExtraPart(bool);
    bool QUseSolidTint() const;
    void SetUseSolidTint(bool);
    bool QUseBodyTexture() const;
    void SetUseBodyTexture(bool);
    const TESCondition & QChargenConditions() const;
    bool IsHeadPartInList(BGSHeadPart * apPart) const;
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char * GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *);
    const BSFixedString & QFormEditorIDFixedString() const;
protected:
    void CopyExtraPartsTo(BSTArray<BGSHeadPart *, BSTArrayHeapAllocator> & arExtraParts);
public:
    static const unsigned int uiTypeID;
protected:
    char cFlags;  // 0x70
    BGSHeadPart::HeadPartType eType;  // 0x74
    BSTArray<BGSHeadPart *, BSTArrayHeapAllocator> ExtraParts;  // 0x78
    BGSTextureSet * pTextureSet;  // 0x90
    TESModel ChargenModel;  // 0x98
    TESModelTri MorphsA[3];  // 0xc8
    BGSColorForm * pColorForm;  // 0x158
    BGSListForm * pValidRaces;  // 0x160
    TESCondition ChargenConditions;  // 0x168
    BSFixedString cFormEditorID;  // 0x170
};
