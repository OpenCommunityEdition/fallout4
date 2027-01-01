#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140a2def0
// ShowHUDMessageEvent::ShowHUDMessageEvent   hudevents.cpp:30
namespace f4m_140a2df00 {
extern "C" void BSFixedString_ctor(void* self, const char* str);

struct Cls_140a2df00 {
    void* field00;
    void* field08;
    uint8_t field10;
    uint8_t field11;
    uint8_t field12;
};

extern "C" Cls_140a2df00* ShowHUDMessageEvent_ctor(Cls_140a2df00* self, const char* a, const char* b, uint8_t c, uint8_t d, uint8_t e)
{
    BSFixedString_ctor(self, a);
    BSFixedString_ctor(&self->field08, b);
    self->field11 = d;
    self->field10 = c;
    self->field12 = e;
    return self;
}
}   // namespace f4m_140a2df00

// @f4 0x140a2df50
// ThrottleMessageData::ThrottleMessageData   hudevents.cpp:37
namespace f4m_140a2df60 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void BSFixedString_ctor_2(PooledStringHandle* string, const char* text);  // BSFixedString's constructor from text
extern uint32_t DAT_143761c10;  // the current tick count, in milliseconds

// src: reasoned name. A named timer: its name, two times in seconds and a started flag.
struct NamedTimer {
    PooledStringHandle name;  // 00
    float start;              // 08
    float last;               // 0C
    bool started;             // 10
};

// src: reasoned name. Names the timer and starts it at the current time.
NamedTimer* ThrottleMessageData_ctor(NamedTimer* timer, const char* name)
{
    BSFixedString_ctor_2(&timer->name, name);
    float now = (float)(uint64_t)DAT_143761c10 * 0.001f;
    timer->started = true;
    timer->start = now;
    timer->last = now;
    return timer;
}
}   // namespace f4m_140a2df60

// @f4 0x140a2dfa0
// ThrottleMessageData::ThrottleMessageData   hudevents.cpp:44
namespace f4m_140a2dfb0 {
// src: reasoned name. A name with a pair of equal floats and a flag.
struct NamedScale {
    void* name;     // 00
    float first;    // 08
    float second;   // 0C
    bool present;   // 10
};

extern float DAT_142c4b194;  // the scale per unit

void BSFixedString_ctor_2(void* name, const void* source);  // builds the name

// src: reasoned name (a constructor, written out). Builds the name, scales the count into both floats and marks
// the value present; returns the object.
NamedScale* ThrottleMessageData_ctor_2(NamedScale* object, const void* source, uint32_t count)
{
    BSFixedString_ctor_2(&object->name, source);
    object->present = true;
    float scaled = static_cast<float>(count) * DAT_142c4b194;
    object->first = scaled;
    object->second = scaled;
    return object;
}
}   // namespace f4m_140a2dfb0

// @f4 0x142bc8920
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8930 {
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
}   // namespace f4m_142bc8930
