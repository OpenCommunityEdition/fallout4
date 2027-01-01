#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141f51af0
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_141f51b00 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141f51b00

// @f4 0x141f51b10
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_141f51b20 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141f51b20

// @f4 0x141f51b40
// hkbPinBonesGenerator::hkbPinBonesGenerator   hkbpinbonesgenerator.cpp:21
namespace f4m_141f51b50 {
class hkbNode_FUN_1418bb520 {
public:
    explicit hkbNode_FUN_1418bb520(int nodeType) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x28];
    uint64_t flags;                 // 0x30
    unsigned char nodeTail[0x18];
};

class GeneratorState_FUN_141872490 {
public:
    GeneratorState_FUN_141872490() throw();
private:
    unsigned char state[0x28];
};

// src: RTTI.
class hkbGenerator : public hkbNode_FUN_1418bb520 {
protected:
    explicit hkbGenerator(int nodeType) throw() : hkbNode_FUN_1418bb520(nodeType), output(0) {}
private:
    GeneratorState_FUN_141872490 generatorState;
    void* output;
    unsigned char generatorPadding[8];
};

struct PinBonesFields_141f51b50 {
    PinBonesFields_141f51b50() throw() : m_referenceFrameGenerator(0), m_pinnedGenerator(0), m_boneIndices(0) {}
    void* m_referenceFrameGenerator;    // 0x88
    void* m_pinnedGenerator;            // 0x90
    void* m_boneIndices;                // 0x98
};

struct Fraction_141f51b50 {
    Fraction_141f51b50() throw() : value(1.0f) {}
    float value;                        // 0xa0
};

// src: RTTI.
class hkbPinBonesGenerator : public hkbGenerator {
public:
    hkbPinBonesGenerator();
private:
    PinBonesFields_141f51b50 m_fields;
    float m_fraction;
};

// src: PC_PDB_2019 0x141f51b50
hkbPinBonesGenerator::hkbPinBonesGenerator()
    : hkbGenerator(0xd)
{
    m_fraction = 1.0f;
}
}   // namespace f4m_141f51b50

// @f4 0x141f51dd0
// hkbPinBonesGenerator::~hkbPinBonesGenerator   hkbpinbonesgenerator.cpp:57
namespace f4m_141f51de0 {
// src: PC_PDB_2019 0x141f51de0 hkbPinBonesGenerator::~hkbPinBonesGenerator
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThis();
    long m_refDword;
    void removeReference() {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThis();
        }
    }
};

template <class T> class hkRefPtr {
public:
    T* m_pntr;
    ~hkRefPtr() {
        if (m_pntr) m_pntr->removeReference();
        m_pntr = 0;
    }
};

class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    char pad[0x88 - 0x10];
};
class hkbBoneIndexArray : public hkReferencedObject {};

class hkbPinBonesGenerator : public hkbGenerator {
public:
    virtual ~hkbPinBonesGenerator() throw();
    hkRefPtr<hkbGenerator> m_referenceFrameGenerator;
    hkRefPtr<hkbGenerator> m_pinnedGenerator;
    hkRefPtr<hkbBoneIndexArray> m_boneIndices;
    float m_fraction;
};

hkbPinBonesGenerator::~hkbPinBonesGenerator() throw()
{
}
}   // namespace f4m_141f51de0

// @f4 0x141f51ef0
// hkbPinBonesGenerator::collectBindables   hkbpinbonesgenerator.cpp:61
namespace f4m_141f51f00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0(void*);
};

struct Object2
{
    uint8_t pad0[0x98];
    Object3* m98; // +0x98
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};


void hkbPinBonesGenerator_collectBindables(Object2* apArg1, Object* apArg2)
{
    apArg2->vf0(apArg1);
    if (apArg1->m98 != 0)
    {
        apArg1->m98->vf4(apArg2);
    }
}
}   // namespace f4m_141f51f00

// @f4 0x141f51f40
// hkbPinBonesGenerator::getChildren   hkbpinbonesgenerator.cpp:73
namespace f4m_141f51f50 {
extern "C" {
extern void* hkContainerHeapAllocator_s_alloc;
void __fastcall hkArrayUtil_reserve(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo_141f51f50 {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo_141f51f50() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct_141f51f50(ChildInfo_141f51f50* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo_141f51f50();
    }
}

struct ChildInfoArray_141f51f50 {
    ChildInfo_141f51f50* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, this, newCap, (int)sizeof(ChildInfo_141f51f50));
        }
        construct_141f51f50(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo_141f51f50 {
    ChildInfoArray_141f51f50* m_childInfos;
};

struct Node_141f51f50 {
    uint8_t pad00[0x88];
    void* m_childB;
    void* m_childA;

    void getChildren(int flags, ChildrenInfo_141f51f50& childrenInfo);
};

// Populates the child info list with the pin-bones generator's two child nodes.
// src: PC_PDB_2019 0x141f51f50
void Node_141f51f50::getChildren(int flags, ChildrenInfo_141f51f50& childrenInfo) {
    if (m_childA != 0 && m_childB != 0) {
        childrenInfo.m_childInfos->setSize(2);
        childrenInfo.m_childInfos->m_data[0].m_node = m_childA;
        childrenInfo.m_childInfos->m_data[1].m_node = m_childB;
        if (flags & 1) {
            childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
        }
    }
}
}   // namespace f4m_141f51f50

// @f4 0x141f52050
// hkbPinBonesGenerator::isValid   hkbpinbonesgenerator.cpp:91
namespace f4m_141f52060 {
extern void hkStringPtr_op_assign(uint64_t, uint64_t);

uint8_t hkbPinBonesGenerator_isValid(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  if (*(int64_t *)(argument1 + 0x88) == 0) {
    hkStringPtr_op_assign((uint64_t)(argument3), (uint64_t)("You must specify a reference frame generator."));
    return 0;
  }
  if (*(int64_t *)(argument1 + 0x90) == 0) {
    hkStringPtr_op_assign((uint64_t)(argument3), (uint64_t)("You must specify a pinnedGenerator."));
    return 0;
  }
  return 1;
}
}   // namespace f4m_141f52060

// @f4 0x141f520b0
// hkbPinBonesGenerator::cloneNode   hkbpinbonesgenerator.cpp:108
namespace f4m_141f520c0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbPinBonesGenerator_ctor(uint64_t, uint64_t);

void hkbPinBonesGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xa8));
  if (value1 == 0) {
    return;
  }
  hkbPinBonesGenerator_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141f520c0

// @f4 0x141f52100
// hkbPinBonesGenerator::generate   hkbpinbonesgenerator.cpp:116
namespace f4m_141f52110 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkQsTransformf_identityStorage hkQsTransformf_identityStorage_f

extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  bool memoryAvailable() const { return m_end < m_capacityMinus16; }
  TimerCommand *getEnd() { return m_end; }
  void setEnd(TimerCommand *e) { m_end = e; }
  void timer(const char *name) {
    if (memoryAvailable()) {
      TimerCommand *h = getEnd();
      h->name = name;
      h->ticks = static_cast<unsigned>(__rdtsc());
      setEnd(h + 1);
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
};

class hkaSkeleton {
public:
  char m_pad[0x18];
  hkArray<hkInt16> m_parentIndices;
};

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  hkQsTransformf *transforms(int id) const {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) +
                                              m_tracks->m_trackHeaders[id].m_dataOffset);
  }
  int getNumPoseLocal() const { return hasTrack(2) ? m_tracks->m_trackHeaders[2].m_numData : 0; }
};

class hkbGeneratorOutputUtils {
public:
  static void copyGeneratorOutput(const hkbGeneratorOutput &from, hkbGeneratorOutput &to);
  static bool isBoneWithinRange(const hkbGeneratorOutput &output, const hkaSkeleton &skeleton, short leafwardBoneIdx,
                                short rootwardBoneIdx);
};

class hkbLodUtils {
public:
  static void transformLocalBoneToModelBone(int boneIndexIn, const hkbGeneratorOutput &output,
                                            const hkaSkeleton *skeleton, hkQsTransformf &boneModelOut);
};

struct hkbCharacterSetup {
  char m_pad[0x20];
  const hkaSkeleton *m_animationSkeleton;
};

struct hkbCharacter {
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbContext {
public:
  hkbCharacter *m_character;
};

class hkbBoneIndexArray {
public:
  char m_pad[0x30];
  hkArray<hkInt16> m_boneIndices;
};

class hkbGenerator;

class hkbPinBonesGenerator {
public:
  virtual void generate(const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput,
                        hkbGeneratorOutput &output, float timeOffset) const;

  char m_pad[0x80];
  hkbGenerator *m_referenceFrameGenerator;
  hkbGenerator *m_pinnedGenerator;
  hkbBoneIndexArray *m_boneIndices;
  float m_fraction;
};

// src: PC_PDB_2019 0x141f52110
void hkbPinBonesGenerator::generate(const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput,
                                    hkbGeneratorOutput &output, float timeOffset) const
{
  hkMonitorStream &stream = hkMonitorStream::getInstance();
  stream.timer("TthkbPinBonesGenerator::generate");

  if (activeChildrenOutput[0]->getNumPoseLocal() != 0 && activeChildrenOutput[0]->hasTrack(2) &&
      activeChildrenOutput[1]->hasTrack(2)) {
    hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);

    const hkaSkeleton *skeleton = context.m_character->m_setup->m_animationSkeleton;
    const hkInt16 *parentIndices = skeleton->m_parentIndices.begin();
    hkQsTransformf *poseLocal = output.transforms(2);
    int numBoneIndices = 0;
    if (m_boneIndices) {
      numBoneIndices = m_boneIndices->m_boneIndices.getSize();
    }
    const hkQsTransformf &worldFromModel = *output.transforms(0);
    const hkQsTransformf &refWorldFromModel = *activeChildrenOutput[1]->transforms(0);

    for (int i = 0; i < numBoneIndices; i++) {
      const hkInt16 boneIndex = m_boneIndices->m_boneIndices[i];
      if (hkbGeneratorOutputUtils::isBoneWithinRange(output, *skeleton, boneIndex, 0)) {
        const hkInt16 parentIndex = parentIndices[boneIndex];
        hkQsTransformf parentModel;
        hkQsTransformf parentWorld;
        if (parentIndex != -1) {
          hkQsTransformf modelFromParent;
          hkbLodUtils::transformLocalBoneToModelBone(parentIndex, output, skeleton, modelFromParent);
          parentModel = modelFromParent;
          parentWorld.setMul(worldFromModel, modelFromParent);
        } else {
          parentWorld = worldFromModel;
          parentModel = hkQsTransformf::getIdentity();
        }

        hkQsTransformf boneModel;
        const hkVector4f &boneTranslation = poseLocal[boneIndex].m_translation;
        hkVector4f extraTrans;
        extraTrans._setRotatedDir(parentModel.m_rotation, boneTranslation);
        boneModel.m_translation.setAdd(parentModel.m_translation, extraTrans);
        boneModel.m_rotation.setMul(parentModel.m_rotation, poseLocal[boneIndex].m_rotation);
        boneModel.m_scale.setMul(parentModel.m_scale, poseLocal[boneIndex].m_scale);
        hkQsTransformf boneWorld;
        boneWorld.setMul(worldFromModel, boneModel);

        hkQsTransformf refBoneWorld;
        {
          hkQsTransformf refBoneModel;
          hkbLodUtils::transformLocalBoneToModelBone(boneIndex, *activeChildrenOutput[1], skeleton, refBoneModel);
          refBoneWorld.setMul(refWorldFromModel, refBoneModel);
        }

        hkQsTransformf blended;
        blended.setInterpolate4(boneWorld, refBoneWorld, hkSimdFloat32(m_fraction));

        poseLocal[boneIndex].setMulInverseMul(parentWorld, blended);
      }
    }
  }

  stream.timer(DAT_142c630d0);
}
}   // namespace f4m_141f52110

// @f4 0x141f52980
// hkbPinBonesGenerator::updateSync   hkbpinbonesgenerator.cpp:183
namespace f4m_141f52990 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct hkbPinBonesGenerator;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

struct hkbPinBonesGenerator
{
    void updateSync(Object* context);
    uint8_t pad0[0x78];
    Object7* m78; // +0x78
    uint8_t pad80[0x10];
    void* m90; // +0x90
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object6
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

struct Object7
{
    uint8_t pad0[0x8e];
    unsigned char m8e; // +0x8e
};

extern int hkMemoryRouter_s_memoryRouter;
void* hkString_memCpy(void*, void*, int);
Object6* hkbBehaviorGraph_getNodeClone(void*, void*);
void* hkbGeneratorSyncInfo_ctor(void*);
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141f52990
void hkbPinBonesGenerator::updateSync(Object* context)
{
    void* value = context->m8;
    if (context->m8 == 0)
    {
        value = context->m0->m80;
    }
    if (this->m78 == 0)
    {
        Object4* result = (Object4*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* result2 = result->m58->vf1(0xa8);
        void* value5 = result2;
        if (result2 != 0)
        {
            void* result3 = hkbGeneratorSyncInfo_ctor(result2);
            value5 = result3;
        }
        this->m78 = (Object7*)value5;
    }
    Object7* value6 = this->m78;
    Object6* result4 = (Object6*)(hkbBehaviorGraph_getNodeClone(value, this->m90));
    hkString_memCpy(value6, result4->m78, 0xa8);
    value6->m8e = 0;
}
}   // namespace f4m_141f52990

// @f4 0x141f52a20
// hkbPinBonesGenerator::computePartitionInfo   hkbpinbonesgenerator.cpp:192
namespace f4m_141f52a30 {
void hkbPinBonesGenerator_computePartitionInfo(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(*argument2 + 8);
  *(uint32_t *)(argument1 + 0x50) = *(uint32_t *)(value1 + 0x50);
  *(uint32_t *)(argument1 + 0x54) = *(uint32_t *)(value1 + 0x54);
  *(uint32_t *)(argument1 + 0x58) = *(uint32_t *)(value1 + 0x58);
  *(uint32_t *)(argument1 + 0x5c) = *(uint32_t *)(value1 + 0x5c);
  *(uint32_t *)(argument1 + 0x60) = *(uint32_t *)(value1 + 0x60);
  *(uint32_t *)(argument1 + 100) = *(uint32_t *)(value1 + 100);
  *(uint32_t *)(argument1 + 0x68) = *(uint32_t *)(value1 + 0x68);
  *(uint32_t *)(argument1 + 0x6c) = *(uint32_t *)(value1 + 0x6c);
  *(uint32_t *)(argument1 + 0x70) = *(uint32_t *)(value1 + 0x70);
  *(uint32_t *)(argument1 + 0x74) = *(uint32_t *)(value1 + 0x74);
  return;
}
}   // namespace f4m_141f52a30

// @f4 0x141f52a70
// hkbPinBonesGenerator::hkbPinBonesGenerator   hkbpinbonesgenerator.cpp:48
namespace f4m_141f52a80 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode_FUN_1418bb890
{
public:
    hkbNode_FUN_1418bb890(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x50 - 8];
};

class hkbGeneratorPartitionInfo_FUN_141872490
{
public:
    hkbGeneratorPartitionInfo_FUN_141872490() throw();
    unsigned char info[0x38];
};

// src: RTTI.
class hkbGenerator : public hkbNode_FUN_1418bb890
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) throw() : hkbNode_FUN_1418bb890(flag) {}
    virtual void Update();
protected:
    hkbGeneratorPartitionInfo_FUN_141872490 m_partitionInfo;    // 0x50
};

// src: RTTI.
class hkbPinBonesGenerator : public hkbGenerator
{
public:
    hkbPinBonesGenerator(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
    void* m_referenceFrameGenerator;    // 0x88
    void* m_pinnedGenerator;            // 0x90
    void* m_boneIndices;                // 0x98
    float m_fraction;                   // 0xa0
};

// src: PC_PDB_2019 0x141f52a80
hkbPinBonesGenerator::hkbPinBonesGenerator(hkFinishLoadedObjectFlag flag) throw()
    : hkbGenerator(flag)
{
    if (flag.m_finishing)
        nodeState[0x3b] = 0xd;
}
}   // namespace f4m_141f52a80

// @f4 0x141f52ac0
// hkbPinBonesGenerator::operator new   hkbpinbonesgenerator.h:22
namespace f4m_141f52ad0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbPinBonesGenerator_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f52ad0

// @f4 0x141f52af0
// hkbPinBonesGenerator::operator delete   hkbpinbonesgenerator.h:22
namespace f4m_141f52b00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbPinBonesGenerator_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f52b00

// @f4 0x141f52b40
// hkbPinBonesGenerator::`scalar deleting destructor'
namespace f4m_141f52b50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbPinBonesGenerator_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f52b50(hkObj* self, uint32_t flags) {
    hkbPinBonesGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f52b50
