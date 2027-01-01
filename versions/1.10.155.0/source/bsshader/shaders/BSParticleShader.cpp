#include "bsshader/bsshader.h"
#include "bsshader/shaders/bsparticleshader.h"

namespace BSParticleShaderTechniques { const char *GetString(unsigned int); }
int BSsprintf(char *, unsigned __int64, const char *, ...);

BSParticleShader::BSParticleShader() : BSShader("Particle") {
    iShaderType = 3;
    pInstance = this;
}

BSParticleShader::~BSParticleShader() {
    pInstance = 0;
    DeleteShaders();
}

void BSParticleShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    BSsprintf(apBuffer, auiBufferSize, "Particle%s", BSParticleShaderTechniques::GetString(auiTechniqueID));
}

unsigned int BSParticleShader::GetTechniqueID(unsigned int auiPass) {
    return auiPass;
}

unsigned int BSParticleShader::GetTechniqueCount() {
    return 6;
}
