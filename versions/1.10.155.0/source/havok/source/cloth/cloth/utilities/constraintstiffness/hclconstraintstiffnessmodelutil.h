#pragma once

class hclClothInstance;
class hclConstraintSet;
class hclSimClothInstance;

class hclConstraintStiffnessModelUtil {
public:
    enum Type {
        NONE = 1,
        DEFAULT,
        CUSTOM,
    };
    static float getStiffness(const hclConstraintSet *, hclConstraintStiffnessModelUtil::Type, int, int, float, float);
    static void setStiffnessModel(hclClothInstance *, hclConstraintStiffnessModelUtil::Type, float, float);
    static void setStiffnessModel(hclSimClothInstance *, hclConstraintStiffnessModelUtil::Type, float, float);
};
