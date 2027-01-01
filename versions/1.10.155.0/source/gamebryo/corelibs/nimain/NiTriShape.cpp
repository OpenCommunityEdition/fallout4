#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bc9c90
// NiTriShape::CreateClone   nitrishape.cpp:116
namespace f4m_141bc9ca0 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase141bc9be0 {
    void** vtable;
    char unknown008[0x148];
};

void NiTriBasedGeom_ctor(ObjectBase141bc9be0* base) throw();

// src: RTTI NiTriShape
extern void* DAT_142e18c08[];

// src: RTTI NiTriShape
struct NiTriShape : ObjectBase141bc9be0 {
    NiTriShape()
    {
        NiTriBasedGeom_ctor(this);
        vtable = DAT_142e18c08;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// src: reasoned name
struct ObjectStream;
void NiTriBasedGeom_CopyMembers(ObjectStream* stream, NiTriShape* object, void* arg) throw();

// Creates a NiTriShape with the thread context set to 0x3b and loads it from the stream.
NiTriShape* NiTriShape_CreateClone(ObjectStream* stream, void* arg)
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiTriShape), 0x10, true);
    NiTriShape* object = memory ? new (memory) NiTriShape() : nullptr;
    NiTriBasedGeom_CopyMembers(stream, object, arg);
    return object;
}
}   // namespace f4m_141bc9ca0

// @f4 0x141bc9d60
// NiTriShape::CopyMembers   nitrishape.cpp:120
namespace f4m_141bc9d70 {
void NiTriBasedGeom_CopyMembers();

void NiTriShape_CopyMembers(void)
{
    NiTriBasedGeom_CopyMembers();
    return;
}
}   // namespace f4m_141bc9d70

// @f4 0x141bc9d70
// NiTriShape::LoadBinary   nitrishape.cpp:141
namespace f4m_141bc9d80 {
void NiTriBasedGeom_LoadBinary();

void NiTriShape_LoadBinary(void)
{
    NiTriBasedGeom_LoadBinary();
    return;
}
}   // namespace f4m_141bc9d80

// @f4 0x141bc9d80
// NiTriShape::LinkObject   nitrishape.cpp:146
namespace f4m_141bc9d90 {
void NiTriBasedGeom_LinkObject();

void NiTriShape_LinkObject(void)
{
    NiTriBasedGeom_LinkObject();
    return;
}
}   // namespace f4m_141bc9d90

// @f4 0x141bc9d90
// NiTriShape::RegisterStreamables   nitrishape.cpp:151
namespace f4m_141bc9da0 {
void NiTriBasedGeom_RegisterStreamables();

void NiTriShape_RegisterStreamables(void)
{
    NiTriBasedGeom_RegisterStreamables();
    return;
}
}   // namespace f4m_141bc9da0

// @f4 0x141bc9da0
// NiTriShape::SaveBinary   nitrishape.cpp:156
namespace f4m_141bc9db0 {
void NiTriBasedGeom_SaveBinary();

void NiTriShape_SaveBinary(void)
{
    NiTriBasedGeom_SaveBinary();
    return;
}
}   // namespace f4m_141bc9db0

// @f4 0x141bc9db0
// NiTriShape::IsEqual   nitrishape.cpp:161
namespace f4m_141bc9dc0 {
void NiTriBasedGeom_IsEqual();

void NiTriShape_IsEqual(void)
{
    NiTriBasedGeom_IsEqual();
    return;
}
}   // namespace f4m_141bc9dc0

// @f4 0x141bc9dc0
// NiTriShape::CreateObject   nitrishape.cpp:138
namespace f4m_141bc9dd0 {
struct NiTriShape {
    void* vtable;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142e18c08[];
extern __declspec(thread) int etMemContextS;
void NiTriBasedGeom_ctor(void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, size_t, uint32_t, bool) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void* NiTriShape_CreateObject()
{
    ContextGuard guard(0x3b);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    NiTriShape* obj = (NiTriShape*)MemoryManager_Allocate(DAT_1438cc980, 0x150, 0x10, true);
    if (obj)
    {
        NiTriBasedGeom_ctor(obj);
        ((void**)obj)[0] = (void*)DAT_142e18c08;
        return obj;
    }
    return obj;
}
}   // namespace f4m_141bc9dd0

// @f4 0x141bc9e70
// NiTriShape::NiTriShape   nitrishape.cpp:32
namespace f4m_141bc9e80 {
struct Ptr {
    void* p;
};

extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern int8_t DAT_142e18c08[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* NiTriShapeData_ctor(void*, uint16_t, Ptr, Ptr, Ptr, Ptr, uint32_t, int32_t, void*);
void NiTriBasedGeom_ctor_2(void*, void*) throw();

void* NiTriShape_ctor(void* self, uint16_t usVertices, Ptr pkVertex, Ptr pkNormal, Ptr pkColor, Ptr pkTexture, uint32_t eNBTMethod, uint16_t usTriangles, void* pusTriList)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0x90, 0, false);
    if (0 != data)
    {
        data = NiTriShapeData_ctor(data, usVertices, pkVertex, pkNormal, pkColor, pkTexture, eNBTMethod, usTriangles, pusTriList);
    }
    auto t1 = (void**)self;
    NiTriBasedGeom_ctor_2(self, data);
    (t1)[0] = DAT_142e18c08;
    return self;
}
}   // namespace f4m_141bc9e80

// @f4 0x141bc9ff0
// NiTriShape::NiTriShape   nitrishape.cpp:51
namespace f4m_141bca000 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e18c08[];

void* NiTriShapeData_ctor_2(void*, uint16_t, Ptr, Ptr, void*, uint32_t, int, void*);
void NiTriBasedGeom_ctor_2(void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

void* NiTriShape_ctor_2(void* self, uint16_t count, Ptr a, Ptr b, void* c, uint32_t d, uint16_t e, void* f)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0x90, 0, false);
    if (data)
    {
        data = NiTriShapeData_ctor_2(data, count, a, b, c, d, e, f);
    }
    NiTriBasedGeom_ctor_2(self, data);
    ((void**)self)[0] = (void*)DAT_142e18c08;
    return self;
}
}   // namespace f4m_141bca000

// @f4 0x141bca0b0
// NiTriShape::NiTriShape   nitrishape.cpp:60
namespace f4m_141bca0c0 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e18c08[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* NiTriShapeData_ctor_3(void*, uint16_t, Ptr, Ptr, uint32_t, void*);
void NiTriBasedGeom_ctor_2(void*, void*) throw();

void* NiTriShape_ctor_3(void* self, uint16_t usVertices, Ptr pkVertex, Ptr pkTexture, uint16_t usTriangles, void* pusTriList)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0x90, 0, false);
    if (data)
    {
        data = NiTriShapeData_ctor_3(data, usVertices, pkVertex, pkTexture, usTriangles, pusTriList);
    }
    NiTriBasedGeom_ctor_2(self, data);
    ((void**)self)[0] = DAT_142e18c08;
    return self;
}
}   // namespace f4m_141bca0c0

// @f4 0x141bca160
// NiTriShape::NiTriShape   nitrishape.cpp:69
namespace f4m_141bca170 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e18c08[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* NiTriShapeData_ctor_4(void*, uint16_t, Ptr, Ptr, void*, uint32_t, int, void*);
void NiTriBasedGeom_ctor_2(void*, void*) throw();

void* NiTriShape_ctor_4(void* self, uint16_t usVertices, Ptr pkVertex, Ptr pkNormal, void* pkColor, uint32_t eNBTMethod, uint16_t usTriangles, void* pusTriList)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0x90, 0, false);
    if (data)
    {
        data = NiTriShapeData_ctor_4(data, usVertices, pkVertex, pkNormal, pkColor, eNBTMethod, usTriangles, pusTriList);
    }
    NiTriBasedGeom_ctor_2(self, data);
    ((void**)self)[0] = DAT_142e18c08;
    return self;
}
}   // namespace f4m_141bca170

// @f4 0x141bca220
// NiTriShape::NiTriShape   nitrishape.cpp:78
namespace f4m_141bca230 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e18c08[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* NiTriShapeData_ctor_5(void*, uint16_t, Ptr, Ptr, uint32_t, void*);
void NiTriBasedGeom_ctor_2(void*, void*) throw();

void* NiTriShape_ctor_5(void* self, uint16_t usVertices, Ptr pkVertex, Ptr pkColor, uint16_t usTriangles, void* pusTriList)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0x90, 0, false);
    if (data)
    {
        data = NiTriShapeData_ctor_5(data, usVertices, pkVertex, pkColor, usTriangles, pusTriList);
    }
    NiTriBasedGeom_ctor_2(self, data);
    ((void**)self)[0] = DAT_142e18c08;
    return self;
}
}   // namespace f4m_141bca230

// @f4 0x141bca380
// NiTriShape::NiTriShape   nitrishape.cpp:95
namespace f4m_141bca390 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct NiPoint3;

class NiGeometryData {
public:
    template <class T>
    class TConstPtrAllocation {
    public:
        T* pointer;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T> {
    };
};

class NiTriShapeData;
class NiTriBasedGeom {
public:
    const void* vtable;
};
class NiTriShape;

extern "C" NiTriShapeData* NiTriShapeData_ctor_6(void* memory, uint16_t vertexCount,
                                         NiGeometryData::TPtrAllocation<NiPoint3> vertices,
                                         uint16_t triangleCount, uint16_t* triangles);
extern "C" NiTriBasedGeom* NiTriBasedGeom_ctor_2(NiTriShape* shape, NiTriShapeData* data);

extern const void* const DAT_142e18c08[];

class NiTriShape : public NiTriBasedGeom {
public:
    NiTriShape(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
               uint16_t usTriangles, uint16_t* pusTriList);
};

// src: PC_PDB_2019 0x141bca390
NiTriShape::NiTriShape(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       uint16_t usTriangles, uint16_t* pusTriList)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x90, 0, false);
    NiTriShapeData* data = memory ? NiTriShapeData_ctor_6(memory, usVertices, pkVertex, usTriangles, pusTriList) : 0;

    NiTriBasedGeom_ctor_2(this, data);
    vtable = DAT_142e18c08;
}
}   // namespace f4m_141bca390

// @f4 0x141bca430
// NiTriShape::NiTriShape   nitrishape.cpp:100
namespace f4m_141bca440 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e18c08[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiTriShape_ctor_6();
};
// Base class constructor.
void NiTriBasedGeom_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiTriShape_ctor_6()
{
    NiTriBasedGeom_ctor_2(this);
    vftable = DAT_142e18c08;
    return this;
}
}   // namespace f4m_141bca440

// @f4 0x141bca460
// NiTriShape::~NiTriShape   nitrishape.cpp:108
namespace f4m_141bca470 {
struct DispatchObject141bca470 { const void* dispatch; };
extern const char DAT_142e18c08[];
void NiTriBasedGeom_dtor(DispatchObject141bca470* self);

void NiTriShape_dtor(DispatchObject141bca470* self)
{
    self->dispatch = DAT_142e18c08;
    NiTriBasedGeom_dtor(self);
}
}   // namespace f4m_141bca470

// @f4 0x141bca480
// NiTriShape::CopyTo   nitrishape.cpp:131
namespace f4m_141bca490 {
void NiTriBasedGeom_CopyMembers();

void NiTriShape_CopyTo(void)
{
    NiTriBasedGeom_CopyMembers();
    return;
}
}   // namespace f4m_141bca490

// @f4 0x141bca490
// NiTriShape::NiTriShape   nitrishape.cpp:104
namespace f4m_141bca4a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e18c08[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiTriShape_ctor_7();
};
// Base class constructor.
void NiTriBasedGeom_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiTriShape_ctor_7()
{
    NiTriBasedGeom_ctor(this);
    vftable = DAT_142e18c08;
    return this;
}
}   // namespace f4m_141bca4a0

// @f4 0x141bca4d0
// NiTriShape::`scalar deleting destructor'
namespace f4m_141bca4e0 {
extern const void* const DAT_142e18c08[];
void NiTriBasedGeom_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTriShape; REASONED; destroys the object and conditionally releases its storage.
void* DeleteNiTriShape(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e18c08;
    NiTriBasedGeom_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141bca4e0

// @f4 0x141bca530
// NiTriShape::GetRTTI   nitrishape.h:28
namespace f4m_141bca540 {
struct NiRTTI;
extern const NiRTTI NiTriShape_ms_RTTI;

class NiTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriShape::GetRTTI() const
{
    return &NiTriShape_ms_RTTI;
}
}   // namespace f4m_141bca540

// @f4 0x142aefb50
// `dynamic initializer for 'NiTriShape::ms_RTTI''   nitrishape.cpp:22
namespace f4m_142aefb60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriShape_ms_RTTI;
extern TypeInfo NiTriBasedGeom_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriShape type by name.  src: STRING "NiTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTriShape_ms_RTTI, "NiTriShape", &NiTriBasedGeom_ms_RTTI);
}
}   // namespace f4m_142aefb60
