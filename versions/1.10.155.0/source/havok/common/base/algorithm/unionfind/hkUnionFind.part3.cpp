#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include "havok_base.h"
#include <windows.h>

// @f4 0x1418e3860
// hkUnionFind::hkUnionFind   hkunionfind.cpp:54
namespace f4m_1418e3870 {
// src: PC_PDB_2019 0x1418e3870

template <class T>
class hkFixedArray
{
public:
	T*  m_data;  // 00
	int m_size;  // 08
};

template <class T>
class hkDebugOnlyMember
{
public:
	hkDebugOnlyMember(const T& a_value) : m_value(a_value) {}

	T m_value;
};

class hkUnionFind
{
public:
	hkUnionFind(hkFixedArray<int>& parents, int numnode);
	void clear();

	hkFixedArray<int>& m_parents;                    // 00
	int m_numNodes;                                  // 08
	unsigned int m_isCollapsed;                      // 0C
	int m_numRoots;                                  // 10
	hkDebugOnlyMember<unsigned int> m_isAddingEdges; // 14
};

hkUnionFind::hkUnionFind(hkFixedArray<int>& parents, int numnode)
	: m_parents(parents)
	, m_isAddingEdges(0)
{
	m_numNodes = numnode;
	clear();
}
}   // namespace f4m_1418e3870

// @f4 0x1418e3890
// hkUnionFind::clear   hkunionfind.cpp:63
namespace f4m_1418e38a0 {
struct ItemList_1418e38a0
{
    int* items;                              
};

struct IndexSet_1418e38a0
{
    ItemList_1418e38a0* list;                
    int count;                               
    int flag;                                
    int lastValue;                           
};

void hkUnionFind_clear(IndexSet_1418e38a0* set)
{
    int index = 0;
    if (set->count > 0) {
        do {
            set->list->items[index] = -1;
            ++index;
        } while (index < set->count);
    }
    set->flag = 1;
    set->lastValue = -1;
}
}   // namespace f4m_1418e38a0

// @f4 0x1418e38e0
// hkUnionFind::addEdge   hkunionfind.cpp:158
namespace f4m_1418e38f0 {
typedef struct {
    int* m_data;
    int& operator[](int i) { return m_data[i]; }
} hkFixedArrayInt;

typedef struct {
public:
    hkFixedArrayInt& m_parents;
    int m_numNodes;
    int m_isCollapsed;
    int m_numRoots;
    int m_isAddingEdges;

    __forceinline int findRootOfNode(int i) {
        int root = i;
        while (m_parents[root] >= 0) root = m_parents[root];
        while (m_parents[i] >= 0) { int next = m_parents[i]; m_parents[i] = root; i = next; }
        return i;
    }
    __forceinline void unionRoots(int r1, int r2) {
        int v1 = m_parents[r1];
        if (r1 < r2) { m_parents[r1] += m_parents[r2]; m_parents[r2] = r1; }
        else { m_parents[r2] += v1; m_parents[r1] = r2; }
    }
    void addEdge(int i1, int i2);
} hkUnionFind;

// src: PC_PDB_2019 0x1418e38f0
void hkUnionFind::addEdge(int i1, int i2) {
    int r1 = findRootOfNode(i1);
    int r2 = findRootOfNode(i2);
    if (r1 != r2) unionRoots(r1, r2);
}
}   // namespace f4m_1418e38f0

// @f4 0x1418e39d0
// hkUnionFind::assignGroups   hkunionfind.cpp:207
namespace f4m_1418e39e0 {
// Havok 2014.1 hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
	public:
		__forceinline T& operator[] (int i) { return m_data[i]; }
		__forceinline const T& operator[] (int i) const { return m_data[i]; }

	protected:
		hkPadSpu<T*> m_data;
		hkPadSpu<int> m_size;
};

// Havok 2014.1 hkUnionFind.h
class hkUnionFind
{
	public:
		typedef hkFixedArray<int> IntArray;

		hkResult assignGroups( hkArray<int>& elementsPerGroup );
		int collapseTree();

	public:
		IntArray& m_parents;
		int m_numNodes;
		hkBool32 m_isCollapsed;
		int m_numRoots;
		hkDebugOnlyMember<hkBool32> m_isAddingEdges;
};

// src: PC_PDB_2019 0x1418e39e0
hkResult hkUnionFind::assignGroups( hkArray<int>& elementsPerGroup )
{
	int numRoots = collapseTree();
	hkResult res = elementsPerGroup.reserve(numRoots);
	if ( res != HK_SUCCESS )
	{
		return HK_FAILURE;
	}

	// assign group indices to roots
	int group = 0;
	for (int i = 0; i < m_numNodes; i++)
	{
		if ( m_parents[i] < 0 )
		{
			elementsPerGroup.pushBackUnchecked( -m_parents[i] );
			m_parents[i] = group;
			group++;
		}
		else
		{
			m_parents[i] = m_parents[ m_parents[i] ];
		}
	}
	return HK_SUCCESS;
}
}   // namespace f4m_1418e39e0

// @f4 0x1418e3e00
// hkUnionFind::moveBiggestGroupToIndexZero   hkunionfind.cpp:241
namespace f4m_1418e3e10 {
struct BucketSorter {
    hkArray<int>* m_keys;
    int m_numKeys;

    int moveLargestToFront(hkArray<int>& counts);
};

int BucketSorter::moveLargestToFront(hkArray<int>& counts) {
    int numBuckets = counts.getSize();
    int maxVal = counts[0];
    int maxIdx = 0;
    for (int i = 1; i < numBuckets; ++i) {
        if (counts[i] > maxVal) {
            maxVal = counts[i];
            maxIdx = i;
        }
    }
    if (maxIdx == 0) {
        return 0;
    }
    hkArray<int, hkContainerTempAllocator> remap(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        remap[i] = i;
    }
    remap[0] = maxIdx;
    remap[maxIdx] = 0;
    int tmp = counts[maxIdx];
    counts[maxIdx] = counts[0];
    counts[0] = tmp;
    for (int i = 0; i < m_numKeys; ++i) {
        (*m_keys)[i] = remap[(*m_keys)[i]];
    }
    return maxIdx;
}
}   // namespace f4m_1418e3e10

// @f4 0x1418e3fc0
// hkUnionFind::findRootOfNode   hkunionfind.cpp:102
namespace f4m_1418e3fd0 {
template <class T>
class hkFixedArray
{
public:
    __forceinline T& operator[](int i) { return m_data[i]; }

private:
    T* m_data;
    int m_size;
};

class hkUnionFind
{
public:
    int findRootOfNode(int i);

private:
    hkFixedArray<int>& m_parents;
    int m_numNodes;
    unsigned int m_isCollapsed;
    int m_numRoots;
};

// src: PC_PDB_2019 0x1418e3fd0
int hkUnionFind::findRootOfNode(int i)
{
    int node = i;
    int root = i;
    while (m_parents[root] >= 0) {
        root = m_parents[root];
    }
    while (m_parents[node] >= 0) {
        const int parent = m_parents[node];
        m_parents[node] = root;
        node = parent;
    }
    return node;
}
}   // namespace f4m_1418e3fd0

// @f4 0x1418e4020
// hkUnionFind::unionRoots   hkunionfind.cpp:128
namespace f4m_1418e4030 {
// addr: 0x1418e4030

template <class T>
class hkArray_1418e4030 {
public:
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkUnionFind_1418e4030 {
public:
    void hkUnionFind_unionRoots(int r1, int r2);
    hkArray_1418e4030<int>& m_parents;
};

// src: reasoned - union-find root merge (parent array stores negative set sizes)
void hkUnionFind_1418e4030::hkUnionFind_unionRoots(int r1, int r2) {
    int& n1 = m_parents[r1];
    int s1 = n1;
    if (r1 < r2) {
        n1 += m_parents[r2];
        m_parents[r2] = r1;
    } else {
        m_parents[r2] += s1;
        m_parents[r1] = r2;
    }
}
}   // namespace f4m_1418e4030

// @f4 0x1418e4090
// hkUnionFind::merge   hkunionfind.cpp:135
namespace f4m_1418e40a0 {
struct IntArrayHolder_1418e40a0 {
    int* data;
};

struct IntSource_1418e40a0 {
    IntArrayHolder_1418e40a0* holder;
};

struct IntTarget_1418e40a0 {
    uint32_t unk00;
    uint32_t unk04;
    int count;
    int unk0c;
};

void hkUnionFind_addEdge(IntTarget_1418e40a0* target, int index, int value);

void hkUnionFind_merge(IntTarget_1418e40a0* target, IntSource_1418e40a0* source)
{
    target->unk0c = 0;
    for (int i = 0; i < target->count; ++i) {
        int value = source->holder->data[i];
        if (value >= 0)
            hkUnionFind_addEdge(target, i, value);
    }
}
}   // namespace f4m_1418e40a0

// @f4 0x1418e4100
// hkUnionFind::collapseTree   hkunionfind.cpp:175
namespace f4m_1418e4110 {
template <typename T>
class hkFixedArray
{
public:
    T* begin() { return m_data; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
};

class hkUnionFind
{
public:
    int collapseTree();

    hkFixedArray<int>& m_parents;
    int m_numNodes;
    unsigned int m_isCollapsed;
    int m_numRoots;
    unsigned int m_isAddingEdges;
};

// src: PC_PDB_2019 0x1418e4110
int hkUnionFind::collapseTree()
{
    if (m_isCollapsed)
    {
        return m_numRoots;
    }

    int numRoots = m_numNodes;
    int* p = m_parents.begin();
    int* end = p + numRoots;
    for (; p != end; ++p)
    {
        if (*p >= 0)
        {
            --numRoots;
            while (m_parents[*p] >= 0)
            {
                *p = m_parents[*p];
            }
        }
    }

    m_isCollapsed = 1;
    m_numRoots = numRoots;
    return numRoots;
}
}   // namespace f4m_1418e4110

// @f4 0x1418e4290
// hkUnionFind::_unionRoots   hkunionfind.cpp:111
namespace f4m_1418e42a0 {
// addr: 0x1418e4030

template <class T>
class hkArray_1418e4030 {
public:
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkUnionFind_1418e4030 {
public:
    void hkUnionFind_unionRoots_2(int r1, int r2);
    hkArray_1418e4030<int>& m_parents;
};

// src: reasoned - union-find root merge (parent array stores negative set sizes)
void hkUnionFind_1418e4030::hkUnionFind_unionRoots_2(int r1, int r2) {
    int& n1 = m_parents[r1];
    int s1 = n1;
    if (r1 < r2) {
        n1 += m_parents[r2];
        m_parents[r2] = r1;
    } else {
        m_parents[r2] += s1;
        m_parents[r1] = r2;
    }
}
}   // namespace f4m_1418e42a0
