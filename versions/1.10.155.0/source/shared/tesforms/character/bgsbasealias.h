#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"

class BGSBaseAlias;
class TESFile;
class TESForm;
class TESQuest;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSTArray;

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
    virtual ~BGSBaseAlias() {}
    virtual bool Load(TESFile *) = 0;
    virtual void InitItem(TESForm *) = 0;
    virtual const BSFixedString &QType() const = 0;
    virtual TESQuest *QExternalQuest() const = 0;
    virtual void ClearExternalQuest() = 0;
    virtual void UpdateFromExternalAlias() const = 0;
    virtual BGSBaseAlias *GetLinkedAlias() const = 0;
    BGSBaseAlias(TESQuest *apQuest, unsigned int aiID, const BSFixedString &aName)
        : AliasName(aName), pOwningQuest(apQuest), uiAliasID(aiID), uiFlags(0), eFillType(0) {}
    BGSBaseAlias(TESQuest *apQuest, unsigned int aiID)
        : AliasName(static_cast<const char *>(0)), pOwningQuest(apQuest), uiAliasID(aiID), uiFlags(0), eFillType(0) {}
    BGSBaseAlias() : AliasName(static_cast<const char *>(0)), pOwningQuest(0), uiAliasID(uiInvalidAliasIDC), uiFlags(0), eFillType(0) {}
    unsigned int QFillType() const { return eFillType; }
    unsigned int QID() const { return uiAliasID; }
    void SetID(TESQuest *, unsigned int);
    TESQuest *QOwningQuest() const { return pOwningQuest; }
    const BSFixedString &QName() const { return AliasName; }
    void SetName(const BSFixedString &aName) { AliasName = aName; }
    bool QReservesForm() const { return uiFlags & ALIAS_RESERVES; }
    bool QOptional() const { return (uiFlags & ALIAS_OPTIONAL) != 0; }
    bool QSceneOptional() const { return (uiFlags & ALIAS_SCENEOPTIONAL) != 0; }
    bool QQuestObject() const { return (uiFlags & ALIAS_QUESTOBJECT) != 0; }
    bool QAllowReuse() const { return (uiFlags & ALIAS_ALLOWREUSE) != 0; }
    bool QAllowDead() const { return (uiFlags & ALIAS_ALLOWDEAD) != 0; }
    bool QAllowDisabled() const { return (uiFlags & ALIAS_ALLOWDISABLED) != 0; }
    bool QEssential() const { return (uiFlags & ALIAS_ESSENTIAL) != 0; }
    bool QProtected() const { return (uiFlags & ALIAS_PROTECTED) != 0; }
    bool QLoadedOnly() const { return (uiFlags & ALIAS_LOADEDONLY) != 0; }
    bool QStoreName() const { return (uiFlags & ALIAS_STORENAME) != 0; }
    bool QUsesNames() const { return (uiFlags & ALIAS_USESNAMES) != 0; }
    bool QAllowReserved() const { return (uiFlags & ALIAS_ALLOWRESERVED) != 0; }
    bool QAllowDestroyed() const { return (uiFlags & ALIAS_ALLOWDESTROYED) != 0; }
    bool QFindClosestToPlayer() const { return (uiFlags & ALIAS_FINDPLAYERCLOSEST) != 0; }
    bool QIsForcedFromAlias() const { return (uiFlags & ALIAS_FORCEDFROMALIAS) != 0; }
    bool QInitiallyDisabled() const { return (uiFlags & ALIAS_INITIALLYDISABLED) != 0; }
    bool QAllowCleared() const { return (uiFlags & ALIAS_ALLOWCLEARED) != 0; }
    bool QClearNameOnRemove() const { return (uiFlags & ALIAS_CLEARNAMEONREMOVE) != 0; }
    bool QActorsOnly() const { return (uiFlags & ALIAS_ACTORSONLY) != 0; }
    bool QTransient() const { return (uiFlags & ALIAS_TRANSIENT) != 0; }
    bool QExternallyLinked() const { return (uiFlags & ALIAS_EXTERNALLINK) != 0; }
    bool QNoPickPocket() const { return (uiFlags & ALIAS_NOPICKPOCKET) != 0; }
    bool QDataAlias() const { return (uiFlags & ALIAS_DATAALIAS) != 0; }
    void SetIsForcedFromAlias(bool abVal) {
        if (abVal)
            uiFlags |= ALIAS_FORCEDFROMALIAS;
        else
            uiFlags &= ~ALIAS_FORCEDFROMALIAS;
    }
    unsigned int QForceToAlias() const {
        unsigned int uialias = uiInvalidAliasIDC;
        AllForceIntoMap.GetAt(this, uialias);
        return uialias;
    }
    void RemoveFromLinkedExternalMap() {
        DetachFromAlias(GetLinkedAlias());
        BSTArray<BGSBaseAlias *> *plinks;
        if (AllLinkedExternalMap.GetAt(this, plinks) && plinks) {
            AllLinkedExternalMap.Remove(this);
            delete plinks;
        }
    }
    void UpdateLinkedAliases() const {
        BSTArray<BGSBaseAlias *> *plinks = 0;
        AllLinkedExternalMap.GetAt(this, plinks);
        if (plinks) {
            plinks->ForEach([](BGSBaseAlias *apAlias) -> BSContainer::ForEachResult {
                if (apAlias)
                    apAlias->UpdateFromExternalAlias();
                return BSContainer::Continue;
            });
        }
    }
    void LinkToAlias(BGSBaseAlias *apAlias) {
        if (apAlias) {
            BSTArray<BGSBaseAlias *> *plinks = 0;
            AllLinkedExternalMap.GetAt(apAlias, plinks);
            if (!plinks) {
                plinks = new BSTArray<BGSBaseAlias *>;
                AllLinkedExternalMap.SetAt(apAlias, plinks);
            }
            AddUnique(*plinks, this);
            UpdateFromExternalAlias();
        }
    }
    void DetachFromAlias(BGSBaseAlias *apAlias) {
        if (apAlias) {
            BSTArray<BGSBaseAlias *> *plinks = 0;
            AllLinkedExternalMap.GetAt(apAlias, plinks);
            if (plinks) {
                RemoveFirstEqual(*plinks, this);
                if (plinks->QEmpty()) {
                    AllLinkedExternalMap.Remove(apAlias);
                    delete plinks;
                }
            }
        }
    }
protected:
    bool CheckFlags(unsigned int auiFlags) const { return (uiFlags & auiFlags) != 0; }
    void SetFlags(unsigned int auiFlags, bool abVal) {
        if (abVal)
            uiFlags |= auiFlags;
        else
            uiFlags &= ~auiFlags;
    }
public:
    static const unsigned int uiInvalidAliasIDC = 0xFFFFFFFF;
    static const unsigned int uiPlayerAliasIDC = 0xFFFFFFFE;
    static const unsigned int uiTypeID = 160;
protected:
    static BSTHashMap<const BGSBaseAlias *, unsigned int> AllForceIntoMap;
    static BSTHashMap<const BGSBaseAlias *, BSTArray<BGSBaseAlias *> *> AllLinkedExternalMap;
    BSFixedString AliasName;
    TESQuest *pOwningQuest;
    unsigned int uiAliasID;
    unsigned int uiFlags;
    unsigned short eFillType;
};
