#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/referencepose/hkbreferenceposegenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbBoneIndexArray;
class hkbBoneWeightArray;
class hkbCustomIdSelector;
class hkbCustomTestGenerator;
class hkbGenerator;
class hkbModifier;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbCustomTestGeneratorAnnotatedTypes;
struct hkbCustomTestGeneratorBoneTypes;
struct hkbCustomTestGeneratorComplexTypes;
struct hkbCustomTestGeneratorHiddenTypes;
struct hkbCustomTestGeneratorNestedTypes;
struct hkbCustomTestGeneratorNestedTypesBase;
struct hkbCustomTestGeneratorSimpleTypes;

struct hkbCustomTestGeneratorHiddenTypes : public hkbReferencePoseGenerator {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCustomTestGeneratorHiddenTypes(hkFinishLoadedObjectFlag);
    hkbCustomTestGeneratorHiddenTypes(const hkbCustomTestGeneratorHiddenTypes &);
    hkbCustomTestGeneratorHiddenTypes();
    static const hkInternalClassMember Members[0];
    bool m_inheritedHiddenMember;  // 0x90
protected:
    bool m_protectedInheritedHiddenMember;  // 0x91
private:
    bool m_privateInheritedHiddenMember;  // 0x92
};

struct hkbCustomTestGeneratorSimpleTypes : public hkbCustomTestGeneratorHiddenTypes {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCustomTestGeneratorSimpleTypes(hkFinishLoadedObjectFlag);
    hkbCustomTestGeneratorSimpleTypes(const hkbCustomTestGeneratorSimpleTypes &);
    hkbCustomTestGeneratorSimpleTypes();
    static const hkInternalClassMember Members[0];
    __int64 m_simpleTypeHkInt64;  // 0x98
    unsigned __int64 m_simpleTypeHkUint64;  // 0xa0
    bool m_simpleHiddenTypeCopyStart;  // 0xa8
    bool m_simpleTypeBool;  // 0xa9
    hkBool m_simpleTypeHkBool;  // 0xaa
    const char * m_simpleTypeCString;  // 0xb0
    hkStringPtr m_simpleTypeHkStringPtr;  // 0xb8
    signed char m_simpleTypeHkInt8;  // 0xc0
    short m_simpleTypeHkInt16;  // 0xc2
    int m_simpleTypeHkInt32;  // 0xc4
    unsigned char m_simpleTypeHkUint8;  // 0xc8
    unsigned short m_simpleTypeHkUint16;  // 0xca
    unsigned int m_simpleTypeHkUint32;  // 0xcc
    float m_simpleTypeHkReal;  // 0xd0
    signed char m_simpleTypeHkInt8Default;  // 0xd4
    short m_simpleTypeHkInt16Default;  // 0xd6
    int m_simpleTypeHkInt32Default;  // 0xd8
    unsigned char m_simpleTypeHkUint8Default;  // 0xdc
    unsigned short m_simpleTypeHkUint16Default;  // 0xde
    unsigned int m_simpleTypeHkUint32Default;  // 0xe0
    float m_simpleTypeHkRealDefault;  // 0xe4
    signed char m_simpleTypeHkInt8Clamp;  // 0xe8
    short m_simpleTypeHkInt16Clamp;  // 0xea
    int m_simpleTypeHkInt32Clamp;  // 0xec
    unsigned char m_simpleTypeHkUint8Clamp;  // 0xf0
    unsigned short m_simpleTypeHkUint16Clamp;  // 0xf2
    unsigned int m_simpleTypeHkUint32Clamp;  // 0xf4
    float m_simpleTypeHkRealClamp;  // 0xf8
    bool m_simpleHiddenTypeCopyEnd;  // 0xfc
};

struct hkbCustomTestGeneratorComplexTypes : public hkbCustomTestGeneratorSimpleTypes {
    enum CustomEnum {
        CUSTOM_ENUM_ALA,
        CUSTOM_ENUM_DEPECHE,
        CUSTOM_ENUM_FURIOUS = 5,
    };
    enum CustomFlag {
        CUSTOM_FLAG_NONE,
        CUSTOM_FLAG_UNO,
        CUSTOM_FLAG_ZWEI,
        CUSTOM_FLAG_SHI_OR_YON = 4,
        CUSTOM_FLAG_LOTS_O_BITS = 240,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCustomTestGeneratorComplexTypes(hkFinishLoadedObjectFlag);
    hkbCustomTestGeneratorComplexTypes(const hkbCustomTestGeneratorComplexTypes &);
    hkbCustomTestGeneratorComplexTypes();
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkReferencedObject> m_complexTypeHkObjectPtr;  // 0x100
    bool m_complexHiddenTypeCopyStart;  // 0x108
    hkQuaternionf m_complexTypeHkQuaternion;  // 0x110
    hkVector4f m_complexTypeHkVector4;  // 0x120
    hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, signed char> m_complexTypeEnumHkInt8;  // 0x130
    hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, short> m_complexTypeEnumHkInt16;  // 0x132
    hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, int> m_complexTypeEnumHkInt32;  // 0x134
    hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, unsigned char> m_complexTypeEnumHkUint8;  // 0x138
    hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, unsigned short> m_complexTypeEnumHkUint16;  // 0x13a
    hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, unsigned int> m_complexTypeEnumHkUint32;  // 0x13c
    hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, signed char> m_complexTypeEnumHkInt8InvalidCheck;  // 0x140
    hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, short> m_complexTypeEnumHkInt16InvalidCheck;  // 0x142
    hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, int> m_complexTypeEnumHkInt32InvalidCheck;  // 0x144
    hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, unsigned char> m_complexTypeEnumHkUint8InvalidCheck;  // 0x148
    hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, unsigned short> m_complexTypeEnumHkUint16InvalidCheck;  // 0x14a
    hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, unsigned int> m_complexTypeEnumHkUint32InvalidCheck;  // 0x14c
    hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, signed char> m_complexTypeFlagsHkInt8;  // 0x150
    hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, short> m_complexTypeFlagsHkInt16;  // 0x152
    hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, int> m_complexTypeFlagsHkInt32;  // 0x154
    hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, unsigned char> m_complexTypeFlagsHkUint8;  // 0x158
    hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, unsigned short> m_complexTypeFlagsHkUint16;  // 0x15a
    hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, unsigned int> m_complexTypeFlagsHkUint32;  // 0x15c
    hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, signed char> m_complexTypeFlagsHkInt8InvalidCheck;  // 0x160
    hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, short> m_complexTypeFlagsHkInt16InvalidCheck;  // 0x162
    hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, int> m_complexTypeFlagsHkInt32InvalidCheck;  // 0x164
    hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, unsigned char> m_complexTypeFlagsHkUint8InvalidCheck;  // 0x168
    hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, unsigned short> m_complexTypeFlagsHkUint16InvalidCheck;  // 0x16a
    hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, unsigned int> m_complexTypeFlagsHkUint32InvalidCheck;  // 0x16c
    bool m_complexHiddenTypeCopyEnd;  // 0x170
};

struct hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCustomTestGeneratorNestedTypesBase(hkFinishLoadedObjectFlag);
    hkbCustomTestGeneratorNestedTypesBase(const hkbCustomTestGeneratorNestedTypesBase &);
    hkbCustomTestGeneratorNestedTypesBase();
    static const hkInternalClassMember Members[0];
    hkbGenerator * m_nestedTypeHkbGeneratorPtr;  // 0x180
    hkRefPtr<hkbGenerator> m_nestedTypeHkbGeneratorRefPtr;  // 0x188
    hkbModifier * m_nestedTypeHkbModifierPtr;  // 0x190
    hkRefPtr<hkbModifier> m_nestedTypeHkbModifierRefPtr;  // 0x198
    hkbCustomIdSelector * m_nestedTypeHkbCustomIdSelectorPtr;  // 0x1a0
    hkRefPtr<hkbCustomIdSelector> m_nestedTypeHkbCustomIdSelectorRefPtr;  // 0x1a8
    hkArray<bool, hkContainerHeapAllocator> m_nestedTypeArrayBool;  // 0x1b0
    hkArray<hkBool, hkContainerHeapAllocator> m_nestedTypeArrayHkBool;  // 0x1c0
    hkArray<const char *, hkContainerHeapAllocator> m_nestedTypeArrayCString;  // 0x1d0
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_nestedTypeArrayHkStringPtr;  // 0x1e0
    hkArray<signed char, hkContainerHeapAllocator> m_nestedTypeArrayHkInt8;  // 0x1f0
    hkArray<short, hkContainerHeapAllocator> m_nestedTypeArrayHkInt16;  // 0x200
    hkArray<int, hkContainerHeapAllocator> m_nestedTypeArrayHkInt32;  // 0x210
    hkArray<unsigned char, hkContainerHeapAllocator> m_nestedTypeArrayHkUint8;  // 0x220
    hkArray<unsigned short, hkContainerHeapAllocator> m_nestedTypeArrayHkUint16;  // 0x230
    hkArray<unsigned int, hkContainerHeapAllocator> m_nestedTypeArrayHkUint32;  // 0x240
    hkArray<float, hkContainerHeapAllocator> m_nestedTypeArrayHkReal;  // 0x250
    hkArray<hkbGenerator *, hkContainerHeapAllocator> m_nestedTypeArrayHkbGeneratorPtr;  // 0x260
    hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator> m_nestedTypeArrayHkbGeneratorRefPtr;  // 0x270
    hkArray<hkbModifier *, hkContainerHeapAllocator> m_nestedTypeArrayHkbModifierPtr;  // 0x280
    hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator> m_nestedTypeArrayHkbModifierRefPtr;  // 0x290
    hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator> m_nestedTypeArrayHkbCustomIdSelectorPtr;  // 0x2a0
    hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator> m_nestedTypeArrayHkbCustomIdSelectorRefPtr;  // 0x2b0
};

struct hkbCustomTestGeneratorNestedTypes : public hkbCustomTestGeneratorNestedTypesBase {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCustomTestGeneratorNestedTypes(hkFinishLoadedObjectFlag);
    hkbCustomTestGeneratorNestedTypes(const hkbCustomTestGeneratorNestedTypes &);
    hkbCustomTestGeneratorNestedTypes();
    static const hkInternalClassMember Members[0];
    hkbCustomTestGeneratorNestedTypesBase m_nestedTypeStruct;  // 0x2c0
    hkArray<hkbCustomTestGeneratorNestedTypesBase, hkContainerHeapAllocator> m_nestedTypeArrayStruct;  // 0x580
};

struct hkbCustomTestGeneratorBoneTypes : public hkbCustomTestGeneratorNestedTypes {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCustomTestGeneratorBoneTypes(hkFinishLoadedObjectFlag);
    hkbCustomTestGeneratorBoneTypes(const hkbCustomTestGeneratorBoneTypes &);
    hkbCustomTestGeneratorBoneTypes();
    static const hkInternalClassMember Members[0];
    bool m_boneHiddenTypeCopyStart;  // 0x590
    short m_oldBoneIndex;  // 0x592
    short m_oldBoneIndexNoVar;  // 0x594
    short m_boneIndex;  // 0x596
    short m_boneIndexNoVar;  // 0x598
    short m_boneChainIndex0;  // 0x59a
    short m_boneChainIndex1;  // 0x59c
    short m_boneChainIndex2;  // 0x59e
    short m_boneContractIndex0;  // 0x5a0
    short m_boneContractIndex1;  // 0x5a2
    short m_boneContractIndex2;  // 0x5a4
    bool m_boneHiddenTypeCopyEnd;  // 0x5a6
    hkRefPtr<hkbBoneWeightArray> m_boneWeightArray;  // 0x5a8
    hkRefPtr<hkbBoneIndexArray> m_boneIndexArray;  // 0x5b0
};

struct hkbCustomTestGeneratorAnnotatedTypes : public hkbCustomTestGeneratorBoneTypes {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCustomTestGeneratorAnnotatedTypes(hkFinishLoadedObjectFlag);
    hkbCustomTestGeneratorAnnotatedTypes(const hkbCustomTestGeneratorAnnotatedTypes &);
    hkbCustomTestGeneratorAnnotatedTypes();
    static const hkInternalClassMember Members[0];
    const char * m_annotatedTypeCStringFilename;  // 0x5c0
    hkStringPtr m_annotatedTypeHkStringPtrFilename;  // 0x5c8
    const char * m_annotatedTypeCStringScript;  // 0x5d0
    hkStringPtr m_annotatedTypeHkStringPtrScript;  // 0x5d8
    const char * m_annotatedTypeCStringBoneAttachment;  // 0x5e0
    hkStringPtr m_annotatedTypeHkStringPtrBoneAttachment;  // 0x5e8
    const char * m_annotatedTypeCStringLocalFrame;  // 0x5f0
    hkStringPtr m_annotatedTypeHkStringPtrLocalFrame;  // 0x5f8
    bool m_annotatedHiddenTypeCopyStart;  // 0x600
    int m_annotatedTypeHkInt32EventID;  // 0x604
    int m_annotatedTypeHkInt32VariableIndex;  // 0x608
    int m_annotatedTypeHkInt32AttributeIndex;  // 0x60c
    float m_annotatedTypeHkRealTime;  // 0x610
    bool m_annotatedTypeBoolNoVar;  // 0x614
    hkBool m_annotatedTypeHkBoolNoVar;  // 0x615
    signed char m_annotatedTypeHkInt8NoVar;  // 0x616
    short m_annotatedTypeHkInt16NoVar;  // 0x618
    int m_annotatedTypeHkInt32NoVar;  // 0x61c
    unsigned char m_annotatedTypeHkUint8NoVar;  // 0x620
    unsigned short m_annotatedTypeHkUint16NoVar;  // 0x622
    unsigned int m_annotatedTypeHkUint32NoVar;  // 0x624
    float m_annotatedTypeHkRealNoVar;  // 0x628
    bool m_annotatedTypeBoolOutput;  // 0x62c
    hkBool m_annotatedTypeHkBoolOutput;  // 0x62d
    signed char m_annotatedTypeHkInt8Output;  // 0x62e
    short m_annotatedTypeHkInt16Output;  // 0x630
    int m_annotatedTypeHkInt32Output;  // 0x634
    unsigned char m_annotatedTypeHkUint8Output;  // 0x638
    unsigned short m_annotatedTypeHkUint16Output;  // 0x63a
    unsigned int m_annotatedTypeHkUint32Output;  // 0x63c
    float m_annotatedTypeHkRealOutput;  // 0x640
    bool m_annotatedHiddenTypeBool;  // 0x644
    hkBool m_annotatedHiddenTypeHkBool;  // 0x645
    const char * m_annotatedHiddenTypeCString1;  // 0x648
    hkStringPtr m_annotatedHiddenTypeHkStringPtr1;  // 0x650
    const char * m_annotatedHiddenTypeCString2;  // 0x658
    hkStringPtr m_annotatedHiddenTypeHkStringPtr2;  // 0x660
    signed char m_annotatedHiddenTypeHkInt8;  // 0x668
    short m_annotatedHiddenTypeHkInt16;  // 0x66a
    int m_annotatedHiddenTypeHkInt32;  // 0x66c
    unsigned char m_annotatedHiddenTypeHkUint8;  // 0x670
    unsigned short m_annotatedHiddenTypeHkUint16;  // 0x672
    unsigned int m_annotatedHiddenTypeHkUint32;  // 0x674
    bool m_annotatedHiddenTypeCopyEnd;  // 0x678
};

class hkbCustomTestGenerator : public hkbCustomTestGeneratorAnnotatedTypes {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCustomTestGenerator(hkFinishLoadedObjectFlag);
protected:
    hkbCustomTestGenerator(const hkbCustomTestGenerator &);
public:
    hkbCustomTestGenerator();
    virtual void collectBindables(hkbBindableCollector &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    static const hkInternalClassMember Members[0];
protected:
    bool m_protectedHiddenMember;  // 0x680
private:
    bool m_privateHiddenMember;  // 0x681
};
