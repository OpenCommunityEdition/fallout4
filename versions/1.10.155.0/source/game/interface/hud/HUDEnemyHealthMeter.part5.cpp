#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x140a2cb80
// HUDEnemyHealthMeter::~HUDEnemyHealthMeter
namespace f4m_140a2cb90 {
// Destructor of a HUD element record (name unknown): its two Scaleform values (+0x418, +0x368, destroyed by
// BSGFxShaderFXTarget_dtor), its value event sink for HUDEnemyHealthDisplayEvent (+0x330: unregisters from the global source
// DAT_145a60fe0 via BSTEventSource_UnregisterSink and drops its stored event), then the first part (+0, HUDMeterBase_dtor).
// src: RTTI (BSTEventSink<HUDEnemyHealthDisplayEvent>, BSTValueEventSink<HUDEnemyHealthDisplayEvent>)

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (HUDEnemyHealthDisplayEvent)
class HUDEnemyHealthDisplayEvent
{
public:
    BSFixedString name;   // 00
    float health;         // 08
    uint32_t unk0c;       // 0c
    bool display;         // 10
};

struct EventSource140a2cb90
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource140a2cb90* DAT_145a60fe0;   // the HUDEnemyHealthDisplayEvent source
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
        EventSource140a2cb90* source = DAT_145a60fe0;
        if (source)
            BSTEventSource_UnregisterSink(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart140a2cb90
{
    ~FirstPart140a2cb90() throw() { HUDMeterBase_dtor(); }
    void HUDMeterBase_dtor() throw();

    char unk00[0x330];
};

// src: Scaleform SDK (GFx::Value)
struct ScaleformValue140a2cb90
{
    ~ScaleformValue140a2cb90() throw() { BSGFxShaderFXTarget_dtor(); }
    void BSGFxShaderFXTarget_dtor() throw();

    char unk00[0x30];
};

struct Record140a2cb90
{
    ~Record140a2cb90();

    FirstPart140a2cb90 first;                                     // 000
    BSTValueEventSink<HUDEnemyHealthDisplayEvent> healthSink;     // 330
    char unk358[0x368 - 0x358];
    ScaleformValue140a2cb90 firstValue;                           // 368
    char unk398[0x418 - 0x398];
    ScaleformValue140a2cb90 secondValue;                          // 418
};

Record140a2cb90::~Record140a2cb90()
{
}
}   // namespace f4m_140a2cb90

// @f4 0x140a2cf50
// HUDEnemyHealthMeter::`scalar deleting destructor'
namespace f4m_140a2cf60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDEnemyHealthMeter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDEnemyHealthMeter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDEnemyHealthMeter_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a2cf60

// @f4 0x142a79ac0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a79ad0 {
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
}   // namespace f4m_142a79ad0

// @f4 0x142a79af0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a79b00 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a79b00

// @f4 0x142a79b00
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a79b10 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a79b10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a79b10

// @f4 0x142bc8860
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8870 {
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
void DestroyNiPtrArray_142bc8870() {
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
}   // namespace f4m_142bc8870
