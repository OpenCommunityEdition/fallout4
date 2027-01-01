#pragma once
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bsnavmeshportal.h"

class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct BSNavmeshEdgeExtraInfo;

struct BSNavmeshEdgeExtraInfo {
    BSNavmeshEdgeExtraInfo(const BSNavmeshEdgeExtraInfo & aInfo);
    BSNavmeshEdgeExtraInfo();
    BSNavmeshEdgeExtraInfo & operator=(const BSNavmeshEdgeExtraInfo & aInfo) {
        eType = aInfo.eType;
        Portal.OtherMeshID = aInfo.Portal.OtherMeshID;
        Portal.sTriangle = aInfo.Portal.sTriangle;
        Portal.EdgeIndex = aInfo.Portal.EdgeIndex;
        return *this;
    }
    void Clear();
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    void FixupNumericID(BSPathingNumericIDVisitor & arVisitor);
    EDGE_EXTRA_INFO_TYPE eType;  // 0x0
    BSNavmeshTriangleEdgePortal Portal;  // 0x4
};
