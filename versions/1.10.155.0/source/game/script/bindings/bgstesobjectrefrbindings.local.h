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

namespace `anonymous-namespace' {

class UniqueIDCompareFunctor : public BGSInventoryItem::StackDataCompareFunctor {
    UniqueIDCompareFunctor(const GameScript::`anonymous-namespace'::UniqueIDCompareFunctor &);
public:
    UniqueIDCompareFunctor(const unsigned short);
    virtual bool CompareData(const BGSInventoryItem::Stack &);
private:
    GameScript::`anonymous-namespace'::UniqueIDCompareFunctor & operator=(const GameScript::`anonymous-namespace'::UniqueIDCompareFunctor &);
    const unsigned short TargetID;  // 0x8
};

class WriteStackWrapper : public BGSInventoryItem::StackDataWriteFunctor {
    WriteStackWrapper(const GameScript::`anonymous-namespace'::WriteStackWrapper &);
protected:
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    GameScript::`anonymous-namespace'::WriteStackWrapper & operator=(const GameScript::`anonymous-namespace'::WriteStackWrapper &);
    BSTThreadScrapFunction<void __cdecl(ExtraDataList &)> ScrapFunctor;  // 0x10
};

class AddItemFunctor : public GameScript::DelayFunctor {
    AddItemFunctor(const GameScript::`anonymous-namespace'::AddItemFunctor &);
public:
    AddItemFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const unsigned int, const unsigned short, const unsigned int, const bool, BSScript::IVirtualMachine *, const unsigned int);
    AddItemFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::AddItemFunctor & operator=(const GameScript::`anonymous-namespace'::AddItemFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainer;  // 0x10
    unsigned int uiItemOrSourceContainerFormID;  // 0x14
    unsigned int uiCount;  // 0x18
    unsigned short usSourceUniqueID;  // 0x1c
    bool bSilent;  // 0x1e
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x20
};

class RemoveItemFunctor : public GameScript::DelayFunctor {
    RemoveItemFunctor(const GameScript::`anonymous-namespace'::RemoveItemFunctor &);
public:
    RemoveItemFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const unsigned int, const unsigned short, const unsigned int, const bool, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const bool, BSScript::IVirtualMachine *, const unsigned int);
    RemoveItemFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::RemoveItemFunctor & operator=(const GameScript::`anonymous-namespace'::RemoveItemFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainer;  // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDestContainer;  // 0x1c
    unsigned int uiItemFormID;  // 0x20
    unsigned int uiCount;  // 0x24
    unsigned short usUniqueID;  // 0x28
    bool bSilent;  // 0x2a
    bool bRemoveByComponent;  // 0x2b
};

class RemoveComponentFunctor : public GameScript::DelayFunctor {
    RemoveComponentFunctor(const GameScript::`anonymous-namespace'::RemoveComponentFunctor &);
public:
    RemoveComponentFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const unsigned int, const unsigned int, const bool, BSScript::IVirtualMachine *, const unsigned int);
    RemoveComponentFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::RemoveComponentFunctor & operator=(const GameScript::`anonymous-namespace'::RemoveComponentFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainer;  // 0x18
    unsigned int ComponentFormID;  // 0x1c
    unsigned int Count;  // 0x20
    bool Silent;  // 0x24
};

class DropRefFunctor : public GameScript::DelayFunctor {
    DropRefFunctor(const GameScript::`anonymous-namespace'::DropRefFunctor &);
public:
    DropRefFunctor(const unsigned int, const unsigned short, const bool, BSScript::IVirtualMachine *, const unsigned int);
    DropRefFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::DropRefFunctor & operator=(const GameScript::`anonymous-namespace'::DropRefFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;  // 0x10
    unsigned int RefOrContainerFormID;  // 0x18
    unsigned short UniqueID;  // 0x1c
    bool Silent;  // 0x1e
};

class MoveToBaseFunctor : public GameScript::DelayFunctor {
protected:
    virtual BSScript::Variable MoveObject(TESObjectREFR &) = 0;
private:
    MoveToBaseFunctor(const GameScript::`anonymous-namespace'::MoveToBaseFunctor &);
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
    BSScript::IVirtualMachine * QVM() const;
private:
    GameScript::`anonymous-namespace'::MoveToBaseFunctor & operator=(const GameScript::`anonymous-namespace'::MoveToBaseFunctor &);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;  // 0x10
    unsigned int RefOrContainer;  // 0x18
    unsigned short UniqueID;  // 0x1c
    bool DoneRunning;  // 0x1e
};

class MoveToFunctor : public GameScript::`anonymous-namespace'::MoveToBaseFunctor {
    MoveToFunctor(const GameScript::`anonymous-namespace'::MoveToFunctor &);
public:
    MoveToFunctor(const unsigned int, const unsigned short, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const NiPoint3 &, const NiPoint3 &, const bool, const bool, BSScript::IVirtualMachine *, const unsigned int);
    MoveToFunctor();
protected:
    virtual BSScript::Variable MoveObject(TESObjectREFR &);
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::MoveToFunctor & operator=(const GameScript::`anonymous-namespace'::MoveToFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x20
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Destination;  // 0x28
    NiPoint3 Offset;  // 0x2c
    NiPoint3 RotationOffset;  // 0x38
    bool MatchRotation;  // 0x44
    bool ExactTranslate;  // 0x45
};

class MoveToOwnEditorLocFunctor : public GameScript::`anonymous-namespace'::MoveToBaseFunctor {
    MoveToOwnEditorLocFunctor(const GameScript::`anonymous-namespace'::MoveToOwnEditorLocFunctor &);
public:
    MoveToOwnEditorLocFunctor(const unsigned int, const unsigned short, BSScript::IVirtualMachine *, unsigned int);
    MoveToOwnEditorLocFunctor();
protected:
    virtual BSScript::Variable MoveObject(TESObjectREFR &);
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::MoveToOwnEditorLocFunctor & operator=(const GameScript::`anonymous-namespace'::MoveToOwnEditorLocFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
};

class MoveToNearestNavmeshLocFunctor : public GameScript::`anonymous-namespace'::MoveToBaseFunctor {
    MoveToNearestNavmeshLocFunctor(const GameScript::`anonymous-namespace'::MoveToNearestNavmeshLocFunctor &);
public:
    MoveToNearestNavmeshLocFunctor(const unsigned int, const unsigned short, BSScript::IVirtualMachine *, const unsigned int);
    MoveToNearestNavmeshLocFunctor();
protected:
    virtual BSScript::Variable MoveObject(TESObjectREFR &);
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::MoveToNearestNavmeshLocFunctor & operator=(const GameScript::`anonymous-namespace'::MoveToNearestNavmeshLocFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType FunctorTypeC;
};

class DamageObjectFunctor : public GameScript::DelayFunctor {
    DamageObjectFunctor(const GameScript::`anonymous-namespace'::DamageObjectFunctor &);
public:
    DamageObjectFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, float, BSScript::IVirtualMachine *, unsigned int);
    DamageObjectFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::DamageObjectFunctor & operator=(const GameScript::`anonymous-namespace'::DamageObjectFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkObjectToDamage;  // 0x10
    float fDamage;  // 0x14
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x18
};

struct FadeStatus {
    enum Type {
        FADE_INVALID,
        FADE_IN,
        FADE_OUT,
    };
    FadeStatus(unsigned int, GameScript::`anonymous-namespace'::FadeStatus::Type);
    unsigned int uiFormID;  // 0x0
    GameScript::`anonymous-namespace'::FadeStatus::Type eFadeType;  // 0x4
};

class EnableFunctor : public GameScript::DelayFunctor {
public:
    enum Flags {
        FLAG_WAITING_FOR_FADE = 1,
        FLAG_IS_LATENT,
        FLAG_WAITING_FOR_3D = 4,
    };
private:
    EnableFunctor(const GameScript::`anonymous-namespace'::EnableFunctor &);
public:
    EnableFunctor(TESObjectREFR &, bool, bool, BSScript::IVirtualMachine *, unsigned int);
    EnableFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
    virtual bool WantsRequeue() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::EnableFunctor & operator=(const GameScript::`anonymous-namespace'::EnableFunctor &);
    bool QWaitingForFade() const;
    void ClearWaitingForFade();
    bool QWaitingFor3D() const;
    void ClearWaitingFor3D();
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x10
    unsigned __int64 uiStartTime;  // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefToEnable;  // 0x20
    unsigned char ucFlags;  // 0x24
};

class DisableFunctor : public GameScript::DelayFunctor {
public:
    enum Flags {
        FLAG_WAITING_FOR_FADE = 1,
        FLAG_IS_LATENT,
        FLAG_WAITING_FOR_DISABLE = 4,
    };
private:
    DisableFunctor(const GameScript::`anonymous-namespace'::DisableFunctor &);
public:
    DisableFunctor(TESObjectREFR &, bool, bool, BSScript::IVirtualMachine *, unsigned int);
    DisableFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
    virtual bool WantsRequeue() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::DisableFunctor & operator=(const GameScript::`anonymous-namespace'::DisableFunctor &);
    bool QWaitingForFade() const;
    void ClearWaitingForFade();
    bool QWaitingForDisable() const;
    void SetWaitingForDisable(bool);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    unsigned __int64 uiStartTime;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefToDisable;  // 0x18
    unsigned char ucFlags;  // 0x1c
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x20
};

class DeleteFunctor : public GameScript::DelayFunctor {
    DeleteFunctor(const GameScript::`anonymous-namespace'::DeleteFunctor &);
public:
    DeleteFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, BSScript::IVirtualMachine *, unsigned int);
    DeleteFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::DeleteFunctor & operator=(const GameScript::`anonymous-namespace'::DeleteFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkObjectToDelete;  // 0x10
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x18
};

class NonLatentDeleteFunctor : public GameScript::`anonymous-namespace'::DeleteFunctor {
    NonLatentDeleteFunctor(const GameScript::`anonymous-namespace'::NonLatentDeleteFunctor &);
public:
    NonLatentDeleteFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, BSScript::IVirtualMachine *, unsigned int);
    NonLatentDeleteFunctor();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
private:
    GameScript::`anonymous-namespace'::NonLatentDeleteFunctor & operator=(const GameScript::`anonymous-namespace'::NonLatentDeleteFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
};

class SetPositionFunctor : public GameScript::`anonymous-namespace'::MoveToBaseFunctor {
    SetPositionFunctor(const GameScript::`anonymous-namespace'::SetPositionFunctor &);
public:
    SetPositionFunctor(const unsigned int, const unsigned short, const NiPoint3 &, BSScript::IVirtualMachine *, const unsigned int);
    SetPositionFunctor();
protected:
    virtual BSScript::Variable MoveObject(TESObjectREFR &);
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::SetPositionFunctor & operator=(const GameScript::`anonymous-namespace'::SetPositionFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    NiPoint3 NewPosition;  // 0x20
};

class SetAngleFunctor : public GameScript::`anonymous-namespace'::MoveToBaseFunctor {
    SetAngleFunctor(const GameScript::`anonymous-namespace'::SetAngleFunctor &);
public:
    SetAngleFunctor(const unsigned int, const unsigned short, const NiPoint3 &, BSScript::IVirtualMachine *, const unsigned int);
    SetAngleFunctor();
protected:
    virtual BSScript::Variable MoveObject(TESObjectREFR &);
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::SetAngleFunctor & operator=(const GameScript::`anonymous-namespace'::SetAngleFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    NiPoint3 NewAngle;  // 0x20
};

class DropObjectFunctor : public GameScript::DelayFunctor {
    DropObjectFunctor(const GameScript::`anonymous-namespace'::DropObjectFunctor &);
public:
    DropObjectFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, unsigned int, unsigned int, bool, BSScript::IVirtualMachine *, unsigned int);
    DropObjectFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::DropObjectFunctor & operator=(const GameScript::`anonymous-namespace'::DropObjectFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkDropper;  // 0x10
    unsigned int uiItemToDropFormID;  // 0x14
    unsigned int uiCountToDrop;  // 0x18
    bool bIninitiallyDisabled;  // 0x1c
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x20
};

class ForceAddRemoveRagdollFunctor : public GameScript::DelayFunctor {
    ForceAddRemoveRagdollFunctor(const GameScript::`anonymous-namespace'::ForceAddRemoveRagdollFunctor &);
public:
    ForceAddRemoveRagdollFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, bool, BSScript::IVirtualMachine *, unsigned int);
    ForceAddRemoveRagdollFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::ForceAddRemoveRagdollFunctor & operator=(const GameScript::`anonymous-namespace'::ForceAddRemoveRagdollFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkRef;  // 0x10
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x18
    bool bAdd;  // 0x20
};

class ApplyHavokImpulseFunctor : public GameScript::DelayFunctor {
    ApplyHavokImpulseFunctor(const GameScript::`anonymous-namespace'::ApplyHavokImpulseFunctor &);
public:
    ApplyHavokImpulseFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, NiPoint3, float, BSScript::IVirtualMachine *, unsigned int);
    ApplyHavokImpulseFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::ApplyHavokImpulseFunctor & operator=(const GameScript::`anonymous-namespace'::ApplyHavokImpulseFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkRef;  // 0x10
    NiPoint3 kImpulseAxis;  // 0x14
    float fForce;  // 0x20
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x28
};

class ResetFunctor : public GameScript::DelayFunctor {
    ResetFunctor(const GameScript::`anonymous-namespace'::ResetFunctor &);
public:
    ResetFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, BSScript::IVirtualMachine *, unsigned int);
    ResetFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::ResetFunctor & operator=(const GameScript::`anonymous-namespace'::ResetFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkObjectToReset;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkTargetObject;  // 0x14
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x18
};

class WaitFor3DFunctor : public GameScript::DelayFunctor {
    WaitFor3DFunctor(const GameScript::`anonymous-namespace'::WaitFor3DFunctor &);
public:
    WaitFor3DFunctor(TESObjectREFR &, BSScript::IVirtualMachine *, unsigned int);
    WaitFor3DFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
    virtual bool WantsRequeue() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::WaitFor3DFunctor & operator=(const GameScript::`anonymous-namespace'::WaitFor3DFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefToCheck;  // 0x10
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x18
    bool bDone;  // 0x20
};

class WaitForResourceRecalcFunctor : public GameScript::DelayFunctor {
    WaitForResourceRecalcFunctor(const GameScript::`anonymous-namespace'::WaitForResourceRecalcFunctor &);
public:
    WaitForResourceRecalcFunctor(TESObjectREFR &, BSScript::IVirtualMachine *, unsigned int);
    WaitForResourceRecalcFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
    virtual bool WantsRequeue() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::WaitForResourceRecalcFunctor & operator=(const GameScript::`anonymous-namespace'::WaitForResourceRecalcFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefToCheck;  // 0x10
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;  // 0x18
    bool Done;  // 0x20
};

class ClearDestructionFunctor : public GameScript::DelayFunctor {
    ClearDestructionFunctor(const GameScript::`anonymous-namespace'::ClearDestructionFunctor &);
public:
    ClearDestructionFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, BSScript::IVirtualMachine *, unsigned int);
    ClearDestructionFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::ClearDestructionFunctor & operator=(const GameScript::`anonymous-namespace'::ClearDestructionFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectToClear;  // 0x10
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;  // 0x18
};

class GetWorkshopOwnedObjectsLinkedRefChildVisitor {
    GetWorkshopOwnedObjectsLinkedRefChildVisitor(const GameScript::`anonymous-namespace'::GetWorkshopOwnedObjectsLinkedRefChildVisitor &);
public:
    GetWorkshopOwnedObjectsLinkedRefChildVisitor(BSScrapArray<TESObjectREFR *> &, Actor &);
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
private:
    GameScript::`anonymous-namespace'::GetWorkshopOwnedObjectsLinkedRefChildVisitor & operator=(const GameScript::`anonymous-namespace'::GetWorkshopOwnedObjectsLinkedRefChildVisitor &);
    BSScrapArray<TESObjectREFR *> & rArray;  // 0x0
    Actor & rOwner;  // 0x8
};

class GetWorkshopResourceObjectsLinkedRefChildVisitor {
public:
    enum OPTIONS {
        ALL_OBJECTS,
        DAMAGED_OBJECTS,
        UNDAMAGED_OBJECTS,
    };
private:
    GetWorkshopResourceObjectsLinkedRefChildVisitor(const GameScript::`anonymous-namespace'::GetWorkshopResourceObjectsLinkedRefChildVisitor &);
public:
    GetWorkshopResourceObjectsLinkedRefChildVisitor(BSScrapArray<TESObjectREFR *> &, const ActorValueInfo *, unsigned int);
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
private:
    GameScript::`anonymous-namespace'::GetWorkshopResourceObjectsLinkedRefChildVisitor & operator=(const GameScript::`anonymous-namespace'::GetWorkshopResourceObjectsLinkedRefChildVisitor &);
    BSScrapArray<TESObjectREFR *> & rArray;  // 0x0
    const ActorValueInfo * pFilter;  // 0x8
    unsigned int uiOption;  // 0x10
};

class IsAnyMarkerUsedFunctor {
    IsAnyMarkerUsedFunctor(const GameScript::`anonymous-namespace'::IsAnyMarkerUsedFunctor &);
public:
    IsAnyMarkerUsedFunctor(TESObjectREFR &, ExtraReservedMarkers *);
    BSContainer::ForEachResult operator()(unsigned int);
    bool QAnyMarkerUsed() const;
private:
    GameScript::`anonymous-namespace'::IsAnyMarkerUsedFunctor & operator=(const GameScript::`anonymous-namespace'::IsAnyMarkerUsedFunctor &);
    TESObjectREFR & rkRef;  // 0x0
    ExtraReservedMarkers * pReservedMarkerExtraData;  // 0x8
    bool bAnyMarkerUsed;  // 0x10
};

class SetScaleFunctor : public GameScript::DelayFunctor {
    SetScaleFunctor(const GameScript::`anonymous-namespace'::SetScaleFunctor &);
public:
    SetScaleFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, float, BSScript::IVirtualMachine *, unsigned int);
    SetScaleFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::SetScaleFunctor & operator=(const GameScript::`anonymous-namespace'::SetScaleFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkObjectToChange;  // 0x10
    float fScale;  // 0x14
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;  // 0x18
};

class SetMotionTypeFunctor : public GameScript::DelayFunctor {
    SetMotionTypeFunctor(const GameScript::`anonymous-namespace'::SetMotionTypeFunctor &);
public:
    SetMotionTypeFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, hknpMotionPropertiesId::Preset, bool, BSScript::IVirtualMachine *, unsigned int);
    SetMotionTypeFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::SetMotionTypeFunctor & operator=(const GameScript::`anonymous-namespace'::SetMotionTypeFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hkObjectToChange;  // 0x10
    hknpMotionPropertiesId::Preset eType;  // 0x14
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x18
    bool bAllowActivate;  // 0x20
};

}  // namespace `anonymous-namespace'

}  // namespace GameScript
