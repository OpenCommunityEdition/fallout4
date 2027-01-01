#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/dispatch/hkpcollisiondispatcher.h"

void hkpRegisterAlternateShapeTypes(hkpCollisionDispatcher *apCollisionDispatcher) {
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::SPHERE, hkcdShapeType::CONVEX);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::TRIANGLE, hkcdShapeType::CONVEX);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::BOX, hkcdShapeType::CONVEX);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::CAPSULE, hkcdShapeType::CONVEX);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::CYLINDER, hkcdShapeType::CONVEX);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::CONVEX_VERTICES, hkcdShapeType::CONVEX);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::CONVEX_TRANSLATE, hkcdShapeType::CONVEX);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::CONVEX_TRANSFORM, hkcdShapeType::CONVEX);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::CONVEX_PIECE, hkcdShapeType::CONVEX);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::TRIANGLE_COLLECTION, hkcdShapeType::COLLECTION);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::LIST, hkcdShapeType::COLLECTION);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::EXTENDED_MESH, hkcdShapeType::COLLECTION);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::COMPRESSED_MESH, hkcdShapeType::COLLECTION);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::TRI_SAMPLED_HEIGHT_FIELD_COLLECTION, hkcdShapeType::COLLECTION);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::MOPP, hkcdShapeType::BV_TREE);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::STATIC_COMPOUND, hkcdShapeType::BV_TREE);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::BV_COMPRESSED_MESH, hkcdShapeType::BV_TREE);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::TRI_SAMPLED_HEIGHT_FIELD_BV_TREE, hkcdShapeType::BV_TREE);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::CONVEX, hkcdShapeType::SPHERE_REP);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::PLANE, hkcdShapeType::HEIGHT_FIELD);
    apCollisionDispatcher->registerAlternateShapeType(hkcdShapeType::SAMPLED_HEIGHT_FIELD, hkcdShapeType::HEIGHT_FIELD);
}
