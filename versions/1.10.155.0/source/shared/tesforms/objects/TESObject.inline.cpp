// The inline functions and templates of headers that the original's compiler wrote out for TESObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BGSMod { namespace Template { class __declspec(dllexport) Items; } }
class __declspec(dllexport) NiNPShortPoint3;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) TESObjectSTAT;
class __declspec(dllexport) TESObject;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) BSBound;

#include "bscore/bstarray.h"
#include "bsmain/bsbound.h"
#include "bsmain/nishortpoint3.h"
#include "bsshader/bsshadermanager.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectstat.h"

template BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::BSTArray();
