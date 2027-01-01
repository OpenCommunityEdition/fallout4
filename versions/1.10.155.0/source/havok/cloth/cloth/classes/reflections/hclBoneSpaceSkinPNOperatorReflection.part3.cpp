#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df7890
// cleanupLoadedObjecthclBoneSpaceSkinPNOperator   hclbonespaceskinpnoperatorreflection.cpp:78
namespace f4m_141df78a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceSkinPNOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df78a0

// @f4 0x141df78d0
// hclBoneSpaceSkinOperator::hclBoneSpaceSkinOperator   hclbonespaceskinoperator.h:92
namespace f4m_141df78e0 {
// The default constructor of hclBoneSpaceSkinOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (0).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df78e0 {
    NameString_141df78e0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df78e0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinOperator : public hclOperator {
public:
    hclBoneSpaceSkinOperator();
    virtual ~hclBoneSpaceSkinOperator();
};

hclBoneSpaceSkinOperator::hclBoneSpaceSkinOperator()
{
    type = 0;
}
}   // namespace f4m_141df78e0

// @f4 0x141df7910
// hclBoneSpaceSkinPNOperator::hclBoneSpaceSkinPNOperator   hclbonespaceskinpnoperator.h:72
namespace f4m_141df7920 {
// The default constructor of hclBoneSpaceSkinPNOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (19).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df7920 {
    NameString_141df7920() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df7920   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNOperator();
    virtual ~hclBoneSpaceSkinPNOperator();
};

hclBoneSpaceSkinPNOperator::hclBoneSpaceSkinPNOperator()
{
    type = 19;
}
}   // namespace f4m_141df7920

// @f4 0x141df7a00
// hclBoneSpaceSkinOperator::`scalar deleting destructor'
namespace f4m_141df7a10 {
void hclBoneSpaceSkinOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceSkinOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceSkinOperator(void* object, uint32_t flags) {
    hclBoneSpaceSkinOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 144 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df7a10

// @f4 0x141df7a60
// hclBoneSpaceSkinPNOperator::`scalar deleting destructor'
namespace f4m_141df7a70 {
void hclBoneSpaceSkinPNOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceSkinPNOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceSkinPNOperator(void* object, uint32_t flags) {
    hclBoneSpaceSkinPNOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 176 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df7a70

// @f4 0x142b0b710
// `dynamic initializer for 'hclBoneSpaceSkinPNOperatorClass''   hclbonespaceskinpnoperatorreflection.cpp:62
namespace f4m_142b0b720 {
extern unsigned char hclBoneSpaceSkinPNOperatorClass_Members[];
extern unsigned char hclBoneSpaceSkinOperatorClass[];
extern unsigned char hclBoneSpaceSkinPNOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceSkinPNOperatorClass()
{
    hkClass_ctor(hclBoneSpaceSkinPNOperatorClass_f, "hclBoneSpaceSkinPNOperator", hclBoneSpaceSkinOperatorClass, 176, 0, 0, 0, 0, hclBoneSpaceSkinPNOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b720

// @f4 0x142b0b780
// `dynamic initializer for 'hclBoneSpaceSkinPNOperatorTypeInfo''   hclbonespaceskinpnoperatorreflection.cpp:104
namespace f4m_142b0b790 {
extern const void* hclBoneSpaceSkinPNOperatorTypeInfo_f;
extern const void* DAT_146571288;
extern void (*DAT_146571290)();
extern void (*DAT_146571298)();
extern void* DAT_1465712a0;
extern unsigned __int64 DAT_1465712a8;
extern char DAT_142e86240[];
extern char DAT_142e86260[];
void* getVtablehclBoneSpaceSkinPNOperator();
void finishLoadedObjecthclBoneSpaceSkinPNOperator();
void cleanupLoadedObjecthclBoneSpaceSkinPNOperator_f();

void init_hclBoneSpaceSkinPNOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceSkinPNOperator();
	hclBoneSpaceSkinPNOperatorTypeInfo_f = DAT_142e86240;
	DAT_146571288 = DAT_142e86260;
	DAT_146571290 = finishLoadedObjecthclBoneSpaceSkinPNOperator;
	DAT_146571298 = cleanupLoadedObjecthclBoneSpaceSkinPNOperator_f;
	DAT_1465712a0 = pResult;
	DAT_1465712a8 = 0xb0;
}
}   // namespace f4m_142b0b790
