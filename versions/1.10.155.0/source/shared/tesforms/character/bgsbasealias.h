#pragma once
#include "bscore/bstarrayalg.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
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
    BGSBaseAlias(TESQuest *apQuest, unsigned int aiID) : AliasName(static_cast<const char *>(0)), pOwningQuest(apQuest), uiAliasID(aiID), uiFlags(0), eFillType(0) {}
    BGSBaseAlias() : AliasName(static_cast<const char *>(0)), pOwningQuest(0), uiAliasID(uiInvalidAliasIDC), uiFlags(0), eFillType(0) {}
    unsigned int QFillType() const { return eFillType; }
    unsigned int QID() const { return uiAliasID; }
    void SetID(TESQuest *, unsigned int);
    TESQuest *QOwningQuest() const { return pOwningQuest; }
    const BSFixedString &QName() const { return AliasName; }
    void SetName(const BSFixedString &aName) { AliasName = aName; }
    bool QReservesForm() const { return uiFlags & 1; }
    bool QOptional() const { return (uiFlags >> 1) & 1; }
    bool QSceneOptional() const { return (uiFlags >> 24) & 1; }
    bool QQuestObject() const { return (uiFlags >> 2) & 1; }
    bool QAllowReuse() const { return (uiFlags >> 3) & 1; }
    bool QAllowDead() const { return (uiFlags >> 4) & 1; }
    bool QAllowDisabled() const { return (uiFlags >> 7) & 1; }
    bool QEssential() const { return (uiFlags >> 6) & 1; }
    bool QProtected() const { return (uiFlags >> 10) & 1; }
    bool QLoadedOnly() const { return (uiFlags >> 5) & 1; }
    bool QStoreName() const { return (uiFlags >> 8) & 1; }
    bool QUsesNames() const { return (uiFlags >> 14) & 1; }
    bool QAllowReserved() const { return (uiFlags >> 9) & 1; }
    bool QAllowDestroyed() const { return (uiFlags >> 12) & 1; }
    bool QFindClosestToPlayer() const { return (uiFlags >> 13) & 1; }
    bool QIsForcedFromAlias() const { return (uiFlags >> 11) & 1; }
    bool QInitiallyDisabled() const { return (uiFlags >> 15) & 1; }
    bool QAllowCleared() const { return (uiFlags >> 16) & 1; }
    bool QClearNameOnRemove() const { return (uiFlags >> 17) & 1; }
    bool QActorsOnly() const { return (uiFlags >> 18) & 1; }
    bool QTransient() const { return (uiFlags >> 19) & 1; }
    bool QExternallyLinked() const { return (uiFlags >> 20) & 1; }
    bool QNoPickPocket() const { return (uiFlags >> 21) & 1; }
    bool QDataAlias() const { return (uiFlags >> 22) & 1; }
    void SetIsForcedFromAlias(bool abVal) {
        if (abVal)
            uiFlags |= 0x800;
        else
            uiFlags &= ~0x800;
    }
    unsigned int QForceToAlias() const {
        unsigned int uialias = uiInvalidAliasIDC;
        AllForceIntoMap.GetAt(this, uialias);
        return uialias;
    }
    void RemoveFromLinkedExternalMap() {
        DetachFromAlias(GetLinkedAlias());
        BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *plinks;
        if (AllLinkedExternalMap.GetAt(this, plinks) && plinks) {
            AllLinkedExternalMap.Remove(this);
            delete plinks;
        }
    }
    void UpdateLinkedAliases() const {
        BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *plinks = 0;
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
            BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *plinks = 0;
            AllLinkedExternalMap.GetAt(apAlias, plinks);
            if (!plinks) {
                plinks = new BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>;
                AllLinkedExternalMap.SetAt(apAlias, plinks);
            }
            AddUnique(*plinks, this);
            UpdateFromExternalAlias();
        }
    }
    void DetachFromAlias(BGSBaseAlias *apAlias) {
        if (apAlias) {
            BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *plinks = 0;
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
    static BSTHashMap<const BGSBaseAlias *, unsigned int, BSTDefaultScatterTable> AllForceIntoMap;
    static BSTHashMap<const BGSBaseAlias *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> AllLinkedExternalMap;
    BSFixedString AliasName;
    TESQuest *pOwningQuest;
    unsigned int uiAliasID;
    unsigned int uiFlags;
    unsigned short eFillType;
};
