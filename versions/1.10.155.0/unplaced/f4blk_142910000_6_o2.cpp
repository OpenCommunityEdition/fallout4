#include "f4_common.h"
#include <xmmintrin.h>
#include <algorithm>
#include <math.h>
#include <emmintrin.h>


// 1.10.163: 0x142916410
namespace f4m_142916410 {
// src: PDB 1.10.155 (function name, class names)
// The layouts below are the smallest stand-ins this function touches; they are not proven against the full types.
namespace Umbra
{
	template <class T>
	T& field(void* base, size_t offset);

	template <class T, class Index>
	class DoublyLinkedList
	{
	public:
		T* m_links;
		Index* m_first;

		T& at(Index index) { return field<T>(m_links, size_t(T::stride) * index); }

		void remove(Index item)
		{
			T& node = at(item);
			at(node.prev).next = node.next;
			at(node.next).prev = node.prev;
		}

		Index removeFirst()
		{
			Index item = *m_first;
			if (item)
				remove(item);
			return item;
		}


	};

	// Only a prefix of each record is known. Strides are in bytes.
	template <class T>
	T& field(void* base, size_t offset)
	{
		return *reinterpret_cast<T*>(static_cast<unsigned char*>(base) + offset);
	}

	struct RelativeOffset
	{
		unsigned int m_offset;
		bool isNull() const { return m_offset == 0; }
		RelativeOffset operator+(unsigned int bytes) const { RelativeOffset result = { m_offset + bytes }; return result; }
	};

	struct Range
	{
		unsigned int start;
		unsigned int count;
	};

	typedef int PlaneValues[4];

	// Cell bounds packed relative to the tile's bounds (unpacked by PackedAABB::unpack).
	struct PackedAABB
	{
		unsigned short mn[3];
		unsigned short mx[3];
	};

	class PortalCuller
	{
	public:
		class CellData
		{
		public:
			enum { stride = 24 };
			unsigned short prev;
			unsigned short next;
			unsigned short portal;
		};

		// One cell of the tile's cell table: 36 bytes, copied whole (as in ImpTile::getPortalDataSize and CellGraphTraversal::cellBounds).
		// portals, bitIndex and bounds are read elsewhere in the game; objects and flags are named stand-ins (never read in this build).
		struct CellNode
		{
			Range portals;
			Range objects;
			unsigned int bitIndex;
			unsigned int flags;
			PackedAABB bounds;
			Range getPortals() const
			{
				return portals;
			}
		};

		struct PortalEntry
		{
			enum { stride = 16 };
			unsigned int flags;
			unsigned short distance;
			unsigned short target;
		};

	private:
		// src: PDB 1.10.155 (function name)
		unsigned short nextCellToProcess(DoublyLinkedList<CellData, unsigned short>& list);

		CellData* cells() { return field<CellData*>(this, 0x9a8); }
		unsigned short* states() { return reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0xc80); }
		char* entryBlock() { return field<char*>(this, 0xb68); }
		int& budget() { return field<int>(this, 0x1c80); }
		void* m_context;
		void* m_settings;
	};

	unsigned short PortalCuller::nextCellToProcess(DoublyLinkedList<CellData, unsigned short>& list)
	{
		unsigned short cell = list.removeFirst();
		if (!cell)
			return 0;

		--budget();
		int currentCell = field<int>(this, 0xb78);
		if (budget())
		{
			int remaining = budget();
			for (;;)
			{
				const size_t cellOffset = size_t(CellData::stride) * cell;
				int index = field<CellData>(cells(), cellOffset).portal;
				CellNode info = *(const CellNode*)(field<const char*>(this, 0xbe8) + static_cast<ptrdiff_t>(index) * field<int>(this, 0xc08));
				Range r = info.getPortals();
				RelativeOffset offset = field<RelativeOffset>(entryBlock(), 0x3c) + r.start * PortalEntry::stride;
				int count = r.count;
				const PortalEntry* portal = offset.isNull() ? 0 : (const PortalEntry*)(entryBlock() + offset.m_offset);
				if (!portal)
					count = 0;
				_mm_prefetch((const char*)portal, _MM_HINT_T0);

				bool found = false;
				while (count)
				{
					count--;
					const PortalEntry* current = portal;
					portal = reinterpret_cast<const PortalEntry*>(reinterpret_cast<const char*>(portal) + PortalEntry::stride);
					_mm_prefetch((const char*)portal, _MM_HINT_T0);
					unsigned int flags = current->flags;
					bool enabled = !((flags >> 28) & 1);
					if (!enabled)
						break;
					if ((int)(flags & 0x3FFFFFF) != currentCell)
						break;

					int bits = flags >> 29;
					int plane = (bits >> 1) & 3;
					int side = bits & 1;
					bool changed;
					if (!field<unsigned char>(m_settings, 0x561))
					{
						side--;
						changed = ((field<PlaneValues>(this, 0xb10)[plane] - current->distance) ^ side) - side > field<PlaneValues>(this, 0xb20)[plane];
					}
					else
						changed = side != field<PlaneValues>(this, 0x14c)[static_cast<unsigned int>(plane)];

					bool forced = (flags >> 27) & 1;
					if (!changed && !forced)
						continue;
					int target = current->target;
					if ((states()[target] & 0xC000) != 0x8000)
						continue;

					CellData& head = list.at(0);
					CellData& queued = list.at(cell);
					queued.prev = head.prev;
					queued.next = 0;
					list.at(head.prev).next = cell;
					head.prev = cell;
					CellData& currentNode = field<CellData>(cells(), cellOffset);
					states()[currentNode.portal] = cell | 0xC000;
					cell = states()[target] & 0x3FFF;
					list.remove(cell);
					int& visited = field<int>(field<void*>(m_context, 0x68), 0x10);
					visited = std::max(visited, 0) + 1;
					found = true;
					break;
				}
				if (!found || !--remaining)
					break;
			}
		}

		for (unsigned short index = *list.m_first; index; index = list.at(index).prev)
		{
			unsigned short& state = states()[field<CellData>(cells(), size_t(CellData::stride) * index).portal];
			if ((state & 0xC000) == 0x8000)
				break;
			state = index | 0x8000;
		}
		return cell;
	}
}
}   // namespace f4m_142916410
