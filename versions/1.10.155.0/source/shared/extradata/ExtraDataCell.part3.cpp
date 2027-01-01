#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <string.h>

// @f4 0x14007f070
// ExtraCell3D::ExtraCell3D   extradatacell.cpp:23
namespace f4m_14007f070 {
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long referenceCount;
};
template<class T> class NiPointer {
public:
    NiPointer(T* object) : object(object)
    {
        if (object)
            _InterlockedIncrement(&object->referenceCount);
    }
    T* object;
};

class ExtraCell3D : public BSExtraData {
public:
    ExtraCell3D(NiRefObject* root);
    NiPointer<NiRefObject> root;
};

// src: RTTI for ExtraCell3D; retains the referenced scene object.
ExtraCell3D::ExtraCell3D(NiRefObject* root) : BSExtraData(2), root(root)
{}
}   // namespace f4m_14007f070

// @f4 0x14007f0a0
// ExtraCell3D::~ExtraCell3D   extradatacell.cpp:28
namespace f4m_14007f0a0 {
extern "C" char DAT_142c51af8[];
extern "C" char DAT_142c4bdf0[];
struct RC { void** vtable; volatile long refs; };
struct S { void* vtbl; char pad[0x10]; RC* field18; };
void* ExtraCell3D_dtor(S* self)
{
    self->vtbl = DAT_142c51af8;
    RC* p = self->field18;
    if (p && _InterlockedDecrement(&p->refs) == 0)
        ((void (*)(RC*))p->vtable[1])(p);
    self->vtbl = DAT_142c4bdf0;
    return self->vtbl;
}
}   // namespace f4m_14007f0a0

// @f4 0x14007f0e0
// ExtraHavok::ExtraHavok   extradatacell.cpp:40
namespace f4m_14007f0e0 {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: modding community (NiRefObject: vtable, then the reference count at +08)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    void IncRefCount() { _InterlockedIncrement(&refCount); }

    volatile long refCount;   // 08
};

// src: RTTI
class bhkWorld : public NiRefObject
{
};

template<class T> class NiPointer
{
public:
    NiPointer(T* object) : object(object) { if (object) object->IncRefCount(); }
    ~NiPointer();

    T* object;
};

// src: RTTI
class ExtraHavok : public BSExtraData
{
public:
    ExtraHavok(bhkWorld* world);
    virtual ~ExtraHavok();

    NiPointer<bhkWorld> world;   // 18
    void* unk20;                    // 20
};

ExtraHavok::ExtraHavok(bhkWorld* world) : BSExtraData(0x1), world(world), unk20(0)
{
}
}   // namespace f4m_14007f0e0

// @f4 0x14007f120
// ExtraHavok::ExtraHavok   extradatacell.cpp:49
namespace f4m_14007f120 {
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long referenceCount;
};
template<class T> class NiPointer {
public:
    NiPointer(T* object) : object(object)
    {
        if (object)
            _InterlockedIncrement(&object->referenceCount);
    }
    T* object;
};

class ExtraHavok : public BSExtraData {
public:
    ExtraHavok(NiRefObject* world);
    void* simulation;
    NiPointer<NiRefObject> world;
};

// src: RTTI for ExtraHavok; retains the referenced physics world.
ExtraHavok::ExtraHavok(NiRefObject* world) : BSExtraData(1), simulation(0), world(world)
{}
}   // namespace f4m_14007f120

// @f4 0x14007f290
// ExtraCellMusicType::CompareImpl   extradatacell.cpp:128
namespace f4m_14007f290 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraCellMusicType_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraCellMusicType_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_14007f290

// @f4 0x14007f2e0
// ExtraCellAcousticSpace::CompareImpl   extradatacell.cpp:141
namespace f4m_14007f2e0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraCellAcousticSpace_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraCellAcousticSpace_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_14007f2e0

// @f4 0x14007f330
// ExtraCellSkyRegion::CompareImpl   extradatacell.cpp:157
namespace f4m_14007f330 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraCellSkyRegion_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraCellSkyRegion_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_14007f330

// @f4 0x14007f380
// ExtraCellImageSpace::CompareImpl   extradatacell.cpp:172
namespace f4m_14007f380 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraCellImageSpace_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraCellImageSpace_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_14007f380

// @f4 0x14007f3d0
// ExtraCellWaterType::CompareImpl   extradatacell.cpp:187
namespace f4m_14007f3d0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraCellWaterType_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraCellWaterType_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_14007f3d0

// @f4 0x14007f4f0
// ExtraCellGodRays::CompareImpl   extradatacell.cpp:236
namespace f4m_14007f4f0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraCellGodRays_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraCellGodRays_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_14007f4f0

// @f4 0x14007f6c0
// ExtraCell3D::`scalar deleting destructor'
namespace f4m_14007f6c0 {
extern "C" char DAT_142c51af8[];
extern "C" char DAT_142c4bdf0[];
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
struct RC { void** vtable; volatile long refs; };
struct S { void* vtbl; char pad[0x10]; RC* field18; };
S* ExtraCell3D_scalar_deleting_destructor(S* self, uint32_t flags)
{
    self->vtbl = DAT_142c51af8;
    RC* p = self->field18;
    if (p && _InterlockedDecrement(&p->refs) == 0)
        ((void (*)(RC*))p->vtable[1])(p);
    self->vtbl = DAT_142c4bdf0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, nullptr);
    }
    return self;
}
}   // namespace f4m_14007f6c0

// @f4 0x14007f970
// ExtraHavok::`scalar deleting destructor'
namespace f4m_14007f970 {
class ExtraHavok {
public:
    void* ExtraHavok_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraHavok_dtor(void* object);

void* ExtraHavok::ExtraHavok_scalar_deleting_destructor(unsigned int flags)
{
    ExtraHavok_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14007f970
