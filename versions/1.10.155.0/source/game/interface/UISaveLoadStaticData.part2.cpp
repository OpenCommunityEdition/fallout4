#include "f4_common.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "NiAVObject.h"
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include <intrin.h>

// @f4 0x1412bdab0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412bdac0 {
extern "C" {
void BSResource_Streamer_RescheduleEntry(void* a, void* b, uint32_t c);
extern void* DAT_1458cd0a0;
}

// lambda_3917b636_op_call: forward a non-null pointer to the global dispatcher.
bool lambda_3917b636_op_call(void* self, void** arg)
{
    void* value = *arg;
    if (value) {
        void* global = DAT_1458cd0a0;
        BSResource_Streamer_RescheduleEntry((char*)global + 0x200, value, *(uint32_t*)self);
    }
    return false;
}
}   // namespace f4m_1412bdac0

// @f4 0x1412bdb00
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412bdb10 {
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
}   // namespace f4m_1412bdb10

// @f4 0x1412bdb50
// UISaveLoadStaticData::SaveGame   uisaveloadstaticdata.cpp:25
namespace f4m_1412bdb60 {
// src: PC_PDB_2019 0x1412bdb60 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for bool 0x140006c00, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (SaveGame)
class HelpMessageManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (SaveGame)
class FavoritesManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (SaveGame)
class HolotapeDataManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// The three managers' singleton instances: the pinstanceS of BSTSingletonSDMBase<BSTSDMTraits<T,
// BSTSingletonSDMOpStaticBuffer<T> > >::QInstancePtr for each (src: PDB 1.10.155), one instance each, not named in the
// shared map
extern HelpMessageManager* DAT_1459da118;
extern FavoritesManager* DAT_145a5fc90;
extern HolotapeDataManager* DAT_145a67e60;

namespace UISaveLoadStaticData
{
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
}

// Marks the interface's data as present, then lets the help message, favorites and holotape managers save theirs.
// The metadata argument is unused by this write and the game's code shows no value for it: written 0.
void UISaveLoadStaticData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    if (apSaveGameBuffer)
    {
        bool bmisc = true;
        apSaveGameBuffer->SaveData(&bmisc, sizeof(bmisc), 0);
        DAT_1459da118->SaveGame(apSaveGameBuffer);
        DAT_145a5fc90->SaveGame(apSaveGameBuffer);
        DAT_145a67e60->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_1412bdb60

// @f4 0x1412bdbd0
// UISaveLoadStaticData::LoadGame   uisaveloadstaticdata.cpp:45
namespace f4m_1412bdbe0 {
void BGSLoadGameBuffer_LoadDataEndian(char*, uint8_t*, uint32_t, uint32_t);
void QuestMenuUtils_SetDisplayingMiscObjectives(uint8_t);
void HelpMessageManager_LoadGame(char*, char*);
void FavoritesManager_LoadGame(char*, char*);
void HolotapeDataManager_LoadGame(char*, char*);
extern char* DAT_1459da118;
extern char* DAT_145a5fc90;
extern char* DAT_145a67e60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void UISaveLoadStaticData_LoadGame(char* arg0)
{
    uint8_t out1;
    if (arg0 != 0) {
        out1 = 0x0;
        BGSLoadGameBuffer_LoadDataEndian(arg0, &out1, 1, 1);
        uint8_t value2 = out1;
        QuestMenuUtils_SetDisplayingMiscObjectives(value2);
        char* value4 = DAT_1459da118;
        HelpMessageManager_LoadGame(value4, arg0);
        char* value6 = DAT_145a5fc90;
        FavoritesManager_LoadGame(value6, arg0);
        char* value8 = DAT_145a67e60;
        HolotapeDataManager_LoadGame(value8, arg0);
    }
}
}   // namespace f4m_1412bdbe0

// @f4 0x1412bdc40
// UISaveLoadStaticData::Revert   uisaveloadstaticdata.cpp:65
namespace f4m_1412bdc50 {
extern void* DAT_1459d9dd0;
extern void* DAT_1459da118;
extern void* DAT_145a5fc90;
extern void* DAT_145a67e60;
void HolotapeDataManager_Revert(void*);
void PipboyManager_Revert(void*, void*);
void FavoritesManager_Revert(void*, void*);
void HelpMessageManager_Revert(void*, void*);

void UISaveLoadStaticData_Revert(void* apArg1)
{
    HelpMessageManager_Revert(DAT_1459da118, apArg1);
    FavoritesManager_Revert(DAT_145a5fc90, apArg1);
    PipboyManager_Revert(DAT_1459d9dd0, apArg1);
    HolotapeDataManager_Revert(DAT_145a67e60);
}
}   // namespace f4m_1412bdc50

// @f4 0x1412bdc90
// UISaveLoadStaticData::FinishLoadGame   uisaveloadstaticdata.cpp:80
namespace f4m_1412bdca0 {
extern void* DAT_1459da118;
extern void* DAT_145a5fc90;
void FavoritesManager_FinishLoadGame(void*, void*);
void HelpMessageManager_FinishLoadGame(void*, void*);

void UISaveLoadStaticData_FinishLoadGame(void* apArg1)
{
    HelpMessageManager_FinishLoadGame(DAT_1459da118, apArg1);
    FavoritesManager_FinishLoadGame(DAT_145a5fc90, apArg1);
}
}   // namespace f4m_1412bdca0

// @f4 0x1412bdcd0
// <lambda_f5313769fefc7482afb3f7bb9b1bce19>::operator()   bgsbasealias.h:166
namespace f4m_1412bdce0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_f5313769_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412bdce0

// @f4 0x1412bdd00
// <lambda_f5313769fefc7482afb3f7bb9b1bce19>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1412bdd10 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_f5313769(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412bdd10

// @f4 0x1412bdd40
// <lambda_b064fc8d70680f4cd8690bcb8a20ea3f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412bdd50 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b064fc8d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412bdd50

// @f4 0x1412bddc0
// <lambda_b8284df86fab493530dfe814ce0d4978>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412bddd0 {
extern unsigned __int64 DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry_2(__int64, __int64, int);

// Handle whose first member is the database entry pointer.  // src: PDB 1.10.155
struct ResHandle
{
	const void* pEntry;
};

// Reschedules a texture-streaming entry for the loaded handle.  // src: PDB 1.10.155
bool lambda_b8284df8_op_call(const ResHandle* aHandle, void** aEntries)
{
	void* entry = *aEntries;
	if (entry != nullptr)
		BSResource_Streamer_RescheduleEntry_2((__int64)(DAT_1458d0800 + 0x200), (__int64)entry,
			(int)(unsigned __int64)aHandle->pEntry);
	return false;
}
}   // namespace f4m_1412bddd0

// @f4 0x1412bde40
// <lambda_0d2b5add85447ce4dc2914f1d4e9ebca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412bde50 {
struct QueuedObject;
struct ReleaseQueue;

struct PendingQueues
{
    uint8_t queueState[0x200];
    uint64_t releaseQueueState;

    ReleaseQueue* GetReleaseQueue()
    {
        return reinterpret_cast<ReleaseQueue*>(&releaseQueueState);
    }
};

extern PendingQueues* DAT_1458cf070;

void BSResource_Streamer_RescheduleEntry_3(ReleaseQueue* queue, QueuedObject* object, uint32_t reason);

struct ReleaseVisitor
{
    uint32_t reason;

    bool lambda_0d2b5add_op_call(QueuedObject* const& object) const;
};

bool ReleaseVisitor::lambda_0d2b5add_op_call(QueuedObject* const& object) const
{
    QueuedObject* current = object;
    if (current)
        BSResource_Streamer_RescheduleEntry_3(DAT_1458cf070->GetReleaseQueue(), current, reason);
    return false;
}
}   // namespace f4m_1412bde50

// @f4 0x1412bdec0
// <lambda_3b2bfefd9fe53397d3986ccc1db6c7d5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412bded0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3b2bfefd_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412bded0

// @f4 0x1412bdf40
// <lambda_129643319a62067db58e271d792866d4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412bdf50 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_12964331_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412bdf50

// @f4 0x1412bdfb0
// <lambda_a2aa8df5f9dbef57922f1e8fd9f9965a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412bdfc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412bdfc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412bdfc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412bdfc0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1412bdfc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_a2aa8df5_op_call(void* context, Entry1412bdfc0** item)
{
    EntryManager1412bdfc0* manager = DAT_1458cd0a0;
    Entry1412bdfc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412bdfc0

// @f4 0x1412be000
// <lambda_a2aa8df5f9dbef57922f1e8fd9f9965a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412be010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a2aa8df5(ManagedObject* const& object)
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
}   // namespace f4m_1412be010

// @f4 0x1412be060
// <lambda_e6f52dd9aa42ed5ab778a50aed27ad1d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412be070 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e6f52dd9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1412be070

// @f4 0x1412be080
// <lambda_e6f52dd9aa42ed5ab778a50aed27ad1d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412be090 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_e6f52dd9(void* entry)
{
    BSResource_EntryDB_Force(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_1412be090

// @f4 0x1412be0b0
// <lambda_6b06fcbccd47208f10a3de4893da42d5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412be0c0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_6b06fcbc_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1412be0c0

// @f4 0x1412be0d0
// <lambda_6b06fcbccd47208f10a3de4893da42d5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412be0e0 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_2(void* owner, void* entry);

bool lambda_6b06fcbc(void* entry)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_1412be0e0

// @f4 0x1412be120
// <lambda_806926fcbe5891ff018719c7df1cd1ee>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412be130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_806926fc_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412be130

// @f4 0x1412be170
// <lambda_806926fcbe5891ff018719c7df1cd1ee>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412be180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_806926fc(ManagedObject* const& object)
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
}   // namespace f4m_1412be180

// @f4 0x1412be1f0
// <lambda_5c80f8892e715fa69521aa91dfe52ffe>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412be200 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force_3(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_5c80f889_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1412be200

// @f4 0x1412be210
// <lambda_5c80f8892e715fa69521aa91dfe52ffe>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412be220 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(void* owner, void* entry);

bool lambda_5c80f889(void* entry)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412be220

// @f4 0x142ad1550
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad1560 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad1560

// @f4 0x142ad1570
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad1580 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad1580

// @f4 0x142ad1590
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad15a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad15a0

// @f4 0x142ad15a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad15b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// src: reasoned name; caches the reciprocal of a floating-point configuration value.
void InitializeReciprocalConfigurationValue()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad15b0

// @f4 0x142ad15c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad15d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad15d0

// @f4 0x142ad15e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad15f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad15f0

// @f4 0x142ad1600
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad1610 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad1610

// @f4 0x142ad1620
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad1630 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adc624;
extern float DAT_145adc628;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adc624 = fBS2HkScaleSC_f;
	DAT_145adc628 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad1630

// @f4 0x142ad1650
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad1660 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adc614;
extern float DAT_145adc618;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adc614 = fHk2BSScaleSC;
	DAT_145adc618 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad1660

// @f4 0x142bf6920
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf6930 {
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
}   // namespace f4m_142bf6930
