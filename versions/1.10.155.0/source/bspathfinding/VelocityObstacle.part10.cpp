#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x142563210
// VelocityObstacle::MovingSphere::Write   velocityobstacle.cpp:48
namespace f4m_142563220 {
class DispatchInterface142563220_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_36 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_52 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_78 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t VelocityObstacle_MovingSphere_Write(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1);
    reinterpret_cast<DispatchInterface142563220_1a*>(arg2)->Invoke(value1);
    const float value5 = *reinterpret_cast<const float*>(arg1 + 0x4);
    reinterpret_cast<DispatchInterface142563220_28*>(arg2)->Invoke(value5);
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x8);
    reinterpret_cast<DispatchInterface142563220_36*>(arg2)->Invoke(value8);
    const float value11 = *reinterpret_cast<const float*>(arg1 + 0xc);
    reinterpret_cast<DispatchInterface142563220_44*>(arg2)->Invoke(value11);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x10);
    reinterpret_cast<DispatchInterface142563220_52*>(arg2)->Invoke(value14);
    const float value17 = *reinterpret_cast<const float*>(arg1 + 0x14);
    reinterpret_cast<DispatchInterface142563220_60*>(arg2)->Invoke(value17);
    const float value20 = *reinterpret_cast<const float*>(arg1 + 0x18);
    return reinterpret_cast<DispatchInterface142563220_78*>(arg2)->Invoke(value20);
}
}   // namespace f4m_142563220

// @f4 0x1425632a0
// VelocityObstacle::MovingSphere::Read   velocityobstacle.cpp:58
namespace f4m_1425632b0 {
class DispatchInterface1425632b0_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_5a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_71 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t VelocityObstacle_MovingSphere_Read(uint64_t arg1, uint64_t arg2)
{
    reinterpret_cast<DispatchInterface1425632b0_19*>(arg2)->Invoke(arg1);
    reinterpret_cast<DispatchInterface1425632b0_26*>(arg2)->Invoke(arg1 + 0x4);
    reinterpret_cast<DispatchInterface1425632b0_33*>(arg2)->Invoke(arg1 + 0x8);
    reinterpret_cast<DispatchInterface1425632b0_40*>(arg2)->Invoke(arg1 + 0xc);
    reinterpret_cast<DispatchInterface1425632b0_4d*>(arg2)->Invoke(arg1 + 0x10);
    reinterpret_cast<DispatchInterface1425632b0_5a*>(arg2)->Invoke(arg1 + 0x14);
    return reinterpret_cast<DispatchInterface1425632b0_71*>(arg2)->Invoke(arg1 + 0x18);
}
}   // namespace f4m_1425632b0

// @f4 0x142563320
// VelocityObstacle::Polygon::Polygon   velocityobstacle.cpp:70
namespace f4m_142563330 {
struct Member98
{
	char data[0x8];
};

struct Object
{
	volatile unsigned int u0;
	volatile unsigned int u4;
	volatile unsigned int u8;
	volatile unsigned int uc;
	volatile unsigned int u10;
	volatile unsigned int u14;
	volatile unsigned int u18;
	char pad1c[0x7c];
	Member98 k98;
};
void BSTArrayBase_ctor(void* apThis);

Object* VelocityObstacle_Polygon_ctor(Object* apThis)
{
	apThis->u0 = 0x7f7fffff;
	apThis->u4 = 0x7f7fffff;
	apThis->u8 = 0x7f7fffff;
	apThis->uc = 0xff7fffff;
	apThis->u10 = 0xff7fffff;
	apThis->u14 = 0xff7fffff;
	apThis->u18 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k98);
	return apThis;
}
}   // namespace f4m_142563330

// @f4 0x142563380
// VelocityObstacle::Polygon::~Polygon   velocityobstacle.cpp:76
namespace f4m_142563390 {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array_142563390 : public BSTSmallArrayHeapAllocator<0x78>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the small array's block
void BSTArrayBase_dtor(void* array);  // the array base's destructor

// Destroys the small-buffer array at +0x18: frees its block and empties it when it has data, then runs the base's
// destructor.
void VelocityObstacle_Polygon_dtor(char* object)
{
    Array_142563390* array = reinterpret_cast<Array_142563390*>(object + 0x18);
    if (array->GetData()) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
}
}   // namespace f4m_142563390

// @f4 0x1425633d0
// VelocityObstacle::Polygon::Polygon   velocityobstacle.cpp:84
namespace f4m_1425633e0 {
void BSTArray_ctor(void* target, const void* source);

// Copies the record: its six 32-bit values, then the part at +0x18 with BSTArray_ctor; returns the target.
uint32_t* VelocityObstacle_Polygon_ctor_2(uint32_t* target, const uint32_t* source)
{
    target[0] = source[0];
    target[1] = source[1];
    target[2] = source[2];
    target[3] = source[3];
    target[4] = source[4];
    target[5] = source[5];
    BSTArray_ctor(target + 6, source + 6);
    return target;
}
}   // namespace f4m_1425633e0

// @f4 0x142563420
// VelocityObstacle::Polygon::operator=   velocityobstacle.cpp:92
namespace f4m_142563430 {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	Member18_Arg1 k18;
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	Member18_Object k18;
};

void BSTArray_CopyTo(void*, void*, Arg1*);

Object* VelocityObstacle_Polygon_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	BSTArray_CopyTo(&apArg1->k18, &apThis->k18, apArg1);
	return apThis;
}
}   // namespace f4m_142563430

// @f4 0x142563630
// VelocityObstacle::Polygon::CheckRay   velocityobstacle.cpp:165
namespace f4m_142563640 {
void VelocityObstacle_Polygon_CheckRay(void* object, void* first, void* second, bool flag, void* scratch);

// Calls VelocityObstacle_Polygon_CheckRay with the flag set and a scratch buffer on the stack.
void VelocityObstacle_Polygon_CheckRay_2(void* object, void* first, void* second)
{
    char scratch[0x20];
    VelocityObstacle_Polygon_CheckRay(object, first, second, true, scratch);
}
}   // namespace f4m_142563640

// @f4 0x1425638e0
// VelocityObstacle::Polygon::Write   velocityobstacle.cpp:262
namespace f4m_1425638f0 {
struct Object_1425638f0 {
    float x; 
    float y; 
    float z; 
};

struct Shape_1425638f0 {
    float f00; 
    float f04; 
    float f08; 
    float f0c; 
    float f10; 
    float f14; 
    uint32_t flags; 
    uint32_t unk1c; 
    union {
        Object_1425638f0* points; 
        Object_1425638f0 inlinePoints[1]; 
    };
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint32_t count; 
};

class Stream_1425638f0 {
public:
    virtual void unk00();
    virtual void unk08(float value);
    virtual void unk02();
    virtual void unk03();
    virtual void unk20(uint32_t value);
};

void VelocityObstacle_Polygon_Write(Shape_1425638f0* shape, Stream_1425638f0* stream)
{
    stream->unk08(shape->f00);
    stream->unk08(shape->f04);
    stream->unk08(shape->f08);
    stream->unk08(shape->f0c);
    stream->unk08(shape->f10);
    stream->unk08(shape->f14);
    stream->unk20(shape->count);

    for (uint32_t i = 0; i < shape->count; ++i) {
        Object_1425638f0* points = shape->inlinePoints;
        if ((shape->flags & 0x80000000) == 0)
            points = shape->points;
        stream->unk08(points[i].x);
        stream->unk08(points[i].y);
        stream->unk08(points[i].z);
    }
}
}   // namespace f4m_1425638f0

// @f4 0x1425639e0
// VelocityObstacle::Polygon::Read   velocityobstacle.cpp:274
namespace f4m_1425639f0 {
class BSPathingStreamRead {
public:
	virtual void Reserved0();
	virtual void ReadValue(void* apValue);
	virtual void Reserved2();
	virtual void Reserved3();
	virtual void ReadCount(unsigned int& auiCount);
};

struct NiPoint3ArraySmall120 {
	unsigned int capacityAndFlag;
	union {
		NiPoint3* heapData;
		NiPoint3 inlineData[10];
	};
	bool SetSize(unsigned int auiSize);
	NiPoint3* Data() { return (capacityAndFlag & 0x80000000) ? inlineData : heapData; }
};

namespace VelocityObstacle {
struct Polygon {
	NiPoint3 BoundsMin;
	NiPoint3 BoundsMax;
	NiPoint3ArraySmall120 Vertices;
	void Read(BSPathingStreamRead& arStream);
};
}

static void ReadPoint(BSPathingStreamRead& s, NiPoint3* p)
{
	s.ReadValue(&p->x);
	s.ReadValue(&p->y);
	s.ReadValue(&p->z);
}

// src: PC_PDB_2019 0x1425639f0
void VelocityObstacle::Polygon::Read(BSPathingStreamRead& arStream)
{
	ReadPoint(arStream, &BoundsMin);
	ReadPoint(arStream, &BoundsMax);
	unsigned int uinumVerts = 0;
	arStream.ReadCount(uinumVerts);
	Vertices.SetSize(uinumVerts);
	for (unsigned int i = 0; i < uinumVerts; ++i) {
		ReadPoint(arStream, &Vertices.Data()[i]);
	}
}
}   // namespace f4m_1425639f0

// @f4 0x142563ae0
// VelocityObstacle::Polygon::CreateDebugGeometry   velocityobstacle.cpp:289
namespace f4m_142563af0 {
class NiColorA
{
public:
	float r;
	float g;
	float b;
	float a;
};

class BSGeometryConstructor
{
public:
	void AddLine(const NiPoint3& akStart, const NiPoint3& akEnd, const NiColorA& akColor);
};

// An array that keeps up to uiInlineCount elements inside the object before falling back to the heap.
template <class T, uint32_t uiInlineCount>
class BSTSmallArray
{
public:
	const T& operator[](uint32_t auiIndex) const
	{
		return (bUsingInternalBuffer ? kInternalBuffer : pHeapBuffer)[auiIndex];
	}

	uint32_t uiAllocSize : 31;
	uint32_t bUsingInternalBuffer : 1;
	uint32_t uiPadding;
	union
	{
		T* pHeapBuffer;
		T kInternalBuffer[uiInlineCount];
	};
	uint32_t uiSize;
};

namespace VelocityObstacle
{
class Polygon
{
public:
	void CreateDebugGeometry(BSGeometryConstructor& arConstructor, const NiColorA& arColor) const;

	NiPoint3 BoundsMin;
	NiPoint3 BoundsMax;
	BSTSmallArray<NiPoint3, 10> Vertices;
};
}

// src: PC_PDB_2019 0x142563af0
void VelocityObstacle::Polygon::CreateDebugGeometry(BSGeometryConstructor& arConstructor, const NiColorA& arColor) const
{
	for (uint32_t uiIndex = 0; uiIndex < Vertices.uiSize - 1; ++uiIndex)
	{
		arConstructor.AddLine(Vertices[uiIndex], Vertices[uiIndex + 1], arColor);
	}
}
}   // namespace f4m_142563af0

// @f4 0x142563b90
// VelocityObstacle::ObstacleMovingSphere::ObstacleMovingSphere   velocityobstacle.cpp:299
namespace f4m_142563ba0 {
// Returns its argument unchanged.
void* VelocityObstacle_ObstacleMovingSphere_ctor(void* object)
{
    return object;
}
}   // namespace f4m_142563ba0

// @f4 0x142563ba0
// VelocityObstacle::ObstacleMovingSphere::~ObstacleMovingSphere   velocityobstacle.cpp:305
namespace f4m_142563bb0 {
// Does nothing (an empty override or callback).
void VelocityObstacle_ObstacleMovingSphere_dtor()
{
}
}   // namespace f4m_142563bb0

// @f4 0x142563d20
// VelocityObstacle::ObstacleMovingSphere::CreateDebugGeometry   velocityobstacle.cpp:375
namespace f4m_142563d30 {
struct Object;
struct Localm18;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
};

struct Localm18
{
	float f0;
	float f4;
	float f8;
	char pad0c[0x4];
};

extern char NiMatrix3_IDENTITY[];
void BSGeometryConstructor_AddCircle(unsigned __int64, float, void*, unsigned __int64, void*);

void VelocityObstacle_ObstacleMovingSphere_CreateDebugGeometry(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm18 kLocalm18;
	BSGeometryConstructor_AddCircle(auiArg1, apThis->fc, apThis, auiArg2, NiMatrix3_IDENTITY);
	float v0 = apThis->f14 + apThis->f4;
	kLocalm18.f0 = apThis->f10 + apThis->f0;
	float v1 = apThis->f18;
	kLocalm18.f4 = v0;
	float v2 = v1 + apThis->f8;
	float v3 = apThis->fc;
	kLocalm18.f8 = v2;
	BSGeometryConstructor_AddCircle(auiArg1, v3, &kLocalm18, auiArg2, NiMatrix3_IDENTITY);
}
}   // namespace f4m_142563d30

// @f4 0x142563e10
// VelocityObstacle::ObstaclePolygon::ObstaclePolygon   velocityobstacle.cpp:393
namespace f4m_142563e20 {
struct Member98
{
	char data[0x8];
};

struct Object
{
	volatile unsigned int u0;
	volatile unsigned int u4;
	volatile unsigned int u8;
	volatile unsigned int uc;
	volatile unsigned int u10;
	volatile unsigned int u14;
	volatile unsigned int u18;
	char pad1c[0x7c];
	Member98 k98;
	volatile unsigned int ua0;
};
void BSTArrayBase_ctor(void* apThis);

Object* VelocityObstacle_ObstaclePolygon_ctor(Object* apThis)
{
	apThis->u0 = 0x7f7fffff;
	apThis->u4 = 0x7f7fffff;
	apThis->u8 = 0x7f7fffff;
	apThis->uc = 0xff7fffff;
	apThis->u10 = 0xff7fffff;
	apThis->u14 = 0xff7fffff;
	apThis->u18 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k98);
	apThis->ua0 = 1;
	return apThis;
}
}   // namespace f4m_142563e20

// @f4 0x142563e70
// VelocityObstacle::ObstaclePolygon::~ObstaclePolygon   velocityobstacle.cpp:399
namespace f4m_142563e80 {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array_142563e80 : public BSTSmallArrayHeapAllocator<0x78>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the small array's block
void BSTArrayBase_dtor(void* array);  // the array base's destructor

// Tears down the small-buffer array at +0x18: releases its block and clears its size when it holds data, then runs the
// base's destructor.
void VelocityObstacle_ObstaclePolygon_dtor(char* object)
{
    Array_142563e80* array = reinterpret_cast<Array_142563e80*>(object + 0x18);
    if (array->GetData()) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
}
}   // namespace f4m_142563e80

// @f4 0x142563ec0
// VelocityObstacle::ObstaclePolygon::CheckVelocity   velocityobstacle.cpp:425
namespace f4m_142563ed0 {
extern const float DAT_142c8951c;

namespace VelocityObstacle {

class Polygon {
public:
  struct CheckRayResult {
    float fFirstIntersection;
    float fLastIntersection;
    unsigned int uiFirstEdge;
    unsigned int uiLastEdge;
    bool bStartInside;
    bool bEndInside;
    CheckRayResult() : bStartInside(true), bEndInside(false) {}
  };
  bool GetSide(const NiPoint3 &arPointToTest) const;
  unsigned int CheckRay(const NiPoint3 &arRayStart, const NiPoint3 &arRayEnd,
                        bool abPositiveOnly, CheckRayResult &arResult) const;
  unsigned char pad_0000[0xa0];
};

class ObstaclePolygon {
public:
  Polygon PolygonData;
  unsigned int eType;
  bool IsPointInside(const NiPoint3 &arPointToTest) const;
  bool CheckVelocity(const NiPoint3 &arActorPos, const NiPoint3 &arVector,
                     float &arfRetFirstIntersection,
                     float &arfRetLastIntersection) const;
};

// src: PC_PDB_2019 0x142563ed0
bool ObstaclePolygon::CheckVelocity(const NiPoint3 &arActorPos,
                                    const NiPoint3 &arVector,
                                    float &arfRetFirstIntersection,
                                    float &arfRetLastIntersection) const {
  arfRetFirstIntersection = FLT_MAX;
  arfRetLastIntersection = FLT_MAX;
  bool bResult = true;
  if (!(arVector.x * arVector.x + arVector.y * arVector.y >= DAT_142c8951c)) {
    switch (eType) {
    case 0:
      if (IsPointInside(arActorPos)) {
        arfRetFirstIntersection = 0.0f;
        arfRetLastIntersection = FLT_MAX;
        bResult = false;
      }
      break;
    case 1:
      if (!PolygonData.GetSide(arActorPos)) {
        arfRetFirstIntersection = 0.0f;
        arfRetLastIntersection = FLT_MAX;
        bResult = false;
      }
      break;
    }
  } else {
    NiPoint3 rayEnd = arActorPos;
    rayEnd.x += arVector.x;
    rayEnd.y += arVector.y;
    rayEnd.z += arVector.z;
    Polygon::CheckRayResult result;
    unsigned int uiHit = PolygonData.CheckRay(arActorPos, rayEnd, true, result);
    arfRetFirstIntersection = result.fFirstIntersection;
    arfRetLastIntersection = result.fLastIntersection;
    switch (eType) {
    case 0:
      if (uiHit) {
        if (uiHit & 1) {
          arfRetLastIntersection = arfRetFirstIntersection;
          arfRetFirstIntersection = 0.0f;
        }
        bResult = false;
      }
      break;
    case 1:
      if (uiHit) {
        if (result.bStartInside) {
          arfRetLastIntersection = FLT_MAX;
        } else {
          arfRetLastIntersection = arfRetFirstIntersection;
          arfRetFirstIntersection = 0.0f;
        }
        bResult = false;
      } else if (!PolygonData.GetSide(arActorPos)) {
        arfRetFirstIntersection = 0.0f;
        arfRetLastIntersection = FLT_MAX;
        bResult = false;
      }
      break;
    }
  }
  return bResult;
}

} // namespace VelocityObstacle
}   // namespace f4m_142563ed0

// @f4 0x142564050
// VelocityObstacle::ObstaclePolygon::ClosePolygon   velocityobstacle.cpp:404
namespace f4m_142564060 {
struct Item_142564060 {
    char bytes[0xC];
};

void VelocityObstacle_Polygon_AddVertex(void* object, Item_142564060* item);

// Hands the last 12-byte item of the small-buffer array at +0x18 (count at +0x98) to VelocityObstacle_Polygon_AddVertex, then clears the
// value at +0xA0.
void VelocityObstacle_ObstaclePolygon_ClosePolygon(char* object)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(object + 0x98);
    Item_142564060* items;
    if (*reinterpret_cast<uint32_t*>(object + 0x18) & 0x80000000) {
        items = reinterpret_cast<Item_142564060*>(object + 0x20);
    } else {
        items = *reinterpret_cast<Item_142564060**>(object + 0x20);
    }
    VelocityObstacle_Polygon_AddVertex(object, &items[count - 1]);
    *reinterpret_cast<uint32_t*>(object + 0xA0) = 0;
}
}   // namespace f4m_142564060

// @f4 0x1425640b0
// VelocityObstacle::ObstaclePolygon::IsPointInside   velocityobstacle.cpp:551
namespace f4m_1425640c0 {
// A point in space.  src: Gamebryo naming
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator-=(const NiPoint3& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// What a test reports back; not looked at here.
struct TestResult {
uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct TestSubject;

struct Segment;

// What a test answers: its lowest bit says whether it hit.
struct TestFlags {
    uint8_t hit : 1;
    uint8_t unk : 7;
};

TestFlags VelocityObstacle_Polygon_CheckRay(Segment* segment, TestSubject* subject, const NiPoint3* target, bool flag,
                        TestResult* result);

// A segment between two points that can be tested against a subject.
struct Segment {
    bool VelocityObstacle_ObstaclePolygon_IsPointInside(TestSubject* subject);

    NiPoint3 start;
    NiPoint3 end;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    int32_t state;
};

// Tests the subject against the point as far beyond the end as the start is before it.  Only done in state 0;
// answers whether the test set its lowest flag.
bool Segment::VelocityObstacle_ObstaclePolygon_IsPointInside(TestSubject* subject)
{
    if (state == 0) {
        NiPoint3 target = end;
        target += end;
        target -= start;
        TestResult result;
        return VelocityObstacle_Polygon_CheckRay(this, subject, &target, true, &result).hit;
    }
    return false;
}
}   // namespace f4m_1425640c0

// @f4 0x142564130
// VelocityObstacle::ObstaclePolygon::Write   velocityobstacle.cpp:577
namespace f4m_142564140 {
void VelocityObstacle_Polygon_Write(void* object, void* target);

struct Target_142564140 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Apply(uint32_t value);
};

// Runs VelocityObstacle_Polygon_Write for the object and the target, then hands the object's 32-bit value at +0xA0 to the target's
// fifth virtual function.
void VelocityObstacle_ObstaclePolygon_Write(char* object, Target_142564140* target)
{
    VelocityObstacle_Polygon_Write(object, target);
    target->Apply(*reinterpret_cast<uint32_t*>(object + 0xA0));
}
}   // namespace f4m_142564140

// @f4 0x142564170
// VelocityObstacle::ObstaclePolygon::Read   velocityobstacle.cpp:586
namespace f4m_142564180 {
struct Stream_142564180 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Read(uint32_t* value);
};

void VelocityObstacle_Polygon_Read(void* object, Stream_142564180* stream);

// Reads the object's common part (VelocityObstacle_Polygon_Read), then its 32-bit value at +0xA0 from the stream.
void VelocityObstacle_ObstaclePolygon_Read(char* object, Stream_142564180* stream)
{
    VelocityObstacle_Polygon_Read(object, stream);
    uint32_t value;
    stream->Read(&value);
    *reinterpret_cast<uint32_t*>(object + 0xA0) = value;
}
}   // namespace f4m_142564180

// @f4 0x1425641b0
// VelocityObstacle::ObstaclePolygon::Invariant   velocityobstacle.cpp:603
namespace f4m_1425641c0 {
// Does nothing (an empty override or callback).
void VelocityObstacle_ObstaclePolygon_Invariant()
{
}
}   // namespace f4m_1425641c0

// @f4 0x1425641c0
// VelocityObstacle::Utilities::RaySphereIntersection   velocityobstacle.cpp:951
namespace f4m_1425641d0 {
struct Arg1;
struct Object;
struct Localm18;

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

struct Object
{
	float f0;
	float f4;
	float f8;
};

struct Localm18
{
	float f0;
	float f4;
	float f8;
};

void BSNavmeshMath_RaySphereIntersection(float, void*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void VelocityObstacle_Utilities_RaySphereIntersection(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	Localm18 kLocalm18;
	float v0 = apArg1->f4 - apThis->f4;
	kLocalm18.f0 = apArg1->f0 - apThis->f0;
	float v1 = apArg1->f8;
	kLocalm18.f4 = v0;
	float v2 = v1 - apThis->f8;
	kLocalm18.f8 = v2;
	BSNavmeshMath_RaySphereIntersection(v2, &kLocalm18, auiArg2, auiArg3, auiArg4, auiArg5);
}
}   // namespace f4m_1425641d0

// @f4 0x142564220
// VelocityObstacle::Utilities::RayMovingSphereIntersection   velocityobstacle.cpp:963
namespace f4m_142564230 {
struct Vec3_142564230
{
    float x, y, z;
    Vec3_142564230() {}
    Vec3_142564230(float a, float b, float c) : x(a), y(b), z(c) {}
    Vec3_142564230 operator-(const Vec3_142564230& o) const { return Vec3_142564230(x - o.x, y - o.y, z - o.z); }
};

struct Shape_142564230
{
    char pad00[0xc];
    float radius;               // 0x0c
    Vec3_142564230 center;      // 0x10
};

void* BSNavmeshMath_RaySphereIntersection(Vec3_142564230* origin, Vec3_142564230* offset, Shape_142564230* shape, float radius, void* e, void* f);

void* VelocityObstacle_Utilities_RayMovingSphereIntersection(Vec3_142564230* origin, Vec3_142564230* point, Shape_142564230* shape, void* e, void* f)
{
    Vec3_142564230 offset = *point - shape->center - *origin;
    return BSNavmeshMath_RaySphereIntersection(origin, &offset, shape, shape->radius, e, f);
}
}   // namespace f4m_142564230

// @f4 0x142564300
// VelocityObstacle::Utilities::BuildVOForMovingSphere   velocityobstacle.cpp:990
namespace f4m_142564310 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

namespace VelocityObstacle {

struct ObstacleMovingSphere {
    ObstacleMovingSphere(const NiPoint3& arCenter, float afRadius, const NiPoint3& arVelocity)
        : Center(arCenter), fRadius(afRadius), Velocity(arVelocity) {}

    NiPoint3 Center;
    float fRadius;
    NiPoint3 Velocity;
};

namespace Utilities {

// src: PC_PDB_2019 0x142564310
bool BuildVOForMovingSphere(float afMyRadius, const NiPoint3& arTargetLocation, float afTargetRadius, const NiPoint3& arTargetVelocity,
                            ObstacleMovingSphere& arOutObstacle) {
    arOutObstacle = ObstacleMovingSphere(arTargetLocation, afMyRadius + afTargetRadius, arTargetVelocity);
    return true;
}

}
}
}   // namespace f4m_142564310

// @f4 0x142564390
// VelocityObstacle::Utilities::BuildVOsFromNavmeshEdges   velocityobstacle.cpp:1093
namespace f4m_1425643a0 {
void VelocityObstacle_Utilities_DoBuildVOsFromNavmeshEdges();

void VelocityObstacle_Utilities_BuildVOsFromNavmeshEdges(void)
{
    VelocityObstacle_Utilities_DoBuildVOsFromNavmeshEdges();
    return;
}
}   // namespace f4m_1425643a0

// @f4 0x142564fb0
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<120> >::CopyTo<NiPoint3,BSTSmallArrayHeapAllocator<120> >   bstarray.inl:166
namespace f4m_142564fc0 {
template <int V0>
class BSTSmallArrayHeapAllocator;

template <>
class BSTSmallArrayHeapAllocator<120>
{
public:
    __declspec(align(8)) unsigned char ExtendedBuffer[0x80];
};

template <class T, class Allocator>
class BSTArray;

template <class T, int N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(this->ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(this->ExtendedBuffer + 8) : *reinterpret_cast<T**>(this->ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(this->ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(this->ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x142564fc0
template <>
template <>
bool BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120> >::CopyTo<NiPoint3, BSTSmallArrayHeapAllocator<120> >(BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >(&arDestArray), uiCapacity, size, sizeof(NiPoint3)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_142564fc0

// @f4 0x1425663d0
// BSScrapArray<BSScrapArray<BSFastNavmeshVertHandle> *>::~BSScrapArray<BSScrapArray<BSFastNavmeshVertHandle> *>
namespace f4m_1425663e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1425663e0

// @f4 0x142566400
// BSScrapArray<BSFastNavmeshVertHandle>::~BSScrapArray<BSFastNavmeshVertHandle>
namespace f4m_142566410 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142566410

// @f4 0x1425664f0
// BSTSmallArray<NiPoint3,10>::~BSTSmallArray<NiPoint3,10>
namespace f4m_142566500 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_142566500 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_142566500 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_142566500 allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray_142566500::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_142566500

// @f4 0x142566b00
// BSScrapArray<BSFastNavmeshVertHandle>::`scalar deleting destructor'
namespace f4m_142566b10 {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* self, void* ptr);

struct Cls_142566b10 {
    uint8_t unk00[8];
    void* ptr08;
    uint8_t unk10[8];
    uint32_t count18;
};

extern "C" Cls_142566b10* BSScrapArray_scalar_deleting_destructor(Cls_142566b10* self, uint32_t flags)
{
    if (self->ptr08 != nullptr) {
        BSScrapArrayAllocator_Deallocate(self);
        self->count18 = 0;
    }
    BSTArrayBase_dtor(&self->count18);
    if (flags & 1) {
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) - 8),
                      reinterpret_cast<uint8_t*>(self) - 8);
    }
    return self;
}
}   // namespace f4m_142566b10

// @f4 0x142566ba0
// VelocityObstacle::Utilities::BuildOpenEdgeListsVisitor::`scalar deleting destructor'
namespace f4m_142566bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathing_EdgeFoundVisitor_dtor(void*, int);

void* Utilities_BuildOpenEdgeListsVisitor_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPathing_EdgeFoundVisitor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142566bb0

// @f4 0x142566d60
// BSTArray<VelocityObstacle::ObstaclePolygon,BSTSmallArrayHeapAllocator<672> >::Add   bstarray.inl:616
namespace f4m_142566d70 {
// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>  src: modding community (Buffout 4 PDB)
struct ObstaclePolygonArraySmall672 : BSTSmallArrayHeapAllocator<672>, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)

    // BSTArray::ConstructDefaultItems(uint,uint)  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t first, uint32_t count);
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t ObstaclePolygonArraySmall672::Add()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<672> > allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, 0xA8  /* sizeof(VelocityObstacle::ObstaclePolygon) */);
    if (index != (uint32_t)-1) {
        BSTArray_ConstructDefaultItems(index, 1);
    }
    return index;
}
}   // namespace f4m_142566d70

// @f4 0x142566dd0
// BSTArray<VelocityObstacle::ObstaclePolygon,BSScrapArrayAllocator>::Add   bstarray.inl:616
namespace f4m_142566de0 {
extern const void* const DAT_142c49db8[];
extern void BSTArray_ConstructDefaultItems_2(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultScrapEntryOfSizeA8(uint8_t* fields) {
    const void* callback[] = {DAT_142c49db8, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x10);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xa8);
    if (index != UINT32_MAX) {
        BSTArray_ConstructDefaultItems_2(fields, index, 1);
    }
    return index;
}
}   // namespace f4m_142566de0

// @f4 0x142566e30
// BSTArray<VelocityObstacle::ObstaclePolygon,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_142566e40 {
extern const void* const DAT_142c4a948[];
extern void BSTArray_ConstructDefaultItems_3(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultHeapEntryOfSizeA8(uint8_t* fields) {
    const void* callback[] = {DAT_142c4a948, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x8);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xa8);
    if (index != UINT32_MAX) {
        BSTArray_ConstructDefaultItems_3(fields, index, 1);
    }
    return index;
}
}   // namespace f4m_142566e40

// @f4 0x142b405a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b405b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b405b0

// @f4 0x142b405c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b405d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b405d0

// @f4 0x142b405e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b405f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b405f0
