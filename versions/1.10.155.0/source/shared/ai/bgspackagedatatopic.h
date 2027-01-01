#pragma once
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/tesforms/character/bgstopicsubtypeunion.h"

class BGSPackageDataValidationContext;
class BSFixedString;
class IPackageData;
class TESFile;
class TESForm;
class TESObjectREFR;
class TESTopicInfo;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class BGSPackageDataTopic : public BGSNamedPackageData<IPackageData> {
public:
    virtual void Copy(const IPackageData * apSource);
    virtual bool Compare(const IPackageData * apCompare) const;
    const BGSTopicSubtypeUnion &QData() const { return Data; }
    virtual bool Validate(BGSPackageDataValidationContext &) const;
    TESTopicInfo * GetTopicInfo(TESObjectREFR * apSpeaker, TESObjectREFR * apTalkTarget, bool & arbDispositionFailureOut) const;
    virtual void InitItem(TESForm * apOwner);
    virtual void Load(TESFile * apFile);
    virtual const BSFixedString &QType() const { return Type; }
    static const BSFixedString &QTypeS() { return Type; }
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &, TESForm *) const;
    static void InitSDM();
protected:
    static BSFixedString Type;
    BGSTopicSubtypeUnion Data;  // 0x10
};
