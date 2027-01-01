// The inline functions and templates of headers that the original's compiler wrote out for BSEffectShaderProperty.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) BSEffectShaderMaterial;
class __declspec(dllexport) BSEffectShaderProperty;
class __declspec(dllexport) BSShaderAccumulator;
class __declspec(dllexport) NiParticles;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) NiStream;
class __declspec(dllexport) BSRenderPass;
class __declspec(dllexport) BSParticleShaderEmitter;
#ifdef BETAVERSION
class __declspec(dllexport) BSFadeNode;
#endif

#include "bsmain/bsnodevisitation.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/debrisinstancegroup.h"
#include "bsshader/shaders/bseffectshadermaterial.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "bsshader/shaders/bseffectshaderproperty.local.h"
#include "bsshader/shaders/bsparticleshaderemitter.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/gamebryoenums.h"
#ifdef BETAVERSION
#include "bsshader/bsfadenode.h"
#endif

template void NiBinaryStreamLoad<NiColorA>(NiBinaryStream &, NiColorA *, unsigned int);
template void NiBinaryStreamSave<NiColorA>(NiBinaryStream &, NiColorA const *, unsigned int);
template void NiStreamLoadBinary<NiColorA>(NiStream &, NiColorA &);
template void NiStreamSaveBinary<NiColorA>(NiStream &, NiColorA const &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<DoSetColor>(NiAVObject *, DoSetColor &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<DoSetColorAlpha>(NiAVObject *, DoSetColorAlpha &);
template bool NiPointer<NiTexture>::operator!=(NiPointer<NiTexture> const &) const;
