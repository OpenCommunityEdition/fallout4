#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419a85d0
// hkaSkeletonMapperUtils::lockTranslationsAutomatically   hkaskeletonmapperutils.cpp:1032
namespace f4m_1419a85e0 {
extern hkError *hkSingleton_s_instance;
extern const char DAT_142de3ce8[];
extern int hkError_messageWarning(int id, const char *description, const char *file,
                         int line);
struct hkaBone {
  hkStringPtr m_name;
  hkBool m_lockTranslation;
};
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
class hkaSkeletonMapperData {
public:
  struct SimpleMapping {
    short m_boneA, m_boneB;
    hkQsTransformf m_aFromBTransform;
  };
  hkRefPtr<const hkaSkeleton> m_skeletonA, m_skeletonB;
  hkArray<short> m_partitionMap;
  struct PartitionMappingRange;
  hkArray<PartitionMappingRange> m_simpleMappingPartitionRanges,
      m_chainMappingPartitionRanges;
  hkArray<SimpleMapping> m_simpleMappings;
};
class hkaSkeletonMapperUtils {
public:
  static hkResult lockTranslationsAutomatically(const hkaSkeletonMapperData &);
};
// src: PC_PDB_2019 0x1419a85e0
hkResult hkaSkeletonMapperUtils::lockTranslationsAutomatically(
    const hkaSkeletonMapperData &mapperData) {
  hkaSkeleton &a = *const_cast<hkaSkeleton *>(mapperData.m_skeletonA.val());
  hkaSkeleton &b = *const_cast<hkaSkeleton *>(mapperData.m_skeletonB.val());
  hkArray<hkaBone> &bonesA = a.m_bones;
  int boneA = a.m_bones.getSize(), boneB = b.m_bones.getSize();
  for (int i = 0; i < mapperData.m_simpleMappings.getSize(); ++i) {
    const hkaSkeletonMapperData::SimpleMapping &map =
        mapperData.m_simpleMappings[i];
    if (map.m_boneA < boneA) {
      if (map.m_boneB < boneB) {
        boneA = map.m_boneA;
        boneB = map.m_boneB;
        break;
      } else {
        {
          char assertBuf[512];
          hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << "Invalid mapping - cannot lock translation based on it";
          hkError_messageWarning(0xabba782a, assertBuf, DAT_142de3ce8, 1052);
        }
        return HK_FAILURE;
      }
    }
  }
  if (boneA == a.m_bones.getSize()) {
    {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof(assertBuf));
      ostr << "Invalid mapping - cannot lock translations based on it";
      hkError_messageWarning(0xabba782a, assertBuf, DAT_142de3ce8, 1061);
    }
    return HK_FAILURE;
  }
  hkSingleton_s_instance->sectionBegin(0x87e5654e, "lockTranslationsAutomatically");
  {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "Locking translations in skeleton " << a.m_name << " from bone "
         << bonesA[boneA].m_name;
    hkError::messageReport(-1, reportBuf, DAT_142de3ce8, 1069);
  }
  for (int i = 0; i < a.m_bones.getSize(); ++i)
    bonesA[i].m_lockTranslation = i > boneA;
  {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "Locking translations in skeleton " << b.m_name << " from bone "
         << b.m_bones[boneB].m_name;
    hkError::messageReport(-1, reportBuf, DAT_142de3ce8, 1078);
  }
  for (int i = 0; i < b.m_bones.getSize(); ++i)
    b.m_bones[i].m_lockTranslation = i > boneB;
  hkSingleton_s_instance->sectionEnd();
  return HK_SUCCESS;
}
}   // namespace f4m_1419a85e0

// @f4 0x1419aa000
// hkaSkeletonMapperUtils::Params::Params   hkaskeletonmapperutils.h:171
namespace f4m_1419aa010 {
// Copying skeleton mapper build parameters: the skeletons, name comparison function, tolerances, detection switches,
// mapping type and motion extraction settings are copied directly; the user mapping and chain lists are assigned.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkaSkeleton;

class hkaSkeletonMapperData
{
public:
    enum MappingType
    {
        HK_RAGDOLL_MAPPING,
        HK_RETARGETING_MAPPING
    };
};

class hkaSkeletonMapperUtils
{
public:
    struct UserMapping
    {
        const char* m_boneIn;
        const char* m_boneOut;
    };

    struct UserChain
    {
        const char* m_start;
        const char* m_end;
    };

    struct ExtractedMotionParams
    {
        int m_value00;   // field names not known
        int m_value04;
        int m_value08;
        int m_value0C;
        int m_value10;
    };

    typedef int(__cdecl* CompareNamesFunction)(const char* str1, const char* str2);

    struct Params
    {
        Params(const Params& other);

        const hkaSkeleton* m_skeletonA;
        const hkaSkeleton* m_skeletonB;
        CompareNamesFunction m_compareNames;
        hkReal m_positionMatchTolerance;
        hkReal m_rotationMatchTolerance;
        hkArray<UserMapping, ContainerHeap> m_userPartitionMappingsAtoB;
        hkArray<UserChain, ContainerHeap> m_userChains;
        hkArray<UserMapping, ContainerHeap> m_userMappingsAtoB;
        hkArray<UserMapping, ContainerHeap> m_userMappingsBtoA;
        hkBool m_autodetectPartitionMap;
        hkBool m_autodetectSimple;
        hkBool m_autodetectChains;
        hkEnum<hkaSkeletonMapperData::MappingType, hkInt32> m_mappingType;
        ExtractedMotionParams m_motionParams;
    };
};

// src: PC_PDB_2019 0x1419aa010
hkaSkeletonMapperUtils::Params::Params(const Params& other)
    : m_skeletonA(other.m_skeletonA), m_skeletonB(other.m_skeletonB), m_compareNames(other.m_compareNames),
      m_positionMatchTolerance(other.m_positionMatchTolerance), m_rotationMatchTolerance(other.m_rotationMatchTolerance),
      m_autodetectPartitionMap(other.m_autodetectPartitionMap), m_autodetectSimple(other.m_autodetectSimple),
      m_autodetectChains(other.m_autodetectChains), m_mappingType(other.m_mappingType), m_motionParams(other.m_motionParams)
{
    m_userPartitionMappingsAtoB = other.m_userPartitionMappingsAtoB;
    m_userChains = other.m_userChains;
    m_userMappingsAtoB = other.m_userMappingsAtoB;
    m_userMappingsBtoA = other.m_userMappingsBtoA;
}
}   // namespace f4m_1419aa010
