#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include "TESForm.h"
#include <stddef.h>
#include <typeinfo>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <atomic>

// @f4 0x140169b00
// TESValueForm::GetFormValue   tesvalueform.cpp:101
namespace f4m_140169b10 {
class Actor;

// src: PC_PDB_2019 (TBO_InstanceData: the per-instance data of an object, a weapon's or armor's)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual int GetValue() const;   // slot 14 (+0x70): name assumed (-1 = none)
};

// src: PC_PDB_2019 (TESValueForm: the gold value component)
class TESValueForm : public BaseFormComponent
{
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apData);

    int iValue;   // 0x8
};

// src: PC_PDB_2019 (MagicItem)
class MagicItem : public TESForm
{
public:
    float GetCost(Actor* apCaster) const;
};

// src: PC_PDB_2019 (TESObjectARMO: its data's value at 0x298)
class TESObjectARMO : public TESForm
{
public:
    char cData[0x298 - sizeof(TESForm)];
    int iValue;   // 0x298: data.value
};

// src: PC_PDB_2019 (TESObjectWEAP: its data's value at 0x2a4)
class TESObjectWEAP : public TESForm
{
public:
    char cData[0x2a4 - sizeof(TESForm)];
    int iValue;   // 0x2a4: weaponData.value
};

// src: PC_PDB_2019 (BGSConstructibleObject: its required items at 0x50)
class BGSConstructibleObject : public TESForm
{
public:
    // A required item: the component form and how many.
    struct RequiredItem
    {
        TESForm* pForm;
        unsigned int uiCount;
    };

    // The required items (BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>).
    struct RequiredItemArray
    {
        class const_iterator
        {
        public:
            explicit const_iterator(const RequiredItem* apCurrent) : pCurrent(apCurrent) {}
            bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
            const_iterator& operator++() { ++pCurrent; return *this; }
            const RequiredItem* operator->() const { return pCurrent; }

            const RequiredItem* pCurrent;
        };

        const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
        const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }

        RequiredItem* pData;       // 0x0
        unsigned int uiCapacity;   // 0x8
        unsigned int uiPad;
        unsigned int uiSize;       // 0x10
    };

    char cData[0x50 - sizeof(TESForm)];
    RequiredItemArray* pRequiredItems;   // 0x50
};

enum
{
    FORM_TYPE_ARMO = 0x1d,
    FORM_TYPE_WEAP = 0x2b,
    FORM_TYPE_COBJ = 0x8f
};

// The gold value of a form: its instance data's value if it has one, else by the form's type (an armor's or weapon's
// value, a constructible object's components' summed value, a magic item's cost, a value component's value); -1 if none.
// src: PC_PDB_2019 0x140169b10
int TESValueForm::GetFormValue(const TESForm* apForm, const TBO_InstanceData* apData)
{
    int iValue = apData ? apData->GetValue() : -1;
    if (iValue == -1 && apForm)
    {
        switch (apForm->cFormType)
        {
        case FORM_TYPE_ARMO:
            iValue = static_cast<const TESObjectARMO*>(apForm)->iValue;
            break;
        case FORM_TYPE_WEAP:
            iValue = static_cast<const TESObjectWEAP*>(apForm)->iValue;
            break;
        case FORM_TYPE_COBJ:
            {
                const BGSConstructibleObject::RequiredItemArray* pItems = static_cast<const BGSConstructibleObject*>(apForm)->pRequiredItems;
                iValue = 0;
                if (pItems)
                {
                    BGSConstructibleObject::RequiredItemArray::const_iterator it = pItems->begin();
                    const BGSConstructibleObject::RequiredItemArray::const_iterator itEnd = pItems->end();
                    for (; it != itEnd; ++it)
                    {
                        const unsigned int uiCount = it->uiCount;
                        iValue += GetFormValue(it->pForm, 0) * uiCount;
                    }
                }
            }
            break;
        default:
            if (apForm->IsMagicItem())
                iValue = static_cast<int>(static_cast<const MagicItem*>(apForm)->GetCost(0));
            else
            {
                const TESValueForm* pValueForm = dynamic_cast<const TESValueForm*>(apForm);
                if (pValueForm)
                    iValue = pValueForm->iValue;
            }
            break;
        }
    }
    return iValue;
}
}   // namespace f4m_140169b10

// @f4 0x140169cb0
// TESValueForm::SaveGame   tesvalueform.cpp:268
namespace f4m_140169cc0 {
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

void TESValueForm_SaveGame(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1b);
    if (!((static_cast<uint8_t>((value61 >> 1)) & 1) == 0)) {
        const uint32_t value231 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
        const uint32_t value311 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
        const uint32_t value371 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
        if (!((value311 + 4) <= value371)) {
            BGSSaveGameBuffer_ExpandBuffer(arg2, (value311 + 4));
        }
        const uint32_t value521 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value521) + value551) = value231;
        *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value311 + 4);
    }
}
}   // namespace f4m_140169cc0

// @f4 0x140169d10
// TESValueForm::LoadGame   tesvalueform.cpp:276
namespace f4m_140169d20 {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);

void TESValueForm_LoadGame(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    if ((static_cast<uint8_t>((value1 >> 1)) & 1) == 0) {
        return;
    }
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x8, 4, 4);
    return;
}
}   // namespace f4m_140169d20

// @f4 0x140169d50
// <lambda_829165e53453c4d401eaa7fb22e51283>::operator()   tesvalueform.cpp:117
namespace f4m_140169d60 {
extern "C" uint32_t TESValueForm_GetFormValue(void* self, uint32_t arg);

extern "C" uint32_t lambda_829165e5_op_call(uint32_t** self, void* arg, uint32_t count)
{
    uint32_t* counter = *self;
    uint32_t value = TESValueForm_GetFormValue(arg, 0);
    counter[0] += value * count;
    return 1;
}
}   // namespace f4m_140169d60

// @f4 0x140169fb0
// BGSTypedFormValuePair::ForEachPair<<lambda_829165e53453c4d401eaa7fb22e51283> >   tesform.h:1571
namespace f4m_140169fc0 {
// addr: 0x140169fc0
// src: reasoned

struct Entry_140169fc0 {
    void* object;
    int32_t count;
    int32_t pad;
};

struct Entries_140169fc0 : BSTArrayHeapAllocator, BSTArrayBase {
    Entry_140169fc0* Begin() {
        Entry_140169fc0* p = 0;
        if (size)
            p = static_cast<Entry_140169fc0*>(data);
        return p;
    }
    Entry_140169fc0* End() {
        Entry_140169fc0* p = 0;
        if (size)
            p = static_cast<Entry_140169fc0*>(data) + size;
        return p;
    }
};

struct Sum_140169fc0 {
    int32_t* total;
    void BGSTypedFormValuePair_ForEachPair(Entries_140169fc0* entries);
};

int32_t TESValueForm_GetFormValue(void* object, uint32_t flags);

void Sum_140169fc0::BGSTypedFormValuePair_ForEachPair(Entries_140169fc0* entries)
{
    if (!entries)
        return;
    Entry_140169fc0* it = entries->Begin();
    Entry_140169fc0* end = entries->End();
    for (; it != end; ++it) {
        int32_t count = it->count;
        auto t1 = it->object;
        int32_t* sum = total;
        uint32_t value = TESValueForm_GetFormValue(t1, 0);
        *sum += value * count;
    }
}
}   // namespace f4m_140169fc0
