#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1422a8fd0
// Scaleform::GFx::AS3::ClassTraits::fl_system::ApplicationDomain::ApplicationDomain   as3_obj_system_applicationdomain.cpp:180
namespace f4m_1422a8fe0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142ee3e70;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_system_ApplicationDomain_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142ee3e70;
    return object;
}
}   // namespace f4m_1422a8fe0

// @f4 0x1422a9000
// Scaleform::GFx::AS3::Classes::fl_system::ApplicationDomain::ApplicationDomain   as3_obj_system_applicationdomain.cpp:145
namespace f4m_1422a9010 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee3ed0[];
void AS3_Class_ctor(void*);

void* fl_system_ApplicationDomain_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee3ed0;
    return apArg1;
}
}   // namespace f4m_1422a9010

// @f4 0x1422a9030
// Scaleform::GFx::AS3::InstanceTraits::fl_system::ApplicationDomain::ApplicationDomain   as3_obj_system_applicationdomain.cpp:125
namespace f4m_1422a9040 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee3df0[];
void fl_Object_ctor_2(void*);

void* fl_system_ApplicationDomain_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ee3df0;
    return apArg1;
}
}   // namespace f4m_1422a9040

// @f4 0x1422a90b0
// Scaleform::GFx::AS3::ClassTraits::fl_system::Capabilities::Capabilities   as3_obj_system_capabilities.cpp:424
namespace f4m_1422a90c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee3fa0[];
void fl_Object_ctor(void*);

void* fl_system_Capabilities_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee3fa0;
    return apArg1;
}
}   // namespace f4m_1422a90c0

// @f4 0x1422a90e0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::Capabilities   as3_obj_system_capabilities.cpp:37
namespace f4m_1422a90f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4000[];
void AS3_Class_ctor(void*);

void* fl_system_Capabilities_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee4000;
    return apArg1;
}
}   // namespace f4m_1422a90f0

// @f4 0x1422a9110
// Scaleform::GFx::AS3::ClassTraits::fl_system::IME::IME   as3_obj_system_ime.cpp:189
namespace f4m_1422a9120 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4600[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_system_IME_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ee4600;
    return apArg1;
}
}   // namespace f4m_1422a9120

// @f4 0x1422a9140
// Scaleform::GFx::AS3::Classes::fl_system::IME::IME   as3_obj_system_ime.cpp:37
namespace f4m_1422a9150 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4660[];
void AS3_Class_ctor(void*);

void* fl_system_IME_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee4660;
    return apArg1;
}
}   // namespace f4m_1422a9150

// @f4 0x1422a9170
// Scaleform::GFx::AS3::ClassTraits::fl_system::IMEConversionMode::IMEConversionMode   as3_obj_system_imeconversionmode.cpp:69
namespace f4m_1422a9180 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee47c0[];
void fl_Object_ctor(void*);

void* fl_system_IMEConversionMode_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee47c0;
    return apArg1;
}
}   // namespace f4m_1422a9180

// @f4 0x1422a91a0
// Scaleform::GFx::AS3::Classes::fl_system::IMEConversionMode::IMEConversionMode   as3_obj_system_imeconversionmode.cpp:43
namespace f4m_1422a91b0 {
extern uint8_t DAT_142ee4820[];
extern void AS3_Class_ctor(void);

uint64_t * fl_system_IMEConversionMode_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee4820);
  argument1[10] = (uint64_t)"ALPHANUMERIC_FULL";
  argument1[0xb] = (uint64_t)"ALPHANUMERIC_HALF";
  argument1[0xc] = (uint64_t)"CHINESE";
  argument1[0xd] = (uint64_t)"JAPANESE_HIRAGANA";
  argument1[0xe] = (uint64_t)"JAPANESE_KATAKANA_FULL";
  argument1[0xf] = (uint64_t)"JAPANESE_KATAKANA_HALF";
  argument1[0x10] = (uint64_t)"KOREAN";
  argument1[0x11] = (uint64_t)"UNKNOWN";
  return argument1;
}
}   // namespace f4m_1422a91b0

// @f4 0x1422a9220
// Scaleform::GFx::AS3::ClassTraits::fl_system::LoaderContext::LoaderContext   as3_obj_system_loadercontext.cpp:100
namespace f4m_1422a9230 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4c60[];
void fl_Object_ctor(void*);

void* fl_system_LoaderContext_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee4c60;
    return apArg1;
}
}   // namespace f4m_1422a9230

// @f4 0x1422a9250
// Scaleform::GFx::AS3::InstanceTraits::fl_system::LoaderContext::LoaderContext   as3_obj_system_loadercontext.cpp:78
namespace f4m_1422a9260 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4be0[];
void fl_Object_ctor_2(void*);

void* fl_system_LoaderContext_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ee4be0;
    return apArg1;
}
}   // namespace f4m_1422a9260

// @f4 0x1422a9280
// Scaleform::GFx::AS3::Instances::fl_system::LoaderContext::LoaderContext   as3_obj_system_loadercontext.cpp:41
namespace f4m_1422a9290 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
};

extern unsigned char DAT_142ee4b40[];
void fl_Object_ctor_3(void*);

void* fl_system_LoaderContext_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ee4b40;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    return apArg1;
}
}   // namespace f4m_1422a9290

// @f4 0x1422a92c0
// Scaleform::GFx::AS3::ClassTraits::fl_system::Security::Security   as3_obj_system_security.cpp:95
namespace f4m_1422a92d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4cc0[];
void fl_Object_ctor(void*);

void* fl_system_Security_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee4cc0;
    return apArg1;
}
}   // namespace f4m_1422a92d0

// @f4 0x1422a92f0
// Scaleform::GFx::AS3::Classes::fl_system::Security::Security   as3_obj_system_security.cpp:54
namespace f4m_1422a9300 {
extern uint8_t DAT_142ee4d20[];
extern void AS3_Class_ctor(void);

uint64_t * fl_system_Security_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee4d20);
  argument1[10] = (uint64_t)"application";
  argument1[0xb] = (uint64_t)"localTrusted";
  argument1[0xc] = (uint64_t)"localWithFile";
  argument1[0xd] = (uint64_t)"localWithNetwork";
  argument1[0xe] = (uint64_t)"remote";
  return argument1;
}
}   // namespace f4m_1422a9300

// @f4 0x1422a9350
// Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityDomain::SecurityDomain   as3_obj_system_securitydomain.cpp:107
namespace f4m_1422a9360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4a10[];
void fl_Object_ctor(void*);

void* fl_system_SecurityDomain_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee4a10;
    return apArg1;
}
}   // namespace f4m_1422a9360

// @f4 0x1422a9380
// Scaleform::GFx::AS3::Classes::fl_system::SecurityDomain::SecurityDomain   as3_obj_system_securitydomain.cpp:73
namespace f4m_1422a9390 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4a70[];
void AS3_Class_ctor(void*);

void* fl_system_SecurityDomain_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee4a70;
    return apArg1;
}
}   // namespace f4m_1422a9390

// @f4 0x1422a93b0
// Scaleform::GFx::AS3::InstanceTraits::fl_system::SecurityDomain::SecurityDomain   as3_obj_system_securitydomain.cpp:53
namespace f4m_1422a93c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4990[];
void fl_Object_ctor_2(void*);

void* fl_system_SecurityDomain_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ee4990;
    return apArg1;
}
}   // namespace f4m_1422a93c0

// @f4 0x1422a93e0
// Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain::SecurityDomain   as3_obj_system_securitydomain.cpp:37
namespace f4m_1422a93f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee48f0[];
void fl_Object_ctor_3(void*);

void* fl_system_SecurityDomain_ctor_4(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ee48f0;
    return apArg1;
}
}   // namespace f4m_1422a93f0

// @f4 0x1422a9410
// Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityPanel::SecurityPanel   as3_obj_system_securitypanel.cpp:67
namespace f4m_1422a9420 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4e90[];
void fl_Object_ctor(void*);

void* fl_system_SecurityPanel_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee4e90;
    return apArg1;
}
}   // namespace f4m_1422a9420

// @f4 0x1422a9440
// Scaleform::GFx::AS3::Classes::fl_system::SecurityPanel::SecurityPanel   as3_obj_system_securitypanel.cpp:42
namespace f4m_1422a9450 {
extern uint8_t DAT_142ee4ef0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_system_SecurityPanel_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee4ef0);
  argument1[10] = (uint64_t)"camera";
  argument1[0xb] = (uint64_t)"default";
  argument1[0xc] = (uint64_t)"display";
  argument1[0xd] = (uint64_t)"localStorage";
  argument1[0xe] = (uint64_t)"microphone";
  argument1[0xf] = (uint64_t)"privacy";
  argument1[0x10] = (uint64_t)"settingsManager";
  return argument1;
}
}   // namespace f4m_1422a9450

// @f4 0x1422a94c0
// Scaleform::GFx::AS3::ClassTraits::fl_system::System::System   as3_obj_system_system.cpp:201
namespace f4m_1422a94d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5000[];
void fl_Object_ctor(void*);

void* fl_system_System_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee5000;
    return apArg1;
}
}   // namespace f4m_1422a94d0

// @f4 0x1422a94f0
// Scaleform::GFx::AS3::Classes::fl_system::System::System   as3_obj_system_system.cpp:98
namespace f4m_1422a9500 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
};

extern unsigned char DAT_142ee5060[];
void AS3_Class_ctor(void*);

void* fl_system_System_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee5060;
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace f4m_1422a9500

// @f4 0x1422a95f0
// Scaleform::GFx::AS3::ClassTraits::fl_system::ApplicationDomain::~ApplicationDomain
namespace f4m_1422a9600 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422a9600 : public Traits {
    virtual ~TraitsSub_1422a9600();
};

TraitsSub_1422a9600::~TraitsSub_1422a9600() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422a9600

// @f4 0x1422a96c0
// Scaleform::GFx::AS3::ClassTraits::fl_system::Capabilities::~Capabilities
namespace f4m_1422a96d0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422a96d0 : public Traits {
    virtual ~TraitsSub_1422a96d0();
};

TraitsSub_1422a96d0::~TraitsSub_1422a96d0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422a96d0

// @f4 0x1422a9730
// Scaleform::GFx::AS3::ClassTraits::fl_system::IME::~IME
namespace f4m_1422a9740 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422a9740 : public Traits {
    virtual ~TraitsSub_1422a9740();
};

TraitsSub_1422a9740::~TraitsSub_1422a9740() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422a9740

// @f4 0x1422a97a0
// Scaleform::GFx::AS3::ClassTraits::fl_system::IMEConversionMode::~IMEConversionMode
namespace f4m_1422a97b0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422a97b0 : public Traits {
    virtual ~TraitsSub_1422a97b0();
};

TraitsSub_1422a97b0::~TraitsSub_1422a97b0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422a97b0

// @f4 0x1422a9810
// Scaleform::GFx::AS3::ClassTraits::fl_system::LoaderContext::~LoaderContext
namespace f4m_1422a9820 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422a9820 : public Traits {
    virtual ~TraitsSub_1422a9820();
};

TraitsSub_1422a9820::~TraitsSub_1422a9820() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422a9820

// @f4 0x1422a9880
// Scaleform::GFx::AS3::Instances::fl_system::LoaderContext::~LoaderContext
namespace f4m_1422a9890 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
    uint8_t pad50[0x8];
    Object2* m58; // +0x58
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void AS3_Instance_dtor(void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);

void fl_system_LoaderContext_dtor(Object* apArg1)
{
    if (apArg1->m58 != 0)
    {
        if ((((unsigned __int64)apArg1->m58) & 1) != 0)
        {
            apArg1->m58 = (Object2*)((uint8_t*)apArg1->m58 - 1);
        }
        else
        {
            if ((apArg1->m58->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m58;
                apArg1->m58->m20 = apArg1->m58->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object3*)((uint8_t*)apArg1->m48 - 1);
            AS3_Instance_dtor(apArg1);
            return;
        }
        if ((apArg1->m48->m20 & 0x3fffff) != 0)
        {
            void* value4 = apArg1->m48;
            apArg1->m48->m20 = apArg1->m48->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value4);
        }
    }
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_1422a9890

// @f4 0x1422a9900
// Scaleform::GFx::AS3::ClassTraits::fl_system::Security::~Security
namespace f4m_1422a9910 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422a9910 : public Traits {
    virtual ~TraitsSub_1422a9910();
};

TraitsSub_1422a9910::~TraitsSub_1422a9910() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422a9910

// @f4 0x1422a9970
// Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityDomain::~SecurityDomain
namespace f4m_1422a9980 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422a9980 : public Traits {
    virtual ~TraitsSub_1422a9980();
};

TraitsSub_1422a9980::~TraitsSub_1422a9980() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422a9980

// @f4 0x1422a9a00
// Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityPanel::~SecurityPanel
namespace f4m_1422a9a10 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422a9a10 : public Traits {
    virtual ~TraitsSub_1422a9a10();
};

TraitsSub_1422a9a10::~TraitsSub_1422a9a10() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422a9a10

// @f4 0x1422a9a70
// Scaleform::GFx::AS3::ClassTraits::fl_system::System::~System
namespace f4m_1422a9a80 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422a9a80 : public Traits {
    virtual ~TraitsSub_1422a9a80();
};

TraitsSub_1422a9a80::~TraitsSub_1422a9a80() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422a9a80

// @f4 0x1422a9b60
// Scaleform::GFx::AS3::ClassTraits::fl_system::ApplicationDomain::`scalar deleting destructor'
namespace f4m_1422a9b70 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422a9b70(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422a9b70

// @f4 0x1422a9bd0
// Scaleform::GFx::AS3::Classes::fl_system::ApplicationDomain::`scalar deleting destructor'
namespace f4m_1422a9be0 {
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
void AS3_Class_dtor(void*, int);

void* fl_system_ApplicationDomain_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9be0

// @f4 0x1422a9c10
// Scaleform::GFx::AS3::InstanceTraits::fl_system::ApplicationDomain::`scalar deleting destructor'
namespace f4m_1422a9c20 {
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
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_system_ApplicationDomain_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9c20

// @f4 0x1422a9cc0
// Scaleform::GFx::AS3::ClassTraits::fl_system::Capabilities::`scalar deleting destructor'
namespace f4m_1422a9cd0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422a9cd0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422a9cd0

// @f4 0x1422a9d30
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::`scalar deleting destructor'
namespace f4m_1422a9d40 {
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
void AS3_Class_dtor(void*, int);

void* fl_system_Capabilities_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9d40

// @f4 0x1422a9d70
// Scaleform::GFx::AS3::ClassTraits::fl_system::IME::`scalar deleting destructor'
namespace f4m_1422a9d80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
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
    virtual void* vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void* AS3_Traits_dtor(void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*, int);

void* fl_system_IME_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9d80

// @f4 0x1422a9de0
// Scaleform::GFx::AS3::Classes::fl_system::IME::`scalar deleting destructor'
namespace f4m_1422a9df0 {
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
void AS3_Class_dtor(void*, int);

void* fl_system_IME_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9df0

// @f4 0x1422a9e20
// Scaleform::GFx::AS3::ClassTraits::fl_system::IMEConversionMode::`scalar deleting destructor'
namespace f4m_1422a9e30 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422a9e30(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422a9e30

// @f4 0x1422a9e90
// Scaleform::GFx::AS3::Classes::fl_system::IMEConversionMode::`scalar deleting destructor'
namespace f4m_1422a9ea0 {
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
void AS3_Class_dtor(void*, int);

void* fl_system_IMEConversionMode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9ea0

// @f4 0x1422a9ed0
// Scaleform::GFx::AS3::ClassTraits::fl_system::LoaderContext::`scalar deleting destructor'
namespace f4m_1422a9ee0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422a9ee0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422a9ee0

// @f4 0x1422a9f40
// Scaleform::GFx::AS3::InstanceTraits::fl_system::LoaderContext::`scalar deleting destructor'
namespace f4m_1422a9f50 {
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
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_system_LoaderContext_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9f50

// @f4 0x1422a9f80
// Scaleform::GFx::AS3::Instances::fl_system::LoaderContext::`scalar deleting destructor'
namespace f4m_1422a9f90 {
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
void fl_system_LoaderContext_dtor(void*, int);

void* fl_system_LoaderContext_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    fl_system_LoaderContext_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9f90

// @f4 0x1422a9fc0
// Scaleform::GFx::AS3::ClassTraits::fl_system::Security::`scalar deleting destructor'
namespace f4m_1422a9fd0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422a9fd0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422a9fd0

// @f4 0x1422aa030
// Scaleform::GFx::AS3::Classes::fl_system::Security::`scalar deleting destructor'
namespace f4m_1422aa040 {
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
void AS3_Class_dtor(void*, int);

void* fl_system_Security_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa040

// @f4 0x1422aa070
// Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityDomain::`scalar deleting destructor'
namespace f4m_1422aa080 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422aa080(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422aa080

// @f4 0x1422aa0e0
// Scaleform::GFx::AS3::Classes::fl_system::SecurityDomain::`scalar deleting destructor'
namespace f4m_1422aa0f0 {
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
void AS3_Class_dtor(void*, int);

void* fl_system_SecurityDomain_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa0f0

// @f4 0x1422aa120
// Scaleform::GFx::AS3::InstanceTraits::fl_system::SecurityDomain::`scalar deleting destructor'
namespace f4m_1422aa130 {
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
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_system_SecurityDomain_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa130

// @f4 0x1422aa160
// Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain::`scalar deleting destructor'
namespace f4m_1422aa170 {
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
void AS3_Instance_dtor(void*, int);

void* fl_system_SecurityDomain_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa170

// @f4 0x1422aa1a0
// Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityPanel::`scalar deleting destructor'
namespace f4m_1422aa1b0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422aa1b0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422aa1b0

// @f4 0x1422aa210
// Scaleform::GFx::AS3::Classes::fl_system::SecurityPanel::`scalar deleting destructor'
namespace f4m_1422aa220 {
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
void AS3_Class_dtor(void*, int);

void* fl_system_SecurityPanel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa220

// @f4 0x1422aa250
// Scaleform::GFx::AS3::ClassTraits::fl_system::System::`scalar deleting destructor'
namespace f4m_1422aa260 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422aa260(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422aa260

// @f4 0x1422aa2c0
// Scaleform::GFx::AS3::Classes::fl_system::System::`scalar deleting destructor'
namespace f4m_1422aa2d0 {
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
void AS3_Class_dtor(void*, int);

void* fl_system_System_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa2d0

// @f4 0x1422ab080
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasAccessibilityGet   as3_obj_system_capabilities.cpp:49
namespace f4m_1422ab090 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1422ab090;

struct Object_1422ab090
{
    unsigned char m0; // +0x0
};


void fl_system_Capabilities_hasAccessibilityGet(void* apArg1, Object_1422ab090* apArg2)
{
    apArg2->m0 = 0;
}
}   // namespace f4m_1422ab090

// @f4 0x1422ab270
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasPrintingGet   as3_obj_system_capabilities.cpp:97
namespace f4m_1422ab280 {
void fl_system_Capabilities_hasPrintingGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace f4m_1422ab280

// @f4 0x1422ab280
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasScreenBroadcastGet   as3_obj_system_capabilities.cpp:103
namespace f4m_1422ab290 {
void fl_system_Capabilities_hasScreenBroadcastGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace f4m_1422ab290

// @f4 0x1422ab290
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasScreenPlaybackGet   as3_obj_system_capabilities.cpp:109
namespace f4m_1422ab2a0 {
void fl_system_Capabilities_hasScreenPlaybackGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace f4m_1422ab2a0

// @f4 0x1422ab390
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::isDebuggerGet   as3_obj_system_capabilities.cpp:143
namespace f4m_1422ab3a0 {
void fl_system_Capabilities_isDebuggerGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace f4m_1422ab3a0

// @f4 0x1422ab3d0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::localFileReadDisableGet   as3_obj_system_capabilities.cpp:156
namespace f4m_1422ab3e0 {
void fl_system_Capabilities_localFileReadDisableGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace f4m_1422ab3e0

// @f4 0x1422ab460
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::osGet   as3_obj_system_capabilities.cpp:171
#pragma push_macro("F4_ASSTRING_DECL")
namespace f4m_1422ab470 {
#ifndef F4_ASSTRING_DECL
#define F4_ASSTRING_DECL
namespace Scaleform { namespace GFx { class ASString { public: void operator=(const char*); }; }}
#endif
extern const char DAT_142ee45f8[];

void fl_system_Capabilities_osGet(void*, Scaleform::GFx::ASString& result)
{
    result = DAT_142ee45f8;
}
}   // namespace f4m_1422ab470
#pragma pop_macro("F4_ASSTRING_DECL")

// @f4 0x1422ab7f0
// Scaleform::GFx::AS3::Classes::fl_system::System::totalMemoryGet   as3_obj_system_system.cpp:110
namespace f4m_1422ab800 {
struct Object;
struct Object2;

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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual int vf21(void*);
};

struct Object2
{
    int m0; // +0x0
};

extern Object* Scaleform_Memory_pGlobalHeap;

void fl_system_System_totalMemoryGet(void* apArg1, Object2* apArg2)
{
    apArg2->m0 = Scaleform_Memory_pGlobalHeap->vf21(apArg2);
}
}   // namespace f4m_1422ab800

// @f4 0x1422ab9a0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::versionGet   as3_obj_system_capabilities.cpp:232
#pragma push_macro("F4_ASSTRING_DECL")
namespace f4m_1422ab9b0 {
#ifndef F4_ASSTRING_DECL
#define F4_ASSTRING_DECL
namespace Scaleform { namespace GFx { class ASString { public: void operator=(const char*); }; }}
#endif
extern const char DAT_142ee45e8[];

void fl_system_Capabilities_versionGet(void*, Scaleform::GFx::ASString& result)
{
    result = DAT_142ee45e8;
}
}   // namespace f4m_1422ab9b0
#pragma pop_macro("F4_ASSTRING_DECL")
