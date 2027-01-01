#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <cstdlib>
#include <cstring>
#include <new>

// @f4 0x140fa1700
// <lambda_00973156bc92917fe57a4944f6280dd0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa1710 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_00973156_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa1710

// @f4 0x140fa1810
// <lambda_b4af17876ee6282d90848eb0d88fab93>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa1820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b4af1787_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fa1820

// @f4 0x140fa1860
// <lambda_b4af17876ee6282d90848eb0d88fab93>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fa1870 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b4af1787(ManagedObject* const& object)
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
}   // namespace f4m_140fa1870

// @f4 0x140fa1970
// BSAnimationGraphManager::VisitActiveGraph<AnimationSystemUtils::VisithkbGraphFunctor<FootIKUtils::FootIKUtilFunctor> >   bsanimationgraphmanager.h:183
namespace f4m_140fa1980 {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();
void** BShkbAnimationGraph_GetGraphTypeImpl(void* entry) throw();
void FootIKUtils_FootIKUtilFunctor_op_call(void* target, void* entry) throw();

extern void* BShkbAnimationGraph_GraphTypeName;

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedThreadContext() { etMemContextS = saved; }
    uint32_t saved;
};

// A one-slot small array of entry pointers (inline storage while the top capacity bit is set).
struct EntrySmallArray140fa1980 {
    uint32_t capacity;
    union {
        void** heapData;
        void* localData[1];
    };
    BSTArrayBase count;

    void** GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct EntryQueue140fa1980 {
    char pad00[0x40];
    EntrySmallArray140fa1980 entries;
    char pad58[0xc8 - 0x58];
    BSSpinLock lock;
    char padD0[0x8];
    uint32_t currentIndex;
};

// src: reasoned name (passes the current queue entry to the target when it is of the expected type)
void ProcessCurrentEntry_140fa1980(EntryQueue140fa1980* queue, void** target)
{
    ScopedThreadContext context(0x73);
    BSAutoLock guard(&queue->lock);
    uint32_t index = queue->currentIndex;
    if (index < queue->entries.count.size) {
        void** slot = &queue->entries.GetData()[index];
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            FootIKUtils_FootIKUtilFunctor_op_call(*target, *slot);
    }
}
}   // namespace f4m_140fa1980

// @f4 0x140fa1b10
// AnimationSystemUtils::VisithkbGraphFunctor<FootIKUtils::FootIKUtilFunctor>::operator()   animationsystemutils_visitor.h:38
namespace f4m_140fa1b20 {
struct UnkTyped_140fa1b20
{
    void* type;  // 00
};

struct UnkOwner_140fa1b20
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_140fa1b20* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int FootIKUtils_FootIKUtilFunctor_op_call(void* handler, void* object, UnkTyped_140fa1b20* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call(UnkOwner_140fa1b20* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140fa1b20* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = FootIKUtils_FootIKUtilFunctor_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140fa1b20

// @f4 0x142ab42f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab4300 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab4300

// @f4 0x142ab4360
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab4370 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab4370

// @f4 0x142ab4460
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab4470 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab4470

// @f4 0x142ab4540
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab4550 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6b84;
extern float DAT_145ad6b88;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6b84 = fBS2HkScaleSC_f;
    DAT_145ad6b88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab4550

// @f4 0x142ab4570
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab4580 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6b74;
extern float DAT_145ad6b78;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6b74 = fHk2BSScaleSC;
    DAT_145ad6b78 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab4580

// @f4 0x142be81a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be81b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be81b0
