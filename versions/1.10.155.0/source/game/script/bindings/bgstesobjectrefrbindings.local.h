#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstscrapfunction.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "shared/misc/bgsinventoryitem.h"

class Actor;
class ActorValueInfo;
class BSStorage;
class ExtraReservedMarkers;
class TESBoundObject;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSScript { class IVirtualMachine; class Variable; }

namespace GameScript {

namespace {

class UniqueIDCompareFunctor : public BGSInventoryItem::StackDataCompareFunctor {
    UniqueIDCompareFunctor(const UniqueIDCompareFunctor &);
public:
    UniqueIDCompareFunctor(const unsigned short);
    virtual bool CompareData(const BGSInventoryItem::Stack &);
private:
    UniqueIDCompareFunctor &operator=(const UniqueIDCompareFunctor &);
    const unsigned short TargetID;
};

class WriteStackWrapper : public BGSInventoryItem::StackDataWriteFunctor {
    WriteStackWrapper(const WriteStackWrapper &);
protected:
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    WriteStackWrapper &operator=(const WriteStackWrapper &);
    BSTThreadScrapFunction<void __cdecl(ExtraDataList &)> ScrapFunctor;
};

class AddItemFunctor : public DelayFunctor {
    AddItemFunctor(const AddItemFunctor &);
public:
    AddItemFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const unsigned int, const unsigned short, const unsigned int, const bool, BSScript::IVirtualMachine *, const unsigned int);
    AddItemFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    AddItemFunctor &operator=(const AddItemFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainer;
    unsigned int uiItemOrSourceContainerFormID;
    unsigned int uiCount;
    unsigned short usSourceUniqueID;
    bool bSilent;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

class RemoveItemFunctor : public DelayFunctor {
    RemoveItemFunctor(const RemoveItemFunctor &);
public:
    RemoveItemFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const unsigned int, const unsigned short, const unsigned int, const bool, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const bool, BSScript::IVirtualMachine *, const unsigned int);
    RemoveItemFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    RemoveItemFunctor &operator=(const RemoveItemFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDestContainer;
    unsigned int uiItemFormID;
    unsigned int uiCount;
    unsigned short usUniqueID;
    bool bSilent;
    bool bRemoveByComponent;
};

class RemoveComponentFunctor : public DelayFunctor {
    RemoveComponentFunctor(const RemoveComponentFunctor &);
public:
    RemoveComponentFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const unsigned int, const unsigned int, const bool, BSScript::IVirtualMachine *, const unsigned int);
    RemoveComponentFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    RemoveComponentFunctor &operator=(const RemoveComponentFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainer;
    unsigned int ComponentFormID;
    unsigned int Count;
    bool Silent;
};

class DropRefFunctor : public DelayFunctor {
    DropRefFunctor(const DropRefFunctor &);
public:
    DropRefFunctor(const unsigned int, const unsigned short, const bool, BSScript::IVirtualMachine *, const unsigned int);
    DropRefFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    DropRefFunctor &operator=(const DropRefFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
    unsigned int RefOrContainerFormID;
    unsigned short UniqueID;
    bool Silent;
};

class MoveToBaseFunctor : public DelayFunctor {
protected:
    virtual BSScript::Variable MoveObject(TESObjectREFR &) = 0;
private:
    MoveToBaseFunctor(const MoveToBaseFunctor &);
public:
    MoveToBaseFunctor(const unsigned int, const unsigned short, BSScript::IVirtualMachine *, const unsigned int);
    MoveToBaseFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
    virtual bool WantsRequeue() const;
protected:
    bool SaveBaseData(BSStorage &) const;
    bool LoadBaseData(const BSStorage &);
    void BaseDataLoaded(unsigned int, unsigned short);
    void LogObjMoveError(const char *) const;
    BSScript::IVirtualMachine *QVM() const;
private:
    MoveToBaseFunctor &operator=(const MoveToBaseFunctor &);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
    unsigned int RefOrContainer;
    unsigned short UniqueID;
    bool DoneRunning;
};

class MoveToFunctor : public MoveToBaseFunctor {
    MoveToFunctor(const MoveToFunctor &);
public:
    MoveToFunctor(const unsigned int, const unsigned short, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const NiPoint3 &, const NiPoint3 &, const bool, const bool, BSScript::IVirtualMachine *, const unsigned int);
    MoveToFunctor();
protected:
    virtual BSScript::Variable MoveObject(TESObjectREFR &);
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    MoveToFunctor &operator=(const MoveToFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Destination;
    NiPoint3 Offset;
    NiPoint3 RotationOffset;
    bool MatchRotation;
    bool ExactTranslate;
};

class MoveToOwnEditorLocFunctor : public MoveToBaseFunctor {
    MoveToOwnEditorLocFunctor(const MoveToOwnEditorLocFunctor &);
public:
    MoveToOwnEditorLocFunctor(const unsigned int, const unsigned short, BSScript::IVirtualMachine *, unsigned int);
    MoveToOwnEditorLocFunctor();
protected:
    virtual BSScript::Variable MoveObject(TESObjectREFR &);
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    MoveToOwnEditorLocFunctor &operator=(const MoveToOwnEditorLocFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
};

class MoveToNearestNavmeshLocFunctor : public MoveToBaseFunctor {
    MoveToNearestNavmeshLocFunctor(const MoveToNearestNavmeshLocFunctor &);
public:
    MoveToNearestNavmeshLocFunctor(const unsigned int, const unsigned short, BSScript::IVirtualMachine *, const unsigned int);
    MoveToNearestNavmeshLocFunctor();
protected:
    virtual BSScript::Variable MoveObject(TESObjectREFR &);
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    MoveToNearestNavmeshLocFunctor &operator=(const MoveToNearestNavmeshLocFunctor &);
public:
    static const DelayFunctor::FunctorType FunctorTypeC;
};

class DamageObjectFunctor : public DelayFunctor {
    DamageObjectFunctor(const DamageObjectFunctor &);
public:
    DamageObjectFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, float, BSScript::IVirtualMachine *, unsigned int);
    DamageObjectFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    DamageObjectFunctor &operator=(const DamageObjectFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkObjectToDamage;
    float fDamage;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

struct FadeStatus {
    enum Type {
        FADE_INVALID,
        FADE_IN,
        FADE_OUT,
    };
    FadeStatus(unsigned int, Type);
    unsigned int uiFormID;
    Type eFadeType;
};

class EnableFunctor : public DelayFunctor {
public:
    enum Flags {
        FLAG_WAITING_FOR_FADE = 1,
        FLAG_IS_LATENT,
        FLAG_WAITING_FOR_3D = 4,
    };
private:
    EnableFunctor(const EnableFunctor &);
public:
    EnableFunctor(TESObjectREFR &, bool, bool, BSScript::IVirtualMachine *, unsigned int);
    EnableFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
    virtual bool WantsRequeue() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    EnableFunctor &operator=(const EnableFunctor &);
    bool QWaitingForFade() const;
    void ClearWaitingForFade();
    bool QWaitingFor3D() const;
    void ClearWaitingFor3D();
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    unsigned __int64 uiStartTime;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefToEnable;
    unsigned char ucFlags;
};

class DisableFunctor : public DelayFunctor {
public:
    enum Flags {
        FLAG_WAITING_FOR_FADE = 1,
        FLAG_IS_LATENT,
        FLAG_WAITING_FOR_DISABLE = 4,
    };
private:
    DisableFunctor(const DisableFunctor &);
public:
    DisableFunctor(TESObjectREFR &, bool, bool, BSScript::IVirtualMachine *, unsigned int);
    DisableFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
    virtual bool WantsRequeue() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    DisableFunctor &operator=(const DisableFunctor &);
    bool QWaitingForFade() const;
    void ClearWaitingForFade();
    bool QWaitingForDisable() const;
    void SetWaitingForDisable(bool);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    unsigned __int64 uiStartTime;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefToDisable;
    unsigned char ucFlags;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

class DeleteFunctor : public DelayFunctor {
    DeleteFunctor(const DeleteFunctor &);
public:
    DeleteFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, BSScript::IVirtualMachine *, unsigned int);
    DeleteFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    DeleteFunctor &operator=(const DeleteFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkObjectToDelete;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

class NonLatentDeleteFunctor : public DeleteFunctor {
    NonLatentDeleteFunctor(const NonLatentDeleteFunctor &);
public:
    NonLatentDeleteFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, BSScript::IVirtualMachine *, unsigned int);
    NonLatentDeleteFunctor();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
private:
    NonLatentDeleteFunctor &operator=(const NonLatentDeleteFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
};

class SetPositionFunctor : public MoveToBaseFunctor {
    SetPositionFunctor(const SetPositionFunctor &);
public:
    SetPositionFunctor(const unsigned int, const unsigned short, const NiPoint3 &, BSScript::IVirtualMachine *, const unsigned int);
    SetPositionFunctor();
protected:
    virtual BSScript::Variable MoveObject(TESObjectREFR &);
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    SetPositionFunctor &operator=(const SetPositionFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    NiPoint3 NewPosition;
};

class SetAngleFunctor : public MoveToBaseFunctor {
    SetAngleFunctor(const SetAngleFunctor &);
public:
    SetAngleFunctor(const unsigned int, const unsigned short, const NiPoint3 &, BSScript::IVirtualMachine *, const unsigned int);
    SetAngleFunctor();
protected:
    virtual BSScript::Variable MoveObject(TESObjectREFR &);
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    SetAngleFunctor &operator=(const SetAngleFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    NiPoint3 NewAngle;
};

class DropObjectFunctor : public DelayFunctor {
    DropObjectFunctor(const DropObjectFunctor &);
public:
    DropObjectFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, unsigned int, unsigned int, bool, BSScript::IVirtualMachine *, unsigned int);
    DropObjectFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    DropObjectFunctor &operator=(const DropObjectFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkDropper;
    unsigned int uiItemToDropFormID;
    unsigned int uiCountToDrop;
    bool bIninitiallyDisabled;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

class ForceAddRemoveRagdollFunctor : public DelayFunctor {
    ForceAddRemoveRagdollFunctor(const ForceAddRemoveRagdollFunctor &);
public:
    ForceAddRemoveRagdollFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, bool, BSScript::IVirtualMachine *, unsigned int);
    ForceAddRemoveRagdollFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    ForceAddRemoveRagdollFunctor &operator=(const ForceAddRemoveRagdollFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkRef;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    bool bAdd;
};

class ApplyHavokImpulseFunctor : public DelayFunctor {
    ApplyHavokImpulseFunctor(const ApplyHavokImpulseFunctor &);
public:
    ApplyHavokImpulseFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, NiPoint3, float, BSScript::IVirtualMachine *, unsigned int);
    ApplyHavokImpulseFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    ApplyHavokImpulseFunctor &operator=(const ApplyHavokImpulseFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkRef;
    NiPoint3 kImpulseAxis;
    float fForce;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

class ResetFunctor : public DelayFunctor {
    ResetFunctor(const ResetFunctor &);
public:
    ResetFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, BSScript::IVirtualMachine *, unsigned int);
    ResetFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    ResetFunctor &operator=(const ResetFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkObjectToReset;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkTargetObject;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

class WaitFor3DFunctor : public DelayFunctor {
    WaitFor3DFunctor(const WaitFor3DFunctor &);
public:
    WaitFor3DFunctor(TESObjectREFR &, BSScript::IVirtualMachine *, unsigned int);
    WaitFor3DFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
    virtual bool WantsRequeue() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    WaitFor3DFunctor &operator=(const WaitFor3DFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefToCheck;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    bool bDone;
};

class WaitForResourceRecalcFunctor : public DelayFunctor {
    WaitForResourceRecalcFunctor(const WaitForResourceRecalcFunctor &);
public:
    WaitForResourceRecalcFunctor(TESObjectREFR &, BSScript::IVirtualMachine *, unsigned int);
    WaitForResourceRecalcFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
    virtual bool WantsRequeue() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    WaitForResourceRecalcFunctor &operator=(const WaitForResourceRecalcFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefToCheck;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
    bool Done;
};

class ClearDestructionFunctor : public DelayFunctor {
    ClearDestructionFunctor(const ClearDestructionFunctor &);
public:
    ClearDestructionFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, BSScript::IVirtualMachine *, unsigned int);
    ClearDestructionFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    ClearDestructionFunctor &operator=(const ClearDestructionFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectToClear;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
};

class GetWorkshopOwnedObjectsLinkedRefChildVisitor {
    GetWorkshopOwnedObjectsLinkedRefChildVisitor(const GetWorkshopOwnedObjectsLinkedRefChildVisitor &);
public:
    GetWorkshopOwnedObjectsLinkedRefChildVisitor(BSScrapArray<TESObjectREFR *> &, Actor &);
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
private:
    GetWorkshopOwnedObjectsLinkedRefChildVisitor &operator=(const GetWorkshopOwnedObjectsLinkedRefChildVisitor &);
    BSScrapArray<TESObjectREFR *> &rArray;
    Actor &rOwner;
};

class GetWorkshopResourceObjectsLinkedRefChildVisitor {
public:
    enum OPTIONS {
        ALL_OBJECTS,
        DAMAGED_OBJECTS,
        UNDAMAGED_OBJECTS,
    };
private:
    GetWorkshopResourceObjectsLinkedRefChildVisitor(const GetWorkshopResourceObjectsLinkedRefChildVisitor &);
public:
    GetWorkshopResourceObjectsLinkedRefChildVisitor(BSScrapArray<TESObjectREFR *> &, const ActorValueInfo *, unsigned int);
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
private:
    GetWorkshopResourceObjectsLinkedRefChildVisitor &operator=(const GetWorkshopResourceObjectsLinkedRefChildVisitor &);
    BSScrapArray<TESObjectREFR *> &rArray;
    const ActorValueInfo *pFilter;
    unsigned int uiOption;
};

class IsAnyMarkerUsedFunctor {
    IsAnyMarkerUsedFunctor(const IsAnyMarkerUsedFunctor &);
public:
    IsAnyMarkerUsedFunctor(TESObjectREFR &, ExtraReservedMarkers *);
    BSContainer::ForEachResult operator()(unsigned int);
    bool QAnyMarkerUsed() const;
private:
    IsAnyMarkerUsedFunctor &operator=(const IsAnyMarkerUsedFunctor &);
    TESObjectREFR &rkRef;
    ExtraReservedMarkers *pReservedMarkerExtraData;
    bool bAnyMarkerUsed;
};

class SetScaleFunctor : public DelayFunctor {
    SetScaleFunctor(const SetScaleFunctor &);
public:
    SetScaleFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, float, BSScript::IVirtualMachine *, unsigned int);
    SetScaleFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    SetScaleFunctor &operator=(const SetScaleFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkObjectToChange;
    float fScale;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
};

class SetMotionTypeFunctor : public DelayFunctor {
    SetMotionTypeFunctor(const SetMotionTypeFunctor &);
public:
    SetMotionTypeFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, hknpMotionPropertiesId::Preset, bool, BSScript::IVirtualMachine *, unsigned int);
    SetMotionTypeFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    SetMotionTypeFunctor &operator=(const SetMotionTypeFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkObjectToChange;
    hknpMotionPropertiesId::Preset eType;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    bool bAllowActivate;
};

}  // namespace

}  // namespace GameScript
