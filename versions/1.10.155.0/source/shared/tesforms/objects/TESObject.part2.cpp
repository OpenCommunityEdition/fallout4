#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x140324620
// TESBoundObject::SetBoundMinMax   tesobject.cpp:831
namespace f4m_140324630 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  void setAll(float value) { x = y = z = value; }
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &p) {
    x -= p.x;
    y -= p.y;
    z -= p.z;
    return *this;
  }
  bool fitsShort() const {
    return x <= 32767.0f && x >= -32768.0f && y <= 32767.0f && y >= -32768.0f &&
           z <= 32767.0f && z >= -32768.0f;
  }
};
struct NiRTTI {
  const char *name;
  const NiRTTI *parent;
};
struct NiExtraData {
  virtual ~NiExtraData();
  virtual void *getObject();
  virtual const NiRTTI *getRTTI() const;
  bool isKindOf(const NiRTTI *expected) const {
    for (const NiRTTI *type = getRTTI(); type; type = type->parent)
      if (type == expected)
        return true;
    return false;
  }
  char dataState[0x10];
};
struct BSBound : NiExtraData {
  NiPoint3 center, extents;
};
struct ShortPoint {
  short x, y, z;
  bool operator==(const ShortPoint &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
  void set(const NiPoint3 &p) {
    x = (short)p.x;
    y = (short)p.y;
    z = (short)p.z;
  }
};
struct TESBoundObject {
  char formState[0x20];
  ShortPoint low, high;
};
struct NiAVObject;
struct NiMatrix3;
struct BSFixedString;
extern BSFixedString BSBound_TagS;
extern NiRTTI BSBound_ms_RTTI;
extern NiPoint3 NiPoint3_ZERO;
extern NiMatrix3 NiMatrix3_IDENTITY;
extern unsigned DAT_1458e3858;
extern ShortPoint DAT_1458e3850;
extern NiExtraData *NiObjectNET_GetExtraData(NiAVObject *, const BSFixedString &);
extern bool TESBoundObject_CalcBoundingBox(TESBoundObject *, NiAVObject *, NiPoint3 &,
                          NiPoint3 &, const NiPoint3 &, const NiMatrix3 &,
                          const float &);
void TESBoundObject_SetBoundMinMax(TESBoundObject *object, NiAVObject *node) {
  if (!node)
    return;
  if (object->low.x != -32768) {
    if (!(object->low == object->high))
      return;
    if (!(DAT_1458e3858 & 1)) {
      DAT_1458e3858 |= 1;
      DAT_1458e3850.x = 0;
      DAT_1458e3850.y = 0;
      DAT_1458e3850.z = 0;
    }
    if (!(object->low == DAT_1458e3850))
      return;
  }
  NiPoint3 lo, hi;
  lo.setAll(FLT_MAX);
  hi.setAll(-FLT_MAX);
  NiExtraData *extra = NiObjectNET_GetExtraData(node, BSBound_TagS);
  BSBound *bound =
      extra ? (extra->isKindOf(&BSBound_ms_RTTI) ? static_cast<BSBound *>(extra)
                                               : 0)
            : 0;
  if (bound) {
    lo = bound->center;
    lo -= bound->extents;
    hi = bound->center;
    hi += bound->extents;
  } else if (!TESBoundObject_CalcBoundingBox(object, node, lo, hi, NiPoint3_ZERO, NiMatrix3_IDENTITY,
                            1.0f)) {
    lo = NiPoint3_ZERO;
    hi = NiPoint3_ZERO;
  }
  if (lo.fitsShort() && hi.fitsShort()) {
    object->low.set(lo);
    object->high.set(hi);
  }
}
}   // namespace f4m_140324630
