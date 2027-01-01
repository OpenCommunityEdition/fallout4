#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>
#include "MemoryManager.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <stddef.h>
#include <atomic>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "ENUM_FORM_ID.h"
#include "CHUNK_ID.h"
#include "BSSimpleList.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include <string.h>
#include <pshpack1.h>
#include <poppack.h>
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "BSHandleRefObject.h"
#include "NiTransform.h"
#include "BSPointerHandle.h"
#include "NiObject.h"
#include <new>
#include <type_traits>
#include <utility>
#include "BSScrapArray.h"

// @f4 0x1403dafe0
// NavMeshArray::GetNavMeshByID   navmesharray.h:255
namespace f4m_1403daff0 {
typedef uint64_t code_t(...);

extern uint64_t NavMeshArray_ArrayAccessLock;
void BSReadWriteLock_LockForRead(uint64_t);
void BSReadWriteLock_UnlockRead(uint64_t);

int64_t * NavMeshArray_GetNavMeshByID(int64_t *a1,int64_t *a2,unsigned int a3)
{
  int64_t *pl2;
  uint32_t u4;

  BSReadWriteLock_LockForRead((uint64_t)(&NavMeshArray_ArrayAccessLock));
  u4 = 0;
  if (*(uint32_t *)(a1 + 2) != 0) {
    int64_t l1;
    pl2 = (int64_t *)*a1;
    do {
      if (*(int *)(*pl2 + 0x14) == a3) {
        l1 = ((int64_t *)*a1)[u4];
        *a2 = l1;
        if (l1 != 0) {
          _InterlockedIncrement((long *)((uint8_t *)l1 + 0x30));
        }
        {
          BSReadWriteLock_UnlockRead((uint64_t)(&NavMeshArray_ArrayAccessLock));
    return a2;
        }
      }
      ++u4;
      pl2 = pl2 + 1;
    } while (u4 < *(uint32_t *)(a1 + 2));
  }
  *a2 = 0;
BSReadWriteLock_UnlockRead((uint64_t)(&NavMeshArray_ArrayAccessLock));
  return a2;
}
}   // namespace f4m_1403daff0

// @f4 0x1403db060
// NavMeshArray::GetNavMeshByIndex   navmesharray.h:236
namespace f4m_1403db070 {
struct BSReadWriteLock
{
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoReadLock_1403db070
{
    explicit BSAutoReadLock_1403db070(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_1403db070() throw() { lock->UnlockRead(); }

    BSReadWriteLock* lock;
};

class NavMesh
{
public:
    char pad00[0x30];
    volatile long refCount;     // 0x30
};

struct NavMeshPtr_1403db070
{
    NavMeshPtr_1403db070() throw() : pPtr(0) {}
    explicit NavMeshPtr_1403db070(NavMesh* p) throw() : pPtr(p)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }
    NavMesh* pPtr;
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class NavMeshArray
{
public:
    NavMesh** data;         // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    // src: PC_PDB_2019 0x1403db070
    NavMeshPtr_1403db070 GetNavMeshByIndex(uint32_t aiNavMeshIndex);
};

NavMeshPtr_1403db070 NavMeshArray::GetNavMeshByIndex(uint32_t aiNavMeshIndex)
{
    BSAutoReadLock_1403db070 guard(&NavMeshArray_ArrayAccessLock);
    if (aiNavMeshIndex >= size)
        return NavMeshPtr_1403db070();
    return NavMeshPtr_1403db070(data[aiNavMeshIndex]);
}
}   // namespace f4m_1403db070
