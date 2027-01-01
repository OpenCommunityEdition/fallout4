#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>


// 1.10.163: 0x142914be0
namespace f4m_142914be0 {
namespace Umbra
{
	struct BlockRect
	{
		uint8_t minX;
		uint8_t minY;
		uint8_t maxX;
		uint8_t maxY;

		BlockRect() : minX(0), minY(0), maxX(0), maxY(0) {}
	};

	class BlockRasterBuffer
	{
	public:
		BlockRect bounds;
		void* pixels;

		void reset()
		{
			bounds = BlockRect();
			pixels = 0;
		}
	};

	class RasterBufferAllocator
	{
	public:
		void FUN_142924d30(BlockRasterBuffer& buffer);
	};

	template <class T, class Index>
	class SinglyLinkedList
	{
	public:
		T* items;
		Index& head;

		SinglyLinkedList(T* items_, Index& head_) : items(items_), head(head_) {}

		Index pop()
		{
			Index idx = head;
			if (idx != 0)
				head = items[idx].next;
			return idx;
		}
	};

	class PortalCuller
	{
	public:
		class CellData
		{
		public:
			uint16_t next;
			uint16_t prev;
			uint16_t handle;
			uint16_t flags;
			BlockRasterBuffer buffer;
		};

		// src: reasoned (Umbra::PortalCuller from 0x142914b90 freeCellBuffer, CellData from 0x142915f70;
		// pops a ready cell, finalizes it, releases its raster buffer, and reclaims its slot)
		uint16_t reclaimReadyCell();

		void FUN_1429123c0(uint16_t index);

		uint8_t unk000[0x140];
		RasterBufferAllocator* m_bufferAllocator;
		uint8_t unk148[0x860];
		CellData* m_cells;
		uint16_t m_freeList;
		uint16_t m_readyList;
		uint8_t unk9B4[0x2CC];
		uint16_t m_cellMap[0x7FF];
		uint16_t m_rootCell;
		int32_t m_pendingCount;
		uint8_t unk1C84[0x0C];
		int32_t m_readyCount;
	};

	// src: reasoned (Umbra::PortalCuller::reclaimReadyCell)
	uint16_t PortalCuller::reclaimReadyCell()
	{
		uint16_t index = SinglyLinkedList<CellData, uint16_t>(m_cells, m_readyList).pop();
		if (index != 0)
		{
			--m_readyCount;
			FUN_1429123c0(index);
			CellData& cell = m_cells[index];
			m_bufferAllocator->FUN_142924d30(cell.buffer);
			cell.buffer.reset();
			m_cellMap[m_cells[index].handle] = index;
		}
		return index;
	}
}
}   // namespace f4m_142914be0
