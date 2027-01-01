#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <windows.h>
#include "havok_base.h"
#include <intrin.h>
#include <Windows.h>

// @f4 0x1419b6fb0
// hkbSharedEventQueue::transferEvents   hkbsharedeventqueue.cpp:15
namespace f4m_1419b6fc0 {
struct CriticalSection;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection*);

class hkbNode;
class hkbEventPayload;
class hkbCharacter;

class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
  hkbEvent() : m_id(-1), m_payload(0), m_sender(0) {}
  hkbEvent(const hkbEvent &o) : m_id(o.m_id), m_payload(o.m_payload), m_sender(o.m_sender) {}
};

template <typename T> class hkQueue {
public:
  void setCapacity(int n);
  __forceinline void increaseCapacity() {
    if (m_capacity == 0) {
      setCapacity(8);
    } else {
      setCapacity(m_capacity * 2);
    }
  }
  __forceinline void enqueue(const T &element) {
    if (m_elementsInUse >= m_capacity) {
      increaseCapacity();
    }
    if (m_tail == m_capacity) {
      m_tail = 0;
    }
    m_data[m_tail++] = element;
    m_elementsInUse++;
  }
  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

struct hkbEventQueueMap { char pad[0x10]; };

extern unsigned __int64 hkMapBase_getWithDefault(const void *self, unsigned __int64 key, unsigned __int64 def);

class hkbSharedEventQueue {
public:
  struct QueueEntry {
    hkbEvent m_event;
    const hkbCharacter *m_character;
    int m_order;
    int m_pad;
  };
  void transferEvents(const hkbEventQueueMap &queues);

  hkArray<QueueEntry> m_entries;
  CriticalSection *m_cs[1];
};

// src: PC_PDB_2019 0x1419b6fc0
void hkbSharedEventQueue::transferEvents(const hkbEventQueueMap &queues) {
  EnterCriticalSection((CriticalSection *)&m_cs);
  const int n = m_entries.getSize();
  for (int i = 0; i < n; i++) {
    hkQueue<hkbEvent> *q = (hkQueue<hkbEvent> *)hkMapBase_getWithDefault(
        &queues, (unsigned __int64)m_entries[i].m_character, 0);
    if (q) {
      hkbEvent e = m_entries[i].m_event;
      q->enqueue(e);
    }
  }
  m_entries.setSize(0);
  LeaveCriticalSection((CriticalSection *)&m_cs);
}
}   // namespace f4m_1419b6fc0

// @f4 0x1419b7140
// hkbSharedEventQueue::sortDeterministically   hkbsharedeventqueue.cpp:41
namespace f4m_1419b7150 {
struct CriticalSection;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection*);

class hkbCharacter;
struct hkbEventQueueMap { char pad[0x10]; };

class hkbSharedEventQueue {
public:
    struct QueueEntry {
        char event[0x18];
        const hkbCharacter* m_character;
        int m_order;
        int m_pad;
    };
    QueueEntry* m_data;
    int m_size;
    int m_capacityAndFlags;
    CriticalSection* m_cs[1];
    void sortDeterministically(const hkbEventQueueMap& m);
};

extern unsigned __int64 hkMapBase_getWithDefault(const void* self, unsigned __int64 key, unsigned __int64 def);
extern void hkAlgorithm_quickSortRecursive(hkbSharedEventQueue::QueueEntry* arr, int d, int h, void* cmp);
extern char hkbSharedEventQueue_compareQueueEntries;

// src: PC_PDB_2019 0x1419b7150
void hkbSharedEventQueue::sortDeterministically(const hkbEventQueueMap& m)
{
    EnterCriticalSection((CriticalSection*)&m_cs);
    const int n = m_size;
    for (int i = 0; i < n; i++) {
        const hkbCharacter* c = m_data[i].m_character;
        int o = (int)hkMapBase_getWithDefault(&m, (unsigned __int64)c, (unsigned __int64)-1);
        m_data[i].m_order = o;
    }
    if (n > 1)
        hkAlgorithm_quickSortRecursive(m_data, 0, n - 1, &hkbSharedEventQueue_compareQueueEntries);
    LeaveCriticalSection((CriticalSection*)&m_cs);
}
}   // namespace f4m_1419b7150

// @f4 0x1419b71f0
// hkbSharedEventQueue::compareQueueEntries   hkbsharedeventqueue.cpp:56
namespace f4m_1419b7200 {
struct Entry_1419b7200 { int index; unsigned char unknown[28]; int key; };

bool* hkbSharedEventQueue_compareQueueEntries_2(bool* result, const Entry_1419b7200* left, const Entry_1419b7200* right)
{
    bool less; if (left->key != right->key) less = left->key < right->key; else less = left->index < right->index; *result = less;
    return result;
}
}   // namespace f4m_1419b7200

// @f4 0x1419b7280
// hkAlgorithm::quickSortRecursive<hkbSharedEventQueue::QueueEntry,hkBool (__cdecl*)(hkbSharedEventQueue::QueueEntry const &,hkbSharedEventQueue::QueueEntry const &)>   hksort.inl:92
namespace f4m_1419b7290 {
class hkbCharacter;

class hkbSharedEventQueue
{
public:
    struct QueueEntry
    {
        char m_event[0x18];
        hkbCharacter* m_character;
        int m_order;
        int m_pad;
    };
};

namespace hkAlgorithm
{
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    // src: PC_PDB_2019 0x1419b7290
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i, j;
        __declspec(align(16)) T str;
    begin:
        i = h;
        j = d;

        str = pArr[(d + h) >> 1];

        do
        {
            while (cmpLess(pArr[j], str)) { j++; }
            while (cmpLess(str, pArr[i])) { i--; }

            if (i >= j)
            {
                if (i != j)
                {
                    __declspec(align(16)) T zal;
                    T& pi = pArr[i];
                    T& pj = pArr[j];
                    zal = pi; pi = pj; pj = zal;
                }

                i--;
                j++;
            }
        } while (j <= i);

        if (d < i)
        {
            quickSortRecursive(pArr, d, i, cmpLess);
        }

        if (j < h)
        {
            d = j;
            goto begin;
        }
    }

    template void quickSortRecursive<hkbSharedEventQueue::QueueEntry, hkBool (*)(const hkbSharedEventQueue::QueueEntry&, const hkbSharedEventQueue::QueueEntry&)>(hkbSharedEventQueue::QueueEntry*, int, int, hkBool (*)(const hkbSharedEventQueue::QueueEntry&, const hkbSharedEventQueue::QueueEntry&));
}
}   // namespace f4m_1419b7290
