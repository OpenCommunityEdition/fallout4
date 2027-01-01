#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x1408ca080
// CombatMathUtilities::Init   combatmathutilities.cpp:2176
namespace f4m_1408ca090 {
// The game's global array new (out-of-line copy 0x140042ee0).
inline void* operator new[](size_t uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace CombatMathUtilities
{
    class Point;
    class Sphere;
    class Capsule;
    class Cone;
    class AABB;
    class Box;
    class HalfSpace;

    // One registered shape type: its name CRC and its per-type functions (filled by InitializeShapes).
    struct ShapeTypeInfo
    {
        unsigned int uiNameCRC;          // name is a guess
        void* pFunction08;               // meaning unknown
        void* pFunction10;               // meaning unknown
        void* pFunction18;               // meaning unknown
        void* pFunction20;               // meaning unknown
        void* pFunction28;               // meaning unknown
        void* pFunction30;               // meaning unknown
        unsigned long long uiUnknown38;  // meaning unknown
    };

    // A shape-pair function in the dispatch tables (signature unknown).
    typedef void (*ShapePairFunction)();


    template <class T> void InitializeShapes(const char* apName);

    void Init();
}

// CombatMathUtilities::uiShapeTypeCounter: file-local in the original unit (with external linkage VC2012 reloads
// it after every store and memset); named by its address so the checker can bind it.
extern unsigned int uiShapeTypeCounter_f;

extern CombatMathUtilities::ShapeTypeInfo* CombatMathUtilities_pShapeDataArray;              // per shape type info
extern CombatMathUtilities::ShapePairFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;         // shape-pair dispatch table
extern CombatMathUtilities::ShapePairFunction** CombatMathUtilities_pCalculateDistanceFunctionArray;         // second shape-pair dispatch table

// src: PC_PDB_2019 0x1408ca090
void CombatMathUtilities::Init()
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x71), false, 0, 0);

    // The original's counter is file-local, so VC2012 rereads it only after calls; it is read into a local where the
    // game keeps it, as the extern copy here would otherwise be reread after every store.
    CombatMathUtilities_pCheckIntersectionFunctionArray = new ShapePairFunction*[uiShapeTypeCounter_f];
    ShapePairFunction** ppSecond = new ShapePairFunction*[uiShapeTypeCounter_f];
    unsigned int uiCount = uiShapeTypeCounter_f;
    CombatMathUtilities_pCalculateDistanceFunctionArray = ppSecond;
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        unsigned int uiSize = uiCount;
        CombatMathUtilities_pCheckIntersectionFunctionArray[i] = new ShapePairFunction[uiSize];
        ShapePairFunction* pSecond = new ShapePairFunction[uiShapeTypeCounter_f];
        uiSize = uiShapeTypeCounter_f;
        CombatMathUtilities_pCalculateDistanceFunctionArray[i] = pSecond;
        memset(CombatMathUtilities_pCheckIntersectionFunctionArray[i], 0, uiSize * sizeof(ShapePairFunction));
        memset(CombatMathUtilities_pCalculateDistanceFunctionArray[i], 0, uiSize * sizeof(ShapePairFunction));
        uiCount = uiSize;
    }

    CombatMathUtilities_pShapeDataArray = new ShapeTypeInfo[uiCount];
    memset(CombatMathUtilities_pShapeDataArray, 0, uiShapeTypeCounter_f * sizeof(ShapeTypeInfo));

    InitializeShapes<Point>("Point");
    InitializeShapes<Sphere>("Sphere");
    InitializeShapes<Capsule>("Capsule");
    InitializeShapes<Cone>("Cone");
    InitializeShapes<AABB>("AABB");
    InitializeShapes<Box>("Box");
    InitializeShapes<HalfSpace>("HalfSpace");
}
}   // namespace f4m_1408ca090

// @f4 0x14094ce60
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> >,CombatMathUtilities::Point>   combatmathutilities.cpp:1848
namespace f4m_14094ce70 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    float v = y * rhs.y;
    v += x * rhs.x;
    v += z * rhs.z;
    return v;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class Cone;
extern NiPoint3 CalculateSupport(const Cone &, const NiPoint3 &);
class Cone : public Shape {
public:
  struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
  } Segment;
  float fRadius1, fRadius2;
  NiPoint3 Support(const NiPoint3 &dir) const {
    return CalculateSupport(*this, dir);
  }
};
inline NiPoint3 CalculateSupport(const Cone &cone, const NiPoint3 &dir) {
  NiPoint3 radial = cone.Segment.Vector.cross(dir).cross(cone.Segment.Vector);
  radial.normalize();
  const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
  const NiPoint3 top =
      radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
  return dir.dot(top - base) < 0.f ? base : top;
}
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);
    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

extern NiPoint3 CombatMathUtilities_CalculateSupport(const SweptShape<SweptShape<Cone>> &,
                              const Point &, const NiPoint3 &);
template <>
// src: PC_PDB_2019 0x14094ce70
bool CheckIntersection<SweptShape<SweptShape<Cone>>, Point>(
    const SweptShape<SweptShape<Cone>> &arShape1, const Point &arShape2) {
  Simplex simplex;
  simplex.Push(CombatMathUtilities_CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_14094ce70

// @f4 0x140950080
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> >,CombatMathUtilities::Point>   combatmathutilities.cpp:1848
namespace f4m_140950090 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3 &pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }

  float dot(const NiPoint3 &rhs) const {
    float v = y * rhs.y;
    v += x * rhs.x;
    v += z * rhs.z;
    return v;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class HalfSpace;
extern NiPoint3 CalculateSupport(const HalfSpace &, const NiPoint3 &);
class HalfSpace : public Shape {
public:
  struct {
    NiPoint3 Normal;
    float fPosition;
  } m_Plane;
  NiPoint3 Point;
  NiPoint3 Support(const NiPoint3 &dir) const {
    return CalculateSupport(*this, dir);
  }
};
extern const NiPoint3 NiPoint3_UNIT_Z;
extern const float DAT_142d0fa00;

inline NiPoint3 CalculateSupport(const HalfSpace &space, const NiPoint3 &dir) {
  const NiPoint3 &n = space.m_Plane.Normal;
  if (dir.dot(n) < 0.f) {
    NiPoint3 delta = dir * (DAT_142d0fa00 / sqrtf(dir.dot(dir)));
    return space.Point + delta;
  }
  NiPoint3 right = n.UnitCross(NiPoint3_UNIT_Z);
  NiPoint3 forward = n.cross(right);
  forward.normalize();
  float r = dir.dot(right), f = dir.dot(forward);
  right *= (r > 0.f ? 1.f : r < 0.f ? -1.f : 0.f) * DAT_142d0fa00;
  forward *= (f > 0.f ? 1.f : f < 0.f ? -1.f : 0.f) * DAT_142d0fa00;
  return space.Point + right + forward;
}
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);
    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

extern NiPoint3 CombatMathUtilities_CalculateSupport_2(const SweptShape<SweptShape<HalfSpace>> &,
                              const Point &, const NiPoint3 &);
template <>
// src: PC_PDB_2019 0x140950090
bool CheckIntersection<SweptShape<SweptShape<HalfSpace>>, Point>(
    const SweptShape<SweptShape<HalfSpace>> &arShape1, const Point &arShape2) {
  Simplex simplex;
  simplex.Push(CombatMathUtilities_CalculateSupport_2(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140950090

// @f4 0x1409532a0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >,CombatMathUtilities::Point>   combatmathutilities.cpp:1848
namespace f4m_1409532b0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const {
    return NiPoint3(-x, -y, -z);
  }

};

namespace CombatMathUtilities {
class Point {
public:
    unsigned int shapeType;
    NiPoint3 Position;
    NiPoint3 Support(const NiPoint3&) const { return Position; }
};
template<class Shape> class SweptShape {
public:
    unsigned int shapeType;
    Shape mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = mShape.Support(dir);
        if (Translation.dot(dir) > 0.0f) v = v + Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x1409532b0
bool CheckIntersection<SweptShape<SweptShape<Point> >, Point>(const SweptShape<SweptShape<Point> > &arShape1, const Point &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = arShape1.Support(NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_1409532b0

// @f4 0x140956f00
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> > >   combatmathutilities.cpp:1848
namespace f4m_140956f10 {
// src: PC_PDB_2019 0x140956f10

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_3(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_3(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_3(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140956f10

// @f4 0x140957190
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> > >   combatmathutilities.cpp:1848
namespace f4m_1409571a0 {
// src: PC_PDB_2019 0x1409571a0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_4(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_2(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_4(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_4(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409571a0

// @f4 0x140957420
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> > >   combatmathutilities.cpp:1848
namespace f4m_140957430 {
// src: PC_PDB_2019 0x140957430

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_5(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_3(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_5(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_5(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140957430

// @f4 0x14095d220
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Box>,CombatMathUtilities::Point>   combatmathutilities.cpp:1848
namespace f4m_14095d230 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}
class Point : public Shape {
public:
    NiPoint3 m_Point;
    NiPoint3 Support(const NiPoint3&) const { return m_Point; }
};
template<class T> class SweptShape : public CombatMathUtilities::Shape {
public:
    T mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = CalculateSupport(mShape, dir);
        if (Translation.dot(dir) > 0.0f)
            v += Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14095d230
bool CheckIntersection<SweptShape<Box>, Point>(const SweptShape<Box> &arShape1, const Point &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = arShape1.Support(NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_14095d230

// @f4 0x1409626f0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone>,CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >   combatmathutilities.cpp:1848
namespace f4m_140962700 {
// src: PC_PDB_2019 0x140962700

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_6(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_4(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_6(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_6(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140962700

// @f4 0x140962980
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone>,CombatMathUtilities::AABB>   combatmathutilities.cpp:1848
namespace f4m_140962990 {
// src: PC_PDB_2019 0x140962990

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_7(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_5(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_7(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_7(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140962990

// @f4 0x140962c10
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone>,CombatMathUtilities::Box>   combatmathutilities.cpp:1848
namespace f4m_140962c20 {
// src: PC_PDB_2019 0x140962c20

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_8(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_6(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_8(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_8(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140962c20

// @f4 0x140962ea0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone>,CombatMathUtilities::Capsule>   combatmathutilities.cpp:1848
namespace f4m_140962eb0 {
// src: PC_PDB_2019 0x140962eb0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_9(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_7(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_9(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_9(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140962eb0

// @f4 0x140963130
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone>,CombatMathUtilities::Cone>   combatmathutilities.cpp:1848
namespace f4m_140963140 {
// src: PC_PDB_2019 0x140963140

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_10(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_8(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_10(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_10(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140963140

// @f4 0x1409633c0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone>,CombatMathUtilities::HalfSpace>   combatmathutilities.cpp:1848
namespace f4m_1409633d0 {
// src: PC_PDB_2019 0x1409633d0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_11(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_9(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_11(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_11(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409633d0

// @f4 0x140963650
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone>,CombatMathUtilities::Point>   combatmathutilities.cpp:1848
namespace f4m_140963660 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class Point : public Shape {
public:
    NiPoint3 m_Point;
    NiPoint3 Support(const NiPoint3&) const { return m_Point; }
};
template<class T> class SweptShape : public CombatMathUtilities::Shape {
public:
    T mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = CalculateSupport(mShape, dir);
        if (Translation.dot(dir) > 0.0f)
            v += Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140963660
bool CheckIntersection<SweptShape<Cone>, Point>(const SweptShape<Cone> &arShape1, const Point &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = arShape1.Support(NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_140963660

// @f4 0x1409639d0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> >   combatmathutilities.cpp:1848
namespace f4m_1409639e0 {
// src: PC_PDB_2019 0x1409639e0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_12(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_10(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_12(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_12(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409639e0

// @f4 0x140963c60
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> > >   combatmathutilities.cpp:1848
namespace f4m_140963c70 {
// src: PC_PDB_2019 0x140963c70

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_13(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_11(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_13(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_13(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140963c70

// @f4 0x140963ef0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Box> > >   combatmathutilities.cpp:1848
namespace f4m_140963f00 {
// src: PC_PDB_2019 0x140963f00

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_14(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_12(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_14(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_14(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140963f00

// @f4 0x140964180
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> > >   combatmathutilities.cpp:1848
namespace f4m_140964190 {
// src: PC_PDB_2019 0x140964190

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_15(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_13(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_15(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_15(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140964190

// @f4 0x140964410
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> > >   combatmathutilities.cpp:1848
namespace f4m_140964420 {
// src: PC_PDB_2019 0x140964420

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_16(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_14(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_16(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_16(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140964420

// @f4 0x1409646a0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> >   combatmathutilities.cpp:1848
namespace f4m_1409646b0 {
// src: PC_PDB_2019 0x1409646b0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_17(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_15(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_17(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_17(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409646b0

// @f4 0x140964930
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Point> > >   combatmathutilities.cpp:1848
namespace f4m_140964940 {
// src: PC_PDB_2019 0x140964940

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_18(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_16(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_18(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_18(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140964940

// @f4 0x140964bc0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> > >   combatmathutilities.cpp:1848
namespace f4m_140964bd0 {
// src: PC_PDB_2019 0x140964bd0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_19(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_17(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_19(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_19(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140964bd0

// @f4 0x140964e50
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> >   combatmathutilities.cpp:1848
namespace f4m_140964e60 {
// src: PC_PDB_2019 0x140964e60

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_20(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_18(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_20(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_20(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140964e60

// @f4 0x1409650e0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::SweptShape<CombatMathUtilities::Box> >   combatmathutilities.cpp:1848
namespace f4m_1409650f0 {
// src: PC_PDB_2019 0x1409650f0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_21(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_19(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_21(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_21(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409650f0

// @f4 0x140965370
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >   combatmathutilities.cpp:1848
namespace f4m_140965380 {
// src: PC_PDB_2019 0x140965380

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_22(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_20(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_22(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_22(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140965380

// @f4 0x140965600
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> >   combatmathutilities.cpp:1848
namespace f4m_140965610 {
// src: PC_PDB_2019 0x140965610

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_23(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_21(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_23(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_23(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140965610

// @f4 0x140965890
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >   combatmathutilities.cpp:1848
namespace f4m_1409658a0 {
// src: PC_PDB_2019 0x1409658a0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_24(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_22(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_24(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_24(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409658a0

// @f4 0x140965b20
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::AABB>   combatmathutilities.cpp:1848
namespace f4m_140965b30 {
// src: PC_PDB_2019 0x140965b30

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_25(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_23(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_25(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_25(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140965b30

// @f4 0x140965db0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::Box>   combatmathutilities.cpp:1848
namespace f4m_140965dc0 {
// src: PC_PDB_2019 0x140965dc0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_26(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_24(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_26(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_26(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140965dc0

// @f4 0x140966040
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::Capsule>   combatmathutilities.cpp:1848
namespace f4m_140966050 {
// src: PC_PDB_2019 0x140966050

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_27(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_25(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_27(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_27(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140966050

// @f4 0x1409662d0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::Cone>   combatmathutilities.cpp:1848
namespace f4m_1409662e0 {
// src: PC_PDB_2019 0x1409662e0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_28(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_26(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_28(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_28(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409662e0

// @f4 0x140966560
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::HalfSpace>   combatmathutilities.cpp:1848
namespace f4m_140966570 {
// src: PC_PDB_2019 0x140966570

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_29(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_27(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_29(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_29(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140966570

// @f4 0x1409667f0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace>,CombatMathUtilities::Point>   combatmathutilities.cpp:1848
namespace f4m_140966800 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= DAT_142d0fa00 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= DAT_142d0fa00 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}

class Point : public Shape {
public:
    NiPoint3 m_Point;
    NiPoint3 Support(const NiPoint3&) const { return m_Point; }
};
template<class T> class SweptShape : public CombatMathUtilities::Shape {
public:
    T mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = CalculateSupport(mShape, dir);
        if (Translation.dot(dir) > 0.0f)
            v += Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140966800
bool CheckIntersection<SweptShape<HalfSpace>, Point>(const SweptShape<HalfSpace> &arShape1, const Point &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = arShape1.Support(NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_140966800

// @f4 0x140966b70
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >   combatmathutilities.cpp:1848
namespace f4m_140966b80 {
// src: PC_PDB_2019 0x140966b80

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_30(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_28(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_30(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_30(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140966b80

// @f4 0x140966e00
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> > >   combatmathutilities.cpp:1848
namespace f4m_140966e10 {
// src: PC_PDB_2019 0x140966e10

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_31(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_29(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_31(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_31(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140966e10

// @f4 0x140967090
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Box> > >   combatmathutilities.cpp:1848
namespace f4m_1409670a0 {
// src: PC_PDB_2019 0x1409670a0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_32(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_30(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_32(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_32(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409670a0

// @f4 0x140967320
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> > >   combatmathutilities.cpp:1848
namespace f4m_140967330 {
// src: PC_PDB_2019 0x140967330

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_33(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_31(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_33(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_33(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140967330

// @f4 0x1409675b0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> > >   combatmathutilities.cpp:1848
namespace f4m_1409675c0 {
// src: PC_PDB_2019 0x1409675c0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_34(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_32(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_34(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_34(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409675c0

// @f4 0x140967840
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> > >   combatmathutilities.cpp:1848
namespace f4m_140967850 {
// src: PC_PDB_2019 0x140967850

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_35(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_33(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_35(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_35(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140967850

// @f4 0x140967ad0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Point> > >   combatmathutilities.cpp:1848
namespace f4m_140967ae0 {
// src: PC_PDB_2019 0x140967ae0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_36(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_34(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_36(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_36(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140967ae0

// @f4 0x140967d60
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> > >   combatmathutilities.cpp:1848
namespace f4m_140967d70 {
// src: PC_PDB_2019 0x140967d70

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_37(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_35(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_37(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_37(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140967d70

// @f4 0x140967ff0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> >   combatmathutilities.cpp:1848
namespace f4m_140968000 {
// src: PC_PDB_2019 0x140968000

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_38(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_36(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_38(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_38(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140968000

// @f4 0x140968280
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::Box> >   combatmathutilities.cpp:1848
namespace f4m_140968290 {
// src: PC_PDB_2019 0x140968290

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_39(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_37(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_39(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_39(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140968290

// @f4 0x140968510
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >   combatmathutilities.cpp:1848
namespace f4m_140968520 {
// src: PC_PDB_2019 0x140968520

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_40(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_38(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_40(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_40(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140968520

// @f4 0x1409687a0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> >   combatmathutilities.cpp:1848
namespace f4m_1409687b0 {
// src: PC_PDB_2019 0x1409687b0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_41(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_39(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_41(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_41(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409687b0

// @f4 0x140968a30
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> >   combatmathutilities.cpp:1848
namespace f4m_140968a40 {
// src: PC_PDB_2019 0x140968a40

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_42(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_40(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_42(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_42(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140968a40

// @f4 0x1409690a0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::Box>   combatmathutilities.cpp:1848
namespace f4m_1409690b0 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);

    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box &box, const NiPoint3 &direction) {
  NiPoint3 result = box.Center;
  for (int i = 0; i < 3; ++i) {
    const float *row = box.Orientation.m_pEntry[i];
    const NiPoint3 axis(row[0], row[1], row[2]);
    float projection = direction.dot(axis);
    float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
    result += axis * box.HalfExtents.component[i] * sign;
  }
  return result;
}
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  unsigned AddSlot() {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        sizeof(NiPoint3));
    functor.vtable = DAT_142c496c8;
    return index;
  }
  void Push(const NiPoint3 &p) {
    unsigned index = AddSlot();
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x1409690b0
bool CheckIntersection<SweptShape<Point>, Box>(
    const SweptShape<Point> &arShape1, const Box &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409690b0

// @f4 0x140969920
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::Cone>   combatmathutilities.cpp:1848
namespace f4m_140969930 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 operator+(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x += right.x;
    result.y += right.y;
    result.z += right.z;
    return result;
  }
  NiPoint3 Cross(const NiPoint3 &pt) const {
    return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
  }
  void Unitize() {
    float fLength = sqrtf(x * x + y * y + z * z);
    if (fLength > 1e-06f) {
      float fRecip = 1.0f / fLength;
      x *= fRecip;
      y *= fRecip;
      z *= fRecip;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);

    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection) {
  const NiPoint3 &axis = arCone.Segment.Direction;
  NiPoint3 side = axis.Cross(arDirection).Cross(axis);
  side.Unitize();
  NiPoint3 bottom = arCone.Segment.Start + side * arCone.fRadius1;
  NiPoint3 top = arCone.Segment.Start + axis + side * arCone.fRadius2;
  return (top - bottom).dot(arDirection) >= 0.0f ? top : bottom;
}
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  unsigned AddSlot() {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        sizeof(NiPoint3));
    functor.vtable = DAT_142c496c8;
    return index;
  }
  void Push(const NiPoint3 &p) {
    unsigned index = AddSlot();
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140969930
bool CheckIntersection<SweptShape<Point>, Cone>(
    const SweptShape<Point> &arShape1, const Cone &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140969930

// @f4 0x140969ce0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::HalfSpace>   combatmathutilities.cpp:1848
namespace f4m_140969cf0 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 operator+(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x += right.x;
    result.y += right.y;
    result.z += right.z;
    return result;
  }
  NiPoint3 Cross(const NiPoint3 &pt) const {
    return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
  }
  NiPoint3 UnitCross(const NiPoint3 &pt) const {
    NiPoint3 cross = Cross(pt);
    cross.Unitize();
    return cross;
  }
  void Unitize() {
    float fLength = sqrtf(x * x + y * y + z * z);
    if (fLength > 1e-06f) {
      float fRecip = 1.0f / fLength;
      x *= fRecip;
      y *= fRecip;
      z *= fRecip;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};
extern NiPoint3 NiPoint3_ZERO;
extern NiPoint3 NiPoint3_UNIT_Z;
extern float DAT_142d0fa00;
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);

    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
inline float Sign(float afValue) {
  return afValue > 0.0f ? 1.0f : afValue < 0.0f ? -1.0f : 0.0f;
}
inline NiPoint3 CalculateSupport(const HalfSpace &arHalfSpace, const NiPoint3 &arDirection) {
  NiPoint3 result = NiPoint3_ZERO;
  const NiPoint3 &normal = arHalfSpace.m_PlaneNormal;
  if (!(arDirection.dot(normal) >= 0.0f)) {
    result = arHalfSpace.Point + arDirection * (DAT_142d0fa00 / sqrtf(arDirection.dot(arDirection)));
  } else {
    NiPoint3 tangent = normal.UnitCross(NiPoint3_UNIT_Z);
    NiPoint3 bitangent = normal.Cross(tangent);
    bitangent.Unitize();
    result = arHalfSpace.Point + tangent * (Sign(arDirection.dot(tangent)) * DAT_142d0fa00) +
             bitangent * (Sign(arDirection.dot(bitangent)) * DAT_142d0fa00);
  }
  return result;
}
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  unsigned AddSlot() {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        sizeof(NiPoint3));
    functor.vtable = DAT_142c496c8;
    return index;
  }
  void Push(const NiPoint3 &p) {
    unsigned index = AddSlot();
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140969cf0
bool CheckIntersection<SweptShape<Point>, HalfSpace>(
    const SweptShape<Point> &arShape1, const HalfSpace &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140969cf0

// @f4 0x14096a0a0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::Point>   combatmathutilities.cpp:1848
namespace f4m_14096a0b0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class Point : public Shape {
public:
    NiPoint3 m_Point;
    NiPoint3 Support(const NiPoint3&) const { return m_Point; }
};
template<class T> class SweptShape : public CombatMathUtilities::Shape {
public:
    T mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = mShape.Support(dir);
        if (Translation.dot(dir) > 0.0f)
            v += Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14096a0b0
bool CheckIntersection<SweptShape<Point>, Point>(const SweptShape<Point> &arShape1, const Point &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = arShape1.Support(NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_14096a0b0

// @f4 0x14096a470
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>,CombatMathUtilities::Sphere>   combatmathutilities.cpp:1848
namespace f4m_14096a480 {
// src: PC_PDB_2019 0x14096a480

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_43(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_41(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_43(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_43(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096a480

// @f4 0x14096a700
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> > >   combatmathutilities.cpp:1848
namespace f4m_14096a710 {
// src: PC_PDB_2019 0x14096a710

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_44(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_42(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_44(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_44(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096a710

// @f4 0x14096a990
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Box> > >   combatmathutilities.cpp:1848
namespace f4m_14096a9a0 {
// src: PC_PDB_2019 0x14096a9a0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_45(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_43(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_45(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_45(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096a9a0

// @f4 0x14096ac20
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> > >   combatmathutilities.cpp:1848
namespace f4m_14096ac30 {
// src: PC_PDB_2019 0x14096ac30

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_46(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_44(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_46(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_46(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096ac30

// @f4 0x14096aeb0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> > >   combatmathutilities.cpp:1848
namespace f4m_14096aec0 {
// src: PC_PDB_2019 0x14096aec0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_47(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_45(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_47(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_47(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096aec0

// @f4 0x14096b140
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> > >   combatmathutilities.cpp:1848
namespace f4m_14096b150 {
// src: PC_PDB_2019 0x14096b150

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_48(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_46(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_48(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_48(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096b150

// @f4 0x14096b3d0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Point> > >   combatmathutilities.cpp:1848
namespace f4m_14096b3e0 {
// src: PC_PDB_2019 0x14096b3e0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_49(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_47(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_49(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_49(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096b3e0

// @f4 0x14096b660
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> > >   combatmathutilities.cpp:1848
namespace f4m_14096b670 {
// src: PC_PDB_2019 0x14096b670

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_50(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_48(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_50(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_50(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096b670

// @f4 0x14096b8f0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> >   combatmathutilities.cpp:1848
namespace f4m_14096b900 {
// src: PC_PDB_2019 0x14096b900

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_51(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_49(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_51(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_51(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096b900

// @f4 0x14096bb80
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::SweptShape<CombatMathUtilities::Box> >   combatmathutilities.cpp:1848
namespace f4m_14096bb90 {
// src: PC_PDB_2019 0x14096bb90

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_52(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_50(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_52(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_52(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096bb90

// @f4 0x14096be10
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >   combatmathutilities.cpp:1848
namespace f4m_14096be20 {
// src: PC_PDB_2019 0x14096be20

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_53(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_51(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_53(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_53(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096be20

// @f4 0x14096c0a0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> >   combatmathutilities.cpp:1848
namespace f4m_14096c0b0 {
// src: PC_PDB_2019 0x14096c0b0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_54(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_52(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_54(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_54(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096c0b0

// @f4 0x14096c330
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> >   combatmathutilities.cpp:1848
namespace f4m_14096c340 {
// src: PC_PDB_2019 0x14096c340

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_55(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_53(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_55(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_55(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096c340

// @f4 0x14096c5c0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >   combatmathutilities.cpp:1848
namespace f4m_14096c5d0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class AABB : public Shape {
public:
    NiPoint3 Min, Max;
    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(dir.x > 0.0f ? Max.x : Min.x,
                        dir.y > 0.0f ? Max.y : Min.y,
                        dir.z > 0.0f ? Max.z : Min.z);
    }
};
class Point : public Shape {
public:
    NiPoint3 m_Point;
    NiPoint3 Support(const NiPoint3&) const { return m_Point; }
};
template<class T> class SweptShape : public CombatMathUtilities::Shape {
public:
    T mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = mShape.Support(dir);
        if (Translation.dot(dir) > 0.0f)
            v += Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
extern NiPoint3 CombatMathUtilities_CalculateSupport_56(const AABB &, const SweptShape<Point> &, const NiPoint3 &);
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14096c5d0
bool CheckIntersection<AABB, SweptShape<Point> >(const AABB &arShape1, const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(CombatMathUtilities_CalculateSupport_56(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_14096c5d0

// @f4 0x14096c9c0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::Box>   combatmathutilities.cpp:1848
namespace f4m_14096c9d0 {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

class AABB : public Shape {
public:
    NiPoint3 Min, Max;
    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(dir.x > 0.0f ? Max.x : Min.x,
                        dir.y > 0.0f ? Max.y : Min.y,
                        dir.z > 0.0f ? Max.z : Min.z);
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> NiPoint3 CalculateSupport(const A &arShape1, const B &arShape2, const NiPoint3 &dir) {
  NiPoint3 a = arShape1.Support(dir);
  NiPoint3 b = CalculateSupport(arShape2, -dir);
  return a - b;
}
}

bool CombatMathUtilities_CheckIntersection_54(const CombatMathUtilities::AABB &arShape1, const CombatMathUtilities::Box &arShape2) {
  using CombatMathUtilities::CalculateSupport;
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}   // namespace f4m_14096c9d0

// @f4 0x14096d1a0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::Cone>   combatmathutilities.cpp:1848
namespace f4m_14096d1b0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class AABB : public Shape {
public:
    NiPoint3 Min, Max;
    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(dir.x > 0.0f ? Max.x : Min.x,
                        dir.y > 0.0f ? Max.y : Min.y,
                        dir.z > 0.0f ? Max.z : Min.z);
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> NiPoint3 CalculateSupport(const A &arShape1, const B &arShape2, const NiPoint3 &dir) {
  NiPoint3 a = arShape1.Support(dir);
  NiPoint3 b = CalculateSupport(arShape2, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14096d1b0
bool CheckIntersection<AABB, Cone>(const AABB &arShape1, const Cone &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_14096d1b0

// @f4 0x14096d510
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::HalfSpace>   combatmathutilities.cpp:1848
namespace f4m_14096d520 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= DAT_142d0fa00 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= DAT_142d0fa00 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}

class AABB : public Shape {
public:
    NiPoint3 Min, Max;
    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(dir.x > 0.0f ? Max.x : Min.x,
                        dir.y > 0.0f ? Max.y : Min.y,
                        dir.z > 0.0f ? Max.z : Min.z);
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> NiPoint3 CalculateSupport(const A &arShape1, const B &arShape2, const NiPoint3 &dir) {
  NiPoint3 a = arShape1.Support(dir);
  NiPoint3 b = CalculateSupport(arShape2, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14096d520
bool CheckIntersection<AABB, HalfSpace>(const AABB &arShape1, const HalfSpace &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_14096d520

// @f4 0x14096d880
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::Box>   combatmathutilities.cpp:1848
namespace f4m_14096d890 {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= DAT_142d0fa00 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= DAT_142d0fa00 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
}

bool CombatMathUtilities_CheckIntersection_55(const CombatMathUtilities::Box &arShape1, const CombatMathUtilities::Box &arShape2) {
  using CombatMathUtilities::CalculateSupport;
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}   // namespace f4m_14096d890

// @f4 0x14096dbf0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> > >   combatmathutilities.cpp:1848
namespace f4m_14096dc00 {
// src: PC_PDB_2019 0x14096dc00

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_57(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_56(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_57(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_57(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096dc00

// @f4 0x14096de80
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Box> > >   combatmathutilities.cpp:1848
namespace f4m_14096de90 {
// src: PC_PDB_2019 0x14096de90

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_58(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_57(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_58(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_58(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096de90

// @f4 0x14096e110
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> > >   combatmathutilities.cpp:1848
namespace f4m_14096e120 {
// src: PC_PDB_2019 0x14096e120

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_59(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_58(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_59(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_59(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096e120

// @f4 0x14096e3a0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> > >   combatmathutilities.cpp:1848
namespace f4m_14096e3b0 {
// src: PC_PDB_2019 0x14096e3b0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_60(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_59(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_60(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_60(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096e3b0

// @f4 0x14096e630
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> > >   combatmathutilities.cpp:1848
namespace f4m_14096e640 {
// src: PC_PDB_2019 0x14096e640

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_61(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_60(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_61(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_61(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096e640

// @f4 0x14096e8c0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Point> > >   combatmathutilities.cpp:1848
namespace f4m_14096e8d0 {
// src: PC_PDB_2019 0x14096e8d0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_62(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_61(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_62(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_62(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096e8d0

// @f4 0x14096eb50
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> > >   combatmathutilities.cpp:1848
namespace f4m_14096eb60 {
// src: PC_PDB_2019 0x14096eb60

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_63(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_62(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_63(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_63(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096eb60

// @f4 0x14096ede0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> >   combatmathutilities.cpp:1848
namespace f4m_14096edf0 {
// src: PC_PDB_2019 0x14096edf0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_64(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_63(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_64(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_64(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096edf0

// @f4 0x14096f070
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::SweptShape<CombatMathUtilities::Box> >   combatmathutilities.cpp:1848
namespace f4m_14096f080 {
// src: PC_PDB_2019 0x14096f080

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_65(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_64(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_65(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_65(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096f080

// @f4 0x14096f300
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >   combatmathutilities.cpp:1848
namespace f4m_14096f310 {
// src: PC_PDB_2019 0x14096f310

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_66(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_65(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_66(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_66(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096f310

// @f4 0x14096f590
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> >   combatmathutilities.cpp:1848
namespace f4m_14096f5a0 {
// src: PC_PDB_2019 0x14096f5a0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_67(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_66(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_67(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_67(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096f5a0

// @f4 0x14096f820
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> >   combatmathutilities.cpp:1848
namespace f4m_14096f830 {
// src: PC_PDB_2019 0x14096f830

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_68(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_67(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_68(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_68(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14096f830

// @f4 0x14096fab0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >   combatmathutilities.cpp:1848
namespace f4m_14096fac0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct LineSegment {
  NiPoint3 Start, Vector;
  float fSquaredLength;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone &cone, const NiPoint3 &direction) {
  NiPoint3 radial =
      cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
  radial.normalize();
  const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
  const NiPoint3 top =
      radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
  return direction.dot(top - base) < 0.0f ? base : top;
}
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * (&box.HalfExtents.x)[i] * sign;
    }
    return result;
}
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);
    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}

} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

// src: PC_PDB_2019 0x14096fac0
template <>
bool CheckIntersection<Box, SweptShape<Point>>(
    const Box &arShape1, const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_14096fac0

// @f4 0x14096fe70
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::AABB>   combatmathutilities.cpp:1848
namespace f4m_14096fe80 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box &box, const NiPoint3 &direction) {
  NiPoint3 result = box.Center;
  for (int i = 0; i < 3; ++i) {
    const float *row = box.Orientation.m_pEntry[i];
    const NiPoint3 axis(row[0], row[1], row[2]);
    float projection = direction.dot(axis);
    float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
    result += axis * box.HalfExtents.component[i] * sign;
  }
  return result;
}

class AABB : public Shape {
public:
  NiPoint3 Min, Max;
  NiPoint3 Support(const NiPoint3 &dir) const {
    return NiPoint3(dir.x > 0.0f ? Max.x : Min.x, dir.y > 0.0f ? Max.y : Min.y,
                    dir.z > 0.0f ? Max.z : Min.z);
  }
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14096fe80
bool CheckIntersection<Box, AABB>(const Box &arShape1, const AABB &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = CalculateSupport(arShape1, NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 sup1 = CalculateSupport(arShape1, dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_14096fe80

// @f4 0x1409706b0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::Cone>   combatmathutilities.cpp:1848
namespace f4m_1409706c0 {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= DAT_142d0fa00 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= DAT_142d0fa00 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
}

bool CombatMathUtilities_CheckIntersection_68(const CombatMathUtilities::Box &arShape1, const CombatMathUtilities::Cone &arShape2) {
  using CombatMathUtilities::CalculateSupport;
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}   // namespace f4m_1409706c0

// @f4 0x140970a20
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::HalfSpace>   combatmathutilities.cpp:1848
namespace f4m_140970a30 {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= DAT_142d0fa00 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= DAT_142d0fa00 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140970a30
bool CheckIntersection<Box, HalfSpace>(const Box &arShape1, const HalfSpace &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_140970a30

// @f4 0x140971310
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> > >   combatmathutilities.cpp:1848
namespace f4m_140971320 {
// src: PC_PDB_2019 0x140971320

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_69(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_69(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_69(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_69(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140971320

// @f4 0x1409715a0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Box> > >   combatmathutilities.cpp:1848
namespace f4m_1409715b0 {
// src: PC_PDB_2019 0x1409715b0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_70(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_70(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_70(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_70(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409715b0

// @f4 0x140971830
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> > >   combatmathutilities.cpp:1848
namespace f4m_140971840 {
// src: PC_PDB_2019 0x140971840

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_71(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_71(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_71(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_71(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140971840

// @f4 0x140971ac0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> > >   combatmathutilities.cpp:1848
namespace f4m_140971ad0 {
// src: PC_PDB_2019 0x140971ad0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_72(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_72(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_72(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_72(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140971ad0

// @f4 0x140971d50
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> > >   combatmathutilities.cpp:1848
namespace f4m_140971d60 {
// src: PC_PDB_2019 0x140971d60

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_73(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_73(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_73(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_73(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140971d60

// @f4 0x140971fe0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Point> > >   combatmathutilities.cpp:1848
namespace f4m_140971ff0 {
// src: PC_PDB_2019 0x140971ff0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_74(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_74(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_74(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_74(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140971ff0

// @f4 0x140972270
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> > >   combatmathutilities.cpp:1848
namespace f4m_140972280 {
// src: PC_PDB_2019 0x140972280

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_75(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_75(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_75(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_75(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140972280

// @f4 0x140972500
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> >   combatmathutilities.cpp:1848
namespace f4m_140972510 {
// src: PC_PDB_2019 0x140972510

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_76(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_76(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_76(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_76(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140972510

// @f4 0x140972790
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::Box> >   combatmathutilities.cpp:1848
namespace f4m_1409727a0 {
// src: PC_PDB_2019 0x1409727a0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_77(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_77(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_77(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_77(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409727a0

// @f4 0x140972a20
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> >   combatmathutilities.cpp:1848
namespace f4m_140972a30 {
// src: PC_PDB_2019 0x140972a30

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_78(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_78(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_78(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_78(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140972a30

// @f4 0x140972cb0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> >   combatmathutilities.cpp:1848
namespace f4m_140972cc0 {
// src: PC_PDB_2019 0x140972cc0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_79(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_79(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_79(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_79(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140972cc0

// @f4 0x140973410
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> >   combatmathutilities.cpp:1848
namespace f4m_140973420 {
// src: PC_PDB_2019 0x140973420

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_80(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_80(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_80(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_80(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140973420

// @f4 0x140974d40
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::Cone>   combatmathutilities.cpp:1848
namespace f4m_140974d50 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B> inline NiPoint3 CalculateSupport(const A &arShape1, const B &arShape2, const NiPoint3 &dir) {
  NiPoint3 a = CalculateSupport(arShape1, dir);
  NiPoint3 b = CalculateSupport(arShape2, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140974d50
bool CheckIntersection<Cone, Cone>(const Cone &arShape1, const Cone &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_140974d50

// @f4 0x1409750b0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> > >   combatmathutilities.cpp:1848
namespace f4m_1409750c0 {
// src: PC_PDB_2019 0x1409750c0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_81(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_81(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_81(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_81(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409750c0

// @f4 0x140975340
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Box> > >   combatmathutilities.cpp:1848
namespace f4m_140975350 {
// src: PC_PDB_2019 0x140975350

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_82(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_82(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_82(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_82(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140975350

// @f4 0x1409755d0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> > >   combatmathutilities.cpp:1848
namespace f4m_1409755e0 {
// src: PC_PDB_2019 0x1409755e0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_83(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_83(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_83(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_83(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409755e0

// @f4 0x140975860
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> > >   combatmathutilities.cpp:1848
namespace f4m_140975870 {
// src: PC_PDB_2019 0x140975870

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_84(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_84(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_84(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_84(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140975870

// @f4 0x140975af0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> > >   combatmathutilities.cpp:1848
namespace f4m_140975b00 {
// src: PC_PDB_2019 0x140975b00

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_85(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_85(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_85(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_85(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140975b00

// @f4 0x140975d80
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Point> > >   combatmathutilities.cpp:1848
namespace f4m_140975d90 {
// src: PC_PDB_2019 0x140975d90

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_86(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_86(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_86(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_86(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140975d90

// @f4 0x140976010
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> > >   combatmathutilities.cpp:1848
namespace f4m_140976020 {
// src: PC_PDB_2019 0x140976020

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_87(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_87(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_87(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_87(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140976020

// @f4 0x1409762a0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> >   combatmathutilities.cpp:1848
namespace f4m_1409762b0 {
// src: PC_PDB_2019 0x1409762b0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_88(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_88(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_88(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_88(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409762b0

// @f4 0x140976530
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::SweptShape<CombatMathUtilities::Box> >   combatmathutilities.cpp:1848
namespace f4m_140976540 {
// src: PC_PDB_2019 0x140976540

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_89(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_89(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_89(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_89(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140976540

// @f4 0x1409767c0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >   combatmathutilities.cpp:1848
namespace f4m_1409767d0 {
// src: PC_PDB_2019 0x1409767d0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_90(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_90(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_90(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_90(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409767d0

// @f4 0x140976a50
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> >   combatmathutilities.cpp:1848
namespace f4m_140976a60 {
// src: PC_PDB_2019 0x140976a60

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_91(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_91(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_91(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_91(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140976a60

// @f4 0x140976ce0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> >   combatmathutilities.cpp:1848
namespace f4m_140976cf0 {
// src: PC_PDB_2019 0x140976cf0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_92(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_92(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_92(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_92(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140976cf0

// @f4 0x140976f70
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >   combatmathutilities.cpp:1848
namespace f4m_140976f80 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct LineSegment {
  NiPoint3 Start, Vector;
  float fSquaredLength;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone &cone, const NiPoint3 &direction) {
  NiPoint3 radial =
      cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
  radial.normalize();
  const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
  const NiPoint3 top =
      radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
  return direction.dot(top - base) < 0.0f ? base : top;
}
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);
    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}

} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

// src: PC_PDB_2019 0x140976f80
template <>
bool CheckIntersection<Cone, SweptShape<Point>>(
    const Cone &arShape1, const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140976f80

// @f4 0x140977330
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::AABB>   combatmathutilities.cpp:1848
namespace f4m_140977340 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class AABB : public Shape {
public:
    NiPoint3 Min, Max;
    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(dir.x > 0.0f ? Max.x : Min.x,
                        dir.y > 0.0f ? Max.y : Min.y,
                        dir.z > 0.0f ? Max.z : Min.z);
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140977340
bool CheckIntersection<Cone, AABB>(const Cone &arShape1, const AABB &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = CalculateSupport(arShape1, NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = CalculateSupport(arShape1, dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_140977340

// @f4 0x1409776b0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::Box>   combatmathutilities.cpp:1848
namespace f4m_1409776c0 {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x1409776c0
bool CheckIntersection<Cone, Box>(const Cone &arShape1, const Box &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_1409776c0

// @f4 0x140977ee0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::HalfSpace>   combatmathutilities.cpp:1848
namespace f4m_140977ef0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= DAT_142d0fa00 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= DAT_142d0fa00 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140977ef0
bool CheckIntersection<Cone, HalfSpace>(const Cone &arShape1, const HalfSpace &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_140977ef0

// @f4 0x140978630
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::HalfSpace>   combatmathutilities.cpp:1848
namespace f4m_140978640 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= DAT_142d0fa00 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= DAT_142d0fa00 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}


}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140978640
bool CheckIntersection<HalfSpace, HalfSpace>(const HalfSpace &arShape1, const HalfSpace &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_140978640

// @f4 0x1409789a0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> > >   combatmathutilities.cpp:1848
namespace f4m_1409789b0 {
// src: PC_PDB_2019 0x1409789b0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_93(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_93(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_93(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_93(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409789b0

// @f4 0x140978c30
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Box> > >   combatmathutilities.cpp:1848
namespace f4m_140978c40 {
// src: PC_PDB_2019 0x140978c40

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_94(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_94(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_94(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_94(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140978c40

// @f4 0x140978ec0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> > >   combatmathutilities.cpp:1848
namespace f4m_140978ed0 {
// src: PC_PDB_2019 0x140978ed0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_95(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_95(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_95(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_95(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140978ed0

// @f4 0x140979150
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> > >   combatmathutilities.cpp:1848
namespace f4m_140979160 {
// src: PC_PDB_2019 0x140979160

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_96(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_96(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_96(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_96(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140979160

// @f4 0x1409793e0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> > >   combatmathutilities.cpp:1848
namespace f4m_1409793f0 {
// src: PC_PDB_2019 0x1409793f0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_97(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_97(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_97(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_97(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_1409793f0

// @f4 0x140979670
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Point> > >   combatmathutilities.cpp:1848
namespace f4m_140979680 {
// src: PC_PDB_2019 0x140979680

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_98(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_98(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_98(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_98(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140979680

// @f4 0x140979900
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> > >   combatmathutilities.cpp:1848
namespace f4m_140979910 {
// src: PC_PDB_2019 0x140979910

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_99(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_99(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_99(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_99(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140979910

// @f4 0x140979b90
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> >   combatmathutilities.cpp:1848
namespace f4m_140979ba0 {
// src: PC_PDB_2019 0x140979ba0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_100(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_100(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_100(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_100(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140979ba0

// @f4 0x140979e20
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::SweptShape<CombatMathUtilities::Box> >   combatmathutilities.cpp:1848
namespace f4m_140979e30 {
// src: PC_PDB_2019 0x140979e30

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_101(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_101(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_101(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_101(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_140979e30

// @f4 0x14097a0b0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >   combatmathutilities.cpp:1848
namespace f4m_14097a0c0 {
// src: PC_PDB_2019 0x14097a0c0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_102(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_102(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_102(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_102(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097a0c0

// @f4 0x14097a340
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> >   combatmathutilities.cpp:1848
namespace f4m_14097a350 {
// src: PC_PDB_2019 0x14097a350

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_103(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_103(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_103(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_103(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097a350

// @f4 0x14097a5d0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> >   combatmathutilities.cpp:1848
namespace f4m_14097a5e0 {
// src: PC_PDB_2019 0x14097a5e0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_104(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_104(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_104(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_104(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097a5e0

// @f4 0x14097a860
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >   combatmathutilities.cpp:1848
namespace f4m_14097a870 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct LineSegment {
  NiPoint3 Start, Vector;
  float fSquaredLength;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone &cone, const NiPoint3 &direction) {
  NiPoint3 radial =
      cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
  radial.normalize();
  const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
  const NiPoint3 top =
      radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
  return direction.dot(top - base) < 0.0f ? base : top;
}
struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 UnitCross(const NiPoint3& a, const NiPoint3& b) {
    NiPoint3 result = a.cross(b);
    result.normalize();
    return result;
}
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = UnitCross(plane.m_Plane.Normal, NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= DAT_142d0fa00 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= DAT_142d0fa00 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);
    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}

} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

// src: PC_PDB_2019 0x14097a870
template <>
bool CheckIntersection<HalfSpace, SweptShape<Point>>(
    const HalfSpace &arShape1, const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_14097a870

// @f4 0x14097ac20
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::AABB>   combatmathutilities.cpp:1848
namespace f4m_14097ac30 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= DAT_142d0fa00 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= DAT_142d0fa00 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}

class AABB : public Shape {
public:
    NiPoint3 Min, Max;
    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(dir.x > 0.0f ? Max.x : Min.x,
                        dir.y > 0.0f ? Max.y : Min.y,
                        dir.z > 0.0f ? Max.z : Min.z);
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14097ac30
bool CheckIntersection<HalfSpace, AABB>(const HalfSpace &arShape1, const AABB &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = CalculateSupport(arShape1, NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = CalculateSupport(arShape1, dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_14097ac30

// @f4 0x14097afa0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::Box>   combatmathutilities.cpp:1848
namespace f4m_14097afb0 {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= DAT_142d0fa00 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= DAT_142d0fa00 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
}

bool CombatMathUtilities_CheckIntersection_105(const CombatMathUtilities::HalfSpace &arShape1, const CombatMathUtilities::Box &arShape2) {
  using CombatMathUtilities::CalculateSupport;
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}   // namespace f4m_14097afb0

// @f4 0x14097b7d0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::Cone>   combatmathutilities.cpp:1848
namespace f4m_14097b7e0 {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= DAT_142d0fa00 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= DAT_142d0fa00 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
}

bool CombatMathUtilities_CheckIntersection_106(const CombatMathUtilities::HalfSpace &arShape1, const CombatMathUtilities::Cone &arShape2) {
  using CombatMathUtilities::CalculateSupport;
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}   // namespace f4m_14097b7e0

// @f4 0x14097bb40
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::Point>   combatmathutilities.cpp:1848
namespace f4m_14097bb50 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14097bb50
bool CheckIntersection<Point, Point>(const Point &arShape1,
                                     const Point &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = arShape1.Support(NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_14097bb50

// @f4 0x14097bdd0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> > >   combatmathutilities.cpp:1848
namespace f4m_14097bde0 {
// src: PC_PDB_2019 0x14097bde0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_105(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_107(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_105(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_105(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097bde0

// @f4 0x14097c060
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Box> > >   combatmathutilities.cpp:1848
namespace f4m_14097c070 {
// src: PC_PDB_2019 0x14097c070

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_106(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_108(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_106(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_106(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097c070

// @f4 0x14097c2f0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> > >   combatmathutilities.cpp:1848
namespace f4m_14097c300 {
// src: PC_PDB_2019 0x14097c300

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_107(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_109(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_107(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_107(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097c300

// @f4 0x14097c580
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> > >   combatmathutilities.cpp:1848
namespace f4m_14097c590 {
// src: PC_PDB_2019 0x14097c590

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_108(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_110(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_108(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_108(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097c590

// @f4 0x14097c810
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> > >   combatmathutilities.cpp:1848
namespace f4m_14097c820 {
// src: PC_PDB_2019 0x14097c820

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_109(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_111(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_109(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_109(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097c820

// @f4 0x14097caa0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Point> > >   combatmathutilities.cpp:1848
namespace f4m_14097cab0 {
// src: PC_PDB_2019 0x14097cab0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_110(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_112(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_110(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_110(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097cab0

// @f4 0x14097cd30
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> > >   combatmathutilities.cpp:1848
namespace f4m_14097cd40 {
// src: PC_PDB_2019 0x14097cd40

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_111(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_113(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_111(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_111(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097cd40

// @f4 0x14097cfc0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> >   combatmathutilities.cpp:1848
namespace f4m_14097cfd0 {
// src: PC_PDB_2019 0x14097cfd0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_112(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_114(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_112(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_112(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097cfd0

// @f4 0x14097d250
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::Box> >   combatmathutilities.cpp:1848
namespace f4m_14097d260 {
// src: PC_PDB_2019 0x14097d260

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_113(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_115(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_113(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_113(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097d260

// @f4 0x14097d4e0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >   combatmathutilities.cpp:1848
namespace f4m_14097d4f0 {
// src: PC_PDB_2019 0x14097d4f0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_114(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_116(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_114(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_114(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097d4f0

// @f4 0x14097d770
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> >   combatmathutilities.cpp:1848
namespace f4m_14097d780 {
// src: PC_PDB_2019 0x14097d780

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_115(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_117(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_115(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_115(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097d780

// @f4 0x14097da00
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> >   combatmathutilities.cpp:1848
namespace f4m_14097da10 {
// src: PC_PDB_2019 0x14097da10

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_116(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_118(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_116(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_116(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097da10

// @f4 0x14097dc90
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >   combatmathutilities.cpp:1848
namespace f4m_14097dca0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class Point : public Shape {
public:
    NiPoint3 m_Point;
    NiPoint3 Support(const NiPoint3&) const { return m_Point; }
};
template<class T> class SweptShape : public CombatMathUtilities::Shape {
public:
    T mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = mShape.Support(dir);
        if (Translation.dot(dir) > 0.0f)
            v += Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
extern NiPoint3 CombatMathUtilities_CalculateSupport_117(const Point &, const SweptShape<Point> &, const NiPoint3 &);
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14097dca0
bool CheckIntersection<Point, SweptShape<Point> >(const Point &arShape1, const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(CombatMathUtilities_CalculateSupport_117(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_14097dca0

// @f4 0x14097e070
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Sphere,CombatMathUtilities::Sphere>   combatmathutilities.cpp:1848
namespace f4m_14097e080 {
// src: PC_PDB_2019 0x14097e080

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_118(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_119(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_118(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_118(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace f4m_14097e080

// @f4 0x1409b33c0
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::RemoveAt   bstarray.inl:1076
namespace f4m_1409b33d0 {
// src: PC_PDB_2019 0x1409b33d0

// Private stand-ins until include/ has the types.

namespace CombatMathUtilities
{
// src: PDB 1.10.155 (the size, 0xA0)
class GenericShape
{
public:
    uint8_t unknown000[0xA0];
};
}

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, end, GetIndex, Remove and RemoveAt with
// their parameters); the inline members with their bodies as the template defines them; an empty array gives a null
// iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany);

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<CombatMathUtilities::GenericShape> BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::RemoveAt(
    BSTArrayIterator<CombatMathUtilities::GenericShape> aWhere)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    Remove(uiIndex, 1);
    if (QEmpty())
        return end();
    return BSTArrayIterator<CombatMathUtilities::GenericShape>(static_cast<CombatMathUtilities::GenericShape*>(QBuffer()) + uiIndex);
}
}   // namespace f4m_1409b33d0
