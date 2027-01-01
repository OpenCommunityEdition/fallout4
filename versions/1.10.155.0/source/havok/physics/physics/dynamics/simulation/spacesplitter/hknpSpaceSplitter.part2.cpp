#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417773b0
// hknpSpaceSplitter::scheduleLinks   hknpspacesplitter.cpp:69
namespace f4m_1417773c0 {
extern void hkBitFieldBase_setSizeAndFill(void *self, int startBit, int numNewBits,
                          int fillValue);
struct OccupiedCells {
  hkArray<unsigned> words;
  int numBits;
  OccupiedCells(int n) : numBits(0) { hkBitFieldBase_setSizeAndFill(this, 0, n, 0); }
  int get(int index) const {
    return (words[hkLong(index) >> 5] >> (index & 31)) & 1;
  }
  void set(int index) { words[hkLong(index) >> 5] |= 1u << (index & 31); }
};
class hknpSpaceSplitter {
public:
  struct Link {
    unsigned char m_cellA, m_cellB;
  };
  static void scheduleLinks(int numCells, int numLinks, Link *sortedLinks,
                            Link *outLinks);
};

// src: PC_PDB_2019 0x1417773c0
void hknpSpaceSplitter::scheduleLinks(int numCells, int numLinks,
                                      Link *sortedLinks, Link *outLinks) {
  int numSlots = numCells / 2;
  int numRounds = numCells + 1;
  OccupiedCells ocBits(numCells * numRounds);
  hkArray<int> nextFree;
  nextFree.setSize(numRounds);
  for (int i = 0; i < nextFree.getSize(); ++i)
    nextFree[i] = 0;
  for (int i = 0; i < numLinks; ++i) {
    const Link &link = sortedLinks[i];
    int lastRound = -1;
    for (int round = 0; round < numRounds; ++round) {
      if (nextFree[round] >= numSlots)
        continue;
      lastRound = round;
      int cellA = round * numCells + link.m_cellA;
      int cellB = round * numCells + link.m_cellB;
      if (!ocBits.get(cellA) && !ocBits.get(cellB)) {
        outLinks[round * numSlots + nextFree[round]++] = link;
        ocBits.set(cellA);
        ocBits.set(cellB);
        goto placed;
      }
    }
    {
      int round = lastRound;
      int cellA = round * numCells + link.m_cellA;
      int cellB = round * numCells + link.m_cellB;
      outLinks[round * numSlots + nextFree[round]++] = link;
      ocBits.set(cellA);
      ocBits.set(cellB);
    }
  placed:;
  }
}
}   // namespace f4m_1417773c0
