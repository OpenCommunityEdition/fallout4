#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x14026c360
// NVFlex::Simulation::step   simulation.cpp:514
namespace f4m_14026c370 {
extern const float DAT_142c4b198;
extern "C" void flexSetFence();
extern "C" void flexWaitFence();
struct FlexExtSmoothTimeStepper {
  float times[128];
  int count;
  float maximum;
  float Pull() const;
  void Push(float dt) {
    int slot = count % 128;
    times[slot] = dt < maximum ? dt : maximum;
    ++count;
  }
};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 operator+(const NiPoint3 &a) const {
    return NiPoint3(x + a.x, y + a.y, z + a.z);
  }
  NiPoint3 operator-(const NiPoint3 &a) const {
    return NiPoint3(x - a.x, y - a.y, z - a.z);
  }
  NiPoint3 operator*(float a) const { return NiPoint3(x * a, y * a, z * a); }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
  void clear() {
    if (this->data)
      size = 0;
  }
};
extern bool BSTArray_SetSize(void *, unsigned);
extern bool BSTArray_SetSize_2(void *, unsigned);
namespace NVFlex {
struct Quaternion {
  float x, y, z, w;
  Quaternion() {}
  Quaternion(float ax, float ay, float az, float aw)
      : x(ax), y(ay), z(az), w(aw) {}
  Quaternion operator+(const Quaternion &a) const {
    return Quaternion(x + a.x, y + a.y, z + a.z, w + a.w);
  }
  Quaternion operator-(const Quaternion &a) const {
    return Quaternion(x - a.x, y - a.y, z - a.z, w - a.w);
  }
  Quaternion operator*(float a) const {
    return Quaternion(x * a, y * a, z * a, w * a);
  }
};
typedef BSTArray<Quaternion, BSTArrayHeapAllocator> Rotations;
typedef BSTArray<NiPoint3, BSTArrayHeapAllocator> Translations;
class Simulation {
public:
  char parametersAndRigidConstraints[0x258];
  struct PinnedArrayAllocator {
    void *data;
    unsigned capacity;
  };
  BSTArray<Quaternion, PinnedArrayAllocator> rigidRotations;
  BSTArray<NiPoint3, PinnedArrayAllocator> rigidTranslations;
  Rotations rigidRotationsPrev;
  Translations rigidTranslationsPrev;
  Rotations rigidRotationsNext;
  Translations rigidTranslationsNext;
  float tickCount;
  char forcesAndParticles[0x378 - 0x2ec];
  FlexExtSmoothTimeStepper timeStepper;

private:
  void updateHostSideSolverData();
  void updateForceFields(float);

public:
  void updateCollisionGeometryCache(float);

private:
  void tick(float);

public:
  void step(float dt, bool smoothReset);
};
// src: PC_PDB_2019 0x14026c370
void Simulation::step(float dt, bool smoothReset) {
  if (smoothReset)
    timeStepper.count = 0;
  timeStepper.Push(dt);
  float elapsed = timeStepper.Pull();
  bool interpolate = true;
  if (elapsed >= 0.01f) {
    tickCount = 0.0f;
    interpolate = false;
  }
  updateHostSideSolverData();
  float minStep = DAT_142c4b198;
  if (interpolate && tickCount != 0.0f && tickCount + elapsed < minStep) {
    flexSetFence();
    flexWaitFence();
  } else {
    float stepTime = elapsed < minStep ? minStep : elapsed;
    updateForceFields(stepTime);
    updateCollisionGeometryCache(stepTime);
    unsigned count = rigidRotations.size;
    if (interpolate && count) {
      BSTArray_SetSize(&rigidRotationsPrev, count);
      BSTArray_SetSize_2(&rigidTranslationsPrev, count);
      memcpy(rigidRotationsPrev.data, rigidRotations.data,
             count * sizeof(Quaternion));
      memcpy(rigidTranslationsPrev.data, rigidTranslations.data,
             count * sizeof(NiPoint3));
    } else {
      rigidRotationsPrev.clear();
      rigidTranslationsPrev.clear();
    }
    tick(stepTime);
    if (interpolate && count) {
      BSTArray_SetSize(&rigidRotationsNext, count);
      BSTArray_SetSize_2(&rigidTranslationsNext, count);
      memcpy(rigidRotationsNext.data, rigidRotations.data,
             count * sizeof(Quaternion));
      memcpy(rigidTranslationsNext.data, rigidTranslations.data,
             count * sizeof(NiPoint3));
    } else {
      rigidRotationsNext.clear();
      rigidTranslationsNext.clear();
    }
  }
  if (interpolate) {
    const float interval = DAT_142c4b198;
    tickCount += elapsed;
    if (tickCount > interval)
      tickCount = tickCount - interval;
    float alpha = tickCount * 100.0f;
    for (unsigned i = 0; i < rigidTranslationsPrev.size; ++i) {
      rigidTranslations[i] =
          rigidTranslationsPrev[i] +
          (rigidTranslationsNext[i] - rigidTranslationsPrev[i]) * alpha;
      rigidRotations[i] =
          rigidRotationsPrev[i] +
          (rigidRotationsNext[i] - rigidRotationsPrev[i]) * alpha;
    }
  }
}
} // namespace NVFlex
}   // namespace f4m_14026c370

// @f4 0x14026fe90
// NiMatrix3::CloseEnough   nimatrix3.h:127
namespace f4m_14026fea0 {
// Single-precision absolute value.  Going through fabsf would take the double
// path on this compiler, while the engine clears the sign bit in place.
// src: reasoned name
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// Tells whether two 12-float records agree component by component within the
// given tolerance.  src: reasoned name
bool WithinTolerance(const float* first, const float* second, float tolerance)
{
    return Abs(first[0] - second[0]) < tolerance
        && Abs(first[1] - second[1]) < tolerance
        && Abs(first[2] - second[2]) < tolerance
        && Abs(first[3] - second[3]) < tolerance
        && Abs(first[4] - second[4]) < tolerance
        && Abs(first[5] - second[5]) < tolerance
        && Abs(first[6] - second[6]) < tolerance
        && Abs(first[7] - second[7]) < tolerance
        && Abs(first[8] - second[8]) < tolerance
        && Abs(first[9] - second[9]) < tolerance
        && Abs(first[10] - second[10]) < tolerance
        && Abs(first[11] - second[11]) < tolerance;
}
}   // namespace f4m_14026fea0

// @f4 0x14026ff90
// NiPoint4::CloseEnough   nipoint4.h:62
namespace f4m_14026ffa0 {
// The four-component point.  src: PC_PDB_2019
class NiPoint4
{
public:
    float v[4];

    bool CloseEnough(NiPoint4 const& aptOther, float afDelta) const;
};

// src: PC_PDB_2019 0x14026ffa0
bool NiPoint4::CloseEnough(NiPoint4 const& aptOther, float afDelta) const
{
    return fabsf(v[0] - aptOther.v[0]) < afDelta
        && fabsf(v[1] - aptOther.v[1]) < afDelta
        && fabsf(v[2] - aptOther.v[2]) < afDelta
        && fabsf(v[3] - aptOther.v[3]) < afDelta;
}
}   // namespace f4m_14026ffa0
