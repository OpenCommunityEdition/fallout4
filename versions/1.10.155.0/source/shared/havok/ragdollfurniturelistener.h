#pragma once
#include "bscore/bstsingleton.h"
#include "havok/source/physics/physics/dynamics/modifier/hknpmodifier.h"

class NiAVObject;
class RagdollFurnitureModifier;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpManifold;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class RagdollFurnitureModifier : public hknpModifier, public BSTSingletonSDM<RagdollFurnitureModifier, BSTSingletonSDMOpStaticBuffer> {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual int getEnabledFunctions();
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
    void SetRagdollInFurnitureForScene(NiAVObject & arObject, bool abInFurniture);
};
