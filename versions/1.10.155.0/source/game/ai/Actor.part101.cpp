#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include "MemoryManager.h"

// @f4 0x140db8ec0
// Actor::UnequipArmorFromSlot   actor.cpp:36907
namespace f4m_140db8ed0 {
enum BIPED_OBJECT : int32_t {};

class TESBoundObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V0A(); virtual void V0B(); virtual void V0C(); virtual void V0D(); virtual void V0E();
    virtual void V0F(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void V19(); virtual void V1A(); virtual void V1B(); virtual void V1C(); virtual void V1D();
    virtual void V1E(); virtual void V1F(); virtual void V20(); virtual void V21(); virtual void V22();
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B(); virtual void V2C();
    virtual void V2D();
    virtual bool V2E();  // 0x170
};

class BGSObjectInstance {
public:
    TESBoundObject* pObject;  // 00
    void* pInstanceData;      // 08
};

struct BIPOBJECT {
    BGSObjectInstance item;   // 00
    uint8_t pad10[0x48];      // 10..58
};

class BipedAnim {
public:
    ~BipedAnim();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            this->~BipedAnim();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }

    long uiRefCount;          // 00
    uint8_t pad04[0x0c];      // 04..10
    BIPOBJECT object[44];     // 10 (stride 0x58)
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(nullptr)
    {
        if (arOther.pObject) {
            pObject = arOther.pObject;
            pObject->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pObject) {
            pObject->DecRef();
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BGSInventoryItem {
public:
    class StackDataCompareFunctor {
    public:
        virtual bool Compare() = 0;
    };

    class FindEquippedStackFunctor : public StackDataCompareFunctor {
    public:
        FindEquippedStackFunctor() {}
        virtual bool Compare();
    };

    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : bWriteOccurred(true), bUnk09(false) {}
        virtual void Write() = 0;

        bool bWriteOccurred;  // 08
        bool bUnk09;          // 09
    };

    class SetFlagFunctor : public StackDataWriteFunctor {
    public:
        SetFlagFunctor(uint32_t auiFlag, bool abSet) : uiFlag(auiFlag), bSet(abSet) {}
        virtual void Write();

        uint32_t uiFlag;      // 10
        bool bSet;            // 14
    };
};

class BGSInventoryList {
public:
    static bool StandardObjectCompareCallbackFn(TESBoundObject*, TESBoundObject*);
};

class BGSEquipSlot;
class Actor;

class ActorEquipManager {
public:
    bool UnequipObject(
        Actor* apActor,
        const BGSObjectInstance& arObject,
        unsigned int auiCount,
        const BGSEquipSlot* apSlot,
        unsigned int auiQueueEquip,
        bool abForceEquip,
        bool abPlaySounds,
        bool abApplyNow,
        bool abLocked,
        const BGSEquipSlot* apSlotToReplace);
};

extern ActorEquipManager* DAT_1459d75c8;

class TESObjectREFR {
public:
    virtual void V00();
    void FindAndWriteStackDataForInventoryItem(
        TESBoundObject* apObject,
        BGSInventoryItem::StackDataCompareFunctor& arCompare,
        BGSInventoryItem::StackDataWriteFunctor& arWrite,
        bool (*apCallback)(TESBoundObject*, TESBoundObject*),
        bool abUnk);
};

class Actor : public TESObjectREFR {
public:
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V0A(); virtual void V0B(); virtual void V0C(); virtual void V0D(); virtual void V0E();
    virtual void V0F(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void V19(); virtual void V1A(); virtual void V1B(); virtual void V1C(); virtual void V1D();
    virtual void V1E(); virtual void V1F(); virtual void V20(); virtual void V21(); virtual void V22();
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B(); virtual void V2C();
    virtual void V2D(); virtual void V2E(); virtual void V2F(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V3A(); virtual void V3B();
    virtual void V3C(); virtual void V3D(); virtual void V3E(); virtual void V3F(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49(); virtual void V4A();
    virtual void V4B(); virtual void V4C(); virtual void V4D(); virtual void V4E(); virtual void V4F();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V5A(); virtual void V5B(); virtual void V5C(); virtual void V5D(); virtual void V5E();
    virtual void V5F(); virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68();
    virtual void V69(); virtual void V6A(); virtual void V6B(); virtual void V6C(); virtual void V6D();
    virtual void V6E(); virtual void V6F(); virtual void V70(); virtual void V71(); virtual void V72();
    virtual void V73(); virtual void V74(); virtual void V75(); virtual void V76(); virtual void V77();
    virtual void V78(); virtual void V79(); virtual void V7A(); virtual void V7B(); virtual void V7C();
    virtual void V7D(); virtual void V7E(); virtual void V7F(); virtual void V80(); virtual void V81();
    virtual void V82(); virtual void V83(); virtual void V84(); virtual void V85(); virtual void V86();
    virtual void V87(); virtual void V88(); virtual void V89(); virtual void V8A(); virtual void V8B();
    virtual void V8C(); virtual void V8D(); virtual void V8E(); virtual void V8F(); virtual void V90();
    virtual void V91(); virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97(); virtual void V98(); virtual void V99(); virtual void V9A();
    virtual void V9B(); virtual void V9C(); virtual void V9D(); virtual void V9E(); virtual void V9F();
    virtual void VA0(); virtual void VA1();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped();  // A2 (0x510)
    virtual void UnequipArmorFromSlot(BIPED_OBJECT aeSlot, bool abUnk);
};

void Actor::UnequipArmorFromSlot(BIPED_OBJECT aeSlot, bool abUnk)
{
    BSTSmartPointer<BipedAnim> spBiped = GetBiped();
    if (spBiped) {
        BIPOBJECT* pBipObj = &spBiped->object[aeSlot];
        if (pBipObj) {
            TESBoundObject* pObj = pBipObj->item.pObject;
            if (pObj) {
                if (abUnk) {
                    BGSInventoryItem::FindEquippedStackFunctor findFunctor;
                    BGSInventoryItem::SetFlagFunctor setFunctor(4, true);
                    if (pBipObj->item.pObject->V2E()) {
                        FindAndWriteStackDataForInventoryItem(
                            pObj,
                            findFunctor,
                            setFunctor,
                            BGSInventoryList::StandardObjectCompareCallbackFn,
                            false);
                    }
                }
                DAT_1459d75c8->UnequipObject(
                    this,
                    pBipObj->item,
                    0,
                    nullptr,
                    0xFFFFFFFFu,
                    false,
                    false,
                    true,
                    false,
                    nullptr);
            }
        }
    }
}
}   // namespace f4m_140db8ed0
