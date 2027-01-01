// The inline functions and templates of headers that the original's compiler wrote out for BSLightingShaderMaterial.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiColor;
class __declspec(dllexport) BSLightingShaderMaterialEnvmap;
#ifdef BETAVERSION
class __declspec(dllexport) BSLightingShaderMaterialDismemberment;
class __declspec(dllexport) BSLightingShaderMaterialEye;
class __declspec(dllexport) BSLightingShaderMaterialMultiLayerParallax;
class __declspec(dllexport) BSLightingShaderMaterialParallax;
class __declspec(dllexport) BSLightingShaderMaterialParallaxOcc;
class __declspec(dllexport) BSLightingShaderMaterialLandscape;
class __declspec(dllexport) BSLightingShaderMaterialLODLandscape;
class __declspec(dllexport) BSLightingShaderMaterialFace;
#endif

#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshadertextureset.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template unsigned int BSCRC32::CRC<NiColor>(NiColor const &, unsigned int);
template unsigned int BSCRC32::CRC<NiColor, BSIntToType<12>>(NiColor const &, unsigned int, BSIntToType<12>);
template unsigned int BSCRC32::CRC<NiColorA>(NiColorA const &, unsigned int);
template unsigned int BSCRC32::CRC<NiColorA, BSIntToType<16>>(NiColorA const &, unsigned int, BSIntToType<16>);
template void NiBinaryStreamLoad<BSGraphics::TextureAddressMode>(NiBinaryStream &, BSGraphics::TextureAddressMode *, unsigned int);
template void NiBinaryStreamSave<BSGraphics::TextureAddressMode>(NiBinaryStream &, BSGraphics::TextureAddressMode const *, unsigned int);
template void NiStreamLoadBinary<BSGraphics::TextureAddressMode>(NiStream &, BSGraphics::TextureAddressMode &);
template void NiStreamSaveBinary<BSGraphics::TextureAddressMode>(NiStream &, BSGraphics::TextureAddressMode const &);
template NiPointer<BSTextureSet>::NiPointer(BSTextureSet *);
template NiPointer<BSTextureSet> & NiPointer<BSTextureSet>::operator=(NiPointer<BSTextureSet> const &);
template bool NiPointer<BSTextureSet>::operator!=(BSTextureSet *) const;
