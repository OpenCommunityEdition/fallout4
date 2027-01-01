#include "f4_common.h"
#include <limits.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141df6f80
// cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator   hclbonespacemeshmeshdeformpntoperatorreflection.cpp:78
namespace f4m_141df6f90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df6f90

// @f4 0x141df7020
// hclBoneSpaceMeshMeshDeformPNTOperator::hclBoneSpaceMeshMeshDeformPNTOperator   hclbonespacemeshmeshdeformpntoperator.h:66
namespace f4m_141df7030 {
// The default constructor of hclBoneSpaceMeshMeshDeformPNTOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (28).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df7030 {
    NameString_141df7030() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df7030   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNTOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNTOperator();
};

hclBoneSpaceMeshMeshDeformPNTOperator::hclBoneSpaceMeshMeshDeformPNTOperator()
{
    type = 28;
}
}   // namespace f4m_141df7030

// @f4 0x141df71a0
// hclBoneSpaceMeshMeshDeformPNTOperator::`scalar deleting destructor'
namespace f4m_141df71b0 {
void hclBoneSpaceMeshMeshDeformPNTOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPNTOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPNTOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformPNTOperator_dtor(object);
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
}   // namespace f4m_141df71b0

// @f4 0x142b0b570
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNTOperatorClass''   hclbonespacemeshmeshdeformpntoperatorreflection.cpp:62
namespace f4m_142b0b580 {
extern const char hclBoneSpaceMeshMeshDeformPNTOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPNTOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceMeshMeshDeformPNTOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPNTOperatorClass_f, "hclBoneSpaceMeshMeshDeformPNTOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 184, 0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPNTOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b580

// @f4 0x142b0b5e0
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo''   hclbonespacemeshmeshdeformpntoperatorreflection.cpp:104
namespace f4m_142b0b5f0 {
extern const void* hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_f;
extern const void* DAT_146571188;
extern void (*DAT_146571190)();
extern void (*DAT_146571198)();
extern void* DAT_1465711a0;
extern unsigned __int64 DAT_1465711a8;
extern char DAT_142e85f90[];
extern char DAT_142e85fb8[];
void* getVtablehclBoneSpaceMeshMeshDeformPNTOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator_f();

void init_hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPNTOperator();
	hclBoneSpaceMeshMeshDeformPNTOperatorTypeInfo_f = DAT_142e85f90;
	DAT_146571188 = DAT_142e85fb8;
	DAT_146571190 = finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator;
	DAT_146571198 = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator_f;
	DAT_1465711a0 = pResult;
	DAT_1465711a8 = 0xb8;
}
}   // namespace f4m_142b0b5f0
