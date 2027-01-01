#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bsgeometryconstructor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/visualize/hkdebugdisplayhandler.h"

class BSGeometry;
class BSTArrayHeapAllocator;
class NiNode;
class NiUpdateData;
class bhkWorld;
class hkBool;
class hkDisplayGeometry;
class hkMatrix4f;
class hkTransformf;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class hkArrayBase;

namespace `anonymous-namespace' {

class BSFrameLocalGeometry : public NiNode {
public:
    BSFrameLocalGeometry();
    virtual void UpdateDownwardPass(NiUpdateData &, unsigned int);
    BSGeometryConstructor & QFrameGeomConstructor();
    void AddGeometry(BSGeometry &);
private:
    BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator> PreConstructedGeomA;  // 0x140
    BSGeometryConstructor FrameGeomConstructor;  // 0x158
    NiPointer<NiNode> spConstructedGeom;  // 0x1b0
};

class bhkDebugDisplayHandler : public hkDebugDisplayHandler {
public:
    bhkDebugDisplayHandler(const bhkWorld *);
    void SetDisplayNode(NiNode *);
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry *> &, const hkTransformf &, unsigned __int64, int, unsigned __int64, hkGeometry::GeometryType);
    virtual hkResult addGeometryInstance(unsigned __int64, const hkTransformf &, unsigned __int64, int, unsigned __int64);
    virtual hkResult updateGeometryVerts(unsigned __int64, const hkArray<hkVector4f, hkContainerHeapAllocator> &, int);
    virtual hkResult setGeometryPickable(hkBool, unsigned __int64, int);
    virtual hkResult setGeometryVisibility(int, bool, unsigned __int64, int);
    virtual hkResult setGeometryColor(unsigned int, unsigned __int64, int);
    virtual hkResult setGeometryTransparency(float, unsigned __int64, int);
    virtual hkResult updateGeometry(const hkMatrix4f &, unsigned __int64, int);
    virtual hkResult updateGeometry(const hkTransformf &, unsigned __int64, int);
    virtual hkResult skinGeometry(unsigned __int64 *, int, const hkMatrix4f *, int, const hkMatrix4f &, int);
    virtual hkResult removeGeometry(unsigned __int64, int, unsigned __int64);
    virtual hkResult updateCamera(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, float, float, const char *);
    virtual hkResult displayPoint(const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayLine(const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayText(const char *, unsigned int, int, int);
    virtual hkResult display3dText(const char *, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayPoint2d(const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayLine2d(const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayTriangle2d(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayText2d(const char *, const hkVector4f &, float, unsigned int, int, int);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry *> &, unsigned int, int, int);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry *> &, const hkTransformf &, unsigned int, int, int);
    virtual hkResult sendMemStatsDump(const char *, int);
    virtual hkResult holdImmediate();
    NiNode * QDisplayNode() const;
    const bhkWorld * QDisplayWorld() const;
private:
    BSTHashMap<unsigned __int64, NiPointer<NiNode>, BSTDefaultScatterTable> IdToGeometryM;  // 0x8
    NiPointer<NiNode> spDisplayNode;  // 0x38
    NiPointer<BSFrameLocalGeometry> spFrameGeometry;  // 0x40
    const bhkWorld * pDisplayWorld;  // 0x48
};

}  // namespace `anonymous-namespace'
