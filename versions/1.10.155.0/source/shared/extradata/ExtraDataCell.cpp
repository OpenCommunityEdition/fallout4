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

// @f4 0x14007f200
// ExtraRegionList::ExtraRegionList   extradatacell.cpp:114
namespace f4m_14007f200 {
// src: RTTI vtable ??_7ExtraRegionList@@6B@
struct ExtraRegionList {
    virtual ~ExtraRegionList();
    void* unk08;
    unsigned short unk10;
    unsigned char type;
    void* unk18;
    ExtraRegionList() {}
};

ExtraRegionList* ExtraRegionList_ctor(ExtraRegionList* self, void* p)
{
    self->type = 4;
    self->unk18 = p;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraRegionList::ExtraRegionList();
    return self;
}
}   // namespace f4m_14007f200

// @f4 0x14007f230
// ExtraProcessMiddleLow::ExtraProcessMiddleLow   extradatacell.cpp:193
namespace f4m_14007f230 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraProcessMiddleLow : BSExtraData { unsigned int m18; ExtraProcessMiddleLow(); virtual ~ExtraProcessMiddleLow(); };
ExtraProcessMiddleLow::ExtraProcessMiddleLow() : BSExtraData(9), m18(0) {}
}   // namespace f4m_14007f230

// @f4 0x14007f260
// ExtraCellMusicType::ExtraCellMusicType   extradatacell.cpp:120
namespace f4m_14007f260 {
// src: RTTI vtable ??_7ExtraCellMusicType@@6B@
struct ExtraCellMusicType {
    virtual ~ExtraCellMusicType();
    void* unk08;
    unsigned short unk10;
    unsigned char type;
    void* unk18;
    ExtraCellMusicType() {}
};

ExtraCellMusicType* ExtraCellMusicType_ctor(ExtraCellMusicType* self, void* p)
{
    self->type = 7;
    self->unk18 = p;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraCellMusicType::ExtraCellMusicType();
    return self;
}
}   // namespace f4m_14007f260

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

// @f4 0x14007f2b0
// ExtraCellAcousticSpace::ExtraCellAcousticSpace   extradatacell.cpp:133
namespace f4m_14007f2b0 {
// src: RTTI vtable ??_7ExtraCellAcousticSpace@@6B@
struct ExtraCellAcousticSpace {
    virtual ~ExtraCellAcousticSpace();
    void* unk08;
    unsigned short unk10;
    unsigned char type;
    void* unk18;
    ExtraCellAcousticSpace() {}
};

ExtraCellAcousticSpace* ExtraCellAcousticSpace_ctor(ExtraCellAcousticSpace* self, void* p)
{
    self->type = 0x7d;
    self->unk18 = p;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraCellAcousticSpace::ExtraCellAcousticSpace();
    return self;
}
}   // namespace f4m_14007f2b0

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

// @f4 0x14007f300
// ExtraCellSkyRegion::ExtraCellSkyRegion   extradatacell.cpp:148
namespace f4m_14007f300 {
// src: RTTI vtable ??_7ExtraCellSkyRegion@@6B@
struct ExtraCellSkyRegion {
    virtual ~ExtraCellSkyRegion();
    void* unk08;
    unsigned short unk10;
    unsigned char type;
    void* unk18;
    ExtraCellSkyRegion() {}
};

ExtraCellSkyRegion* ExtraCellSkyRegion_ctor(ExtraCellSkyRegion* self, void* p)
{
    self->type = 8;
    self->unk18 = p;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraCellSkyRegion::ExtraCellSkyRegion();
    return self;
}
}   // namespace f4m_14007f300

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

// @f4 0x14007f350
// ExtraCellImageSpace::ExtraCellImageSpace   extradatacell.cpp:163
namespace f4m_14007f350 {
// src: RTTI vtable ??_7ExtraCellImageSpace@@6B@
struct ExtraCellImageSpace {
    virtual ~ExtraCellImageSpace();
    void* unk08;
    unsigned short unk10;
    unsigned char type;
    void* unk18;
    ExtraCellImageSpace() {}
};

ExtraCellImageSpace* ExtraCellImageSpace_ctor(ExtraCellImageSpace* self, void* p)
{
    self->type = 0x56;
    self->unk18 = p;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraCellImageSpace::ExtraCellImageSpace();
    return self;
}
}   // namespace f4m_14007f350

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

// @f4 0x14007f3a0
// ExtraCellWaterType::ExtraCellWaterType   extradatacell.cpp:178
namespace f4m_14007f3a0 {
extern void* const DAT_142c51bf8[];

// src: RTTI
struct ExtraCellWaterType {
    void* vfptr;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint64_t unk18;
};

ExtraCellWaterType* ExtraCellWaterType_ctor(ExtraCellWaterType* self) {
    self->unk08 = 0;
    self->vfptr = (void*)DAT_142c51bf8;
    self->unk12 = 3;
    self->unk10 = 0;
    self->unk18 = 0;
    return self;
}
}   // namespace f4m_14007f3a0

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

// @f4 0x14007f3f0
// ExtraSeenData::ExtraSeenData   extradatacell.cpp:199
namespace f4m_14007f3f0 {
// src: RTTI ??_7ExtraSeenData@@6B@
struct BSExtraData {
    virtual ~BSExtraData() {}
    void* f08;
    uint16_t f10;
    uint8_t f12;
    BSExtraData() : f08(nullptr), f10(0), f12(5) {}
};

// src: RTTI ??_7ExtraSeenData@@6B@
struct ExtraSeenData : BSExtraData {
    uint64_t f18;
    ExtraSeenData();
};

ExtraSeenData::ExtraSeenData() : f18(0) {}

ExtraSeenData* ExtraSeenData_ctor(ExtraSeenData* self)
{
    self->ExtraSeenData::ExtraSeenData();
    return self;
}
}   // namespace f4m_14007f3f0

// @f4 0x14007f420
// ExtraSeenData::~ExtraSeenData   extradatacell.cpp:205
namespace f4m_14007f420 {
extern "C" char DAT_142c51c18[];
extern "C" char DAT_142c4bdf0[];
struct RC { void** vtable; volatile long refs; };
struct S { void* vtbl; char pad[0x10]; RC* field18; };
void* ExtraSeenData_dtor(S* self)
{
    self->vtbl = DAT_142c51c18;
    RC* p = self->field18;
    if (p)
        ((void (*)(RC*, int))p->vtable[0])(p, 1);
    self->vtbl = DAT_142c4bdf0;
    return self->vtbl;
}
}   // namespace f4m_14007f420

// @f4 0x14007f460
// ExtraNorthRotation::ExtraNorthRotation   extradatacell.cpp:213
namespace f4m_14007f460 {
// src: RTTI ??_7ExtraNorthRotation@@6B@
struct BSExtraData {
    virtual ~BSExtraData() {}
    void* f08;
    uint16_t f10;
    uint8_t f12;
    BSExtraData() : f08(nullptr), f10(0), f12(0x42) {}
};

// src: RTTI ??_7ExtraNorthRotation@@6B@
struct ExtraNorthRotation : BSExtraData {
    uint32_t f18;
    ExtraNorthRotation();
};

ExtraNorthRotation::ExtraNorthRotation() : f18(0) {}

ExtraNorthRotation* ExtraNorthRotation_ctor(ExtraNorthRotation* self)
{
    self->ExtraNorthRotation::ExtraNorthRotation();
    return self;
}
}   // namespace f4m_14007f460

// @f4 0x14007f490
// ExtraDetachTime::ExtraDetachTime   extradatacell.cpp:220
namespace f4m_14007f490 {
// src: RTTI ??_7ExtraDetachTime@@6B@
struct BSExtraData {
    virtual ~BSExtraData() {}
    void* f08;
    uint16_t f10;
    uint8_t f12;
    BSExtraData() : f08(nullptr), f10(0), f12(0xa) {}
};

// src: RTTI ??_7ExtraDetachTime@@6B@
struct ExtraDetachTime : BSExtraData {
    uint32_t f18;
    ExtraDetachTime();
};

ExtraDetachTime::ExtraDetachTime() : f18(0) {}

ExtraDetachTime* ExtraDetachTime_ctor(ExtraDetachTime* self)
{
    self->ExtraDetachTime::ExtraDetachTime();
    return self;
}
}   // namespace f4m_14007f490

// @f4 0x14007f4c0
// ExtraCellGodRays::ExtraCellGodRays   extradatacell.cpp:227
namespace f4m_14007f4c0 {
// src: RTTI ??_7ExtraCellGodRays@@6B@
struct BSExtraData {
    virtual ~BSExtraData() {}
    void* f08;
    uint16_t f10;
    uint8_t f12;
};

// src: RTTI ??_7ExtraCellGodRays@@6B@
struct ExtraCellGodRays : BSExtraData {
    uint64_t f18;
};

ExtraCellGodRays* ExtraCellGodRays_ctor(ExtraCellGodRays* self, uint64_t p)
{
    self->f12 = 0x76;
    self->f18 = p;
    self->f08 = nullptr;
    self->f10 = 0;
    self->ExtraCellGodRays::ExtraCellGodRays();
    return self;
}
}   // namespace f4m_14007f4c0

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

// @f4 0x14007f500
// NiPointer<CellHfCollision>::NiPointer<CellHfCollision>   nismartpointer.h:106
namespace f4m_14007f500 {
struct RefObject
{
    void* m_vtable;
    long m_refCount;
};

RefObject** NiPointer_ctor(RefObject** slot, RefObject* object)
{
    *slot = object;
    if (object)
        _InterlockedIncrement(&object->m_refCount);
    return slot;
}
}   // namespace f4m_14007f500

// @f4 0x14007f520
// NiPointer<CellHfCollision>::NiPointer<CellHfCollision>   nismartpointer.h:36
namespace f4m_14007f520 {
void* NiPointer_ctor_2(void** self) { *self = NULL; return self; }
}   // namespace f4m_14007f520

// @f4 0x14007f530
// NiPointer<bhkWorld>::NiPointer<bhkWorld>   nismartpointer.h:106
namespace f4m_14007f530 {
struct RefObj {
    char pad08[8];
    long ref;
};

struct RefPtr {
    RefObj* ptr;
};

RefPtr* NiPointer_ctor_3(RefPtr* self, RefObj* p)
{
    self->ptr = p;
    if (p)
        _InterlockedIncrement(&p->ref);
    return self;
}
}   // namespace f4m_14007f530

// @f4 0x14007f550
// NiPointer<bhkWorld>::NiPointer<bhkWorld>   nismartpointer.h:36
namespace f4m_14007f550 {
void* NiPointer_ctor_4(void** self) { *self = NULL; return self; }
}   // namespace f4m_14007f550

// @f4 0x14007f560
// NiPointer<CellHfCollision>::~NiPointer<CellHfCollision>   nismartpointer.h:119
namespace f4m_14007f560 {
struct RefObj {
    virtual void slot0();
    virtual void destroy();
    long ref;
};

struct RefPtr {
    RefObj* ptr;
};

void NiPointer_dtor(RefPtr* self)
{
    RefObj* p = self->ptr;
    if (p && _InterlockedDecrement(&p->ref) == 0)
        p->destroy();
}
}   // namespace f4m_14007f560

// @f4 0x14007f580
// NiPointer<bhkWorld>::~NiPointer<bhkWorld>   nismartpointer.h:119
namespace f4m_14007f580 {
struct RefObj {
    virtual void slot0();
    virtual void destroy();
    long ref;
};

struct RefPtr {
    RefObj* ptr;
};

void NiPointer_dtor_2(RefPtr* self)
{
    RefObj* p = self->ptr;
    if (p && _InterlockedDecrement(&p->ref) == 0)
        p->destroy();
}
}   // namespace f4m_14007f580

// @f4 0x14007f5a0
// ExtraCellAcousticSpace::~ExtraCellAcousticSpace
namespace f4m_14007f5a0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f5a0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f5a0

// @f4 0x14007f5b0
// ExtraCellGodRays::~ExtraCellGodRays
namespace f4m_14007f5b0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f5b0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f5b0

// @f4 0x14007f5c0
// ExtraCellImageSpace::~ExtraCellImageSpace
namespace f4m_14007f5c0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f5c0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f5c0

// @f4 0x14007f5d0
// ExtraCellMusicType::~ExtraCellMusicType
namespace f4m_14007f5d0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f5d0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f5d0

// @f4 0x14007f5e0
// ExtraCellSkyRegion::~ExtraCellSkyRegion
namespace f4m_14007f5e0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f5e0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f5e0

// @f4 0x14007f5f0
// ExtraCellWaterType::~ExtraCellWaterType
namespace f4m_14007f5f0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f5f0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f5f0

// @f4 0x14007f600
// ExtraDetachTime::~ExtraDetachTime
namespace f4m_14007f600 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f600(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f600

// @f4 0x14007f610
// ExtraNorthRotation::~ExtraNorthRotation
namespace f4m_14007f610 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f610(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f610

// @f4 0x14007f620
// ExtraProcessMiddleLow::~ExtraProcessMiddleLow
namespace f4m_14007f620 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f620(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f620

// @f4 0x14007f630
// ExtraRegionList::~ExtraRegionList
namespace f4m_14007f630 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_14007f630(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_14007f630

// @f4 0x14007f640
// NiPointer<CellHfCollision>::operator=   nismartpointer.h:155
namespace f4m_14007f640 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14007f640

// @f4 0x14007f680
// NiPointer<bhkWorld>::operator=   nismartpointer.h:155
namespace f4m_14007f680 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14007f680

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

// @f4 0x14007f740
// ExtraCellAcousticSpace::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f740 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCellAcousticSpace_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f740
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f790
// ExtraCellGodRays::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f790 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCellGodRays_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f790
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f7e0
// ExtraCellImageSpace::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f7e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCellImageSpace_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f7e0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f830
// ExtraCellMusicType::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f830 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCellMusicType_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f830
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f880
// ExtraCellSkyRegion::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f880 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCellSkyRegion_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f880
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f8d0
// ExtraCellWaterType::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f8d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCellWaterType_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f8d0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f920
// ExtraDetachTime::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f920 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraDetachTime_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f920
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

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

// @f4 0x14007f9d0
// ExtraNorthRotation::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007f9d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraNorthRotation_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007f9d0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007fa20
// ExtraProcessMiddleLow::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007fa20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraProcessMiddleLow_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007fa20
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007fa70
// ExtraRegionList::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_14007fa70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRegionList_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007fa70
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007fac0
// ExtraSeenData::`scalar deleting destructor'
namespace f4m_14007fac0 {
extern "C" {
    extern void* DAT_142c51c18;
    extern void* DAT_142c4bdf0;
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct Obj { void* vtbl; char pad[0x10]; void* ptr; };

Obj* ExtraSeenData_scalar_deleting_destructor(Obj* self, uint32_t b)
{
    self->vtbl = &DAT_142c51c18;
    if (self->ptr) {
        void** vt = *(void***)self->ptr;
        ((int(*)(void*, int))vt[0])(self->ptr, 1);
    }
    self->vtbl = &DAT_142c4bdf0;
    if (b & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14007fac0

// @f4 0x1429a5e30
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a5e40 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a5e40

// @f4 0x1429a5e50
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a5e60 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d0614;
extern "C" float DAT_1458d0618;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d0614 = v;
    DAT_1458d0618 = v;
}
}   // namespace f4m_1429a5e60

// @f4 0x1429a5e80
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a5e90 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d0604;
extern "C" float DAT_1458d0608;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d0604 = v;
    DAT_1458d0608 = v;
}
}   // namespace f4m_1429a5e90
