#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include <memory>
#include "MemoryManager.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <intrin.h>

// @f4 0x140a214b0
// HUDCompassDirectionMarker::HUDCompassDirectionMarker   hudcompassmarker.cpp:91
namespace f4m_140a214c0 {
struct HUDCompassDirectionMarker
{
    void* m0;
    uint8_t pad8[0x48];
    void* m50;
    uint8_t pad58[0x58];
    unsigned char mb0;
    uint8_t padb1[0x7];
    unsigned char mb8;
    uint8_t padb9[0x7];
    unsigned char mc0;
    uint8_t padc1[0x47];
    float fHeading;
};

struct ObjectInterface
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct GFxValue
{
    void* m0;
    uint32_t m8;
    uint32_t padc;
    void* m10;
};

struct DisplayObjectInit
{
    uint8_t pad0[0xe0];
    void* me0;
    void* me8;
    uint8_t padf0[0x8];
    void* mf8;
    uint64_t m100;
};

extern ObjectInterface* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142d14858[];
extern unsigned char DAT_142d14890[];
extern unsigned char DAT_142d148a8[];
extern unsigned char DAT_142d148e0[];
void Scaleform_ConstructorCPP_DestructArray(void*, void*);
void BSFixedStringCS_dtor(void*);
void Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* BSGFxObject_GetMember(void*, void*, const char*);
void BSGFxObject_SetMemberString(void*, const char*, const char*);
void BSGFxShaderFXTarget_ctor(void*, void*, void*);
void BSGFxShaderFXTarget_SetToHUDColor(void*, int);
void* BSGFxDisplayObject_DisplayObjectInit_ctor(void*, const char*);
void BSGFxDisplayObject_ctor(void*, void*);
bool BSGFxDisplayObject_SetText(void*, void*);

HUDCompassDirectionMarker* HUDCompassDirectionMarker_ctor(HUDCompassDirectionMarker* apThis, void* arParentObject, float afDirection, void* apLocalizationString)
{
    DisplayObjectInit init;
    GFxValue direction;
    void* pInit = BSGFxDisplayObject_DisplayObjectInit_ctor(&init, "DirectionMarkerWidget");
    BSGFxShaderFXTarget_ctor(apThis, arParentObject, pInit);
    apThis->m0 = DAT_142d14858;
    apThis->m50 = DAT_142d14890;
    apThis->mb0 = 0;
    BSGFxShaderFXTarget_SetToHUDColor(apThis, 0);
    Scaleform_ConstructorCPP_DestructArray(init.mf8, (void*)(init.m100));
    if (init.mf8 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(init.mf8);
    }
    BSFixedStringCS_dtor(&init.me8);
    BSFixedStringCS_dtor(&init.me0);
    apThis->m0 = DAT_142d148a8;
    apThis->m50 = DAT_142d148e0;
    void* result = BSGFxObject_GetMember((uint8_t*)apThis + 8, &direction, "Direction_tf");
    BSGFxDisplayObject_ctor(&apThis->mb8, result);
    uint32_t flags = direction.m8;
    if (((uint8_t)(flags >> 6) & 1) != 0)
    {
        Value_ObjectInterface_ObjectRelease(direction.m0, &direction, direction.m10);
    }
    apThis->fHeading = afDirection;
    BSGFxObject_SetMemberString(&apThis->mc0, "autoSize", "center");
    BSGFxDisplayObject_SetText(&apThis->mb8, apLocalizationString);
    return apThis;
}
}   // namespace f4m_140a214c0

// @f4 0x140a21ff0
// UIUtils::IfDifferentThenUpdate<BSFixedStringCS>   uiutils.h:75
namespace f4m_140a22000 {
// src: modding community (BSFixedString: equal strings share one pool entry)
class BSFixedString {
public:
    BSFixedString& BSFixedStringCS_op_assign(const BSFixedString& other);  // takes the other's entry

    void* data;
};

// src: reasoned name. Points the string at the other's entry; returns whether it changed.
bool UIUtils_IfDifferentThenUpdate(BSFixedString* string, const BSFixedString* other)
{
    if (string->data != other->data) {
        string->BSFixedStringCS_op_assign(*other);
        return true;
    }
    return false;
}
}   // namespace f4m_140a22000

// @f4 0x140a220d0
// Scaleform::GFx::Value::Value   gfx_player.h:842
namespace f4m_140a220e0 {
extern "C" void __fastcall Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct _140a220e0_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _140a220e0_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _140a220e0_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _140a220e0_Obj(const _140a220e0_Obj& o);
};

_140a220e0_Obj::_140a220e0_Obj(const _140a220e0_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace f4m_140a220e0

// @f4 0x140a22350
// HUDCompassDirectionMarker::`scalar deleting destructor'
namespace f4m_140a22360 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (HUDCompassDirectionMarker), seen only as the member destroyed at +0xb8.
struct HUDCompassDirectionMarkerView {
    char unk000[0xb8];
    char member[8];  // b8
};

void BSGFxDisplayObject_dtor(void* member);  // the member's destructor
void BSGFxShaderFXTarget_dtor(void* object);  // the base part (destructor of the base class)

// src: RTTI (slot 0 of HUDCompassDirectionMarker's vtable: its scalar deleting destructor, written out). Destroys the member at
// +0xb8 and the base part (destructor of the base class), then returns the memory to the engine heap when bit 0 of flags is set.
void* HUDCompassDirectionMarker_scalar_deleting_destructor(HUDCompassDirectionMarkerView* object, unsigned int flags)
{
    BSGFxDisplayObject_dtor(object->member);
    BSGFxShaderFXTarget_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140a22360

// @f4 0x140a223c0
// HUDCompassMarker::`scalar deleting destructor'
namespace f4m_140a223d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x7];
    unsigned char mf8; // +0xf8
    uint8_t padf9[0x7];
    Object3* m100; // +0x100
    Object2* m108; // +0x108
};

struct Object2
{
    virtual void* vf0(int);
};

struct Object3
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedStringCS_dtor(void*);
void* BSGFxShaderFXTarget_dtor(void*);

void* HUDCompassMarker_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m108 != 0)
    {
        apArg1->m108->vf0(1);
    }
    if (apArg1->m100 != 0)
    {
        apArg1->m100->vf0(1);
    }
    BSFixedStringCS_dtor(&apArg1->mf8);
    BSFixedStringCS_dtor(&apArg1->mf0);
    BSGFxShaderFXTarget_dtor(apArg1);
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
}   // namespace f4m_140a223d0

// @f4 0x142a78b20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a78b30 {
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
}   // namespace f4m_142a78b30

// @f4 0x142a78b50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a78b60 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a78b60

// @f4 0x142a78b60
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a78b70 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a78b70()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a78b70

// @f4 0x142bc82b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc82c0 {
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
void DestroyNiPtrArray_142bc82c0() {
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
}   // namespace f4m_142bc82c0
