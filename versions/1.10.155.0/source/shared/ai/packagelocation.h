#pragma once
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/packagedefs.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/sharedenums.h"

class AIWorldLocationContext;
class Actor;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class IAIWorldLocation;
class PackageLocation;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
struct PACK_LOC_FILE;
template <class T, class U> class BSPointerHandle;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <int T, int U> class BSUntypedPointerHandle;

struct PACK_LOC_FILE {
    char eLocType;  // 0x0
    unsigned int iFormID;  // 0x4
    unsigned int iRadius;  // 0x8
    unsigned int uiRefCollectionIndex;  // 0xc
};

class PackageLocation : public IAIWorldLocationHandle {
public:
    PackageLocation(PACK_LOC_FILE * apPLFile);
    PackageLocation();
    virtual ~PackageLocation();
    PACK_LOC_TYPE GetLocType() const;
    void SetLocType(PACK_LOC_TYPE aeLoctype);
    void SetRadius(unsigned int aiRad);
    TESObjectREFR * GetLocReference() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetLocRefHandle() const;
    TESObjectCELL * GetLocCell() const;
    TESForm * GetLocObject() const;
    PACK_INTERRUPT_LOCATION GetLocInterruptData() const;
    unsigned char GetPackageTargetUID() const;
    PACKAGE_OBJECT_TYPE GetLocObjectType() const;
    BGSKeyword * GetLocLinkedRefKeyword() const;
    unsigned int QRefCollectionIndex() const { return uiRefCollectionIndex; }
    void SetLocReference(TESObjectREFR * apRef);
    void SetLocRefHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SetLocCell(TESObjectCELL * apCell);
    void SetLocObject(TESForm * apObj);
    void SetLocObjectType(PACKAGE_OBJECT_TYPE aeType);
    void SetRefAlias(unsigned int auiAliasID);
    void SetRefCollectionAlias(unsigned int auiAliasID, unsigned int auiRefCollectionIndex);
    void SetLocAlias(unsigned int auiAliasID);
    void SetInterruptLoc(PACK_INTERRUPT_LOCATION aeLoc);
    void SetPackageTargetUID(unsigned char auID);
    void SetLocLinkedRefKeyword(BGSKeyword * apKeyword);
    void Copy(const PackageLocation * apCopy, bool abNoneOK = false);
    bool Compare(PackageLocation * apCompare);
    void Save(CHUNK_ID);
    void InitItem(TESForm * apOwner);
    bool IsLocationGeneric();
    bool GetIsValidLocation(TESForm * apForm) const;
    bool IsRadiusNonZero() const { return iRad != 0; }
    TESObjectCELL * GetAsInteriorCell(Actor & arActor) const;
    virtual const IAIWorldLocation * AllocateLocation(AIWorldLocationContext & arContext) const;
    virtual const PackageLocation *GetAsPackageLocation() const { return this; }
    virtual bool IsRefAtLocation(AIWorldLocationContext & arContext, TESObjectREFR * apThatRef) const;
    void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> & aString, TESForm * pparentForm) const;
    TESObjectREFR * GetRunningPackageLocReference(Actor * apActor);
    bool IsRefAtLocationTrigger(Actor * apPackOwner, TESObjectREFR * apRef, bool & abRefInsideTriggerOut);
    bool IsAtLocation(Actor * apActor, unsigned int aiRadius);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    unsigned int GetRadius() const;
    char eLocType;  // 0x8
    unsigned int iRad;  // 0xc
    unsigned int uiRefCollectionIndex;  // 0x10
    union {
        TESForm * pObject;  // 0x18
        PACKAGE_OBJECT_TYPE eObjType;  // 0x18
        unsigned int iRefHandle;  // 0x18
        TESObjectCELL * pCell;  // 0x18
        TESForm * pLocForm;  // 0x18
        unsigned int uiAliasID;  // 0x18
        PACK_INTERRUPT_LOCATION eInterruptLoc;  // 0x18
        unsigned char uiPackDataUID;  // 0x18
    };
};
