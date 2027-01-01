#include "bsshader/shaders/bsparticleshader.h"

unsigned int BSParticleShader::GetTechniqueID(unsigned int auiPass) {
    return auiPass;
}

unsigned int BSParticleShader::GetTechniqueCount() {
    return 6;
}
