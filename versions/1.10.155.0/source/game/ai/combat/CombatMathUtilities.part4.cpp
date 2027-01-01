#include "f4_common.h"
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include <float.h>
#include <new>

// @f4 0x1408decf0
// CombatMathUtilities::CalculateDistance<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> >,CombatMathUtilities::Point>   combatmathutilities.cpp:1935
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408ded00 {
// CombatMathUtilities::CalculateDistance<SweptShape<SweptShape<Cone>>,Point>: GJK distance between a twice swept cone and a point.
// Builds on earlier contributors' GJK recipes for this file (Box/AABB, Cone/AABB, Cone/Capsule, SweptShape<AABB>/Box):
// noalias UpdateClosestPoint declaration, support results named before subtracting. Length here is sqrtf(Dot(a, a)).
// The Minkowski support CalculateSupport<First,Second>(a, b, d) is the real template (its SweptShape<Box>,Point instance
// matches its own address 0x140930520 on a local pack); here the first push copies straight from its returned value.
// Builds on the matched SweptShape<Cone>,Point twin 0x1408fc490 of the same file.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;
extern const float DAT_142c4b190;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Cone : public ShapeT<Cone> {
public:
  LineSegment Segment;
  float fRadius1;
  float fRadius2;
};

class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cb980
NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }

template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
// src: PC_PDB_2019 0x140926010
NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}

// Q14: loop-site twin of the double swept support. The game inlines it in the GJK loop with the direction kept in
// registers: the Cone call gets its own temporary copy, the inner sweep's Dot reads the direction (its y term from the
// translation member directly), the outer sweep multiplies it in place by its translation (statement order, Q14).
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<SweptShape<Cone> > &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kDir = -arDirection;
  NiPoint3 kSupport = CalculateSupport(arShape.mShape.mShape, NiPoint3(kDir));
  NiPoint3 kT1;
  kT1.y = arShape.mShape.Translation.y;
  kT1.x = arShape.mShape.Translation.x;
  kT1.z = arShape.mShape.Translation.z;
  float fY = arShape.mShape.Translation.y * kDir.y;
  if (fY + kDir.x * kT1.x + kDir.z * kT1.z > 0.0f)
    kSupport += kT1;
  NiPoint3 kT;
  kT.y = arShape.Translation.y;
  kT.x = arShape.Translation.x;
  kT.z = arShape.Translation.z;
  kDir.x *= kT.x;
  kDir.y *= kT.y;
  kDir.z *= kT.z;
  float fZ = kDir.z;
  float fDot = kDir.x + kDir.y;
  if (fDot + fZ > 0.0f)
    kSupport += kT;
  return kSupport;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<SweptShape<Cone> > &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408ded00
float CalculateDistance(const SweptShape<SweptShape<Cone> > &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportLoop(arShape1, arShape2, point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_1408ded00
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408e2f90
// CombatMathUtilities::CalculateDistance<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> >,CombatMathUtilities::Point>   combatmathutilities.cpp:1935
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408e2fa0 {
// CombatMathUtilities::CalculateDistance<SweptShape<SweptShape<HalfSpace>>,Point>: GJK distance between a twice swept half space and a point.
// Builds on earlier contributors' GJK recipes for this file (Box/AABB, Cone/AABB, Cone/Capsule, SweptShape<AABB>/Box):
// noalias UpdateClosestPoint declaration, support results named before subtracting. Length here is sqrtf(Dot(a, a)).
// The Minkowski support CalculateSupport<First,Second>(a, b, d) is the real template (its SweptShape<Box>,Point instance
// matches its own address 0x140930520 on a local pack); here the first push copies straight from its returned value.
// Builds on the matched SweptShape<Cone>,Point twin 0x1408fc490 and SweptShape<SweptShape<Cone>>,Point 0x1408ded00.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;
extern const float DAT_142c4b190;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class Plane {
public:
  NiPoint3 Normal;
  float fConstant;
};
class HalfSpace : public ShapeT<HalfSpace> {
public:
  Plane m_Plane;
  NiPoint3 Point;
};

class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cbe90
NiPoint3 CalculateSupport(const HalfSpace &arHalfSpace, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }

template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
// src: PC_PDB_2019 0x140928470
NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}

// Q14: loop-site twin of the double swept support. The game inlines it in the GJK loop with the direction kept in
// registers: the HalfSpace call gets its own temporary copy, the inner sweep's Dot reads the direction (its y term from the
// translation member directly), the outer sweep multiplies it in place by its translation (statement order, Q14).
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<SweptShape<HalfSpace> > &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kDir = -arDirection;
  NiPoint3 kSupport = CalculateSupport(arShape.mShape.mShape, NiPoint3(kDir));
  NiPoint3 kT1;
  kT1.y = arShape.mShape.Translation.y;
  kT1.x = arShape.mShape.Translation.x;
  kT1.z = arShape.mShape.Translation.z;
  float fY = arShape.mShape.Translation.y * kDir.y;
  if (fY + kDir.x * kT1.x + kDir.z * kT1.z > 0.0f)
    kSupport += kT1;
  NiPoint3 kT;
  kT.y = arShape.Translation.y;
  kT.x = arShape.Translation.x;
  kT.z = arShape.Translation.z;
  kDir.x *= kT.x;
  kDir.y *= kT.y;
  kDir.z *= kT.z;
  float fZ = kDir.z;
  float fDot = kDir.x + kDir.y;
  if (fDot + fZ > 0.0f)
    kSupport += kT;
  return kSupport;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<SweptShape<HalfSpace> > &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408e2fa0
float CalculateDistance(const SweptShape<SweptShape<HalfSpace> > &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportLoop(arShape1, arShape2, point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_1408e2fa0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409040e0
// CombatMathUtilities::CalculateDistance<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::Capsule>   combatmathutilities.cpp:1935
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1409040f0 {
// CombatMathUtilities::CalculateDistance<SweptShape<Point>,Capsule> 0x1409040f0: GJK distance between a swept point and a
// capsule. Built under /fp:fast. Builds on an earlier contributor's best_1 of 2026-12-04 (pair support out of line for
// the first push, __forceinline Capsule twin in the loop, noalias UpdateClosestPoint) and on the matched
// <SweptShape<Point>,HalfSpace> sibling (swept-point support reading the position through arShape directly).
// Q14 debt (found with the offline permuter, then minimised by hand): the loop passes arShape2 through a local
// reference alias, the capsule twin names its axis after unitizing the direction, and its false branch copies the start
// point through CopyPoint. Each is needed: without them the zero constant and the point move to other xmm registers,
// or the capsule's start point is not kept in registers across the branch.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(a.y * a.y + a.x * a.x + a.z * a.z); }

extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;
extern const float DAT_142c4b190;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T Shape;
  NiPoint3 Sweep;
};

class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
// Q14: the point's position is read member by member through arShape (not through a CalculateSupport(Point)
// helper), as in the matched <SweptShape<Point>,HalfSpace> sibling; it keeps arShape1 in rdi and result in sil.
inline NiPoint3 CalculateSupport(const SweptShape<Point> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 r(arShape.Shape.Position.x, arShape.Shape.Position.y, arShape.Shape.Position.z);
  if (Dot(arShape.Sweep, arDirection) > 0.0f)
    r += arShape.Sweep;
  return r;
}
template <class First, class Second>
NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}

template <class First>
__forceinline NiPoint3 SupportInlined(const First &a, const Capsule &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupportInlined(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1409040f0
float CalculateDistance(const SweptShape<Point> &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    const Capsule &rShape2 = arShape2;
    simplex.push_back(SupportInlined(arShape1, rShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_1409040f0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409084e0
// CombatMathUtilities::CalculateDistance<CombatMathUtilities::AABB,CombatMathUtilities::Capsule>   combatmathutilities.cpp:1935
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1409084f0 {
// CombatMathUtilities::CalculateDistance<AABB,Capsule>: GJK distance between a box and a capsule.
// Port of the matched CalculateDistance<Cone,Capsule> by an earlier contributor (noalias UpdateClosestPoint, both
// support results named, Capsule support inlined in the loop via a __forceinline twin, Q14). The first push calls
// CalculateSupport<AABB,Capsule> (0x140939900, the support difference) out of line.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(a.y * a.y + a.x * a.x + a.z * a.z); }

extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;
extern const float DAT_142c4b190;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection);

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}
// src: PC_PDB_2019 0x140939900
template <class First, class Second>
NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection);

template <class First>
__forceinline NiPoint3 SupportInlined(const First &a, const Capsule &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupportInlined(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1409084f0
float CalculateDistance(const AABB &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_1409084f0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14090c870
// CombatMathUtilities::CalculateDistance<CombatMathUtilities::Box,CombatMathUtilities::Capsule>   combatmathutilities.cpp:1935
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14090c880 {
// CombatMathUtilities::CalculateDistance<Box,Capsule>: GJK distance between an oriented box and a capsule.
// Builds on an earlier contributor's CalculateDistance<Box,AABB> recipe (noalias UpdateClosestPoint declaration +
// the support functions' bodies in the same file, as the game built CombatMathUtilities.cpp whole) and on the
// matched CalculateDistance<Cone,AABB>. Uses __declspec(noalias) on the UpdateClosestPoint declaration; in
// CalculateSupport(Cone) the direction is copied member-wise in y,x,z statement order (Q14: statement order).
// Q14: Length is written y*y + x*x + z*z (gives the game's square order under /fp:fast); the support results are
// named before the subtraction; the game inlines CalculateSupport(Capsule) only at the loop's call (a __forceinline
// twin stands for that site, see below).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(a.y * a.y + a.x * a.x + a.z * a.z); }

extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;
extern const float DAT_142c4b190;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public ShapeT<Box> {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
extern const float DAT_142c4b1f0;
inline float Sign(float v) { return v > 0.0f ? DAT_142c48d60 : (v < 0.0f ? DAT_142c4b1f0 : 0.0f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
// CalculateSupport(Box): the box centre plus, per axis, the axis scaled by its half extent towards the direction.
// Q14: the half extent is a named local for the x and z products and is read from the box again for the y product
// (operand order extent * axis.y). That is what makes the compiler keep axis.y as a memory operand and copy the
// extent for it, as the game does; one local for all three products multiplies all three rows in place.
// @f4-second-body 0x1408cbc50
// src: PC_PDB_2019 0x1408cbc50
NiPoint3 CalculateSupport(const Box &arBox, const NiPoint3 &arDirection) {
  NiPoint3 r(arBox.Center.x, arBox.Center.y, arBox.Center.z);
  for (int i = 0; i < 3; ++i) {
    const NiPoint3 &axis = Row(arBox.Orientation, i);
    const float s = Sign(Dot(arDirection, axis));
    const float e = (&arBox.HalfExtents.x)[i];
    r += NiPoint3(axis.x * e, (&arBox.HalfExtents.x)[i] * axis.y, axis.z * e) * s;
  }
  return r;
}
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// @f4-second-body 0x1408cb860
// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir = arDirection;
  UnitizeYX(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? NiPoint3(arCapsule.Segment.Direction.x + arCapsule.Segment.Start.x, arCapsule.Segment.Direction.y + arCapsule.Segment.Start.y, arCapsule.Segment.Direction.z + arCapsule.Segment.Start.z) : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

template <class First>
__forceinline NiPoint3 SupportInlined(const First &a, const Capsule &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupportInlined(b, -d);
  return p - q;
}
template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x14090c880
float CalculateDistance(const Box &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_14090c880
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14090fc00
// CombatMathUtilities::CalculateDistance<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >   combatmathutilities.cpp:1935
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14090fc10 {
// CombatMathUtilities::CalculateDistance<Capsule,SweptShape<Point>>: GJK distance between a capsule and a swept point.
// Port of the matched CalculateDistance<AABB,Capsule> (0x1409084f0) and <Cone,Capsule> by earlier contributors
// (noalias UpdateClosestPoint, support results named, Capsule support inlined in the loop via a __forceinline twin,
// Q14) and the matched CalculateDistance<Capsule,AABB> 0x140910140. The first push calls the support difference
// CalculateSupport<Capsule,SweptShape<Point>> (0x14093c240) out of line, so the template is only declared here.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;
extern const float DAT_142c4b190;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection);

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }

template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}
// src: PC_PDB_2019 0x14093c240
template <class First, class Second>
NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection);

template <class Second>
__forceinline NiPoint3 SupportInlined(const Capsule &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportInlined(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x14090fc10
float CalculateDistance(const Capsule &arShape1, const SweptShape<Point> &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float minimum = 0.0f;
  float distance = FLT_MAX;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_14090fc10
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140910130
// CombatMathUtilities::CalculateDistance<CombatMathUtilities::Capsule,CombatMathUtilities::AABB>   combatmathutilities.cpp:1935
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140910140 {
// CombatMathUtilities::CalculateDistance<Capsule,AABB>: GJK distance between a capsule and a box.
// Port of the matched CalculateDistance<AABB,Capsule> (0x1409084f0) and <Cone,Capsule> by earlier contributors
// (noalias UpdateClosestPoint, support results named, Capsule support inlined in the loop via a __forceinline twin,
// Q14). Here the first push inlines the support difference: the Capsule support is called, the AABB one inlined.
// Register choices (found with a source permuter): the AABB support reads d.z into a local first, the loop point is
// built member-wise from currentPoint, and the capsule end point is a plain Start + Direction.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;
extern const float DAT_142c4b190;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection);

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  const float fZ = d.z;
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  fZ > 0.0f ? a.Max.z : a.Min.z);
}
template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection) {
  NiPoint3 p = CalculateSupport(arShape1, arDirection);
  NiPoint3 q = CalculateSupport(arShape2, -arDirection);
  return p - q;
}

template <class Second>
__forceinline NiPoint3 SupportInlined(const Capsule &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportInlined(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140910140
float CalculateDistance(const Capsule &arShape1, const AABB &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point(currentPoint.x, currentPoint.y, currentPoint.z);
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_140910140
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140914fd0
// CombatMathUtilities::CalculateDistance<CombatMathUtilities::Cone,CombatMathUtilities::Capsule>   combatmathutilities.cpp:1935
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140914fe0 {
// CombatMathUtilities::CalculateDistance<Cone,Capsule>: GJK distance between a cone and a capsule.
// Builds on an earlier contributor's CalculateDistance<Box,AABB> recipe (noalias UpdateClosestPoint declaration +
// the support functions' bodies in the same file, as the game built CombatMathUtilities.cpp whole) and on the
// matched CalculateDistance<Cone,AABB>. Uses __declspec(noalias) on the UpdateClosestPoint declaration; in
// CalculateSupport(Cone) the direction is copied member-wise in y,x,z statement order (Q14: statement order).
// Q14: Length is written y*y + x*x + z*z (gives the game's square order under /fp:fast); the support results are
// named before the subtraction; the game inlines CalculateSupport(Capsule) only at the loop's call (a __forceinline
// twin stands for that site, see below).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(a.y * a.y + a.x * a.x + a.z * a.z); }

extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;
extern const float DAT_142c4b190;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Cone : public ShapeT<Cone> {
public:
  LineSegment Segment;
  float fRadius1;
  float fRadius2;
};

class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
// @f4-second-body 0x1408cb980
// src: PC_PDB_2019 0x1408cb980
NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCone.Segment.Direction;
  NiPoint3 kDir;
  kDir.y = arDirection.y;
  kDir.x = arDirection.x;
  kDir.z = arDirection.z;
  NiPoint3 kNormal = Cross(Cross(kAxis, kDir), kAxis);
  Unitize(kNormal);
  NiPoint3 kPoint1 = arCone.Segment.Start + kNormal * arCone.fRadius1;
  NiPoint3 kPoint2 = (arCone.Segment.Start + arCone.Segment.Direction) + kNormal * arCone.fRadius2;
  const NiPoint3 &kResult = Dot(arDirection, kPoint2 - kPoint1) < 0.0f ? kPoint1 : kPoint2;
  return kResult;
}
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// @f4-second-body 0x1408cb860
// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir = arDirection;
  UnitizeYX(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? NiPoint3(arCapsule.Segment.Direction.x + arCapsule.Segment.Start.x, arCapsule.Segment.Direction.y + arCapsule.Segment.Start.y, arCapsule.Segment.Direction.z + arCapsule.Segment.Start.z) : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

template <class First>
__forceinline NiPoint3 SupportInlined(const First &a, const Capsule &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupportInlined(b, -d);
  return p - q;
}
template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140914fe0
float CalculateDistance(const Cone &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_140914fe0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409193d0
// CombatMathUtilities::CalculateDistance<CombatMathUtilities::HalfSpace,CombatMathUtilities::Capsule>   combatmathutilities.cpp:1935
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1409193e0 {
// CombatMathUtilities::CalculateDistance<HalfSpace,Capsule> 0x1409193e0, ported from the verified Cone/Capsule twin
// 0x140914fe0. CalculateSupport(HalfSpace) 0x1408cbe90 is declared __declspec(noalias) (Q14: lets the direction stay in
// registers across the call); the loop support copies the direction into locals before the call and negates after it.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(a.y * a.y + a.x * a.x + a.z * a.z); }

extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;
extern const float DAT_142c4b190;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class HalfSpace : public ShapeT<HalfSpace> {
public:
  NiPoint3 Normal;
  float Distance;
};

class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
__declspec(noalias) NiPoint3 CalculateSupport(const HalfSpace &arShape, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// @f4-second-body 0x1408cb860
// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir = arDirection;
  UnitizeYX(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? NiPoint3(arCapsule.Segment.Direction.x + arCapsule.Segment.Start.x, arCapsule.Segment.Direction.y + arCapsule.Segment.Start.y, arCapsule.Segment.Direction.z + arCapsule.Segment.Start.z) : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

template <class First>
__forceinline NiPoint3 SupportInlined(const First &a, const Capsule &b, const NiPoint3 &d) {
  const float x = d.x, y = d.y, z = d.z;
  NiPoint3 p = CalculateSupport(a, d);
  const NiPoint3 nd(-x, -y, -z);
  NiPoint3 q = CalculateSupportInlined(b, nd);
  return p - q;
}
template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1409193e0
float CalculateDistance(const HalfSpace &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_1409193e0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140949b50
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >,CombatMathUtilities::Point>   combatmathutilities.cpp:1848
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140949b60 {
// CombatMathUtilities::CheckIntersection<SweptShape<SweptShape<Capsule>>,Point>: GJK intersection test.
// Port of the CheckIntersection<Capsule,Sphere> near miss (itself from an earlier contributor's exact-size attempt of
// 2026-11-27) with the swept support recipe. Q14: __forceinline loop twins (SupportLoop); throw() on externs.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 CopyPoint(const NiPoint3 &a) { return NiPoint3(a.x, a.y, a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline NiPoint3 operator*(const NiPoint3 &a, float scale) {
  NiPoint3 p(a.x, a.y, a.z);
  p.x *= scale;
  p.y *= scale;
  p.z *= scale;
  return p;
}
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  NiPoint3 result(a.x, a.y, a.z);
  result.x -= b.x;
  result.y -= b.y;
  result.z -= b.z;
  return result;
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
// Capsule-support unitize: x is divided by the length, y and z use the reciprocal (under /fp:fast the game
// copies the reciprocal for the x product).
inline void UnitizeC(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x /= length;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline void Unitize(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x *= inverse;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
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

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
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
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit = CopyPoint(d);
  UnitizeC(unit);
  return (Dot(unit, c.segment.direction) > 0.0f ? c.segment.End()
                                               : NiPoint3(c.segment.start.x, c.segment.start.y, c.segment.start.z)) +
         unit * c.radius;
}

static __forceinline NiPoint3 SupportLoop(const Capsule &c, const NiPoint3 &d) { return Support(c, d); }
__forceinline float DotS(const NiPoint3 &a, const NiPoint3 &b) { float fY = a.y * b.y; return a.x * b.x + fY + a.z * b.z; }
template <class T> __forceinline NiPoint3 SupportLoop(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = SupportLoop(arShape.mShape, arDirection);
  const NiPoint3 &kT = arShape.Translation;
  if (DotS(arDirection, kT) > 0.0f)
    kSupport += kT;
  return kSupport;
}

extern NiPoint3 CombatMathUtilities_CalculateSupport(const SweptShape<SweptShape<Capsule> > &, const Point &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140949b60
bool CheckIntersection<SweptShape<SweptShape<Capsule> >, Point>(const SweptShape<SweptShape<Capsule> > &arShape1,
                                     const Point &arShape2) {
  Simplex simplex;
  simplex.Push(CombatMathUtilities_CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = SupportLoop(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(Dot(simplex.Back(), dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140949b60
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140972f40
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >   combatmathutilities.cpp:1848
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140972f50 {
// CombatMathUtilities::CheckIntersection<Capsule,SweptShape<Point>>: GJK intersection test (capsule vs swept point).
// Port of the CheckIntersection<Capsule,Sphere> near miss (itself from an earlier contributor's exact-size attempt of
// 2026-11-27) with the swept support recipe of the CombatMath family. Q14: __forceinline loop twin; throw() on externs.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 CopyPoint(const NiPoint3 &a) { return NiPoint3(a.x, a.y, a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline NiPoint3 operator*(const NiPoint3 &a, float scale) {
  NiPoint3 p(a.x, a.y, a.z);
  p.x *= scale;
  p.y *= scale;
  p.z *= scale;
  return p;
}
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  NiPoint3 result(a.x, a.y, a.z);
  result.x -= b.x;
  result.y -= b.y;
  result.z -= b.z;
  return result;
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
// Capsule-support unitize: x is divided by the length, y and z use the reciprocal (under /fp:fast the game
// copies the reciprocal for the x product).
inline void UnitizeC(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x /= length;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline void Unitize(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x *= inverse;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.Position; }
template <class T> inline NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  const NiPoint3 &kT = arShape.Translation;
  if (Dot(arDirection, kT) > 0.0f)
    kSupport += kT;
  return kSupport;
}

class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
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

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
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
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit = CopyPoint(d);
  UnitizeC(unit);
  const NiPoint3 &kAxis = c.segment.direction;
  return (Dot(unit, kAxis) > 0.0f ? c.segment.start + c.segment.direction : NiPoint3(c.segment.start.x, c.segment.start.y, c.segment.start.z)) + unit * c.radius;
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_2(const Capsule &, const SweptShape<Point> &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140972f50
bool CheckIntersection<Capsule, SweptShape<Point> >(const Capsule &arShape1,
                                     const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(CombatMathUtilities_CalculateSupport_2(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(Dot(simplex.Back(), dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140972f50
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
