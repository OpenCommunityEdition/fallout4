#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x1409dd790
// `anonymous namespace'::VATSFaceEmotionManager::`scalar deleting destructor'
namespace f4m_1409dd7a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d11408[];
extern uint8_t DAT_142d11420[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* VATSFaceEmotionManager_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = DAT_142d11420;
    self[0] = DAT_142d11408;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409dd7a0

// @f4 0x1409dd7f0
// `anonymous namespace'::VATSFaceEmotionManager::ProcessEvent   vatsemotions.cpp:24
namespace f4m_1409dd800 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2
{
    uint8_t pad0[0x98];
    Object3* m98; // +0x98
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object2* DAT_1458e2a30;
extern void* pPlayer;
void* Actor_SetFaceToArchetypeExpression(void*);

int VATSFaceEmotionManager_ProcessEvent(void* apArg1, Object* apArg2)
{
    if (apArg2->m4 == 0)
    {
        Object3* value3 = DAT_1458e2a30->m98;
        if (DAT_1458e2a30->m98 != 0)
        {
            void* value = DAT_1458e2a30->m98;
            _InterlockedIncrement((long*)&DAT_1458e2a30->m98->m28);
            Actor_SetFaceToArchetypeExpression(value);
            value3 = (Object3*)value;
        }
        if ((void*)value3 != (void*)pPlayer)
        {
            Actor_SetFaceToArchetypeExpression(pPlayer);
        }
        if (value3 != 0)
        {
            Object4* sub = (Object4*)&value3->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
        }
    }
    return 0;
}
}   // namespace f4m_1409dd800

// @f4 0x142a748c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a748d0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a748d0

// @f4 0x142a74a00
// `anonymous namespace'::`dynamic initializer for 'mgr''   vatsemotions.cpp:84
namespace f4m_142a74a10 {
void destroy_mgr();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143758c28 is statically initialised with the `anonymous namespace'::VATSFaceEmotionManager vtable)
// Registers the exit-time destructor of that `anonymous namespace'::VATSFaceEmotionManager object.
int RegisterExitDestructor_VATSFaceEmotionManager()
{
    return atexit_f(destroy_mgr);
}
}   // namespace f4m_142a74a10

// @f4 0x142a74a10
// `anonymous namespace'::`dynamic initializer for 'sShooting''   vatsemotions.cpp:19
namespace f4m_142a74a20 {
class BSFixedString;

extern BSFixedString sShooting_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_sShooting();
extern int atexit_f(void (*cleanup)());

void init_sShooting()
{
    BSFixedString_ctor(&sShooting_f, "CombatShooting");
    atexit_f(destroy_sShooting);
}
}   // namespace f4m_142a74a20

// @f4 0x142a74a40
// `anonymous namespace'::`dynamic initializer for 'sSighting''   vatsemotions.cpp:18
namespace f4m_142a74a50 {
class BSFixedString;

extern BSFixedString sSighting_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_sSighting();
extern int atexit_f(void (*cleanup)());

void init_sSighting()
{
    BSFixedString_ctor(&sSighting_f, "CombatSighting");
    atexit_f(destroy_sSighting);
}
}   // namespace f4m_142a74a50

// @f4 0x142bc67e0
// `anonymous namespace'::`dynamic atexit destructor for 'mgr''
namespace f4m_142bc67f0 {
namespace VATSEvents { struct ModeChange; }
class VATSCommand;

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class VATSFaceEmotionManager :
    public BSTEventSink<VATSEvents::ModeChange>,
    public BSTEventSink<VATSCommand>
{
};
extern VATSFaceEmotionManager DAT_143758c28;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void destroy_mgr_2()
{
    DAT_143758c28.VATSFaceEmotionManager::~VATSFaceEmotionManager();
}
}   // namespace f4m_142bc67f0

// @f4 0x142bc6800
// `anonymous namespace'::`dynamic atexit destructor for 'sShooting''
namespace f4m_142bc6810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sShooting_f;
void BSFixedString_dtor(void *object);

void destroy_sShooting() { BSFixedString_dtor(&sShooting_f); }
}   // namespace f4m_142bc6810

// @f4 0x142bc6810
// `anonymous namespace'::`dynamic atexit destructor for 'sSighting''
namespace f4m_142bc6820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSighting_f;
void BSFixedString_dtor(void *object);

void destroy_sSighting() { BSFixedString_dtor(&sSighting_f); }
}   // namespace f4m_142bc6820
