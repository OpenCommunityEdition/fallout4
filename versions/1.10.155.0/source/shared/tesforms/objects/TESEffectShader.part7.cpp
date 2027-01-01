#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <math.h>
#include <new>

// @f4 0x140313240
// TESEffectShader::GetTextureBlendModeDest   teseffectshader.h:163
namespace f4m_140313250 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    unsigned int unka8;
};

unsigned int TESEffectShader_GetTextureBlendModeDest(C* self)
{
    return self->unka8;
}
}   // namespace f4m_140313250

// @f4 0x140313250
// TESEffectShader::GetTextureBlendModeSource   teseffectshader.h:160
namespace f4m_140313260 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140313260 {
    uint8_t unknown0[80];
    int value;
};

// Reads the value through argument 1.
int TESEffectShader_GetTextureBlendModeSource(Owner_140313260* p) { return p->value; }
}   // namespace f4m_140313260

// @f4 0x140313260
// TESEffectShader::GetTextureZTestFunction   teseffectshader.h:169
namespace f4m_140313270 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140313270 {
    uint8_t unknown0[88];
    int value;
};

// Reads the value through argument 1.
int TESEffectShader_GetTextureZTestFunction(Owner_140313270* p) { return p->value; }
}   // namespace f4m_140313270

// @f4 0x140313270
// TESEffectShader::IsFlagSet   teseffectshader.h:306
namespace f4m_140313280 {
// TESEffectShader::IsFlagSet  // src: PDB 1.10.155
struct TESEffectShader
{
    char pad_0x00[0xE8];
    unsigned int uiFlags;
};

bool __fastcall TESEffectShader_IsFlagSet(TESEffectShader *a_this, unsigned int aeFlag)
{
    return (aeFlag & a_this->uiFlags) != 0;
}
}   // namespace f4m_140313280

// @f4 0x1403132a0
// TESEffectShader::QAmbientSound   teseffectshader.h:261
namespace f4m_1403132b0 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* TESEffectShader_QAmbientSound(Obj* self) { return self->m_value; }
}   // namespace f4m_1403132b0
