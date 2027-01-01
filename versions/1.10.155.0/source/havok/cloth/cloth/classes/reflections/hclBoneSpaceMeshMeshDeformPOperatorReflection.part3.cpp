#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df7400
// cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator   hclbonespacemeshmeshdeformpoperatorreflection.cpp:78
namespace f4m_141df7410 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df7410

// @f4 0x141df74a0
// hclBoneSpaceMeshMeshDeformPOperator::hclBoneSpaceMeshMeshDeformPOperator   hclbonespacemeshmeshdeformpoperator.h:65
namespace f4m_141df74b0 {
// The default constructor of hclBoneSpaceMeshMeshDeformPOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (26).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df74b0 {
    NameString_141df74b0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df74b0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPOperator();
};

hclBoneSpaceMeshMeshDeformPOperator::hclBoneSpaceMeshMeshDeformPOperator()
{
    type = 26;
}
}   // namespace f4m_141df74b0

// @f4 0x141df7620
// hclBoneSpaceMeshMeshDeformPOperator::`scalar deleting destructor'
namespace f4m_141df7630 {
void hclBoneSpaceMeshMeshDeformPOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformPOperator_dtor(object);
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
}   // namespace f4m_141df7630

// @f4 0x142b0b640
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPOperatorClass''   hclbonespacemeshmeshdeformpoperatorreflection.cpp:62
namespace f4m_142b0b650 {
extern const char hclBoneSpaceMeshMeshDeformPOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceMeshMeshDeformPOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPOperatorClass_f, "hclBoneSpaceMeshMeshDeformPOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 184, 0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b650

// @f4 0x142b0b6b0
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPOperatorTypeInfo''   hclbonespacemeshmeshdeformpoperatorreflection.cpp:104
namespace f4m_142b0b6c0 {
extern const void* hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_f;
extern const void* DAT_146571208;
extern void (*DAT_146571210)();
extern void (*DAT_146571218)();
extern void* DAT_146571220;
extern unsigned __int64 DAT_146571228;
extern char DAT_142e860c0[];
extern char DAT_142e860e8[];
void* getVtablehclBoneSpaceMeshMeshDeformPOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator_f();

void init_hclBoneSpaceMeshMeshDeformPOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPOperator();
	hclBoneSpaceMeshMeshDeformPOperatorTypeInfo_f = DAT_142e860c0;
	DAT_146571208 = DAT_142e860e8;
	DAT_146571210 = finishLoadedObjecthclBoneSpaceMeshMeshDeformPOperator;
	DAT_146571218 = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPOperator_f;
	DAT_146571220 = pResult;
	DAT_146571228 = 0xb8;
}
}   // namespace f4m_142b0b6c0
