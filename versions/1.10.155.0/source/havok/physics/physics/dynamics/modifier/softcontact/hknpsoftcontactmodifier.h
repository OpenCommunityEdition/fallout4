#pragma once
#include "havok/source/physics/physics/dynamics/modifier/hknpmodifier.h"

class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpContactJacobian;
struct hknpManifold;
struct hknpManifoldCollisionCache;
struct hknpSolverInfo;
struct hknpStreamContactJacobian;

class hknpSoftContactModifier : public hknpModifier {
public:
    struct SoftContactProperties {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        float m_softContactSeperationVelocity;  // 0x0
        float m_rhsFactor;  // 0x4
        float m_effMassFactor;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual int getEnabledFunctions();
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpModifier::ManifoldCreatedCallbackInput *);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
    virtual void postContactJacobianReused(const hknpSimulationThreadContext &, const hknpSolverInfo &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpManifoldCollisionCache *, hknpStreamContactJacobian *);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext &, const hknpSolverInfo &, const hknpCdBodyBase &, const hknpCdBodyBase &, const hknpManifoldCollisionCache *, const hknpManifold *, hknpContactJacobian *, int);
};
