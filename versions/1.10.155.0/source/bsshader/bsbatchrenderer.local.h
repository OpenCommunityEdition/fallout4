#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSRenderPass;
class NiCamera;

namespace `anonymous-namespace' {

struct RenderPassDepthSortFunctor {
private:
    RenderPassDepthSortFunctor(const `anonymous-namespace'::RenderPassDepthSortFunctor &);
public:
    RenderPassDepthSortFunctor(const NiCamera *, bool);
    ~RenderPassDepthSortFunctor();
    int operator()(const BSRenderPass *, const BSRenderPass *) const;
private:
    const `anonymous-namespace'::RenderPassDepthSortFunctor & operator=(const `anonymous-namespace'::RenderPassDepthSortFunctor &);
    NiPoint3 kViewDir;  // 0x0
    bool bSortByClosestPoint;  // 0xc
};

}  // namespace `anonymous-namespace'
