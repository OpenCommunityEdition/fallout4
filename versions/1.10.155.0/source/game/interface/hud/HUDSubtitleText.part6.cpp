#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x140ad5a90
// HUDSubtitleText::SetColor   hudsubtitletext.cpp:144
namespace f4m_140ad5aa0 {
extern "C" void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(void* self, int a, float b);
extern "C" void BSGFxShaderFXTarget_SetUseAlphaForDropshadow(void* self, bool a);
extern "C" void BSGFxShaderFXTarget_CreateAndSetFiltersToColor(void* self, int a, int b, int c, float d);
extern "C" float DAT_142c48d60;
extern "C" int DAT_14377bb60;
extern "C" int DAT_14377bb48;
extern "C" int DAT_14377bb30;

struct Cls_140ad5aa0 {
    uint8_t unk00[0xf8];
    uint8_t unk_f8[0xb0];
    uint8_t unk_1a8[0x8];
};

extern "C" void HUDSubtitleText_SetColor(Cls_140ad5aa0* self)
{
    float f = DAT_142c48d60;
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(&self->unk_f8, 2, f);
    BSGFxShaderFXTarget_SetUseAlphaForDropshadow(&self->unk_f8, true);
    BSGFxShaderFXTarget_CreateAndSetFiltersToColor(&self->unk_1a8, DAT_14377bb30, DAT_14377bb48, DAT_14377bb60, f);
    BSGFxShaderFXTarget_SetUseAlphaForDropshadow(&self->unk_1a8, true);
}
}   // namespace f4m_140ad5aa0

// @f4 0x140ad5b20
// `anonymous namespace'::GetDefaultFontSize   hudsubtitletext.cpp:34
namespace f4m_140ad5b30 {
struct Value_140ad5b30
{
    void* value;                      
    uint32_t flags;                   
    uint32_t unk0C;                   
    void* object;                     
    uint64_t unk18;                   
};

struct Host_140ad5b30
{
    uint64_t unk00;                   
    Value_140ad5b30 element;          
};

struct Locals_140ad5b30
{
    Value_140ad5b30 format;           
    Value_140ad5b30 copy;             
    Value_140ad5b30 scratch;          
};

extern char DAT_142d19c10[];
extern char DAT_142d19c24[];

extern "C" Value_140ad5b30* BSGFxObject_GetMember(Value_140ad5b30* parent, Value_140ad5b30& out, const char* name);
extern "C" void BSGFxObject_ctor(Value_140ad5b30* dest, Value_140ad5b30* src);
extern "C" void Value_ObjectInterface_ObjectRelease(void* first, Value_140ad5b30* value, void* third);
extern "C" int BSGFxObject_GetMemberUInt(Value_140ad5b30* value, const char* name);
extern "C" void BSTArray_dtor(void* out);

int GetDefaultFontSize_f(Host_140ad5b30* host)
{
    Locals_140ad5b30 locals;

    BSGFxObject_ctor(&locals.copy, BSGFxObject_GetMember(&host->element, locals.format, DAT_142d19c10));

    bool formatEnabled = (locals.format.flags >> 6) & 1;
    if (formatEnabled)
        Value_ObjectInterface_ObjectRelease(locals.format.value, &locals.format, locals.format.object);

    int result = BSGFxObject_GetMemberUInt(&locals.copy, DAT_142d19c24);

    BSTArray_dtor(&locals.scratch);

    bool copyEnabled = (locals.copy.flags >> 6) & 1;
    if (copyEnabled)
        Value_ObjectInterface_ObjectRelease(locals.copy.value, &locals.copy, locals.copy.object);

    return result;
}
}   // namespace f4m_140ad5b30

// @f4 0x140ad6080
// BSGFxObject::InvokeAndReturnT<Scaleform::GFx::Value>   bsgfxobject.h:193
namespace f4m_140ad6090 {
namespace Scaleform
{
namespace GFx
{

struct Value
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t pad0C;
    uint64_t mValue;
    uint64_t DataAux;
};

}
}

struct UsesBSGFXFunctionHandler
{
    uint64_t data20;
    uint64_t data28;
    uint64_t data30;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    Scaleform::GFx::Value InvokeAndReturnT(const char* apMemberName);
};

extern "C" void BSTArray_dtor(void* array);
extern "C" void Value_ObjectInterface_ObjectAddRef(void* objectInterface, Scaleform::GFx::Value* value, void* data);
extern "C" void Value_ObjectInterface_ObjectRelease(void* objectInterface, Scaleform::GFx::Value* value, void* data);
extern "C" void BSGFxObject_ctor_2(Scaleform::GFx::Value* value);
extern "C" bool BSGFxObject_Invoke(BSGFxObject* obj, const char* memberName, Scaleform::GFx::Value* value);

// src: PC_PDB_2019 0x140ad6090
Scaleform::GFx::Value BSGFxObject::InvokeAndReturnT(const char* apMemberName)
{
    Scaleform::GFx::Value gfxReturn;
    uint8_t reserved[0x20];
    BSGFxObject_ctor_2(&gfxReturn);
    BSGFxObject_Invoke(this, apMemberName, &gfxReturn);

    Scaleform::GFx::Value result;
    uint32_t type = gfxReturn.Type;
    uint64_t value = gfxReturn.mValue;
    uint64_t dataAux = gfxReturn.DataAux;

    result.Type = type;
    result.pObjectInterface = nullptr;
    result.mValue = value;
    result.DataAux = dataAux;

    uint32_t flags = type;
    flags >>= 6;
    if (static_cast<uint8_t>(flags) & 1)
    {
        result.pObjectInterface = gfxReturn.pObjectInterface;
        Value_ObjectInterface_ObjectAddRef(gfxReturn.pObjectInterface, &result, reinterpret_cast<void*>(gfxReturn.mValue));
    }

    BSTArray_dtor(reserved);

    flags = gfxReturn.Type;
    flags >>= 6;
    if (static_cast<uint8_t>(flags) & 1)
    {
        Value_ObjectInterface_ObjectRelease(gfxReturn.pObjectInterface, &gfxReturn, reinterpret_cast<void*>(gfxReturn.mValue));
    }

    return result;
}
}   // namespace f4m_140ad6090

// @f4 0x140ad77c0
// HUDSubtitleText::`scalar deleting destructor'
namespace f4m_140ad77d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDSubtitleText_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDSubtitleText_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDSubtitleText_dtor(apArg1, apArg2);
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
}   // namespace f4m_140ad77d0

// @f4 0x140ad9330
// BSGFxObject::ToGFxValue   bsgfxobject.h:44
namespace f4m_140ad9340 {
extern "C" void __fastcall Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct _140ad9340_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _140ad9340_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _140ad9340_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _140ad9340_Obj(const _140ad9340_Obj& o);
};

_140ad9340_Obj::_140ad9340_Obj(const _140ad9340_Obj& o) {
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
}   // namespace f4m_140ad9340

// @f4 0x142a81700
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a81710 {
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
}   // namespace f4m_142a81710

// @f4 0x142a81730
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a81740 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a81740

// @f4 0x142a81740
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a81750 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a81750()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a81750

// @f4 0x142bcb0d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcb0e0 {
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
void DestroyNiPtrArray_142bcb0e0() {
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
}   // namespace f4m_142bcb0e0
