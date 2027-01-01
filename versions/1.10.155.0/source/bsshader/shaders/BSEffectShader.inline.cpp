// The inline functions and templates of headers that the original's compiler wrote out for BSEffectShader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiDirectionalLight;
class __declspec(dllexport) NiParticles;
class __declspec(dllexport) NiParticlesData;
class __declspec(dllexport) BSEffectShaderData;
class __declspec(dllexport) BSParticleShaderCubeEmitter;
class __declspec(dllexport) BSEffectShaderMaterial;
class __declspec(dllexport) BSEyeCenterExtraData;
class __declspec(dllexport) BSEffectShaderProperty;
class __declspec(dllexport) BSMultiIndexTriShape;
class __declspec(dllexport) BSShaderMaterial;
namespace BSGraphics { class __declspec(dllexport) Renderer; }

#include "bscore/bscoremath.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bseyecenterextradata.h"
#include "bsshader/bsmultiindextrishape.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bseffectshaderdata.h"
#include "bsshader/shaders/bseffectshadermaterial.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "bsshader/shaders/bsparticleshaderemitter.h"
#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<unsigned int (*)(unsigned char, unsigned int), &BSMAX>;
template struct Emit<int (*)(int, unsigned char), &BSMIN>;
