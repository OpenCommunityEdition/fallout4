inline bool BGSLOSQuadGrid::ContainsPoint(const BSTPoint3<int, BSTPointDefaultOps<int> > &arPoint) const {
    return arPoint.x >= MinCorner.x && arPoint.x < MaxCorner.x && arPoint.y >= MinCorner.y && arPoint.y < MaxCorner.y &&
           arPoint.z >= MinCorner.z && arPoint.z < MaxCorner.z;
}
