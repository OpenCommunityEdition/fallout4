#pragma once

class hkQuaternionf;
class hkReferencedObject;
class hkVector4f;
class hkbContext;
class hkbGenerator;
class hkbPhysicsInterface;

class hkbPhysicsUtils {
public:
    static hkbPhysicsInterface * warnPhysicsInterface(hkbPhysicsInterface * context) { return context; }
    static hkbPhysicsInterface * warnPhysicsInterface(const hkbContext & context);
    static hkbPhysicsInterface *requirePhysicsInterface(hkbPhysicsInterface *apHkbPhysicsInterface) { return apHkbPhysicsInterface; }
    static hkbPhysicsInterface * requirePhysicsInterface(const hkbContext &);
    static void applyHardKeyFrame(hkbPhysicsInterface *, const hkVector4f &, const hkQuaternionf &, float, hkReferencedObject *);
    static void computeComVelocity(hkbGenerator *, hkbContext &, const float, const float, hkVector4f &);
    static void computeRadialComVelocity(hkbGenerator *, hkbContext &, const float, const float, const int, const int, float &, float &);
};
