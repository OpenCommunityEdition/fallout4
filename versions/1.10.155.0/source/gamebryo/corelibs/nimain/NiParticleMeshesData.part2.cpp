#include "f4_common.h"
#include <math.h>
#include <cmath>

// @f4 0x141bd3f20
// NiParticleMeshesData::UpdateParticles   niparticlemeshesdata.cpp:70
namespace f4m_141bd3f30 {
struct Point {float x,y,z;Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;}};
struct Matrix{float elements[12];};
struct Rotation{float w,x,y,z;void NiQuaternion_ToRotation(Matrix&);};
struct Mesh{unsigned long long unk000; unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028;Matrix rotation;Point position;float scale;};
struct Node{unsigned long long unk000; unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long unk100; unsigned long long unk108; unsigned long long unk110; unsigned long long unk118; unsigned long long unk120;Mesh** children;};
struct Data{unsigned long long unk000; unsigned long long unk008;unsigned unk10;unsigned short active,unk16;unsigned long long unk018; unsigned long long unk020; unsigned long long unk028;Rotation* rotations;Point* positions;unsigned long long unk40;float* sizes;float* radii;unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088;Node* node;void NiParticleMeshesData_UpdateParticles();};
void Data::NiParticleMeshesData_UpdateParticles(){for(unsigned i=0;i<active;++i){Mesh* mesh=node->children[i];if(mesh){mesh->position=positions[i];if(rotations)rotations[i].NiQuaternion_ToRotation(mesh->rotation);mesh->scale=fabsf(sizes[i]*radii[i]);}}}
}   // namespace f4m_141bd3f30

// @f4 0x142aefff0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af0000 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142af0000

// @f4 0x142af0010
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af0020 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142af0020
