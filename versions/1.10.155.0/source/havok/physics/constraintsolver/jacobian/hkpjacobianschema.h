#pragma once

class hkpJacobianSchema;
template <class T, class U> class hkEnum;

class hkpJacobianSchema {
public:
    enum SchemaType {
        SCHEMA_TYPE_END,
        SCHEMA_TYPE_HEADER,
        SCHEMA_TYPE_GOTO,
        SCHEMA_TYPE_SHIFT_SOLVER_RESULTS_POINTER,
        SCHEMA_TYPE_SIMPLE_BEGIN,
        SCHEMA_TYPE_1D_BILATERAL,
        SCHEMA_TYPE_1D_BILATERAL_WITH_IMPULSE_LIMIT,
        SCHEMA_TYPE_1D_BILATERAL_USER_TAU,
        SCHEMA_TYPE_1D_LINEAR_LIMITS,
        SCHEMA_TYPE_1D_FRICTION,
        SCHEMA_TYPE_1D_LINEAR_MOTOR,
        SCHEMA_TYPE_1D_PULLEY,
        SCHEMA_TYPE_1D_ANGULAR,
        SCHEMA_TYPE_1D_ANGULAR_LIMITS,
        SCHEMA_TYPE_1D_ANGULAR_FRICTION,
        SCHEMA_TYPE_1D_ANGULAR_MOTOR,
        SCHEMA_TYPE_STABLE_BALLSOCKET,
        SCHEMA_TYPE_NP_STABLE_BALLSOCKET,
        SCHEMA_TYPE_STABLE_STIFFSPRING,
        SCHEMA_TYPE_NP_STABLE_STIFFSPRING,
        SCHEMA_TYPE_SINGLE_CONTACT,
        SCHEMA_TYPE_SINGLE_CONTACT_WITH_ACCESSOR_CHECK,
        SCHEMA_TYPE_SINGLE_LIMIT_CONTACT,
        SCHEMA_TYPE_SINGLE_LIMIT_CONTACT_WITH_ACCESSOR_CHECK,
        SCHEMA_TYPE_PAIR_CONTACT,
        SCHEMA_TYPE_PAIR_CONTACT_WITH_ACCESSOR_CHECK,
        SCHEMA_TYPE_2D_FRICTION,
        SCHEMA_TYPE_3D_FRICTION,
        SCHEMA_TYPE_2D_ROLLING_FRICTION,
        SCHEMA_TYPE_SET_MASS,
        SCHEMA_TYPE_ADD_VELOCITY,
        SCHEMA_TYPE_SET_CENTER_OF_MASS,
        SCHEMA_TYPE_3D_ANGULAR,
        SCHEMA_TYPE_NP_3D_ANGULAR,
        SCHEMA_TYPE_DEFORMABLE_LIN_3D,
        SCHEMA_TYPE_DEFORMABLE_ANG_3D,
        SCHEMA_TYPE_NP_DEFORMABLE_LIN_3D,
        SCHEMA_TYPE_NP_DEFORMABLE_ANG_3D,
        SCHEMA_TYPE_SIMPLE_END,
        SCHEMA_TYPE_STIFF_SPRING_CHAIN,
        SCHEMA_TYPE_BALL_SOCKET_CHAIN,
        SCHEMA_TYPE_STABILIZED_BALL_SOCKET_CHAIN,
        SCHEMA_TYPE_POWERED_CHAIN,
        SCHEMA_TYPE_WHEEL_FRICTION,
        SCHEMA_TYPE_MAX,
    };
    typedef hkEnum<SchemaType, signed char> JointSchemaType;
    static SchemaType getType(const hkpJacobianSchema *schema) { return static_cast<SchemaType>(*reinterpret_cast<const unsigned char *>(schema)); }
    static int getSize(const hkpJacobianSchema *);
    static int getNumSolverElemTemps(const hkpJacobianSchema *);
    // The type is kept in the lowest byte of the first float.
    static void setType(hkpJacobianSchema *schema, SchemaType type) {
        *reinterpret_cast<float *>(schema) += 1.1920929e-07f;
        *reinterpret_cast<unsigned char *>(schema) = static_cast<unsigned char>(type);
    }
    static void setTypeAccurate(hkpJacobianSchema *schema, SchemaType type) { *reinterpret_cast<unsigned char *>(schema) = static_cast<unsigned char>(type); }
    static void clearTypeFromReal(float *);
    static void verifySchemaInfoArrays();
    static unsigned char s_schemaSize[0];
    static unsigned char s_schemaNumSolverElemTemps[0];
};
