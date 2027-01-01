#pragma once
#include "bssystem/bsfixedstring.h"

class BGSBaseAlias;
class BSTArrayHeapAllocator;
class TESFile;
class TESForm;
class TESQuest;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;

class BGSBaseAlias {
public:
    enum FLAGS {
        ALIAS_RESERVES = 1,
        ALIAS_OPTIONAL,
        ALIAS_QUESTOBJECT = 4,
        ALIAS_ALLOWREUSE = 8,
        ALIAS_ALLOWDEAD = 16,
        ALIAS_LOADEDONLY = 32,
        ALIAS_ESSENTIAL = 64,
        ALIAS_ALLOWDISABLED = 128,
        ALIAS_STORENAME = 256,
        ALIAS_ALLOWRESERVED = 512,
        ALIAS_PROTECTED = 0x400,
        ALIAS_FORCEDFROMALIAS = 0x800,
        ALIAS_ALLOWDESTROYED = 0x1000,
        ALIAS_FINDPLAYERCLOSEST = 0x2000,
        ALIAS_USESNAMES = 0x4000,
        ALIAS_INITIALLYDISABLED = 0x8000,
        ALIAS_ALLOWCLEARED = 0x10000,
        ALIAS_CLEARNAMEONREMOVE = 0x20000,
        ALIAS_ACTORSONLY = 0x40000,
        ALIAS_TRANSIENT = 0x80000,
        ALIAS_EXTERNALLINK = 0x100000,
        ALIAS_NOPICKPOCKET = 0x200000,
        ALIAS_DATAALIAS = 0x400000,
        ALIAS_SCENEOPTIONAL = 0x1000000,
    };
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile *) = 0;
    virtual void InitItem(TESForm *) = 0;
    virtual const BSFixedString & QType() const = 0;
    virtual TESQuest * QExternalQuest() const = 0;
    virtual void ClearExternalQuest() = 0;
    virtual void UpdateFromExternalAlias() const = 0;
    virtual BGSBaseAlias * GetLinkedAlias() const = 0;
    BGSBaseAlias(TESQuest * apQuest, unsigned int aiID, const BSFixedString & aName);
    BGSBaseAlias(TESQuest * apQuest, unsigned int aiID);
    BGSBaseAlias();
    unsigned int QFillType() const;
    unsigned int QID() const;
    void SetID(TESQuest *, unsigned int);
    TESQuest * QOwningQuest() const;
    const BSFixedString & QName() const;
    void SetName(const BSFixedString & aName);
    bool QReservesForm() const;
    bool QOptional() const;
    bool QSceneOptional() const;
    bool QQuestObject() const;
    bool QAllowReuse() const;
    bool QAllowDead() const;
    bool QAllowDisabled() const;
    bool QEssential() const;
    bool QProtected() const;
    bool QLoadedOnly() const;
    bool QStoreName() const;
    bool QUsesNames() const;
    bool QAllowReserved() const;
    bool QAllowDestroyed() const;
    bool QFindClosestToPlayer() const;
    bool QIsForcedFromAlias() const;
    bool QInitiallyDisabled() const;
    bool QAllowCleared() const;
    bool QClearNameOnRemove() const;
    bool QActorsOnly() const;
    bool QTransient() const;
    bool QExternallyLinked() const;
    bool QNoPickPocket() const;
    bool QDataAlias() const;
    void SetIsForcedFromAlias(bool abVal);
    unsigned int QForceToAlias() const;
    void RemoveFromLinkedExternalMap();
    void UpdateLinkedAliases() const;
    void LinkToAlias(BGSBaseAlias * apAlias);
    void DetachFromAlias(BGSBaseAlias * apAlias);
protected:
    bool CheckFlags(unsigned int auiFlags) const;
    void SetFlags(unsigned int auiFlags, bool abVal);
public:
    static const unsigned int uiInvalidAliasIDC;
    static const unsigned int uiPlayerAliasIDC;
    static const unsigned int uiTypeID;
protected:
    static BSTHashMap<const BGSBaseAlias *, unsigned int, BSTDefaultScatterTable> AllForceIntoMap;
    static BSTHashMap<const BGSBaseAlias *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> AllLinkedExternalMap;
    BSFixedString AliasName;  // 0x8
    TESQuest * pOwningQuest;  // 0x10
    unsigned int uiAliasID;  // 0x18
    unsigned int uiFlags;  // 0x1c
    unsigned short eFillType;  // 0x20
};
