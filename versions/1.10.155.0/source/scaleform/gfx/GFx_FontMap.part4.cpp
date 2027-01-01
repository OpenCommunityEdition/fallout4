#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1422e49b0
// Scaleform::GFx::FontMap::MapEntry::MapEntry   gfx_loader.h:920
namespace f4m_1422e49c0 {
namespace Scaleform {

class String {
public:
    String(const String& src);

    void* pData;
};

namespace GFx {

class FontMap {
public:
    enum MapFontFlags {
        MFF_Original = 0x0010,
        MFF_NoAutoFit = 0x0020
    };

    class MapEntry {
    public:
        MapEntry(const String& name, MapFontFlags flags, float scaleFactor);

        String Name;
        float ScaleFactor;
        MapFontFlags Flags;
    };
};

// src: PC_PDB_2019 0x1422e49c0
FontMap::MapEntry::MapEntry(const String& name, MapFontFlags flags, float scaleFactor)
    : Name(name), ScaleFactor(scaleFactor), Flags(flags) {}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422e49c0

// @f4 0x1422e4b20
// Scaleform::GFx::FontMap::~FontMap   gfx_fontmap.cpp:40
namespace f4m_1422e4b30 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object2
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

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eb8ff8[];
extern unsigned char DAT_142ee80f0[];
void Scaleform_RefCountImplCore_dtor(Object*);
void Scaleform_HashSetBase_dtor(void*);

void GFx_FontMap_dtor(Object* apArg1)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142ee80f0;
    if (value != 0)
    {
        Scaleform_HashSetBase_dtor(value);
        Scaleform_Memory_pGlobalHeap->vf12(value);
    }
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_1422e4b30

// @f4 0x1422e4cd0
// Scaleform::GFx::FontMap::`scalar deleting destructor'
namespace f4m_1422e4ce0 {
extern void* DAT_142ee80f0;
extern void* DAT_142eb8ff8;
extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor(void* state);
void Scaleform_RefCountImplCore_dtor(void* state);

struct State_1422e4ce0
{
    void* vtable;              
    uint64_t unk08;
    uint64_t unk10;
    void* child;               
};

State_1422e4ce0* GFx_FontMap_scalar_deleting_destructor(State_1422e4ce0* state, int flags)
{
    void* child = state->child;
    state->vtable = &DAT_142ee80f0;
    if (child != 0)
    {
        Scaleform_HashSetBase_dtor(child);
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0x60 / 8])(manager, child);
    }
    state->vtable = &DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(state);
    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0x60 / 8])(manager, state);
    }
    return state;
}
}   // namespace f4m_1422e4ce0

// @f4 0x1422e4d50
// Scaleform::GFx::FontMapImpl::`scalar deleting destructor'
namespace f4m_1422e4d60 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_HashSetBase_dtor(void*, int);

void* GFx_FontMapImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_HashSetBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422e4d60
