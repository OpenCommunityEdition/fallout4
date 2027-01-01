// The inline functions and templates of headers that the original's compiler wrote out for hclSimClothViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hclSimBendLinksViewer;
class __declspec(dllexport) hclSimBendStiffnessViewer;
class __declspec(dllexport) hclSimNormalsViewer;
class __declspec(dllexport) hclSimParticlePositionViewer;
class __declspec(dllexport) hclSimStandardLinksViewer;
class __declspec(dllexport) hclSimStretchLinksViewer;
class __declspec(dllexport) hclSimVolumeTransformsViewer;
class __declspec(dllexport) hclSimClothViewerBase;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintset.h"
#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintsetmx.h"
#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintset.h"
#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintsetmx.h"
#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintset.h"
#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintsetmx.h"
#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintset.h"
#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintsetmx.h"
#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintset.h"
#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/simclothviewer/hclsimclothviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hclBendLinkConstraintSetMx::Batch const & hkArrayBase<hclBendLinkConstraintSetMx::Batch>::operator[](int) const;
template hclBendStiffnessConstraintSetMx::Batch const & hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::operator[](int) const;
template hclCompressibleLinkConstraintSetMx::Batch const & hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::operator[](int) const;
template hclStandardLinkConstraintSetMx::Batch const & hkArrayBase<hclStandardLinkConstraintSetMx::Batch>::operator[](int) const;
template hclStretchLinkConstraintSetMx::Batch const & hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::operator[](int) const;
template hclBendLinkConstraintSet::Link const & hkArrayBase<hclBendLinkConstraintSet::Link>::operator[](int) const;
template hclBendStiffnessConstraintSet::Link const & hkArrayBase<hclBendStiffnessConstraintSet::Link>::operator[](int) const;
template hclCompressibleLinkConstraintSet::Link const & hkArrayBase<hclCompressibleLinkConstraintSet::Link>::operator[](int) const;
template hclStandardLinkConstraintSet::Link const & hkArrayBase<hclStandardLinkConstraintSet::Link>::operator[](int) const;
template hclStretchLinkConstraintSet::Link const & hkArrayBase<hclStretchLinkConstraintSet::Link>::operator[](int) const;
template hclBendLinkConstraintSetMx::Single const & hkArrayBase<hclBendLinkConstraintSetMx::Single>::operator[](int) const;
template hclBendStiffnessConstraintSetMx::Single const & hkArrayBase<hclBendStiffnessConstraintSetMx::Single>::operator[](int) const;
template hclCompressibleLinkConstraintSetMx::Single const & hkArrayBase<hclCompressibleLinkConstraintSetMx::Single>::operator[](int) const;
template hclStandardLinkConstraintSetMx::Single const & hkArrayBase<hclStandardLinkConstraintSetMx::Single>::operator[](int) const;
template hclStretchLinkConstraintSetMx::Single const & hkArrayBase<hclStretchLinkConstraintSetMx::Single>::operator[](int) const;
template int hkArrayBase<hclBendLinkConstraintSetMx::Batch>::getSize() const;
template int hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::getSize() const;
template int hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::getSize() const;
template int hkArrayBase<hclStandardLinkConstraintSetMx::Batch>::getSize() const;
template int hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::getSize() const;
template int hkArrayBase<hclBendLinkConstraintSet::Link>::getSize() const;
template int hkArrayBase<hclBendStiffnessConstraintSet::Link>::getSize() const;
template int hkArrayBase<hclCompressibleLinkConstraintSet::Link>::getSize() const;
template int hkArrayBase<hclStandardLinkConstraintSet::Link>::getSize() const;
template int hkArrayBase<hclStretchLinkConstraintSet::Link>::getSize() const;
template int hkArrayBase<hclBendLinkConstraintSetMx::Single>::getSize() const;
template int hkArrayBase<hclBendStiffnessConstraintSetMx::Single>::getSize() const;
template int hkArrayBase<hclCompressibleLinkConstraintSetMx::Single>::getSize() const;
template int hkArrayBase<hclStandardLinkConstraintSetMx::Single>::getSize() const;
template int hkArrayBase<hclStretchLinkConstraintSetMx::Single>::getSize() const;
#endif
