#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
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
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    bool IsPlayable();
    void SetPlayable(bool abVal);
    TESModelTri *QMorph(BGSHeadPart::MorphIndex aeIndex) { return &MorphsA[aeIndex]; }
    const TESModelTri *QMorph(BGSHeadPart::MorphIndex aeIndex) const { return &MorphsA[aeIndex]; }
    void SetMorph(BGSHeadPart::MorphIndex, const char *);
    const char *GetChargenModel() { return ChargenModel.GetModel(); }
    BGSTextureSet *QTextureSet() const { return pTextureSet; }
    void SetTextureSet(BGSTextureSet *apTextureSet) { pTextureSet = apTextureSet; }
    BGSColorForm *QColorForm() const { return pColorForm; }
    void SetColorForm(BGSColorForm *apColorForm) { pColorForm = apColorForm; }
    BGSListForm *QValidRaceList() const;
    void SetValidRaceList(BGSListForm *apValidRaces) { pValidRaces = apValidRaces; }
    bool GetIsValidForRace(TESRace *apRace) const;
    BGSHeadPart::HeadPartType QHeadPartType() const { return eType; }
    static bool GetMustHeadPartBeUnique(BGSHeadPart::HeadPartType aeType);
    static BGSHeadPart::HeadPartType GetUniqueHeadPartTypeAtIndex(unsigned int auiIndex);
    static const char *QHeadPartTypeName(BGSHeadPart::HeadPartType aeType);
    BGSHeadPart::HeadPartType QType() const { return eType; }
    bool QCanBeMale() const { return (~(static_cast<unsigned int>(cFlags) >> 2) & 1) != 0; }
    bool QCanBeFemale() const { return (~(static_cast<unsigned int>(cFlags) >> 1) & 1) != 0; }
    void SetCanBeMale(bool);
    void SetCanBeFemale(bool);
    bool GetIsValidForSex(SEX aeSex) { return aeSex == SEX_MALE ? ((cFlags & 0x4) ? false : true) : ((cFlags & 0x2) ? false : true); }
    bool QIsExtraPart() const { return (cFlags & 8u) >> 3; }
    void SetIsExtraPart(bool);
    bool QUseSolidTint() const { return (cFlags & 0x10u) >> 4; }
    void SetUseSolidTint(bool);
    bool QUseBodyTexture() const { return (cFlags & 0x20u) >> 5; }
    void SetUseBodyTexture(bool);
    const TESCondition &QChargenConditions() const { return ChargenConditions; }
    bool IsHeadPartInList(BGSHeadPart *apPart) const {
        return Find(ExtraParts, apPart) != 0xFFFFFFFF;
    }
#ifndef BETAVERSION
    virtual unsigned int GetFormEditorIDLength() const { return cFormEditorID.QLength(); }
    virtual const char *GetFormEditorID() const {
        if (cFormEditorID.QString())
            return cFormEditorID.QString();
        return "";
    }
    virtual bool SetFormEditorID(const char *apEditorID) {
        cFormEditorID << apEditorID;
        return true;
    }
    const BSFixedString &QFormEditorIDFixedString() const { return cFormEditorID; }
#endif
protected:
    void CopyExtraPartsTo(BSTArray<BGSHeadPart *, BSTArrayHeapAllocator> &arExtraParts);
public:
    template <class Functor>
    void ForEachExtraHeadPart(const Functor &t) { ExtraParts.ForEach(t); }
public:
    static const unsigned int uiTypeID = HDPT_ID;
protected:
    char cFlags;
    BGSHeadPart::HeadPartType eType;
    BSTArray<BGSHeadPart *, BSTArrayHeapAllocator> ExtraParts;
    BGSTextureSet *pTextureSet;
    TESModel ChargenModel;
    TESModelTri MorphsA[3];
    BGSColorForm *pColorForm;
    BGSListForm *pValidRaces;
    TESCondition ChargenConditions;
#ifndef BETAVERSION
    BSFixedString cFormEditorID;
#endif
};
