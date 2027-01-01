#pragma once
#include "shared/sharedenums.h"

class BGSLoadFormBuffer;
class BGSPackageDataValidationContext;
class BGSSaveFormBuffer;
class BSFixedString;
class IPackageData;
class IPackageDataTypeCheck;
class TESFile;
class TESForm;
class TESObjectREFR;
template <class T, class U> class BGSPackageDataTypeCheck;
template <class T, class U> class BSPointerHandle;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <int T, int U> class BSUntypedPointerHandle;

class IPackageData {
public:
    virtual ~IPackageData();
    virtual void InitItem(TESForm *) = 0;
    virtual void Load(TESFile *) = 0;
    virtual void Copy(const IPackageData *) = 0;
    virtual bool Compare(const IPackageData *) const = 0;
    virtual bool Validate(BGSPackageDataValidationContext &) const = 0;
    virtual void RemapInterruptData(PACK_INTERRUPT_TARGET, PACK_INTERRUPT_LOCATION, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &, TESForm *) const = 0;
    virtual const BSFixedString & QType() const = 0;
    virtual bool QIsCurrLoc() const;
    IPackageData();
};

class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck();
    virtual const BSFixedString & GetTypeName() const = 0;
    virtual const BSFixedString & GetDefaultTypeName() const = 0;
    IPackageDataTypeCheck();
};

struct BGSProcedureParamInfo {
    const char * pParamName;  // 0x0
    const IPackageDataTypeCheck * pTypeCheck;  // 0x8
    bool bRequired;  // 0x10
};

template <class T, class U>
class BGSPackageDataTypeCheck : public IPackageDataTypeCheck {
public:
    virtual const BSFixedString & GetTypeName() const;
    virtual const BSFixedString & GetDefaultTypeName() const;
    static const BGSPackageDataTypeCheck<T, U> * QInstanceS();
};
