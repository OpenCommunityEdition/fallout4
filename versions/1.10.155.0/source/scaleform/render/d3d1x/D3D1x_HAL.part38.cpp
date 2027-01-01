#include "f4_common.h"
#include <intrin.h>
#include <d3d11.h>
#include <string.h>

// @f4 0x14214b810
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::DrawableCopyPixels   render_shaderhal.h:998
namespace f4m_14214b820 {
namespace Scaleform {
class MemoryHeap;
struct HeapVTable { void* reserved[12]; void (*Free)(MemoryHeap*,void*); };
class MemoryHeap { public: HeapVTable* vtable; };
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
namespace Scaleform {
class String {
public:
 uintptr_t data;
 String(const char*);
 String(const String&);
 inline ~String() {
  unsigned char* buffer=reinterpret_cast<unsigned char*>(data&~uintptr_t(3));
  if(_InterlockedDecrement(reinterpret_cast<long*>(buffer+8))==0)
   Scaleform_Memory_pGlobalHeap->vtable->Free(Scaleform_Memory_pGlobalHeap,buffer);
 }
};
namespace Render {
class Texture;
struct VertexFormat;
template<class T> class Matrix2x4 { public: T M[2][4]; };
template<class T> class Size {
public: T Width,Height;
 inline Size() {}
 inline Size(T width,T height):Width(width),Height(height){}
 inline Size(const Size& other):Width(other.Width),Height(other.Height){}
};
class ProfileEvent;
struct ProfileEventVTable {
 void* reserved[2];
 void (*Begin)(ProfileEvent*,String);
 void (*End)(ProfileEvent*);
};
class ProfileEvent { public: ProfileEventVTable* vtable; };
class ProfileEventScope {
 ProfileEvent* event;
public:
 inline ProfileEventScope(void* hal,unsigned int type,String name);
 inline ~ProfileEventScope() { event->vtable->End(event); }
};
struct HALVTable {
 void* reserved0[60];
 ProfileEvent* (*GetEvent)(void*,unsigned int);
 void* reserved1[14];
 void (*DrawScreenQuad)(void*);
};
inline ProfileEventScope::ProfileEventScope(void* hal,unsigned int type,String name) {
 event=(*static_cast<HALVTable**>(hal))->GetEvent(hal,type);
 event->vtable->Begin(event,name);
}
namespace D3D1x {
 struct ShaderDesc;
 struct VertexShaderDesc;
 struct Uniform;
 class ShaderInterface;
 class Texture;
}
template<class S,class V,class U,class I,class T> class StaticShaderManager {
public:
 bool SetDrawableCopyPixelsFill(Texture**,const Matrix2x4<float>*,Size<int>,const Matrix2x4<float>&,bool,bool,const VertexFormat*,I*,unsigned int);
};
namespace D3D1x {
 class ShaderManager:public StaticShaderManager<ShaderDesc,VertexShaderDesc,Uniform,ShaderInterface,Texture> {};
 class ShaderInterface {};
}
class RenderTarget {
public: unsigned char inherited[0x30];
 int x1,y1,x2,y2;
 inline Size<int> GetSize() const { Size<int> size; size.Width=x2-x1; size.Height=y2-y1; return size; }
};
struct RenderTargetEntry {
 RenderTarget* target;
 unsigned char state[0x310-sizeof(RenderTarget*)];
};
template<class M,class I> class ShaderHAL {
public:
 virtual void DrawableCopyPixels(Texture**,const Matrix2x4<float>*,const Matrix2x4<float>&,bool,bool);
};
// src: PC_PDB_2019 0x14214b820
template<> void ShaderHAL<D3D1x::ShaderManager,D3D1x::ShaderInterface>::DrawableCopyPixels(Texture** textures,const Matrix2x4<float>* texgen,const Matrix2x4<float>& mvp,bool mergeAlpha,bool destAlpha)
{
 ProfileEventScope event(this,18,String("HAL::DrawableCopyPixels"));
 unsigned char* bytes=reinterpret_cast<unsigned char*>(this);
 RenderTargetEntry* stack=*reinterpret_cast<RenderTargetEntry**>(bytes+0x278);
 size_t count=*reinterpret_cast<size_t*>(bytes+0x280);
 RenderTarget* target=stack[count-1].target;

 D3D1x::ShaderManager* manager=reinterpret_cast<D3D1x::ShaderManager*>(bytes+0x358);
 D3D1x::ShaderInterface* shader=reinterpret_cast<D3D1x::ShaderInterface*>(bytes+0x374c8);
 const VertexFormat* format=*reinterpret_cast<VertexFormat**>(bytes+0x38660);
 manager->SetDrawableCopyPixelsFill(textures,texgen,target->GetSize(),mvp,mergeAlpha,destAlpha,format,shader,0);
 (*reinterpret_cast<HALVTable**>(this))->DrawScreenQuad(this);
}
}
}
}   // namespace f4m_14214b820
