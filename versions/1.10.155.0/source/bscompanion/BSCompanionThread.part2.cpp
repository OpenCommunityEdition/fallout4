#include "f4_common.h"
#include "MemoryManager.h"
#include <cstring>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141b09c30
// BSCompanionThread::BSCompanionThread   bscompanionthread.cpp:22
namespace f4m_141b09c40 {
extern const void* const DAT_142e0a520[];
extern uint8_t* BSThread_ctor(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeBSCompanionThread(uint8_t* fields) {
    BSThread_ctor(fields);
    *reinterpret_cast<const void* const**>(fields) = DAT_142e0a520;
    *reinterpret_cast<uint64_t*>(fields + 0x50) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0x58) = 0;
    return fields;
}
}   // namespace f4m_141b09c40

// @f4 0x141b09c70
// BSCompanionThread::Start   bscompanionthread.cpp:28
namespace f4m_141b09c80 {
// src: reasoned layout: a worker thread with its function and context at +0x50
struct Thread_141b09c80 {
    char unk00[0x50];
    void* function;  // 50
    void* context;   // 58
};

void* BSThread_Initialize(void* thread, unsigned int stackSize, const char* name);

// src: reasoned; stores the thread function and context, then starts it with a 16 KB stack. Name unknown.
void* BSCompanionThread_Start(void* thread, void* function, void* context, const char* name)
{
    Thread_141b09c80* t = static_cast<Thread_141b09c80*>(thread);
    t->function = function;
    t->context = context;
    return BSThread_Initialize(thread, 0x4000, name);
}
}   // namespace f4m_141b09c80

// @f4 0x141b09c90
// BSCompanionThread::Close   bscompanionthread.cpp:38
namespace f4m_141b09ca0 {
struct P8 { int a; int b; };
struct S {
    void* u0;
    void* u8;
    void* u10;
    void* u18;
    void* u20;
    void* u28;
    void* u30;
    void* u38;
    P8 f40;
};
void BSThread_Close(void* p);
void BSCompanionThread_Close(S* self) {
    BSThread_Close(self);
    memset(&self->f40, 0, 8);
}
}   // namespace f4m_141b09ca0

// @f4 0x141b09cc0
// BSCompanionThread::`scalar deleting destructor'
namespace f4m_141b09cd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSCompanionThread;

void BSThread_dtor(BSCompanionThread* object);  // BSCompanionThread's destructor

// src: RTTI (slot 0 of BSCompanionThread's vtable, .?AVBSCompanionThread@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSCompanionThread* object, unsigned int flags)
{
    BSThread_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b09cd0

// @f4 0x141b09d20
// BSCompanionThread::ThreadProc   bscompanionthread.h:39
namespace f4m_141b09d30 {
struct Object_141b09d30
{
    void BSCompanionThread_ThreadProc();

    uint8_t unk00[0x50];
    void (*callback)(void* context); // 0x50
    void* context; // 0x58
};

// Calls the callback with the context.
void Object_141b09d30::BSCompanionThread_ThreadProc()
{
    callback(context);
}
}   // namespace f4m_141b09d30
