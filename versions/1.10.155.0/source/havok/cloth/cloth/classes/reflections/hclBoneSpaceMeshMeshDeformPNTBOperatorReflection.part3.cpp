#include "f4_common.h"
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141df6ac0
// finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator   hclbonespacemeshmeshdeformpntboperatorreflection.cpp:72
namespace f4m_141df6ad0 {
extern const void* const DAT_142e858f8[];
extern const void* const DAT_142e85de8[];

struct OperatorSettings;
OperatorSettings* hkStringPtr_ctor(OperatorSettings* settings);

struct ClothOperator
{
    const void* const* dispatch;
    uint64_t referenceState;

    struct
    {
        uint64_t bindingState;
        uint32_t vertexFormat;
    } settings;
};

void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator_f(ClothOperator* storage)
{
    if (storage)
    {
        storage->dispatch = DAT_142e858f8;
        hkStringPtr_ctor(reinterpret_cast<OperatorSettings*>(&storage->settings));
        storage->dispatch = DAT_142e85de8;
        storage->settings.vertexFormat = 0x1d;
    }
}
}   // namespace f4m_141df6ad0

// @f4 0x141df6b00
// cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator   hclbonespacemeshmeshdeformpntboperatorreflection.cpp:78
namespace f4m_141df6b10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df6b10

// @f4 0x141df6ba0
// hclBoneSpaceMeshMeshDeformPNTBOperator::hclBoneSpaceMeshMeshDeformPNTBOperator   hclbonespacemeshmeshdeformpntboperator.h:65
namespace f4m_141df6bb0 {
// The default constructor of hclBoneSpaceMeshMeshDeformPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (29).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df6bb0 {
    NameString_141df6bb0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df6bb0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNTBOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNTBOperator();
};

hclBoneSpaceMeshMeshDeformPNTBOperator::hclBoneSpaceMeshMeshDeformPNTBOperator()
{
    type = 29;
}
}   // namespace f4m_141df6bb0

// @f4 0x141df6d20
// hclBoneSpaceMeshMeshDeformPNTBOperator::`scalar deleting destructor'
namespace f4m_141df6d30 {
void hclBoneSpaceMeshMeshDeformPNTBOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPNTBOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPNTBOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformPNTBOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 184 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df6d30

// @f4 0x142b0b4a0
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNTBOperatorClass''   hclbonespacemeshmeshdeformpntboperatorreflection.cpp:62
namespace f4m_142b0b4b0 {
extern const char hclBoneSpaceMeshMeshDeformPNTBOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPNTBOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceMeshMeshDeformPNTBOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPNTBOperatorClass_f, "hclBoneSpaceMeshMeshDeformPNTBOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 184, 0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b4b0

// @f4 0x142b0b510
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo''   hclbonespacemeshmeshdeformpntboperatorreflection.cpp:104
namespace f4m_142b0b520 {
extern const void* hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_f;
extern const void* DAT_146571108;
extern void (*DAT_146571110)();
extern void (*DAT_146571118)();
extern void* DAT_146571120;
extern unsigned __int64 DAT_146571128;
extern char DAT_142e85e50[];
extern char DAT_142e85e78[];
void* getVtablehclBoneSpaceMeshMeshDeformPNTBOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator_f();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator_f();

void init_hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPNTBOperator();
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_f = DAT_142e85e50;
	DAT_146571108 = DAT_142e85e78;
	DAT_146571110 = finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator_f;
	DAT_146571118 = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator_f;
	DAT_146571120 = pResult;
	DAT_146571128 = 0xb8;
}
}   // namespace f4m_142b0b520
