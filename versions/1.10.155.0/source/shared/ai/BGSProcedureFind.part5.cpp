#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406d3390
// BGSInventoryList::ForEach<ValidateAndAddToObjectListFunctor>   bgsinventorylist.h:147
namespace f4m_1406d33a0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1406d33a0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1406d33a0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1406d33a0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1406d33a0 {
    explicit ReadLockGuard1406d33a0(ReadWriteLock1406d33a0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1406d33a0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1406d33a0* lock;
};

struct Collection1406d33a0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1406d33a0 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection1406d33a0::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard1406d33a0 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_1406d33a0

// @f4 0x1406d3880
// BGSPackageDataTypeCheck<BGSPackageDataObjectList,BGSPackageDataObjectList>::`scalar deleting destructor'
namespace f4m_1406d3890 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406d3890

// @f4 0x1406d3aa0
// BGSPackageDataTypeCheck<BGSPackageDataObjectList,BGSPackageDataObjectList>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_1406d3ab0 {
// src: reasoned name

extern unsigned char kPackageDataObjectListTypeName[];

void* BGSPackageDataTypeCheck_GetDefaultTypeName()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace f4m_1406d3ab0

// @f4 0x1406d3ae0
// BGSPackageDataTypeCheck<BGSPackageDataObjectList,BGSPackageDataObjectList>::GetTypeName   ipackagedata.h:143
namespace f4m_1406d3af0 {
// src: reasoned name

extern unsigned char kPackageDataObjectListTypeName[];

void* BGSPackageDataTypeCheck_GetTypeName()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace f4m_1406d3af0

// @f4 0x1406d3b50
// BGSPackageDataTypeCheck<BGSPackageDataObjectList,BGSPackageDataObjectList>::QInstanceS   ipackagedata.h:153
namespace f4m_1406d3b60 {
extern int DAT_145a05298;
extern unsigned char DAT_142cf3c10[];
extern void* DAT_145a05290;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();

void* BGSPackageDataTypeCheck_QInstanceS()
{
    if ((DAT_145a05298 & 1) == 0)
    {
        DAT_145a05298 = DAT_145a05298 | 1;
        DAT_145a05290 = DAT_142cf3c10;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    return &DAT_145a05290;
}
}   // namespace f4m_1406d3b60

// @f4 0x142a5a020
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5a030 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5a030

// @f4 0x142a5a040
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5a050 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5a050

// @f4 0x142bb9d80
// `BGSPackageDataTypeCheck<BGSPackageDataObjectList,BGSPackageDataObjectList>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142bb9d90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_145a05290;

void QInstanceS_2_destroy_Instance()
{
    DAT_145a05290 = &DAT_142c49858;
}
}   // namespace f4m_142bb9d90
