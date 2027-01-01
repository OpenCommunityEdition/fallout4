#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include <emmintrin.h>

// @f4 0x1401bbb80
// BGSPrimitive::Copy   bgsprimitive.cpp:85
namespace f4m_1401bbb90 {
struct Object;
struct Localm18;
struct Localm28;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	float fc;
	float f10;
	float f14;
};

struct Localm18
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Localm28
{
	float f0;
	float f4;
	float f8;
};

extern unsigned int NiColorA_BLACK;
extern unsigned int DAT_143848cb4;
extern unsigned int DAT_143848cb8;
extern unsigned int DAT_143848cbc;
void BGSPrimitive_CreateAbstract(unsigned int, void*, void*);

void BGSPrimitive_Copy(Object* apThis)
{
	Localm28 kLocalm28;
	Localm18 kLocalm18;
	float v0 = apThis->fc;
	float v1 = apThis->f10;
	kLocalm18.u0 = NiColorA_BLACK;
	unsigned int v2 = DAT_143848cb4;
	kLocalm28.f0 = v0;
	float v3 = apThis->f14;
	kLocalm28.f4 = v1;
	unsigned int v4 = apThis->u8;
	kLocalm18.u4 = v2;
	unsigned int v5 = DAT_143848cb8;
	kLocalm28.f8 = v3;
	kLocalm18.u8 = v5;
	kLocalm18.uc = DAT_143848cbc;
	BGSPrimitive_CreateAbstract(v4, &kLocalm28, &kLocalm18);
}
}   // namespace f4m_1401bbb90

// @f4 0x1401bbbf0
// BGSPrimitive::CreateAbstract   bgsprimitive.cpp:98
namespace f4m_1401bbc00 {
// src: PC_PDB_2019 0x1401bbc00

struct NiPoint3_1401bbc00 {
    float x;
    float y;
    float z;
};

struct NiPoint2_1401bbc00 {
    float x;
    float y;
};

struct NiColorA_1401bbc00 {
    float r;
    float g;
    float b;
    float a;
};

extern "C" {
void* BGSPrimitive_CreateBox(const NiPoint3_1401bbc00& extents, const NiColorA_1401bbc00& color);
void* BGSPrimitive_CreateSphere(float radius, const NiColorA_1401bbc00& color);
void* BGSPrimitive_CreatePlane(const NiPoint2_1401bbc00& extents, const NiColorA_1401bbc00& color);
void* BGSPrimitive_CreateLine(float radius, const NiColorA_1401bbc00& color);
void* BGSPrimitive_CreateEllipsoid(const NiPoint3_1401bbc00& extents, const NiColorA_1401bbc00& color);
}


extern "C" void* BGSPrimitive_CreateAbstract(int eType, const NiPoint3_1401bbc00& aRadii, const NiColorA_1401bbc00& aColor)
{
    void* result = 0;
    switch (eType) {
    case 1: {
        NiPoint3_1401bbc00 extents;
        extents.x = aRadii.x * 2.0f;
        extents.y = aRadii.y * 2.0f;
        extents.z = aRadii.z * 2.0f;
        result = BGSPrimitive_CreateBox(extents, aColor); break;
    }
    case 2:
        result = BGSPrimitive_CreateSphere(aRadii.x, aColor); break;
    case 3: {
        NiPoint2_1401bbc00 initial;
        initial.x = aRadii.x;
        initial.y = aRadii.z;
        NiPoint2_1401bbc00 extents = initial;
        extents.x = extents.x * 2.0f;
        extents.y = extents.y * 2.0f;
        result = BGSPrimitive_CreatePlane(extents, aColor); break;
    }
    case 4:
        result = BGSPrimitive_CreateLine(aRadii.x, aColor); break;
    case 5: {
        NiPoint3_1401bbc00 extents;
        extents.x = aRadii.x * 2.0f;
        extents.y = aRadii.y * 2.0f;
        extents.z = aRadii.z * 2.0f;
        result = BGSPrimitive_CreateEllipsoid(extents, aColor); break;
    }
    default:
        break;
    }
    return result;
}
}   // namespace f4m_1401bbc00

// @f4 0x1401bbd30
// BGSPrimitive::CreatePlane   bgsprimitive.cpp:134
namespace f4m_1401bbd40 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, uint32_t* apState);

// Thread's memory-context id.
extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext {
    uint32_t value;
};

class NiPoint2 {
public:
    float x;
    float y;
};

class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

class BSFadeNode;
class BGSPrimitivePlane;

class BGSPrimitive {
public:
    enum PRIMITIVE_TYPE {
        NONE = 0,
        PLANE = 3
    };

    BGSPrimitive() : spNode(0) {}

    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA& aColor);

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apMemory);

    static BGSPrimitivePlane* CreatePlane(const NiPoint2& aSize, const NiColorA& aColor);

    PRIMITIVE_TYPE eType;  // 08
    NiPoint3 Radii;        // 0C
    BSFadeNode* spNode;    // 18
};

class BGSPrimitivePlane : public BGSPrimitive {
public:
    BGSPrimitivePlane() { eType = PLANE; }

    virtual ~BGSPrimitivePlane();
};

// Creates a plane primitive of the given size (half extents in x and z) and colour.
// src: PC_PDB_2019 0x1401bbd40
BGSPrimitivePlane* BGSPrimitive::CreatePlane(const NiPoint2& aSize, const NiColorA& aColor)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x1d;
    BGSPrimitivePlane* pPlane = new BGSPrimitivePlane();
    pPlane->Radii.x = aSize.x * 0.5f;
    pPlane->Radii.y = 1.0f;
    pPlane->Radii.z = aSize.y * 0.5f;
    pPlane->SetColor(aColor);
    pPlane->eType = PLANE;
    etMemContextS = saved.value;
    return pPlane;
}
}   // namespace f4m_1401bbd40

// @f4 0x1401bc290
// BGSPrimitive::ClearGeometryData   bgsprimitive.cpp:55
namespace f4m_1401bc2a0 {
void BGSPrimitive_ClearGeometryData()
{
}
}   // namespace f4m_1401bc2a0

// @f4 0x1401bc2e0
// BGSPrimitive::BGSPrimitive   bgsprimitive.cpp:46
namespace f4m_1401bc2f0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned __int64 u18;
};
extern void* DAT_142c5d288[];

Object* BGSPrimitive_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142c5d288;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_1401bc2f0

// @f4 0x1401bc300
// BGSPrimitivePlane::BGSPrimitivePlane   bgsprimitive.cpp:226
namespace f4m_1401bc310 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0xc];
	unsigned __int64 u18;
};
extern void* DAT_142c5d2b8[];

Object* BGSPrimitivePlane_ctor(Object* apThis)
{
	apThis->u18 = 0;
	apThis->u8 = 3;
	apThis->pVtable = DAT_142c5d2b8;
	return apThis;
}
}   // namespace f4m_1401bc310

// @f4 0x1401bc330
// BGSPrimitivePlane::SetColor   bgsprimitive.cpp:278
namespace f4m_1401bc340 {
struct NiColorA
{
    float red;
    float green;
    float blue;
    float alpha;
};

extern NiColorA BGSPrimitive_Color;

class BGSPrimitiveSphere
{
public:
    void BGSPrimitivePlane_SetColor(const NiColorA& color);
};

void BGSPrimitiveSphere::BGSPrimitivePlane_SetColor(const NiColorA& color)
{
    BGSPrimitive_Color = color;
}
}   // namespace f4m_1401bc340

// @f4 0x1401bc410
// BGSPrimitivePlane::MakeOcclusionPlane   bgsprimitive.cpp:315
namespace f4m_1401bc420 {
struct MemoryManager;
struct OcclusionPlane;
struct SceneNode;
struct OcclusionSettings;

struct OcclusionPlaneDescription
{
    float centerX;
    float centerY;
    float centerZ;
    float width;
    float depth;
    float height;
};

struct PlaneDimensions
{
    float width;
    float height;
};

extern __declspec(thread) int32_t etMemContextS;
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern SceneNode NiPoint3_ZERO;
extern OcclusionSettings NiMatrix3_IDENTITY;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
OcclusionPlane* BSOcclusionPlane_ctor(void* storage, SceneNode* node, const PlaneDimensions* dimensions,
                              OcclusionSettings* settings);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

OcclusionPlane* BGSPrimitivePlane_MakeOcclusionPlane(const OcclusionPlaneDescription* description)
{
    AllocationContextScope scope;
    scope.Enter(0x1d);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, 0x130, 16, true);
    OcclusionPlane* plane = static_cast<OcclusionPlane*>(storage);
    if (storage)
    {
        PlaneDimensions dimensions = { description->width, description->height };
        plane = BSOcclusionPlane_ctor(storage, &NiPoint3_ZERO, &dimensions, &NiMatrix3_IDENTITY);
    }
    scope.Leave();
    return plane;
}
}   // namespace f4m_1401bc420

// @f4 0x1401bc620
// BGSPrimitiveBox::SetColor   bgsprimitive.cpp:381
namespace f4m_1401bc630 {
struct NiColorA
{
    float red;
    float green;
    float blue;
    float alpha;
};

extern NiColorA BGSPrimitive_Color;

class BGSPrimitiveSphere
{
public:
    void BGSPrimitiveBox_SetColor(const NiColorA& color);
};

void BGSPrimitiveSphere::BGSPrimitiveBox_SetColor(const NiColorA& color)
{
    BGSPrimitive_Color = color;
}
}   // namespace f4m_1401bc630

// @f4 0x1401bc9c0
// BGSPrimitiveBox::MakeOcclusionBox   bgsprimitive.cpp:434
namespace f4m_1401bc9d0 {
extern __declspec(thread) int32_t etMemContextS;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

extern char     DAT_1438cc980[];  // MemoryManager instance
extern uint32_t DAT_1438cce00;    // MemoryManager init state

class MemoryManager
{
public:
	static MemoryManager& GetSingleton() throw()
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
	}

	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state) throw();
};

class NiMatrix3
{
public:
	void FromEulerAnglesXYZ(float x, float y, float z) throw();
	float entry[3][3];
};

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

class BSOcclusionBox
{
public:
	BSOcclusionBox(const NiPoint3& center, const NiPoint3& extents, const NiMatrix3& rotation) throw();
};

class BGSPrimitiveBox
{
public:
	virtual BSOcclusionBox* MakeOcclusionBox(const NiPoint3& akAngle) const;

	uint32_t unk08;    // 08
	NiPoint3 extents;  // 0C
};

// src: PC_PDB_2019 0x1401bc9d0
BSOcclusionBox* BGSPrimitiveBox::MakeOcclusionBox(const NiPoint3& akAngle) const
{
	AllocContext context(29);
	NiMatrix3 mat;
	mat.FromEulerAnglesXYZ(akAngle.x, akAngle.y, akAngle.z);
	void* mem = MemoryManager::GetSingleton().Allocate(0x220, 0x10, true);
	BSOcclusionBox* box = mem ? new (mem) BSOcclusionBox(NiPoint3_ZERO, extents, mat) : 0;
	context.Restore();
	return box;
}
}   // namespace f4m_1401bc9d0

// @f4 0x1401bcb00
// BGSPrimitiveSphere::BGSPrimitiveSphere   bgsprimitive.cpp:563
namespace f4m_1401bcb10 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0xc];
	unsigned __int64 u18;
};
extern void* DAT_142c5d368[];

Object* BGSPrimitiveSphere_ctor(Object* apThis)
{
	apThis->u18 = 0;
	apThis->u8 = 2;
	apThis->pVtable = DAT_142c5d368;
	return apThis;
}
}   // namespace f4m_1401bcb10

// @f4 0x1401bcb30
// BGSPrimitiveSphere::SetColor   bgsprimitive.cpp:659
namespace f4m_1401bcb40 {
struct NiColorA
{
    float red;
    float green;
    float blue;
    float alpha;
};

extern NiColorA BGSPrimitive_Color;

class BGSPrimitiveSphere
{
public:
    void BGSPrimitiveSphere_SetColor(const NiColorA& color);
};

void BGSPrimitiveSphere::BGSPrimitiveSphere_SetColor(const NiColorA& color)
{
    BGSPrimitive_Color = color;
}
}   // namespace f4m_1401bcb40

// @f4 0x1401bcb80
// BGSPrimitiveSphere::IsInside   bgsprimitive.cpp:568
namespace f4m_1401bcb90 {
// A point in the primitive's local space.
struct NiPoint3
{
    float x;
    float y;
    float z;

    float SquaredLength() const { return x * x + y * y + z * z; }
};

// Sphere-shaped primitive of a placed object.  src: RTTI
class BGSPrimitiveSphere
{
public:
    virtual ~BGSPrimitiveSphere();

    uint32_t type;   // 0x08
    float radius;    // 0x0c

    bool BGSPrimitiveSphere_IsInside(const NiPoint3& point) const;
};

// True when the local point lies strictly inside the sphere.
bool BGSPrimitiveSphere::BGSPrimitiveSphere_IsInside(const NiPoint3& point) const
{
    return radius * radius > point.SquaredLength();
}
}   // namespace f4m_1401bcb90

// @f4 0x1401bcbc0
// BGSPrimitiveSphere::MakeMultiBoundShape   bgsprimitive.cpp:679
namespace f4m_1401bcbd0 {
struct BGSPrimitiveSphere
{
    char pad0[0xc];
    float mc;
};

struct Object2
{
    uint8_t pad8[0x10];
    void* vtable;
    void* m18;
    unsigned int m20;
    float m24;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142c5d3c8[];
extern __declspec(thread) int etMemContextS;
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, int, int, int) throw();
void* BSMultiBoundShape_ctor(Object2*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

Object2* BGSPrimitiveSphere_MakeMultiBoundShape(BGSPrimitiveSphere* apThis)
{
    ContextGuard guard(0x1d);
    if (2 != DAT_1438cce00)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Object2* result;
    result = (Object2*)MemoryManager_Allocate(&DAT_1438cc980, 0x28, 0, 0);
    if (result != nullptr)
    {
        float radius = apThis->mc;
        BSMultiBoundShape_ctor(result);
        auto t1 = (void**)result;
        (t1)[0] = (void*)DAT_142c5d3c8;
        result->m18 = 0;
        (&result->m20)[0] = 0;
        result->m24 = radius;
    }
    return result;
}
}   // namespace f4m_1401bcbd0

// @f4 0x1401bcd00
// NiPointer<BSFadeNode>::NiPointer<BSFadeNode>   nismartpointer.h:36
namespace f4m_1401bcd10 {
void* NiPointer_ctor(void** self) { *self = NULL; return self; }
}   // namespace f4m_1401bcd10

// @f4 0x1401bcd10
// NiPointer<BSPortalSharedNode>::NiPointer<BSPortalSharedNode>   nismartpointer.h:36
namespace f4m_1401bcd20 {
void* NiPointer_ctor_2(void** self) { *self = NULL; return self; }
}   // namespace f4m_1401bcd20

// @f4 0x1401bcd20
// BSMultiBoundSphere::BSMultiBoundSphere   bsmultiboundsphere.h:49
namespace f4m_1401bcd30 {
class BSMultiBoundShape
{
public:
	BSMultiBoundShape();
	virtual ~BSMultiBoundShape();

	uint64_t unk08;  // 08
	uint32_t unk10;  // 10
	uint32_t unk14;  // 14
};

class BSMultiBoundSphere : public BSMultiBoundShape
{
public:
	BSMultiBoundSphere(const NiPoint3& arCenter, float afRadius);
	virtual ~BSMultiBoundSphere();

	struct Radius
	{
		Radius(float af) : f(af) {}
		float f;
	};

	NiPoint3 kCenter;  // 18
	Radius fRadius;    // 24
};

// src: PC_PDB_2019 0x1401bcd30
BSMultiBoundSphere::BSMultiBoundSphere(const NiPoint3& arCenter, float afRadius)
 :
	kCenter(arCenter),
	fRadius(afRadius)
{
}
}   // namespace f4m_1401bcd30

// @f4 0x1401bcd70
// BSPortal::BSPortal   bsportal.h:114
namespace f4m_1401bcd80 {
// src: RTTI (BSPortal). Constructor: base part (BSOcclusionPlane_ctor), then the portal's fields cleared, the flag at +0x54
// set and its node pointer reset.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* object) throw()
    {
        T* old = m_pObject;
        if (old != object) {
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BSOcclusionShape;
void BSOcclusionPlane_ctor(BSOcclusionShape* shape) throw();

// src: RTTI (BSOcclusionShape)
class __declspec(novtable) BSOcclusionShape
{
public:
    BSOcclusionShape() { BSOcclusionPlane_ctor(this); }
    virtual ~BSOcclusionShape() throw();

    char unk08[0x50 - 0x08];
    uint32_t unk50;          // 50
    bool enabled;            // 54
    char unk55[0x130 - 0x55];
};

// src: RTTI (BSPortal)
class BSPortal : public BSOcclusionShape
{
public:
    BSPortal();
    virtual ~BSPortal() throw();

    void* unk130;                    // 130
    void* unk138;                    // 138
    NiPointer<NiRefObject> node;     // 140
};

BSPortal::BSPortal()
{
    enabled = true;
    unk50 = 0;
    unk138 = 0;
    unk130 = 0;
    node = 0;
}
}   // namespace f4m_1401bcd80

// @f4 0x1401bcf40
// BSPortal::~BSPortal
namespace f4m_1401bcf50 {
extern "C" void* DAT_142c4cc38;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct RefCounted_1401bcf50 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    volatile long refCount;
};

struct Object_1401bcf50 {
    void* vtable;
    uint8_t unk08[0x138];
    RefCounted_1401bcf50* unk140;
};

extern "C" void BSPortal_dtor(Object_1401bcf50* self)
{
    RefCounted_1401bcf50* ref = self->unk140;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(RefCounted_1401bcf50*)>(vtbl[1])(ref);
        }
    }
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_1401bcf50

// @f4 0x1401bcf80
// BSOcclusionShape::operator new   bsocclusionshape.h:54
namespace f4m_1401bcf90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSOcclusionShape_op_new(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_1401bcf90

// @f4 0x1401bcfd0
// BSOcclusionShape::operator delete   bsocclusionshape.h:54
namespace f4m_1401bcfe0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSOcclusionShape_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1401bcfe0

// @f4 0x1401bd010
// NiPointer<BSPortalSharedNode>::operator=   nismartpointer.h:155
namespace f4m_1401bd020 {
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
}   // namespace f4m_1401bd020

// @f4 0x1401bd080
// BGSPrimitive::`scalar deleting destructor'
namespace f4m_1401bd090 {
extern const unsigned char DAT_142c5d288[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);

// BSFadeNode reference-counted base from the PDB type layout. // src: PDB 1.10.155
struct BSFadeNode
{
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // +0x08
};

// BGSPrimitive from the PDB class layout. // src: PDB 1.10.155
struct BGSPrimitive
{
    const unsigned char* vftable; // +0x00
    int eType;                    // +0x08
    float Radii[3];               // +0x0C
    BSFadeNode* spNode;           // +0x18
};

// BGSPrimitive::`scalar deleting destructor' // src: PDB 1.10.155
BGSPrimitive* BGSPrimitive_scalar_deleting_destructor(BGSPrimitive* thisObj, int flags)
{
    thisObj->vftable = DAT_142c5d288;

    BSFadeNode* node = thisObj->spNode;
    if (node != nullptr && _InterlockedDecrement(&node->m_uiRefCount) == 0)
        node->DeleteThis();

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisObj, false);
    }

    return thisObj;
}
}   // namespace f4m_1401bd090

// @f4 0x1401bd0f0
// BGSPrimitiveBox::`scalar deleting destructor'
namespace f4m_1401bd100 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
extern const void* const DAT_142c5d288[];

struct SceneObject
{
    virtual ~SceneObject();
    virtual void DeleteThis();

    long references;
};

struct Primitive
{
    const void* const* dispatch;
    float halfExtents[3];
    uint32_t type;
    SceneObject* geometry;
};

Primitive* BGSPrimitiveBox_scalar_deleting_destructor(Primitive* primitive, uint32_t deleteFlags)
{
    primitive->dispatch = DAT_142c5d288;
    SceneObject* geometry = primitive->geometry;
    if (geometry && !_InterlockedDecrement(&geometry->references))
        geometry->DeleteThis();

    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, primitive, false);
    }
    return primitive;
}
}   // namespace f4m_1401bd100

// @f4 0x1401bd160
// BGSPrimitiveEllipsoid::`scalar deleting destructor'
namespace f4m_1401bd170 {
extern "C" void* DAT_142c5d288;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefObj_1401bd170 {
    void** vtable;
    volatile long refCount;
};

struct BGSPrimitive_1401bd170 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefObj_1401bd170* refObj;
};

extern "C" BGSPrimitive_1401bd170* BGSPrimitiveEllipsoid_scalar_deleting_destructor(BGSPrimitive_1401bd170* self, int flags)
{
    self->vtable = &DAT_142c5d288;
    RefObj_1401bd170* refObj = self->refObj;
    if (refObj != nullptr) {
        if (_InterlockedDecrement(&refObj->refCount) == 0) {
            typedef void (*Dtor)(void*);
            ((Dtor)refObj->vtable[1])(refObj);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1401bd170

// @f4 0x1401bd1d0
// BGSPrimitiveLine::`scalar deleting destructor'
namespace f4m_1401bd1e0 {
extern "C" void* DAT_142c5d288;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefObj_1401bd170 {
    void** vtable;
    volatile long refCount;
};

struct BGSPrimitive_1401bd170 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefObj_1401bd170* refObj;
};

extern "C" BGSPrimitive_1401bd170* BGSPrimitiveLine_scalar_deleting_destructor(BGSPrimitive_1401bd170* self, int flags)
{
    self->vtable = &DAT_142c5d288;
    RefObj_1401bd170* refObj = self->refObj;
    if (refObj != nullptr) {
        if (_InterlockedDecrement(&refObj->refCount) == 0) {
            typedef void (*Dtor)(void*);
            ((Dtor)refObj->vtable[1])(refObj);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1401bd1e0

// @f4 0x1401bd240
// BGSPrimitivePlane::`scalar deleting destructor'
namespace f4m_1401bd250 {
extern "C" void* DAT_142c5d288;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefObj_1401bd170 {
    void** vtable;
    volatile long refCount;
};

struct BGSPrimitive_1401bd170 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefObj_1401bd170* refObj;
};

extern "C" BGSPrimitive_1401bd170* BGSPrimitivePlane_scalar_deleting_destructor(BGSPrimitive_1401bd170* self, int flags)
{
    self->vtable = &DAT_142c5d288;
    RefObj_1401bd170* refObj = self->refObj;
    if (refObj != nullptr) {
        if (_InterlockedDecrement(&refObj->refCount) == 0) {
            typedef void (*Dtor)(void*);
            ((Dtor)refObj->vtable[1])(refObj);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1401bd250

// @f4 0x1401bd2b0
// BGSPrimitiveSphere::`scalar deleting destructor'
namespace f4m_1401bd2c0 {
extern "C" void* DAT_142c5d288;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefObj_1401bd170 {
    void** vtable;
    volatile long refCount;
};

struct BGSPrimitive_1401bd170 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefObj_1401bd170* refObj;
};

extern "C" BGSPrimitive_1401bd170* BGSPrimitiveSphere_scalar_deleting_destructor(BGSPrimitive_1401bd170* self, int flags)
{
    self->vtable = &DAT_142c5d288;
    RefObj_1401bd170* refObj = self->refObj;
    if (refObj != nullptr) {
        if (_InterlockedDecrement(&refObj->refCount) == 0) {
            typedef void (*Dtor)(void*);
            ((Dtor)refObj->vtable[1])(refObj);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1401bd2c0

// @f4 0x1401bd320
// BSMultiBoundSphere::`scalar deleting destructor'
namespace f4m_1401bd330 {
extern char DAT_142c4cc38;
extern long NiRefObject_ms_uiObjects;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1401bd330 {
public:
    void* vtbl;         // +0x00

    Cls1401bd330* BSMultiBoundSphere_scalar_deleting_destructor(int flags);
};

Cls1401bd330* Cls1401bd330::BSMultiBoundSphere_scalar_deleting_destructor(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1401bd330

// @f4 0x1401bd380
// BSPortal::`scalar deleting destructor'
namespace f4m_1401bd390 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, true);
    }

    volatile long refCount;   // 0x08
};

struct NiPointer_1401bd390
{
    ~NiPointer_1401bd390() throw()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->DeleteThis();
    }

    NiRefObject* object;
};

// src: RTTI (BSPortal, virtual slot 0: deleting destructor)
class BSPortal : public NiRefObject
{
public:
    void* BSPortal_scalar_deleting_destructor(uint32_t flags);

    char pad10[0x140 - 0x10];
    NiPointer_1401bd390 shared;   // 0x140
};

void* BSPortal::BSPortal_scalar_deleting_destructor(uint32_t flags)
{
    this->BSPortal::~BSPortal();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1401bd390

// @f4 0x1401bd410
// BSMultiBoundSphere::GetRTTI   bsmultiboundsphere.h:41
namespace f4m_1401bd420 {
struct NiRTTI;
extern const NiRTTI BSMultiBoundSphere_ms_RTTI;

class BSMultiBoundSphere {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundSphere::GetRTTI() const
{
    return &BSMultiBoundSphere_ms_RTTI;
}
}   // namespace f4m_1401bd420

// @f4 0x1401bd420
// BSPortal::GetRTTI   bsportal.h:100
namespace f4m_1401bd430 {
struct NiRTTI;
extern const NiRTTI BSPortal_ms_RTTI;

class BSPortal {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPortal::GetRTTI() const
{
    return &BSPortal_ms_RTTI;
}
}   // namespace f4m_1401bd430

// @f4 0x1401bd430
// BGSPrimitive::MakeMultiBoundShape   bgsprimitive.h:93
namespace f4m_1401bd440 {
class BGSPrimitive;

int BGSPrimitive_MakeMultiBoundShape(const BGSPrimitive*)
{
    return 0;
}
}   // namespace f4m_1401bd440

// @f4 0x1401bd440
// BSMultiBoundSphere::QMultiBoundRadius   bsmultiboundsphere.h:78
namespace f4m_1401bd450 {
// Owner of a float at 0x24; the class is not identified yet.
class Unknown1401bd450 {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    float unk24;

    float BSMultiBoundSphere_QMultiBoundRadius() const;
};

// Returns the float stored at 0x24.
float Unknown1401bd450::BSMultiBoundSphere_QMultiBoundRadius() const
{
    return unk24;
}
}   // namespace f4m_1401bd450

// @f4 0x1401bd450
// NiPointer<BSPortalSharedNode>::Release   nismartpointer.h:82
namespace f4m_1401bd460 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1401bd460 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1401bd460 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_1401bd460* a_object);
};

void Object_1401bd460::NiPointer_Release(Inner_1401bd460* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1401bd460

// @f4 0x1429af440
// `dynamic initializer for 'BGSPrimitive::Color''   bgsprimitive.cpp:37
namespace f4m_1429af450 {
extern int NiColorA_WHITE;
extern int DAT_143848ca4;
extern int DAT_143848ca8;
extern int DAT_143848cac;
extern int BGSPrimitive_Color;
extern int DAT_1458d4aec;
extern int DAT_1458d4af0;
extern int DAT_1458d4af4;

int init_Color()
{
    BGSPrimitive_Color = NiColorA_WHITE;
    DAT_1458d4aec = DAT_143848ca4;
    DAT_1458d4af0 = DAT_143848ca8;
    DAT_1458d4af4 = DAT_143848cac;
    return DAT_143848cac;
}
}   // namespace f4m_1429af450
