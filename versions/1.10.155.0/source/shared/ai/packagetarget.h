#pragma once
#include "shared/ai/packagedefs.h"
#include "shared/sharedenums.h"

class AITargetContext;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class PackageTarget;
class TESForm;
class TESObjectREFR;
struct PACK_TARG_FILE;
struct PACK_TARG_FILE_ALT;
template <class T, class U> class BSPointerHandle;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <int T, int U> class BSUntypedPointerHandle;

struct PACK_TARG_FILE {
    unsigned char eTargType;  // 0x0
    unsigned int iFormID;  // 0x4
    int iValue;  // 0x8
    float fPadding;  // 0xc
};

struct PACK_TARG_FILE_ALT {
    unsigned char eTargType;  // 0x0
    unsigned int iFormID;  // 0x4
    int iValue;  // 0x8
};

class PackageTarget {
public:
    PackageTarget(PACK_TARG_FILE_ALT * apPTFile);
    PackageTarget(PACK_TARG_FILE * apPTFile);
    PackageTarget();
    ~PackageTarget();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRef(AITargetContext & arContext) const;
    PACK_TARG_TYPE GetTargType() const;
    TESForm * GetTargObject() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
    unsigned int GetTargRefAlias() const;
    unsigned int GetTargRefCollectionAlias() const;
    PACK_INTERRUPT_TARGET GetTargInterruptData() const;
    int GetTargValue() const;
    BGSKeyword * GetTargLinkedRefKeyword() const;
    BGSKeyword * GetTargKeyword() const;
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > apRef);
    void SetTargReference(TESObjectREFR * apRef);
    void SetTargObject(TESForm * apObj);
    void SetTargObjectType(PACKAGE_OBJECT_TYPE aeType);
    void SetTargRefAlias(unsigned int auiAliasID);
    void SetTargRefCollectionAlias(unsigned int auiAliasID, int aiAliasCollectionIndex);
    void SetTargInterruptData(PACK_INTERRUPT_TARGET aeTarg);
    void SetTargValue(int aiValue);
    void SetTargLinkedRefKeyword(BGSKeyword * apKeyword);
    void SetTargKeyword(BGSKeyword * apKeyword);
    void Copy(PackageTarget * apCopy);
    bool Compare(PackageTarget * apCompare);
    void InitItem(TESForm * apOwner);
    void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> & aString, TESForm * apParentForm) const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargReference() const;
    unsigned char eTargType;  // 0x0
    union {
        unsigned int iRefHandle;  // 0x8
        TESForm * pObject;  // 0x8
        TESForm * pRefOrObj;  // 0x8
        PACKAGE_OBJECT_TYPE eObjType;  // 0x8
        unsigned int uiAliasID;  // 0x8
        PACK_INTERRUPT_TARGET eInterruptTarg;  // 0x8
    };
    int iValue;  // 0x10
};
