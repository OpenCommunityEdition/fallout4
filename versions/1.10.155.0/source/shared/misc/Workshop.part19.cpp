#include "f4_common.h"
#include <stdint.h>

// @f4 0x14021c1d0
// <lambda_9656ec2329d67b8d2c13d09269547511>::operator()   workshop.cpp:17613
namespace f4m_14021c1e0 {
// src: PC_PDB_2019 0x14021c1e0

class TESForm;
class TESObjectREFR;

extern TESForm* TESForm_GetFormByNumericID(uint32_t auiFormID);
extern bool TESObjectREFR_IsSpline(const TESObjectREFR* apRef);

struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, uint32_t Size>
class BSTObjectArena {
public:
    struct Page {
        T aData[Size];
        Page* pNext;
    };

    struct iterator {
        T* pCurrent;
        Page* pPage;

        iterator(T* apCurrent, Page* apPage)
            : pCurrent(apPage ? apCurrent : 0)
            , pPage(apPage)
        {
        }

        iterator(T* apEnd)
            : pCurrent(apEnd)
            , pPage(0)
        {
        }

        bool operator!=(const iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }

        T& operator*() const {
            return *pCurrent;
        }

        iterator& operator++() {
            ++pCurrent;
            if (pCurrent >= &pPage->aData[Size]) {
                pPage = pPage->pNext;
                if (pPage) {
                    pCurrent = pPage->aData;
                }
            }
            return *this;
        }
    };

    iterator begin() const {
        return (pFirst == pNext) ? end() : iterator(static_cast<T*>(pFirst), pHead);
    }

    iterator end() const {
        Page* pPage = pCurrentPage;
        T* pEnd = static_cast<T*>(pNext);
        if (pPage && pEnd >= &pPage->aData[Size]) {
            if (pPage->pNext) {
                pEnd = pPage->pNext->aData;
            }
        }
        return iterator(pEnd);
    }

    void* pAllocator;
    Page* pHead;
    Page* pFree;
    Page* pCurrentPage;
    uint32_t uiAllocated;
    uint32_t uiPad24;
    void* pNext;
    void* pFirst;
};

extern void* BSTObjectArena_Reserve(BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* apArena);

struct GridConnection {
    uint32_t uiNodeID;
    uint32_t uiFormID;
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct SplineCollector {
    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* pSplines;

    ForEachResult lambda_9656ec23_op_call(const GridConnection& arGridConnection);
};

ForEachResult SplineCollector::lambda_9656ec23_op_call(const GridConnection& arGridConnection) {
    TESObjectREFR* pRef = reinterpret_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(arGridConnection.uiFormID));
    if (pRef && TESObjectREFR_IsSpline(pRef)) {
        typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> Arena;
        Arena* pArena = pSplines;
        int32_t iFound = -1;
        int32_t iIndex = 0;
        Arena::iterator it = pArena->begin();
        Arena::iterator itEnd = pArena->end();
        for (; it != itEnd; ++it) {
            if (*it == pRef) {
                iFound = iIndex;
                break;
            }
            ++iIndex;
        }
        if (iFound == -1) {
            void* pSlot = BSTObjectArena_Reserve(pArena);
            if (pSlot) {
                *static_cast<TESObjectREFR**>(pSlot) = pRef;
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_14021c1e0

// @f4 0x14021cbd0
// <lambda_aad38bcc42d4a94f1e646ae7313a281e>::operator()   workshop.cpp:1062
namespace f4m_14021cbe0 {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// Handle held by the first argument; the predicate may clear the instance.
struct TargetHandle {
    void* instance;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool ConnectPointNamesMatch(void* instance, void* payload);
extern int lambda_251b328c_op_call(void* context, ObjectReference* reference);
extern const void* DAT_1458e0b20;

int lambda_aad38bcc_op_call(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == DAT_1458e0b20 &&
          ConnectPointNamesMatch(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return lambda_251b328c_op_call(state->context, reference);
        return 1;
    }
    return lambda_251b328c_op_call(state->context, reference);
}
}   // namespace f4m_14021cbe0

// @f4 0x14021cdf0
// <lambda_d7600ad0001a222639bcb522922c6e33>::operator()   workshop.cpp:1045
namespace f4m_14021ce00 {
struct Inner_14021ce00 { char pad[0x10]; void* type; };
struct Item_14021ce00 { Inner_14021ce00* inner; };
struct Owner_14021ce00 { char* base; };

extern void* FixedStrings_strWorkshopSnapPointString;
bool IsValidSnapPoint(Item_14021ce00* item);
void BSTArray_Add_3(void* dst, Item_14021ce00* item);

struct Lambda_14021ce00 {
    Owner_14021ce00* owner;
    int lambda_d7600ad0_op_call(Item_14021ce00* item);
};

int Lambda_14021ce00::lambda_d7600ad0_op_call(Item_14021ce00* item)
{
    if (item->inner->type == FixedStrings_strWorkshopSnapPointString) {
        Owner_14021ce00* o = owner;
        if (IsValidSnapPoint(item)) {
            BSTArray_Add_3(o->base + 0x38, item);
        }
    }
    return 1;
}
}   // namespace f4m_14021ce00

// @f4 0x14021ce70
// <lambda_83bbf3b8c383a43e8b7ed65a267f567d>::operator()   workshop.cpp:1062
namespace f4m_14021ce80 {
extern "C" bool ConnectPointNamesMatch(void* a, void* b);
extern "C" bool IsValidSnapPoint(void* a);
extern "C" void BSTArray_Add_3(void* a, void* b);
extern "C" void* DAT_1458e0c10;

struct Cls_14021ce80 {
    void** unk00;
    uint8_t* unk08;
};

extern "C" int lambda_83bbf3b8_op_call(Cls_14021ce80* self, void** arg)
{
    void* rcx = *self->unk00;
    if (rcx != nullptr) {
        void* rdx = *arg;
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdx) + 8) == DAT_1458e0c10) {
            if (ConnectPointNamesMatch(rcx, reinterpret_cast<uint8_t*>(rdx) + 0x10)) {
                goto label_41;
            }
        }
    }
    if (*self->unk00 != nullptr) {
        goto label_60;
    }
label_41:
    {
        uint8_t* rbx = self->unk08;
        if (IsValidSnapPoint(arg)) {
            void* rcx2 = *reinterpret_cast<void**>(rbx);
            BSTArray_Add_3(reinterpret_cast<uint8_t*>(rcx2) + 0x38, arg);
        }
    }
label_60:
    return 1;
}
}   // namespace f4m_14021ce80
