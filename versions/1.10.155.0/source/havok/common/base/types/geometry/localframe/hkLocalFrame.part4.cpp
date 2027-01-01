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

// @f4 0x14198b680
// hkLocalFrame::getLocalPosition   hklocalframe.cpp:51
namespace f4m_14198b690 {
// src: PC_PDB_2019 0x14198b690
// hkLocalFrame::getLocalPosition

struct __declspec(align(16)) hkVector4f
{
    __m128 m_quad;
};

struct __declspec(align(16)) hkTransformf
{
    unsigned char m_rotation[0x30];     // 0x00
    hkVector4f m_translation;           // 0x30
};

class hkLocalFrame
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void getTransform(hkTransformf& transform) const;    // slot 4 (0x20)
    virtual void getLocalPosition(hkVector4f& position) const;
};

void hkLocalFrame::getLocalPosition(hkVector4f& position) const
{
    hkTransformf transform;
    getTransform(transform);
    position.m_quad = transform.m_translation.m_quad;
}
}   // namespace f4m_14198b690

// @f4 0x14198b6b0
// hkLocalFrame::getDescendants   hklocalframe.cpp:62
namespace f4m_14198b6c0 {
typedef float hkReal;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        m_data[m_size] = t;
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    unsigned int m_memSizeAndRefCount;
};

class hkTransformf;
class hkVector4f;
class hkLocalFrameCollector;
class hkLocalFrameGroup;

class hkLocalFrame : public hkReferencedObject
{
public:
    virtual void getLocalTransform(hkTransformf& transform) const = 0;
    virtual void setLocalTransform(const hkTransformf& transform) = 0;
    virtual void getLocalPosition(hkVector4f& position) const;
    virtual void getNearbyFrames(const hkVector4f& target, hkReal maxDistance, hkLocalFrameCollector& collector) const = 0;
    virtual const char* getName() const = 0;
    virtual const hkLocalFrame* getParentFrame() const = 0;
    virtual void setParentFrame(const hkLocalFrame* parentFrame) = 0;
    virtual int getNumChildFrames() const = 0;
    virtual hkLocalFrame* getChildFrame(int i) const = 0;
    virtual const hkLocalFrameGroup* getGroup() const = 0;
    virtual void setGroup(const hkLocalFrameGroup* localFrameGroup) = 0;
    virtual void getDescendants(hkArrayBase<const hkLocalFrame*>& descendants, hkMemoryAllocator& a) const;
};

// Appends every frame below this one, depth first.
// src: PC_PDB_2019 0x14198b6c0
void hkLocalFrame::getDescendants(hkArrayBase<const hkLocalFrame*>& descendants, hkMemoryAllocator& a) const
{
    if (getNumChildFrames() == 0)
    {
        return;
    }
    for (int i = 0; i < getNumChildFrames(); i++)
    {
        const hkLocalFrame* child = getChildFrame(i);
        if (child)
        {
            descendants._pushBack(a, child);
            child->getDescendants(descendants, a);
        }
    }
}
}   // namespace f4m_14198b6c0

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

// @f4 0x14198b8c0
// hkSimpleLocalFrame::setLocalTransform   hklocalframe.cpp:103
namespace f4m_14198b8d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkTransformf
{
    __m128 data[4];
};

class hkSimpleLocalFrame
{
public:
    uint8_t base[0x10];
    hkTransformf m_transform;
    uint8_t unknown050[0x30];
};

void hkSimpleLocalFrame_setLocalTransform(hkSimpleLocalFrame* object, const hkTransformf& transform)
{
    object->m_transform = transform;
}
}   // namespace f4m_14198b8d0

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
