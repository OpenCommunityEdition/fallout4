#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14198b610
// hkLocalFrame::getPositionInRoot   hklocalframe.cpp:36
namespace f4m_14198b620 {
typedef void (*Callback0V)(void);
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hkVector4f_setTransformedPos(uint64_t, uint64_t, uint64_t);

void hkLocalFrame_getPositionInRoot(int64_t *argument1,uint64_t argument2)
{
  int64_t *value1;
  uint8_t buffer48 [64];

  ((Callback0V)(*(uint64_t *)(*argument1 + 0x30)))();
  for (value1 = (int64_t *)((Callback1R)(*(uint64_t *)(*argument1 + 0x48)))((uint64_t)(argument1)); value1 != (int64_t *)0x0;
      value1 = (int64_t *)((Callback1R)(*(uint64_t *)(*value1 + 0x48)))((uint64_t)(value1))) {
    ((Callback2V)(*(uint64_t *)(*value1 + 0x20)))((uint64_t)(value1), (uint64_t)(buffer48));
    hkVector4f_setTransformedPos((uint64_t)(argument2), (uint64_t)(buffer48), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_14198b620

// @f4 0x14198b890
// hkSimpleLocalFrame::getLocalTransform   hklocalframe.cpp:98
namespace f4m_14198b8a0 {
struct SourceData {
    uint8_t unknown000[0x10];
    __m128 unknown010;
    __m128 unknown020;
    __m128 unknown030;
    __m128 unknown040;
};

void hkSimpleLocalFrame_getLocalTransform(SourceData* source, __m128* destination)
{
    destination[0] = source->unknown010;
    destination[1] = source->unknown020;
    destination[2] = source->unknown030;
    destination[3] = source->unknown040;
}
}   // namespace f4m_14198b8a0

// @f4 0x14198b8f0
// hkSimpleLocalFrame::getLocalPosition   hklocalframe.cpp:108
namespace f4m_14198b900 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkTransformf
{
public:
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

class hkSimpleLocalFrame
{
public:
    virtual void getLocalPosition(hkVector4f& position) const;

    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
    hkTransformf m_transform;
};

// The frame's position relative to its parent is the translation of its transform.
// src: PC_PDB_2019 0x14198b900
void hkSimpleLocalFrame::getLocalPosition(hkVector4f& position) const
{
    position.m_quad = m_transform.m_translation.m_quad;
}
}   // namespace f4m_14198b900

// @f4 0x14198bc30
// hkSimpleLocalFrame::getGroup   hklocalframe.h:172
namespace f4m_14198bc40 {
struct Obj_14198bc40
{
    char pad[104];
    __int64 f;
};

__int64 hkSimpleLocalFrame_getGroup(Obj_14198bc40* p)
{
    return p->f;
}
}   // namespace f4m_14198bc40

// @f4 0x14198bc40
// hkSimpleLocalFrame::getName   hklocalframe.h:157
namespace f4m_14198bc50 {
struct UnkObject_14198bc50 {
    uint8_t unk00[0x70];
    uint64_t unk70;
};

uint64_t hkSimpleLocalFrame_getName(UnkObject_14198bc50* obj)
{
    return obj->unk70 & ~1ull;
}
}   // namespace f4m_14198bc50

// @f4 0x14198bc50
// hkSimpleLocalFrame::getParentFrame   hklocalframe.h:160
namespace f4m_14198bc60 {
struct Obj_14198bc60
{
    char pad[96];
    __int64 f;
    __int64 hkSimpleLocalFrame_getParentFrame();
};

__int64 Obj_14198bc60::hkSimpleLocalFrame_getParentFrame()
{
    return f;
}
}   // namespace f4m_14198bc60

// @f4 0x14198bc60
// hkSimpleLocalFrame::setParentFrame   hklocalframe.h:163
namespace f4m_14198bc70 {
class hkLocalFrame;
class hkSimpleLocalFrame { public: unsigned __int64 prefix[11]; const hkLocalFrame* m_parentFrame; virtual void setParentFrame(const hkLocalFrame*); };
// src: PC_PDB_2019 0x14198bc70
void hkSimpleLocalFrame::setParentFrame(const hkLocalFrame* parentFrame) { m_parentFrame = parentFrame; }
}   // namespace f4m_14198bc70
