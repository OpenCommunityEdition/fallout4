#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x140aa7580
// HUDRadiationMeter::UpdateDisplayObject   hudradiationmeter.cpp:124
namespace f4m_140aa7590 {
// src: reasoned name. An object shut down in two steps.
class TwoStepObject {
public:
    void HUDRadiationMeter_UpdateRadsCounter();  // first step
    void HUDComponentBase_UpdateDisplayObject();  // second step
    void HUDRadiationMeter_UpdateDisplayObject();
};

// Runs both shutdown steps.
void TwoStepObject::HUDRadiationMeter_UpdateDisplayObject()
{
    HUDRadiationMeter_UpdateRadsCounter();
    HUDComponentBase_UpdateDisplayObject();
}
}   // namespace f4m_140aa7590

// @f4 0x140aa7820
// HUDRadiationMeter::SetRadsNumber   hudradiationmeter.cpp:114
namespace f4m_140aa7830 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);
extern unsigned char DAT_142c4bb83[];

extern "C" bool BSStringT_Set(void*, const char*, unsigned long long);
extern "C" bool BSGFxDisplayObject_SetText(void*, void*);

struct StaticString16
{
    uint8_t pad0[0x10];
    const char* m_data;
    const char* c_str() const { return m_data ? m_data : ""; }
    bool empty() const { return m_data == 0; }
};

struct HUDRadiationMeter
{
    uint8_t pad0[0x308];
    StaticString16 CurrentRadsText;

    void SetRadsNumber(StaticString16 const& nextRadsText);
};

void HUDRadiationMeter::SetRadsNumber(StaticString16 const& nextRadsText)
{
    StaticString16& curText = CurrentRadsText;
    const char* next = nextRadsText.c_str();
    const char* cur = curText.c_str();
    if (next)
    {
        if (_stricmp(cur, next) == 0)
            return;
    }
    else if (curText.empty())
        return;
    BSStringT_Set(&curText, nextRadsText.c_str(), 0);
    BSGFxDisplayObject_SetText((uint8_t*)this + 0xf8, (void*)curText.c_str());
}
}   // namespace f4m_140aa7830

// @f4 0x140aa7940
// <lambda_2377c59ee6e39c230e31d0f952df6745>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140aa7950 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2377c59e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aa7950

// @f4 0x140aa79c0
// <lambda_996ec5d64e34502dfcbb338aaf90c154>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140aa79d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_996ec5d6_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aa79d0

// @f4 0x140aa7a50
// <lambda_4ab58f079bba795fad12eff549590f4e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aa7a60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4ab58f07_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140aa7a60

// @f4 0x140aa7aa0
// <lambda_4ab58f079bba795fad12eff549590f4e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aa7ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4ab58f07(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140aa7ab0

// @f4 0x140aa7b20
// <lambda_c3b96594d10136a3f66e6a31e97815c1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aa7b30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c3b96594_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140aa7b30

// @f4 0x140aa7b40
// <lambda_c3b96594d10136a3f66e6a31e97815c1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aa7b50 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_c3b96594(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140aa7b50

// @f4 0x140aa8840
// HUDRadiationMeter::~HUDRadiationMeter
namespace f4m_140aa8850 {
// addr: 0x140aa8850
// src: PC_PDB_2019 0x140aa8850
// src: RTTI HUDRadiationMeter::~HUDRadiationMeter


// Types not in shared headers (flagged Q5, accepted) // src: PC_PDB_2019 0x140aa8850

struct HUDComponentBase_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    void* vtable;
    char pad_8[0xf0];
};

struct BSGFxShaderFXTarget_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    void* vtable;
    char pad_8[0xa8];
};

struct BSTEventSink_ShowingWideSubtitleEvent_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    void* __vftable;
};

struct BSTValueEventSink_ShowingWideSubtitleEvent_140aa8850 : BSTEventSink_ShowingWideSubtitleEvent_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    struct {
        struct {
            char AlignedBuffer;
            bool hasValue;
        } OptionalValue;
        bool EventReceived;
    } EventDataStruct;
    BSSpinLock DataLock;
};

struct BSTEventSink_CurrentRadsDisplayMagnitude_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    void* __vftable;
};

struct BSTValueEventSink_CurrentRadsDisplayMagnitude_140aa8850 : BSTEventSink_CurrentRadsDisplayMagnitude_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    struct __declspec(align(4)) {
        struct __declspec(align(4)) {
            char AlignedBuffer[4];
            bool hasValue;
        } OptionalValue;
        bool EventReceived;
    } EventDataStruct;
    BSSpinLock DataLock;
};

struct BSStaticStringT_16_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    char pMemberString[16];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

struct __declspec(novtable) HUDRadiationMeter_140aa8850 : HUDComponentBase_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    BSGFxShaderFXTarget_140aa8850 RadsNumber_tf;
    BSGFxShaderFXTarget_140aa8850 RADS_tf;
    BSGFxShaderFXTarget_140aa8850 RadsIcon_mc;
    BSStaticStringT_16_140aa8850 CurrentRadsText;
    BSTValueEventSink_CurrentRadsDisplayMagnitude_140aa8850 RadsCount;
    BSTValueEventSink_ShowingWideSubtitleEvent_140aa8850 ShowingWideSubtitle;

    ~HUDRadiationMeter_140aa8850();
};

extern "C" {
    void HUDComponentBase_dtor(HUDRadiationMeter_140aa8850* thisPtr);
    void BSTEventSource_UnregisterSink_2(void* a, void* b);
    void BSTEventSource_UnregisterSink(void* a, void* b);
    void BSGFxShaderFXTarget_dtor(void* thisPtr);
}

extern const unsigned char DAT_142d136a0[];
extern const unsigned char DAT_142d136b8[];
extern const unsigned char DAT_142d18d68[];
extern const unsigned char DAT_142d18d80[];
extern unsigned __int64 DAT_145a601c0;
extern unsigned __int64 DAT_145a65ed8;

HUDRadiationMeter_140aa8850::~HUDRadiationMeter_140aa8850() // src: PC_PDB_2019 0x140aa8850
{
    this->ShowingWideSubtitle.__vftable = (void*)DAT_142d136b8;
    if (DAT_145a601c0 != 0) {
        BSTEventSource_UnregisterSink_2((void*)(DAT_145a601c0 + 0x10), &this->ShowingWideSubtitle);
    }
    if (this->ShowingWideSubtitle.EventDataStruct.OptionalValue.hasValue) {
        this->ShowingWideSubtitle.EventDataStruct.OptionalValue.hasValue = false;
    }
    this->ShowingWideSubtitle.__vftable = (void*)DAT_142d136a0;
    this->RadsCount.__vftable = (void*)DAT_142d18d80;
    if (DAT_145a65ed8 != 0) {
        BSTEventSource_UnregisterSink((void*)(DAT_145a65ed8 + 0x10), &this->RadsCount);
    }
    if (this->RadsCount.EventDataStruct.OptionalValue.hasValue) {
        this->RadsCount.EventDataStruct.OptionalValue.hasValue = false;
    }
    this->RadsCount.__vftable = (void*)DAT_142d18d68;
    char** ppString = &this->CurrentRadsText.pString;
    if (*ppString != nullptr) {
        *ppString = nullptr;
    }
    BSGFxShaderFXTarget_dtor(&this->RadsIcon_mc);
    BSGFxShaderFXTarget_dtor(&this->RADS_tf);
    BSGFxShaderFXTarget_dtor(&this->RadsNumber_tf);
    HUDComponentBase_dtor(this);
}
}   // namespace f4m_140aa8850

// @f4 0x140aa8960
// BSStringT<char,16,FixedLengthMemoryManagementPol>::operator==   bsstring.h:563
namespace f4m_140aa8970 {
// src: PC_PDB_2019 0x140aa8970
// BSStringT<char,16,FixedLengthMemoryManagementPol>::operator==

struct FixedLengthMemoryManagementPol;

extern const char DAT_142c4bb83;

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

template <class T, int N, class P>
class BSStringT {
public:
    char inlineBuf[16];      // base FixedLengthMemoryManagementPol<char,16> storage, +0x00
    char* pString;           // +0x10
    unsigned short sLen;     // +0x18
    unsigned short sMaxLen;  // +0x1A


    bool operator==(BSStringT const& arString) const;
};

bool BSStringT<char, 16, FixedLengthMemoryManagementPol>::operator==(BSStringT const& arString) const {
    const char* rhs = arString.pString ? arString.pString : &DAT_142c4bb83;
    const char* lhs = pString ? pString : &DAT_142c4bb83;
    int result;
    if (rhs)
        result = _stricmp(lhs, rhs);
    else
        result = pString != 0;
    return result == 0;
}
}   // namespace f4m_140aa8970

// @f4 0x140aa89c0
// BSStringT<char,16,FixedLengthMemoryManagementPol>::operator!=   bsstring.h:569
namespace f4m_140aa89d0 {
struct NamedObject_140aa89d0
{
    char pad00[0x10];
    const char* name;       // 0x10

    int Compare(const char* other) const
    {
        const char* mine = name ? name : "";
        if (other)
            return _stricmp(mine, other);
        return name != 0;
    }

    bool BSStringT_op_differs(const NamedObject_140aa89d0* other) const;
};

bool NamedObject_140aa89d0::BSStringT_op_differs(const NamedObject_140aa89d0* other) const
{
    const char* theirs = other->name ? other->name : "";
    return Compare(theirs) != 0;
}
}   // namespace f4m_140aa89d0

// @f4 0x140aa8c60
// HUDRadiationMeter::`scalar deleting destructor'
namespace f4m_140aa8c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDRadiationMeter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDRadiationMeter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDRadiationMeter_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140aa8c70

// @f4 0x140aa8e70
// BSTValueEventSink<CurrentRadsDisplayMagnitude>::CopyEventData   bstvalueevent.h:238
namespace f4m_140aa8e80 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

struct CurrentRadsDisplayMagnitude : public BSTValueEvent<float> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<float> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140aa8e80
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTEventValueData
BSTValueEventSink<CurrentRadsDisplayMagnitude>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140aa8e80

// @f4 0x142a80ec0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a80ed0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a80ed0

// @f4 0x142bcac30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcac40 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bcac40() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bcac40
