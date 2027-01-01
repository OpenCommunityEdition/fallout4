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
    Devisualizer() {}
    static void Run(NiAVObject *apObject);
    BSVisit::BSVisitControl operator()(NiAVObject *apObj);
};

class ToggleSceneGeometryVisibility {
public:
    ToggleSceneGeometryVisibility(bool abHide) : bHide(abHide) {}
    static void Run(NiAVObject *apObject, bool abHide);
    BSVisit::BSVisitControl operator()(BSGeometry *apGeom);
    bool bHide;
};

class Visualizer {
public:
    virtual ~Visualizer();
private:
    virtual bool TestNode(NiNode *apNode) const;
    Visualizer(BSNodeVisualization::Visualizer &);
public:
    Visualizer(float afScale, bool abBones, bool abWireframe);
    BSVisit::BSVisitControl operator()(NiNode *apNode);
    static void Run(NiAVObject *apObject, BSNodeVisualization::Visualizer &arVisitor);
    static void CreateAxisObject(NiPointer<NiAVObject> &arObject, float afScale);
private:
    void AddAxis(NiNode *apNode);
    void GetAnAxisObject(NiPointer<NiAVObject> &arObject);
    void AddBones(NiNode *apNode);
    BSNodeVisualization::Visualizer & operator=(const BSNodeVisualization::Visualizer &);
    NiPointer<NiAVObject> spAxisObject;
    float fScale;
    bool bBones;
    bool bWireframe;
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
    virtual bool TestNode(NiNode *apNode) const;
};

class MatchingNodeVisualizer : public BSNodeVisualization::Visualizer {
public:
    MatchingNodeVisualizer(const char *apString, float afScale);
    unsigned int QCount() const { return uiCount; }
private:
    virtual bool TestNode(NiNode *apNode) const;
    const char *pString;
    unsigned int uiCount;
};

}  // namespace BSNodeVisualization
