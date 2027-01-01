#include "f4_common.h"
#include <math.h>

// @f4 0x14073aa80
// BSTerrainEffect::BoneAdjustment::SampleOrientation   bsterraineffect.cpp:165
namespace f4m_14073aa90 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 cross(const NiPoint3 &p) const {
        return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
    }
    void unitize() {
        float square = y * y;
        square += x * x;
        square += z * z;
        float length = sqrtf(square);
        if (length > 1e-6f) {
            float scale = 1.0f / length;
            x *= scale;
            y *= scale;
            z *= scale;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};

struct __declspec(align(16)) NiMatrix3 {
    float entry[3][4];
    NiPoint3 rotate(const NiPoint3 &p) const {
        return NiPoint3(entry[1][0] * p.y + entry[0][0] * p.x + entry[2][0] * p.z,
                        entry[1][1] * p.y + entry[0][1] * p.x + entry[2][1] * p.z,
                        entry[1][2] * p.y + entry[0][2] * p.x + entry[2][2] * p.z);
    }
};

extern const NiPoint3 NiPoint3_UNIT_Z, NiPoint3_ZERO;
struct Terrain;
extern Terrain* tes_f;
bool TES_GetLandNormal(Terrain*, const NiPoint3&, NiPoint3&, NiPoint3&);
struct SceneObject {
    char transformData[160];
    NiPoint3 position;
};
struct Alignment {
    NiMatrix3 rotation;
    SceneObject* object;
};
void NiMatrix3_MakeRotation(NiMatrix3*, float, float, float, float);

void BSTerrainEffect_BoneAdjustment_SampleOrientation(Alignment* alignment, const NiMatrix3& basis) {
    NiPoint3 surface, normal;
    TES_GetLandNormal(tes_f, alignment->object->position, surface, normal);
    NiPoint3 direction = basis.rotate(normal);
    NiPoint3 axis = direction.cross(NiPoint3_UNIT_Z);
    axis.unitize();
    if (axis.x != NiPoint3_ZERO.x || axis.y != NiPoint3_ZERO.y || axis.z != NiPoint3_ZERO.z) {
        float dot = direction.x * NiPoint3_UNIT_Z.x;
        dot += direction.y * NiPoint3_UNIT_Z.y;
        dot += direction.z * NiPoint3_UNIT_Z.z;
        float angle = dot > -1.0f ? (dot < 1.0f ? acosf(dot) : 0.0f) : 3.14159274f;
        NiMatrix3_MakeRotation(&alignment->rotation, angle, axis.x, axis.y, axis.z);
    }
}
}   // namespace f4m_14073aa90

// @f4 0x14073d130
// `anonymous namespace'::PhysicsWorldHandler::AddToWorld   bsterraineffect.cpp:53
namespace f4m_14073d140 {
struct Point3_14073d140 {
    float x;
    float y;
    float z;

    bool operator==(const Point3_14073d140& other) const { return x == other.x && y == other.y && z == other.z; }
};

struct Vector4_14073d140 {
    Vector4_14073d140(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    float x;
    float y;
    float z;
    float w;
};

// The body's id, returned by value.
struct Unknown14073d140Id {
    ~Unknown14073d140Id() {}

    uint32_t value;
};

struct Unknown14073d140World;
class Unknown14073d140Body {
public:
    Unknown14073d140Id bhkNPCollisionObject_GetBodyId();
};
struct Unknown14073d140Entity;

extern Point3_14073d140 NiPoint3_ZERO;
extern float fBS2HkScaleSC;
extern Vector4_14073d140 DAT_143828640;

void bhkWorld_AddObjects(Unknown14073d140World* world, Unknown14073d140Entity* entity, bool arg2, bool arg3, uint32_t arg4, bool arg5, void* arg6);
Unknown14073d140Body* bhkNPCollisionObject_GetbhkNPCollisionObject(Unknown14073d140Entity* entity);
bool bhkNPCollisionObject_IsTrigger(Unknown14073d140Body* body);
void bhkNPCollisionObject_SetLinearVelocity(Unknown14073d140Body* body, const Vector4_14073d140* linear);
void bhkNPCollisionObject_SetAngularVelocity(Unknown14073d140Body* body, const Vector4_14073d140* angular);

class Unknown14073d140 {
public:
    uint64_t unk00;
    Unknown14073d140World* unk08;
    uint32_t unk10;

    void PhysicsWorldHandler_AddToWorld(Unknown14073d140Entity* entity, const Point3_14073d140* linear, const Point3_14073d140* angular);
};

// Sets the entity's linear and angular velocity, scaled to the physics world.
void Unknown14073d140::PhysicsWorldHandler_AddToWorld(Unknown14073d140Entity* entity, const Point3_14073d140* linear, const Point3_14073d140* angular)
{
    if (!unk08) {
        return;
    }
    bhkWorld_AddObjects(unk08, entity, true, true, unk10, true, nullptr);
    Unknown14073d140Body* body = bhkNPCollisionObject_GetbhkNPCollisionObject(entity);
    if (!body) {
        return;
    }
    if (body->bhkNPCollisionObject_GetBodyId().value == 0x7fffffff) {
        return;
    }
    if (bhkNPCollisionObject_IsTrigger(body)) {
        return;
    }
    if (*linear == NiPoint3_ZERO && *angular == NiPoint3_ZERO) {
        bhkNPCollisionObject_SetLinearVelocity(body, &DAT_143828640);
    } else {
        float scale = fBS2HkScaleSC;
        Vector4_14073d140 linearScaled(linear->x * scale, linear->y * scale, linear->z * scale, 0.0f);
        Vector4_14073d140 angularScaled(angular->x * scale, angular->y * scale, angular->z * scale, 0.0f);
        bhkNPCollisionObject_SetLinearVelocity(body, &linearScaled);
        bhkNPCollisionObject_SetAngularVelocity(body, &angularScaled);
    }
}
}   // namespace f4m_14073d140
