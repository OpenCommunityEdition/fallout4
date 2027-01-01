#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x142904a30
// ?getTreeData@ImpTile@Umbra@@QEBA?AVDataArray@2@XZ
namespace f4m_142904a40 {
namespace Umbra
{
int Umbra_KDTree_getLUTSize(int numNodes);

class DataPtr
{
 public:
    unsigned int m_offset;
};

class DataArray
{
 public:
    DataArray(const void* base, DataPtr ptr, int elemSize, int count)
        : m_base(base), m_ptr(ptr), m_elemSize(elemSize), m_count(count)
    {
    }

    const void* m_base;
    DataPtr m_ptr;
    int m_elemSize;
    int m_count;
};

class SerializedTreeData
{
 public:
    DataArray getTreeData(const void* base) const
    {
        return DataArray(base, m_data, 4, getTreeDataDwords());
    }

    int getTreeDataDwords() const
    {
        int numNodes = m_numNodes;
        return ((numNodes * 2 + 31) >> 5) + (Umbra_KDTree_getLUTSize(numNodes) >> 2);
    }

    unsigned int m_nodeWidth : 5;
    unsigned int m_numNodes : 27;
    DataPtr m_data;
};

class ImpTile
{
 public:
    DataArray getTreeData() const;

 private:
    unsigned char m_header[0x18];
    SerializedTreeData m_viewTree;
};

// src: PDB 1.10.155 0x142904a40 (Umbra::ImpTile::getTreeData)
DataArray ImpTile::getTreeData() const
{
    return m_viewTree.getTreeData(this);
}
}
}   // namespace f4m_142904a40

// @f4 0x142904af0
// ?init@?$KDTraversal@V?$TraverseFilter@UNoUserData@Umbra@@@Umbra@@@Umbra@@QEAAXAEBVKDTree@2@AEBVAABB@2@AEBV?$TraverseFilter@UNoUserData@Umbra@@@2@@Z
namespace f4m_142904b00 {
struct Object_142904b00 {
    char pad00[8];
    char member[0x678];  // 008
    bool ready;          // 680
};
void Umbra_KDTraverseStack_init(void* member);

// Runs Umbra_KDTraverseStack_init on the member at +8 and marks the object ready.
void Umbra_KDTraversal_init(Object_142904b00* object)
{
    Umbra_KDTraverseStack_init(object->member);
    object->ready = true;
}
}   // namespace f4m_142904b00

// @f4 0x142904b10
// ?init@?$KDTraversal@VMultiPointTraverse@@@Umbra@@QEAAXAEBVKDTree@2@AEBVAABB@2@AEBVMultiPointTraverse@@@Z
namespace f4m_142904b20 {
uint64_t Umbra_KDTraverseStack_init_2(uint64_t);

uint64_t Umbra_KDTraversal_init_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x8) = value3;
    const uint64_t callResult1 = Umbra_KDTraverseStack_init_2((arg1 + 16));
    *reinterpret_cast<uint8_t*>(arg1 + 0x688) = 1;
    return callResult1;
}
}   // namespace f4m_142904b20

// @f4 0x142904b40
// ?init@?$KDTraverseStack@I@Umbra@@QEAAXAEBVKDTree@2@AEBVAABB@2@@Z
namespace f4m_142904b50 {
// src: reasoned names from the tree data, bounds, and initialization state
struct TreeData
{
    int count;
    const uint8_t* nodes;
    const void* splits;
    const void* leaves;
    const void* lookup;
    const void* auxiliary;
};

struct TreeBounds
{
    float minX;
    float minY;
    float minZ;
    float maxX;
    float maxY;
    float maxZ;
};

union BoundMetadata
{
    float component;
    uint32_t bits;
    struct
    {
        uint8_t level;
        uint8_t axis;
        uint8_t mask;
        uint8_t depth;
    } fields;
};

struct TraversalBound
{
    float x;
    float y;
    float z;
    BoundMetadata metadata;

    void CopyFrom(const TraversalBound& bound)
    {
        x = bound.x;
        y = bound.y;
        z = bound.z;

    }
};

struct TraversalBounds
{
    TraversalBound minimum;
    TraversalBound maximum;
};

struct TreeTraversal
{
    TreeData tree;
    int index;
    TraversalBound minimum;
    TraversalBound maximum;
};

// src: reasoned name for initialization of a tree traversal
void Umbra_KDTraverseStack_init_2(TreeTraversal* traversal, const TreeData& tree, const TreeBounds& bounds)
{
    traversal->index = -1;
    traversal->tree = tree;

    if (tree.count != 0)
    {
        TraversalBounds root;
        const uint8_t axis = *tree.nodes & 3;
        root.minimum.metadata.bits = 0;
        root.maximum.metadata.fields.level = 0;
        root.maximum.metadata.fields.mask = 0x3f;
        root.maximum.metadata.fields.depth = 0;
        root.maximum.metadata.fields.axis = axis;
        root.minimum.x = bounds.minX;
        root.minimum.y = bounds.minY;
        root.minimum.z = bounds.minZ;
        root.maximum.x = bounds.maxX;
        root.maximum.y = bounds.maxY;
        root.maximum.z = bounds.maxZ;
        traversal->minimum.CopyFrom(root.minimum);
        traversal->minimum.metadata.component = root.minimum.metadata.component;
        traversal->maximum.CopyFrom(root.maximum);
        traversal->maximum.metadata.component = root.maximum.metadata.component;
        traversal->index = 0;
    }
}
}   // namespace f4m_142904b50

// @f4 0x142904c10
// ?init@ArrayMapper@Umbra@@AEAAX_K0@Z
namespace f4m_142904c20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int unk28;
};

void Umbra_ArrayMapper_init(UnkObject* self, int value) {
    self->unk28 = value;
}
}   // namespace f4m_142904c20

// @f4 0x142904c20
// ?initialNode@?$TraverseFilter@UNoUserData@Umbra@@@Umbra@@QEBA_NAEBV?$KDTraverseNode@UNoUserData@Umbra@@@2@@Z
namespace f4m_142904c30 {
// Always true (a trivial override).
bool Umbra_TraverseFilter_initialNode()
{
    return true;
}
}   // namespace f4m_142904c30

// @f4 0x142904c30
// ?initialNode@MultiPointTraverse@@QEBA_NAEBV?$KDTraverseNode@I@Umbra@@@Z
namespace f4m_142904c40 {
// An object with a 32-bit value at +0xC.
struct Holder_142904c40
{
	void* unk00;
	int unk08;
	int m_value;  // 0C

	void MultiPointTraverse_initialNode(void* a_argument);
};

void MultiPointTraverse_filterPoints(Holder_142904c40* a_holder, void* a_argument, int a_value);

// Forwarder: the object, the argument and the value at +0xC to MultiPointTraverse_filterPoints.
void Holder_142904c40::MultiPointTraverse_initialNode(void* a_argument)
{
	MultiPointTraverse_filterPoints(this, a_argument, m_value);
}
}   // namespace f4m_142904c40

// @f4 0x142904c40
// ?isEmpty@?$KDTraverseStack@I@Umbra@@QEBA_NXZ
namespace f4m_142904c50 {
bool Umbra_KDTraverseStack_isEmpty(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x30) == 0xffffffffu;
}
}   // namespace f4m_142904c50

// @f4 0x142904c50
// ?isGateOpen@QueryContext@Umbra@@QEAA_NAEBVMappedTile@2@AEBVPortal@2@@Z
namespace f4m_142904c60 {
namespace Umbra
{
    // Private stand-ins; layouts as in QueryState::mapTome (0x142905060). Names: src: reasoned.
    struct ImpTile
    {
        uint8_t unknown000[0x78];
        unsigned int gateIndexOffset;
    };

    struct TileEntry
    {
        uint8_t unknown000[0x10];
        unsigned int gateRemapOffset;
    };

    // src: reasoned
    template <class T> struct DataArray
    {
        const void* m_base;
        unsigned int m_ofs;
        DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
        const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
    };


    // src: PDB 1.10.155 (class name)
    class MappedTile
    {
    public:
        int index;
        int unknown004;
        const TileEntry* entry;
        const ImpTile* tile;
        const char* base;
        int start;
        int nextStart;
        int length;
        int unknown02c;
        // src: reasoned (portal gate index, remapped through the tile entry when there is one)
        int getGate(int idx) const
        {
            const ImpTile* t = tile;
            int gate = DataArray<int>(t, t->gateIndexOffset)[idx];
            return entry ? DataArray<int>(base, entry->gateRemapOffset)[gate] : gate;
        }
    };

    // src: PDB 1.10.155 (class name)
    class Portal
    {
    public:
        uint64_t unknown000;
        unsigned int gates;
    };

    struct QueryState
    {
        uint64_t unknown000[3];
        const uint32_t* gateBits;
        const float* gateCosts;
        // src: reasoned (inline gate-bit test; the bool result is kept for the bytes)
        bool isGateOpen(int gate) const
        {
            bool open = true;
            if (gateBits && gate >= 0)
                open = (gateBits[gate >> 5] & (1u << (gate & 31))) != 0;
            return open;
        }
        uint8_t unknown028[0x88];
        MappedTile mappedTile;
    };

    // src: PDB 1.10.155 (class and method names)
    class QueryContext
    {
    public:
        bool isGateOpen(const MappedTile& mapped, const Portal& portal); // src: PDB 1.10.155

    private:
        QueryState* m_state;
    };

    bool QueryContext::isGateOpen(const MappedTile& mapped, const Portal& portal)
    {
        int count = portal.gates & 0xfff;
        for (int i = 0; i < count; i++)
        {
            int start = portal.gates >> 12;
            int gate = mapped.getGate(start + i);
            if (!m_state->isGateOpen(gate))
                return false;
        }
        return true;
    }
}
}   // namespace f4m_142904c60

// @f4 0x142904d10
// ?isGateOpen@QueryContext@Umbra@@QEAA_NAEBVPortal@2@@Z
namespace f4m_142904d20 {
// Class and method names: src: PDB 1.10.155. Members are private stand-ins by offset
// (layouts as in QueryState::mapTome 0x142905060 and getGateCost 0x1429045d0); src: reasoned.
namespace Umbra
{
	struct ImpTile
	{
		uint8_t unknown000[0x78];
		unsigned int gateIndexOffset;
	};

	struct TileEntry
	{
		uint8_t unknown000[0x10];
		unsigned int gateRemapOffset;
	};

	class MappedTile
	{
	public:
		int index;
		int unknown004;
		const TileEntry* entry;
		const ImpTile* tile;
		const char* base;
		int start;
		int nextStart;
		int length;
		int unknown02c;
	};

	class Portal
	{
	public:
		uint64_t unknown000;
		unsigned int gates;
	};

	struct QueryState
	{
		uint64_t unknown000[3];
		const uint32_t* gateBits;
		const float* gateCosts;
		// src: reasoned (inline gate-bit test; the bool result is kept for the bytes)
		bool isGateOpen(int gate) const
		{
			bool open = true;
			if (gateBits && gate >= 0)
				open = (gateBits[gate >> 5] & (1u << (gate & 31))) != 0;
			return open;
		}
		uint8_t unknown028[0x88];
		MappedTile mappedTile;
	};

	// src: reasoned (Umbra-style "base + byte offset, then index" accessor)
	template <class T> struct DataArray
	{
		const void* m_base;
		unsigned int m_ofs;
		DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
		const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
	};

	class QueryContext
	{
	public:
		bool isGateOpen(const MappedTile& mapped, const Portal& portal);
		bool isGateOpen(const Portal& portal); // src: PDB 1.10.155

	private:
		QueryState* m_state;
	};

	bool QueryContext::isGateOpen(const Portal& portal)
	{
		int count = portal.gates & 0xfff;
		for (int i = 0; i < count; i++)
		{
			int start = portal.gates >> 12;
			const QueryState* state = m_state;
			const MappedTile& mapped = state->mappedTile;
			int gate = DataArray<int>(mapped.tile, mapped.tile->gateIndexOffset)[start + i];
			if (mapped.entry != 0)
				gate = DataArray<int>(mapped.base, mapped.entry->gateRemapOffset)[gate];
			if (!m_state->isGateOpen(gate))
				return false;
		}
		return true;
	}
}
}   // namespace f4m_142904d20

// @f4 0x142905820
// ?traverse@?$KDTraverseStack@I@Umbra@@QEAAXW4KDTraverseEntry@2@@Z
namespace f4m_142905830 {
struct Walker;
void Umbra_KDTraverseStack_pushChildren(Walker* self, unsigned arg, float f, bool flag, int v1, int v2);

struct Segment {
    float from[3];
    int position;
    float to[3];
    char mode;
    unsigned char axis;
    char pad[6];
    int value;
};

extern float DAT_142c4b1a0;

struct SampleBuffer {
    char* data;
    unsigned baseOffset;
    int pad;
    int count;

    float Get(int i) const { return *(float*)(data + baseOffset + i * 4); }
};

struct Walker {
    char head[0x18];
    SampleBuffer samples;
    int current;
    Segment segments[4];

    float Sample() const {
        const Segment& s = segments[current];
        int pos = s.position;
        if (pos < samples.count)
            return samples.Get(pos);
        unsigned a = s.axis;
        return (s.to[a] + s.from[a]) * DAT_142c4b1a0;
    }
    void Advance(unsigned arg);
};

// Umbra_KDTraverseStack_traverse: reasoned name unknown
void Walker::Advance(unsigned arg) {
    if (arg == 0 || segments[current].axis == 3) {
        current--;
        return;
    }
    float f = Sample();
    int v = segments[current].value;
    Umbra_KDTraverseStack_pushChildren(this, arg, f, true, v, v);
}
}   // namespace f4m_142905830
