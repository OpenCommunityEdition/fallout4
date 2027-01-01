#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x140ae0080
// HUDTutorialText::HUDTutorialText   hudtutorialtext.cpp:24
namespace f4m_140ae0090 {
struct Object;

struct Memberf8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xa0];
	Memberf8_Object kf8;
};

extern void* DAT_142d19ee8[];
extern void* DAT_142d19f38[];
unsigned __int64 nsHUDModes_QTutorialTextModesA();
void HUDComponentBase_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64);
void BSTValueEventSink_ctor(void*);

Object* HUDTutorialText_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = nsHUDModes_QTutorialTextModesA();
	unsigned __int64 v0 = r0;
	HUDComponentBase_ctor(apThis, auiArg1, auiArg2, v0);
	apThis->pVtable = DAT_142d19ee8;
	apThis->pVtable50 = DAT_142d19f38;
	BSTValueEventSink_ctor(&apThis->kf8);
	return apThis;
}
}   // namespace f4m_140ae0090

// @f4 0x140ae0230
// <lambda_4951d418b22b161efe5c4b8650da8cc6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ae0240 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_4951d418_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ae0240

// @f4 0x140ae02b0
// <lambda_da44cb767779d003b3cc9d6c7d378219>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ae02c0 {
extern unsigned __int64 DAT_1438ccfd8;  // pinstanceS

void BSResource_Streamer_RescheduleEntry_2(__int64, __int64, int);  // Streamer<...>::RescheduleEntry

// lambda operator(): reschedule the entry held by the handle, then report handled=false.  // src: PDB 1.10.155
char lambda_da44cb76_op_call(const unsigned int* aHandle, __int64* entrySlot)
{
    __int64 entry = *entrySlot;
    if (entry)
        BSResource_Streamer_RescheduleEntry_2((__int64)DAT_1438ccfd8 + 0x200, entry, *aHandle);
    return 0;
}
}   // namespace f4m_140ae02c0

// @f4 0x140ae0340
// <lambda_69ae872ff4aa64930367312725175368>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ae0350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_69ae872f_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ae0350

// @f4 0x140ae0390
// <lambda_69ae872ff4aa64930367312725175368>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ae03a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_69ae872f(ManagedObject* const& object)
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
}   // namespace f4m_140ae03a0

// @f4 0x140ae0410
// <lambda_925c1a3cb6694d6f0926ddb2932623df>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ae0420 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_925c1a3c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ae0420

// @f4 0x140ae0430
// <lambda_925c1a3cb6694d6f0926ddb2932623df>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ae0440 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_925c1a3c(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140ae0440

// @f4 0x140ae0710
// HUDTutorialText::~HUDTutorialText
namespace f4m_140ae0720 {
// Destructor of a record holding a value event sink for HUDTutorialTextEvent (+0xf8) after another part (+0, destroyed by
// HUDComponentBase_dtor). The sink unregisters from the global HUDTutorialTextEvent source (DAT_145a64c28, sink list at +0x10,
// BSTEventSource_UnregisterSink) and drops its stored value. Record name unknown.
// src: RTTI (BSTEventSink<HUDTutorialTextEvent>, BSTValueEventSink<HUDTutorialTextEvent>)

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (HUDTutorialTextEvent)
class HUDTutorialTextEvent
{
public:
    BSFixedString text;
};

struct EventSource140ae0720
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource140ae0720* DAT_145a64c28;   // the HUDTutorialTextEvent source
void BSTEventSource_UnregisterSink(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    ~BSTOptional()
    {
        if (hasValue) {
            ((T*)storage)->~T();
            hasValue = false;
        }
    }

    union
    {
        char storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: RTTI (BSTValueEventSink<T>)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSource140ae0720* source = DAT_145a64c28;
        if (source)
            BSTEventSource_UnregisterSink(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart140ae0720
{
    ~FirstPart140ae0720() throw() { HUDComponentBase_dtor(); }
    void HUDComponentBase_dtor() throw();

    char unk00[0xf8];
};

struct Record140ae0720
{
    ~Record140ae0720();

    FirstPart140ae0720 first;                        // 00
    BSTValueEventSink<HUDTutorialTextEvent> tutorialSink;   // f8
};

Record140ae0720::~Record140ae0720()
{
}
}   // namespace f4m_140ae0720

// @f4 0x140ae08b0
// HUDTutorialText::`scalar deleting destructor'
namespace f4m_140ae08c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDTutorialText_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDTutorialText_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDTutorialText_dtor(apArg1, apArg2);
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
}   // namespace f4m_140ae08c0

// @f4 0x142a81d30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a81d40 {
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
}   // namespace f4m_142a81d40

// @f4 0x142a81d60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a81d70 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a81d70

// @f4 0x142a81d70
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a81d80 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a81d80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a81d80

// @f4 0x142a81dc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a81dd0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a81dd0

// @f4 0x142a81dd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a81de0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a81de0

// @f4 0x142a81de0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a81df0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a81df0

// @f4 0x142bcb430
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcb440 {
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
void DestroyNiPtrArray_142bcb440() {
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
}   // namespace f4m_142bcb440

// @f4 0x142bcb490
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcb4a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcb4a0

// @f4 0x142bcb4a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcb4b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcb4b0
