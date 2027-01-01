// The inline functions and templates of headers that the original's compiler wrote out for BSDynamicTriShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { class __declspec(dllexport) DynamicTriShapeData; }
namespace BSGraphics { class __declspec(dllexport) DynamicTriShapeDrawData; }
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) BSDynamicTriShape;

#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<BSGeometrySegmentData> & NiPointer<BSGeometrySegmentData>::operator=(BSGeometrySegmentData *);
