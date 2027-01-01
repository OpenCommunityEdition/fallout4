#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "havok_base.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "NiExtraData.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141dab3e0
// BSClothUtils::BSInstantiationUtil::instantiateTransformSet   bsclothutils.cpp:2623
namespace f4m_141dab3f0 {
// ---- types the shared headers do not carry yet ---------------------------

class hkaSkeleton;
class hclClothData;
class hclClothInstance;
class hclOperator;
class hclTransformSet;
class hclTransformSetDefinition;

// src: PC_PDB_2019 (NiObjectNET 0x28 bytes: m_kName at 0x10 after the NiRefObject part)
class NiObjectNET : public NiObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;   // 0x10
};

class NiAVObject : public NiObjectNET
{
};

enum hclOperatorType
{
    HCL_OPERATOR_SIMPLE_MESH_BONE_DEFORM = 17,
};

// One transform set a cloth data defines: the skeleton it animates.  // src: reasoned
class hclTransformSetDefinition : public hkReferencedObject
{
public:
    const hkaSkeleton* m_skeletonAndFlags;   // 0x10: the skeleton, with a flag in the low bit
};

// A step of a cloth simulation.  // src: reasoned
class hclOperator : public hkReferencedObject
{
public:
    hkStringPtr m_name;              // 0x10
    hclOperatorType m_type;          // 0x18
};

// A bone/triangle pair of the simple mesh bone deform operator.  // src: reasoned
class hclTriangleBonePair
{
public:
    unsigned short m_boneOffset;      // 0x00: the bone index, followed by six flag bits
    unsigned short m_triangleOffset;  // 0x02
};

// Deforms a mesh with per-bone transforms, one pair for every triangle vertex.  // src: reasoned
class hclSimpleMeshBoneDeformOperator : public hclOperator
{
public:
    unsigned int m_inputBufferIdx;                    // 0x20
    unsigned int m_outputTransformSetIdx;             // 0x24
    hkArray<hclTriangleBonePair> m_triangleBonePairs; // 0x28
};

// Everything one cloth declares: its sets, buffers and operators.  // src: PC_PDB_2019 layout (hclClothData, 128 bytes;
// the members this function reads)
class hclClothData : public hkReferencedObject
{
public:
    hkStringPtr m_name;                                                   // 0x10
    hkArray<const void*> m_simClothDatas;                                 // 0x18
    hkArray<const void*> m_bufferDefinitions;                             // 0x28
    hkArray<const hclTransformSetDefinition*> m_transformSetDefinitions;  // 0x38
    hkArray<const hclOperator*> m_operators;                              // 0x48
};

// A transform set the cloth instance fills in.  // src: reasoned
class hclTransformSet : public hkReferencedObject
{
};

// The runtime state of one cloth data.  // src: reasoned
class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;   // 0x10

    void setTransformSet(unsigned int uiIndex, hclTransformSet* pTransformSet);
};

// The set of skeletons the cloth's transform sets bind to: BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,
// BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> > (src: map names of 0x141db0890)
class BSSkeletonSet
{
public:
    // src: map (BSTSetBase<...>::SetForEachConstShimFunctor<lambda>): the visitor the set hands to the table walk
    template <typename FUNCTOR>
    class SetForEachConstShimFunctor
    {
    public:
        const FUNCTOR* m_pFunctor;   // 0x00
    };

    // src: reasoned (the set's ForEach wraps the functor in the shim and walks the table)
    template <typename FUNCTOR>
    void ForEach(const FUNCTOR& arFunctor) const
    {
        SetForEachConstShimFunctor<FUNCTOR> shim;
        shim.m_pFunctor = &arFunctor;
        BSTScatterTableBase_ForEachImpl(&shim);
    }

    // BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy,
    // BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton> >,BSTScatterTableHeapAllocator<...>,8> >::ForEachImpl<
    // SetForEachConstShimFunctor<lambda> > (the lambda type is local to the caller, so the shim is passed untyped)
    void BSTScatterTableBase_ForEachImpl(const void* apShim) const;
};

// Holder the cloth instance keeps its skeleton set in.  // src: reasoned
class BSClothSkeletonSets
{
public:
    void* m_pOwner;          // 0x00
    BSSkeletonSet m_set;     // 0x08
};

// What an instantiation is given: the instance to fill, the object it deforms and its place in the world.
// src: PDB 1.10.155 (hclInstantiationInput)
class hclInstantiationInput
{
public:
    hclClothInstance* m_clothInstance;     // 0x00
    NiAVObject* m_object;                  // 0x08
    BSClothSkeletonSets* m_skeletonSets;   // 0x10
    void* m_reserved;                      // 0x18
    NiTransform m_transform;               // 0x20
};

class hclInstantiationUtil : public hkReferencedObject
{
public:
    const hclInstantiationInput* m_input;   // 0x10
    void* m_reserved;                       // 0x18
};

// src: Havok (hkLocalArray: an array whose buffer comes from the thread's stack allocator; constructor as verified in
// 0x14186fe90; the destructor gives the stack buffer back and lets ~hkArray free a reallocated heap buffer)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace BSClothUtils
{
    // Moves one skeleton's bone transforms onto the cloth instance.  // src: PC_PDB_2019 0x141dab860
    class BSTransformSet : public hclTransformSet
    {
    public:
        BSTransformSet(NiAVObject& cloth3d, const hkaSkeleton& skeleton,
                       const hkArray<unsigned short>& boneIndices, const char* pName,
                       hclClothInstance* pClothInstance, const NiTransform& transform,
                       const BSFixedString& name);

    private:
        unsigned char m_setData[432];   // the transform set's own state
    };

    class BSInstantiationUtil : public hclInstantiationUtil
    {
    public:
        NiAVObject* pCloth3d;   // 0x20

    private:
        void instantiateTransformSet();
    };
}

// Fills the cloth instance's transform sets from the skeleton sets the cloth data names.
// src: PC_PDB_2019 0x141dab3f0
void BSClothUtils::BSInstantiationUtil::instantiateTransformSet()
{
    for (unsigned int uiIndex = 0;
         uiIndex < (unsigned int)this->m_input->m_clothInstance->m_clothData->m_transformSetDefinitions.getSize();
         ++uiIndex)
    {
        const hkaSkeleton* ptransformSetSkel = 0;
        BSTransformSet* pTransformSet = 0;
        const hclTransformSetDefinition* pDefinition =
            this->m_input->m_clothInstance->m_clothData->m_transformSetDefinitions[uiIndex];
        const hkUlong uiSkeletonAndFlag = (hkUlong)pDefinition->m_skeletonAndFlags;
        const hkaSkeleton* pWantedSkeleton = (const hkaSkeleton*)(uiSkeletonAndFlag & ~(hkUlong)1);
        if (pWantedSkeleton != 0)
        {
            auto matcher = [&ptransformSetSkel, pWantedSkeleton](const hkRefPtr<hkaSkeleton>& skeleton)
            {
                if (skeleton == pWantedSkeleton)
                    ptransformSetSkel = skeleton;
            };
            this->m_input->m_skeletonSets->m_set.ForEach(matcher);
        }

        hkLocalArray<unsigned short> deformedBoneIdxA(20);
        const hkArray<const hclOperator*>& operators = this->m_input->m_clothInstance->m_clothData->m_operators;
        const hclOperator* const* ppOperator = operators.begin();
        const hclOperator* const* ppOperatorEnd = operators.end();
        while (ppOperator != ppOperatorEnd)
        {
            const hclOperator* pOperator = *ppOperator;
            if (pOperator->m_type == HCL_OPERATOR_SIMPLE_MESH_BONE_DEFORM)
            {
                const hclSimpleMeshBoneDeformOperator* pDeformOperator =
                    (const hclSimpleMeshBoneDeformOperator*)pOperator;
                const hclTriangleBonePair* pPair = pDeformOperator->m_triangleBonePairs.begin();
                const hclTriangleBonePair* pPairEnd = pDeformOperator->m_triangleBonePairs.end();
                while (pPair != pPairEnd)
                {
                    deformedBoneIdxA.pushBack((unsigned short)(pPair->m_boneOffset >> 6));
                    ++pPair;
                }
            }
            ++ppOperator;
        }

        if (ptransformSetSkel != 0 && this->m_input->m_object != 0)
        {
            pTransformSet = new BSTransformSet(
                *this->m_input->m_object, *ptransformSetSkel, deformedBoneIdxA,
                this->m_input->m_clothInstance->m_clothData->m_name.cString(),
                this->m_input->m_clothInstance, this->m_input->m_transform, this->pCloth3d->GetName());
        }
        this->m_input->m_clothInstance->setTransformSet(uiIndex, pTransformSet);
        if (pTransformSet != 0)
            pTransformSet->removeReference();
    }
}
}   // namespace f4m_141dab3f0

// @f4 0x141db0410
// <lambda_ce4fe95da14229312382f38b92f82bcb>::operator()   bsclothutils.cpp:2687
namespace f4m_141db0420 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.

namespace BSStringPool {
class Entry;
}

// src: PDB 1.10.155 (class BSFixedString: the member pData, the copy and assignment, QString and the destructor)
// The interned-string handle: the shared header gives only the entry pointer, so the copy, assignment, text and
// destruction used here are declared on this stand-in, at the same layout.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

class BSTriShape;
class BSDynamicTriShape;

// src: PDB 1.10.155 (class NiStringExtraData, base, the member m_kString at 0x18)
class NiStringExtraData : public NiExtraData {
public:
    BSFixedString m_kString;
};

// The scene object base, with the tri-shape query in its slot and the name at its offset.
// src: PDB 1.10.155 (class NiObjectNET: the member m_kName at 0x10 and GetExtraData; the virtual slots are NiObject's, whose IsTriShape is slot 10, offset 0x50)
class NiObjectNET {
public:
    virtual ~NiObjectNET();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual BSTriShape* IsTriShape();

    NiExtraData* GetExtraData(const BSFixedString& name) const;

    char unknown008[8];
    BSFixedString m_kName;
};

// src: PDB 1.10.155 (class BSGeometry, base, the member ucType at 0x158; the range before it is a gap)
class BSGeometry : public NiObjectNET {
public:
    char unknown018[0x140];
    uint8_t ucType;
};

// src: PDB 1.10.155 (class BSTriShape, base)
class BSTriShape : public BSGeometry {};

namespace BSClothUtils {
// src: PC_PDB_2019 0x141daf630 (function name and parameter)
BSDynamicTriShape* ConvertBSTriShapeToBSDynamicTriShape(BSTriShape* shape);

// src: PDB 1.10.155 (class BSInstantiationUtil, the nested struct Mesh: the members pName at 0 and SectionA at 8, the size, 0x28; the array class is a stand-in of ours)
class BSInstantiationUtil {
public:
    struct Mesh {
        char* pName;
        // The scrap array of converted shapes (the shared headers give the allocator and the array base;
        // the element store on append is written here).
        class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
        public:
            void Add(BSDynamicTriShape* const& value)
            {
                const uint32_t capacity = this->capacity;
                uint32_t index;
                {
                    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
                    index = AddUninitialized(allocator, capacity, sizeof(BSDynamicTriShape*));
                }
                new (static_cast<BSDynamicTriShape**>(data) + index) BSDynamicTriShape*(value);
            }
        } SectionA;
    };
};
}

// The buffer definition reached through the second capture: only its name string is read here.
// src: PDB 1.10.155 (class hclBufferDefinition, the member m_name at 0x10, the size, 0x48; the base and the range before the name are a gap)
struct hclBufferDefinition {
    char unknown000[0x10];
    hkStringPtr m_name;
};

// The cached extra-data name the geometry name is replaced from, when present.
extern BSFixedString CachedNameExtraDataNameSC;

// src: PDB 1.10.155 (the lambda class, named as the PDB names it, with its two pointer captures)
class lambda_ce4fe95da14229312382f38b92f82bcb {
public:
    int operator()(BSGeometry* apGeom) const;

    BSClothUtils::BSInstantiationUtil::Mesh* pmesh;
    const hclBufferDefinition* apBufferDefinition;
};

// src: PDB 1.10.155 0x141db0420 (the lambda's call operator and its parameter)
int lambda_ce4fe95da14229312382f38b92f82bcb::operator()(BSGeometry* apGeom) const
{
    if (apGeom) {
        BSTriShape* shape = apGeom->IsTriShape();
        if (shape) {
            const uint8_t type = shape->ucType;
            if ((static_cast<uint8_t>(type - 3) & 0xfa) == 0 && type != 7) {
                const size_t nameLength = apBufferDefinition->m_name ? apBufferDefinition->m_name.getLength() : 0; // Q14: the buffer-name length, kept for the bytes (the PDB lists no such local); 356 B with it, 330 B with the length recomputed at the comparison call
                BSFixedString geometryName(apGeom->m_kName);
                const NiExtraData* extra = apGeom->GetExtraData(CachedNameExtraDataNameSC);
                if (extra)
                    geometryName = static_cast<const NiStringExtraData*>(extra)->m_kString;

                if (apBufferDefinition->m_name) {
                    const char* name = geometryName.QString(); // Q14: the geometry-name text, kept for the bytes (the PDB lists no such local); 356 B with it, 347 B with the text query written inline at the comparison call
                    if (strncmp(apBufferDefinition->m_name, name, nameLength) == 0)
                        pmesh->SectionA.Add(BSClothUtils::ConvertBSTriShapeToBSDynamicTriShape(shape));
                } else {
                    pmesh->SectionA.Add(BSClothUtils::ConvertBSTriShapeToBSDynamicTriShape(shape));
                }
            }
        }
    }

    return 0;
}
}   // namespace f4m_141db0420

// @f4 0x141db1860
// hclTransformSetUsage::TransformTracker::TransformTracker
namespace f4m_141db1870 {
template<typename WordArray>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage(int numBits) : m_words(getNumWordsFor(numBits)), m_numBits(numBits) {}

    static __forceinline int getNumWordsFor(int numBits) { return (numBits + 31) >> 5; }
    __forceinline int getNumWords() const { return getNumWordsFor(m_numBits); }

    WordArray m_words;
    int m_numBits;
};

template<typename Storage>
class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase(int numBits) : m_storage(numBits) {}

    Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >
{
public:
    __forceinline hkBitField(const hkBitField& other)
        : hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >(other.m_storage.m_numBits)
    {
        const int numWords = m_storage.getNumWords();
        m_storage.m_words.setSize(numWords);
        hkString::memCpy4(m_storage.m_words.begin(), other.m_storage.m_words.begin(),
            hkMath::min2(numWords, other.m_storage.m_words.getSize()));
    }
};

struct hclTransformSetUsage
{
    struct TransformTracker
    {
        TransformTracker(const TransformTracker& other);

        hkBitField m_read;
        hkBitField m_readBeforeWrite;
        hkBitField m_written;
    };
};

// src: PC_PDB_2019 0x141db1870
hclTransformSetUsage::TransformTracker::TransformTracker(const TransformTracker& other)
    : m_read(other.m_read), m_readBeforeWrite(other.m_readBeforeWrite), m_written(other.m_written)
{
}
}   // namespace f4m_141db1870

// @f4 0x141db24c0
// hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>::operator=   hkarray.inl:583
#pragma push_macro("s_alloc")
namespace f4m_141db24d0 {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

template <typename T>
struct hkBitFieldStorage
{
	hkBitFieldStorage& operator=(hkBitFieldStorage const&);
	unsigned __int64 m_a;
	unsigned __int64 m_b;
	unsigned __int64 m_c;
};

namespace hclTransformSetUsage
{
struct TransformTracker
{
	TransformTracker(TransformTracker const&);
	~TransformTracker();
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_a;
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_b;
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_c;
};
}

// src: PC_PDB_2019 0x141db24d0
hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>& hkArray_op_assign(hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>* self, hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace f4m_141db24d0
#pragma pop_macro("s_alloc")

// @f4 0x141db2730
// hclTransformSetUsage::operator=
namespace f4m_141db2740 {
template <typename Storage>
struct hkBitFieldStorage {
    Storage m_words;
    int m_numBits;
    hkBitFieldStorage& operator=(const hkBitFieldStorage& other);
};

struct hclTransformSetUsage {
    struct TransformTracker {
        hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator>> m_read;
        hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator>> m_readBeforeWrite;
        hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator>> m_written;
        TransformTracker(const TransformTracker& other);
        ~TransformTracker();
    };

    hkUint8 m_perComponentFlags[2];
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;

    hclTransformSetUsage& operator=(const hclTransformSetUsage& other);
};

hclTransformSetUsage& hclTransformSetUsage::operator=(const hclTransformSetUsage& other) {
    m_perComponentFlags[0] = other.m_perComponentFlags[0];
    m_perComponentFlags[1] = other.m_perComponentFlags[1];
    m_perComponentTransformTrackers = other.m_perComponentTransformTrackers;
    return *this;
}
}   // namespace f4m_141db2740

