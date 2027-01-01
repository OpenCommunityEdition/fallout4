#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1402f0910
// BGSMod::Property::CompareLT<float>   bgsmod_bridge.cpp:47
namespace f4m_1402f0920 {
struct Value
{
    char reserved1[8];
    float component1;
};

bool BGSMod_Property_CompareLT(const Value& left, const Value& right)
{
    return !(left.component1 <= right.component1);
}
}   // namespace f4m_1402f0920

// @f4 0x1402f0920
// BGSMod::Property::CompareLE<float>   bgsmod_bridge.cpp:54
namespace f4m_1402f0930 {
struct Record_1402f0930
{
    unsigned __int64 field00;
    float value;
};

// src: reasoned - reports whether the right float is not greater than the left, including unordered inputs.
bool IsRightFloatNotGreater(const Record_1402f0930* left, const Record_1402f0930* right)
{
    return !(right->value > left->value);
}
}   // namespace f4m_1402f0930

// @f4 0x1402f0930
// BGSMod::Property::CompareGT<float>   bgsmod_bridge.cpp:61
namespace f4m_1402f0940 {
struct Value
{
    char reserved1[8];
    float component1;
};

bool BGSMod_Property_CompareGT(const Value& left, const Value& right)
{
    return !(left.component1 >= right.component1);
}
}   // namespace f4m_1402f0940

// @f4 0x1402f0940
// BGSMod::Property::CompareGE<float>   bgsmod_bridge.cpp:68
namespace f4m_1402f0950 {
struct Record_1402f0950
{
    unsigned __int64 field00;
    float value;
};

// src: reasoned - reports whether the left float is not greater than the right, including unordered inputs.
bool IsLeftFloatNotGreater(const Record_1402f0950* left, const Record_1402f0950* right)
{
    return !(left->value > right->value);
}
}   // namespace f4m_1402f0950

// @f4 0x1402f0970
// BGSMod::Property::CompareEQ<int>   bgsmod_bridge.cpp:33
namespace f4m_1402f0980 {
struct S1402f0980
{
    int unk00;
    int unk04;
    int unk08;
};

bool BGSMod_Property_CompareEQ(const S1402f0980 *a, const S1402f0980 *b)
{
    return b->unk08 == a->unk08;
}
}   // namespace f4m_1402f0980

// @f4 0x1402f0980
// BGSMod::Property::CompareNE<int>   bgsmod_bridge.cpp:40
namespace f4m_1402f0990 {
// Item compared by the id at 0x08.
struct IdItem
{
    void* unk00;
    uint32_t id;  // 0x08
};

// Returns whether the two items have different ids.
bool BGSMod_Property_CompareNE(const IdItem* first, const IdItem* second)
{
    return second->id != first->id;
}
}   // namespace f4m_1402f0990

// @f4 0x1402f0990
// BGSMod::Property::CompareLT<int>   bgsmod_bridge.cpp:47
namespace f4m_1402f09a0 {
struct Record_1402f09a0
{
    unsigned __int64 field00;
    int value;
};

// src: reasoned - compares the signed values in descending order.
bool IsRecordValueGreater(const Record_1402f09a0* left, const Record_1402f09a0* right)
{
    return right->value < left->value;
}
}   // namespace f4m_1402f09a0

// @f4 0x1402f09a0
// BGSMod::Property::CompareLE<int>   bgsmod_bridge.cpp:54
namespace f4m_1402f09b0 {
struct Record_1402f09b0
{
    unsigned __int64 field00;
    int value;
};

// src: reasoned - compares the signed record values in descending inclusive order.
bool IsRecordValueGreaterOrEqual(const Record_1402f09b0* left, const Record_1402f09b0* right)
{
    return right->value <= left->value;
}
}   // namespace f4m_1402f09b0

// @f4 0x1402f09b0
// BGSMod::Property::CompareGT<int>   bgsmod_bridge.cpp:61
namespace f4m_1402f09c0 {
struct Record_1402f09c0
{
    unsigned __int64 field00;
    int value;
};

// src: reasoned - compares the signed record values in ascending order.
bool IsRecordValueLess(const Record_1402f09c0* left, const Record_1402f09c0* right)
{
    return right->value > left->value;
}
}   // namespace f4m_1402f09c0

// @f4 0x1402f09c0
// BGSMod::Property::CompareGE<int>   bgsmod_bridge.cpp:68
namespace f4m_1402f09d0 {
// A comparable engine record: the value tested by this routine sits at offset 8.
struct SortRecord {
    void* unk00;
    int32_t value;
};

// Returns true when the second record's value is not less than the first's.
bool BGSMod_Property_CompareGE(SortRecord* first, SortRecord* second) {
    return second->value >= first->value;
}
}   // namespace f4m_1402f09d0

// @f4 0x1402f09d0
// BGSMod::Property::CompareWithin<int>   bgsmod_bridge.cpp:75
namespace f4m_1402f09e0 {
struct FUN_1402f09e0_Range
{
    uint64_t unk00;
    int32_t  low;   // 0x08
    uint8_t  unk0C[0x1c];
    int32_t  high;  // 0x28
};

// Reasoned: whether the value at 0x08 lies within the range.
struct FUN_1402f09e0_Value
{
    bool BGSMod_Property_CompareWithin(const FUN_1402f09e0_Range* range) const;

    uint64_t unk00;
    int32_t  value; // 0x08
};

bool FUN_1402f09e0_Value::BGSMod_Property_CompareWithin(const FUN_1402f09e0_Range* range) const
{
    if (value >= range->low && value <= range->high)
        return true;
    return false;
}
}   // namespace f4m_1402f09e0

// @f4 0x1402f09f0
// BGSMod::Property::CompareStringEQ<char const *>   bgsmod_bridge.cpp:84
namespace f4m_1402f0a00 {
// Reasoned: an iterator (position at 0x08); compares two iterators (==).
struct FUN_1402f0a00_Iterator
{
    bool BGSMod_Property_CompareStringEQ(const FUN_1402f0a00_Iterator& other) const;

    uint64_t unk00;
    void*    position; // 0x08
};

bool FUN_1402f0a00_Iterator::BGSMod_Property_CompareStringEQ(const FUN_1402f0a00_Iterator& other) const
{
    return other.position == position;
}
}   // namespace f4m_1402f0a00

// @f4 0x1402f0a00
// BGSMod::Property::CompareStringNE<char const *>   bgsmod_bridge.cpp:93
namespace f4m_1402f0a10 {
// Reasoned: an iterator (position at 0x08); compares two iterators (!=).
struct FUN_1402f0a10_Iterator
{
    bool BGSMod_Property_CompareStringNE(const FUN_1402f0a10_Iterator& other) const;

    uint64_t unk00;
    void*    position; // 0x08
};

bool FUN_1402f0a10_Iterator::BGSMod_Property_CompareStringNE(const FUN_1402f0a10_Iterator& other) const
{
    return other.position != position;
}
}   // namespace f4m_1402f0a10

// @f4 0x1402f0a10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1402f0a20 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402f0a20

// @f4 0x1402f0a20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402f0a30 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f0a30

// @f4 0x1402f0a70
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402f0a80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402f0a80

// @f4 0x1402f0ac0
// BGSMod::Property::BridgeI::Compare   bgsmod_bridge.cpp:190
namespace f4m_1402f0ad0 {
// src: PC_PDB_2019 0x1402f0ad0

class TBO_InstanceData;

namespace BGSMod
{

namespace Filter
{
    // The code every filter value carries in its first field. A property value reports the kind of value it
    // holds (a float, an integer or a form); the operator entry of a condition carries the comparison instead.
    enum OP
    {
        kFloat = 0,
        kInt = 1,
        kForm = 2,
        kNone = 0xFF,
        kEqual = 0x80,
        kNotEqual = 0x81,
        kGreater = 0x82,
        kGreaterOrEqual = 0x83,
        kLess = 0x84,
        kLessOrEqual = 0x85,
        kRange = 0x86
    };

    union TypeUnion
    {
        bool     b;
        int32_t  i;
        float    f;
        void*    p;
        uint64_t u;
    };

    // One filter value: the code that tells how uValue is read, and the value itself. A condition is a run
    // of these entries: the value, the operator, and the upper bound of a range operator.
    class Value
    {
    public:
        OP        eOP;
        TypeUnion uValue;
    };

    typedef bool (*CompareFn)(Value arValue, Value const* apOther);
}

namespace Property
{

// The bridge interface: entry 3 is GetPropertyDisplayName and entry 10 GetPropertyValue in the game's
// bridge vtables. The entries this function never reaches are left out.
class BridgeI
{
public:
    virtual void Entry0() = 0;
    virtual void Entry1() = 0;
    virtual void Entry2() = 0;
    virtual char const* GetPropertyDisplayName(unsigned int auiProperty) const = 0;
    virtual void Entry4() = 0;
    virtual void Entry5() = 0;
    virtual void Entry6() = 0;
    virtual void Entry7() = 0;
    virtual void Entry8() = 0;
    virtual void Entry9() = 0;
    virtual bool GetPropertyValue(unsigned int auiProperty, TBO_InstanceData const& arInstance,
                                  BGSMod::Filter::Value& arValue) const = 0;

    bool Compare(unsigned int auiProperty, TBO_InstanceData const* apInstanceMin,
                 BGSMod::Filter::Value const* apItemA) const;
};

// The comparison handlers, by value kind (row) and by operator (column).
extern BGSMod::Filter::CompareFn const BGSMod_Property_Funcs[3][7];

bool BridgeI::Compare(unsigned int auiProperty, TBO_InstanceData const* apInstanceMin,
                      BGSMod::Filter::Value const* apItemA) const
{
    BGSMod::Filter::Value utype;
    utype.eOP = BGSMod::Filter::kNone;
    utype.uValue.u = 0;
    if (GetPropertyValue(auiProperty, *apInstanceMin, utype))
    {
        bool bMatch = false;
        BGSMod::Filter::OP eType = apItemA[0].eOP;
        if (eType == utype.eOP)
        {
            unsigned int uiOp = apItemA[1].eOP;
            if (eType <= BGSMod::Filter::kForm &&
                uiOp >= BGSMod::Filter::kEqual && uiOp <= BGSMod::Filter::kRange)
            {
                BGSMod::Filter::CompareFn pfn = BGSMod_Property_Funcs[eType][uiOp - BGSMod::Filter::kEqual];
                if (pfn)
                    bMatch = pfn(utype, apItemA);
            }
        }
        return bMatch;
    }
    return false;
}

}

}
}   // namespace f4m_1402f0ad0

// @f4 0x1402f0b90
// BGSMod::Property::DoCompare   bgsmod_bridge.cpp:160
namespace f4m_1402f0ba0 {
namespace BGSMod {
struct Property
{
    struct Value
    {
        int32_t iType;
        uint32_t uiData0;
        uint64_t uiData1;
    };
    struct Mod
    {
        int32_t iType;
        uint32_t pad04;
        uint64_t uiData;
        uint32_t uiOp;
    };

    typedef bool (*CompareFunction)(Value aValue, const Mod* apItemA);

    static bool DoCompare(Value aValue, const Mod* apItemA);
};
}

extern BGSMod::Property::CompareFunction BGSMod_Property_Funcs[3][7];

// src: PC_PDB_2019 0x1402f0ba0
bool BGSMod::Property::DoCompare(Value aValue, const Mod* apItemA)
{
    int iType = apItemA->iType;
    if (iType == aValue.iType)
    {
        uint32_t uiOp = apItemA->uiOp;
        if (iType <= 2 && uiOp >= 0x80 && uiOp <= 0x86)
        {
            CompareFunction pfn = BGSMod_Property_Funcs[iType][uiOp - 0x80];
            if (pfn)
                return pfn(aValue, apItemA);
        }
    }
    return false;
}
}   // namespace f4m_1402f0ba0
