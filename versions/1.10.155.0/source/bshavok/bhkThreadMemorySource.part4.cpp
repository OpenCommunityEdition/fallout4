#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e21b00
// bhkThreadMemorySource::bhkThreadMemorySource   bhkthreadmemorysource.cpp:300
namespace f4m_141e21b10 {
struct CriticalSection {
  void *debugInfo;
  long lockCount, recursionCount;
  void *owner;
  void *semaphore;
  size_t spinCount;
};
extern "C" __declspec(dllimport) void InitializeCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void *VirtualAlloc(void *, size_t, unsigned long, unsigned long);
enum { MEM_RESERVE = 0x2000, MEM_COMMIT = 0x1000, PAGE_READWRITE = 4 };

class BSCriticalSection {
public:
  BSCriticalSection() { InitializeCriticalSection(&CriticalSection_); }
  CriticalSection CriticalSection_;
};

struct IMemoryStore;
extern void IMemoryStore_ctor(IMemoryStore *);
struct __declspec(novtable) IMemoryStore {
  IMemoryStore() { IMemoryStore_ctor(this); }
  virtual ~IMemoryStore() {}
};
struct __declspec(novtable) IMemoryHeap : public IMemoryStore {
};

class MemoryManager;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_SetExternalHavokAllocator(MemoryManager *self, IMemoryHeap *apHeap);
inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

extern BSFixedString AllocNameC;

struct HeapBlock;
struct HeapBlockFreeHead;

class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap {
public:
  struct Row;
  struct MegaBlockPage;

  bhkThreadMemorySource(int aiAddressSpaceSize);
  virtual ~bhkThreadMemorySource();

  BSCriticalSection Lock;
  Row *pRowA;
  unsigned short *pSmallRowIndexA;
  unsigned short *pLargeRowIndexA;
  HeapBlock **pListA;
  HeapBlockFreeHead **pLargeFreeTreeA;
  HeapBlock *pFirstBlock;
  HeapBlock *pLastBlock;
  void *pMemoryRoot;
  char *pAllocBase;
  char *pBlockStart;
  char *pAllocEnd;
  char *pCommitEnd;
  char *pBlockPageCommit;
  char *pAddressSpaceEnd;
  MegaBlockPage *pMegaBlockPageList;
  MegaBlockPage *pCurrMegaBlockPageAlloc;
  int iAddressSpaceSize;
  int iTotalFreeBlockPages;
  unsigned int uiUsedRows;
  int iTotalAllocated;
  int iTotalFreeBlocks;
  int iTotalBlocks;
  bool bAllowDecommits;

private:
  void ConstructTables();
};

// src: PC_PDB_2019 0x141e21b10
bhkThreadMemorySource::bhkThreadMemorySource(int aiAddressSpaceSize)
    : pRowA(0), pSmallRowIndexA(0), pLargeRowIndexA(0), pListA(0), pLargeFreeTreeA(0), pFirstBlock(0),
      pLastBlock(0), pMemoryRoot(0), pAllocBase(0), pBlockStart(0), pAllocEnd(0), pBlockPageCommit(0),
      pAddressSpaceEnd(0), pMegaBlockPageList(0), pCurrMegaBlockPageAlloc(0),
      iAddressSpaceSize((aiAddressSpaceSize + 0x1fffff) & ~0x1fffff), iTotalFreeBlockPages(0), uiUsedRows(0),
      iTotalAllocated(0), iTotalFreeBlocks(0), iTotalBlocks(0), bAllowDecommits(true) {
  AllocNameC.QString();
  pMemoryRoot = VirtualAlloc(0, iAddressSpaceSize + 0x40000, MEM_RESERVE, PAGE_READWRITE);
  pAllocBase = reinterpret_cast<char *>((reinterpret_cast<size_t>(pMemoryRoot) + 0x3ffff) & ~size_t(0x3ffff));
  if (pAllocBase) {
    pAddressSpaceEnd = pAllocBase + iAddressSpaceSize;
    AllocNameC.QString();
    if (VirtualAlloc(pAllocBase, 0x40000, MEM_COMMIT, PAGE_READWRITE)) {
      pAllocEnd = pAllocBase;
      pCommitEnd = pAllocBase + 0x40000;
      pBlockPageCommit = pAddressSpaceEnd;
      ConstructTables();
      MemoryManager_SetExternalHavokAllocator(&GetMemoryManager(), this);
    }
  }
}
}   // namespace f4m_141e21b10
