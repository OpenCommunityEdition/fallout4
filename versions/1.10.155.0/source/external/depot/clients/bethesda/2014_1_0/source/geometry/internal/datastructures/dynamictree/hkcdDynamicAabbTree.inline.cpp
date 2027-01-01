// The inline functions and templates of headers that the original's compiler wrote out for hkcdDynamicAabbTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkcdDynamicTree { class __declspec(dllexport) DefaultTree48Storage; }
class __declspec(dllexport) hkAabb;

#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::getAnscenstor(unsigned int, int) const;
template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::nextOptimizationNode();
template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::updateAabbFromChildrenAndCheckContainement(unsigned int, hkAabb const &);
