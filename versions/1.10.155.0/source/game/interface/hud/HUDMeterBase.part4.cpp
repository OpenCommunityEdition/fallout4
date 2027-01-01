#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140a4e2b0
// HUDMeterBase::HUDMeterBase   hudmeterbase.cpp:35
namespace f4m_140a4e2c0 {
class GFxObjectInterface;

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw();
    GFxValue& Storage() throw() { return *this; }

private:
    GFxObjectInterface* interface;
    uint32_t type;
    bool IsManaged() const { return (type >> 6) & 1; }
    void* object;
};

void Value_ObjectInterface_ObjectRelease(GFxObjectInterface*, GFxValue*, void*) throw();

inline GFxValue::~GFxValue() throw() {
    if (IsManaged())
        Value_ObjectInterface_ObjectRelease(interface, this, object);
}

GFxValue* BSGFxObject_GetMember(GFxValue*, GFxValue&, const char*) throw();

class __declspec(novtable) BSGFxDisplayObject {
public:
    virtual void UpdateDisplay() = 0;
protected:
    GFxValue value;
    unsigned char displayState[0x30];
};

struct ApplyColorUpdateEvent;

template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent() = 0;
};

class BSGFxShaderFXTarget_FUN_1420f1770;

struct DisplayChildren {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(BSGFxShaderFXTarget_FUN_1420f1770* display) throw() {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(display));
        BSGFxShaderFXTarget_FUN_1420f1770** data =
            static_cast<BSGFxShaderFXTarget_FUN_1420f1770**>(allocator.data);
        BSGFxShaderFXTarget_FUN_1420f1770** slot = data + index;
        if (slot)
            *slot = display;
    }
};

class __declspec(novtable) BSGFxShaderFXTarget_FUN_1420f1770
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget_FUN_1420f1770(const GFxValue&) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    void* effectOwner;
};



// src: RTTI at the base-class construction helper.
class __declspec(novtable) HUDComponentBase_FUN_140a22a70
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    HUDComponentBase_FUN_140a22a70(const GFxValue& parent, void* context, void* options) throw();
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    unsigned char componentState[0x50];
};

typedef BSGFxShaderFXTarget_FUN_1420f1770 DisplayTarget;

void BSGFxObject_AcquireOptionalMember(GFxValue*, DisplayTarget**, const char*) throw();

// src: named primary and ApplyColorUpdateEvent vtables, and the meter child names.
class HUDMeterBase : public HUDComponentBase_FUN_140a22a70 {
public:
    HUDMeterBase(const GFxValue& parent, void* context, void* options) throw();
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

private:
    DisplayTarget label;
    DisplayTarget meterBar;
    DisplayTarget bracket;
    DisplayTarget* optionalClip;
    void* optionalState;
    bool initialized;
};

HUDMeterBase::HUDMeterBase(const GFxValue& parent, void* context, void* options) throw()
    : HUDComponentBase_FUN_140a22a70(parent, context, options),
      label(*BSGFxObject_GetMember(&value, GFxValue().Storage(), "DisplayText_tf")),
      meterBar(*BSGFxObject_GetMember(&value, GFxValue().Storage(), "MeterBar_mc")),
      bracket(*BSGFxObject_GetMember(&value, GFxValue().Storage(), "Bracket_mc"))
{
    BSGFxObject_AcquireOptionalMember(&value, &optionalClip, "Optional_mc");
    initialized = false;
    children.Add(&label);
    children.Add(&meterBar);
    children.Add(&bracket);
    DisplayTarget* clip = optionalClip;
    if (clip)
        children.Add(clip);
}
}   // namespace f4m_140a4e2c0

// @f4 0x140a4e720
// HUDMeter::ProcessHUDMessage   hudmeterbase.cpp:141
namespace f4m_140a4e730 {
struct CriticalMeterEvent_140a4e730 {
    char unknown0[0x18];
    const void* source;
    char unknown1[0x1c];
    unsigned char state;
    char unknown2[3];
    unsigned meterId;
};

extern const void* HUDCRC32_HDT_SET_FORCE_SHOW_METER;

struct HUDCriticalMeter {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SetState(unsigned char state);

    char unknown[0x320];
    unsigned meterId;

    bool HUDMeter_ProcessHUDMessage(const CriticalMeterEvent_140a4e730& event);
};

bool HUDCriticalMeter::HUDMeter_ProcessHUDMessage(const CriticalMeterEvent_140a4e730& event)
{
    if (event.source != HUDCRC32_HDT_SET_FORCE_SHOW_METER || event.meterId != meterId) {
        return false;
    }
    SetState(event.state);
    return true;
}
}   // namespace f4m_140a4e730

// @f4 0x140a4ec00
// HUDMeterBase::`scalar deleting destructor'
namespace f4m_140a4ec10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDMeterBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDMeterBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDMeterBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a4ec10

// @f4 0x142a7ade0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a7adf0 {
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
}   // namespace f4m_142a7adf0

// @f4 0x142a7ae10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a7ae20 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a7ae20

// @f4 0x142a7ae20
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a7ae30 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a7ae30()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a7ae30

// @f4 0x142bc96d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc96e0 {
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
void DestroyNiPtrArray_142bc96e0() {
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
}   // namespace f4m_142bc96e0
