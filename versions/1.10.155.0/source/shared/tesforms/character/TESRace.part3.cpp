#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <string.h>

// @f4 0x140603bc0
// TESRace::GetOnCrippleGenericDebrisScale   tesrace.cpp:3286
namespace f4m_140603bd0 {
float TESRace_GetOnCrippleGenericDebrisScale(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x220);
    if (!(arg2 == 0)) {
        const float value131 = *reinterpret_cast<const float*>(arg2 + 0xc8);
        if (!(value131 == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return value131;
        } else {
            return value1;
        }
    } else {
        return value1;
    }
}
}   // namespace f4m_140603bd0

// @f4 0x140603ce0
// TESRace::GetDismemberGenericDebrisScale   tesrace.cpp:3391
namespace f4m_140603cf0 {
float TESRace_GetDismemberGenericDebrisScale(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x240);
    if (!(arg2 == 0)) {
        const float value131 = *reinterpret_cast<const float*>(arg2 + 0xb0);
        if (!(value131 == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return value131;
        } else {
            return value1;
        }
    } else {
        return value1;
    }
}
}   // namespace f4m_140603cf0

// @f4 0x140603e00
// TESRace::GetExplosionGenericDebrisScale   tesrace.cpp:3493
namespace f4m_140603e10 {
float TESRace_GetExplosionGenericDebrisScale(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x260);
    if (!(arg2 == 0)) {
        const float value131 = *reinterpret_cast<const float*>(arg2 + 0x98);
        if (!(value131 == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return value131;
        } else {
            return value1;
        }
    } else {
        return value1;
    }
}
}   // namespace f4m_140603e10

// @f4 0x1406112d0
// TESRace::SetChatterMaxValue   tesrace.h:949
namespace f4m_1406112e0 {
// src: TESRace record loader and its idle chatter subrecords.
struct TESRace;
struct IdleChatterTime {
  float minimum, maximum;
};
struct IdleChatterTimeEntry {
  TESRace *key;
  IdleChatterTime value;
  IdleChatterTimeEntry *next;
};
struct OverwriteExisting {};
extern void BSCRC32_GenerateCRC(unsigned *result, TESRace *key, unsigned seed);
struct IdleChatterTimeMap {
  unsigned state, capacity, freeCount, lastFree;
  IdleChatterTimeEntry *end;
  void *allocator;
  IdleChatterTimeEntry *entries;
  bool BSTScatterTableKernel_SetAt(IdleChatterTimeEntry *, unsigned, TESRace *const &,
                     const IdleChatterTime &, const OverwriteExisting &);
  void BSTScatterTableBase_Rehash();

  static unsigned hash(TESRace *key) {
    unsigned result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
  }
  bool find(TESRace *const &key, IdleChatterTime &result) const {
    size_t index = hash(key);
    IdleChatterTimeEntry *match = 0;
    if (entries) {
      IdleChatterTimeEntry *entry = entries + ((capacity - 1) & index);
      if (entry && entry->next) {
        while (entry && entry->key != key) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == end)
            return false;
        }
        match = entry;
      }
    }
    if (match) {
      result = match->value;
      return true;
    }
    return false;
  }
  void insert(TESRace *key, const IdleChatterTime &value) {
    unsigned index = hash(key);
    OverwriteExisting overwrite;
    while (!BSTScatterTableKernel_SetAt(entries, index, key, value, overwrite))
      BSTScatterTableBase_Rehash();
  }
};
extern IdleChatterTimeMap DAT_143715fc8;

void TESRace_SetChatterMaxValue(TESRace *key, float amount) {
  IdleChatterTime value = {0.0f, 0.0f};
  TESRace *target = key;
  bool found = DAT_143715fc8.find(target, value);
  if ((!found || value.minimum == 0.0f) && amount == 0.0f) {
    size_t index = DAT_143715fc8.hash(key);
    if (!DAT_143715fc8.entries)
      return;
    IdleChatterTimeEntry *entry =
        DAT_143715fc8.entries + ((DAT_143715fc8.capacity - 1) & index);
    if (!entry->next)
      return;
    IdleChatterTimeEntry *previous = 0;
    do {
      if (entry->key == key) {
        IdleChatterTimeEntry *next = entry->next;
        if (next == DAT_143715fc8.end) {
          if (previous)
            previous->next = DAT_143715fc8.end;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->next = 0;
        }
        ++DAT_143715fc8.freeCount;
        return;
      }
      previous = entry;
      entry = entry->next;
    } while (entry != DAT_143715fc8.end);
  } else {
    value.maximum = amount;
    DAT_143715fc8.insert(key, value);
  }
}
}   // namespace f4m_1406112e0

// @f4 0x140611510
// TESRace::SetChatterMinValue   tesrace.h:935
namespace f4m_140611520 {
// src: TESRace record loader and its idle chatter subrecords.
struct TESRace;
struct IdleChatterTime {
  float minimum, maximum;
};
struct IdleChatterTimeEntry {
  TESRace *key;
  IdleChatterTime value;
  IdleChatterTimeEntry *next;
};
struct OverwriteExisting {};
extern void BSCRC32_GenerateCRC(unsigned *result, TESRace *key, unsigned seed);
struct IdleChatterTimeMap {
  unsigned state, capacity, freeCount, lastFree;
  IdleChatterTimeEntry *end;
  void *allocator;
  IdleChatterTimeEntry *entries;
  bool BSTScatterTableKernel_SetAt(IdleChatterTimeEntry *, unsigned, TESRace *const &,
                     const IdleChatterTime &, const OverwriteExisting &);
  void BSTScatterTableBase_Rehash();

  static unsigned hash(TESRace *key) {
    unsigned result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
  }
  bool find(TESRace *const &key, IdleChatterTime &result) const {
    size_t index = hash(key);
    IdleChatterTimeEntry *match = 0;
    if (entries) {
      IdleChatterTimeEntry *entry = entries + ((capacity - 1) & index);
      if (entry && entry->next) {
        while (entry && entry->key != key) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == end)
            return false;
        }
        match = entry;
      }
    }
    if (match) {
      result = match->value;
      return true;
    }
    return false;
  }
  void insert(TESRace *key, const IdleChatterTime &value) {
    unsigned index = hash(key);
    OverwriteExisting overwrite;
    while (!BSTScatterTableKernel_SetAt(entries, index, key, value, overwrite))
      BSTScatterTableBase_Rehash();
  }
};
extern IdleChatterTimeMap DAT_143715fc8;

void TESRace_SetChatterMinValue(TESRace *key, float amount) {
  IdleChatterTime value = {0.0f, 0.0f};
  TESRace *target = key;
  bool found = DAT_143715fc8.find(target, value);
  if ((!found || value.maximum == 0.0f) && amount == 0.0f) {
    size_t index = DAT_143715fc8.hash(key);
    if (!DAT_143715fc8.entries)
      return;
    IdleChatterTimeEntry *entry =
        DAT_143715fc8.entries + ((DAT_143715fc8.capacity - 1) & index);
    if (!entry->next)
      return;
    IdleChatterTimeEntry *previous = 0;
    do {
      if (entry->key == key) {
        IdleChatterTimeEntry *next = entry->next;
        if (next == DAT_143715fc8.end) {
          if (previous)
            previous->next = DAT_143715fc8.end;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->next = 0;
        }
        ++DAT_143715fc8.freeCount;
        return;
      }
      previous = entry;
      entry = entry->next;
    } while (entry != DAT_143715fc8.end);
  } else {
    value.minimum = amount;
    DAT_143715fc8.insert(key, value);
  }
}
}   // namespace f4m_140611520
