#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1401bbf50
// BGSPrimitive::CreateSphere   bgsprimitive.cpp:180
namespace f4m_1401bbf60 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton() throw()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// src: PC_PDB_2019 (NiColorA)
class NiColorA
{
public:
    float r, g, b, a;
};

class BSFadeNode;

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

class BGSPrimitiveSphere;

// src: PC_PDB_2019 (BGSPrimitive)
class BGSPrimitive
{
public:
    enum PRIMITIVE_TYPE
    {
        NONE = 0,
        BOX = 1,
        SPHERE = 2
    };

    static void* operator new(size_t auiSize) throw() { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) throw();

    BGSPrimitive() {}
    virtual ~BGSPrimitive() throw();
    virtual void SetColor(const NiColorA& aColor) throw();

    static BGSPrimitiveSphere* CreateSphere(float afRadius, const NiColorA& aColor) throw();

    PRIMITIVE_TYPE eType;           // 08
    NiPoint3 Radii;                 // 0c
    NiPointer<BSFadeNode> spNode;   // 18
};

// src: PC_PDB_2019 (BGSPrimitiveSphere)
class BGSPrimitiveSphere : public BGSPrimitive
{
public:
    BGSPrimitiveSphere() { eType = SPHERE; }

    void SetRadius(float afRadius)
    {
        eType = SPHERE;
        Radii.x = Radii.y = Radii.z = afRadius;
    }
};

// src: PC_PDB_2019 0x1401bbf60
BGSPrimitiveSphere* BGSPrimitive::CreateSphere(float afRadius, const NiColorA& aColor) throw()
{
    MemoryContextScope scope(0x1d);
    BGSPrimitiveSphere* pSphere = new BGSPrimitiveSphere();
    pSphere->SetRadius(fabsf(afRadius));
    pSphere->SetColor(aColor);
    return pSphere;
}
}   // namespace f4m_1401bbf60

// @f4 0x1401bc2a0
// BGSPrimitive::Compare   bgsprimitive.cpp:71
namespace f4m_1401bc2b0 {
// addr: 0x1401bc2b0
// src: reasoned name

struct Vec_1401bc2b0 {
    float x, y, z;
};

struct Source_1401bc2b0 {
    uint64_t pad;
    uint32_t field8;
    Vec_1401bc2b0 vec;
};

bool BGSPrimitive_Compare(Source_1401bc2b0* a, Source_1401bc2b0* b)
{
    Vec_1401bc2b0 v = a->vec;
    if (b->vec.x != v.x || b->vec.y != v.y || b->vec.z != v.z) return true;
    uint32_t d0 = a->field8, d1 = b->field8;
    if (d0 != d1) return true;
    return false;
}
}   // namespace f4m_1401bc2b0

// @f4 0x1401bc360
// BGSPrimitivePlane::SetRadii   bgsprimitive.cpp:295
namespace f4m_1401bc370 {
// Stand-in for the source record; the function reads two floats, at +0 and +8.
struct SourcePair
{
    float first;
    float unused04;
    float second;
};

// Stand-in for the destination record; the three written fields are at +0xc, +0x10 and +0x14.
struct DestinationPair
{
    unsigned char unused00[0xc];
    float firstAbs;
    unsigned int cleared;
    float secondAbs;
};

// Copies the absolute values of two source floats into the destination and clears the
// dword slot between them.  // src: layout from the two loads and three stores
void BGSPrimitivePlane_SetRadii(DestinationPair* destination, const SourcePair* source)
{
    float a = source->first;
    float b = source->second;
    float aa = fabsf(a);
    float bb = fabsf(b);
    destination->cleared = 0;
    destination->firstAbs = aa;
    destination->secondAbs = bb;
}
}   // namespace f4m_1401bc370

// @f4 0x1401bc390
// BGSPrimitivePlane::IsInside   bgsprimitive.cpp:304
namespace f4m_1401bc3a0 {
struct NiColorA;

class BGSPrimitive
{
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3&) const = 0;

    char pad08[4];
    NiPoint3 radii;   // 0x0c
};

class BGSPrimitivePlane : public BGSPrimitive
{
public:
    virtual ~BGSPrimitivePlane();
    virtual void SetColor(const NiColorA&);
    virtual void SetRadii(const NiPoint3&);
    virtual bool IsInside(const NiPoint3& aPoint) const;
};

// src: PC_PDB_2019 0x1401bc3a0
bool BGSPrimitivePlane::IsInside(const NiPoint3& aPoint) const
{
    if (aPoint.x < -radii.x || aPoint.y < -radii.y || aPoint.z < -radii.z)
        return false;
    if (aPoint.x > radii.x || aPoint.y > radii.y || aPoint.z > radii.z)
        return false;
    return true;
}
}   // namespace f4m_1401bc3a0

// @f4 0x1401bc650
// BGSPrimitiveBox::SetRadii   bgsprimitive.cpp:391
namespace f4m_1401bc660 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
};
template<class T> class NiPointer {
public:
    ~NiPointer();
private:
    T* m_pObject;
};

class BSFadeNode;
class NiColorA;
class BSMultiBoundShape;
class BGSPrimitive {
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3& point) const = 0;
    virtual BSMultiBoundShape* MakeMultiBoundShape(const NiPoint3& angle) const;
protected:
    enum PRIMITIVE_TYPE { kNone, kBox, kSphere, kPlane, kLine, kEllipsoid };
    PRIMITIVE_TYPE type;
    NiPoint3 radii;
    NiPointer<BSFadeNode> node;
};
class BGSPrimitiveBox : public BGSPrimitive {
public:
    virtual void SetRadii(const NiPoint3& aRadii);
};
static_assert(sizeof(BGSPrimitiveBox) == 0x20, "BGSPrimitiveBox layout");

// src: PC_PDB_2019 0x1401bc660
void BGSPrimitiveBox::SetRadii(const NiPoint3& aRadii)
{
    radii = NiPoint3(fabsf(aRadii.x), fabsf(aRadii.y), fabsf(aRadii.z));
}
}   // namespace f4m_1401bc660

// @f4 0x1401bc690
// BGSPrimitiveBox::IsInside   bgsprimitive.cpp:400
namespace f4m_1401bc6a0 {
struct NiColorA;

class BGSPrimitive
{
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3&) const = 0;

    char pad08[4];
    NiPoint3 radii;   // 0x0c
};

class BGSPrimitiveBox : public BGSPrimitive
{
public:
    virtual ~BGSPrimitiveBox();
    virtual void SetColor(const NiColorA&);
    virtual void SetRadii(const NiPoint3&);
    virtual bool IsInside(const NiPoint3& aPoint) const;
};

// src: PC_PDB_2019 0x1401bc6a0
bool BGSPrimitiveBox::IsInside(const NiPoint3& aPoint) const
{
    if (aPoint.x < -radii.x || aPoint.y < -radii.y || aPoint.z < -radii.z)
        return false;
    if (aPoint.x > radii.x || aPoint.y > radii.y || aPoint.z > radii.z)
        return false;
    return true;
}
}   // namespace f4m_1401bc6a0

// @f4 0x1401bcac0
// BGSPrimitiveLine::SetRadii   bgsprimitive.cpp:217
namespace f4m_1401bcad0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
};
template<class T> class NiPointer {
public:
    ~NiPointer();
private:
    T* m_pObject;
};

class BSFadeNode;
class NiColorA;
class BSMultiBoundShape;
class BGSPrimitive {
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3& point) const = 0;
    virtual BSMultiBoundShape* MakeMultiBoundShape(const NiPoint3& angle) const;
protected:
    enum PRIMITIVE_TYPE { kNone, kBox, kSphere, kPlane, kLine, kEllipsoid };
    PRIMITIVE_TYPE type;
    NiPoint3 radii;
    NiPointer<BSFadeNode> node;
};
class BGSPrimitiveBox : public BGSPrimitive {
public:
    virtual void SetRadii(const NiPoint3& value)
    {
        radii.y = fabsf(value.y);
        radii.z = fabsf(value.z);
        radii.x = fabsf(value.x);
    }
};
class BGSPrimitiveLine : public BGSPrimitiveBox {
public:
    virtual void SetRadii(const NiPoint3& aRadii);
};
extern const float DAT_1436d96b8;

static_assert(sizeof(BGSPrimitiveLine) == 0x20, "BGSPrimitiveLine layout");

// src: PC_PDB_2019 0x1401bcad0
void BGSPrimitiveLine::SetRadii(const NiPoint3& aRadii)
{
    NiPoint3 line(DAT_1436d96b8, DAT_1436d96b8, DAT_1436d96b8);
    line.x = fabsf(aRadii.x);
    BGSPrimitiveBox::SetRadii(line);
}
}   // namespace f4m_1401bcad0

// @f4 0x1401bcb60
// BGSPrimitiveSphere::SetRadius   bgsprimitive.cpp:668
namespace f4m_1401bcb70 {
// src: reasoned — stores an absolute radius into all three primitive extents.
void SetUniformPrimitiveRadius(void *primitive, float radius) {
  float *extents =
      reinterpret_cast<float *>(static_cast<uint8_t *>(primitive) + 0xC);
  extents[0] = extents[1] = extents[2] = fabsf(radius);
}
}   // namespace f4m_1401bcb70

// @f4 0x1401bccd0
// BGSPrimitiveEllipsoid::SetRadii   bgsprimitive.cpp:687
namespace f4m_1401bcce0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
};
template<class T> class NiPointer {
public:
    ~NiPointer();
private:
    T* m_pObject;
};

class BSFadeNode;
class NiColorA;
class BSMultiBoundShape;
class BGSPrimitive {
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3& point) const = 0;
    virtual BSMultiBoundShape* MakeMultiBoundShape(const NiPoint3& angle) const;
protected:
    enum PRIMITIVE_TYPE { kNone, kBox, kSphere, kPlane, kLine, kEllipsoid };
    PRIMITIVE_TYPE type;
    NiPoint3 radii;
    NiPointer<BSFadeNode> node;
};
class BGSPrimitiveSphere : public BGSPrimitive {};
class BGSPrimitiveEllipsoid : public BGSPrimitiveSphere {
public:
    virtual void SetRadii(const NiPoint3& aRadii);
};
static_assert(sizeof(BGSPrimitiveEllipsoid) == 0x20, "BGSPrimitiveEllipsoid layout");

// src: PC_PDB_2019 0x1401bcce0
void BGSPrimitiveEllipsoid::SetRadii(const NiPoint3& aRadii)
{
    radii = NiPoint3(fabsf(aRadii.x), fabsf(aRadii.y), fabsf(aRadii.z));
}
}   // namespace f4m_1401bcce0

// @f4 0x1401bd470
// BGSPrimitiveSphere::SetRadii   bgsprimitive.h:167
namespace f4m_1401bd480 {
// src: RTTI for BGSPrimitiveSphere, reasoned uniform extents from the first
// coordinate.
void SetSphereExtents(void *sphere, const float *extents) {
  float *dimensions =
      reinterpret_cast<float *>(static_cast<uint8_t *>(sphere) + 0xC);
  dimensions[0] = dimensions[1] = dimensions[2] = fabsf(extents[0]);
}
}   // namespace f4m_1401bd480
