#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <atomic>

// @f4 0x140a1a620
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_2c0bdafe68678cb3d8bdd5788888d4ce> >   bstarray.h:712
namespace f4m_140a1a630 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectREFR;

class TESForm {
public:
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint16_t f18;
    uint8_t formType;
};

struct WeapPad64 {
    uint64_t a, b, c, d, e, f, g, h;
};

class TESObjectWEAP : public TESForm {
public:
    WeapPad64 p020;
    WeapPad64 p060;
    WeapPad64 p0a0;
    WeapPad64 p0e0;
    WeapPad64 p120;
    WeapPad64 p160;
    WeapPad64 p1a0;
    WeapPad64 p1e0;
    WeapPad64 p220;
    WeapPad64 p260;
    uint64_t p2a0;
    uint64_t p2a8;
    uint64_t p2b0;
    uint64_t p2b8;
    uint64_t p2c0;
    uint32_t p2c8;
    uint16_t p2cc;
    uint8_t p2ce;
    uint8_t weaponType;
};

struct EquippedItem {
    TESForm* pObject;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct HUDAmmoCountModel {
    int* pThrownType;
};

struct HUDThrownAmmoCountFunctor {
    HUDThrownAmmoCountFunctor(const EquippedItem& rItem, int* apThrownType)
        : pItem(&rItem), pThrownType(apThrownType) {}
    const EquippedItem* pItem;
    int* pThrownType;
};

extern TESObjectREFR* pPlayer;
void TESObjectREFR_ForEachEquippedItem(TESObjectREFR* apRef, const HUDThrownAmmoCountFunctor& arFunctor);

struct HUDFindThrownWeaponFunctor {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->formType != rFormType)
            return BSContainer::kContinue;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        HUDAmmoCountModel* pModel = rpModel;
        const TESObjectWEAP* pWeap = static_cast<const TESObjectWEAP*>(arItem.pObject);
        if (pWeap->weaponType >= 10 && pWeap->weaponType <= 11) {
            eResult = BSContainer::kStop;
            *pModel->pThrownType = (static_cast<const TESObjectWEAP*>(arItem.pObject)->weaponType == 10) ? 1 : 2;
            TESObjectREFR_ForEachEquippedItem(pPlayer, HUDThrownAmmoCountFunctor(arItem, pModel->pThrownType));
        }
        return eResult;
    }
    const uint8_t& rFormType;
    HUDAmmoCountModel*& rpModel;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* apElement) : pElement(apElement) {}
        const T& operator*() const { return *pElement; }
        const_iterator& operator++() { ++pElement; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const T* pElement;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140a1a630
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<HUDFindThrownWeaponFunctor>(const HUDFindThrownWeaponFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140a1a630
