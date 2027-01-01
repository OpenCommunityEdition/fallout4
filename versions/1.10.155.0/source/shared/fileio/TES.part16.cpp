#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1400f41d0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1400f41d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1400f41d0

// @f4 0x1400f41f0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1400f41f0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1400f41f0

// @f4 0x1400f4230
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_1400f4230 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1400f4230

// @f4 0x1400f4250
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1400f4250 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1400f4250

// @f4 0x1400f4260
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400f4260 {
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
}   // namespace f4m_1400f4260

// @f4 0x1400f42b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400f42b0 {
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
}   // namespace f4m_1400f42b0

// @f4 0x1400f4320
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1400f4320 {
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
}   // namespace f4m_1400f4320

// @f4 0x1400f4380
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1400f4380 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1400f4380;

class Checker_1400f4380 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1400f4380* a_item);  // 20
};

struct Callback_1400f4380 {
    bool*              result;   // 00
    Checker_1400f4380* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1400f4380* a_item);
};

uint32_t Callback_1400f4380::lambda_8070c6ed_op_call(void* a_key, Item_1400f4380* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1400f4380

// @f4 0x1400f43c0
// AddCellGrassTask::AddCellGrassTask   tes.cpp:10884
namespace f4m_1400f43c0 {
extern "C" void QueuedFile_ctor(void* self, uint32_t a, uint32_t b, bool c);
extern "C" void TESObjectCELL_GetDataXandY(void* a, void* b, void* c);
extern "C" void* DAT_142c55708;

struct AddCellGrassTask_1400f43c0 {
    void* vtable;
    uint8_t unk08[0x58];
    void* ptr60;
    uint32_t unk68;
    uint32_t unk6c;
    uint8_t unk70;
};

extern "C" AddCellGrassTask_1400f43c0* AddCellGrassTask_ctor(AddCellGrassTask_1400f43c0* self, void* arg)
{
    QueuedFile_ctor(self, 4, 0, true);
    self->vtable = &DAT_142c55708;
    self->ptr60 = arg;
    self->unk70 = 0;
    TESObjectCELL_GetDataXandY(arg, &self->unk68, &self->unk6c);
    return self;
}
}   // namespace f4m_1400f43c0

// @f4 0x1400f45a0
// AddCellGrassTask::Run   tes.cpp:10482
namespace f4m_1400f45a0 {
struct Object;

struct Member70_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
	char pad68[0x8];
	Member70_Object k70;
};

extern unsigned __int64 DAT_1458d0a98;
void BGSGrassManager_AddCellGrass(unsigned __int64, unsigned __int64, void*);

void AddCellGrassTask_Run(Object* apThis)
{
	BGSGrassManager_AddCellGrass(DAT_1458d0a98, apThis->u60, &apThis->k70);
}
}   // namespace f4m_1400f45a0

// @f4 0x1400f46d0
// LoadingStatusChanged::UnregisterForEvent   tes.cpp:493
namespace f4m_1400f46d0 {
struct Object;
struct Owner;
Owner* LoadingStatusChanged_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LoadingStatusChanged_UnregisterForEvent(Object* object)
{
    BSTEventSource_UnregisterSink(LoadingStatusChanged_QEventSource(object), object);
}
}   // namespace f4m_1400f46d0
