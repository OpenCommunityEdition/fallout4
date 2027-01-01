#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/gamebryoenums.h"

class BSGeometry;
class NiAVObject;
class NiNode;
namespace BSNodeVisualization { class Visualizer; }

namespace BSNodeVisualization {

class Devisualizer {
public:
    Devisualizer();
    static void Run(NiAVObject * apObject);
    BSVisit::BSVisitControl operator()(NiAVObject * apObj);
};

class ToggleSceneGeometryVisibility {
public:
    ToggleSceneGeometryVisibility(bool abHide);
    static void Run(NiAVObject * apObject, bool abHide);
    BSVisit::BSVisitControl operator()(BSGeometry * apGeom);
    bool bHide;  // 0x0
};

class Visualizer {
public:
    virtual ~Visualizer();
private:
    virtual bool TestNode(NiNode * apNode) const;
    Visualizer(BSNodeVisualization::Visualizer &);
public:
    Visualizer(float afScale, bool abBones, bool abWireframe);
    BSVisit::BSVisitControl operator()(NiNode * apNode);
    static void Run(NiAVObject * apObject, BSNodeVisualization::Visualizer & arVisitor);
    static void CreateAxisObject(NiPointer<NiAVObject> & arObject, float afScale);
private:
    void AddAxis(NiNode * apNode);
    void GetAnAxisObject(NiPointer<NiAVObject> & arObject);
    void AddBones(NiNode * apNode);
    BSNodeVisualization::Visualizer & operator=(const BSNodeVisualization::Visualizer &);
    NiPointer<NiAVObject> spAxisObject;  // 0x8
    float fScale;  // 0x10
    bool bBones;  // 0x14
    bool bWireframe;  // 0x15
};

class AllNodeVisualizer : public BSNodeVisualization::Visualizer {
public:
    AllNodeVisualizer(float afScale);
private:
    virtual bool TestNode(NiNode *) const;
};

class AllBoneVisualizer : public BSNodeVisualization::Visualizer {
public:
    AllBoneVisualizer(float afScale, bool abWireframe);
private:
    virtual bool TestNode(NiNode * apNode) const;
};

class MatchingNodeVisualizer : public BSNodeVisualization::Visualizer {
public:
    MatchingNodeVisualizer(const char * apString, float afScale);
    unsigned int QCount() const;
private:
    virtual bool TestNode(NiNode * apNode) const;
    const char * pString;  // 0x18
    unsigned int uiCount;  // 0x20
};

}  // namespace BSNodeVisualization
