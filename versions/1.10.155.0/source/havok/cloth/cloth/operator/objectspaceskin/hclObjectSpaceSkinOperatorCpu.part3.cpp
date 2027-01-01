#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f89680
// hclObjectSpaceSkinOperator::hclObjectSpaceSkinOperator   hclobjectspaceskinoperatorcpu.cpp:22
namespace f4m_141f89690 {
// src: PC_PDB_2019 0x141f89690
// Constructor of the cloth object-space skin operator: it names the operator
// and leaves every buffer of the object-space deformer empty.

typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef int hkInt32;

struct hkMatrix4f;

class hkStringPtr
{
public:
    hkStringPtr(const char* text);
    hkStringPtr& operator=(const char* text);
private:
    const char* m_stringAndFlag;
};

template <typename T>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
private:
    T* m_data;
    hkInt32 m_size;
    hkUint32 m_capacityAndFlags;
};

enum hclOperatorType
{
    HCL_OPERATOR_TYPE_INVALID = -1
};

class hclObjectSpaceDeformer
{
public:
    hclObjectSpaceDeformer() {}
private:
    hkArray<hkUint16> m_transformIndices;
    hkArray<hkUint16> m_boneIndices;
    hkArray<float> m_boneWeights;
    hkArray<hkUint32> m_matrixIndices;
    hkArray<hkUint32> m_controlBytes;
};

class hclOperator
{
public:
    hclOperator(hclOperatorType type) : m_referenceCountAndFlags(0xffff0001), m_name(0), m_type(type) {}
    virtual void execute(void);
protected:
    hkUint32 m_referenceCountAndFlags;
    hkStringPtr m_name;
    hclOperatorType m_type;
};

class hclObjectSpaceSkinOperator : public hclOperator
{
public:
    hclObjectSpaceSkinOperator(hclOperatorType type);
    virtual void execute(void);
private:
    hkArray<hkMatrix4f> m_boneFromSkinMeshTransforms;
    hkArray<hkUint16> m_transformSubset;
    hkUint32 m_outputBufferIndex;
    hkUint32 m_transformSetIndex;
    hclObjectSpaceDeformer m_objectSpaceDeformer;
};

hclObjectSpaceSkinOperator::hclObjectSpaceSkinOperator(hclOperatorType type)
    : hclOperator(type), m_outputBufferIndex(0), m_transformSetIndex(0)
{
    m_name = "Skin Operator";
}
}   // namespace f4m_141f89690
