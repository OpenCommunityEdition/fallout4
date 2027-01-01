#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141f49b00
// hkbCustomTestGeneratorNestedTypesBase::hkbCustomTestGeneratorNestedTypesBase   hkbcustomtestgenerator.cpp:63
namespace f4m_141f49b10 {
// A behavior graph node that produces a pose.  src: PC_PDB_2019 (class name)
class hkbGenerator : public hkReferencedObject {
};
// A behavior graph node that changes a pose.  src: PC_PDB_2019 (class name)
class hkbModifier : public hkReferencedObject {
};
// A custom id selector of the behavior tools.  src: PC_PDB_2019 (class name)
class hkbCustomIdSelector : public hkReferencedObject {
};
// A test generator with members of many Havok types.  src: PC_PDB_2019 (class name)
struct hkbCustomTestGeneratorComplexTypes : public hkReferencedObject {
    // src: PC_PDB_2019 (bound name)
    hkbCustomTestGeneratorComplexTypes(const hkbCustomTestGeneratorComplexTypes& gen);
    virtual ~hkbCustomTestGeneratorComplexTypes();
    hkUint8 m_complexTypes[0x170];
};

// A test generator with pointer, counted-pointer and array members.  src: PC_PDB_2019 (class name, field names and types of 0x141f49b10)
struct hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes {
    // src: PC_PDB_2019 0x141f49b10
    hkbCustomTestGeneratorNestedTypesBase(const hkbCustomTestGeneratorNestedTypesBase& gen);

    hkbGenerator* m_nestedTypeHkbGeneratorPtr;                                                            // +180
    hkRefPtr<hkbGenerator> m_nestedTypeHkbGeneratorRefPtr;                                                // +188
    hkbModifier* m_nestedTypeHkbModifierPtr;                                                              // +190
    hkRefPtr<hkbModifier> m_nestedTypeHkbModifierRefPtr;                                                  // +198
    hkbCustomIdSelector* m_nestedTypeHkbCustomIdSelectorPtr;                                              // +1A0
    hkRefPtr<hkbCustomIdSelector> m_nestedTypeHkbCustomIdSelectorRefPtr;                                  // +1A8
    hkArray<bool, hkContainerHeapAllocator> m_nestedTypeArrayBool;                                        // +1B0
    hkArray<hkBool, hkContainerHeapAllocator> m_nestedTypeArrayHkBool;                                    // +1C0
    hkArray<const char*, hkContainerHeapAllocator> m_nestedTypeArrayCString;                              // +1D0
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_nestedTypeArrayHkStringPtr;                          // +1E0
    hkArray<signed char, hkContainerHeapAllocator> m_nestedTypeArrayHkInt8;                               // +1F0
    hkArray<short, hkContainerHeapAllocator> m_nestedTypeArrayHkInt16;                                    // +200
    hkArray<int, hkContainerHeapAllocator> m_nestedTypeArrayHkInt32;                                      // +210
    hkArray<unsigned char, hkContainerHeapAllocator> m_nestedTypeArrayHkUint8;                            // +220
    hkArray<unsigned short, hkContainerHeapAllocator> m_nestedTypeArrayHkUint16;                          // +230
    hkArray<unsigned int, hkContainerHeapAllocator> m_nestedTypeArrayHkUint32;                            // +240
    hkArray<float, hkContainerHeapAllocator> m_nestedTypeArrayHkReal;                                     // +250
    hkArray<hkbGenerator*, hkContainerHeapAllocator> m_nestedTypeArrayHkbGeneratorPtr;                    // +260
    hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator> m_nestedTypeArrayHkbGeneratorRefPtr;        // +270
    hkArray<hkbModifier*, hkContainerHeapAllocator> m_nestedTypeArrayHkbModifierPtr;                      // +280
    hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator> m_nestedTypeArrayHkbModifierRefPtr;          // +290
    hkArray<hkbCustomIdSelector*, hkContainerHeapAllocator> m_nestedTypeArrayHkbCustomIdSelectorPtr;      // +2A0
    hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator> m_nestedTypeArrayHkbCustomIdSelectorRefPtr;  // +2B0
};

// src: PC_PDB_2019 0x141f49b10
hkbCustomTestGeneratorNestedTypesBase::hkbCustomTestGeneratorNestedTypesBase(
    const hkbCustomTestGeneratorNestedTypesBase& gen) :
    hkbCustomTestGeneratorComplexTypes(gen), m_nestedTypeHkbGeneratorPtr(gen.m_nestedTypeHkbGeneratorPtr),
    m_nestedTypeHkbGeneratorRefPtr(gen.m_nestedTypeHkbGeneratorRefPtr),
    m_nestedTypeHkbModifierPtr(gen.m_nestedTypeHkbModifierPtr),
    m_nestedTypeHkbModifierRefPtr(gen.m_nestedTypeHkbModifierRefPtr),
    m_nestedTypeHkbCustomIdSelectorPtr(gen.m_nestedTypeHkbCustomIdSelectorPtr),
    m_nestedTypeHkbCustomIdSelectorRefPtr(gen.m_nestedTypeHkbCustomIdSelectorRefPtr)
{
    m_nestedTypeArrayBool = gen.m_nestedTypeArrayBool;
    m_nestedTypeArrayHkBool = gen.m_nestedTypeArrayHkBool;
    m_nestedTypeArrayCString = gen.m_nestedTypeArrayCString;
    m_nestedTypeArrayHkStringPtr = gen.m_nestedTypeArrayHkStringPtr;
    m_nestedTypeArrayHkInt8 = gen.m_nestedTypeArrayHkInt8;
    m_nestedTypeArrayHkInt16 = gen.m_nestedTypeArrayHkInt16;
    m_nestedTypeArrayHkInt32 = gen.m_nestedTypeArrayHkInt32;
    m_nestedTypeArrayHkUint8 = gen.m_nestedTypeArrayHkUint8;
    m_nestedTypeArrayHkUint16 = gen.m_nestedTypeArrayHkUint16;
    m_nestedTypeArrayHkUint32 = gen.m_nestedTypeArrayHkUint32;
    m_nestedTypeArrayHkReal = gen.m_nestedTypeArrayHkReal;
    m_nestedTypeArrayHkbGeneratorPtr = gen.m_nestedTypeArrayHkbGeneratorPtr;
    m_nestedTypeArrayHkbGeneratorRefPtr = gen.m_nestedTypeArrayHkbGeneratorRefPtr;
    m_nestedTypeArrayHkbModifierPtr = gen.m_nestedTypeArrayHkbModifierPtr;
    m_nestedTypeArrayHkbModifierRefPtr = gen.m_nestedTypeArrayHkbModifierRefPtr;
    m_nestedTypeArrayHkbCustomIdSelectorPtr = gen.m_nestedTypeArrayHkbCustomIdSelectorPtr;
    m_nestedTypeArrayHkbCustomIdSelectorRefPtr = gen.m_nestedTypeArrayHkbCustomIdSelectorRefPtr;
}
}   // namespace f4m_141f49b10

// @f4 0x141f4afc0
// hkbCustomTestGeneratorBoneTypes::hkbCustomTestGeneratorBoneTypes   hkbcustomtestgenerator.cpp:124
namespace f4m_141f4afd0 {
extern void hkString_memCpy(void* destination, const void* source, int bytes);

struct hkbCustomTestGeneratorNestedTypes {
    virtual ~hkbCustomTestGeneratorNestedTypes();
    hkbCustomTestGeneratorNestedTypes(const hkbCustomTestGeneratorNestedTypes&);
    char nestedFields[1416];
};
class hkbBindable : public hkReferencedObject {
public:
    void* m_variableBindingSet;
    char bindingState[24];
};
class hkbBoneWeightArray : public hkbBindable {
public:
    hkArray<float> m_boneWeights;
    hkbBoneWeightArray(const hkbBoneWeightArray&);
};
class hkbBoneIndexArray : public hkbBindable {
public:
    hkArray<short> m_boneIndices;
    hkbBoneIndexArray(const hkbBoneIndexArray&);
};
struct hkbCustomTestGeneratorBoneTypes : hkbCustomTestGeneratorNestedTypes {
    bool m_boneHiddenTypeCopyStart;
    short m_oldBoneIndex, m_oldBoneIndexNoVar, m_boneIndex, m_boneIndexNoVar;
    short m_boneChainIndex0, m_boneChainIndex1, m_boneChainIndex2;
    short m_boneContractIndex0, m_boneContractIndex1, m_boneContractIndex2;
    bool m_boneHiddenTypeCopyEnd;
    hkRefPtr<hkbBoneWeightArray> m_boneWeightArray;
    hkRefPtr<hkbBoneIndexArray> m_boneIndexArray;
    hkbCustomTestGeneratorBoneTypes(const hkbCustomTestGeneratorBoneTypes&);
    virtual ~hkbCustomTestGeneratorBoneTypes();
};
// src: PC_PDB_2019 0x141f4afd0
hkbCustomTestGeneratorBoneTypes::hkbCustomTestGeneratorBoneTypes(const hkbCustomTestGeneratorBoneTypes& gen)
    : hkbCustomTestGeneratorNestedTypes(gen)
{
    hkString_memCpy(&m_boneHiddenTypeCopyStart, &gen.m_boneHiddenTypeCopyStart, 23);
    if (gen.m_boneWeightArray && gen.m_boneWeightArray->m_variableBindingSet)
        m_boneWeightArray.setAndDontIncrementRefCount(new hkbBoneWeightArray(*gen.m_boneWeightArray));
    else
        m_boneWeightArray = gen.m_boneWeightArray;
    if (gen.m_boneIndexArray && gen.m_boneIndexArray->m_variableBindingSet)
        m_boneIndexArray.setAndDontIncrementRefCount(new hkbBoneIndexArray(*gen.m_boneIndexArray));
    else
        m_boneIndexArray = gen.m_boneIndexArray;
}
}   // namespace f4m_141f4afd0
