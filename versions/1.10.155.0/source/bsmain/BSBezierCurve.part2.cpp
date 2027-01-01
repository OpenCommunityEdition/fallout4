#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"

// @f4 0x141cf7ec0
// BSBezierCurve::AddSamplePoint   bsbeziercurve.cpp:184
namespace f4m_141cf7ed0 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};

struct BezierSample {
    NiPoint3 point;
    float length;
};

struct SampleArray {
    BezierSample* data;
    uint32_t capacity;
    uint32_t size;

    uint32_t BSTArray_Add();
};

class BSBezierCurve {
public:
    uint8_t pointsArray[0x18];
    SampleArray samples;

    void AddSamplePoint(const NiPoint3& arPoint);
};

// src: PC_PDB_2019 0x141cf7ed0
void BSBezierCurve::AddSamplePoint(const NiPoint3& arPoint)
{
    uint32_t index = samples.BSTArray_Add();
    samples.data[index].point = arPoint;
    samples.data[index].length = (index > 0) ? ((arPoint - samples.data[index - 1].point).Length() + samples.data[index - 1].length) : 0.0f;
}
}   // namespace f4m_141cf7ed0

// @f4 0x141cf8210
// BSBezierCurve::GetBernsteinValue   bsbeziercurve.cpp:59
namespace f4m_141cf8220 {
extern "C" {
extern const float BSBezierCurve_stFactorialTableS[];
float powf_f(float, float);
}

// BSBezierCurve::GetBernsteinValue  // src: PDB 1.10.155
float BSBezierCurve_GetBernsteinValue(void* aSelf, unsigned int auiN, unsigned int auiI, float afTime)
{
    float v4 = 1.0f;
    float v8;
    if (afTime == 0.0f && (float)auiI == 0.0f)
        v8 = 1.0f;
    else
        v8 = powf_f(afTime, (float)auiI);
    if (auiN != auiI || afTime != 1.0f)
        v4 = powf_f(1.0f - afTime, (float)(auiN - auiI));
    return BSBezierCurve_stFactorialTableS[auiN] / (BSBezierCurve_stFactorialTableS[auiN - auiI] * BSBezierCurve_stFactorialTableS[auiI]) * v8 * v4;
}
}   // namespace f4m_141cf8220

// @f4 0x141cf8430
// `anonymous namespace'::GenerateCurveHelper<BSScrapArrayAllocator>   bsbeziercurve.cpp:107
namespace f4m_141cf8440 {
struct CurvePoint {
  float x, y, z;
  void assign(const CurvePoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  float distance(const CurvePoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
  }
};
extern float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;
struct CurveSample {
  CurvePoint position;
  float length;
};
struct CurvePoints : BSTArrayHeapAllocator, BSTArrayBase {
  CurvePoint &operator[](unsigned i) const {
    return static_cast<CurvePoint *>(data)[i];
  }
};
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator *, unsigned, unsigned);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned,
                          unsigned, unsigned);
struct Samples : BSTArrayHeapAllocator, BSTArrayBase {
  void BSTArray_ConstructDefaultItems(unsigned from, unsigned count);
  CurveSample &operator[](unsigned i) {
    return static_cast<CurveSample *>(data)[i];
  }
};
extern bool BSTArray_CopyTo(void *, CurvePoints *);
extern float BSBezierCurve_GetBernsteinValue(const CurvePoints *, unsigned, unsigned, float);
void GenerateCurveHelper_f(void *source, unsigned count, const CurvePoints &controls,
                   Samples &samples, CurvePoints &ends) {
  BSTArray_CopyTo(source, &ends);
  bool resized = true;
  if (count == 0) {
    if (samples.data)
      samples.size = 0;
  } else if (count != samples.size) {
    if (count > samples.capacity) {
      if (samples.capacity == 0)
        resized = BSTArrayHeapAllocator_Allocate(&samples, count, sizeof(CurveSample));
      else
        resized = BSTArrayHeapAllocator_Reallocate(&samples, count, samples.size, 0, 0,
                                sizeof(CurveSample));
      if (resized)
        samples.BSTArray_ConstructDefaultItems(samples.size, count - samples.size);
    } else if (count >= samples.size) {
      samples.BSTArray_ConstructDefaultItems(samples.size, count - samples.size);
    }
  }
  if (resized)
    samples.size = count;
  if (samples.size == 1) {
    samples[0].position.assign(ends[ends.size - 1]);
    samples[0].length = samples[0].position.distance(ends[0]);
    return;
  }
  for (unsigned i = 0; i < samples.size; ++i) {
    unsigned n = controls.size;
    unsigned sampleCount = samples.size;
    unsigned j = 0;
    CurvePoint p = {NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8};
    if (n) {
      const CurvePoint *point = static_cast<CurvePoint *>(controls.data);
      do {
        float w = BSBezierCurve_GetBernsteinValue(&controls, n - 1, j,
                                float(i) / float(sampleCount - 1));
        CurvePoint weighted = {point->x * w, point->y * w, point->z * w};
        p.x += weighted.x;
        p.y += weighted.y;
        p.z += weighted.z;
        ++j;
        ++point;
      } while (j < n);
    }
    samples[i].position.assign(p);
    if (i)
      samples[i].length = samples[i - 1].length +
                          samples[i].position.distance(samples[i - 1].position);
  }
}
}   // namespace f4m_141cf8440

// @f4 0x141cf86d0
// `anonymous namespace'::GenerateCurveHelper<BSTArrayHeapAllocator>   bsbeziercurve.cpp:107
namespace f4m_141cf86e0 {
struct CurvePoint {
  float x, y, z;
  void assign(const CurvePoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  float distance(const CurvePoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
  }
};
extern float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;
struct CurveSample {
  CurvePoint position;
  float length;
};
struct CurvePoints : BSTArrayHeapAllocator, BSTArrayBase {
  CurvePoint &operator[](unsigned i) const {
    return static_cast<CurvePoint *>(data)[i];
  }
};
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator *, unsigned, unsigned);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned,
                          unsigned, unsigned);
struct Samples : BSTArrayHeapAllocator, BSTArrayBase {
  void BSTArray_ConstructDefaultItems(unsigned from, unsigned count);
  CurveSample &operator[](unsigned i) {
    return static_cast<CurveSample *>(data)[i];
  }
};
extern bool BSTArray_CopyTo_2(void *, CurvePoints *);
extern float BSBezierCurve_GetBernsteinValue(const CurvePoints *, unsigned, unsigned, float);
void GenerateCurveHelper_2(void *source, unsigned count, const CurvePoints &controls,
                   Samples &samples, CurvePoints &ends) {
  BSTArray_CopyTo_2(source, &ends);
  bool resized = true;
  if (count == 0) {
    if (samples.data)
      samples.size = 0;
  } else if (count != samples.size) {
    if (count > samples.capacity) {
      if (samples.capacity == 0)
        resized = BSTArrayHeapAllocator_Allocate(&samples, count, sizeof(CurveSample));
      else
        resized = BSTArrayHeapAllocator_Reallocate(&samples, count, samples.size, 0, 0,
                                sizeof(CurveSample));
      if (resized)
        samples.BSTArray_ConstructDefaultItems(samples.size, count - samples.size);
    } else if (count >= samples.size) {
      samples.BSTArray_ConstructDefaultItems(samples.size, count - samples.size);
    }
  }
  if (resized)
    samples.size = count;
  if (samples.size == 1) {
    samples[0].position.assign(ends[ends.size - 1]);
    samples[0].length = samples[0].position.distance(ends[0]);
    return;
  }
  for (unsigned i = 0; i < samples.size; ++i) {
    unsigned n = controls.size;
    unsigned sampleCount = samples.size;
    unsigned j = 0;
    CurvePoint p = {NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8};
    if (n) {
      const CurvePoint *point = static_cast<CurvePoint *>(controls.data);
      do {
        float w = BSBezierCurve_GetBernsteinValue(&controls, n - 1, j,
                                float(i) / float(sampleCount - 1));
        CurvePoint weighted = {point->x * w, point->y * w, point->z * w};
        p.x += weighted.x;
        p.y += weighted.y;
        p.z += weighted.z;
        ++j;
        ++point;
      } while (j < n);
    }
    samples[i].position.assign(p);
    if (i)
      samples[i].length = samples[i - 1].length +
                          samples[i].position.distance(samples[i - 1].position);
  }
}
}   // namespace f4m_141cf86e0
