#include "bscore/bsassert.h"
#include "bscore/bsthashmaputils.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bsprecomputednavmeshinfopath.h"

BSPrecomputedNavmeshInfoPathMap::INavmeshInfoVisitor::~INavmeshInfoVisitor() {}

const BSTArray<const BSNavmeshInfo *> *BSPrecomputedNavmeshInfoPathMap::GetPrecomputedPath(unsigned int auiStartIndex, unsigned int auiGoalIndex) const {
    unsigned int uiarrayIndex = GetPrecomputedPathIndex(auiStartIndex, auiGoalIndex);
    if (uiarrayIndex < AllPaths.QSize())
        return AllPaths[uiarrayIndex];
    BSASSERT(192, false, "Invalid navmesh info index for the map");
    return nullptr;
}

unsigned int BSPrecomputedNavmeshInfoPathMap::GetPrecomputedPathIndex(unsigned int auiStartIndex, unsigned int auiGoalIndex) const {
    BSASSERT(204, auiStartIndex < InfoToIndexMap.QSize(), "Invalid start index");
    BSASSERT(205, auiGoalIndex < InfoToIndexMap.QSize(), "Invalid goal index");
    return InfoToIndexMap.QSize() * auiStartIndex + auiGoalIndex;
}

bool BSPrecomputedNavmeshInfoPathMap::Invariant() const { return AllPaths.QSize() == InfoToIndexMap.QSize() * InfoToIndexMap.QSize(); }

void BSPrecomputedNavmeshInfoPathMap::ForEachNavmeshInfo(INavmeshInfoVisitor &arVisitor) const { BSContainer::ForEachKey(InfoToIndexMap, arVisitor); }

namespace BSPathingStream {

bool Trait<BSTArray<const BSNavmeshInfo *> *>::Write(BSPathingStreamWrite &arStream, BSTArray<const BSNavmeshInfo *> *const &arpVal) {
    bool bWritten = arpVal != nullptr;
    if (bWritten)
        arStream.Write(*arpVal);
    else
        arStream.Write(BSTArray<const BSNavmeshInfo *>());
    return bWritten;
}

#ifndef BETAVERSION
bool Trait<BSTArray<const BSNavmeshInfo *> *>::Read(BSPathingStreamRead &arStream, BSTArray<const BSNavmeshInfo *> *&arVal) {
    arVal = new BSTArray<const BSNavmeshInfo *>();
    arStream.Read(*arVal);
    if (arVal->QEmpty()) {
        BSWARNING(WARN_PATHFINDING, "Missing Precomputed Path Detected. This can be caused by a road marker sitting on an un-finalized navmesh. This will result in high level path searches taking longer in game.");
        delete arVal;
        arVal = nullptr;
    } else {
        bool bpathValid = true;
        for (unsigned int i = 0; bpathValid && i < arVal->QSize(); ++i)
            bpathValid = arVal->GetAt(i) != nullptr;
        if (!bpathValid) {
            BSWARNING(WARN_PATHFINDING, "Invalid Navmesh Info found in Precomputed Path. This will result in high level path searches taking longer in game.");
            delete arVal;
            arVal = nullptr;
        }
    }
    return true;
}
#endif

}  // namespace BSPathingStream
