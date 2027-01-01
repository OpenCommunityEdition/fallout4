#include "f4_common.h"
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141df5e70
// cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator   hclbonespacemeshmeshdeformpnoperatorreflection.cpp:78
namespace f4m_141df5e80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df5e80

// @f4 0x141df5ff0
// hclBoneSpaceMeshMeshDeformOperator::hclBoneSpaceMeshMeshDeformOperator   hclbonespacemeshmeshdeformoperator.h:102
namespace f4m_141df6000 {
// The default constructor of hclBoneSpaceMeshMeshDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (0).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df6000 {
    NameString_141df6000() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df6000   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformOperator();
    virtual ~hclBoneSpaceMeshMeshDeformOperator();
};

hclBoneSpaceMeshMeshDeformOperator::hclBoneSpaceMeshMeshDeformOperator()
{
    type = 0;
}
}   // namespace f4m_141df6000

// @f4 0x141df6030
// hclBoneSpaceMeshMeshDeformPNOperator::hclBoneSpaceMeshMeshDeformPNOperator   hclbonespacemeshmeshdeformpnoperator.h:65
namespace f4m_141df6040 {
// The default constructor of hclBoneSpaceMeshMeshDeformPNOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (27).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df6040 {
    NameString_141df6040() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df6040   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNOperator();
};

hclBoneSpaceMeshMeshDeformPNOperator::hclBoneSpaceMeshMeshDeformPNOperator()
{
    type = 27;
}
}   // namespace f4m_141df6040

// @f4 0x141df6310
// hclBoneSpaceDeformer::~hclBoneSpaceDeformer
namespace f4m_141df6320 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;extern void* DAT_142c4a7c0[];struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};struct Part{void* data;void hkStringPtr_dtor();};struct Object{Array a,b,c,d,e;void hclBoneSpaceDeformer_dtor();};void Object::hclBoneSpaceDeformer_dtor(){e.Clear(1);d.Clear(64);c.Clear(48);b.Clear(48);a.Clear(48);}
}   // namespace f4m_141df6320

// @f4 0x141df64f0
// hclBoneSpaceMeshMeshDeformOperator::`scalar deleting destructor'
namespace f4m_141df6500 {
void hclBoneSpaceMeshMeshDeformOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 152 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df6500

// @f4 0x141df6550
// hclBoneSpaceMeshMeshDeformPNOperator::`scalar deleting destructor'
namespace f4m_141df6560 {
void hclBoneSpaceMeshMeshDeformPNOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPNOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPNOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformPNOperator_dtor(object);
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
}   // namespace f4m_141df6560

// @f4 0x142b0b3d0
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNOperatorClass''   hclbonespacemeshmeshdeformpnoperatorreflection.cpp:62
namespace f4m_142b0b3e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclBoneSpaceMeshMeshDeformPNOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPNOperatorClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclBoneSpaceMeshMeshDeformPNOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPNOperatorClass_f, "hclBoneSpaceMeshMeshDeformPNOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 0xb8,
                  0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPNOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b3e0

// @f4 0x142b0b440
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo''   hclbonespacemeshmeshdeformpnoperatorreflection.cpp:104
namespace f4m_142b0b450 {
extern const void* hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_f;
extern const void* DAT_146571088;
extern void (*DAT_146571090)();
extern void (*DAT_146571098)();
extern void* DAT_1465710a0;
extern unsigned __int64 DAT_1465710a8;
extern char DAT_142e85d10[];
extern char DAT_142e85d38[];
void* getVtablehclBoneSpaceMeshMeshDeformPNOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator_f();

void init_hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPNOperator();
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_f = DAT_142e85d10;
	DAT_146571088 = DAT_142e85d38;
	DAT_146571090 = finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator;
	DAT_146571098 = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator_f;
	DAT_1465710a0 = pResult;
	DAT_1465710a8 = 0xb8;
}
}   // namespace f4m_142b0b450
