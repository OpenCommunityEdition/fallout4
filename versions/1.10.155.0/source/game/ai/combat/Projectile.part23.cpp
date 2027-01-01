#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140fd1ed0
// Projectile::PreCacheCollisionShapes   projectile.cpp:5269
namespace f4m_140fd1ee0 {
// src: PC_PDB_2019 0x140fd1ee0
extern __declspec(thread) int etMemContextS;
struct MemoryCategory{int old;MemoryCategory():old(etMemContextS){etMemContextS=0x37;}~MemoryCategory(){etMemContextS=old;}};
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class hknpSphereShape{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();PackedReferenceCount count;static hknpSphereShape*createSphereShape(const class hkVector4f&,float);};
inline void Adopt(hknpSphereShape*&dst,hknpSphereShape*value){hknpSphereShape*old=dst;if(old&&old!=value){if(old->count.words.size){long before,after;do{before=old->count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&old->count.bits,after,before)!=before);if((unsigned short)after==0)old->DeleteThis();}}dst=value;}
class hkVector4f{public:__m128 quad;};extern const hkVector4f DAT_143828470;extern const float fBS2HkScaleSC;extern float DAT_1437b2ea0,DAT_1437b2eb8,DAT_1437b2ed0;extern hknpSphereShape*Projectile_spPreCachedShape1S,*Projectile_spPreCachedShape2S,*Projectile_spPreCachedShape3S;
class Projectile{public:static void PreCacheCollisionShapes();};
void Projectile::PreCacheCollisionShapes(){MemoryCategory category;Adopt(Projectile_spPreCachedShape1S,hknpSphereShape::createSphereShape(DAT_143828470,fBS2HkScaleSC*DAT_1437b2ea0));Adopt(Projectile_spPreCachedShape2S,hknpSphereShape::createSphereShape(DAT_143828470,fBS2HkScaleSC*DAT_1437b2eb8));Adopt(Projectile_spPreCachedShape3S,hknpSphereShape::createSphereShape(DAT_143828470,fBS2HkScaleSC*DAT_1437b2ed0));}
}   // namespace f4m_140fd1ee0
