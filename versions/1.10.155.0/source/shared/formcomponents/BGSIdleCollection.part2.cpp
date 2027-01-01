#include "f4_common.h"
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x14013ff60
// BGSIdleCollection::CopyComponent   bgsidlecollection.cpp:86
namespace f4m_14013ff70 {
// src: PC_PDB_2019 0x14013ff70
// Shared/FormComponents/BGSIdleCollection.cpp

class TESIdleForm;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BGSIdleCollection : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

    unsigned char cIdleFlags;        // 0x08
    unsigned char cIdleCount;        // 0x09
    TESIdleForm** pIdleArray;        // 0x10
    float fTimerCheckForIdle;        // 0x18
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    void MemoryManager_Deallocate(char* apBuffer, void* apData, bool abUnknown);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

inline void* operator new[](size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, auiSize, 0, false);
}

inline void operator delete[](void* apData)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, apData, false);
}

class MemoryContext
{
public:
    MemoryContext(unsigned int auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryContext() { etMemContextS = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

void BGSIdleCollection::CopyComponent(BaseFormComponent* apCopyFC)
{
    MemoryContext context(98);

    BGSIdleCollection* pCopy = dynamic_cast<BGSIdleCollection*>(apCopyFC);
    if (!pCopy)
        return;

    cIdleFlags = pCopy->cIdleFlags;

    delete[] pIdleArray;
    pIdleArray = 0;
    cIdleCount = 0;

    if (pCopy->cIdleCount)
    {
        pIdleArray = new TESIdleForm*[pCopy->cIdleCount];
        memcpy(pIdleArray, pCopy->pIdleArray, pCopy->cIdleCount * sizeof(TESIdleForm*));
        cIdleCount = pCopy->cIdleCount;
    }

    fTimerCheckForIdle = pCopy->fTimerCheckForIdle;
}
}   // namespace f4m_14013ff70

// @f4 0x1401400b0
// BGSIdleCollection::InitComponent   bgsidlecollection.cpp:174
namespace f4m_1401400c0 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence
extern __declspec(thread) unsigned int etMemContextS;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The game's global array new/delete: its heap, no failure check.
inline void* __cdecl operator new[](size_t uiSize)
{
    return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
}

inline void __cdecl operator delete[](void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class TESFile;
class TESFileContainer;
class TESForm;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void UnknownVirtual08();   // placeholder slot, unused here
    virtual void UnknownVirtual10();   // placeholder slot, unused here
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* apOwner);
};

class TESForm : public BaseFormComponent
{
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    TESFileContainer* SourceFiles;     // 0x08
    unsigned int iFormFlags;           // 0x10
    unsigned int iFormID;              // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;           // 0x1a
};

class TESIdleForm : public TESForm
{
public:
    bool CheckIdleEvent() const;
};

class BGSIdleCollection : public BaseFormComponent
{
public:
    virtual void InitComponent(TESForm* apOwner);
    void RemoveIdleAtIndex(unsigned int auiIndex);

    unsigned char cIdleFlags;          // 0x08
    unsigned char cIdleCount;          // 0x09
    TESIdleForm** pIdleArray;          // 0x10
    float fTimerCheckForIdle;          // 0x18
};

// Same unit as the target; the compiler inlines it at one call site.  src: PC_PDB_2019 0x1401406e0
inline void BGSIdleCollection::RemoveIdleAtIndex(unsigned int auiIndex)
{
    AutoMemContext memContext(static_cast<MEM_CONTEXT>(0x62), false, 0, 0);
    if (auiIndex < cIdleCount)
    {
        if (cIdleCount == 1)
        {
            cIdleCount = 0;
            delete[] pIdleArray;
            pIdleArray = 0;
        }
        else
        {
            --cIdleCount;
            TESIdleForm** pNewArray = new TESIdleForm*[cIdleCount];
            if ((int)auiIndex > 0)
                memcpy(pNewArray, pIdleArray, (int)auiIndex * sizeof(TESIdleForm*));
            int iRemaining = cIdleCount - auiIndex;
            if (iRemaining > 0)
                memcpy(&pNewArray[auiIndex], &pIdleArray[auiIndex + 1], iRemaining * sizeof(TESIdleForm*));
            delete[] pIdleArray;
            pIdleArray = pNewArray;
        }
    }
}

// src: PC_PDB_2019 0x1401400c0
void BGSIdleCollection::InitComponent(TESForm* apOwner)
{
    for (unsigned int i = 0; i < cIdleCount; ++i)
    {
        unsigned int iid = (unsigned int)(uintptr_t)pIdleArray[i];
        TESForm::AddCompileIndex(iid, apOwner->GetFile(-1));
        TESIdleForm* pIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(iid));
        if (pIdle)
        {
            if (pIdle->CheckIdleEvent())
            {
                pIdleArray[i] = pIdle;
            }
            else
            {
                RemoveIdleAtIndex(i);
                --i;
            }
        }
        else
        {
            RemoveIdleAtIndex(i);
            --i;
        }
    }
}
}   // namespace f4m_1401400c0

// @f4 0x140140320
// BGSIdleCollection::Load   bgsidlecollection.cpp:224
namespace f4m_140140330 {
void *operator new[](size_t);
void operator delete[](void *);

enum IdleChunk {
  IDLA = 'ALDI',
  IDLB = 'BLDI',
  IDLC = 'CLDI',
  IDLF = 'FLDI',
  IDLN = 'NLDI',
  IDLT = 'TLDI'
};
class TESIdleForm;
class TESFile {
public:
  char fileState[0x2b8];
  unsigned iChunkSize;
};
extern int TESFile_GetTESChunk(TESFile *self);
extern bool TESFile_GetChunkData(TESFile *self, void *apData, unsigned auiMaxSize);
extern void LoadBGSIdleCollectionHelper_LoadIdleArray(TESFile *apFile, unsigned char count,
                          TESIdleForm **&array);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
class BGSIdleCollection {
  void *vtable;
  unsigned char cIdleFlags, cIdleCount;
  TESIdleForm **pIdleArray;
  float fTimerCheckForIdle;

public:
  void Load(TESFile *apFile);
  static bool IsIdleChunk(int chunk) {
    switch (chunk) {
    case IDLA:
    case IDLB:
    case IDLC:
    case IDLF:
    case IDLN:
    case IDLT:
      return true;
    default:
      return false;
    }
  }
};

// src: PC_PDB_2019 0x140140330
void BGSIdleCollection::Load(TESFile *apFile) {
  int chunk = TESFile_GetTESChunk(apFile);
  if (IsIdleChunk(chunk)) {
    switch (chunk) {
    case IDLF:
      TESFile_GetChunkData(apFile, &cIdleFlags, sizeof(cIdleFlags));
      break;
    case IDLC: {
      MemoryContext context(0x62);
      if (apFile->iChunkSize == 1) {
        TESFile_GetChunkData(apFile, &cIdleCount, sizeof(cIdleCount));
      } else {
        unsigned icount = 0;
        TESFile_GetChunkData(apFile, &icount, sizeof(icount));
        cIdleCount = static_cast<unsigned char>(icount);
      }
      if (cIdleCount) {
        if (pIdleArray)
          delete[] pIdleArray;
        pIdleArray = new TESIdleForm *[cIdleCount];
        memset(pIdleArray, 0, cIdleCount * sizeof(*pIdleArray));
      }
      break;
    }
    case IDLA:
      LoadBGSIdleCollectionHelper_LoadIdleArray(apFile, cIdleCount, pIdleArray);
      break;
    case IDLT:
      TESFile_GetChunkData(apFile, &fTimerCheckForIdle, sizeof(fTimerCheckForIdle));
      break;
    }
  }
}
}   // namespace f4m_140140330

// @f4 0x140140540
// BGSIdleCollection::InsertIdleAtIndex   bgsidlecollection.cpp:283
namespace f4m_140140550 {
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

inline void *operator new[](size_t aSize) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState((char *)&DAT_1438cc980, &DAT_1438cce00);
  return DAT_1438cc980.Allocate(aSize, 0, false);
}
inline void operator delete[](void *apMem) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState((char *)&DAT_1438cc980, &DAT_1438cce00);
  DAT_1438cc980.Deallocate(apMem, false);
}

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
  ~MemoryContext() { etMemContextS = previous; }
};

class TESIdleForm;

class BGSIdleCollection {
  void *vtable;
  unsigned char cIdleFlags, cIdleCount;
  TESIdleForm **pIdleArray;
  float fTimerCheckForIdle;

public:
  void InsertIdleAtIndex(TESIdleForm *apIdle, unsigned aiIndex);
};

// src: PC_PDB_2019 0x140140550
void BGSIdleCollection::InsertIdleAtIndex(TESIdleForm *apIdle, unsigned aiIndex) {
  MemoryContext context(0x62);
  if (apIdle) {
    if (!cIdleCount) {
      cIdleCount = 1;
      pIdleArray = new TESIdleForm *[1];
      pIdleArray[0] = apIdle;
    } else {
      ++cIdleCount;
      if (aiIndex > static_cast<unsigned>(cIdleCount - 1))
        aiIndex = cIdleCount - 1;
      TESIdleForm **newArray = new TESIdleForm *[cIdleCount];
      if (aiIndex)
        memcpy(newArray, pIdleArray, aiIndex * sizeof(TESIdleForm *));
      newArray[aiIndex] = apIdle;
      unsigned remaining = cIdleCount - aiIndex - 1;
      if (remaining)
        memcpy(&newArray[aiIndex + 1], &pIdleArray[aiIndex], remaining * sizeof(TESIdleForm *));
      delete[] pIdleArray;
      pIdleArray = newArray;
    }
  }
}
}   // namespace f4m_140140550
