#pragma once
#include "bscore/bstsingleton.h"

class NavmeshDebugManager;
class NavmeshDebugManagerImpl;

class NavmeshDebugManager : public BSTSingletonSDM<NavmeshDebugManager, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~NavmeshDebugManager();
    NavmeshDebugManager();
    void Update();
    void Activate();
    void Deactivate();
    bool QActive() const;
private:
    NavmeshDebugManagerImpl *pImpl;
};
