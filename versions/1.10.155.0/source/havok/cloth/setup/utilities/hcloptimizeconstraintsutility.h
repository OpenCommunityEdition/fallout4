#pragma once

class hclClothData;
class hclSimClothData;

class hclOptimizeConstraintsUtility {
public:
    enum LinkOptimizationMethod {
        REORDER_LINKS_BY_DISTANCE,
        REORDER_LINKS_BY_RANDOMIZATION,
    };
    static void optimizeLinkOrdering(hclSimClothData *, LinkOptimizationMethod);
    static void optimizeLinkOrdering(hclClothData *, LinkOptimizationMethod);
};
