#pragma once

class hclClothInstance;
class hclCollidable;
class hclWorld;

class hclWorldListener {
public:
    virtual ~hclWorldListener();
    virtual void clothAddedCallback(hclClothInstance *) {}
    virtual void clothRemovedCallback(hclClothInstance *) {}
    virtual void collidableAddedCallback(const hclCollidable *) {}
    virtual void collidableRemovedCallback(const hclCollidable *) {}
    virtual void preSimulationCallback(hclWorld *, float) {}
    virtual void postSimulationCallback(hclWorld *, float) {}
};
