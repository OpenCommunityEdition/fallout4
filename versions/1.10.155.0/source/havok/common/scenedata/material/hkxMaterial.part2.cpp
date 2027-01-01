#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141ab5d10
// hkxMaterial::sortTextureStageOrder   hkxmaterial.cpp:30
namespace f4m_141ab5d20 {
class hkxMaterial {
public:
  enum TextureType { Unknown };
  struct TextureStage {
    hkRefVariant m_texture;
    hkEnum<TextureType, int> m_usageHint;
    int m_tcoordChannel;
    bool operator<(const TextureStage &other) const {
      return m_usageHint < other.m_usageHint ||
             (m_usageHint == other.m_usageHint &&
              m_tcoordChannel < other.m_tcoordChannel);
    }
  };
  char materialHeader[40];
  hkArray<TextureStage> m_stages;
  void sortTextureStageOrder();
};

// src: PC_PDB_2019 0x141ab5d20
void hkxMaterial::sortTextureStageOrder() {
  TextureStage *stages = m_stages.begin();
  int count = m_stages.getSize();
  for (int i = 0; i < count; ++i) {
    TextureStage value = stages[i];
    int j = i;
    while (j > 0 && value < stages[j - 1]) {
      stages[j] = stages[j - 1];
      --j;
    }
    stages[j] = value;
  }
}
}   // namespace f4m_141ab5d20

// @f4 0x141ab6380
// hkAlgorithm::insertionSort<hkxMaterial::TextureStage,_texStageLessFn>   hksort.inl:76
namespace f4m_141ab6390 {
class hkxMaterial {
public:
  enum TextureType { Unknown };
  struct TextureStage {
    hkRefVariant m_texture;
    hkEnum<TextureType, int> m_usageHint;
    int m_tcoordChannel;
    bool operator<(const TextureStage &other) const {
      return m_usageHint < other.m_usageHint ||
             (m_usageHint == other.m_usageHint &&
              m_tcoordChannel < other.m_tcoordChannel);
    }
  };
};
class _texStageLessFn {
public:
  bool operator()(const hkxMaterial::TextureStage &a, const hkxMaterial::TextureStage &b) const {
    return a < b;
  }
};
namespace hkAlgorithm {
template<class T, class Less>
// src: PC_PDB_2019 0x141ab6390
void insertionSort(T *pArr, int size, Less cmpLess) {
  for (int i = 0; i < size; ++i) {
    T key = pArr[i];
    int j = i;
    while (j > 0 && cmpLess(key, pArr[j - 1])) {
      pArr[j] = pArr[j - 1];
      --j;
    }
    pArr[j] = key;
  }
}
template void insertionSort(hkxMaterial::TextureStage *, int, _texStageLessFn);
}
}   // namespace f4m_141ab6390
