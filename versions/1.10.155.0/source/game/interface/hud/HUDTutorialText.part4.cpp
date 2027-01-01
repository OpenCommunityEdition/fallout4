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
