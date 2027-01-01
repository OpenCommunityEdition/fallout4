#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f430a0
// hkbAnimatedSkeletonGenerator::generate   hkbanimatedskeletongenerator.cpp:59
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f430b0 {
#define g_vectorfConstants g_vectorfConstants_f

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
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

class hkbContext;
class hkaSkeleton {
public:
  char referencePoseAndFloats[88];
  hkArray<hkStringPtr> m_floatSlots;
};
class hkaAnimatedSkeleton {
public:
  struct Operations {
    void *controlMethods[5];
    void (*sampleAndCombineAnimations)(hkaAnimatedSkeleton *,hkQsTransformf *,float *);
  } *methods;
  char animationControls[40];
  const hkaSkeleton *m_skeleton;
};
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity,m_numData,m_dataOffset,m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags,m_type;
  };
  struct Tracks {
    int m_numBytes,m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks>id && !(m_tracks->m_trackHeaders[id].m_flags&16);
  }
  hkQsTransformf *transforms(int id) {
    return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks)+m_tracks->m_trackHeaders[id].m_dataOffset);
  }
  int getNumPoseLocal() const {return m_tracks->m_trackHeaders[2].m_numData;}
};
class hkbAnimatedSkeletonGenerator {
  char generatorState[128];
  hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;
public:
  virtual void generate(const hkbContext&,const hkbGeneratorOutput **,hkbGeneratorOutput&,float) const;
};
// src: PC_PDB_2019 0x141f430b0
void hkbAnimatedSkeletonGenerator::generate(const hkbContext& context,const hkbGeneratorOutput **activeChildrenOutput,hkbGeneratorOutput &output,float timeOffset) const {
  output.transforms(0)->setIdentity();
  if ((output.hasTrack(2)?output.getNumPoseLocal():0)>0) {
    hkMonitorStream::getInstance().timer("TthkbAnimatedSkeletonGenerator::generate");
    hkLocalArray<float> tmpFloatSlots(m_animatedSkeleton->m_skeleton->m_floatSlots.getSize());
    tmpFloatSlots.setSize(m_animatedSkeleton->m_skeleton->m_floatSlots.getSize());
    m_animatedSkeleton->methods->sampleAndCombineAnimations(m_animatedSkeleton,output.transforms(2),tmpFloatSlots.begin());
    int count=output.hasTrack(2)?output.getNumPoseLocal()+1:0;
    float *weights=reinterpret_cast<float*>(output.transforms(2)+output.getNumPoseLocal());
    for (int i=0;i<count;++i) weights[i]=1.0f;
    output.m_tracks->m_trackHeaders[2].m_onFraction=1.0f;
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
  }
  output.m_tracks->m_trackHeaders[0].m_onFraction=1.0f;
  if (output.hasTrack(1)) {
    output.transforms(1)->setIdentity();
    output.m_tracks->m_trackHeaders[1].m_onFraction=1.0f;
  }
}
}   // namespace f4m_141f430b0
#pragma pop_macro("g_vectorfConstants")
