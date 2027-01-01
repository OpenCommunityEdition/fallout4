#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x141bd7410
// NiTriStrips::CreateClone   nitristrips.cpp:116
namespace f4m_141bd7420 {
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

extern __declspec(thread) uint32_t etMemContextS;

struct ScopedContext_141bd7420
{
    explicit ScopedContext_141bd7420(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedContext_141bd7420() throw() { etMemContextS = saved; }
    uint32_t saved;
};

class NiTriShape_Base_FUN_141bc9be0
{
public:
    NiTriShape_Base_FUN_141bc9be0() throw();
    virtual void Slot0() throw();
    char pad08[0x150 - 8];
};

class NiTriStrips;
void NiTriBasedGeom_CopyMembers(NiTriStrips* self, NiTriStrips* clone, void* process) throw();

class NiTriStrips : public NiTriShape_Base_FUN_141bc9be0
{
public:
    NiTriStrips() throw() {}
    virtual void Slot1() throw();
    virtual void Slot2() throw();
    virtual void Slot3() throw();
    virtual void Slot4() throw();
    virtual void Slot5() throw();
    virtual void Slot6() throw();
    virtual void Slot7() throw();
    virtual void Slot8() throw();
    virtual void Slot9() throw();
    virtual void Slot10() throw();
    virtual void Slot11() throw();
    virtual void Slot12() throw();
    virtual void Slot13() throw();
    virtual void Slot14() throw();
    virtual void Slot15() throw();
    virtual void Slot16() throw();
    virtual void Slot17() throw();
    virtual void Slot18() throw();
    virtual void Slot19() throw();
    virtual void Slot20() throw();
    virtual void Slot21() throw();
    virtual void Slot22() throw();
    virtual void Slot23() throw();
    virtual void Slot24() throw();
    virtual void Slot25() throw();

    NiTriStrips* NiTriStrips_CreateClone(void* process);

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0x10, true);
    }
};

NiTriStrips* NiTriStrips::NiTriStrips_CreateClone(void* process)
{
    ScopedContext_141bd7420 scope(0x3b);
    NiTriStrips* clone = new NiTriStrips();
    NiTriBasedGeom_CopyMembers(this, clone, process);
    return clone;
}
}   // namespace f4m_141bd7420

// @f4 0x141bd74f0
// NiTriStrips::LoadBinary   nitristrips.cpp:133
namespace f4m_141bd7500 {
// src: PC_PDB_2019 0x141bd7500
class NiStream;

// src: PC_PDB_2019 0x141bc9b00
class NiTriBasedGeom
{
public:
    virtual void LoadBinary(NiStream& kStream);
};

class NiTriStrips : public NiTriBasedGeom
{
public:
    virtual void LoadBinary(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141bd7500
void NiTriStrips::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeom::LoadBinary(kStream);
}
}   // namespace f4m_141bd7500

// @f4 0x141bd7500
// NiTriStrips::LinkObject   nitristrips.cpp:138
namespace f4m_141bd7510 {
void NiTriBasedGeom_LinkObject();

void NiTriStrips_LinkObject(void)
{
    NiTriBasedGeom_LinkObject();
    return;
}
}   // namespace f4m_141bd7510

// @f4 0x141bd7510
// NiTriStrips::RegisterStreamables   nitristrips.cpp:143
namespace f4m_141bd7520 {
void NiTriBasedGeom_RegisterStreamables();

void NiTriStrips_RegisterStreamables(void)
{
    NiTriBasedGeom_RegisterStreamables();
    return;
}
}   // namespace f4m_141bd7520

// @f4 0x141bd7520
// NiTriStrips::SaveBinary   nitristrips.cpp:148
namespace f4m_141bd7530 {
void NiTriBasedGeom_SaveBinary();

void NiTriStrips_SaveBinary(void)
{
    NiTriBasedGeom_SaveBinary();
    return;
}
}   // namespace f4m_141bd7530

// @f4 0x141bd7530
// NiTriStrips::IsEqual   nitristrips.cpp:153
namespace f4m_141bd7540 {
void NiTriBasedGeom_IsEqual();

void NiTriStrips_IsEqual(void)
{
    NiTriBasedGeom_IsEqual();
    return;
}
}   // namespace f4m_141bd7540

// @f4 0x141bd7540
// NiTriStrips::CreateObject   nitristrips.cpp:129
namespace f4m_141bd7550 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The object's base part; its constructor is the shared one.  src: reasoned name
struct ObjectBase141bc9be0 {
    void** vtable;
    char unknown008[0x148];
};

void NiTriBasedGeom_ctor(ObjectBase141bc9be0* base) throw();

// src: RTTI NiTriStrips
extern void* DAT_142e1b088[];

// src: RTTI NiTriStrips
struct NiTriStrips : ObjectBase141bc9be0 {
    NiTriStrips()
    {
        NiTriBasedGeom_ctor(this);
        vtable = DAT_142e1b088;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a NiTriStrips (16-byte aligned) with the thread context set to 0x3b.
NiTriStrips* NiTriStrips_CreateObject()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiTriStrips), 0x10, true);
    if (memory)
        return new (memory) NiTriStrips();
    return nullptr;
}
}   // namespace f4m_141bd7550

// @f4 0x141bd75f0
// NiTriStrips::NiTriStrips   nitristrips.cpp:33
namespace f4m_141bd7600 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e1b088[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* Allocate(void*, int, int, int);
void* NiTriStripsData_ctor(void*, uint16_t, Ptr, Ptr, Ptr, Ptr, uint32_t, uint16_t, uint16_t, void*, void*);
void NiTriBasedGeom_ctor_2(void*, void*) throw();

void* NiTriStrips_ctor(void* self, uint16_t usVertices, Ptr pkVertex, Ptr pkNormal, Ptr pkColor, Ptr pkTexture, uint32_t eNBTMethod, uint16_t usTriangles, uint16_t usStrips, void* pusStripLengths, void* pusStripLists)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0xa0, 0, false);
    NiTriBasedGeom_ctor_2(self, data ? NiTriStripsData_ctor(data, usVertices, pkVertex, pkNormal, pkColor, pkTexture, eNBTMethod, usTriangles, usStrips, pusStripLengths, pusStripLists) : data);
    ((void**)self)[0] = DAT_142e1b088;
    return self;
}
}   // namespace f4m_141bd7600

// @f4 0x141bd76f0
// NiTriStrips::NiTriStrips   nitristrips.cpp:43
namespace f4m_141bd7700 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e1b088[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* NiTriStripsData_ctor_2(void*, uint16_t, Ptr, Ptr, Ptr, uint16_t, uint16_t, void*, void*);
void NiTriBasedGeom_ctor_2(void*, void*) throw();

void* NiTriStrips_ctor_2(void* self, uint16_t usVertices, Ptr pkVertex, Ptr pkColor, Ptr pkTexture, uint16_t usTriangles, uint16_t usStrips, void* pusStripLengths, void* pusStripLists)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0xa0, 0, false);
    if (data)
    {
        data = NiTriStripsData_ctor_2(data, usVertices, pkVertex, pkColor, pkTexture, usTriangles, usStrips, pusStripLengths, pusStripLists);
    }
    NiTriBasedGeom_ctor_2(self, data);
    ((void**)self)[0] = DAT_142e1b088;
    return self;
}
}   // namespace f4m_141bd7700

// @f4 0x141bd77d0
// NiTriStrips::NiTriStrips   nitristrips.cpp:54
namespace f4m_141bd77e0 {
struct ConstructedObject;

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const char DAT_142e1b088;  // vtable of NiTriStrips (src: RTTI)

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct StripData_141bd77e0;

struct Handle_141bd77e0 {
    uint64_t value;
};
StripData_141bd77e0* NiTriStripsData_ctor_3(StripData_141bd77e0* data, uint16_t count, Handle_141bd77e0 arg2, Handle_141bd77e0 arg3,
                                   uint64_t arg4, uint32_t arg5, uint16_t arg6, uint16_t arg7,
                                   uint64_t arg8, uint64_t arg9);

struct ConstructedObject_141bd77e0 {
    const void* vtable;
};
void NiTriBasedGeom_ctor_2(ConstructedObject*);

ConstructedObject_141bd77e0* NiTriStrips_ctor_3(ConstructedObject_141bd77e0* self, uint16_t count, Handle_141bd77e0 arg2, Handle_141bd77e0 arg3,
                                      uint64_t arg4, uint32_t arg5, uint16_t arg6, uint16_t arg7,
                                      uint64_t arg8, uint64_t arg9)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    StripData_141bd77e0* data = (StripData_141bd77e0*)MemoryManager_Allocate(&DAT_1438cc980, 0xa0, 0, false);
    if (data)
        data = NiTriStripsData_ctor_3(data, count, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    ((void (*)(ConstructedObject_141bd77e0*, StripData_141bd77e0*))NiTriBasedGeom_ctor_2)(self, data);
    self->vtable = (decltype(self->vtable))&DAT_142e1b088;
    return self;
}
}   // namespace f4m_141bd77e0

// @f4 0x141bd78b0
// NiTriStrips::NiTriStrips   nitristrips.cpp:63
namespace f4m_141bd78c0 {
struct NiGeometryData_TptrAllocation_NiPoint3 { // src: reasoned
    void* ptr;
};

struct NiGeometryData_TptrAllocation_NiPoint2 { // src: reasoned
    void* ptr;
};

extern const unsigned char DAT_142e1b088[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void* MemoryManager_UpdateInitState(void* cbuffer, void* pInitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, unsigned int size, unsigned __int64 alignment, int unknown); // MemoryManager::Allocate // src: PDB 1.10.155
void* NiTriStripsData_ctor_4( // NiTriStripsData::NiTriStripsData // src: PDB 1.10.155
    void* pData,
    unsigned short usVertices,
    NiGeometryData_TptrAllocation_NiPoint3 pkVertex,
    NiGeometryData_TptrAllocation_NiPoint2 pkTexture,
    unsigned short usTriangles,
    unsigned short usStrips,
    unsigned short* pusStripLengths,
    unsigned short* pusStripLists);
void* NiTriBasedGeom_ctor_2(void* pThis, void* pData); // NiTriBasedGeom::NiTriBasedGeom // src: PDB 1.10.155

// NiTriBasedGeom // src: PDB 1.10.155
struct NiTriBasedGeom {
    void** __vftable; // 0x00
};

// NiTriStrips // src: PDB 1.10.155
struct NiTriStrips : NiTriBasedGeom {
    NiTriStrips* NiTriStrips_ctor_4(
        unsigned short usVertices,
        NiGeometryData_TptrAllocation_NiPoint3 pkVertex,
        NiGeometryData_TptrAllocation_NiPoint2 pkTexture,
        unsigned short usTriangles,
        unsigned short usStrips,
        unsigned short* pusStripLengths,
        unsigned short* pusStripLists);
};

// NiTriStrips constructor // src: PDB 1.10.155
NiTriStrips* NiTriStrips::NiTriStrips_ctor_4(
    unsigned short usVertices,
    NiGeometryData_TptrAllocation_NiPoint3 pkVertex,
    NiGeometryData_TptrAllocation_NiPoint2 pkTexture,
    unsigned short usTriangles,
    unsigned short usStrips,
    unsigned short* pusStripLengths,
    unsigned short* pusStripLists)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((void*)&DAT_1438cc980, (void*)&DAT_1438cce00);
    }
    void* pData = MemoryManager_Allocate((void*)&DAT_1438cc980, 0xa0, 0, 0);
    if (pData != nullptr) {
        pData = NiTriStripsData_ctor_4(
            pData,
            usVertices,
            pkVertex,
            pkTexture,
            usTriangles,
            usStrips,
            pusStripLengths,
            pusStripLists);
    }
    NiTriBasedGeom_ctor_2(this, pData);
    this->__vftable = (void**)&DAT_142e1b088;
    return this;
}
}   // namespace f4m_141bd78c0

// @f4 0x141bd7970
// NiTriStrips::NiTriStrips   nitristrips.cpp:74
namespace f4m_141bd7980 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Handle_141bd7980 { void* p; };

class NiTriStripsData_FUN_141bd6c40
{
public:
    NiTriStripsData_FUN_141bd6c40(uint16_t verts, Handle_141bd7980 a, Handle_141bd7980 b, void* c, uint32_t e,
                                  uint16_t f, uint16_t g, void* h, void* i) throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    static void operator delete(void* memory);

    char pad[0xa0];
};

class NiTriBasedGeom_FUN_141bc9bb0
{
public:
    NiTriBasedGeom_FUN_141bc9bb0(NiTriStripsData_FUN_141bd6c40* data) throw();
    virtual ~NiTriBasedGeom_FUN_141bc9bb0();
};

// src: RTTI (class name)
class NiTriStrips : public NiTriBasedGeom_FUN_141bc9bb0
{
public:
    NiTriStrips(uint16_t verts, Handle_141bd7980 a, Handle_141bd7980 b, void* c, uint32_t e,
                uint16_t f, uint16_t g, void* h, void* i);
    virtual ~NiTriStrips();
};

NiTriStrips::NiTriStrips(uint16_t verts, Handle_141bd7980 a, Handle_141bd7980 b, void* c, uint32_t e,
                         uint16_t f, uint16_t g, void* h, void* i)
    : NiTriBasedGeom_FUN_141bc9bb0(new NiTriStripsData_FUN_141bd6c40(verts, a, b, c, e, f, g, h, i))
{
}
}   // namespace f4m_141bd7980

// @f4 0x141bd7b10
// NiTriStrips::NiTriStrips   nitristrips.cpp:91
namespace f4m_141bd7b20 {
extern const unsigned char DAT_142e1b088[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager::UpdateInitState(&buffer, &initFence)
void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* initFence);
// MemoryManager::Allocate(&buffer, size, alignment, zeroFill)
void* MemoryManager_Allocate(unsigned char* buffer, unsigned size, unsigned alignment, unsigned zeroFill);

// src: PDB 1.10.155
struct NiPoint3;

// src: PDB 1.10.155
struct NiGeometryData
{
    template <class T>
    struct TPtrAllocation
    {
        T* Ptr;
    };
};

// NiTriStripsData::NiTriStripsData
void* NiTriStripsData_ctor_5(void* data, unsigned short usVertices,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, int eNBTMethod,
                    unsigned short usTriangles, unsigned short usStrips,
                    unsigned short* pusStripLengths, unsigned short* pusStripLists);
// NiTriBasedGeom::NiTriBasedGeom
void NiTriBasedGeom_ctor_2(void* geom, void* data);

// src: PDB 1.10.155
class NiTriStrips
{
public:
    // src: PDB 1.10.155
    NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, int eNBTMethod,
                unsigned short usTriangles, unsigned short usStrips,
                unsigned short* pusStripLengths, unsigned short* pusStripLists);

    const void* vftable; // 0x00
};

NiTriStrips::NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                         NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, int eNBTMethod,
                         unsigned short usTriangles, unsigned short usStrips,
                         unsigned short* pusStripLengths, unsigned short* pusStripLists)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* data = MemoryManager_Allocate(DAT_1438cc980, 0xA0, 0, 0);
    if (data != nullptr)
        data = NiTriStripsData_ctor_5(data, usVertices, pkVertex, pkNormal, eNBTMethod, usTriangles, usStrips,
                             pusStripLengths, pusStripLists);

    NiTriBasedGeom_ctor_2(this, data);
    vftable = DAT_142e1b088;
}
}   // namespace f4m_141bd7b20

// @f4 0x141bd7be0
// NiTriStrips::NiTriStrips   nitristrips.cpp:99
namespace f4m_141bd7bf0 {
struct Ptr {
    void* p;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e1b088[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* NiTriStripsData_ctor_6(void*, uint16_t, Ptr, uint16_t, uint16_t, void*, void*);
void NiTriBasedGeom_ctor_2(void*, void*) throw();

void* NiTriStrips_ctor_5(void* self, uint16_t usVertices, Ptr pkVertex, uint16_t usTriangles, uint16_t usStrips, void* pusStripLengths, void* pusStripLists)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0xa0, 0, false);
    if (data)
    {
        data = NiTriStripsData_ctor_6(data, usVertices, pkVertex, usTriangles, usStrips, pusStripLengths, pusStripLists);
    }
    NiTriBasedGeom_ctor_2(self, data);
    ((void**)self)[0] = DAT_142e1b088;
    return self;
}
}   // namespace f4m_141bd7bf0

// @f4 0x141bd7ca0
// NiTriStrips::NiTriStrips   nitristrips.cpp:104
namespace f4m_141bd7cb0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void NiTriBasedGeom_ctor_2(ConstructedObject* object);

extern const char DAT_142e1b088;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NiTriStrips_ctor_6(ConstructedObject* object)
{
    NiTriBasedGeom_ctor_2(object);
    object->vtable = &DAT_142e1b088;
    return object;
}
}   // namespace f4m_141bd7cb0

// @f4 0x141bd7cd0
// NiTriStrips::NiTriStrips   nitristrips.cpp:108
namespace f4m_141bd7ce0 {
struct DispatchObject141bd7ce0 { const void* dispatch; };
extern const char DAT_142e1b088[];
void NiTriBasedGeom_ctor(DispatchObject141bd7ce0* self);

DispatchObject141bd7ce0* NiTriStrips_ctor_7(DispatchObject141bd7ce0* self)
{
    NiTriBasedGeom_ctor(self);
    self->dispatch = DAT_142e1b088;
    return self;
}
}   // namespace f4m_141bd7ce0

// @f4 0x141bd7d20
// NiTriStrips::`scalar deleting destructor'
namespace f4m_141bd7d30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiTriBasedGeom_dtor(void*, int);

void* NiTriStrips_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiTriBasedGeom_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bd7d30

// @f4 0x141bd7d80
// NiTriStrips::GetRTTI   nitristrips.h:28
namespace f4m_141bd7d90 {
struct NiRTTI;
extern const NiRTTI NiTriStrips_ms_RTTI;

class NiTriStrips {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriStrips::GetRTTI() const
{
    return &NiTriStrips_ms_RTTI;
}
}   // namespace f4m_141bd7d90

// @f4 0x141bd7d90
// NiTriStrips::IsTriStrips   nitristrips.h:82
namespace f4m_141bd7da0 {
class NiTriStrips;

NiTriStrips* NiTriStrips_IsTriStrips(NiTriStrips* self)
{
    return self;
}
}   // namespace f4m_141bd7da0

// @f4 0x142af01a0
// `dynamic initializer for 'NiTriStrips::ms_RTTI''   nitristrips.cpp:22
namespace f4m_142af01b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriStrips_ms_RTTI;
extern TypeInfo NiTriBasedGeom_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriStrips type by name.  src: STRING "NiTriStrips"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTriStrips_ms_RTTI, "NiTriStrips", &NiTriBasedGeom_ms_RTTI);
}
}   // namespace f4m_142af01b0
