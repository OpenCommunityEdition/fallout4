#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x1418e9e90
// hkDebugDisplayProcess::hkDebugDisplayProcess   hkdebugdisplayprocess.cpp:33
namespace f4m_1418e9ea0 {
extern int hkDebugDisplayProcess_m_tag;
extern void* hkSingleton_s_instance;

extern void* DAT_142dd4090;
extern void* DAT_142dd40b8;
extern void* DAT_142dd4108;

void hkDebugDisplayProcess_registerProcess();
void hkDebugDisplay_addDebugDisplayHandler(void* list, void* item);

struct Object_1418e9ea0
{
    void* vtable0;              
    uint32_t unk08;             
    uint32_t unk0c;
    void* vtable10;             
    uint8_t unk18;              
    uint8_t unk19[0x27];
    void* vtable40;             
};

Object_1418e9ea0* hkDebugDisplayProcess_ctor(Object_1418e9ea0* object)
{
    object->unk08 = 0xffff0001;
    object->unk18 = 1;
    object->vtable0 = &DAT_142dd4090;
    object->vtable10 = &DAT_142dd40b8;
    object->vtable40 = &DAT_142dd4108;

    if (hkDebugDisplayProcess_m_tag == 0)
        hkDebugDisplayProcess_registerProcess();

    hkDebugDisplay_addDebugDisplayHandler(hkSingleton_s_instance, &object->vtable40);
    return object;
}
}   // namespace f4m_1418e9ea0

// @f4 0x1418e9f00
// hkDebugDisplayProcess::~hkDebugDisplayProcess   hkdebugdisplayprocess.cpp:47
namespace f4m_1418e9f10 {
extern uint8_t DAT_142c4a7c0[];
extern uint8_t DAT_142dd3f18[];
extern uint8_t DAT_142dd4048[];
extern uint8_t DAT_142dd4090[];
extern uint8_t DAT_142dd40b8[];
extern uint8_t DAT_142dd4108[];
extern uint64_t hkSingleton_s_instance;
extern void hkDebugDisplay_removeDebugDisplayHandler(uint64_t, uint64_t);

void hkDebugDisplayProcess_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dd4090);
  argument1[2] = reinterpret_cast<uint64_t>(DAT_142dd40b8);
  argument1[8] = reinterpret_cast<uint64_t>(DAT_142dd4108);
  hkDebugDisplay_removeDebugDisplayHandler((uint64_t)(hkSingleton_s_instance), (uint64_t)(argument1 + 8));
  argument1[8] = reinterpret_cast<uint64_t>(DAT_142dd3f18);
  argument1[2] = reinterpret_cast<uint64_t>(DAT_142dd4048);
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  return;
}
}   // namespace f4m_1418e9f10

// @f4 0x1418e9f70
// hkDebugDisplayProcess::create   hkdebugdisplayprocess.cpp:27
namespace f4m_1418e9f80 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkDebugDisplayProcess_ctor(uint64_t);

int64_t hkDebugDisplayProcess_create(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  if (value1 != 0) {
    value1 = hkDebugDisplayProcess_ctor((uint64_t)(value1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace f4m_1418e9f80

// @f4 0x1418e9fc0
// hkDebugDisplayProcess::registerProcess   hkdebugdisplayprocess.cpp:42
namespace f4m_1418e9fd0 {
extern int hkDebugDisplayProcess_m_tag;
extern void* hkSingleton_s_instance_2;
void hkDebugDisplayProcess_create();
int hkProcessFactory_registerProcess(void*, const char*, void (*)());

void hkDebugDisplayProcess_registerProcess()
{
    hkDebugDisplayProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_s_instance_2, "Debug Display", hkDebugDisplayProcess_create);
}
}   // namespace f4m_1418e9fd0

// @f4 0x1418e9ff0
// hkDebugDisplayProcess::addGeometry   hkdebugdisplayprocess.cpp:52
namespace f4m_1418ea000 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(void*, void*, void*, void*, int, void*, int);
};


void* hkDebugDisplayProcess_addGeometry(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, void* apArg7)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf1(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7, 0);
    return apArg2;
}
}   // namespace f4m_1418ea000

// @f4 0x1418ea040
// hkDebugDisplayProcess::addGeometryInstance   hkdebugdisplayprocess.cpp:57
namespace f4m_1418ea050 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*, void*, void*, void*, int, void*);
};


void* hkDebugDisplayProcess_addGeometryInstance(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, void* apArg7)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf3(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7);
    return apArg2;
}
}   // namespace f4m_1418ea050

// @f4 0x1418ea090
// hkDebugDisplayProcess::setGeometryPickable   hkdebugdisplayprocess.cpp:62
namespace f4m_1418ea0a0 {
// src: PC_PDB_2019 0x1418ea0a0
// hkDebugDisplayProcess::setGeometryPickable: pass the request on to the display
// handler the process wraps.

class hkBool
{
public:
	char m_bool;
};

struct hkResult
{
	int m_enum;
};

class hkDebugDisplayHandler;

// Stand-in for the bases of hkDebugDisplayProcess that come before the display
// handler interface. The process keeps the wrapped display handler just in
// front of that interface.
class hkReferencedObject
{
public:
	virtual void func00(int unused);
	int m_referenceCount;
	int unk0c;
};

class hkProcess
{
public:
	virtual void func00(int unused);
	int unk08;
	int unk0c;
	int unk10;
	int unk14;
	int unk18;
	int unk1c;
	hkDebugDisplayHandler* m_displayHandler;
	int unk28;
	int unk2c;
};

class hkDebugDisplayHandler
{
public:
	virtual hkResult func00(int unused);
	virtual hkResult func01(int unused);
	virtual hkResult func02(int unused);
	virtual hkResult func03(int unused);
	virtual hkResult setGeometryPickable(hkBool isPickable, unsigned __int64 id, int tag);
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
};

hkResult hkDebugDisplayHandler::setGeometryPickable(hkBool isPickable, unsigned __int64 id, int tag)
{
	// The wrapped display handler sits 0x10 bytes before this interface in the process.
	hkDebugDisplayProcess* process = (hkDebugDisplayProcess*)((char*)this - 0x40);
	return process->m_displayHandler->setGeometryPickable(isPickable, id, tag);
}
}   // namespace f4m_1418ea0a0

// @f4 0x1418ea0c0
// hkDebugDisplayProcess::setGeometryVisibility   hkdebugdisplayprocess.cpp:78
namespace f4m_1418ea0d0 {
struct hkResult
{
    int m_enum;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkDebugDisplayHandler
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual hkResult setGeometryVisibility(int geometryIndex, bool isVisible, unsigned __int64 id, int tag);
};

class hkProcess
{
public:
    virtual ~hkProcess();
    char pad08[0x18];
    hkDebugDisplayHandler* m_displayHandler;    // 0x20 within hkProcess
    char pad28[8];
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    // src: PC_PDB_2019 0x1418ea0d0
    virtual hkResult setGeometryVisibility(int geometryIndex, bool isVisible, unsigned __int64 id, int tag);
};

hkResult hkDebugDisplayProcess::setGeometryVisibility(int geometryIndex, bool isVisible, unsigned __int64 id, int tag)
{
    return m_displayHandler->setGeometryVisibility(geometryIndex, isVisible, id, tag);
}
}   // namespace f4m_1418ea0d0

// @f4 0x1418ea100
// hkDebugDisplayProcess::setGeometryColor   hkdebugdisplayprocess.cpp:83
namespace f4m_1418ea110 {
struct Target
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void setGeometryTransparency(unsigned __int64 alphaBits, unsigned __int64 id, int tag, int extra) = 0;
};

class hkDebugDisplayProcess
{
public:
    virtual unsigned __int64 setGeometryTransparency(unsigned __int64 alphaBits, unsigned __int64 id, int tag, int extra);
};

// src: PC_PDB_2019 0x1418ea110
unsigned __int64 hkDebugDisplayProcess::setGeometryTransparency(unsigned __int64 alphaBits, unsigned __int64 id, int tag, int extra)
{
    Target* target = *(Target**)((char*)this - 0x10);
    target->setGeometryTransparency(alphaBits, id, tag, extra);
    return alphaBits;
}
}   // namespace f4m_1418ea110

// @f4 0x1418ea130
// hkDebugDisplayProcess::setGeometryTransparency   hkdebugdisplayprocess.cpp:88
namespace f4m_1418ea140 {
struct Result_1418ea140
{
    int m_enum;
    Result_1418ea140() {}
};

struct Handler_1418ea140
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual Result_1418ea140 unk38(float alpha, uint64_t id, int tag);
};

struct Process_1418ea140
{
    Handler_1418ea140* m0; // +0x0
};

struct Object_1418ea140
{
    virtual Result_1418ea140 hkDebugDisplayProcess_setGeometryTransparency(float alpha, uint64_t id, int tag);
};

Result_1418ea140 Object_1418ea140::hkDebugDisplayProcess_setGeometryTransparency(float alpha, uint64_t id, int tag)
{
    return ((Process_1418ea140*)((uint8_t*)this - 0x10))->m0->unk38(alpha, id, tag);
}
}   // namespace f4m_1418ea140

// @f4 0x1418ea160
// hkDebugDisplayProcess::updateGeometry   hkdebugdisplayprocess.cpp:93
namespace f4m_1418ea170 {
// src: PC_PDB_2019 0x1418ea170
// Forwards a geometry update to the wrapped display handler.

struct hkResult
{
    int m_enum;
};

struct hkMatrix4f;

struct DisplayHandler
{
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void reserved4() = 0;
    virtual void reserved5() = 0;
    virtual void reserved6() = 0;
    virtual void reserved7() = 0;
    virtual void reserved8() = 0;
    virtual void* updateGeometry(hkMatrix4f const& transform, unsigned __int64 id, int tag, int a5) = 0;
};

struct HandlerHolder
{
    DisplayHandler* m_handler;
    long long unk08;
};

void* hkDebugDisplayProcess_updateGeometry(char* self, hkMatrix4f const& transform, unsigned __int64 id, int tag, int a5)
{
    HandlerHolder* holder = (HandlerHolder*)(self - 0x10);
    holder->m_handler->updateGeometry(transform, id, tag, a5);
    return (void*)&transform;
}
}   // namespace f4m_1418ea170

// @f4 0x1418ea190
// hkDebugDisplayProcess::updateGeometry   hkdebugdisplayprocess.cpp:98
namespace f4m_1418ea1a0 {
struct VObj {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void f4() {}
    virtual void f5() {}
    virtual void f6() {}
    virtual void f7() {}
    virtual void f8(void* a, __int64 b, int c, int d) {}
};

// src: PC_PDB_2019 0x1418ea1a0
void* hkDebugDisplayProcess_updateGeometry_2(char* p, void* a2, __int64 a3, int a4, int a5) {
    VObj* obj = *reinterpret_cast<VObj**>(p - 0x10);
    obj->f8(a2, a3, a4, a5);
    return a2;
}
}   // namespace f4m_1418ea1a0

// @f4 0x1418ea1c0
// hkDebugDisplayProcess::skinGeometry   hkdebugdisplayprocess.cpp:103
namespace f4m_1418ea1d0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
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
    virtual void vf11(void*, void*, void*, void*, int, void*, int);
};


void* hkDebugDisplayProcess_skinGeometry(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, void* apArg7, int apArg8)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf11(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7, apArg8);
    return apArg2;
}
}   // namespace f4m_1418ea1d0

// @f4 0x1418ea210
// hkDebugDisplayProcess::removeGeometry   hkdebugdisplayprocess.cpp:108
namespace f4m_1418ea220 {
// src: PC_PDB_2019 0x1418ea220

extern int hkDebugDisplayProcess_m_tag;

struct hkDebugDisplayTarget
{
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual unsigned __int64 removeGeometry(unsigned __int64 id, int tag, int context, unsigned __int64 shapeIdHint);
};

// The part of hkDebugDisplayProcess that holds the display pointer, just before the handler base.
struct hkDebugDisplayProcessCore
{
	hkDebugDisplayTarget* m_display;
	int m_unk08;
	int m_unk0c;
};

struct hkDebugDisplayHandler
{
	virtual void handler00();
	virtual void handler01();
	virtual void handler02();
	virtual void handler03();
	virtual void handler04();
	virtual void handler05();
	virtual void handler06();
	virtual void handler07();
	virtual void handler08();
	virtual void handler09();
	virtual void handler10();
	virtual void handler11();
	virtual void handler12();
	virtual void handler13();
	virtual unsigned __int64 removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, unsigned __int64 shapeData);
};

class hkDebugDisplayProcess : public hkDebugDisplayHandler
{
public:
	virtual unsigned __int64 removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, unsigned __int64 shapeData);
};

unsigned __int64 hkDebugDisplayProcess::removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, unsigned __int64 shapeData)
{
	hkDebugDisplayProcessCore* owner = (hkDebugDisplayProcessCore*)((char*)this - 0x10);
	owner->m_display->removeGeometry(id, tag, hkDebugDisplayProcess_m_tag, shapeData);
	return id;
}
}   // namespace f4m_1418ea220

// @f4 0x1418ea250
// hkDebugDisplayProcess::updateCamera   hkdebugdisplayprocess.cpp:113
namespace f4m_1418ea260 {
struct hkResult
{
    int m_enum;
};

struct hkVector4f
{
    float x, y, z, w;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkDebugDisplayHandler
{
public:
    virtual void h0();
    virtual void h1();
    virtual void h2();
    virtual void h3();
    virtual void h4();
    virtual void h5();
    virtual void h6();
    virtual void h7();
    virtual void h8();
    virtual void h9();
    virtual void h10();
    virtual void h11();
    virtual void h12();
    virtual void h13();
    virtual void h14();
    virtual hkResult updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name);
};

class hkProcess
{
public:
    virtual void p0();
    char pad08[0x20 - 8];
    hkDebugDisplayHandler* m_displayHandler;    // 0x30 in the object
    void* m_pad28;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name);
};

// src: PC_PDB_2019 0x1418ea260
hkResult hkDebugDisplayProcess::updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name)
{
    return m_displayHandler->updateCamera(from, to, up, nearPlane, farPlane, fov, name);
}
}   // namespace f4m_1418ea260

// @f4 0x1418ea2c0
// hkDebugDisplayProcess::displayPoint   hkdebugdisplayprocess.cpp:118
namespace f4m_1418ea2d0 {
// src: PC_PDB_2019 0x1418ea2d0
struct hkVector4f { float x, y, z, w; };
struct hkResult { int m_enum; };
struct Target {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual hkResult* displayPoint(hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag);
};
hkResult* hkDebugDisplayProcess_displayPoint(char* thiz, hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag) {
    Target* t = *(Target**)(thiz - 0x10);
    t->displayPoint(ret, position, color, id, tag);
    return ret;
}
}   // namespace f4m_1418ea2d0

// @f4 0x1418ea300
// hkDebugDisplayProcess::displayLine   hkdebugdisplayprocess.cpp:123
namespace f4m_1418ea310 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkResult
{
    hkResult(int e) : m_enum(e) {}
    int m_enum;
};

class hkVector4f;

class hkDebugDisplayHandler
{
public:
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;
};

class hkProcess
{
public:
    virtual ~hkProcess();
    bool m_selectable;
    void* m_inStream;
    void* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    void* m_processHandler;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
};

// src: PC_PDB_2019 0x1418ea310
hkResult hkDebugDisplayProcess::displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag)
{
    return m_displayHandler->displayLine(start, end, color, id, tag);
}
}   // namespace f4m_1418ea310

// @f4 0x1418ea350
// hkDebugDisplayProcess::displayTriangle   hkdebugdisplayprocess.cpp:128
namespace f4m_1418ea360 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18(void*, void*, void*, void*, int, int, int);
};


void* hkDebugDisplayProcess_displayTriangle(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, int apArg7, int apArg8)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf18(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7, apArg8);
    return apArg2;
}
}   // namespace f4m_1418ea360

// @f4 0x1418ea3a0
// hkDebugDisplayProcess::displayPoint2d   hkdebugdisplayprocess.cpp:133
namespace f4m_1418ea3b0 {
// src: PC_PDB_2019 0x1418ea3b0
struct hkVector4f { float x, y, z, w; };
struct hkResult { int m_enum; };
struct Target {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); 
    virtual hkResult* displayPoint2d(hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag);
};
hkResult* hkDebugDisplayProcess_displayPoint2d(char* thiz, hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag) {
    Target* t = *(Target**)(thiz - 0x10);
    t->displayPoint2d(ret, position, color, id, tag);
    return ret;
}
}   // namespace f4m_1418ea3b0

// @f4 0x1418ea3e0
// hkDebugDisplayProcess::displayLine2d   hkdebugdisplayprocess.cpp:138
namespace f4m_1418ea3f0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22(void*, void*, void*, int, int, int);
};


void* hkDebugDisplayProcess_displayLine2d(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, int apArg5, int apArg6, int apArg7)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf22(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7);
    return apArg2;
}
}   // namespace f4m_1418ea3f0

// @f4 0x1418ea430
// hkDebugDisplayProcess::displayTriangle2d   hkdebugdisplayprocess.cpp:143
namespace f4m_1418ea440 {
struct hkResult
{
    int m_enum;
};

struct hkVector4f
{
    float x, y, z, w;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkDebugDisplayHandler
{
public:
    virtual void h0();
    virtual void h1();
    virtual void h2();
    virtual void h3();
    virtual void h4();
    virtual void h5();
    virtual void h6();
    virtual void h7();
    virtual void h8();
    virtual void h9();
    virtual void h10();
    virtual void h11();
    virtual void h12();
    virtual void h13();
    virtual void h14();
    virtual void h15();
    virtual void h16();
    virtual void h17();
    virtual void h18();
    virtual void h19();
    virtual void h20();
    virtual void h21();
    virtual void h22();
    virtual hkResult displayTriangle2d(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, unsigned int color, int id, int tag);
};

class hkProcess
{
public:
    virtual void p0();
    char pad08[0x20 - 8];
    hkDebugDisplayHandler* m_displayHandler;    // 0x30 in the object
    void* m_pad28;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult displayTriangle2d(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, unsigned int color, int id, int tag);
};

// src: PC_PDB_2019 0x1418ea440
hkResult hkDebugDisplayProcess::displayTriangle2d(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, unsigned int color, int id, int tag)
{
    return m_displayHandler->displayTriangle2d(a, b, c, color, id, tag);
}
}   // namespace f4m_1418ea440

// @f4 0x1418ea480
// hkDebugDisplayProcess::displayText2d   hkdebugdisplayprocess.cpp:148
namespace f4m_1418ea490 {
struct hkResult {
    hkResult() {}
    int m_enum;
};

class hkVector4f {
public:
    __m128 m_quad;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;
};

class hkDebugDisplayHandler {
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual hkResult displayText2d(const char* text, const hkVector4f& pos, float sizeScale, unsigned int color, int id, int tag);
};

class hkProcess {
public:
    virtual ~hkProcess();
    void* m_inStream;
    void* m_outStream;
    void* m_processContext;
    hkDebugDisplayHandler* m_displayHandler;
    void* m_objectSerializer;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler {
public:
    virtual hkResult displayText2d(const char* text, const hkVector4f& pos, float sizeScale, unsigned int color, int id, int tag);
};

// src: PC_PDB_2019 0x1418ea490
hkResult hkDebugDisplayProcess::displayText2d(const char* text, const hkVector4f& pos, float sizeScale, unsigned int color, int id, int tag) {
    return m_displayHandler->displayText2d(text, pos, sizeScale, color, id, tag);
}
}   // namespace f4m_1418ea490

// @f4 0x1418ea4d0
// hkDebugDisplayProcess::displayText   hkdebugdisplayprocess.cpp:153
namespace f4m_1418ea4e0 {
// hkDebugDisplayProcess::displayText: forwards the text to the process's display handler.
// src: symbol map (?displayText@hkDebugDisplayProcess@@UEAA?AUhkResult@@PEBDIHH@Z)

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}

    hkResultEnum m_enum;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint32_t m_memSizeAndRefCount;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual hkResult displayText(const char* text, unsigned int color, int id, int tag);
};

class hkProcess
{
public:
    virtual ~hkProcess();

    void* m_inStream;
    void* m_outStream;
    void* m_processHandler;
    hkDebugDisplayHandler* m_displayHandler;
    void* m_unk28;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult displayText(const char* text, unsigned int color, int id, int tag);
};

hkResult hkDebugDisplayProcess::displayText(const char* text, unsigned int color, int id, int tag)
{
    return m_displayHandler->displayText(text, color, id, tag);
}
}   // namespace f4m_1418ea4e0

// @f4 0x1418ea510
// hkDebugDisplayProcess::display3dText   hkdebugdisplayprocess.cpp:158
namespace f4m_1418ea520 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20(void*, void*, void*, int, int, int);
};


void* hkDebugDisplayProcess_display3dText(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, int apArg5, int apArg6, int apArg7)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf20(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7);
    return apArg2;
}
}   // namespace f4m_1418ea520

// @f4 0x1418ea560
// hkDebugDisplayProcess::displayAnnotation   hkdebugdisplayprocess.cpp:163
namespace f4m_1418ea570 {
// Virtual handler reached through a back-pointer stored 0x10 before this
// sub-object; the forwarded method lives at vtable byte offset 0xc8 (slot 25).
class Handler {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25(void* arg2, int arg3, int arg4, int arg5);
};

struct Holder {
    Handler* handler;   // +0x00
};

struct SubObject {
    unsigned long long opaque;
};

// src: PC_PDB_2019 0x1418ea570
void* hkDebugDisplayProcess_displayAnnotation(SubObject* self, void* arg2, int arg3, int arg4, int arg5)
{
    Holder* holder = (Holder*)((char*)self - 0x10);
    holder->handler->v25(arg2, arg3, arg4, arg5);
    return arg2;
}
}   // namespace f4m_1418ea570

// @f4 0x1418ea590
// hkDebugDisplayProcess::displayGeometry   hkdebugdisplayprocess.cpp:68
namespace f4m_1418ea5a0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28(void*, void*, void*, int, int, int);
};


// src: PC_PDB_2019 names this hkDebugDisplayProcess::displayGeometry (the overload with a transform); that member
// name is already bound to another address in the shared map, so the placeholder stays
void* hkDebugDisplayProcess_displayGeometry(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, int apArg5, int apArg6, int apArg7)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf28(apArg2, apArg3, apArg4, apArg5, apArg6, apArg7);
    return apArg2;
}
}   // namespace f4m_1418ea5a0

// @f4 0x1418ea5e0
// hkDebugDisplayProcess::displayGeometry   hkdebugdisplayprocess.cpp:73
namespace f4m_1418ea5f0 {
// src: PC_PDB_2019 0x1418ea5f0
struct hkVector4f { float x, y, z, w; };
struct hkResult { int m_enum; };
struct Target {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); 
    virtual hkResult* displayGeometry(hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag);
};
hkResult* hkDebugDisplayProcess_displayGeometry_2(char* thiz, hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag) {
    Target* t = *(Target**)(thiz - 0x10);
    t->displayGeometry(ret, position, color, id, tag);
    return ret;
}
}   // namespace f4m_1418ea5f0

// @f4 0x1418ea620
// hkDebugDisplayProcess::sendMemStatsDump   hkdebugdisplayprocess.cpp:168
namespace f4m_1418ea630 {
struct hkResult
{
    int m_enum;
};

class hkDebugDisplayHandler
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual hkResult holdImmediate();
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

class hkProcess
{
public:
    virtual ~hkProcess();

    void* unk08;
    void* m_inStream;
    void* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    void* m_processHandler;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult holdImmediate();
};

// src: PC_PDB_2019 0x1418ea630
hkResult hkDebugDisplayProcess::holdImmediate()
{
    return m_displayHandler->holdImmediate();
}
}   // namespace f4m_1418ea630

// @f4 0x1418ea650
// hkDebugDisplayProcess::holdImmediate   hkdebugdisplayprocess.cpp:173
namespace f4m_1418ea660 {
struct Object_1418ea660 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
};

struct Holder_1418ea660 {
    uint64_t unk00;
    uint64_t unk08;
    Object_1418ea660* object;
};

void* hkDebugDisplayProcess_holdImmediate(Holder_1418ea660* holder, void* arg)
{
    Object_1418ea660* object = *(Object_1418ea660**)((unsigned char*)holder - 0x10);
    object->unkf0();
    return arg;
}
}   // namespace f4m_1418ea660

// @f4 0x1418ea6c0
// hkDebugDisplayProcess::operator new   hkdebugdisplayprocess.h:22
namespace f4m_1418ea6d0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDebugDisplayProcess_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418ea6d0

// @f4 0x1418ea6f0
// hkDebugDisplayProcess::operator delete   hkdebugdisplayprocess.h:22
namespace f4m_1418ea700 {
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

void hkDebugDisplayProcess_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418ea700

// @f4 0x1418ea740
// hkProcess::operator delete   hkprocess.h:31
namespace f4m_1418ea750 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkProcess_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  }
  return;
}
}   // namespace f4m_1418ea750

// @f4 0x1418ea774
// ??_EhkDebugDisplayProcess@@WBA@EAAPEAXI@Z
namespace f4m_1418ea784 {
struct hkDebugDisplayProcessPrimaryBase_1418ea784 {
    virtual ~hkDebugDisplayProcessPrimaryBase_1418ea784();
    char pad[0x8];
};

struct hkDebugDisplayProcessSecondaryBase_1418ea784 {
    virtual ~hkDebugDisplayProcessSecondaryBase_1418ea784();
};

class hkDebugDisplayProcess : public hkDebugDisplayProcessPrimaryBase_1418ea784, public hkDebugDisplayProcessSecondaryBase_1418ea784 {
public:
    // src: RTTI 0x1418ea784
    virtual ~hkDebugDisplayProcess();
};


template <class T>
void InstantiateVtable_1418ea784() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1418ea784<hkDebugDisplayProcess>();
}   // namespace f4m_1418ea784

// @f4 0x1418ea780
// ??_EhkDebugDisplayProcess@@WEA@EAAPEAXI@Z
namespace f4m_1418ea790 {
// src: PC_PDB_2019 0x1418ea790
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess
{
public:
    virtual void getConsumableCommands(unsigned char*& commands, int& numCommands);

    hkBool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;
};

// src: RTTI hkDebugDisplayProcess
class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayProcess();
    void operator delete(void* object, size_t size);
};

// src: RTTI hkDebugDisplayProcess, deleting destructor for the display handler base
hkDebugDisplayProcess::~hkDebugDisplayProcess()
{
}
}   // namespace f4m_1418ea790

// @f4 0x1418ea790
// hkDebugDisplayHandler::`scalar deleting destructor'
namespace f4m_1418ea7a0 {
void op_delete(void *object);

extern void *DAT_142dd3f18;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *hkDebugDisplayHandler_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142dd3f18;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1418ea7a0

// @f4 0x1418ea7c0
// hkDebugDisplayProcess::`scalar deleting destructor'
namespace f4m_1418ea7d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDebugDisplayProcess_dtor(void* self);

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

hkObj* target_1418ea7d0(hkObj* self, uint32_t flags) {
    hkDebugDisplayProcess_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418ea7d0

// @f4 0x1418ea820
// hkProcess::`scalar deleting destructor'
namespace f4m_1418ea830 {
// addr: 0x1400663b0
// src: RTTI


extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* DAT_142dd4048[];

struct MemoryAllocator_1400663b0
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void BlockFree(void* p, int numBytes);
};

struct MemoryRouter_1400663b0
{
    uint8_t unk00[0x58];
    MemoryAllocator_1400663b0* heap;
};

struct BaseObject_1400663b0
{
    void* vftable;
};

BaseObject_1400663b0* hkProcess_scalar_deleting_destructor(BaseObject_1400663b0* object, uint32_t flags)
{
    object->vftable = DAT_142dd4048;

    if (flags & 1)
    {
        MemoryRouter_1400663b0* router = (MemoryRouter_1400663b0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->heap->BlockFree(object, 0x30);
    }

    return object;
}
}   // namespace f4m_1418ea830

// @f4 0x1418ea860
// hkDebugDisplayHandler::addGeometryHash   hkdebugdisplayhandler.h:214
namespace f4m_1418ea870 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkDebugDisplayHandler_addGeometryHash(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1418ea870

// @f4 0x1418ea870
// hkDebugDisplayHandler::addTextureSearchPath   hkdebugdisplayhandler.h:104
namespace f4m_1418ea880 {
struct Obj_1418ea880
{
    void hkDebugDisplayHandler_addTextureSearchPath();
};

void Obj_1418ea880::hkDebugDisplayHandler_addTextureSearchPath()
{
}
}   // namespace f4m_1418ea880

// @f4 0x1418ea880
// hkDebugDisplayHandler::clearTextureSearchPaths   hkdebugdisplayhandler.h:107
namespace f4m_1418ea890 {
struct Obj_1418ea890
{
    void hkDebugDisplayHandler_clearTextureSearchPaths();
};

void Obj_1418ea890::hkDebugDisplayHandler_clearTextureSearchPaths()
{
}
}   // namespace f4m_1418ea890

// @f4 0x1418ea890
// hkProcess::consumeCommand   hkprocess.h:70
namespace f4m_1418ea8a0 {
struct Obj_1418ea8a0
{
    void hkProcess_consumeCommand();
};

void Obj_1418ea8a0::hkProcess_consumeCommand()
{
}
}   // namespace f4m_1418ea8a0

// @f4 0x1418ea8a0
// hkDebugDisplayHandler::displayAnnotation   hkdebugdisplayhandler.h:153
namespace f4m_1418ea8b0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkDebugDisplayHandler_displayAnnotation(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1418ea8b0

// @f4 0x1418ea8b0
// hkDebugDisplayHandler::displayBone   hkdebugdisplayhandler.h:156
namespace f4m_1418ea8c0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkDebugDisplayHandler_displayBone(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1418ea8c0

// @f4 0x1418ea8c0
// hkDebugDisplayHandler::doesSupportHashes   hkdebugdisplayhandler.h:205
namespace f4m_1418ea8d0 {
unsigned char* hkDebugDisplayHandler_doesSupportHashes(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_1418ea8d0

// @f4 0x1418ea8d0
// hkProcess::getConsumableCommands   hkprocess.h:66
namespace f4m_1418ea8e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


int hkProcess_getConsumableCommands(void* apArg1, Object* apArg2, Object2* apArg3)
{
    apArg2->m0 = 0;
    apArg3->m0 = 0;
    return 0;
}
}   // namespace f4m_1418ea8e0

// @f4 0x1418ea8e0
// hkSingleton<hkProcessFactory>::getInstance   hksingleton.h:28
namespace f4m_1418ea8f0 {
extern void* hkSingleton_s_instance_2;

void* hkSingleton_getInstance()
{
    return hkSingleton_s_instance_2;
}
}   // namespace f4m_1418ea8f0

// @f4 0x1418ea8f0
// hkDebugDisplayProcess::getName   hkdebugdisplayprocess.h:44
namespace f4m_1418ea900 {
const char* hkDebugDisplayProcess_getName()
{
    return "Debug Display";
}
}   // namespace f4m_1418ea900

// @f4 0x1418ea900
// hkDebugDisplayProcess::getProcessTag   hkdebugdisplayprocess.h:40
namespace f4m_1418ea910 {
// src: PC_PDB_2019 0x1418ea910
// hkDebugDisplayProcess::getProcessTag() — virtual slot 1.
// Returns the process tag held in a global.

extern int hkDebugDisplayProcess_m_tag;

class hkDebugDisplayProcess {
public:
    virtual int getProcessTag();
};

int hkDebugDisplayProcess::getProcessTag()
{
    return hkDebugDisplayProcess_m_tag;
}
}   // namespace f4m_1418ea910

// @f4 0x1418ea910
// hkProcess::getType   hkprocess.h:44
namespace f4m_1418ea920 {
// src: PC_PDB_2019 0x1418ea920  virtual hkProcess::ProcessType hkProcess::getType() const
int hkProcess_getType()
{
    return -1;
}
}   // namespace f4m_1418ea920

// @f4 0x1418ea920
// hkProcess::init   hkprocess.h:82
namespace f4m_1418ea930 {
// src: PC_PDB_2019 (hkDebugDisplayHandler), 8 bytes
class hkDebugDisplayHandler {
public:
    virtual void lockForUpdate();
};

// The base handler needs no update lock.
// src: PC_PDB_2019 0x1418ea930
void hkDebugDisplayHandler::lockForUpdate()
{
}
}   // namespace f4m_1418ea930

// @f4 0x1418ea930
// hkProcess::isOk   hkprocess.h:74
namespace f4m_1418ea940 {
class hkBool {
public:
    hkBool() {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    operator bool() const { return m_bool != 0; }

    char m_bool;
};

class hkOArchive {
public:
    hkBool isOk() const;
};

class hkDisplaySerializeIStream;

class hkDisplaySerializeOStream : public hkOArchive {
};

class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess {
public:
    virtual ~hkProcess();
    virtual bool isOk();

    hkBool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;
};

// The process is usable while it has an output stream that is still good.
// src: PC_PDB_2019 0x1418ea940
bool hkProcess::isOk()
{
    return m_outStream && m_outStream->isOk();
}
}   // namespace f4m_1418ea940

// @f4 0x1418ea960
// hkDebugDisplayHandler::lockForUpdate   hkdebugdisplayhandler.h:189
namespace f4m_1418ea970 {
struct Obj_1418ea970
{
    void hkDebugDisplayHandler_lockForUpdate();
};

void Obj_1418ea970::hkDebugDisplayHandler_lockForUpdate()
{
}
}   // namespace f4m_1418ea970

// @f4 0x1418ea970
// hkProcess::step   hkprocess.h:85
namespace f4m_1418ea980 {
struct Obj_1418ea980
{
    void hkProcess_step();
};

void Obj_1418ea980::hkProcess_step()
{
}
}   // namespace f4m_1418ea980

// @f4 0x1418ea980
// hkDebugDisplayHandler::unlockForUpdate   hkdebugdisplayhandler.h:190
namespace f4m_1418ea990 {
struct Obj_1418ea990
{
    void hkDebugDisplayHandler_unlockForUpdate();
};

void Obj_1418ea990::hkDebugDisplayHandler_unlockForUpdate()
{
}
}   // namespace f4m_1418ea990

// @f4 0x1418ea990
// hkDebugDisplayHandler::updateGeometryVerts   hkdebugdisplayhandler.h:220
namespace f4m_1418ea9a0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkDebugDisplayHandler_updateGeometryVerts(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1418ea9a0
