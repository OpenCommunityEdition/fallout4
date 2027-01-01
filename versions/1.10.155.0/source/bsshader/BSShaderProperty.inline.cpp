// The inline functions and templates of headers that the original's compiler wrote out for BSShaderProperty.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) BSLight;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) BSShaderPropertyLightData;
class __declspec(dllexport) BSLightingShaderMaterialBase;

#include <new>
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "bsshader/shaders/bslightingshadermaterial.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<bool (BSShaderProperty::RenderPassArray::*)() const, &BSShaderProperty::RenderPassArray::IsEmpty>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSShaderProperty::RenderPassArray(); }
void EmitCall2(BSShaderProperty::RenderPassArray *p) { p->BSShaderProperty::RenderPassArray::~RenderPassArray(); }
#pragma inline_depth()
