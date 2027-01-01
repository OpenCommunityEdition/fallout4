#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140d55790
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d557a0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d557a0

// @f4 0x140d557e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d557f0 {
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
}   // namespace f4m_140d557f0

// @f4 0x140d55830
// MiscStatManager::Revert   miscstatssl.cpp:51
namespace f4m_140d55840 {
// vftable of MiscStatManager::`anonymous namespace'::RevertStatVisitor.  src: RTTI
extern const void* const DAT_142d3db78[];

// src: RTTI - MiscStatManager::`anonymous namespace'::RevertStatVisitor (only a vftable).
struct RevertStatVisitor140d55840 {
    const void* const* vftable;
};
// Visit every misc stat.
void MiscStatManager_VisitStats(RevertStatVisitor140d55840* visitor);

// src: RTTI - revert every misc stat.
void MiscStatManager_Revert()
{
    RevertStatVisitor140d55840 visitor;
    visitor.vftable = DAT_142d3db78;
    MiscStatManager_VisitStats(&visitor);
}
}   // namespace f4m_140d55840

// @f4 0x140d55860
// MiscStatManager::SaveGame   miscstatssl.cpp:59
namespace f4m_140d55870 {
struct Object;
struct Visitor;
struct Num;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

struct Visitor
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Num
{
    volatile unsigned int value; // +0x0
};

extern unsigned char DAT_142d3db68[];
void* MiscStatManager_VisitStats(void*);
unsigned int MiscStatManager_GetNumberOfStats(void*);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);

void MiscStatManager_SaveGame(Object* apArg1)
{
    Visitor visit;
    Num uiNum;
    unsigned int result = MiscStatManager_GetNumberOfStats(apArg1);
    uiNum.value = result;
    int value2 = apArg1->m14 + 4;
    if ((unsigned int)value2 > apArg1->m10)
    {
        BGSSaveGameBuffer_ExpandBuffer(apArg1, value2);
    }
    auto t1 = apArg1->m14;
    (*(int*)((uint8_t*)apArg1->m8 + ((unsigned int)t1))) = result;
    apArg1->m14 = value2;
    visit.m8 = apArg1;
    visit.m0 = DAT_142d3db68;
    MiscStatManager_VisitStats(&visit);
}
}   // namespace f4m_140d55870

// @f4 0x140d559b0
// <lambda_e694686ed37078725d8c9507c4a806b2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d559c0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e694686e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d559c0

// @f4 0x140d55a30
// <lambda_0023474961909d2ee5df24d4721fd1ce>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d55a40 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_00234749_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d55a40

// @f4 0x140d55ac0
// <lambda_8e81a50d46775463222a3cc0278f21aa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d55ad0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8e81a50d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d55ad0

// @f4 0x140d55ae0
// <lambda_8e81a50d46775463222a3cc0278f21aa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d55af0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_8e81a50d(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d55af0

// @f4 0x140d55b30
// <lambda_129e58cb5844983ff51f886ee895b69c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d55b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_129e58cb_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d55b40

// @f4 0x140d55b80
// <lambda_129e58cb5844983ff51f886ee895b69c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d55b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_129e58cb(ManagedObject* const& object)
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
}   // namespace f4m_140d55b90

// @f4 0x140d55c10
// MiscStatManager::`anonymous namespace'::RevertStatVisitor::Visit   miscstatssl.cpp:42
namespace f4m_140d55c20 {
char* BSFixedString_QString(char*);
void MiscStatManager_SetStat(uint32_t, char*, char*, uint32_t, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MiscStatManager_RevertStatVisitor_Visit(char* arg0, char* arg1, char* arg2, uint32_t arg3)
{
    char* result1 = BSFixedString_QString(arg2);
    MiscStatManager_SetStat(arg3, arg1, result1, 0, 0x1);
    return 1;
}
}   // namespace f4m_140d55c20

// @f4 0x140d55c50
// MiscStatManager::`anonymous namespace'::SaveStatVisitor::Visit   miscstatssl.cpp:24
namespace f4m_140d55c60 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BGSSaveGameBuffer: the data at 0x8, its capacity at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveString(const char* apString, unsigned int auiMaxLength) throw();

    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = uiPosition + sizeof(T);
        if (uiNewPosition > uiCapacity)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&pData[uiPosition]) = kValue;
        uiPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* pData;                // 0x08
    unsigned int uiCapacity;    // 0x10
    unsigned int uiPosition;    // 0x14
};

namespace MiscStatManager
{
    enum MISC_STAT_TYPE
    {
    };

    // src: PC_PDB_2019 (MiscStatManager::MiscStatVisitor)
    class MiscStatVisitor
    {
    public:
        virtual BSContainer::ForEachResult Visit(const BSFixedString& arStatID, const BSFixedString& arCategory, MISC_STAT_TYPE aeType, int iValue, bool statType) = 0;
    };

    namespace
    {
        // Saves each stat: its name, its type and its value (the buffer at 0x8).
        class SaveStatVisitor : public MiscStatVisitor
        {
        public:
            virtual BSContainer::ForEachResult Visit(const BSFixedString& arStatID, const BSFixedString& arCategory, MISC_STAT_TYPE aeType, int iValue, bool statType);

            BGSSaveGameBuffer* pBuffer;   // 0x08
        };

        // src: PC_PDB_2019 0x140d55c60
        BSContainer::ForEachResult SaveStatVisitor::Visit(const BSFixedString& arStatID, const BSFixedString& arCategory, MISC_STAT_TYPE aeType, int iValue, bool statType)
        {
            pBuffer->SaveString(arStatID.QString(), 0);
            pBuffer->SaveData(static_cast<unsigned char>(aeType));
            pBuffer->SaveData(iValue);
            return BSContainer::Continue;
        }
    }
}
}   // namespace f4m_140d55c60

// @f4 0x142aa3720
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa3730 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142aa3730

// @f4 0x142aa3750
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa3760 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa3760

// @f4 0x142aa3760
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa3770 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa3770

// @f4 0x142aa3770
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa3780 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa3780

// @f4 0x142aa3780
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa3790 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa3790

// @f4 0x142aa3790
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa37a0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa37a0

// @f4 0x142aa37b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa37c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa37c0

// @f4 0x142aa37d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa37e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa37e0

// @f4 0x142aa37e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa37f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa37f0

// @f4 0x142aa3800
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa3810 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa3810

// @f4 0x142aa3820
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa3830 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa3830

// @f4 0x142aa3840
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa3850 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa3850

// @f4 0x142aa3860
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa3870 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac6464;
extern float DAT_145ac6468;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac6464 = fBS2HkScaleSC_f;
	DAT_145ac6468 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa3870

// @f4 0x142aa3890
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa38a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac6454;
extern float DAT_145ac6458;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac6454 = fHk2BSScaleSC;
	DAT_145ac6458 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa38a0

// @f4 0x142bdc3c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdc3d0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bdc3d0

// @f4 0x142bdc420
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bdc430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bdc430

// @f4 0x142bdc430
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bdc440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bdc440

// @f4 0x142bdc440
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bdc450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bdc450
