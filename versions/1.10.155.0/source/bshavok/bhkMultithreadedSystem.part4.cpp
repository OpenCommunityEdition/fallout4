#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "Setting.h"
#include "MemoryManager.h"

// @f4 0x141db92a0
// bhkMultithreadedSystem::QuitMTSystem   bhkmultithreadedsystem.cpp:379
namespace f4m_141db92b0 {
struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) {
    etMemContextS = context;
  }
  ~ScopedMemoryContext() { etMemContextS = saved; }
  uint32_t saved;
};

class BSEventFlag {
public:
  void *handle;
};

namespace BSJobs {
class JobList {
public:
  static void operator delete(void *apMem) {
    MemoryManager::Instance().Deallocate(apMem, false);
  }
  ~JobList();
  void *impl;
};
}

class hkThreadPool : public hkReferencedObject {
public:
  char hkThreadPoolData[0x20 - 0x10];
};

class hkJobQueue {
public:
  static void operator delete(void *p, size_t size) {
    hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(size));
  }
  ~hkJobQueue();
  char data[0x350];
};

class bhkMultithreadedSystem {
public:
  void *singletonBase;
  SettingT<INISettingCollection> iNumThreads;
  unsigned int uiMTResourceOwner;
  hkJobQueue *pJobQueue;
  hkThreadPool *pJobThreadPool;
  BSEventFlag JobsComplete;
  BSJobs::JobList *pJobList;
  void QuitMTSystem();
};

// src: PC_PDB_2019 0x141db92b0
void bhkMultithreadedSystem::QuitMTSystem() {
  ScopedMemoryContext context(50);
  if (uiMTResourceOwner) {
    delete pJobQueue;
    pJobQueue = 0;
    if (pJobThreadPool)
      pJobThreadPool->removeReference();
    pJobThreadPool = 0;
    delete pJobList;
    pJobList = 0;
  }
  uiMTResourceOwner = 0;
}
}   // namespace f4m_141db92b0
