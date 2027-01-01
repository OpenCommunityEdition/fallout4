#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "Setting.h"

// @f4 0x14019e1f0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::Add<BSFixedString const &,BSFixedString const &,SubgraphIdentifier const &,bool const >   bstarray.inl:665
namespace f4m_14019e200 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2, class A3, class A4>
    uint32_t Add(A1 first, A2 second, A3 third, A4 fourth);
};

class BSFixedString;
struct SubgraphIdentifier;

// src: PC_PDB_2019
struct BGSBehaviorRootData {
public:
    // src: PC_PDB_2019
    BGSBehaviorRootData(const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&, bool);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: PC_PDB_2019 0x14019e200
template <>
template <>
uint32_t BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Add<const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&, const bool>(const BSFixedString& first, const BSFixedString& second, const SubgraphIdentifier& third, const bool fourth)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSBehaviorRootData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BGSBehaviorRootData*>(data) + index) BGSBehaviorRootData(first, second, third, fourth);
    }
    return index;
}
}   // namespace f4m_14019e200

// @f4 0x14019e330
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::Add<BSFixedString const &,BSFixedString const &,SubgraphIdentifier,bool const >   bstarray.inl:665
namespace f4m_14019e340 {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14019e340Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// Names a behavior subgraph.  src: PC_PDB_2019 SubgraphIdentifier
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

// A behavior graph root and the idle manager root that goes with it.  src: PC_PDB_2019 BGSBehaviorRootData
class BGSBehaviorRootData {
public:
    BGSBehaviorRootData(const BSFixedString& arIdleManagerRoot, const BSFixedString& arBehaviorRoot, const SubgraphIdentifier& arIdentifier,
                        bool abFirstPerson);

    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};

// BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>.  src: PC_PDB_2019 (layout)
class Unknown14019e340Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Add<const BSFixedString&, const BSFixedString&, SubgraphIdentifier, const bool>.
    // src: PC_PDB_2019 0x14019e340
    uint32_t BSTArray_Add_2(const BSFixedString& aP0, const BSFixedString& aP1, SubgraphIdentifier aP2, const bool aP3);

    void ConstructItem(uint32_t index, const BSFixedString& aP0, const BSFixedString& aP1, SubgraphIdentifier aP2, bool aP3)
    {
        new (static_cast<BGSBehaviorRootData*>(data) + index) BGSBehaviorRootData(aP0, aP1, aP2, aP3);
    }
};

uint32_t Unknown14019e340Array::BSTArray_Add_2(const BSFixedString& aP0, const BSFixedString& aP1, SubgraphIdentifier aP2, const bool aP3)
{
    Unknown14019e340Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSBehaviorRootData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        ConstructItem(index, aP0, aP1, aP2, aP3);
    }
    return index;
}
}   // namespace f4m_14019e340
