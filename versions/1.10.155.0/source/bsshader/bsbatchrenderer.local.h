#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSRenderPass;
class NiCamera;

namespace {

struct RenderPassDepthSortFunctor {
private:
    RenderPassDepthSortFunctor(const RenderPassDepthSortFunctor &);
public:
    RenderPassDepthSortFunctor(const NiCamera *, bool);
    ~RenderPassDepthSortFunctor();
    int operator()(const BSRenderPass *, const BSRenderPass *) const;
private:
    const RenderPassDepthSortFunctor & operator=(const RenderPassDepthSortFunctor &);
    NiPoint3 kViewDir;  // 0x0
    bool bSortByClosestPoint;  // 0xc
};

}  // namespace
