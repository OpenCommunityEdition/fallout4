// The inline functions and templates of headers that the original's compiler wrote out for BSMeshCombinerComputeShader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSMeshCombinerComputeShader;
class __declspec(dllexport) BSComputeShader;

#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsshader/bscomputeshader.h"
#include "bsshader/bsmeshcombinercomputeshader.h"
#include "bsshader/bsshadertechniqueidmap.h"

template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, BSGraphics::ComputeShader *, BSShaderTechniqueIDMap::MapPolicy<unsigned int, BSGraphics::ComputeShader *>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::ComputeShader *>>::QSizeImpl() const;
