#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141aaa780
// hkDisplayPlane::buildGeometry   hkdisplayplane.cpp:64
namespace f4m_141aaa790 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(int);
};

struct Object3
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x58];
    unsigned char m70; // +0x70
    uint8_t pad71[0xf];
    unsigned char m80; // +0x80
    uint8_t pad81[0xf];
    unsigned char m90; // +0x90
    uint8_t pad91[0xf];
    unsigned char ma0; // +0xa0
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c68178[];
void hkGeometryUtils_createPlaneGeometry(void*, void*, void*, void*, Object3*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void hkDisplayPlane_buildGeometry(Object4* apArg1)
{
    Object* result = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object3* result2 = (Object3*)result->m58->vf1(0x30);
    Object3* value3;
    if (result2 != 0)
    {
        result2->m8 = 0xffff0001;
        result2->m0 = DAT_142c68178;
        (&result2->m1c)[0] = 0x80000000;
        (&result2->m10)[0] = 0;
        result2->m18 = 0;
        result2->m20 = 0;
        result2->m28 = 0;
        (&result2->m2c)[0] = 0x80000000;
        value3 = result2;
    }
    else
    {
        value3 = 0;
    }
    apArg1->m10 = value3;
    hkGeometryUtils_createPlaneGeometry(&apArg1->m70, &apArg1->m90, &apArg1->m80, &apArg1->ma0, value3);
}
}   // namespace f4m_141aaa790

// @f4 0x141aaaa50
// hkDisplayPlane::getNormal   hkdisplayplane.cpp:34
namespace f4m_141aaaa60 {
struct UnkContainer {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* field70;
};

void** hkDisplayPlane_getNormal(UnkContainer* p) { return &p->field70; }
}   // namespace f4m_141aaaa60

// @f4 0x141aaaa60
// hkDisplayPlane::getCenter   hkdisplayplane.cpp:39
namespace f4m_141aaaa70 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};


void* hkDisplayPlane_getCenter(Object* apArg1)
{
    return &apArg1->m80;
}
}   // namespace f4m_141aaaa70

// @f4 0x141aaaa70
// hkDisplayPlane::getPerpToNormal   hkdisplayplane.cpp:44
namespace f4m_141aaaa80 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};


void* hkDisplayPlane_getPerpToNormal(Object* apArg1)
{
    return &apArg1->m90;
}
}   // namespace f4m_141aaaa80

// @f4 0x141aaaa80
// hkDisplayPlane::getExtents   hkdisplayplane.cpp:49
namespace f4m_141aaaa90 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
};


void* hkDisplayPlane_getExtents(Object* apArg1)
{
    return &apArg1->ma0;
}
}   // namespace f4m_141aaaa90

// @f4 0x141aaaa90
// hkDisplayPlane::~hkDisplayPlane
namespace f4m_141aaaaa0 {
void hkDisplayGeometry_dtor();

void hkDisplayPlane_dtor(void)
{
    hkDisplayGeometry_dtor();
    return;
}
}   // namespace f4m_141aaaaa0

// @f4 0x141aaaaa0
// hkDisplayPlane::operator delete   hkdisplayplane.h:17
namespace f4m_141aaaab0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkDisplayPlane_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141aaaab0

// @f4 0x141aaaaf0
// hkDisplayPlane::`scalar deleting destructor'
namespace f4m_141aaab00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDisplayGeometry_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141aaab00(hkObj* self, uint32_t flags) {
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141aaab00
