#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include "BSScrapArray.h"

// @f4 0x14029a400
// BSDismember::ValidateMeatCapData   bsdismemberutils.cpp:771
namespace f4m_14029a410 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}

    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14029a410Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase constructor and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The engine's dynamic array on the scrap heap.  src: PC_PDB_2019 (BSTArray layout)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { BSTArrayBase_ctor(&base); }
    BSTArray(const BSTArray& aCopy);
    ~BSTArray()
    {
        if (allocator.pBuffer) {
            T* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    T* Data() const { return static_cast<T*>(allocator.pBuffer); }
    T& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }

    uint32_t Add(const T& aItem)
    {
        Unknown14029a410Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) T(aItem);
        }
        return index;
    }

    Allocator allocator;
    BSTArrayBase base;
};

namespace BSDismember {

// A triangle of the cap and the edges that cut it.  src: PC_PDB_2019 BSDismember::ConnectedTRI
struct ConnectedTRI {
    explicit ConnectedTRI(uint64_t auiTriID) : uiMyTriID(auiTriID), bVisited(false) {}
    ConnectedTRI(const ConnectedTRI& aCopy) : uiMyTriID(aCopy.uiMyTriID), EdgeIndex(aCopy.EdgeIndex), bVisited(aCopy.bVisited) {}

    uint64_t uiMyTriID;
    BSTArray<unsigned int, BSScrapArrayAllocator> EdgeIndex;
    bool bVisited;
};

// A texture coordinate.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

// A colour with alpha.  src: PC_PDB_2019 NiColorA
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

// The geometry of a dismemberment cap.  src: PC_PDB_2019 BSDismember::MeatCapData
struct MeatCapData {
    // An edge cut by the cap and the triangles that share it.  src: PC_PDB_2019 BSDismember::MeatCapData::EdgeIntersect
    struct EdgeIntersect {
        uint64_t uiTriID[64];
        uint16_t uiEdgeVert0;
        uint16_t uiEdgeVert1;
        uint16_t uiIntersectedVert;
        uint16_t uiNumIntersections;
    };

    NiPoint3 VertexA[2048];
    NiPoint3 NormalA[2048];
    NiPoint3 BinormalA[2048];
    NiPoint3 TangentA[2048];
    NiPoint2 TexCoord0A[2048];
    NiPoint2 TexCoord1A[2048];
    NiColorA ColorA[2048];
    NiColorA SkinBoneWeightsA[2048];
    uint8_t SkinBoneIndicesA[8192];
    float EyeData[2048];
    uint16_t IndexA[6144];
    uint16_t OldToNewIndexArray[6144];
    EdgeIntersect EdgeIntersectA[6144];
    uint16_t ucFlags[2048];
    uint16_t uiIndexCount;
    uint16_t uiVertCount;
    uint16_t OldToNewIndexCount;
    uint32_t EdgeIntersectCount;
};

typedef BSTArray<ConnectedTRI, BSScrapArrayAllocator> ConnectedTRIArray;

// Walks the triangles from one to the next across shared edges.  src: PC_PDB_2019 BSDismember::FindLoopFunctor
struct FindLoopFunctor {
    FindLoopFunctor(ConnectedTRIArray& arConnectivityA, MeatCapData* apMeatCapData)
        : rConnectivityA(arConnectivityA), pMeatCapData(apMeatCapData), LastTri(0xffffffff), Connected(0), bLoopFound(false)
    {
    }

    bool FindLoop(uint64_t auiTriID);

    ConnectedTRIArray& rConnectivityA;
    MeatCapData* pMeatCapData;
    uint64_t LastTri;
    uint32_t Connected;
    bool bLoopFound;
};

inline uint32_t FindTri(const ConnectedTRIArray& arConnectivityA, uint64_t auiTriID)
{
    for (uint32_t i = 0; i < arConnectivityA.base.size; ++i) {
        if (arConnectivityA[i].uiMyTriID == auiTriID) {
            return i;
        }
    }
    return 0xffffffff;
}

bool ValidateMeatCapData(MeatCapData* apMeatCapData);

// Checks that the cut edges of the cap form one closed loop of triangles.  src: PC_PDB_2019 0x14029a410
bool ValidateMeatCapData(MeatCapData* apMeatCapData)
{
    ConnectedTRIArray ConnectivityA;
    if (apMeatCapData->EdgeIntersectCount > 10) {
        for (uint32_t i = 0; i < apMeatCapData->EdgeIntersectCount; ++i) {
            MeatCapData::EdgeIntersect& edge = apMeatCapData->EdgeIntersectA[i];
            for (uint32_t j = 0; j < edge.uiNumIntersections; ++j) {
                uint64_t triID = edge.uiTriID[j];
                uint32_t index = FindTri(ConnectivityA, triID);
                if (index == 0xffffffff) {
                    ConnectedTRI tri(triID);
                    tri.EdgeIndex.Add(i);
                    ConnectivityA.Add(tri);
                } else {
                    ConnectivityA[index].EdgeIndex.Add(i);
                }
            }
        }
    }
    bool result;
    if (ConnectivityA.base.size) {
        FindLoopFunctor functor(ConnectivityA, apMeatCapData);
        if (functor.FindLoop(ConnectivityA[0].uiMyTriID) && functor.Connected == ConnectivityA.base.size) {
            result = true;
        } else {
            result = false;
        }
    } else {
        result = false;
    }
    return result;
}

}  // namespace BSDismember
}   // namespace f4m_14029a410

// @f4 0x1402a1450
// BSDismember::FindLoopFunctor::FindLoop   bsdismemberutils.cpp:697
namespace f4m_1402a1460 {
// src: PC_PDB_2019 0x1402a1460 (the target)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes with no member names are gaps named by their offset)

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin and end; the const overloads are declared only)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const;
    BSTArrayConstIterator<T> end() const;

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

// src: PDB 1.10.155 (the class template, base, the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(const BSScrapArray<T>& aCopy);
    BSScrapArray(unsigned int auiReserveSize, unsigned int auiInitialSize);
    BSScrapArray(unsigned int auiReserveSize);
    BSScrapArray();
};

namespace BSDismember
{
    struct ConnectedTRI;
    struct MeatCapData;
}

// src: PDB 1.10.155 (the destructor, the constructor, members at their offsets, the size, 0x347010, gaps named by their offset)
namespace BSDismember
{
    struct MeatCapData
    {
        // src: PDB 1.10.155 (the destructor, the constructor, members at their offsets, the size, 0x208)
        struct EdgeIntersect
        {
            EdgeIntersect();
            ~EdgeIntersect();

            unsigned __int64 uiTriID[64];
            unsigned short uiEdgeVert0;
            unsigned short uiEdgeVert1;
            unsigned short uiIntersectedVert;
            unsigned short uiNumIntersections;
        };

        MeatCapData();
        ~MeatCapData();

        unsigned char unknown000[0x3a000];
        BSDismember::MeatCapData::EdgeIntersect EdgeIntersectA[6144];
        unsigned char unknown346000[0x1010];
    };
}

// src: PDB 1.10.155 (the destructor, the constructor, parameter names, members at their offsets, the size, 0x30)
namespace BSDismember
{
    struct ConnectedTRI
    {
        ConnectedTRI(unsigned __int64 auiTriID);
        ~ConnectedTRI();

        unsigned __int64 uiMyTriID;
        BSScrapArray<unsigned int> EdgeIndex;
        bool bVisited;
    };
}

// src: PDB 1.10.155 (the constructor, methods operator=, members at their offsets, the size, 0x20)
namespace BSDismember
{
    class FindLoopFunctor
    {
    public:
        FindLoopFunctor(BSScrapArray<BSDismember::ConnectedTRI>& arConnectivityA, BSDismember::MeatCapData* apMeatCapData);
        BSDismember::FindLoopFunctor& operator=(const BSDismember::FindLoopFunctor&);

        bool FindLoop(unsigned __int64 aTriID);
        unsigned int QConnected() const;

        BSScrapArray<BSDismember::ConnectedTRI>& rConnectivityA;
        BSDismember::MeatCapData* pMeatCapData;
        unsigned __int64 LastTri;
        unsigned int Connected;
        bool bLoopFound;
    };
}

// src: PC_PDB_2019 0x1402a1460 (FindLoop and its parameter)
bool BSDismember::FindLoopFunctor::FindLoop(unsigned __int64 aTriID)
{
    if (!bLoopFound)
    {
        for (BSDismember::ConnectedTRI& rConnectivityTri : rConnectivityA)
        {
            if (rConnectivityTri.uiMyTriID == aTriID)
            {
                if (!rConnectivityTri.bVisited)
                {
                    for (unsigned int uiEdgeIndex : rConnectivityTri.EdgeIndex)
                    {
                        for (unsigned int uiIntersect = 0;
                             uiIntersect < pMeatCapData->EdgeIntersectA[uiEdgeIndex].uiNumIntersections;
                             ++uiIntersect)
                        {
                            unsigned __int64 uiNextTriID = pMeatCapData->EdgeIntersectA[uiEdgeIndex].uiTriID[uiIntersect];

                            if (uiNextTriID != LastTri && uiNextTriID != aTriID)
                            {
                                if (!rConnectivityTri.bVisited)
                                {
                                    rConnectivityTri.bVisited = true;
                                    ++Connected;
                                    LastTri = aTriID;
                                }

                                bLoopFound = FindLoop(uiNextTriID);
                            }

                            if (bLoopFound)
                                break;
                        }

                        if (bLoopFound)
                            break;
                    }
                }
                else
                {
                    bLoopFound = true;
                }

                break;
            }
        }
    }

    return bLoopFound;
}
}   // namespace f4m_1402a1460
