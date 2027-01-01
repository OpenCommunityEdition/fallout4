#pragma once
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSNavmeshInfo;
class BSPathingLocation;
class IStaticAvoidNodeManager;
struct StaticAvoidNode;
template <class T> class BSScrapArray;

struct StaticAvoidNode {
    enum FLAGS {
        OBSTACLE = 1,
    };
    NiPoint3 Location;  // 0x0
    float fRadius;  // 0xc
    unsigned int uiFlags;  // 0x10
};

class IStaticAvoidNodeManager : public BSTSingletonExplicit<IStaticAvoidNodeManager> {
public:
    virtual ~IStaticAvoidNodeManager();
    virtual void AddAvoidNode(BSPathingLocation &, float, unsigned int) = 0;
    virtual bool RemoveAvoidNode(BSPathingLocation &, float, unsigned int) = 0;
    virtual void GetAvoidNodesForNavmesh(const BSNavmeshInfo &, BSScrapArray<StaticAvoidNode> &) = 0;
private:
    IStaticAvoidNodeManager(const IStaticAvoidNodeManager &);
public:
    IStaticAvoidNodeManager() {}
private:
    const IStaticAvoidNodeManager & operator=(const IStaticAvoidNodeManager &);
};
