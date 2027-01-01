#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <atomic>
#include <type_traits>
#include <stdlib.h>
#include "BSFixedString.h"
#include "TESForm.h"

// @f4 0x140ad99c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ad99d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ad99d0

// @f4 0x140ad9a10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ad9a20 {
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
}   // namespace f4m_140ad9a20

// @f4 0x140ad9a80
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140ad9a90 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140ad9a90

// @f4 0x140ad9ae0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140ad9af0 {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t lambda_8070c6ed_op_call(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace f4m_140ad9af0

// @f4 0x140ada620
// <lambda_ab606b13b4bfb5741054d8316ffc9709>::operator()   hudtargethealthmodel.cpp:100
namespace f4m_140ada630 {
// src: PC_PDB_2019 0x140ada630

template <class T>
struct BSTOptional_140ada630 {
    BSTOptional_140ada630() : m_hasValue(false) {}
    BSTOptional_140ada630(const BSTOptional_140ada630& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }

    T m_value;
    bool m_hasValue;
};

struct Out_140ada630 {
    Out_140ada630(const BSTOptional_140ada630<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140ada630<uint32_t> m_opt;
    bool m_dirty;
};

struct Target_140ada630 {
    uint64_t m_unk00;
    BSTOptional_140ada630<uint32_t> m_opt;
    bool m_dirty;
    BSSpinLock m_lock;
};

class Host_140ada630 {
public:
    Out_140ada630 ReadAndClear_140ada630();
    Target_140ada630* m_target;
};

Out_140ada630 Host_140ada630::ReadAndClear_140ada630() {
    Target_140ada630* t = m_target;
    BSAutoLock<BSSpinLock> guard(t->m_lock);
    Out_140ada630 out(t->m_opt);
    out.m_dirty = t->m_dirty;
    t->m_dirty = false;
    return out;
}
}   // namespace f4m_140ada630

// @f4 0x140ada6d0
// <lambda_07c84d5f62007c1788b48b4dca818fa8>::operator()   hudtargethealthmodel.cpp:101
namespace f4m_140ada6e0 {
uint64_t BSTCachedCalculation_op_call(uint64_t);

uint8_t lambda_07c84d5f_op_call(int64_t *argument1)



{

  int64_t value1;

  

  if (*(int *)(*argument1 + 0xa0) == 0) {

    value1 = BSTCachedCalculation_op_call((uint64_t)(argument1[1]));

    if (*(char *)(value1 + 8) != '\0') {

      value1 = BSTCachedCalculation_op_call((uint64_t)(argument1[1]));

      if (*(char *)(value1 + 4) == '\0') {

        return static_cast<uint8_t>(1);

      }

    }

  }

  return static_cast<uint8_t>(0);

}
}   // namespace f4m_140ada6e0

// @f4 0x140ada730
// <lambda_b43d918144cfba4af110d37f6d4c807e>::operator()   hudtargethealthmodel.cpp:103
namespace f4m_140ada740 {
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct FlagByte {
    uint8_t byte;
    FlagByte& operator=(uint8_t v) { byte = v; return *this; }
};

struct OutputData {
    uint32_t value;
    FlagByte valid;
};


uint32_t * lambda_b43d9181_op_call(int64_t *argument1,uint32_t *argument2)
{
  uint32_t *value1;
  int64_t value2;
  OutputData *out = (OutputData *)argument2;

  value2 = *argument1;
  value1 = (uint32_t *)(value2 + 0x34);
  SpinLockGuard guard((BSSpinLock *)(value1));
  out->valid = 0;
  if (*(char *)(value2 + 0x2c) != '\0') {
    out->value = *(uint32_t *)(value2 + 0x28);
    out->valid = 1;
  }
  *(uint8_t *)(argument2 + 2) = *(uint8_t *)(value2 + 0x30);
  *(uint8_t *)(value2 + 0x30) = 0;

  return argument2;
}
}   // namespace f4m_140ada740

// @f4 0x140ada7d0
// <lambda_6660e3cee2e1b9963147f889588f895b>::operator()   hudtargethealthmodel.cpp:104
namespace f4m_140ada7e0 {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x8.
struct LookupRecord {
    char unk00[0x8];
    uint8_t value;  // 8
};

LookupRecord* BSTCachedCalculation_op_call_2(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x8 of the record found for
// the held key.
uint8_t lambda_6660e3ce_op_call(const LookupHolder* holder)
{
    return BSTCachedCalculation_op_call_2(holder->key)->value;
}
}   // namespace f4m_140ada7e0

// @f4 0x140ada800
// <lambda_399cb6faa05d5cf09e4c0fa2fe83fe98>::operator()   hudtargethealthmodel.cpp:105
namespace f4m_140ada810 {
extern uint32_t BSUntypedPointerHandle_hNull;  // the invalid handle

// src: reasoned name. A handle and whether it is valid.
struct FlaggedHandle {
    uint32_t handle;  // 00
    bool valid;       // 04
};

FlaggedHandle* BSTCachedCalculation_op_call_2(void* source);  // the handle for the source

// src: reasoned name. Holds the source.
struct HandleSourceHolder {
    void* source;  // 00
};

// src: reasoned name (one instance of a condition template). Whether the source's handle is valid and not the
// invalid handle.
bool lambda_399cb6fa_op_call(HandleSourceHolder* holder)
{
    return BSTCachedCalculation_op_call_2(holder->source)->valid && BSTCachedCalculation_op_call_2(holder->source)->handle != BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_140ada810

// @f4 0x140ada860
// <lambda_e1ca7b0c21717b4262cf27f6c91e5194>::operator()   hudtargethealthmodel.cpp:106
namespace f4m_140ada870 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object5* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object4
{
    int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    unsigned char m8; // +0x8
};

struct Object5
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

extern int BSUntypedPointerHandle_hNull;
Object4* BSTCachedCalculation_op_call_2(void*);

bool lambda_e1ca7b0c_op_call(Object* apArg1)
{
    Object3* value4;
    Object3* value;
    Object4* result;
    int value3;
    void* value11;
    Object5* value10;
    Object5* value5;
    Object4* result2;
    Object4* result3;
    if (apArg1->m0->ma0 == 1)
    {
        value4 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            value = apArg1->m8;
            result = (Object4*)BSTCachedCalculation_op_call_2(apArg1->m8->m8);
            value->m0 = result->m8;
            if (value->m1 == 0)
            {
                value3 = result->m8;
                value->m1 = 1;
            }
            value4 = value;
        }
        value11 = value4;
        if (value4->m0 != 0)
        {
            value10 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                value5 = apArg1->m10;
                result2 = (Object4*)BSTCachedCalculation_op_call_2(apArg1->m10->m8);
                unsigned char value9;
                if (result2->m4 != 0)
                {
                    result3 = (Object4*)BSTCachedCalculation_op_call_2(value5->m8);
                    if (result3->m0 == BSUntypedPointerHandle_hNull)
                    {
                        goto L_71;
                    }
                    value9 = 1;
                }
                else
                {
                    L_71: ;
                    value9 = 0;
                }
                value5->m0 = value9;
                if (value5->m1 == 0)
                {
                    value5->m1 = 1;
                }
                value10 = value5;
            }
            if (value10->m0 == 0)
            {
                return true;
            }
            value11 = value10;
        }
    }
    return false;
}
}   // namespace f4m_140ada870

// @f4 0x140ada930
// <lambda_165293f346b74cc072e72bf389c35e33>::operator()   hudtargethealthmodel.cpp:112
namespace f4m_140ada940 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object6* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x9c];
    unsigned char m9c; // +0x9c
    uint8_t pad9d[0x3];
    int ma0; // +0xa0
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object5
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object6
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object7* m8; // +0x8
    void* m10; // +0x10
};

struct Object7
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object8
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    unsigned char m8; // +0x8
};

extern void* DAT_145b5b6d8;
Object8* BSTCachedCalculation_op_call(void*);

bool lambda_165293f3_op_call(Object* apArg1)
{
    Object3* value4;
    Object5* sub;
    Object3* value3;
    Object6* value7;
    Object6* value5;
    if (apArg1->m0->m9c != 0)
    {
        value4 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            sub = (Object5*)&apArg1->m8->m8->m80;
            unsigned char value2;
            if (sub->m10 != 0 && (void*)DAT_145b5b6d8 >= (void*)sub->m8)
            {
                value2 = 1;
            }
            else
            {
                value2 = 0;
            }
            value3 = apArg1->m8;
            apArg1->m8->m0 = value2;
            value3->m1 = 1;
            value4 = value3;
        }
        if (value4->m0 == 0)
        {
            value7 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                value5 = apArg1->m10;
                unsigned char value6;
                if ((apArg1->m10->m8->ma0 == 0 && BSTCachedCalculation_op_call(apArg1->m10->m10)->m8 != 0) && BSTCachedCalculation_op_call(value5->m10)->m4 == 0)
                {
                    value6 = 1;
                }
                else
                {
                    value6 = 0;
                }
                value5->m0 = value6;
                if (value5->m1 == 0)
                {
                    value5->m1 = 1;
                }
                value7 = value5;
            }
            if (!(value7->m0 != 0 || apArg1->m0->ma0 == 2))
            {
                goto L_b9;
            }
        }
        return true;
    }
    L_b9: ;
    return false;
}
}   // namespace f4m_140ada940

// @f4 0x140adaa10
// <lambda_c5b5acc74751226b440a3634d1a93d8b>::operator()   hudtargethealthmodel.cpp:121
namespace f4m_140adaa20 {
// HUDTargetHealthModel.cpp: reads the model's target health under the model's
// spin lock and copies it into the caller's result.
// src: PC_PDB_2019 0x140adaa20

struct HUDTargetHealthModel {
    uint8_t     pad0[0x48];
    uint32_t    health;          // 0x48
    bool        hasHealth;       // 0x4c
    uint8_t     pad4d[3];
    bool        pendingVisible;  // 0x50
    uint8_t     pad51[3];
    BSSpinLock  lock;            // 0x54
};

struct Closure {
    HUDTargetHealthModel* model;
};

struct TargetHealth {
    uint32_t      value;
    volatile bool valid;
    uint8_t       pad5[3];
    bool          visible;
};

TargetHealth* ReadTargetHealth(Closure* self, TargetHealth* out)
{
    BSSpinLock* lock = &self->model->lock;
    HUDTargetHealthModel* model = self->model;

    lock->Lock();
    out->valid = false;
    if (model->hasHealth) {
        out->value = model->health;
        out->valid = true;
    }
    out->visible = model->pendingVisible;
    model->pendingVisible = false;
    if (lock)
        lock->Unlock();
    return out;
}
}   // namespace f4m_140adaa20

// @f4 0x140adaab0
// <lambda_4df57953af3ca9ca31134a26b37202ea>::operator()   hudtargethealthmodel.cpp:123
namespace f4m_140adaac0 {
class LookupGetterKey_140adaac0;

// src: reasoned name. The record the lookup returns; the getter reads its 32-bit field at +0x0.
struct LookupGetterRecord_140adaac0 {
    uint32_t field;  // 0
};

LookupGetterRecord_140adaac0* BSTCachedCalculation_op_call(LookupGetterKey_140adaac0* key);  // finds the record for the key

// src: reasoned name. The 32-bit value handed back.
struct LookupGetterValue_140adaac0 {
    uint32_t value;
};

// src: reasoned name (the class exists only to make the target a member; one instance of a getter template).
class LookupGetter_140adaac0 {
public:
    LookupGetterValue_140adaac0 lambda_4df57953_op_call();

    LookupGetterKey_140adaac0* key;  // 00
};

// Looks the key up and returns the record's field at +0x0.
LookupGetterValue_140adaac0 LookupGetter_140adaac0::lambda_4df57953_op_call()
{
    LookupGetterValue_140adaac0 result;
    result.value = BSTCachedCalculation_op_call(key)->field;
    return result;
}
}   // namespace f4m_140adaac0

// @f4 0x140adaaf0
// <lambda_b540a6ac14bfc19a20875d5f4f9a8dbf>::operator()   hudtargethealthmodel.cpp:124
namespace f4m_140adab00 {
class LookupGetterKey_140adab00;

// src: reasoned name. The record the lookup returns; the getter reads its 32-bit field at +0x0.
struct LookupGetterRecord_140adab00 {
    uint32_t field;  // 0
};

LookupGetterRecord_140adab00* BSTCachedCalculation_op_call_2(LookupGetterKey_140adab00* key);  // finds the record for the key

// src: reasoned name. The 32-bit value handed back.
struct LookupGetterValue_140adab00 {
    uint32_t value;
};

// src: reasoned name (the class exists only to make the target a member; one instance of a getter template).
class LookupGetter_140adab00 {
public:
    LookupGetterValue_140adab00 lambda_b540a6ac_op_call();

    LookupGetterKey_140adab00* key;  // 00
};

// Looks the key up and returns the record's field at +0x0.
LookupGetterValue_140adab00 LookupGetter_140adab00::lambda_b540a6ac_op_call()
{
    LookupGetterValue_140adab00 result;
    result.value = BSTCachedCalculation_op_call_2(key)->field;
    return result;
}
}   // namespace f4m_140adab00

// @f4 0x140adab30
// <lambda_689881a7ac8b4fc8f5f93f5b993a3b5b>::operator()   hudtargethealthmodel.cpp:125
namespace f4m_140adab40 {
class LookupGetterKey_140adab40;

// src: reasoned name. The record the lookup returns; the getter reads its 32-bit field at +0x0.
struct LookupGetterRecord_140adab40 {
    uint32_t field;  // 0
};

LookupGetterRecord_140adab40* BSTCachedCalculation_op_call_3(LookupGetterKey_140adab40* key);  // finds the record for the key

// src: reasoned name. The 32-bit value handed back.
struct LookupGetterValue_140adab40 {
    uint32_t value;
};

// src: reasoned name (the class exists only to make the target a member; one instance of a getter template).
class LookupGetter_140adab40 {
public:
    LookupGetterValue_140adab40 lambda_689881a7_op_call();

    LookupGetterKey_140adab40* key;  // 00
};

// Looks the key up and returns the record's field at +0x0.
LookupGetterValue_140adab40 LookupGetter_140adab40::lambda_689881a7_op_call()
{
    LookupGetterValue_140adab40 result;
    result.value = BSTCachedCalculation_op_call_3(key)->field;
    return result;
}
}   // namespace f4m_140adab40

// @f4 0x140adab70
// <lambda_b6076428a07ee05cbcaf58b9592808c8>::operator()   hudtargethealthmodel.cpp:127
namespace f4m_140adab80 {
extern "C" uint32_t* BSTCachedCalculation_op_call(void* self);
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void* out);

struct FUN_140ab8b40_Struct
{
    uint32_t unk00;
    uint8_t unk04;
    uint64_t unk08;
};

extern "C" void* lambda_b6076428_op_call(FUN_140ab8b40_Struct** self, void* out)
{
    FUN_140ab8b40_Struct* obj = *self;
    if (obj->unk04 == 0) {
        uint32_t* val = BSTCachedCalculation_op_call((void*)obj->unk08);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        obj->unk00 = *val;
        if (obj->unk04 == 0) {
            obj->unk04 = 1;
        }
    }
    *(uint64_t*)out = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(obj, out);
    return out;
}
}   // namespace f4m_140adab80

// @f4 0x140adabe0
// <lambda_773cb59d12b1684b87f2ff5af1ca4804>::operator()   hudtargethealthmodel.cpp:128
namespace f4m_140adabf0 {
struct TargetHandle
{
    uint32_t bits;
};

struct TargetSmartPtr
{
    void* ptr;
};

const TargetHandle& BSTCachedCalculation_op_call_2(void* calculation);
bool BSPointerHandleManagerInterface_GetSmartPointer_2(const TargetHandle* handle, TargetSmartPtr& outPtr);

struct CachedTargetHandle
{
    TargetHandle handle;
    bool hasValue;
    void* sourceCalculation;
};

struct TargetHealthLambda
{
    CachedTargetHandle* cache;

    TargetSmartPtr& lambda_773cb59d_op_call(TargetSmartPtr& outPtr);
};

// src: PC_PDB_2019 0x140adabf0
TargetSmartPtr& TargetHealthLambda::lambda_773cb59d_op_call(TargetSmartPtr& outPtr)
{
    CachedTargetHandle* entry = cache;
    if (!entry->hasValue)
    {
        const TargetHandle& val = BSTCachedCalculation_op_call_2(entry->sourceCalculation);
        if (entry->hasValue)
        {
            entry->handle = val;
        }
        else
        {
            entry->handle = val;
            entry->hasValue = true;
        }
    }

    TargetHandle resolvedHandle = entry->handle;
    outPtr.ptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&resolvedHandle, outPtr);
    return outPtr;
}
}   // namespace f4m_140adabf0

// @f4 0x140adacd0
// <lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76>::operator()   hudtargethealthmodel.cpp:131
namespace f4m_140adace0 {
extern "C" void* BSTCachedCalculation_op_call(void* self);
extern "C" void* BSTCachedCalculation_op_call_4(void* self);

struct FUN_140adace0_Struct {
    void* unk00;
    void* unk08;
};

extern "C" bool lambda_26f1cecd_op_call(FUN_140adace0_Struct* self)
{
    void* a = BSTCachedCalculation_op_call(self->unk00);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(a) + 4) != 0) {
        void* b = BSTCachedCalculation_op_call_4(self->unk08);
        if (*reinterpret_cast<void**>(b) != nullptr) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140adace0

// @f4 0x140adad30
// <lambda_3d5bff639011fd1b561cacfefb8f98cd>::operator()   hudtargethealthmodel.cpp:132
namespace f4m_140adad40 {
extern "C" void* BSTCachedCalculation_op_call_2(void* self);
extern "C" void* BSTCachedCalculation_op_call_5(void* self);

struct FUN_140adace0_Struct {
    void* unk00;
    void* unk08;
};

extern "C" bool lambda_3d5bff63_op_call(FUN_140adace0_Struct* self)
{
    void* a = BSTCachedCalculation_op_call_2(self->unk00);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(a) + 4) != 0) {
        void* b = BSTCachedCalculation_op_call_5(self->unk08);
        if (*reinterpret_cast<void**>(b) != nullptr) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140adad40

// @f4 0x140adad80
// <lambda_aa5ded432fc86a1042d39a3f05d91167>::operator()   hudtargethealthmodel.cpp:134
namespace f4m_140adad90 {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* BSTCachedCalculation_op_call_6(ChainKey* key);    // finds the link for the key
void* GetAsActor_f(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* key;  // 00
};

// src: reasoned name. A link whose first field is its target.
class ChainLink {
public:
    ChainTarget* target;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* lambda_aa5ded43_op_call(const ChainHolder* holder)
{
    return GetAsActor_f(BSTCachedCalculation_op_call_6(holder->key)->target);
}
}   // namespace f4m_140adad90

// @f4 0x140adadb0
// <lambda_d13a873066e753eba496b57c9f9311cd>::operator()   hudtargethealthmodel.cpp:135
namespace f4m_140adadc0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_6(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_6(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool lambda_d13a8730_op_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return GetCached(cache) != 0;
}
}   // namespace f4m_140adadc0

// @f4 0x140adae10
// <lambda_a6951061e1250f5a7767a734a23f344c>::operator()   hudtargethealthmodel.cpp:136
namespace f4m_140adae20 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_6(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

struct FlagsView_2d0 {
    char unk[0x2d0];
    uint32_t flags;  // 2d0
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_6(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
uint32_t lambda_a6951061_op_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return (reinterpret_cast<FlagsView_2d0*>(GetCached(cache))->flags >> 26) & 1;
}
}   // namespace f4m_140adae20

// @f4 0x140adaed0
// <lambda_026517e85a3106eeb83d632ad0db787c>::operator()   hudtargethealthmodel.cpp:138
namespace f4m_140adaee0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_6(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_6(cache->source)));
    }
    return cache->value;
}

class LazyGlobalSource;
extern LazyGlobalSource* pPlayer;  // the object the second value comes from

void* PlayerCharacter_GetActorDoingPlayerCommand(LazyGlobalSource* owner);  // computes the second value

// src: reasoned name. A pointer computed on first use from the global owner.
struct GlobalLazyCache {
    void* value;          // 00
    bool present;         // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(GlobalLazyCache* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the global-sourced cache on first use and returns its value.
inline void* GetCached(GlobalLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, PlayerCharacter_GetActorDoingPlayerCommand(pPlayer));
    }
    return cache->value;
}

// src: reasoned name. A functor comparing two lazily cached objects.
struct TwoLazyCaches {
    HeldLazyCache* first;     // 00
    GlobalLazyCache* second;  // 08
};

// src: reasoned name (one instance of a functor template). Whether both caches hold the same object.
bool lambda_026517e8_op_call(TwoLazyCaches* functor)
{
    HeldLazyCache* first = functor->first;
    GetCached(first);
    return first->value == GetCached(functor->second);
}
}   // namespace f4m_140adaee0

// @f4 0x140adaf60
// <lambda_6ad64a4de17c3ef1bd82c9f81484ea25>::operator()   hudtargethealthmodel.cpp:139
namespace f4m_140adaf70 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_6(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds
bool Actor_GetCanDoFavor(CachedObject* object, bool flag);  // the call

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_6(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool lambda_6ad64a4d_op_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return Actor_GetCanDoFavor(GetCached(cache), true);
}
}   // namespace f4m_140adaf70

// @f4 0x140adafc0
// <lambda_bb52476c30ae785d01a04578a637eacb>::operator()   hudtargethealthmodel.cpp:140
namespace f4m_140adafd0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_6(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_6(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool lambda_bb52476c_op_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0xe0000;
}
}   // namespace f4m_140adafd0

// @f4 0x140adb040
// <lambda_0c5868dc93b69ee67a0d5e8df27a88fa>::operator()   hudtargethealthmodel.cpp:143
namespace f4m_140adb050 {
// The engine types this unit reads. The shared headers do not carry them yet.
struct TESObjectREFR;

struct CachedRef
{
    TESObjectREFR* m_ref;   // 0x00
};

struct Actor
{
    uint8_t  m_gap00[0x2D0];   // 0x0000
    uint32_t m_flags;          // 0x2D0

    bool GetCanDoFavor(bool a_wantToDoFavor) const;
};

extern bool lambda_026517e8_op_call(const void* a_calc);
extern Actor* GetAsActor_f(TESObjectREFR* a_ref);

struct SubjectCache;   // the memoised subject reference, computed out of line

extern CachedRef* BSTCachedCalculation_op_call_6(SubjectCache* a_cache);

// The storage the external first calculation reads.
struct FirstCalc
{
    const void* m_state;   // 0x00
};

// True when the external test passes; computed at most once.
struct FirstCache
{
    bool      m_value;      // 0x00
    bool      m_valid;      // 0x01
    uint8_t   m_gap02[6];   // 0x02
    FirstCalc m_calc;       // 0x08

    __forceinline bool& operator()()
    {
        if (!m_valid)
        {
            m_value = lambda_026517e8_op_call(&m_calc);
            if (!m_valid)
                m_valid = true;
        }
        return m_value;
    }
};

// The target actor, resolved at most once.
struct TargetActorCache
{
    Actor*        m_actor;      // 0x00
    bool          m_valid;      // 0x08
    uint8_t       m_gap09[7];   // 0x09
    SubjectCache* m_subject;    // 0x10

    __forceinline Actor*& operator()()
    {
        if (!m_valid)
        {
            m_actor = GetAsActor_f(BSTCachedCalculation_op_call_6(m_subject)->m_ref);
            if (!m_valid)
                m_valid = true;
        }
        return m_actor;
    }
};

// True when the target carries the flag tested by bit 26; computed at most once.
struct TargetFlagCache
{
    bool              m_value;    // 0x00
    bool              m_valid;    // 0x01
    uint8_t           m_gap02[6]; // 0x02
    TargetActorCache* m_target;   // 0x08

    __forceinline bool& operator()()
    {
        if (!m_valid)
        {
            m_value = ((*m_target)()->m_flags >> 26) & 1;
            if (!m_valid)
                m_valid = true;
        }
        return m_value;
    }
};

// True when the player may do a favour for the target; computed at most once.
struct TargetFavorCache
{
    bool              m_value;    // 0x00
    bool              m_valid;    // 0x01
    uint8_t           m_gap02[6]; // 0x02
    TargetActorCache* m_target;   // 0x08

    __forceinline bool& operator()()
    {
        if (!m_valid)
        {
            m_value = (*m_target)()->GetCanDoFavor(true);
            if (!m_valid)
                m_valid = true;
        }
        return m_value;
    }
};

// What the callback captured: the three memoised tests.
struct TargetTests
{
    FirstCache*       m_first;   // 0x00
    TargetFlagCache*  m_flag;    // 0x08
    TargetFavorCache* m_favor;   // 0x10
};

// src: PC_PDB_2019 0x140adb050
bool lambda_0c5868dc_op_call(TargetTests* a_self)
{
    return (*a_self->m_first)() || (*a_self->m_flag)() || (*a_self->m_favor)();
}
}   // namespace f4m_140adb050

// @f4 0x140adb170
// <lambda_1dcd6e1e5281972194c87923107ad740>::operator()   hudtargethealthmodel.cpp:144
namespace f4m_140adb180 {
// The lazily resolved first value.  src: reasoned name
struct LazyFirst
{
    uint8_t m_bValue;       // 0x00
    uint8_t m_bValid;       // 0x01
    uint8_t m_auUnk002[6];  // 0x02
    uint8_t m_kData[0x20];  // 0x08
};

// The inner record behind the second value.  src: reasoned name
struct InnerRecord
{
    void* m_pValue;         // 0x00
    uint8_t m_bValid;       // 0x08
    uint8_t m_auUnk009[7];  // 0x09
    void* m_pHandle;        // 0x10
};

// The lazily resolved second value.  src: reasoned name
struct LazySecond
{
    uint8_t m_bValue;       // 0x00
    uint8_t m_bValid;       // 0x01
    uint8_t m_auUnk002[6];  // 0x02
    InnerRecord* m_pInner;  // 0x08
};

// The object with the flags at 0x130.  src: reasoned name
struct FlaggedObject
{
    uint8_t m_auUnk000[0x130];
    uint32_t m_uiFlags;     // 0x130
};

// The owning object.  src: reasoned name
struct OwnerObject
{
    LazyFirst* m_pFirst;    // 0x00
    LazySecond* m_pSecond;  // 0x08
};

// Resolves the first lazy value.  src: reasoned name
extern "C" uint8_t lambda_0c5868dc_op_call(void* pData);

// Resolves the inner handle.  src: reasoned name
extern "C" void** BSTCachedCalculation_op_call_6(void* pHandle);

// Resolves the flagged object.  src: reasoned name
extern "C" FlaggedObject* GetAsActor_f(void* pValue);

// Tests both lazily resolved values.  src: reasoned name
bool lambda_1dcd6e1e_op_call(OwnerObject* pOwner)
{
    LazyFirst* pFirst = pOwner->m_pFirst;
    if (!pFirst->m_bValid)
    {
        pFirst->m_bValue = lambda_0c5868dc_op_call(pFirst->m_kData);
        if (!pFirst->m_bValid)
            pFirst->m_bValid = 1;
    }
    if (!pFirst->m_bValue)
        goto fail;

    LazySecond* pSecond = pOwner->m_pSecond;
    if (!pSecond->m_bValid)
    {
        InnerRecord* pInner = pSecond->m_pInner;
        if (!pInner->m_bValid)
        {
            pInner->m_pValue = GetAsActor_f(*BSTCachedCalculation_op_call_6(pInner->m_pHandle));
            if (!pInner->m_bValid)
                pInner->m_bValid = 1;
        }

        FlaggedObject* pValue = (FlaggedObject*)pInner->m_pValue;
        pSecond->m_bValue = (pValue->m_uiFlags & 0x1E0000) == 0xE0000;
        if (!pSecond->m_bValid)
            pSecond->m_bValid = 1;
    }
    if (!pSecond->m_bValue)
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace f4m_140adb180

// @f4 0x140adb240
// <lambda_0decbe5db9670466415220d42eed41b6>::operator()   hudtargethealthmodel.cpp:145
namespace f4m_140adb250 {
struct EventData_140aded30
{
    uint8_t pad0[4];
    uint8_t valid;
};

struct BSTOptional_EventData_140aded30
{
    EventData_140aded30 data;
};

struct TargetNode_140adb250
{
    uint8_t pad0[0x1a];
    uint8_t kind;
};

struct TargetCache_140adb250
{
    bool value;
    uint8_t initialized;
    uint8_t pad02[6];
    void* source;
};

struct LambdaContext_140adb250
{
    void* sink;
    void* calculation;
    TargetCache_140adb250* cache;
};

extern "C" BSTOptional_EventData_140aded30* BSTCachedCalculation_op_call_3(void* sink);
extern "C" void* BSTCachedCalculation_op_call_6(void* calculation);
extern "C" bool lambda_1dcd6e1e_op_call(void* source);

// src: PC_PDB_2019 0x140adb250
bool lambda_0decbe5db9670466415220d42eed41b6_operator(LambdaContext_140adb250* self)
{
    if (BSTCachedCalculation_op_call_3(self->sink)->data.valid == 0)
        goto fail;

    if (*(void**)BSTCachedCalculation_op_call_6(self->calculation) == nullptr)
        goto fail;

    TargetNode_140adb250* node = (TargetNode_140adb250*)*(void**)BSTCachedCalculation_op_call_6(self->calculation);
    TargetNode_140adb250* matched = node->kind == 0x41 ? node : nullptr;
    if (matched == nullptr)
        goto fail;

    TargetCache_140adb250* cache = self->cache;
    if (cache->initialized == 0)
    {
        bool result = lambda_1dcd6e1e_op_call(&cache->source);
        cache->value = result;
        if (cache->initialized == 0)
            cache->initialized = 1;
    }

    if (cache->value == 0)
        goto fail;

    return true;

fail:
    return false;
}
}   // namespace f4m_140adb250

// @f4 0x140adb2f0
// <lambda_80ecd6738a783c80c41aaeeb489e71f4>::operator()   hudtargethealthmodel.cpp:148
namespace f4m_140adb300 {
struct UnkFlagResult
{
    uint32_t unk00;
    bool set;
};

struct UnkHandle
{
    void* ptr;
};

UnkFlagResult* BSTCachedCalculation_op_call(void* object);
UnkHandle* BSTCachedCalculation_op_call_4(void* object);
UnkFlagResult* BSTCachedCalculation_op_call_2(void* object);
UnkHandle* BSTCachedCalculation_op_call_5(void* object);
UnkHandle* BSTCachedCalculation_op_call_6(void* object);
bool lambda_0decbe5d_op_call(void* data);

// Lazily evaluated condition: computed on first query, then cached.
struct UnkConditionA
{
    bool value;
    bool evaluated;
    void* flagSource;
    void* handleSource;

    bool Evaluate() const
    {
        if (BSTCachedCalculation_op_call(flagSource)->set && BSTCachedCalculation_op_call_4(handleSource)->ptr != 0)
            return true;
        return false;
    }

    bool Get()
    {
        if (!evaluated)
        {
            value = Evaluate();
            if (!evaluated)
                evaluated = true;
        }
        return value;
    }
};

struct UnkConditionB
{
    bool value;
    bool evaluated;
    void* flagSource;
    void* handleSource;

    bool Evaluate() const
    {
        if (BSTCachedCalculation_op_call_2(flagSource)->set && BSTCachedCalculation_op_call_5(handleSource)->ptr != 0)
            return true;
        return false;
    }

    bool Get()
    {
        if (!evaluated)
        {
            value = Evaluate();
            if (!evaluated)
                evaluated = true;
        }
        return value;
    }
};

struct UnkConditionC
{
    bool value;
    bool evaluated;
    uint64_t data;

    bool Get()
    {
        if (!evaluated)
        {
            value = lambda_0decbe5d_op_call(&data);
            if (!evaluated)
                evaluated = true;
        }
        return value;
    }
};

struct UnkConditionSet
{
    UnkConditionA* first;
    UnkConditionB* second;
    UnkConditionC* third;
    void* handleSourceA;
    void* handleSourceB;
};

uint32_t lambda_80ecd673_op_call(UnkConditionSet* set)
{
    uint32_t result = 3;
    if (set->first->Get())
        return 0;
    if (set->second->Get())
    {
        if (!set->third->Get() || BSTCachedCalculation_op_call_5(set->handleSourceA)->ptr != BSTCachedCalculation_op_call_6(set->handleSourceB)->ptr)
            return 1;
    }
    if (set->third->Get())
        result = 2;
    return result;
}
}   // namespace f4m_140adb300

// @f4 0x140adb470
// <lambda_ebed50ea2226a122736c4908991c3de8>::operator()   hudtargethealthmodel.cpp:167
namespace f4m_140adb480 {
struct Source_140adb480;
int lambda_80ecd673_op_call(Source_140adb480* source);

struct Cache_140adb480 {
    int value;                  // 0x00
    bool valid;                 // 0x04
    Source_140adb480* source;   // 0x08
};

struct Limit_140adb480 {
    char pad[0xa0];
    int limit;                  // 0xa0
};

struct Check_140adb480 {
    Cache_140adb480* cache;     // 0x00
    Limit_140adb480* limit;     // 0x08
};

bool lambda_ebed50ea_op_call(Check_140adb480* self)
{
    Cache_140adb480* cache = self->cache;
    if (!cache->valid) {
        cache->value = lambda_80ecd673_op_call(cache->source);
        if (!cache->valid)
            cache->valid = true;
    }
    return cache->value <= self->limit->limit;
}
}   // namespace f4m_140adb480

// @f4 0x140adb4e0
// <lambda_bf636fe8b821fab1baf9a941dda72909>::operator()   hudtargethealthmodel.cpp:170
namespace f4m_140adb4f0 {
// src: PDB 1.10.155 0x140adb4f0 (function name and captures; class, struct, member, method and layout of the
// stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class TESObjectREFR;

struct PlayerActivatePickRefEvent;
struct PlayerAutoAimActorEvent;
struct VATSCommandTargetEvent;

// src: PDB 1.10.155 (enumeration EnemyHealthTargetType)
enum EnemyHealthTargetType
{
    VATS = 0,
    AUTO_AIM = 1,
    ACTIVATE = 2,
    NO_TARGET = 3
};

// src: PDB 1.10.155 (class template, member)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), the null handle: one instance of a class-template static the
// shared map does not name, read through its placeholder
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;

// src: PDB 1.10.155 (class template instance, base, the constructors and the assignments)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
    BSPointerHandle(const Handle& arHandle) : Handle(arHandle) {}
    BSPointerHandle(unsigned int auiBits) { this->iBits = auiBits; }

    const BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        this->iBits = arHandle.iBits;
        return *this;
    }

    const BSPointerHandle& operator=(const Handle& arHandle)
    {
        this->iBits = arHandle.iBits;
        return *this;
    }

    const BSPointerHandle& operator=(unsigned int auiBits)
    {
        this->iBits = auiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (class template, the buffer, the flag and the accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type AlignedBuffer;   // 00
    bool hasValue;
};

template <class TEvent>
class BSTValueEventSink;

// src: PDB 1.10.155 (class template instance, the nested class BSTEventValueData: its members and QValue)
template <>
class BSTValueEventSink<VATSCommandTargetEvent>
{
public:
    class BSTEventValueData
    {
    public:
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& QValue() const { return OptionalValue.QValue(); }

        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > OptionalValue;   // 00
        bool EventReceived;                                                                           // 08
    };
};

// src: PDB 1.10.155 (class template instance, the nested class BSTEventValueData: its members and QValue)
template <>
class BSTValueEventSink<PlayerAutoAimActorEvent>
{
public:
    class BSTEventValueData
    {
    public:
        const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& QValue() const { return OptionalValue.QValue(); }

        BSTOptional<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > OptionalValue;   // 00
        bool EventReceived;                                                                    // 08
    };
};

// src: PDB 1.10.155 (class template instance, the nested class BSTEventValueData: its members and QValue)
template <>
class BSTValueEventSink<PlayerActivatePickRefEvent>
{
public:
    class BSTEventValueData
    {
    public:
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& QValue() const { return OptionalValue.QValue(); }

        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > OptionalValue;   // 00
        bool EventReceived;                                                                           // 08
    };
};

template <class TFunctor>
class BSTCachedCalculation;

class lambda_019abd0bc022d0a18453230dafb8e532;
class lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76;
class lambda_3d5bff639011fd1b561cacfefb8f98cd;
class lambda_0decbe5db9670466415220d42eed41b6;
class lambda_773cb59d12b1684b87f2ff5af1ca4804;
class lambda_ba98617837fa1a780a8bad2ae1e3d4b8;
class lambda_ab606b13b4bfb5741054d8316ffc9709;
class lambda_b43d918144cfba4af110d37f6d4c807e;
class lambda_c5b5acc74751226b440a3634d1a93d8b;
class HUDTargetHealthModel;

// The lambda of another function in this unit, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda returning the next target type: its captures and its call operator)
class lambda_80ecd6738a783c80c41aaeeb489e71f4
{
public:
    EnemyHealthTargetType operator()() const;

    BSTCachedCalculation<lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76>& hasVatsTarget;
    BSTCachedCalculation<lambda_3d5bff639011fd1b561cacfefb8f98cd>& hasAutoAimTarget;
    BSTCachedCalculation<lambda_0decbe5db9670466415220d42eed41b6>& hasActivateTarget;
    BSTCachedCalculation<lambda_773cb59d12b1684b87f2ff5af1ca4804>& spAutoAimTarget;
    BSTCachedCalculation<lambda_ba98617837fa1a780a8bad2ae1e3d4b8>& spActivateTarget;
};

// lambda_80ecd6738a783c80c41aaeeb489e71f4::operator() (src: PDB 1.10.155): the shared map has no name at this address.
EnemyHealthTargetType lambda_80ecd673_op_call(const lambda_80ecd6738a783c80c41aaeeb489e71f4& arFunctor);

// The lambda of this function's cached calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the next-possible-type calculation: its capture and its call operator)
class lambda_019abd0bc022d0a18453230dafb8e532
{
public:
    EnemyHealthTargetType operator()() const { return lambda_80ecd673_op_call(nextTargetTypeCandidate); }

    lambda_80ecd6738a783c80c41aaeeb489e71f4& nextTargetTypeCandidate;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_019abd0bc022d0a18453230dafb8e532> : protected BSTOptional<EnemyHealthTargetType>
{
public:
    EnemyHealthTargetType& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_019abd0bc022d0a18453230dafb8e532 Functor;   // 08
};

// src: PDB 1.10.155 (the vats event functor lambda: its capture and its call operator)
class lambda_ab606b13b4bfb5741054d8316ffc9709
{
public:
    BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData operator()() const;

    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member)
template <>
class BSTCachedCalculation<lambda_ab606b13b4bfb5741054d8316ffc9709>
    : protected BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>
{
public:
    // BSTCachedCalculation<lambda_ab606b13b4bfb5741054d8316ffc9709>::operator() (src: PDB 1.10.155): the shared map's
    // only name at this address is a placeholder.
    BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData& BSTCachedCalculation_op_call();

    lambda_ab606b13b4bfb5741054d8316ffc9709 Functor;   // 10
};

// The lambda of the vats-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the vats-target calculation: its capture and its call operator)
class lambda_4df57953af3ca9ca31134a26b37202ea
{
public:
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > operator()() const { return copyVatsEvent.BSTCachedCalculation_op_call().QValue(); }

    BSTCachedCalculation<lambda_ab606b13b4bfb5741054d8316ffc9709>& copyVatsEvent;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_4df57953af3ca9ca31134a26b37202ea>
    : protected BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_4df57953af3ca9ca31134a26b37202ea Functor;   // 08
};

// src: PDB 1.10.155 (the auto-aim event functor lambda: its capture and its call operator)
class lambda_b43d918144cfba4af110d37f6d4c807e
{
public:
    BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData operator()() const;

    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member)
template <>
class BSTCachedCalculation<lambda_b43d918144cfba4af110d37f6d4c807e>
    : protected BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>
{
public:
    // BSTCachedCalculation<lambda_b43d918144cfba4af110d37f6d4c807e>::operator() (src: PDB 1.10.155): the shared map's
    // only name at this address is a placeholder.
    BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData& BSTCachedCalculation_op_call_2();

    lambda_b43d918144cfba4af110d37f6d4c807e Functor;   // 10
};

// The lambda of the auto-aim-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the auto-aim-target calculation: its capture and its call operator)
class lambda_b540a6ac14bfc19a20875d5f4f9a8dbf
{
public:
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > operator()() const { return copyAutoAimEvent.BSTCachedCalculation_op_call_2().QValue(); }

    BSTCachedCalculation<lambda_b43d918144cfba4af110d37f6d4c807e>& copyAutoAimEvent;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_b540a6ac14bfc19a20875d5f4f9a8dbf> : protected BSTOptional<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_b540a6ac14bfc19a20875d5f4f9a8dbf Functor;   // 08
};

// src: PDB 1.10.155 (the activate event functor lambda: its capture and its call operator)
class lambda_c5b5acc74751226b440a3634d1a93d8b
{
public:
    BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData operator()() const;

    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member)
template <>
class BSTCachedCalculation<lambda_c5b5acc74751226b440a3634d1a93d8b>
    : protected BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>
{
public:
    // BSTCachedCalculation<lambda_c5b5acc74751226b440a3634d1a93d8b>::operator() (src: PDB 1.10.155): the shared map's
    // only name at this address is a placeholder.
    BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData& BSTCachedCalculation_op_call_3();

    lambda_c5b5acc74751226b440a3634d1a93d8b Functor;   // 10
};

// The lambda of the activate-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the activate-target calculation: its capture and its call operator)
class lambda_689881a7ac8b4fc8f5f93f5b993a3b5b
{
public:
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > operator()() const { return copyActivateEvent.BSTCachedCalculation_op_call_3().QValue(); }

    BSTCachedCalculation<lambda_c5b5acc74751226b440a3634d1a93d8b>& copyActivateEvent;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_689881a7ac8b4fc8f5f93f5b993a3b5b>
    : protected BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_689881a7ac8b4fc8f5f93f5b993a3b5b Functor;   // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside HUDTargetHealthModel::UpdateHUDModel: its captures in their order and its call operator)
class lambda_bf636fe8b821fab1baf9a941dda72909
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > operator()() const;

    BSTCachedCalculation<lambda_019abd0bc022d0a18453230dafb8e532>& nextPossibleType;
    BSTCachedCalculation<lambda_4df57953af3ca9ca31134a26b37202ea>& hVatsTarget;
    BSTCachedCalculation<lambda_b540a6ac14bfc19a20875d5f4f9a8dbf>& hAutoAimTarget;
    BSTCachedCalculation<lambda_689881a7ac8b4fc8f5f93f5b993a3b5b>& hActivateTarget;
};

// src: PDB 1.10.155 0x140adb4f0 (the lambda's call operator)
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > lambda_bf636fe8b821fab1baf9a941dda72909::operator()() const
{
    // Q14: the handle the lambda returns, kept for the bytes (the PDB lists no such local)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget = BSUntypedPointerHandle_hNull;
    switch (nextPossibleType())
    {
    case VATS:
        hTarget = hVatsTarget();
        break;

    case AUTO_AIM:
        hTarget = hAutoAimTarget();
        break;

    case ACTIVATE:
        hTarget = hActivateTarget();
        break;
    }
    return hTarget;
}
}   // namespace f4m_140adb4f0

// @f4 0x140adb5b0
// <lambda_fc4892b8dd79df846bd920ec7491852e>::operator()   hudtargethealthmodel.cpp:193
namespace f4m_140adb5c0 {
template <class T>
class BSTOptional
{
public:
	T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
	const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

	int HasEqualValue(const T& arValue) const
	{
		if (hasValue && Value() == arValue)
			return 1;
		return 0;
	}

	bool SetValueIfDifferent(const T& arValue)
	{
		uint8_t bSame = HasEqualValue(arValue);
		bool bDifferent = bSame == 0;
		if (bDifferent)
		{
			if (hasValue)
			{
				Value() = arValue;
			}
			else
			{
				T* pValue = &Value();
				*pValue = arValue;
				hasValue = true;
			}
		}
		return bDifferent;
	}

	typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type AlignedBuffer;
	bool hasValue;
};

// Target identity reported by the health meter.
struct TargetValue
{
	TargetValue() {}

	bool operator==(const TargetValue& arOther) const { return uiValue == arOther.uiValue; }

	uint32_t uiValue;
};

struct HUDTargetHealthModel
{
	const void* const* vtable;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
	uint64_t unk60;
	uint64_t unk68;
	uint64_t unk70;
	uint64_t unk78;
	uint64_t unk80;
	uint64_t unk88;
	uint64_t unk90;
	BSTOptional<TargetValue> kTarget;  // 98
};

struct CachedVisibility
{
	const bool& BSTCachedCalculation_op_call_7();
};

struct TargetValueGetter
{
	TargetValue lambda_bf636fe8_op_call() const;
};

struct UpdateTargetClosure
{
	CachedVisibility* pVisible;
	HUDTargetHealthModel* pModel;
	const TargetValueGetter* pGetTarget;

	bool lambda_fc4892b8_op_call() const;
};

// Refreshes the cached target when the meter is visible; true if it changed.
bool UpdateTargetClosure::lambda_fc4892b8_op_call() const
{
	return pVisible->BSTCachedCalculation_op_call_7() && pModel->kTarget.SetValueIfDifferent(pGetTarget->lambda_bf636fe8_op_call());
}
}   // namespace f4m_140adb5c0

// @f4 0x140adb650
// <lambda_bf069a7c8ec8c216d9da7291f1c17014>::operator()   hudtargethealthmodel.cpp:195
namespace f4m_140adb660 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void BSPointerHandleManagerInterface_GetSmartPointer(unsigned __int64);

Arg1* lambda_bf069a7c_op_call(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u0;
	apArg1->u0 = 0;
	BSPointerHandleManagerInterface_GetSmartPointer(v0 + 0x98);
	return apArg1;
}
}   // namespace f4m_140adb660

// @f4 0x140adb690
// <lambda_5537029308285350b9ffb8471d0feb65>::operator()   hudtargethealthmodel.cpp:196
namespace f4m_140adb6a0 {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* BSTCachedCalculation_op_call_8(ChainKey* key);    // finds the link for the key
void* GetAsActor_f(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* key;  // 00
};

// src: reasoned name. A link whose first field is its target.
class ChainLink {
public:
    ChainTarget* target;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* lambda_55370293_op_call(const ChainHolder* holder)
{
    return GetAsActor_f(BSTCachedCalculation_op_call_8(holder->key)->target);
}
}   // namespace f4m_140adb6a0

// @f4 0x140adb6c0
// <lambda_dbafc51c4bc80cc4db01433a466f7691>::operator()   hudtargethealthmodel.cpp:198
namespace f4m_140adb6d0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_8(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_8(cache->source)));
    }
    return cache->value;
}

class LazyGlobalSource;
extern LazyGlobalSource* pPlayer;  // the second argument

bool Actor_IsInCombatWithActor(CachedObject* object, LazyGlobalSource* owner);  // the test

// src: reasoned name (one instance of a functor template). Tests the lazily cached object with the global owner
// (read before the cache is filled).
bool lambda_dbafc51c_op_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    LazyGlobalSource* owner = pPlayer;
    return Actor_IsInCombatWithActor(GetCached(cache), owner);
}
}   // namespace f4m_140adb6d0

// @f4 0x140adb730
// <lambda_dd470f018b17e399d77ea618e82f2ec9>::operator()   hudtargethealthmodel.cpp:199
namespace f4m_140adb740 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_8(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_8(cache->source)));
    }
    return cache->value;
}

class LazyGlobalSource;
extern LazyGlobalSource* pPlayer;  // the second argument

bool Actor_GetHostileToActor(CachedObject* object, LazyGlobalSource* owner);  // the test

// src: reasoned name (one instance of a functor template). Tests the lazily cached object with the global owner
// (read before the cache is filled).
bool lambda_dd470f01_op_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    LazyGlobalSource* owner = pPlayer;
    return Actor_GetHostileToActor(GetCached(cache), owner);
}
}   // namespace f4m_140adb740

// @f4 0x140adb7a0
// <lambda_3c71c23d98439dedd5bd28defcc5be83>::operator()   hudtargethealthmodel.cpp:202
namespace f4m_140adb7b0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_8(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

class VirtualView_192 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual bool Call(bool flag);  // C0 (reasoned name)
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_8(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool lambda_3c71c23d_op_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return reinterpret_cast<VirtualView_192*>(GetCached(cache))->Call(true);
}
}   // namespace f4m_140adb7b0

// @f4 0x140adb940
// <lambda_b80b673924f6b64da18168ca8a69b3fe>::operator()   hudtargethealthmodel.cpp:206
namespace f4m_140adb950 {
extern int32_t DAT_14377c550;  // the threshold

int32_t lambda_0369d940_op_call(void* part);  // computes the value

// src: reasoned name. A value computed once from the part at +8, and whether it has been.
struct LazyLevel {
    int32_t value;  // 00
    bool isSet;     // 04
    char unk05[3];
    char part[8];   // 08
};

// src: reasoned name. A functor holding the lazy value.
struct LazyLevelHolder {
    LazyLevel* lazy;  // 00
};

// src: reasoned name (one instance of a condition template). Computes the value the first time; whether its size is
// above the threshold.
bool lambda_b80b6739_op_call(LazyLevelHolder* holder)
{
    LazyLevel* lazy = holder->lazy;
    if (!lazy->isSet) {
        lazy->value = lambda_0369d940_op_call(lazy->part);
        if (!lazy->isSet) {
            lazy->isSet = true;
        }
    }
    return abs(lazy->value) > DAT_14377c550;
}
}   // namespace f4m_140adb950

// @f4 0x140adb9a0
// <lambda_fccb8c665e25e36fad0430cbe0fdf2ff>::operator()   hudtargethealthmodel.cpp:207
namespace f4m_140adb9b0 {
extern "C" void* BSTSingletonImplicit_QInstance(void* self);
extern "C" void* BSTCachedCalculation_op_call_8(void* self);
extern "C" void* GetAsActor_f(void* self);
extern "C" void Actor_IsActorValueDamaged(void* a, void* b);

struct Cls_140adb9b0 {
    void* unk00;
    uint8_t unk08;
};

extern "C" void lambda_fccb8c66_op_call(Cls_140adb9b0* self)
{
    void* r = BSTSingletonImplicit_QInstance(self);
    Cls_140adb9b0* p = static_cast<Cls_140adb9b0*>(self->unk00);
    void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0xd8);
    if (p->unk08 == 0) {
        void* q = BSTCachedCalculation_op_call_8(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10));
        void* v = GetAsActor_f(*reinterpret_cast<void**>(q));
        p->unk00 = v;
        if (p->unk08 == 0) {
            p->unk08 = 1;
        }
    }
    Actor_IsActorValueDamaged(p->unk00, rdi);
}
}   // namespace f4m_140adb9b0

// @f4 0x140adba60
// <lambda_711500ec9a162c2d676cc6c09b6c51ad>::operator()   hudtargethealthmodel.cpp:209
namespace f4m_140adba70 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_8(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

class VirtualView_92 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual bool Call();  // 5C (reasoned name)
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_8(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool lambda_711500ec_op_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return reinterpret_cast<VirtualView_92*>(GetCached(cache))->Call();
}
}   // namespace f4m_140adba70

// @f4 0x140adbad0
// <lambda_3e26f1f29adf93da17a205404a826aa4>::operator()   hudtargethealthmodel.cpp:212
namespace f4m_140adbae0 {
// The cached id record held by the object.  src: reasoned name
struct CachedId {
    uint32_t id;      // 0x00
    uint8_t cached;   // 0x04
};

// The object compared against the cached id.  src: reasoned name
struct ComparedObject {
    unsigned char unknown00[0x98];  // 0x00
    uint32_t field98;               // 0x98
};

// The owning object.  src: reasoned name
struct OwnerObject {
    CachedId* cachedId;         // 0x00
    ComparedObject* compared;   // 0x08
    void* handle;               // 0x10
};

// The singleton the id comes from.  src: reasoned name
struct IdSource {
    unsigned char unknown00[0x14];  // 0x00
    uint32_t field14;               // 0x14
};

// A node of the chain the final predicate walks.  src: reasoned name
struct ChainNode {
    unsigned char unknown000[0xb0];  // 0x000
    ChainNode* parent;               // 0x0b0
    uint32_t flags;                  // 0x0b8
};

extern "C" IdSource* DAT_1458ceb30;
extern "C" ChainNode** BSTCachedCalculation_op_call_9(void* handle);
extern "C" bool BGSScene_QPlayerDialogueScene(ChainNode* node);

// Checks that the cached id matches the compared object and that the chain node
// derived from the handle is flagged.  src: reasoned name
bool CheckCachedNode(OwnerObject* self)
{
    ComparedObject* compared = self->compared;
    CachedId* cached = self->cachedId;
    if (!cached->cached) {
        self->cachedId->id = DAT_1458ceb30->field14;
        cached->cached = 1;
    }
    if (cached->id != compared->field98)
        return false;
    if (*BSTCachedCalculation_op_call_9(self->handle) == 0)
        goto fail;
    {
        ChainNode* node = *BSTCachedCalculation_op_call_9(self->handle);
        bool ok;
        if (node->parent) {
            ok = BGSScene_QPlayerDialogueScene(node->parent);
            goto done;
        }
        ok = (node->flags >> 5) & 1;
done:
        if (!ok)
            goto fail;
    }
    return true;
fail:
    return false;
}
}   // namespace f4m_140adbae0

// @f4 0x140adbc10
// <lambda_5dbb9043a061e768e2d1006b8cb894c0>::operator()   hudtargethealthmodel.cpp:221
namespace f4m_140adbc20 {
// addr: 0x140adbc20
// src: PC_PDB_2019 0x140adbc20
// src: public symbol name, PC_PDB_2019 0x140adbc20
// <lambda_5dbb9043a061e768e2d1006b8cb894c0>::operator() in HUDTargetHealthModel.cpp

struct OwnerObject_140adbc20
{
    char pad00[8];
};

struct TargetState_140adbc20
{
    char pad00[0x9c];
    bool valid;
    char pad9d[3];
    int  mode;
};

struct LazyRef_140adbc20
{
    void* value;
    bool  set;
    void* getter;
};

struct LazyModeFlag_140adbc20
{
    bool                   value;
    bool                   set;
    TargetState_140adbc20* state;
};

struct LazyNodeFlag_140adbc20
{
    bool                  value;
    bool                  set;
    char                  pad02[6];
    OwnerObject_140adbc20 node;
};

struct LazyDataFlag_140adbc20
{
    bool value;
    bool set;
    char pad02[6];
    char data[8];
};

struct Lambda_140adbc20
{
    TargetState_140adbc20*  state;
    LazyRef_140adbc20*      ref;
    LazyModeFlag_140adbc20* modeFlag;
    void*                   getterA;
    void*                   getterB;
    LazyNodeFlag_140adbc20* nodeFlag;
    void*                   getterC;
    LazyDataFlag_140adbc20* dataFlag;
};

bool lambda_3e26f1f2_op_call(OwnerObject_140adbc20* a_node);
void** BSTCachedCalculation_op_call_8(void* a_getter);
void* GetAsActor_f(void* a_ref);
bool* BSTCachedCalculation_op_call_10(void* a_getter);
bool* BSTCachedCalculation_op_call_11(void* a_getter);
bool* BSTCachedCalculation_op_call_12(void* a_getter);
bool lambda_0decbe5d_op_call(void* a_data);

bool lambda_5dbb9043_op_call(Lambda_140adbc20* a_this)
{
    auto getRef = [](LazyRef_140adbc20* a_lazy) -> void* {
        if (!a_lazy->set) {
            void* v = GetAsActor_f(*BSTCachedCalculation_op_call_8(a_lazy->getter));
            a_lazy->value = v;
            if (!a_lazy->set) {
                a_lazy->set = true;
            }
        }
        return a_lazy->value;
    };
    auto getModeFlag = [](LazyModeFlag_140adbc20* a_lazy) -> bool {
        if (!a_lazy->set) {
            bool& r = a_lazy->value;
            r = a_lazy->state->mode == 0;
            a_lazy->set = true;
        }
        return a_lazy->value;
    };
    auto getNodeFlag = [](LazyNodeFlag_140adbc20* a_lazy) -> bool {
        if (!a_lazy->set) {
            bool v = lambda_3e26f1f2_op_call(&a_lazy->node);
            a_lazy->value = v;
            if (!a_lazy->set) {
                a_lazy->set = true;
            }
        }
        return a_lazy->value;
    };
    auto getDataFlag = [](LazyDataFlag_140adbc20* a_lazy) -> bool {
        if (!a_lazy->set) {
            bool v = lambda_0decbe5d_op_call(a_lazy->data);
            a_lazy->value = v;
            if (!a_lazy->set) {
                a_lazy->set = true;
            }
        }
        return a_lazy->value;
    };

    return a_this->state->valid && a_this->state->mode != 3 && getRef(a_this->ref)
        && (getModeFlag(a_this->modeFlag)
            || (!*BSTCachedCalculation_op_call_10(a_this->getterA) && !*BSTCachedCalculation_op_call_11(a_this->getterB) && !getNodeFlag(a_this->nodeFlag) && *BSTCachedCalculation_op_call_12(a_this->getterC))
            || getDataFlag(a_this->dataFlag));
}
}   // namespace f4m_140adbc20

// @f4 0x140adbd40
// <lambda_db3130bb5537a744b5afe8e3402df052>::operator()   hudtargethealthmodel.cpp:224
namespace f4m_140adbd50 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_8(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_8(cache->source)));
    }
    return cache->value;
}

// src: modding community (BSFixedString: one pooled string handle).
struct PooledNameResult {
    void* handle;  // 00
};

const char* TESObjectREFR_GetDisplayFullName(CachedObject* object);  // the object's name
void BSFixedString_ctor(PooledNameResult* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name (one instance of a functor template). Makes a BSFixedString of the lazily cached object's
// name in the result and returns it.
PooledNameResult* lambda_db3130bb_op_call(HeldLazyCache** holder, PooledNameResult* result)
{
    HeldLazyCache* cache = *holder;
    BSFixedString_ctor(result, TESObjectREFR_GetDisplayFullName(GetCached(cache)));
    return result;
}
}   // namespace f4m_140adbd50

// @f4 0x140adbdc0
// <lambda_2af2aa84daa689d434709a8e5ee82d7e>::operator()   hudtargethealthmodel.cpp:227
namespace f4m_140adbdd0 {
// src: PDB 1.10.155 0x140adbdd0 (function name and captures; class, struct, member, method and layout of the
// stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class HandleManager;
class TESObjectREFR;
struct HUDEnemyHealthDisplayEvent;

// src: PDB 1.10.155 (enumeration EnemyHealthTargetType)
enum EnemyHealthTargetType
{
    VATS = 0,
    AUTO_AIM = 1,
    ACTIVATE = 2,
    NO_TARGET = 3
};

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (struct, members)
struct HUDEnemyHealthDisplayData
{
    BSFixedString TargetName;       // 00
    float EnemyHealth;              // 08
    float BackgroundHealth;         // 0c
    bool UseHUDWarningColor;        // 10
    bool ShowLegendaryIcon;         // 11
    bool ShowSkullIcon;             // 12
    uint8_t unknown013[0x5];
};

// src: PDB 1.10.155 (class template, the buffer, the flag and the accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;   // 00
    bool hasValue;
};

template <class TEvent>
class BSTValueEventSource;

// src: PDB 1.10.155 (class template instance, the optional value and the data lock)
template <>
class BSTValueEventSource<HUDEnemyHealthDisplayEvent>
{
public:
    bool QHasValue() const
    {
        BSAutoLock<BSSpinLock> dataLock(DataLock);
        return OptionalValue.QHasValue();
    }

    BSSpinLock& QDataLock() const { return DataLock; }

    uint8_t unknown000[0x8];
    BSTOptional<HUDEnemyHealthDisplayData> OptionalValue;   // 08
    mutable BSSpinLock DataLock;                            // 28
};

// src: PDB 1.10.155 (class, members)
class HUDTargetHealthModel
{
public:
    uint8_t unknown000[0xa0];
    EnemyHealthTargetType eCurrentTargetType;                                  // a0
    uint8_t unknown0a4[0x4];
    BSTValueEventSource<HUDEnemyHealthDisplayEvent> CurrentEnemyHealthData;   // a8
};

// src: PDB 1.10.155 (bases, IsDead in slot 192 and its parameter; the size, 0x110); its other slots by their offset
class TESObjectREFR : public TESForm
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();

    virtual bool IsDead(bool abNotEssential) const;
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 0x140154ea0 (GetAsActor, the shared map has no name at this address)
Actor* GetAsActor_f(TESForm* apForm);

template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the dereference and the conversion)
template <class T>
class BSPointerHandleSmartPointer
{
public:
    operator TESObjectREFR*() const { return pPtr; }

    TESObjectREFR* pPtr;
};

template <class TFunctor>
class BSTCachedCalculation;

class lambda_019abd0bc022d0a18453230dafb8e532;
class lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76;
class lambda_3d5bff639011fd1b561cacfefb8f98cd;
class lambda_0decbe5db9670466415220d42eed41b6;
class lambda_773cb59d12b1684b87f2ff5af1ca4804;
class lambda_ba98617837fa1a780a8bad2ae1e3d4b8;
class lambda_bf636fe8b821fab1baf9a941dda72909;

// The lambda of another function in this unit, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda returning the next target type: its captures and its call operator)
class lambda_80ecd6738a783c80c41aaeeb489e71f4
{
public:
    EnemyHealthTargetType operator()() const;

    BSTCachedCalculation<lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76>& hasVatsTarget;
    BSTCachedCalculation<lambda_3d5bff639011fd1b561cacfefb8f98cd>& hasAutoAimTarget;
    BSTCachedCalculation<lambda_0decbe5db9670466415220d42eed41b6>& hasActivateTarget;
    BSTCachedCalculation<lambda_773cb59d12b1684b87f2ff5af1ca4804>& spAutoAimTarget;
    BSTCachedCalculation<lambda_ba98617837fa1a780a8bad2ae1e3d4b8>& spActivateTarget;
};

// lambda_80ecd6738a783c80c41aaeeb489e71f4::operator() (src: PDB 1.10.155): the shared map has no name at this address.
EnemyHealthTargetType lambda_80ecd673_op_call(const lambda_80ecd6738a783c80c41aaeeb489e71f4& arFunctor);

// The lambda of the next-possible-type calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the next-possible-type calculation: its capture and its call operator)
class lambda_019abd0bc022d0a18453230dafb8e532
{
public:
    EnemyHealthTargetType operator()() const { return lambda_80ecd673_op_call(nextTargetTypeCandidate); }

    lambda_80ecd6738a783c80c41aaeeb489e71f4& nextTargetTypeCandidate;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_019abd0bc022d0a18453230dafb8e532> : protected BSTOptional<EnemyHealthTargetType>
{
public:
    EnemyHealthTargetType& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_019abd0bc022d0a18453230dafb8e532 Functor;   // 08
};

// The lambda of the current-health-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the current-health-target calculation: its capture and its call operator)
class lambda_bf069a7c8ec8c216d9da7291f1c17014
{
public:
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > operator()() const;

    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member)
template <>
class BSTCachedCalculation<lambda_bf069a7c8ec8c216d9da7291f1c17014>
    : protected BSTOptional<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > >
{
public:
    // BSTCachedCalculation<lambda_bf069a7c8ec8c216d9da7291f1c17014>::operator() (src: PDB 1.10.155): the shared map
    // has no name at this address.
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& BSTCachedCalculation_op_call_8();

    lambda_bf069a7c8ec8c216d9da7291f1c17014 Functor;   // 10
};

// The lambda of the actor calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the actor calculation: its capture and its call operator)
class lambda_5537029308285350b9ffb8471d0feb65
{
public:
    Actor* operator()() const { return GetAsActor_f(spCurrentHealthTarget.BSTCachedCalculation_op_call_8()); }

    BSTCachedCalculation<lambda_bf069a7c8ec8c216d9da7291f1c17014>& spCurrentHealthTarget;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_5537029308285350b9ffb8471d0feb65> : protected BSTOptional<Actor*>
{
public:
    Actor*& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_5537029308285350b9ffb8471d0feb65 Functor;   // 10
};

// The lambda of the is-dead calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the is-dead calculation: its capture and its call operator)
class lambda_3c71c23d98439dedd5bd28defcc5be83
{
public:
    bool operator()() const { return pactor()->IsDead(true); }

    BSTCachedCalculation<lambda_5537029308285350b9ffb8471d0feb65>& pactor;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_3c71c23d98439dedd5bd28defcc5be83> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_3c71c23d98439dedd5bd28defcc5be83 Functor;   // 08
};

// The lambda of the update-health-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the update-health-target calculation: its captures in their order and its call operator)
class lambda_ebed50ea2226a122736c4908991c3de8
{
public:
    bool operator()() const { return nextPossibleType() <= __this->eCurrentTargetType; }

    BSTCachedCalculation<lambda_019abd0bc022d0a18453230dafb8e532>& nextPossibleType;
    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_ebed50ea2226a122736c4908991c3de8> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_ebed50ea2226a122736c4908991c3de8 Functor;   // 08
};

// The lambda of the health-target-changed calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the health-target-changed calculation: its captures in their order and its call operator)
class lambda_fc4892b8dd79df846bd920ec7491852e
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_ebed50ea2226a122736c4908991c3de8>& updateHealthTarget;
    HUDTargetHealthModel* __this;
    lambda_bf636fe8b821fab1baf9a941dda72909& getNextHealthTarget;
};

// lambda_fc4892b8dd79df846bd920ec7491852e::operator() (src: PDB 1.10.155): the shared map has no name at this address.
bool lambda_fc4892b8_op_call(const lambda_fc4892b8dd79df846bd920ec7491852e& arFunctor);

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_fc4892b8dd79df846bd920ec7491852e> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_fc4892b8_op_call(Functor));
        return this->QValue();
    }

    lambda_fc4892b8dd79df846bd920ec7491852e Functor;   // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside HUDTargetHealthModel::UpdateHUDModel: its captures in their order and its call operator)
class lambda_2af2aa84daa689d434709a8e5ee82d7e
{
public:
    bool operator()() const;

    HUDTargetHealthModel* __this;
    BSTCachedCalculation<lambda_fc4892b8dd79df846bd920ec7491852e>& healthTargetChanged;
    BSTCachedCalculation<lambda_ebed50ea2226a122736c4908991c3de8>& updateHealthTarget;
    BSTCachedCalculation<lambda_3c71c23d98439dedd5bd28defcc5be83>& isDead;
};

// src: PDB 1.10.155 0x140adbdd0 (the lambda's call operator)
bool lambda_2af2aa84daa689d434709a8e5ee82d7e::operator()() const
{
    return !__this->CurrentEnemyHealthData.QHasValue() || healthTargetChanged() || updateHealthTarget() || !isDead();
}
}   // namespace f4m_140adbdd0

// @f4 0x140adbf20
// <lambda_592c41d39a943ef68a41d5e5b8c9840c>::operator()   hudtargethealthmodel.cpp:228
namespace f4m_140adbf30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    Object2* m0;
    Object4* m8;
    Object7* m10;
};

struct Object2
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object3* m8;
};

struct Object3
{
    uint8_t pad0[0xa0];
    int ma0;
};

struct Object4
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object5* m8;
};

struct Object5
{
    void* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Object6
{
    void* m0;
};

struct Object7
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object8* m8;
};

struct Object8
{
    void* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Object9
{
    unsigned char m0;
    unsigned char m1;
};

extern void* pPlayer;
void* GetAsActor_f(void*);
Object6* BSTCachedCalculation_op_call_8(void*, void*);
unsigned char Actor_GetHostileToActor(void*, void*);
unsigned char Actor_IsInCombatWithActor(void*, void*);

unsigned char lambda_592c41d3_op_call(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        (&apArg1->m0->m0)[0] = (apArg1->m0->m8->ma0 == 0);
        value->m1 = 1;
        value3 = value;
    }
    Object9* value23;
    if (value3->m0 != 0)
    {
        Object4* value9 = apArg1->m8;
        if (apArg1->m8->m1 != 0)
        {
            return apArg1->m8->m0;
        }
        Object5* value10 = apArg1->m8->m8;
        void* value11 = pPlayer;
        if (apArg1->m8->m8->m8 == 0)
        {
            Object4* value4 = apArg1->m8;
            Object5* value5 = apArg1->m8->m8;
            void* value6 = pPlayer;
            Object6* result = (Object6*)(BSTCachedCalculation_op_call_8(apArg1->m8->m8->m10, value3));
            void* result2 = GetAsActor_f(result->m0);
            (&value5->m0)[0] = result2;
            if (value5->m8 == 0)
            {
                value5->m8 = 1;
            }
            value9 = value4;
            value10 = value5;
            value11 = value6;
        }
        (&value9->m0)[0] = Actor_GetHostileToActor(value10->m0, value11);
        value23 = (Object9*)value9;
    }
    else
    {
        Object7* value18 = apArg1->m10;
        if (apArg1->m10->m1 != 0)
        {
            return apArg1->m10->m0;
        }
        Object8* value19 = apArg1->m10->m8;
        void* value20 = pPlayer;
        if (apArg1->m10->m8->m8 == 0)
        {
            Object7* value13 = apArg1->m10;
            Object8* value14 = apArg1->m10->m8;
            void* value15 = pPlayer;
            Object6* result4 = (Object6*)(BSTCachedCalculation_op_call_8(apArg1->m10->m8->m10, value3));
            void* result5 = GetAsActor_f(result4->m0);
            (&value14->m0)[0] = result5;
            if (value14->m8 == 0)
            {
                value14->m8 = 1;
            }
            value18 = value13;
            value19 = value14;
            value20 = value15;
        }
        (&value18->m0)[0] = Actor_IsInCombatWithActor(value19->m0, value20);
        value23 = (Object9*)value18;
    }
    if (value23->m1 == 0)
    {
        value23->m1 = 1;
    }
    return value23->m0;
}
}   // namespace f4m_140adbf30

// @f4 0x140adc030
// <lambda_f736af1ea87ee67b516d19ecc41ef233>::operator()   hudtargethealthmodel.cpp:229
namespace f4m_140adc040 {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
	Type3_10* p10;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

struct Type3_10
{
	char pad00[0xc0];
	unsigned char uc0;
};

unsigned char lambda_2af2aa84_op_call(void*);
unsigned char lambda_592c41d3_op_call(void*);

unsigned int lambda_f736af1e_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = lambda_2af2aa84_op_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r1 = lambda_592c41d3_op_call(&apThis->p8->k8);
	v1->u0 = (unsigned char)r1;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	return v1->u0;
	}
	return apThis->p10->uc0;
}
}   // namespace f4m_140adc040

// @f4 0x140adc0d0
// <lambda_a988cd2d637aef20d291ec56aea92228>::operator()   hudtargethealthmodel.cpp:232
namespace f4m_140adc0e0 {
// Closure: 0 when the cached condition holds (BSTCachedCalculation_op_call_10); otherwise the value Actor_GetActorValuePercentage computes for the
// lazily cached object (looked up once via BSTCachedCalculation_op_call_8 and GetAsActor_f) and the singleton's (BSTSingletonImplicit_QInstance)
// object at +0xd8. Real names unknown.

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    bool has_value() const { return hasValue; }
    T& value() { return storedValue; }

    BSTOptional& operator=(const T& newValue)
    {
        storedValue = newValue;
        if (!hasValue)
            hasValue = true;
        return *this;
    }

    T storedValue;
    bool hasValue;
};

struct Singleton140adc0e0
{
    char unk00[0xd8];
    void* object;   // d8
};

Singleton140adc0e0* BSTSingletonImplicit_QInstance();

struct Target140adc0e0;
float Actor_GetActorValuePercentage(Target140adc0e0* target, void* object);
Target140adc0e0* GetAsActor_f(void* handle);

struct Source140adc0e0;
void** BSTCachedCalculation_op_call_8(Source140adc0e0* source);

struct LazyCondition140adc0e0
{
    const bool& BSTCachedCalculation_op_call_10();
};

struct LazyTarget140adc0e0
{
    Target140adc0e0*& Get()
    {
        if (!cached.has_value())
            cached = GetAsActor_f(*BSTCachedCalculation_op_call_8(source));
        return cached.value();
    }

    BSTOptional<Target140adc0e0*> cached;   // 00
    Source140adc0e0* source;                // 10
};

struct Closure140adc0e0
{
    float operator()() const;

    LazyCondition140adc0e0* condition;   // 00
    LazyTarget140adc0e0* target;         // 08
};

float Closure140adc0e0::operator()() const
{
    if (condition->BSTCachedCalculation_op_call_10())
        return 0.0f;
    void* object = BSTSingletonImplicit_QInstance()->object;
    return Actor_GetActorValuePercentage(target->Get(), object);
}
}   // namespace f4m_140adc0e0

// @f4 0x140adc200
// <lambda_d2ce6ae46496636988806ecf67323ca1>::operator()   hudtargethealthmodel.cpp:234
namespace f4m_140adc210 {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x60.
struct ValueSource60 {
    char unk00[0x60];
    char value[1];  // 60
};

void BSTValueEventSink_CopyEventData(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder60 {
    ValueSource60* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* lambda_d2ce6ae4_op_call(const ValueSourceHolder60* holder, CopiedValue* out)
{
    BSTValueEventSink_CopyEventData(holder->source->value, out);
    return out;
}
}   // namespace f4m_140adc210

// @f4 0x140adc240
// <lambda_5a03e611d756b92333238dfcdfa66082>::operator()   hudtargethealthmodel.cpp:235
namespace f4m_140adc250 {
class LookupKeyC250;
float* BSTCachedCalculation_op_call_13(LookupKeyC250* key);  // finds the value for the key

// src: reasoned name. Looks the held key up and returns the float found.
float lambda_5a03e611_op_call(LookupKeyC250* const* holder)
{
    return *BSTCachedCalculation_op_call_13(*holder);
}
}   // namespace f4m_140adc250

// @f4 0x140adc270
// <lambda_3b525078c7593bc3c747c1fb7edc8a37>::operator()   hudtargethealthmodel.cpp:236
namespace f4m_140adc280 {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x4.
struct LookupRecord {
    char unk00[0x4];
    uint8_t value;  // 4
};

LookupRecord* BSTCachedCalculation_op_call_13(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x4 of the record found for
// the held key.
uint8_t lambda_3b525078_op_call(const LookupHolder* holder)
{
    return BSTCachedCalculation_op_call_13(holder->key)->value;
}
}   // namespace f4m_140adc280

// @f4 0x140adc2b0
// <lambda_ff05af96fd66394867fb17d57c48cbed>::operator()   hudtargethealthmodel.cpp:237
namespace f4m_140adc2c0 {
struct Object_140adc2c0;
struct Object2_140adc2c0;
struct Object3_140adc2c0;
struct Object4_140adc2c0;
struct Object5_140adc2c0;

struct Object_140adc2c0
{
    Object2_140adc2c0* m0; // +0x0
    Object4_140adc2c0* m8; // +0x8
};

struct Object2_140adc2c0
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object3_140adc2c0* m8; // +0x8
};

struct Object3_140adc2c0
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object4_140adc2c0
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object5_140adc2c0
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

Object5_140adc2c0* BSTCachedCalculation_op_call_13(void*, void*);

bool lambda_ff05af96_op_call(Object_140adc2c0* apArg1)
{
    Object2_140adc2c0* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2_140adc2c0* value = apArg1->m0;
        apArg1->m0->m0 = (apArg1->m0->m8->ma0 == 0);
        value->m1 = 1;
        value3 = value;
    }
    if (value3->m0 != 0)
    {
        Object4_140adc2c0* value7 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4_140adc2c0* value4 = apArg1->m8;
            Object5_140adc2c0* result = (Object5_140adc2c0*)(BSTCachedCalculation_op_call_13(apArg1->m8->m8, value3));
            value4->m0 = result->m4;
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value7 = value4;
        }
        if (value7->m0 != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140adc2c0

// @f4 0x140adc340
// <lambda_d21961f49b025846f0472e6344e735b3>::operator()   hudtargethealthmodel.cpp:238
namespace f4m_140adc350 {
struct Value
{
    volatile float m0; // +0x0
    volatile unsigned char m4; // +0x4
};

struct Flags
{
    float m0; // +0x0
    unsigned char m4; // +0x4
};

float lambda_41816e3c_op_call(uint64_t *a1);
uint64_t lambda_ff05af96_op_call(uint64_t *a1);
uint32_t * BSTCachedCalculation_op_call_13(uint32_t *a1);

float lambda_d21961f4_op_call(uint64_t *a1)
{
  char *pc1;
  Value *pf2;
  char c3;
  Value *pf4;
  float f5;

  pc1 = (char *)*a1;
  if (pc1[1] == '\0') {
    c3 = (char)(lambda_ff05af96_op_call((uint64_t *)(pc1 + 8)));
    *pc1 = c3;
    if (pc1[1] == '\0') {
      pc1[1] = '\x01';
    }
  }
  if (!(*pc1 == '\0')) {
    pf4 = (Value *)a1[1];
    if (((Flags *)pf4)->m4 != '\0') goto LAB_140adc3ba;
    pf2 = (Value *)BSTCachedCalculation_op_call_13((uint32_t *)(*(uint64_t *)((char *)pf4 + 8)));
    f5 = pf2->m0;
  } else {
    pf4 = (Value *)a1[2];
    if (((Flags *)pf4)->m4 != '\0') goto LAB_140adc3ba;
    f5 = lambda_41816e3c_op_call((uint64_t *)((char *)pf4 + 8));
  }
  (&pf4->m0)[0] = f5;
  std::atomic_signal_fence(std::memory_order_seq_cst);
  if (((Flags *)pf4)->m4 == '\0') {
    pf4->m4 = 1;
  }
LAB_140adc3ba:
  return pf4->m0;
}
}   // namespace f4m_140adc350

// @f4 0x140adc3e0
// <lambda_3d413924869c3ecb8a63ab4db33e5176>::operator()   hudtargethealthmodel.cpp:239
namespace f4m_140adc3f0 {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	float f0;
	unsigned char u4;
	char pad05[0x3];
	Member8_Type2_8 k8;
};

unsigned char lambda_ff05af96_op_call(void*);
float lambda_41816e3c_op_call(void*);

float lambda_3d413924_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = lambda_ff05af96_op_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u4)
	{
	float r1 = lambda_41816e3c_op_call(&v1->k8);
	v1->f0 = r1;
	if (!v1->u4)
	{
	v1->u4 = 1;
	}
	}
	return v1->f0;
	}
	return 0.0f;
}
}   // namespace f4m_140adc3f0

// @f4 0x140adc490
// <lambda_ede42fd1b33188d4439000a6405fdf7e>::operator()   hudtargethealthmodel.cpp:244
namespace f4m_140adc4a0 {
// addr: 0x140adc4a0
// src: public symbol PC_PDB_2019 0x140adc4a0
// <lambda_ede42fd1b33188d4439000a6405fdf7e>::operator()
// HUDTargetHealthModel: combines four lazily evaluated, cached conditions.

struct HUDTargetHealthSource_140adc4a0
{
    uint8_t pad0[0xa0];
    int m_a0;
};

struct HUDTargetHealthValue_140adc4a0
{
    bool m0;
    uint8_t pad1[0x3];
    bool m4;
    uint8_t pad5[0x3];
    bool m8;
};

extern "C" bool lambda_5dbb9043_op_call(void*);
extern "C" HUDTargetHealthValue_140adc4a0* BSTCachedCalculation_op_call_2(void*);
extern "C" void** BSTCachedCalculation_op_call_5(void*);

// Optional-style cache: the value is constructed on first assignment.
struct CachedBool_140adc4a0
{
    bool value;
    bool hasValue;

    void Assign(bool v) {
        if (hasValue) {
            value = v;
        } else {
            new (&value) bool(v);
            hasValue = true;
        }
    }
};

struct LazyBoolA_140adc4a0
{
    CachedBool_140adc4a0 cache;
    uint8_t pad2[0x6];
    uint8_t capture[1];

    bool Compute() { return lambda_5dbb9043_op_call(capture); }
};

struct LazyBoolB_140adc4a0
{
    CachedBool_140adc4a0 cache;
    uint8_t pad2[0x6];
    HUDTargetHealthSource_140adc4a0* source;

    bool Compute() { return source->m_a0 == 0; }
};

struct LazyBoolC_140adc4a0
{
    CachedBool_140adc4a0 cache;
    uint8_t pad2[0x6];
    void* m8;
    void* m10;
};

struct LazyBoolD_140adc4a0
{
    CachedBool_140adc4a0 cache;
    uint8_t pad2[0x6];
    void* m8;

    bool Compute() { return BSTCachedCalculation_op_call_2(m8)->m8; }
};

struct HUDTargetHealthLambda_140adc4a0
{
    LazyBoolA_140adc4a0* m0;
    LazyBoolB_140adc4a0* m8;
    HUDTargetHealthSource_140adc4a0* m10;
    LazyBoolC_140adc4a0* m18;
    LazyBoolD_140adc4a0* m20;

    bool lambda_ede42fd1_op_call();
};

bool HUDTargetHealthLambda_140adc4a0::lambda_ede42fd1_op_call()
{
    LazyBoolA_140adc4a0* a = m0;
    if (!a->cache.hasValue)
        a->cache.Assign(a->Compute());
    if (a->cache.value)
    {
        LazyBoolB_140adc4a0* b = m8;
        if (!b->cache.hasValue)
            b->cache.Assign(b->Compute());
        if (!b->cache.value)
        {
            if (m10->m_a0 == 1)
            {
                LazyBoolC_140adc4a0* c = m18;
                if (!c->cache.hasValue)
                {
                    bool r;
                    if (BSTCachedCalculation_op_call_2(c->m8)->m4 && *BSTCachedCalculation_op_call_5(c->m10) != 0)
                        r = true;
                    else
                        r = false;
                    c->cache.Assign(r);
                }
                if (c->cache.value)
                {
                    LazyBoolD_140adc4a0* d = m20;
                    if (!d->cache.hasValue)
                        d->cache.Assign(d->Compute());
                    if (d->cache.value)
                        return true;
                }
            }
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140adc4a0

// @f4 0x140adc5a0
// <lambda_52100ce3712973ba74176821a92b9f63>::operator()   hudtargethealthmodel.cpp:246
namespace f4m_140adc5b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object6* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object4* m8; // +0x8
    Object5* m10; // +0x10
};

struct Object4
{
    int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    void* m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object6
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

unsigned char lambda_e1ca7b0c_op_call(void*);
int lambda_80ecd673_op_call(void*);
unsigned char lambda_ede42fd1_op_call(void*);

bool lambda_52100ce3_op_call(Object* apArg1)
{
    Object2* value2 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        value->m0 = lambda_ede42fd1_op_call(&apArg1->m0->m8);
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value2 = value;
    }
    if (value2->m0 == 0)
    {
        Object3* value9 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3* value5 = apArg1->m8;
            Object4* value6 = apArg1->m8->m8;
            if (apArg1->m8->m8->m4 == 0)
            {
                void* value3 = apArg1->m8;
                Object4* value4 = apArg1->m8->m8;
                value4->m0 = lambda_80ecd673_op_call(apArg1->m8->m8->m8);
                if (value4->m4 == 0)
                {
                    value4->m4 = 1;
                }
                value5 = (Object3*)value3;
                value6 = value4;
            }
            value5->m0 = (value6->m0 <= value5->m10->ma0);
            if (value5->m1 == 0)
            {
                value5->m1 = 1;
            }
            value9 = value5;
        }
        void* value12 = value9;
        if (value9->m0 == 0)
        {
            Object6* value11 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object6* value10 = apArg1->m10;
                value10->m0 = lambda_e1ca7b0c_op_call(&apArg1->m10->m8);
                if (value10->m1 == 0)
                {
                    value10->m1 = 1;
                }
                value11 = value10;
            }
            if (value11->m0 == 0)
            {
                return false;
            }
            value12 = value11;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140adc5b0

// @f4 0x140adc680
// <lambda_de98560c396ed54936144189f10bfc17>::operator()   hudtargethealthmodel.cpp:257
namespace f4m_140adc690 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_8(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds
bool ActorUtils_IsLegendaryNPC(CachedObject* object);  // the call

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_8(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool lambda_de98560c_op_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return ActorUtils_IsLegendaryNPC(GetCached(cache));
}
}   // namespace f4m_140adc690

// @f4 0x140adc6d0
// <lambda_c802a36fe69432df96a56920b66f2fce>::operator()   hudtargethealthmodel.cpp:258
namespace f4m_140adc6e0 {
class StampSource;
class StampKey;

StampKey** BSTCachedCalculation_op_call_8(void* owner);       // the key slot of the owner
StampSource* GetAsActor_f(StampKey* key);   // the source for the key
uint16_t Actor_GetLevel(StampSource* source);  // the source's 16-bit stamp

extern StampSource* pPlayer;  // the reference source the stamps are measured against
extern int32_t DAT_143730040;       // how far ahead a stamp must be

// src: reasoned name. A source looked up on first use from the owner at +0x10.
struct CachedStampSource {
    StampSource* value;  // 00
    bool present;        // 08
    char unk09[7];       // 09
    void* owner;         // 10
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCachedSource(CachedStampSource* cache, StampSource* value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name. Holds the cached source.
struct StampSourceHolder {
    CachedStampSource* cache;  // 00
};

// src: reasoned name. Looks up the cached source on first use, then whether its stamp is at least the
// threshold ahead of the reference source's stamp.
bool lambda_c802a36f_op_call(StampSourceHolder* holder)
{
    CachedStampSource* cache = holder->cache;
    if (!cache->present) {
        AssignCachedSource(cache, GetAsActor_f(*BSTCachedCalculation_op_call_8(cache->owner)));
    }
    StampSource* reference = pPlayer;
    int32_t threshold = DAT_143730040;
    int32_t ahead = Actor_GetLevel(cache->value);
    return ahead - Actor_GetLevel(reference) >= threshold;
}
}   // namespace f4m_140adc6e0

// @f4 0x140adc760
// <lambda_0fcf9aecd22269fb391da344dfc68fd6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140adc770 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_0fcf9aec_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140adc770

// @f4 0x140adc7e0
// <lambda_de02b083c190567badb6d376dd29eb89>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140adc7f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_de02b083_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140adc7f0

// @f4 0x140adc870
// <lambda_ddfaa0c1726869b1762f8f95bdcd1138>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140adc880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ddfaa0c1_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140adc880

// @f4 0x140adc8c0
// <lambda_ddfaa0c1726869b1762f8f95bdcd1138>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140adc8d0 {
struct QueuedForm140adc8d0 {
    char pad00[0xC];
    volatile uint32_t flags;
};

struct FormQueue140adc8d0 {
    void BSResource_EntryDBBase_ForceLoadEntry_2(QueuedForm140adc8d0* form);
};

struct FormQueueOwner140adc8d0 {
    char pad000[0x100];
    FormQueue140adc8d0 queue;
};

extern FormQueueOwner140adc8d0* DAT_1438ccfd0;

// src: reasoned name (queues the form when its state bits are 1 or 2)
bool lambda_ddfaa0c1(QueuedForm140adc8d0** formRef)
{
    FormQueueOwner140adc8d0* owner = DAT_1438ccfd0;
    QueuedForm140adc8d0* form = *formRef;
    uint32_t state = form->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        owner->queue.BSResource_EntryDBBase_ForceLoadEntry_2(form);
        form->flags;
    }
    return true;
}
}   // namespace f4m_140adc8d0

// @f4 0x140adc940
// <lambda_23cc784d585d37c6e29712928f126db2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140adc950 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_23cc784d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140adc950

// @f4 0x140adc960
// <lambda_23cc784d585d37c6e29712928f126db2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140adc970 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_23cc784d(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140adc970

// @f4 0x140add630
// HUDEnemyHealthDisplayData::HUDEnemyHealthDisplayData
namespace f4m_140add640 {
void BSFixedString_ctor_2(void* apThis);

void* HUDEnemyHealthDisplayData_ctor(void* apThis)
{
	BSFixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_140add640

// @f4 0x140add820
// BSTCachedCalculation<<lambda_773cb59d12b1684b87f2ff5af1ca4804> >::~BSTCachedCalculation<<lambda_773cb59d12b1684b87f2ff5af1ca4804> >
namespace f4m_140add830 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_dtor(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140add830

// @f4 0x140add8f0
// BSTCachedCalculation<<lambda_b6076428a07ee05cbcaf58b9592808c8> >::~BSTCachedCalculation<<lambda_b6076428a07ee05cbcaf58b9592808c8> >
namespace f4m_140add900 {
// BSTCachedCalculation_dtor_2: resets an optional reference: when it holds one, drops the reference and
// marks it empty.

struct HandleRefCount
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

struct HandleTarget
{
    unsigned char pad00[0x20];
    HandleRefCount handleRef;
};

struct OptionalTarget
{
    void BSTCachedCalculation_dtor_2();

    HandleTarget* target;
    bool hasValue;
};

void OptionalTarget::BSTCachedCalculation_dtor_2()
{
    if (hasValue) {
        HandleTarget* held = target;
        if (held) {
            HandleRefCount* ref = &held->handleRef;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
        hasValue = false;
    }
}
}   // namespace f4m_140add900

// @f4 0x140add940
// BSTCachedCalculation<<lambda_ba98617837fa1a780a8bad2ae1e3d4b8> >::~BSTCachedCalculation<<lambda_ba98617837fa1a780a8bad2ae1e3d4b8> >
namespace f4m_140add950 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_dtor_3(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140add950

// @f4 0x140add990
// BSTCachedCalculation<<lambda_bf069a7c8ec8c216d9da7291f1c17014> >::~BSTCachedCalculation<<lambda_bf069a7c8ec8c216d9da7291f1c17014> >
namespace f4m_140add9a0 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_dtor_4(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140add9a0

// @f4 0x140adda50
// BSTCachedCalculation<<lambda_db3130bb5537a744b5afe8e3402df052> >::~BSTCachedCalculation<<lambda_db3130bb5537a744b5afe8e3402df052> >
namespace f4m_140adda60 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTCachedCalculation_dtor_5(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140adda60

// @f4 0x140addd00
// BSTCachedCalculation<<lambda_019abd0bc022d0a18453230dafb8e532> >::operator()   bstcachedcalculation.h:54
namespace f4m_140addd10 {
class LazyWordSource;

uint32_t lambda_80ecd673_op_call(LazyWordSource* source);  // computes the value from the source

// src: reasoned name. A 32-bit value computed on first use from the source held at +8.
struct LazySourcedWord {
    uint32_t value;           // 00
    bool present;             // 04
    char unk05[3];
    LazyWordSource* source;   // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazySourcedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazySourcedWord* BSTCachedCalculation_op_call_14(LazySourcedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_80ecd673_op_call(cache->source));
    }
    return cache;
}
}   // namespace f4m_140addd10

// @f4 0x140addd40
// BSTCachedCalculation<<lambda_026517e85a3106eeb83d632ad0db787c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140addd50 {
extern "C" unsigned char lambda_026517e8_op_call(void *obj);

// src: reasoned name - lazily computes the cached byte once, marking the object initialized.
struct ObjStub
{
    unsigned char field0;
    unsigned char field1;

    void *EnsureInitialized();
};

void *ObjStub::EnsureInitialized()
{
    if (this->field1 == 0) {
        this->field0 = lambda_026517e8_op_call((char *)this + 8);
        if (this->field1 == 0)
            this->field1 = 1;
    }
    return this;
}
}   // namespace f4m_140addd50

// @f4 0x140addd80
// BSTCachedCalculation<<lambda_0369d9403e711b80996fe54eab096c63> >::operator()   bstcachedcalculation.h:54
namespace f4m_140addd90 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t lambda_0369d940_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedWord* BSTCachedCalculation_op_call_15(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_0369d940_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140addd90

// @f4 0x140adddc0
// BSTCachedCalculation<<lambda_07c84d5f62007c1788b48b4dca818fa8> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adddd0 {
struct HealthInfo { char pad0[4]; bool bFlag4; char pad5[3]; bool bValid; };
struct HealthCalc;
HealthInfo& BSTCachedCalculation_op_call(HealthCalc* apCalc);

struct TargetData { char pad0[0xa0]; uint32_t uiCount; };

struct HiddenCalc
{
    bool bValue;
    bool bCached;
    TargetData* pTarget;
    HealthCalc* pHealth;

    bool& BSTCachedCalculation_op_call_16();
};

bool& HiddenCalc::BSTCachedCalculation_op_call_16()
{
    if (!bCached)
    {
        bool bHidden;
        if (pTarget->uiCount == 0 && BSTCachedCalculation_op_call(pHealth).bValid && !BSTCachedCalculation_op_call(pHealth).bFlag4)
            bHidden = true;
        else
            bHidden = false;
        bValue = bHidden;
        if (!bCached)
            bCached = true;
    }
    return bValue;
}
}   // namespace f4m_140adddd0

// @f4 0x140adde20
// BSTCachedCalculation<<lambda_0c5868dc93b69ee67a0d5e8df27a88fa> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adde30 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_17();
};

uint8_t lambda_0c5868dc_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_17()
{
    if (!ready) {
        value = lambda_0c5868dc_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adde30

// @f4 0x140adde60
// BSTCachedCalculation<<lambda_0decbe5db9670466415220d42eed41b6> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adde70 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_18();
};

uint8_t lambda_0decbe5d_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_18()
{
    if (!ready) {
        value = lambda_0decbe5d_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adde70

// @f4 0x140addea0
// BSTCachedCalculation<<lambda_165293f346b74cc072e72bf389c35e33> >::operator()   bstcachedcalculation.h:54
namespace f4m_140addeb0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_19();
};

uint8_t lambda_165293f3_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_19()
{
    if (!ready) {
        value = lambda_165293f3_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140addeb0

// @f4 0x140addee0
// BSTCachedCalculation<<lambda_1dcd6e1e5281972194c87923107ad740> >::operator()   bstcachedcalculation.h:54
namespace f4m_140addef0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_20();
};

uint8_t lambda_1dcd6e1e_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_20()
{
    if (!ready) {
        value = lambda_1dcd6e1e_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140addef0

// @f4 0x140addf20
// BSTCachedCalculation<<lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76> >::operator()   bstcachedcalculation.h:54
namespace f4m_140addf30 {
struct LazyProbe {
    bool cached;      // +0x00
    bool computed;    // +0x01
    void* source08;   // +0x08
    void* source10;   // +0x10
};

struct ProbeA {
    unsigned char pad0[4];
    bool ready;       // +0x04
};

struct ProbeB {
    void* first;      // +0x00
};

ProbeA* BSTCachedCalculation_op_call(void* p);
ProbeB* BSTCachedCalculation_op_call_4(void* p);

static bool ProbeCheck(LazyProbe* self)
{
    ProbeA* a = BSTCachedCalculation_op_call(self->source08);
    if (a->ready) {
        ProbeB* b = BSTCachedCalculation_op_call_4(self->source10);
        if (b->first != 0) {
            return true;
        }
    }
    return false;
}

LazyProbe* BSTCachedCalculation_op_call_21(LazyProbe* self)
{
    if (!self->computed) {
        self->cached = ProbeCheck(self);
        if (!self->computed) {
            self->computed = true;
        }
    }
    return self;
}
}   // namespace f4m_140addf30

// @f4 0x140addf80
// BSTCachedCalculation<<lambda_2af2aa84daa689d434709a8e5ee82d7e> >::operator()   bstcachedcalculation.h:54
namespace f4m_140addf90 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_22();
};

uint8_t lambda_2af2aa84_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_22()
{
    if (!ready) {
        value = lambda_2af2aa84_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140addf90

// @f4 0x140addfc0
// BSTCachedCalculation<<lambda_399cb6faa05d5cf09e4c0fa2fe83fe98> >::operator()   bstcachedcalculation.h:54
namespace f4m_140addfd0 {
extern "C" void* BSTCachedCalculation_op_call_2(void* self);
extern "C" uint32_t BSUntypedPointerHandle_hNull;

struct Cls_140addfd0 {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t unk02[6];
    void* ptr08;
};

extern "C" Cls_140addfd0* BSTCachedCalculation_op_call_23(Cls_140addfd0* self)
{
    if (self->flag1 == 0) {
        void* p = BSTCachedCalculation_op_call_2(self->ptr08);
        uint8_t result;
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 4) != 0
            && *reinterpret_cast<uint32_t*>(BSTCachedCalculation_op_call_2(self->ptr08)) != BSUntypedPointerHandle_hNull) {
            result = 1;
        } else {
            result = 0;
        }
        self->flag0 = result;
        if (self->flag1 == 0) {
            self->flag1 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140addfd0

// @f4 0x140ade020
// BSTCachedCalculation<<lambda_3b525078c7593bc3c747c1fb7edc8a37> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade030 {
// src: reasoned name. The record the lookup returns; its byte at +0x4 is cached.
struct CachedByteSourceRecord4 {
    char unk00[0x4];
    uint8_t value;   // 4
};

class CachedByteKey;

CachedByteSourceRecord4* BSTCachedCalculation_op_call_13(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_op_call_24(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_op_call_13(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140ade030

// @f4 0x140ade060
// BSTCachedCalculation<<lambda_3c71c23d98439dedd5bd28defcc5be83> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade070 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_op_call_8(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

class VirtualView_192 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual bool Call(bool flag);  // C0 (reasoned name)
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_8(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_op_call_10(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, reinterpret_cast<VirtualView_192*>(GetCached(cache))->Call(true));
    }
    return test;
}
}   // namespace f4m_140ade070

// @f4 0x140ade0d0
// BSTCachedCalculation<<lambda_3d413924869c3ecb8a63ab4db33e5176> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade0e0 {
class LazySource;

float lambda_3d413924_op_call(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_addr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    char key[8];  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_addr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_addr8* BSTCachedCalculation_op_call_25(LazyValue_f32_4_addr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_3d413924_op_call(cache->key));
    }
    return cache;
}
}   // namespace f4m_140ade0e0

// @f4 0x140ade110
// BSTCachedCalculation<<lambda_3d5bff639011fd1b561cacfefb8f98cd> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade120 {
// A bool that may not have been set yet.
struct OptionalBool {
    OptionalBool& operator=(bool newValue)
    {
        value = newValue;
        if (!hasValue) {
            hasValue = true;
        }
        return *this;
    }

    bool value;
    bool hasValue;
};

struct StateSource;
struct ItemSource;

struct State {
    uint32_t unk00;
    bool ready;
};

State* BSTCachedCalculation_op_call_2(StateSource* source);
void** BSTCachedCalculation_op_call_5(ItemSource* source);

// A condition that is worked out the first time it is asked for.
struct CachedCondition {
    CachedCondition* BSTCachedCalculation_op_call_26();

    OptionalBool cached;
    StateSource* state;
    ItemSource* item;
};

// Makes sure the condition has been worked out (the state is ready and the item is present) and returns it.
CachedCondition* CachedCondition::BSTCachedCalculation_op_call_26()
{
    if (!cached.hasValue) {
        cached = BSTCachedCalculation_op_call_2(state)->ready && *BSTCachedCalculation_op_call_5(item) != 0;
    }
    return this;
}
}   // namespace f4m_140ade120

// @f4 0x140ade170
// BSTCachedCalculation<<lambda_3e26f1f29adf93da17a205404a826aa4> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade180 {
unsigned char lambda_3e26f1f2_op_call(void* source);

// Caches a lazily computed byte result: computes it from the data at +8 on the
// first call and marks the cache as filled.
struct CachedFlag
{
    unsigned char value;
    bool valid;
    char pad[6];
    char source[8];

    CachedFlag* BSTCachedCalculation_op_call_27();
};

CachedFlag* CachedFlag::BSTCachedCalculation_op_call_27()
{
    if (!valid)
    {
        value = lambda_3e26f1f2_op_call(source);
        if (!valid)
            valid = true;
    }
    return this;
}
}   // namespace f4m_140ade180

// @f4 0x140ade1b0
// BSTCachedCalculation<<lambda_41816e3cf5b4b1ecf322eecf32d58851> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade1c0 {
class LazySource;

float lambda_41816e3c_op_call(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_addr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    char key[8];  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_addr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_addr8* BSTCachedCalculation_op_call_28(LazyValue_f32_4_addr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_41816e3c_op_call(cache->key));
    }
    return cache;
}
}   // namespace f4m_140ade1c0

// @f4 0x140ade1f0
// BSTCachedCalculation<<lambda_4df57953af3ca9ca31134a26b37202ea> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade200 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x0.
struct CacheRecord_0 {
    uint32_t field;  // 0
};

CacheRecord_0* BSTCachedCalculation_op_call(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_0 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_0* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_0* BSTCachedCalculation_op_call_29(CachedFieldU32_0* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_op_call(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140ade200

// @f4 0x140ade230
// BSTCachedCalculation<<lambda_52100ce3712973ba74176821a92b9f63> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade240 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_30();
};

uint8_t lambda_52100ce3_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_30()
{
    if (!ready) {
        value = lambda_52100ce3_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ade240

// @f4 0x140ade270
// BSTCachedCalculation<<lambda_5537029308285350b9ffb8471d0feb65> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade280 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct CachedLookup_140ade280 {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_8(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);   // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedLookup_140ade280* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the value up the first time and returns the
// cache.
CachedLookup_140ade280* BSTCachedCalculation_op_call_31(CachedLookup_140ade280* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_8(cache->source)));
    }
    return cache;
}
}   // namespace f4m_140ade280

// @f4 0x140ade2b0
// BSTCachedCalculation<<lambda_592c41d39a943ef68a41d5e5b8c9840c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade2c0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_32();
};

uint8_t lambda_592c41d3_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_32()
{
    if (!ready) {
        value = lambda_592c41d3_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ade2c0

// @f4 0x140ade2f0
// BSTCachedCalculation<<lambda_5a03e611d756b92333238dfcdfa66082> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade300 {
struct Sink_140ade300 { uint64_t unk00; uint64_t unk08; };
const float* BSTCachedCalculation_op_call_13(Sink_140ade300* source);

struct Cached_140ade300
{
    float value;
    uint8_t cached;
    Sink_140ade300* source;
};

Cached_140ade300* BSTCachedCalculation_op_call_33(Cached_140ade300* self)
{
    if (self->cached == 0)
    {
        self->value = _mm_cvtss_f32(_mm_load_ss(BSTCachedCalculation_op_call_13(self->source)));
        if (self->cached == 0)
            self->cached = 1;
    }
    return self;
}
}   // namespace f4m_140ade300

// @f4 0x140ade330
// BSTCachedCalculation<<lambda_5b196d12508618789a47f1bdb4dc2f66> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade340 {
class LazyGlobalSource;

extern LazyGlobalSource* pPlayer;  // the object the value comes from

void* PlayerCharacter_GetActorDoingPlayerCommand(LazyGlobalSource* source);  // computes the value

// src: reasoned name. A value computed once from the global source, and whether it has been.
struct LazyGlobalValue_ptr_8 {
    void* value;  // 00
    bool present;  // 8
};

// Stores the value, constructing it when the cache was empty (an optional-style assignment).
inline void AssignCached(LazyGlobalValue_ptr_8* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyGlobalValue_ptr_8* BSTCachedCalculation_op_call_34(LazyGlobalValue_ptr_8* cache)
{
    if (!cache->present) {
        AssignCached(cache, PlayerCharacter_GetActorDoingPlayerCommand(pPlayer));
    }
    return cache;
}
}   // namespace f4m_140ade340

// @f4 0x140ade390
// BSTCachedCalculation<<lambda_5dbb9043a061e768e2d1006b8cb894c0> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade3a0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_35();
};

uint8_t lambda_5dbb9043_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_35()
{
    if (!ready) {
        value = lambda_5dbb9043_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ade3a0

// @f4 0x140ade3d0
// BSTCachedCalculation<<lambda_6660e3cee2e1b9963147f889588f895b> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade3e0 {
// src: reasoned name. The record the lookup returns; its byte at +0x8 is cached.
struct CachedByteSourceRecord8 {
    char unk00[0x8];
    uint8_t value;   // 8
};

class CachedByteKey;

CachedByteSourceRecord8* BSTCachedCalculation_op_call_2(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_op_call_36(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_op_call_2(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140ade3e0

// @f4 0x140ade410
// BSTCachedCalculation<<lambda_689881a7ac8b4fc8f5f93f5b993a3b5b> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade420 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x0.
struct CacheRecord_0 {
    uint32_t field;  // 0
};

CacheRecord_0* BSTCachedCalculation_op_call_3(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_0 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_0* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_0* BSTCachedCalculation_op_call_37(CachedFieldU32_0* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_op_call_3(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140ade420

// @f4 0x140ade450
// BSTCachedCalculation<<lambda_6ad64a4de17c3ef1bd82c9f81484ea25> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade460 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_op_call_6(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

bool Actor_GetCanDoFavor(CachedObject* object, bool flag);  // the test

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_6(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_op_call_38(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, Actor_GetCanDoFavor(GetCached(cache), true));
    }
    return test;
}
}   // namespace f4m_140ade460

// @f4 0x140ade4c0
// BSTCachedCalculation<<lambda_711500ec9a162c2d676cc6c09b6c51ad> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade4d0 {
typedef uint64_t (*MemberCallback140ade4d0_42)(uint64_t);
uint64_t BSTCachedCalculation_op_call_8(uint64_t);
uint64_t GetAsActor_f(uint64_t);

uint64_t BSTCachedCalculation_op_call_9(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    if (!(value61 != 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value201 + 0x8);
        if (!(value241 != 0)) {
            const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value201 + 0x10);
            const uint64_t callResult341 = BSTCachedCalculation_op_call_8(value301);
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(callResult341);
            const uint64_t callResult421 = GetAsActor_f(value391);
            const uint8_t value471 = *reinterpret_cast<const uint8_t*>(value201 + 0x8);
            *reinterpret_cast<uint64_t*>(value201) = callResult421;
            if (!(value471 != 0)) {
                *reinterpret_cast<uint8_t*>(value201 + 0x8) = 1;
            }
        }
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value201);
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value601);
        const uint64_t callResult661 = (*reinterpret_cast<const MemberCallback140ade4d0_42*>(value631 + 0x2e0))(value601);
        const uint8_t value721 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1) = callResult661;
        if (!(value721 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140ade4d0

// @f4 0x140ade530
// BSTCachedCalculation<<lambda_773cb59d12b1684b87f2ff5af1ca4804> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade540 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object5* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    int m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* BSPointerHandleManagerInterface_GetSmartPointer_2(void*, void*);
Object3* BSTCachedCalculation_op_call_2(void*);

Object* BSTCachedCalculation_op_call_5(Object* apArg1)
{
    Object4* tmp;
    int tmp2;
    Object2* value4;
    Object2* value;
    Object3* result;
    void* result2;
    Object5* value8;
    void* value7;
    Object6* sub;
    long result3;
    void* result4;
    int value15;
    Object7* sub2;
    long result5;
    void* result6;
    if (apArg1->m8 == 0)
    {
        value4 = apArg1->m10;
        if (apArg1->m10->m4 == 0)
        {
            value = apArg1->m10;
            result = (Object3*)BSTCachedCalculation_op_call_2(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->m0;
            }
            else
            {
                value->m0 = result->m0;
                value->m4 = 1;
            }
            value4 = value;
        }
        tmp2 = value4->m0;
        tmp = 0;
        result2 = BSPointerHandleManagerInterface_GetSmartPointer_2(&tmp2, &tmp);
        if (apArg1->m8 != 0)
        {
            if ((void*)apArg1->m0 == (void*)tmp)
            {
                goto L_bc;
            }
            value8 = apArg1->m0;
            if (tmp != 0)
            {
                value7 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value8 = (Object5*)value7;
            }
            apArg1->m0 = (Object5*)tmp;
            if (value8 == 0)
            {
                goto L_bc;
            }
            sub = (Object6*)&value8->m20;
            result3 = _InterlockedDecrement((long*)&sub->m8);
            if (((result3) & 0x3ff) == 0)
            {
                result4 = sub->vf1();
            }
        }
        else
        {
            apArg1->m0 = (Object5*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object5*)tmp;
            apArg1->m8 = 1;
        }
        L_bc: ;
        value15 = -1;
        if (tmp != 0)
        {
            sub2 = (Object7*)&tmp->m20;
            result5 = _InterlockedDecrement((long*)&sub2->m8);
            if (((result5) & 0x3ff) == 0)
            {
                result6 = sub2->vf1();
            }
            value15 = result5;
        }
    }
    return apArg1;
}
}   // namespace f4m_140ade540

// @f4 0x140ade670
// BSTCachedCalculation<<lambda_a6951061e1250f5a7767a734a23f344c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade680 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_op_call_6(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

struct FlagsView_2d0 {
    char unk[0x2d0];
    uint32_t flags;  // 2d0
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_6(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_op_call_39(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, ((reinterpret_cast<FlagsView_2d0*>(GetCached(cache))->flags >> 26) & 1) != 0);
    }
    return test;
}
}   // namespace f4m_140ade680

// @f4 0x140ade6e0
// BSTCachedCalculation<<lambda_a988cd2d637aef20d291ec56aea92228> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade6f0 {
struct OptionalFloat
{
    float value;
    bool hasValue;

    void Set(float newValue)
    {
        if (hasValue)
        {
            value = newValue;
        }
        else
        {
            value = newValue;
            hasValue = true;
        }
    }
};

struct FloatSource
{
    void* owner;
    void* settings;
};

struct CachedFloat
{
    OptionalFloat result;
    FloatSource source;
};

float lambda_a988cd2d_op_call(FloatSource* source);

const OptionalFloat& BSTCachedCalculation_op_call_40(CachedFloat* cache)
{
    if (!cache->result.hasValue)
        cache->result.Set(lambda_a988cd2d_op_call(&cache->source));
    return cache->result;
}
}   // namespace f4m_140ade6f0

// @f4 0x140ade720
// BSTCachedCalculation<<lambda_aa5ded432fc86a1042d39a3f05d91167> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade730 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct CachedLookup_140ade730 {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_6(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);   // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedLookup_140ade730* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the value up the first time and returns the
// cache.
CachedLookup_140ade730* BSTCachedCalculation_op_call_41(CachedLookup_140ade730* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_6(cache->source)));
    }
    return cache;
}
}   // namespace f4m_140ade730

// @f4 0x140ade940
// BSTCachedCalculation<<lambda_b540a6ac14bfc19a20875d5f4f9a8dbf> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade950 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x0.
struct CacheRecord_0 {
    uint32_t field;  // 0
};

CacheRecord_0* BSTCachedCalculation_op_call_2(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_0 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_0* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_0* BSTCachedCalculation_op_call_42(CachedFieldU32_0* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_op_call_2(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140ade950

// @f4 0x140ade980
// BSTCachedCalculation<<lambda_b6076428a07ee05cbcaf58b9592808c8> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade990 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object5* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    int m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
Object3* BSTCachedCalculation_op_call(void*);

Object* BSTCachedCalculation_op_call_4(Object* apArg1)
{
    Object4* tmp;
    void* value4;
    Object2* value;
    Object3* result;
    void* result2;
    Object5* value7;
    void* value6;
    Object6* sub;
    long result3;
    void* result4;
    int value14;
    Object7* sub2;
    long result5;
    void* result6;
    if (apArg1->m8 == 0)
    {
        value4 = apArg1->m10;
        if (apArg1->m10->m4 == 0)
        {
            value = apArg1->m10;
            result = (Object3*)BSTCachedCalculation_op_call(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->m0;
            }
            else
            {
                value->m0 = result->m0;
                value->m4 = 1;
            }
            value4 = value;
        }
        tmp = 0;
        result2 = BSPointerHandleManagerInterface_GetSmartPointer(value4, &tmp);
        if (apArg1->m8 != 0)
        {
            if ((void*)apArg1->m0 == (void*)tmp)
            {
                goto L_b4;
            }
            value7 = apArg1->m0;
            if (tmp != 0)
            {
                value6 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value7 = (Object5*)value6;
            }
            apArg1->m0 = (Object5*)tmp;
            if (value7 == 0)
            {
                goto L_b4;
            }
            sub = (Object6*)&value7->m20;
            result3 = _InterlockedDecrement((long*)&sub->m8);
            if (((result3) & 0x3ff) == 0)
            {
                result4 = sub->vf1();
            }
        }
        else
        {
            apArg1->m0 = (Object5*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object5*)tmp;
            apArg1->m8 = 1;
        }
        L_b4: ;
        value14 = -1;
        if (tmp != 0)
        {
            sub2 = (Object7*)&tmp->m20;
            result5 = _InterlockedDecrement((long*)&sub2->m8);
            if (((result5) & 0x3ff) == 0)
            {
                result6 = sub2->vf1();
            }
            value14 = result5;
        }
    }
    return apArg1;
}
}   // namespace f4m_140ade990

// @f4 0x140adea70
// BSTCachedCalculation<<lambda_b80b673924f6b64da18168ca8a69b3fe> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adea80 {
struct CachedValue
{
    int value;
    bool initialized;
    void *source;
};

struct CachedResult
{
    bool value;
    bool initialized;
    CachedValue *source;
};

extern int DAT_14377c550;
int lambda_0369d940_op_call(void **source);

CachedResult *BSTCachedCalculation_op_call_11(CachedResult *result)
{
    if (!result->initialized) {
        CachedValue *source = result->source;
        if (!source->initialized) {
            source->value = lambda_0369d940_op_call(&source->source);
            if (!source->initialized)
                source->initialized = true;
        }
        result->value = abs(source->value) > DAT_14377c550;
        if (!result->initialized)
            result->initialized = true;
    }
    return result;
}
}   // namespace f4m_140adea80

// @f4 0x140adeae0
// BSTCachedCalculation<<lambda_ba98617837fa1a780a8bad2ae1e3d4b8> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adeaf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object5* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    int m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
Object3* BSTCachedCalculation_op_call_3(void*);

Object* BSTCachedCalculation_op_call_6(Object* apArg1)
{
    Object4* tmp;
    void* value4;
    Object2* value;
    Object3* result;
    void* result2;
    Object5* value7;
    void* value6;
    Object6* sub;
    long result3;
    void* result4;
    int value14;
    Object7* sub2;
    long result5;
    void* result6;
    if (apArg1->m8 == 0)
    {
        value4 = apArg1->m10;
        if (apArg1->m10->m4 == 0)
        {
            value = apArg1->m10;
            result = (Object3*)BSTCachedCalculation_op_call_3(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->m0;
            }
            else
            {
                value->m0 = result->m0;
                value->m4 = 1;
            }
            value4 = value;
        }
        tmp = 0;
        result2 = BSPointerHandleManagerInterface_GetSmartPointer(value4, &tmp);
        if (apArg1->m8 != 0)
        {
            if ((void*)apArg1->m0 == (void*)tmp)
            {
                goto L_b4;
            }
            value7 = apArg1->m0;
            if (tmp != 0)
            {
                value6 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value7 = (Object5*)value6;
            }
            apArg1->m0 = (Object5*)tmp;
            if (value7 == 0)
            {
                goto L_b4;
            }
            sub = (Object6*)&value7->m20;
            result3 = _InterlockedDecrement((long*)&sub->m8);
            if (((result3) & 0x3ff) == 0)
            {
                result4 = sub->vf1();
            }
        }
        else
        {
            apArg1->m0 = (Object5*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object5*)tmp;
            apArg1->m8 = 1;
        }
        L_b4: ;
        value14 = -1;
        if (tmp != 0)
        {
            sub2 = (Object7*)&tmp->m20;
            result5 = _InterlockedDecrement((long*)&sub2->m8);
            if (((result5) & 0x3ff) == 0)
            {
                result6 = sub2->vf1();
            }
            value14 = result5;
        }
    }
    return apArg1;
}
}   // namespace f4m_140adeaf0

// @f4 0x140adebd0
// BSTCachedCalculation<<lambda_bb52476c30ae785d01a04578a637eacb> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adebe0 {
struct Form_140adebe0 {
    char pad[0x130];
    uint32_t flags;
};

struct Src_140adebe0 {};

Form_140adebe0** BSTCachedCalculation_op_call_6(Src_140adebe0* src);
Form_140adebe0* GetAsActor_f(Form_140adebe0* form);

struct LazyForm_140adebe0 {
    Form_140adebe0* value;
    bool valid;
    Src_140adebe0* src;

    Form_140adebe0* Get()
    {
        if (!valid) {
            Form_140adebe0* v = GetAsActor_f(*BSTCachedCalculation_op_call_6(src));
            value = v;
            if (!valid)
                valid = true;
        }
        return value;
    }
};

struct LazyFlag_140adebe0 {
    bool value;
    bool valid;
    LazyForm_140adebe0* form;
};

LazyFlag_140adebe0* BSTCachedCalculation_op_call_43(LazyFlag_140adebe0* self)
{
    if (!self->valid) {
        self->value = (self->form->Get()->flags & 0x1e0000) == 0xe0000;
        if (!self->valid)
            self->valid = true;
    }
    return self;
}
}   // namespace f4m_140adebe0

// @f4 0x140adec50
// BSTCachedCalculation<<lambda_bf069a7c8ec8c216d9da7291f1c17014> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adec60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object4* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x98];
    unsigned char m98;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);

Object* BSTCachedCalculation_op_call_8(Object* apArg1)
{
    Object3* tmp;
    void* value;
    void* result;
    Object4* value4;
    void* value3;
    Object5* sub;
    long result2;
    void* result3;
    Object6* sub2;
    void* result5;
    if (apArg1->m8 == 0)
    {
        value = &apArg1->m10->m98;
        tmp = 0;
        result = BSPointerHandleManagerInterface_GetSmartPointer(value, &tmp);
        if (apArg1->m8 != 0)
        {
            if ((void*)apArg1->m0 == (void*)tmp)
            {
                goto L_9b;
            }
            value4 = apArg1->m0;
            if (tmp != 0)
            {
                value3 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value4 = (Object4*)value3;
            }
            apArg1->m0 = (Object4*)tmp;
            if (value4 == 0)
            {
                goto L_9b;
            }
            sub = (Object5*)&value4->m20;
            result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result2 - 1) & 0x3ff) == 0)
            {
                result3 = sub->vf1();
            }
        }
        else
        {
            apArg1->m0 = (Object4*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object4*)tmp;
            apArg1->m8 = 1;
        }
        L_9b: ;
        if (tmp != 0)
        {
            sub2 = (Object6*)&tmp->m20;
            if (((_InterlockedExchangeAdd((long*)&sub2->m8, -1) - 1) & 0x3ff) == 0)
            {
                result5 = sub2->vf1();
            }
        }
    }
    return apArg1;
}
}   // namespace f4m_140adec60

// @f4 0x140adee10
// BSTCachedCalculation<<lambda_c802a36fe69432df96a56920b66f2fce> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adee20 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_44();
};

uint8_t lambda_c802a36f_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_44()
{
    if (!ready) {
        value = lambda_c802a36f_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adee20

// @f4 0x140adee70
// BSTCachedCalculation<<lambda_d21961f49b025846f0472e6344e735b3> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adee80 {
class LazySource;

float lambda_d21961f4_op_call(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_addr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    char key[8];  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_addr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_addr8* BSTCachedCalculation_op_call_45(LazyValue_f32_4_addr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_d21961f4_op_call(cache->key));
    }
    return cache;
}
}   // namespace f4m_140adee80

// @f4 0x140adefb0
// BSTCachedCalculation<<lambda_db3130bb5537a744b5afe8e3402df052> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adefc0 {
uint64_t GetAsActor_f(uint64_t);
uint64_t TESObjectREFR_GetDisplayFullName(uint64_t);
uint64_t BSTCachedCalculation_op_call_8(uint64_t);
void BSFixedString_ctor(uint64_t, uint64_t);
void BSFixedString_ctor_3(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);
void BSFixedString_op_assign(uint64_t, uint64_t);

int64_t BSTCachedCalculation_op_call_46(int64_t arg1)
{
  uint64_t *value1;
  uint64_t *value2;
  uint64_t value3;
  uint8_t value4 [8];
  
  if (*(char *)(arg1 + 8) == 0) {
    value1 = *(uint64_t **)(arg1 + 0x10);
    if (*(char *)(value1 + 1) == 0) {
      value2 = (uint64_t *)BSTCachedCalculation_op_call_8((uint64_t)(value1[2]));
      value3 = GetAsActor_f((uint64_t)(*value2));
      *value1 = value3;
      if (*(char *)(value1 + 1) == 0) {
        *(uint8_t *)(value1 + 1) = 1;
      }
    }
    value3 = TESObjectREFR_GetDisplayFullName((uint64_t)(*value1));
    BSFixedString_ctor((uint64_t)(value4), (uint64_t)(value3));
    if (*(char *)(arg1 + 8) != 0) {
      BSFixedString_op_assign((uint64_t)(arg1), (uint64_t)(value4));
      BSFixedString_dtor((uint64_t)(value4));
      return arg1;
    }
    BSFixedString_ctor_3((uint64_t)(arg1), (uint64_t)(value4));
    *(uint8_t *)(arg1 + 8) = 1;
    BSFixedString_dtor((uint64_t)(value4));
  }
  return arg1;
}
}   // namespace f4m_140adefc0

// @f4 0x140adf050
// BSTCachedCalculation<<lambda_dbafc51c4bc80cc4db01433a466f7691> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adf060 {
uint64_t Actor_IsInCombatWithActor(uint64_t, uint64_t);
uint64_t BSTCachedCalculation_op_call_8(uint64_t);
uint64_t GetAsActor_f(uint64_t);

extern uint64_t pPlayer;

uint64_t BSTCachedCalculation_op_call_12(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = pPlayer;
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint8_t value361 = *reinterpret_cast<const uint8_t*>(value321 + 0x8);
        if (!(value361 != 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value321 + 0x10);
            const uint64_t callResult461 = BSTCachedCalculation_op_call_8(value421);
            const uint64_t value511 = *reinterpret_cast<const uint64_t*>(callResult461);
            const uint64_t callResult541 = GetAsActor_f(value511);
            const uint8_t value591 = *reinterpret_cast<const uint8_t*>(value321 + 0x8);
            *reinterpret_cast<uint64_t*>(value321) = callResult541;
            if (!(value591 != 0)) {
                *reinterpret_cast<uint8_t*>(value321 + 0x8) = 1;
            }
        }
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value321);
        const uint64_t callResult781 = Actor_IsInCombatWithActor(value721, value201);
        const uint8_t value831 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(callResult781);
        if (!(value831 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x1) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140adf060

// @f4 0x140adf0d0
// BSTCachedCalculation<<lambda_dd470f018b17e399d77ea618e82f2ec9> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adf0e0 {
uint64_t Actor_GetHostileToActor(uint64_t, uint64_t);
uint64_t BSTCachedCalculation_op_call_8(uint64_t);
uint64_t GetAsActor_f(uint64_t);

extern uint64_t pPlayer;

uint64_t BSTCachedCalculation_op_call_47(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = pPlayer;
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint8_t value361 = *reinterpret_cast<const uint8_t*>(value321 + 0x8);
        if (!(value361 != 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value321 + 0x10);
            const uint64_t callResult461 = BSTCachedCalculation_op_call_8(value421);
            const uint64_t value511 = *reinterpret_cast<const uint64_t*>(callResult461);
            const uint64_t callResult541 = GetAsActor_f(value511);
            const uint8_t value591 = *reinterpret_cast<const uint8_t*>(value321 + 0x8);
            *reinterpret_cast<uint64_t*>(value321) = callResult541;
            if (!(value591 != 0)) {
                *reinterpret_cast<uint8_t*>(value321 + 0x8) = 1;
            }
        }
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value321);
        const uint64_t callResult781 = Actor_GetHostileToActor(value721, value201);
        const uint8_t value831 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(callResult781);
        if (!(value831 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x1) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140adf0e0

// @f4 0x140adf150
// BSTCachedCalculation<<lambda_de98560c396ed54936144189f10bfc17> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adf160 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_op_call_8(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

bool ActorUtils_IsLegendaryNPC(CachedObject* object);  // the test

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_8(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_op_call_48(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, ActorUtils_IsLegendaryNPC(GetCached(cache)));
    }
    return test;
}
}   // namespace f4m_140adf160

// @f4 0x140adf1c0
// BSTCachedCalculation<<lambda_e1ca7b0c21717b4262cf27f6c91e5194> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adf1d0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_49();
};

uint8_t lambda_e1ca7b0c_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_49()
{
    if (!ready) {
        value = lambda_e1ca7b0c_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adf1d0

// @f4 0x140adf200
// BSTCachedCalculation<<lambda_ebed50ea2226a122736c4908991c3de8> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adf210 {
uint64_t lambda_80ecd673_op_call(uint64_t);

uint64_t BSTCachedCalculation_op_call_7(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value201 + 0x4);
        if (!(value241 != 0)) {
            const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value201 + 0x8);
            const uint64_t callResult341 = lambda_80ecd673_op_call(value301);
            const uint8_t value391 = *reinterpret_cast<const uint8_t*>(value201 + 0x4);
            *reinterpret_cast<uint32_t*>(value201) = static_cast<uint32_t>(callResult341);
            if (!(value391 != 0)) {
                *reinterpret_cast<uint8_t*>(value201 + 0x4) = 1;
            }
        }
        const uint64_t value511 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint32_t value551 = *reinterpret_cast<const uint32_t*>(value511 + 0xa0);
        const uint32_t value611 = *reinterpret_cast<const uint32_t*>(value201);
        const uint8_t value711 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(static_cast<int32_t>(value611) <= static_cast<int32_t>(value551));
        if (!(value711 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x1) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140adf210

// @f4 0x140adf270
// BSTCachedCalculation<<lambda_ede42fd1b33188d4439000a6405fdf7e> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adf280 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_50();
};

uint8_t lambda_ede42fd1_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_50()
{
    if (!ready) {
        value = lambda_ede42fd1_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adf280

// @f4 0x140adf2b0
// BSTCachedCalculation<<lambda_f736af1ea87ee67b516d19ecc41ef233> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adf2c0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_51();
};

uint8_t lambda_f736af1e_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_51()
{
    if (!ready) {
        value = lambda_f736af1e_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adf2c0

// @f4 0x140adf2f0
// BSTCachedCalculation<<lambda_fc4892b8dd79df846bd920ec7491852e> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adf300 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_52();
};

uint8_t lambda_fc4892b8_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_52()
{
    if (!ready) {
        value = lambda_fc4892b8_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adf300

// @f4 0x140adf330
// BSTCachedCalculation<<lambda_ff05af96fd66394867fb17d57c48cbed> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adf340 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_53();
};

uint8_t lambda_ff05af96_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_53()
{
    if (!ready) {
        value = lambda_ff05af96_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140adf340

// @f4 0x140adf370
// BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData::`scalar deleting destructor'
namespace f4m_140adf380 {
extern "C" {
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor: clear the init flag and optionally register the sink.
void* BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140adf380

// @f4 0x140adf3c0
// BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData::`scalar deleting destructor'
namespace f4m_140adf3d0 {
extern "C" {
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor_2: clear the init flag and optionally register the sink.
void* BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor_2(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140adf3d0

// @f4 0x140adf410
// BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData::`scalar deleting destructor'
namespace f4m_140adf420 {
extern "C" {
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor_3: clear the init flag and optionally register the sink.
void* BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor_3(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140adf420

// @f4 0x140adf460
// BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData::`scalar deleting destructor'
namespace f4m_140adf470 {
extern "C" {
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor_4: clear the init flag and optionally register the sink.
void* BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor_4(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140adf470

// @f4 0x140adf550
// BSTValueEventSource<HUDEnemyHealthDisplayEvent>::ClearValueIfHasValue   bstvalueevent.h:400
namespace f4m_140adf560 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSFixedString_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x18 bytes): destroying it releases what it holds.
struct KeptSourceValue_18_141b41e60 {
    ~KeptSourceValue_18_141b41e60() { BSFixedString_dtor(this); }

    char unk[0x18];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x20) under its spin lock at +0x28.
struct LockedValueSource_28_20 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_18_141b41e60> value;  // 8
    char unk021[0x7];
    BSSpinLock lock;  // 28
};

void BSTValueEventSource_BroadcastEvent(LockedValueSource_28_20* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value and, when there was one, tells the sinks.
void BSTValueEventSource_ClearValueIfHasValue(LockedValueSource_28_20* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->value.present) {
        source->value.Reset();
        BSTValueEventSource_BroadcastEvent(source);
    }
}
}   // namespace f4m_140adf560

// @f4 0x140adf5c0
// BSTValueEventSink<PlayerActivatePickRefEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140adf5d0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class TESObjectREFR;

template <int N, int M>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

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

class PlayerActivatePickRefEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> {};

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
        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140adf5d0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData
BSTValueEventSink<PlayerActivatePickRefEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace f4m_140adf5d0

// @f4 0x140adf660
// BSTValueEventSink<PlayerAutoAimActorEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140adf670 {
// The snapshot the function fills in.  src: reasoned name
struct StateSnapshot
{
    int m_iValue;              // +0x00
    volatile unsigned char m_bValid;    // +0x04
    char pad05[0x03];
    unsigned char m_ucFlags;   // +0x08
};

// The state being read.  src: reasoned name
struct StateObject
{
    char pad0[0x08];
    int m_iField8;              // +0x08
    unsigned char m_bFieldC;    // +0x0C
    char pad0D[0x03];
    unsigned char m_ucField10;  // +0x10
    char pad11[0x03];
    BSSpinLock m_lock;          // +0x14
};

// Takes the spin lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* aLock, int aMode);

// Atomically decrements.  src: reasoned name
extern "C" long _InterlockedDecrement(volatile long* aValue);

// Atomically exchanges when equal.  src: reasoned name
extern "C" long _InterlockedCompareExchange(volatile long* aValue, long aExchange, long aComparand);

// Reads a snapshot of the state under the lock.
// src: reasoned name
StateSnapshot& BSTValueEventSink_CopyEventData_2(StateObject* self, StateSnapshot* aOut, int aFlags)
{
    BSSpinLock* lock = &self->m_lock;
    BSSpinLock_Lock(lock, 0);

    aOut->m_bValid = 0;
    if (self->m_bFieldC)
    {
        aOut->m_iValue = self->m_iField8;
        aOut->m_bValid = 1;
    }
    aOut->m_ucFlags = self->m_ucField10;

    if (0 != (aFlags & 1))
        self->m_ucField10 = 0;

    if (0 != (aFlags & 2))
    {
        if (self->m_bFieldC)
            self->m_bFieldC = 0;
    }

    if (lock)
    {
        long count = lock->lockCount;
        long next = count - 1;
        if (next == 0)
        {
            lock->owningThread = (unsigned int)next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return *aOut;
}
}   // namespace f4m_140adf670

// @f4 0x140adf700
// BSTValueEventSink<VATSCommandTargetEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140adf710 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class TESObjectREFR;

template <int N, int M>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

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

class VATSCommandTargetEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> {};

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
        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140adf710
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData
BSTValueEventSink<VATSCommandTargetEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace f4m_140adf710

// @f4 0x140adf7a0
// BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::CopyEventData   bstvalueevent.h:218
namespace f4m_140adf7b0 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (&value) T(other.value);
            hasValue = true;
        }
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class VATSForcedEnemyHealthPercentEvent;

// The value type an event carries.  src: reasoned (4 bytes, from the copy)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<VATSForcedEnemyHealthPercentEvent> {
    typedef uint32_t Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();

    BSTEventValueData CopyEventData();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// A copy of the event data, taken under the lock.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::CopyEventData()
{
    BSAutoLock locker(dataLock);
    return eventData;
}
}   // namespace f4m_140adf7b0

// @f4 0x140adfb80
// BSTValueEventSource<HUDEnemyHealthDisplayEvent>::QHasValue   bstvalueevent.h:385
namespace f4m_140adfb90 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x20 guarded by the lock at +0x28.
struct LockedFlagF20L28 {
    char unk00[0x20];
    bool flag;            // 20
    char pad[0x7];
    BSSpinLock lock;      // 28
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_QHasValue(LockedFlagF20L28* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_140adfb90

// @f4 0x142a81b40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a81b50 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a81b50

// @f4 0x142a81b60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a81b70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a81b70

// @f4 0x142a81b80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a81b90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a81b90

// @f4 0x142a81b90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a81ba0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a81ba0

// @f4 0x142a81bb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a81bc0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a81bc0

// @f4 0x142a81bd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a81be0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a81be0

// @f4 0x142a81bf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a81c00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a81c00

// @f4 0x142a81cd0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a81ce0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a66a84;
extern float DAT_145a66a88;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a66a84 = fBS2HkScaleSC_f;
    DAT_145a66a88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a81ce0

// @f4 0x142a81d00
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a81d10 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a66a74;
extern float DAT_145a66a78;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a66a74 = fHk2BSScaleSC;
    DAT_145a66a78 = fHk2BSScaleSC;
}
}   // namespace f4m_142a81d10

// @f4 0x142bcb310
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcb320 {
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
void DestroyNiPtrArray_142bcb320() {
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
}   // namespace f4m_142bcb320
