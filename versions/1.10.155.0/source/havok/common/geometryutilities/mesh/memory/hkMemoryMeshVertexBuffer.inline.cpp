// The inline functions and templates of headers that the original's compiler wrote out for hkMemoryMeshVertexBuffer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMeshVertexBuffer;
class __declspec(dllexport) hkMemoryMeshVertexBuffer;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshvertexbuffer.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkBool hkEnum<hkVertexFormat::ComponentType, unsigned char>::operator!=(hkVertexFormat::ComponentType) const;
template struct Emit<int (hkVertexFormat::Element::*)() const, &hkVertexFormat::Element::calculateSize>;
