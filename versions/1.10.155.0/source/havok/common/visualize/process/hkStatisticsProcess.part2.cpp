#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141a90000
// hkStatisticsProcess::hkStatisticsProcess   hkstatisticsprocess.cpp:36
namespace f4m_141a90010 {
class hkStructureLayout {
public:
  struct LayoutRules {
    hkUint8 m_bytesInPointer, m_littleEndian, m_reusePaddingOptimization,
        m_emptyBaseClassOptimization;
  } m_rules;
  hkStructureLayout(const LayoutRules &);
};
class hkObjectCopier {
public:
  enum ObjectCopierFlagBits { FLAG_NONE = 0 };
};
typedef hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned> CopierFlags;
class hkPlatformObjectWriter {
public:
  class Cache;
};
class hkArrayStreamWriter : public hkStreamWriter {
public:
  hkArrayBase<char> *m_arr;
  hkMemoryAllocator &m_allocator;
  int m_offset, m_ownerShip;
  hkArrayStreamWriter(hkArray<char> &arr)
      : m_arr(&arr), m_allocator(hkContainerHeapAllocator::s_alloc),
        m_offset(arr.getSize()), m_ownerShip(1) {
    m_arr->_reserve(m_allocator, m_arr->getSize() + 1);
    m_arr->begin()[m_arr->getSize()] = 0;
  }
  ~hkArrayStreamWriter() {
    if (!m_ownerShip) {
      hkArrayBase<char> *owned = m_arr;
      if (owned)
        hkMemoryRouter::getInstance().heap().blockFree(owned, sizeof(*owned));
    }
  }
  virtual hkBool isOk() const;
  virtual int write(const void *, int);
};
class hkObjectSerialize {
public:
  struct GlobalFixup {
    int fromOffset;
    hkUint64 toID, toClassID;
  };
  static int writeObject(hkStreamWriter *, const hkStructureLayout &, hkUint64,
                         const void *, const hkClass &, hkArray<GlobalFixup> &,
                         hkPlatformObjectWriter::Cache *, CopierFlags);
};

struct hkMonitorStreamFrameInfo {
  hkStringPtr m_heading;
  int m_indexOfTimer0, m_indexOfTimer1, m_absoluteTimeCounter;
  float m_timerFactor0, m_timerFactor1;
  int m_threadId, m_frameStreamStart, m_frameStreamEnd;
  hkMonitorStreamFrameInfo();
};
class hkProcessContext;
class hkProcess {
public:
  virtual ~hkProcess();
  bool m_selectable;
  void *m_inStream, *m_outStream, *m_displayHandler, *m_processHandler;
  hkProcess(bool selectable) : m_selectable(selectable) {}
};
class hkStatisticsProcess : public hkReferencedObject, public hkProcess {
public:
  hkArray<hkProcessContext *> m_contexts;
  hkArray<char> m_frameInfoBuffer, m_streamBuffer;
  hkStatisticsProcess(const hkArray<hkProcessContext *> &);
  virtual ~hkStatisticsProcess();
};
extern unsigned __int64 hkStopwatch_getTicksPerSecond();
extern hkStructureLayout::LayoutRules hkStructureLayout_MsvcWin32LayoutRules;
extern hkClass hkMonitorStreamFrameInfoClass;
// src: PC_PDB_2019 0x141a90010
hkStatisticsProcess::hkStatisticsProcess(
    const hkArray<hkProcessContext *> &contexts)
    : hkProcess(true) {
  hkMonitorStreamFrameInfo info;
  info.m_heading = static_cast<const char *>(0);
  info.m_indexOfTimer1 = 1;
  info.m_absoluteTimeCounter = 0;
  info.m_indexOfTimer0 = 0;
  info.m_timerFactor0 = 1000.0f / float(hkStopwatch_getTicksPerSecond());
  info.m_timerFactor1 = 1.0f;
  {
    hkArray<hkObjectSerialize::GlobalFixup> fixups;
    hkArrayStreamWriter writer(m_frameInfoBuffer);
    {
      hkStructureLayout layout(hkStructureLayout_MsvcWin32LayoutRules);
      hkObjectSerialize::writeObject(&writer, layout, 1, &info, hkMonitorStreamFrameInfoClass,
                                     fixups, 0, CopierFlags(2));
    }
  }
  m_contexts = contexts;
}
}   // namespace f4m_141a90010
