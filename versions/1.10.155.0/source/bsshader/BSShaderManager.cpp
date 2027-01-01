#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshadermanager.local.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

SettingT<INISettingCollection> bDo30VFog("bDo30VFog:Display", true);
SettingT<INISettingCollection> bImageSpace("bImageSpaceEffects:Display", true);
SettingT<INISettingCollection> iTrilinearThreshold("iTrilinearThreshold:Display", 3);
SettingT<INISettingCollection> bDoTestHDR("bDoTestHDR:Display", false);
SettingT<INISettingCollection> fMipBias("fMipBias:Display", 0.0f);
SettingT<INIPrefSettingCollection> sAntiAliasing("sAntiAliasing:Display", "TAA");
SettingT<INIPrefSettingCollection> fTessFactorMinDistanceScale("fTessFactorMaxDistanceScale:Display", 100.0f);
SettingT<INIPrefSettingCollection> fTessFactorMaxDistanceScale("fTessFactorMaxDistanceScale:Display", 500.0f);

SetEmittanceFunctor::SetEmittanceFunctor(const NiColor &arEmitColor) : EmitColor(arEmitColor) {}

SetExternalEmittanceFunctor::SetExternalEmittanceFunctor(NiColor *apExternalEmitColor) : pEmitColor(apExternalEmitColor) {}

DoAddToInstanceMap::DoAddToInstanceMap(BSTHashMap<unsigned __int64, BSTArray<BSGeometry *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> *aInstanceMap) : pInstanceMap(aInstanceMap) {}
