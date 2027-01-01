#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/iaitarget.h"
#ifdef BETAVERSION
class Actor;
class IDebugText;
#endif

class AITargetContext;
class AIWorldLocationContext;
class BGSLoadFormBuffer;
class BGSPackageDataObjectList;
class BGSPackageDataValidationContext;
class BGSSaveFormBuffer;
class BSFixedString;
class BSTArrayHeapAllocator;
class IAITarget;
class IAIWorldLocation;
class IPackageData;
class ObjectListItem;
class ObjectListIterInterface;
class TESBoundObject;
class TESFile;
class TESForm;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSTArrayConstIterator;
template <class T> class BSTArrayIterator;
template <int T, int U> class BSUntypedPointerHandle;

class ObjectListItem : public IAITarget {
public:
    enum TYPE {
        TYPE_NONE = -1,
        TYPE_ALREADY_HELD,
        TYPE_NOOWNED_GROUND,
        TYPE_NOOWNED_CONTAINER,
        TYPE_OWNED_GROUND,
        TYPE_OWNED_NPC_UNWORN,
        TYPE_OWNED_NPC_WORN,
        TYPE_COUNT,
    };
    virtual void Save() {}
    virtual ~ObjectListItem();
    virtual const IAIWorldLocation * AllocateLocation(AIWorldLocationContext & arContext) const;
    virtual bool IsRefAtLocation(AIWorldLocationContext & arContext, TESObjectREFR * apThatRef) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRefOrContainer(AITargetContext &) const;
    virtual TESBoundObject * GetObjectA(AITargetContext & arContext) const;
    virtual unsigned int GetAcquireType() const;
    virtual bool IsValidTarget(AITargetContext & arTargContext, const TESObjectREFR & apRef) const;
    virtual bool GetHasFurtherTargets() const;
    virtual void AdvanceToNextTarget();
    virtual int GetCount() const;
    virtual void InitItem(TESForm *) {}
    virtual void Load(TESFile *) {}
    virtual void Copy(const IPackageData *) {}
    virtual bool Compare(const IPackageData *) const { return true; }
    virtual bool Validate(BGSPackageDataValidationContext &) const;
#ifdef BETAVERSION
    virtual void RenderDebugInfo(IDebugText *, Actor *, TESForm *, const char *) const {}
#endif
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &, TESForm *) const {}
    virtual const BSFixedString & QType() const;
    ObjectListItem();
    bool operator<(const ObjectListItem & arThat) const;
    bool operator<=(const ObjectListItem & arThat) const;
    bool operator>(const ObjectListItem & arThat) const;
    bool operator>=(const ObjectListItem & arThat) const;
    bool operator==(const ObjectListItem & arThat) const;
    ObjectListItem & operator=(const ObjectListItem & arThat);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x10
    TESBoundObject * pObject;  // 0x18
    int iAmount;  // 0x20
    unsigned int uiAcquireType;  // 0x24
    float fSortDist;  // 0x28
    float fRadius;  // 0x2c
};

class ObjectListIterInterface {
public:
    BSTArrayIterator<ObjectListItem> Begin();
    BSTArrayConstIterator<ObjectListItem> End() const;
private:
    friend class BGSPackageDataObjectList;

    BGSPackageDataObjectList * ObjList;  // 0x0
};

extern const BSFixedString kPackageDataObjectListTypeName;

class BGSPackageDataObjectList : public BGSNamedPackageData<IAITarget> {
public:
    struct OBJECT_LIST_RADIUS_DATA {
        float fRadius;  // 0x0
    };
    typedef BSTArray<ObjectListItem, BSTArrayHeapAllocator> ObjectListItemArray;
    BGSPackageDataObjectList() : fRadius(0.0f) { IterInterface.ObjList = this; }
    virtual ~BGSPackageDataObjectList() {}
    virtual void Copy(const IPackageData * apSource);
    virtual bool Compare(const IPackageData * apCompare) const;
    virtual void Load(TESFile * apFile);
    virtual const BSFixedString &QType() const { return kPackageDataObjectListTypeName; }
    static const BSFixedString &QTypeS() { return kPackageDataObjectListTypeName; }
    virtual void InitItem(TESForm *);
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &, TESForm *) const;
    virtual bool Validate(BGSPackageDataValidationContext & arContext) const;
    virtual const IAIWorldLocation * AllocateLocation(AIWorldLocationContext & arContext) const;
    virtual bool IsRefAtLocation(AIWorldLocationContext & arContext, TESObjectREFR * apThatRef) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRefOrContainer(AITargetContext &) const;
    virtual TESBoundObject * GetObjectA(AITargetContext &) const;
    virtual unsigned int GetAcquireType() const;
    virtual bool IsValidTarget(AITargetContext &, const TESObjectREFR &) const;
    virtual bool GetHasFurtherTargets() const;
    virtual void AdvanceToNextTarget();
    virtual int GetCount() const;
    virtual ObjectListIterInterface *GetIterInterface() { return &IterInterface; }
    bool IsEmpty() const;
    void SortedInsert(ObjectListItem & arItem);
    void Clear();
    void Randomize();
    float QRadius() const;
    void SetRadius(float);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
protected:
    ObjectListIterInterface IterInterface;  // 0x18
    BSTArray<ObjectListItem, BSTArrayHeapAllocator> Array;  // 0x20
    float fRadius;  // 0x38
};
