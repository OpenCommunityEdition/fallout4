#pragma once

class hknpDeactivatedIsland;

namespace {

struct CompareIslands {
    unsigned int operator()(hknpDeactivatedIsland *, hknpDeactivatedIsland *);
};

}  // namespace
