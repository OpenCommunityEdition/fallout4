#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14198a5c0
// hkaAdditiveAnimationUtility::createAdditiveFromReferencePose   hkaadditiveanimationutility.cpp:45
namespace f4m_14198a5d0 {
// Havok 2014.1 hkaAdditiveAnimationUtility.h
class hkaAdditiveAnimationUtility
{
	public:
		struct ReferencePoseInput
		{
			int m_numberOfTransformTracks;
			int m_numberOfPoses;
			const hkQsTransform* m_originalData;
			hkQsTransform* m_referencePose;
			int m_numReferencePose;
			hkInt16* m_transformTrackToBoneIndices;
			hkInt32 m_numTransformTrackToBoneIndices;
		};

		static void __cdecl createAdditiveFromReferencePose( const ReferencePoseInput& input, hkQsTransform* deltaOut );
		static void __cdecl computeDefaultAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
};

// src: PC_PDB_2019 0x14198a5d0
void hkaAdditiveAnimationUtility::createAdditiveFromReferencePose( const ReferencePoseInput& input, hkQsTransform* deltaOut )
{
	hkBool identityMapping = false;
	if ( input.m_transformTrackToBoneIndices == 0 )
	{
		identityMapping = true;
	}

	for ( int p = input.m_numberOfPoses - 1; p >= 0; p-- )
	{
		for ( int t = 0; t < input.m_numberOfTransformTracks; t++ )
		{
			const hkQsTransform& orig = input.m_originalData[p * input.m_numberOfTransformTracks + t];
			hkQsTransform& out = deltaOut[p * input.m_numberOfTransformTracks + t];
			const hkInt16 bone = identityMapping ? hkInt16( t ) : input.m_transformTrackToBoneIndices[t];
			computeDefaultAdditiveTransform( orig, input.m_referencePose[bone], out );
		}
	}
}
}   // namespace f4m_14198a5d0
