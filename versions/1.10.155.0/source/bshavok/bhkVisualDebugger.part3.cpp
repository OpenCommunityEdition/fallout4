#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dc92e0
// bhkVisualDebugger::SetObjectColor   bhkvisualdebugger.cpp:932
namespace f4m_141dc92f0 {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void bhkVisualDebugger_SetObjectColor()
{
    etMemContextS = etMemContextS;
}
}   // namespace f4m_141dc92f0

// @f4 0x141dc9760
// `anonymous namespace'::GetLocalShapeViewer   bhkvisualdebugger.cpp:219
namespace f4m_141dc9770 {
class Node_141dc9770
{
public:
    virtual void Dummy();
    virtual int GetId();
};

struct Result_141dc9770
{
    char pad[0x10];
    Node_141dc9770 node;
};

extern Node_141dc9770** DAT_1438551e0;
extern int DAT_1438551e8;
extern void* hkSingleton_s_instance;

int hkProcessFactory_getProcessId(void* table, const char* name);

extern const char DAT_142e44018[];  // "NP Shapes (All)"
extern const char DAT_142dd1b60[];  // "NP Shapes"

inline bool HasShapeId_141dc9770(int i, const char* name)
{
    Node_141dc9770* node = DAT_1438551e0[i];
    int id = hkProcessFactory_getProcessId(hkSingleton_s_instance, name);
    return node->GetId() == id;
}

Result_141dc9770* GetLocalShapeViewer_f()
{
    Result_141dc9770* result = 0;
    int i = 0;
    do
    {
        if (i >= DAT_1438551e8)
            break;
        if (HasShapeId_141dc9770(i, DAT_142e44018) || HasShapeId_141dc9770(i, DAT_142dd1b60))
        {
            Node_141dc9770* n = DAT_1438551e0[i];
            result = n ? (Result_141dc9770*)((char*)n - 0x10) : 0;
        }
        ++i;
    } while (!result);
    return result;
}
}   // namespace f4m_141dc9770

// @f4 0x141dc9840
// <lambda_c91468132bc73de1078835e19681cd75>::operator()   bhkvisualdebugger.cpp:245
namespace f4m_141dc9850 {
struct Target_141dc9850 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Apply(void* value, bool flag);
};

// Applies the value the second holder points to on the target the first holder points to (its virtual function 58,
// flag set); returns 1.
uint32_t lambda_c9146813_op_call(Target_141dc9850** target, void** value)
{
    (*target)->Apply(*value, true);
    return 1;
}
}   // namespace f4m_141dc9850

// @f4 0x142af8c80
// `anonymous namespace'::`dynamic initializer for 'ColorLock''   bhkvisualdebugger.cpp:84
namespace f4m_142af8c90 {
extern int DAT_146565444;

void init_ColorLock()
{
    DAT_146565444 = 0;
}
}   // namespace f4m_142af8c90

// @f4 0x142af8c90
// `anonymous namespace'::`dynamic initializer for 'LocalProcessA''   bhkvisualdebugger.cpp:75
namespace f4m_142af8ca0 {
void destroy_LocalProcessA();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LocalProcessA()
{
    atexit_f(destroy_LocalProcessA);
}
}   // namespace f4m_142af8ca0

// @f4 0x142af8ca0
// `anonymous namespace'::`dynamic initializer for 'WorldLock''   bhkvisualdebugger.cpp:87
namespace f4m_142af8cb0 {
extern int DAT_14656544c;

void init_WorldLock()
{
    DAT_14656544c = 0;
}
}   // namespace f4m_142af8cb0

// @f4 0x142c00750
// `anonymous namespace'::`dynamic atexit destructor for 'LocalProcessA''
namespace f4m_142c00760 {
// Stand-in (Q5 flagged until include/ has the class).
class Obj142c00760 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void*, uint32_t);
};

extern Obj142c00760 hkContainerHeapAllocator_s_alloc;
extern void* DAT_1438551e0;
extern uint32_t DAT_1438551e8;
extern uint32_t DAT_1438551ec;

void destroy_LocalProcessA()
{
    uint32_t v = DAT_1438551ec;
    DAT_1438551e8 = 0;
    if ((int)v >= 0) {
        Obj142c00760* gp = &hkContainerHeapAllocator_s_alloc;
        gp->Slot4(DAT_1438551e0, (v & 0x3fffffff) * 8);
    }
    DAT_1438551e0 = 0;
    DAT_1438551ec = 0x80000000u;
}
}   // namespace f4m_142c00760
