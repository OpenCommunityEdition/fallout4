#include "bscore/bstarray.h"
#include "bsmain/bsmasterparticlesystem.local.h"
#include "bsshader/bsshadermanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

namespace {

FindNiParticlesFunctor::FindNiParticlesFunctor(BSTArray<NiParticles *, BSTArrayHeapAllocator> &arParticlesA) : rParticlesA(arParticlesA) {}

SortFunctor::SortFunctor() : kCameraLoc(BSShaderManager::spMainCamera->GetWorldTransform().m_Translate) {}

}  // namespace
