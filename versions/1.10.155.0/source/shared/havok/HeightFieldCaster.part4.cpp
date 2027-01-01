#include "f4_common.h"
#define NIPOINT3A_SPECIAL_MEMBERS
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include "havok_base.h"

// @f4 0x140062bb0
// MakeNewHF   heightfieldcaster.cpp:273
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_140062bb0 {
#define NIPOINT3A_SPECIAL_MEMBERS

class bhkWorld;
struct hknpBSMaterialProperties;
class TESObjectLAND {
public:
  struct LoadedData {
    char quadrants[0x6568];
    float minHeight;
  };
  char landRecord[64];
  LoadedData *loadedData;
  bool GetLandHeight(const NiPoint3 &, float &);
};
class TESObjectCELL {
public:
  // The world query calls the non-const overload on the cell.
  bhkWorld *GetHavokWorld();
  TESObjectLAND *GetLand();
  void GetWorldXandY(float &, float &) const;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  T *m_pObject;
};
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
struct DisabledEntry;
struct DisabledTable {
  unsigned traits, capacity, freeCount, lastFree;
  DisabledEntry *sentinel;
  void *allocator;
  DisabledEntry *entries;
};
struct NoOpPreviousValueFunctor {};
static inline unsigned Hash(TESObjectREFR *ref) {
  unsigned crc;
  BSCRC32_GenerateCRC(crc, reinterpret_cast<unsigned __int64>(ref), 0);
  return crc;
}
extern bool BSTScatterTableKernel_SetAt(DisabledTable *self, DisabledEntry *apTable,
                          unsigned auiHashValue, TESObjectREFR *const &aKey,
                          const NiPointer<TESObjectREFR> &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
// Rehash takes the same kernel on insertion failure.
extern void BSTScatterTableBase_Rehash(DisabledTable *);
// The caster transfers one reference. The table takes its own reference on
// insertion.
struct PickedReference {
  TESObjectREFR *ref;
  ~PickedReference() {
    if (ref)
      ref->BSHandleRefObject::DecRefCount();
  }
};
extern void BSTBTreePolicy_dtor(void *);
class HeightFieldCaster {
  char pickedReferences[32];
  TESObjectCELL *cell, *skyCell;
  hknpBSMaterialProperties *materialProperties;
  hkReferencedObject *shape;

public:
  float castHeight, radius, scaledDistance;
  HeightFieldCaster(TESObjectCELL *, hknpBSMaterialProperties *, float, float,
                    float);
  bool operator()(NiPoint3A &, NiPointer<TESObjectREFR> &, unsigned short &,
                  bool &);
  ~HeightFieldCaster() {
    if (shape)
      shape->removeReference();
    shape = 0;
    BSTBTreePolicy_dtor(pickedReferences);
  }
};

template <class K, class V, template <class, class> class Policy>
class BSTHashMap {
  void *allocator;
  DisabledTable kernel;

public:
  void SetAt(K key, const V &value) {
    DisabledTable &table = kernel;
    const unsigned hash = Hash(key);
    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt(&table, table.entries, hash, key, value, previous))
      BSTScatterTableBase_Rehash(&table);
  }
};
extern float DAT_145c08da8, fsphereRadC, fstepC;
typedef BSTHashMap<TESObjectREFR *, NiPointer<TESObjectREFR>,
                   BSTDefaultScatterTable>
    DisabledRefs;
// src: PC_PDB_2019 0x140062bb0
bool MakeNewHF(TESObjectCELL &arCell, float *apBuffer,
               unsigned short *apShapeTagBuffer,
               hknpBSMaterialProperties *apMaterialProperties,
               DisabledRefs &arDisableM) {
  bhkWorld *world = arCell.GetHavokWorld();
  TESObjectLAND *land = arCell.GetLand();
  bool allStrayed = true;
  if (!world || !land)
    return false;
  float baseHeight = land->loadedData ? land->loadedData->minHeight : 0.0f;
  __declspec(align(16)) NiPoint3A origin;
  arCell.GetWorldXandY(origin.x, origin.y);
  origin.z = 0.0f;
  __declspec(align(16)) NiPoint3A offset;
  offset.z = DAT_145c08da8;
  HeightFieldCaster caster(&arCell, apMaterialProperties, fsphereRadC,
                           2048.0f, 128.0f);
  unsigned index = 0;
  for (unsigned quadrant = 0; quadrant < 4; ++quadrant) {
    const float gridSpacing = _mm_cvtss_f32(_mm_load_ss(&fstepC));
    offset.y = (((quadrant >> 1) & 1) * 32) * gridSpacing;
    const float startX = ((quadrant & 1) * 32) * gridSpacing;
    for (size_t row = 0; row < 33; ++row) {
      offset.x = startX;
      for (size_t col = 0; col < 33; ++col) {
        __declspec(align(16)) NiPoint3A point =
            _mm_add_ps(_mm_load_ps(&offset.x), _mm_load_ps(&origin.x));
        NiPointer<TESObjectREFR> picked;
        unsigned short tag = 0xffff;
        float height;
        land->GetLandHeight(point, height);
        point.z = height + caster.castHeight;
        bool strayed = true;
        const bool hit = caster(point, picked, tag, strayed);
        const PickedReference pickedRef = {picked.m_pObject};
        if (hit) {
          if (pickedRef.ref)
            arDisableM.SetAt(pickedRef.ref, picked);
          if (height - point.z >= 0.01f)
            point.z = height;
        } else {
          point.z = height;
        }
        allStrayed = allStrayed && strayed;
        apShapeTagBuffer[index] = tag;
        offset.x += fstepC;
        apBuffer[index] = point.z - baseHeight;
        ++index;
      }
      offset.y += fstepC;
    }
  }
  return allStrayed;
}
}   // namespace f4m_140062bb0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
