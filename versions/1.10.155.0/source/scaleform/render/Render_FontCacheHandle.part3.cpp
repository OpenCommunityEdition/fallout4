#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x142423bd0
// Scaleform::Render::FontCacheHandleManager::destroyFontList_NTS   render_fontcachehandle.cpp:82
namespace f4m_142423be0 {
struct ListHead_142423be0 {
	ListHead_142423be0* next;   
	ListHead_142423be0* prev;   
};

struct Node_142423be0 {
	Node_142423be0* next;       
	Node_142423be0* prev;       
	void* unk10;                
	void* unk18;                
};

struct Owner_142423be0 {
	uint8_t unk00[0x38];
	ListHead_142423be0 lists[1];   
	uint8_t unk48[0x18];
	void* unk60;                   
};

extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void*);
void Render_GlyphCache_CleanUpFont(void* owner, Node_142423be0* node);
void Render_GlyphCache_MergeCacheSlots(void* owner);

void Render_FontCacheHandleManager_destroyFontList_NTS(Owner_142423be0* owner, int index)
{
	ListHead_142423be0* head = &owner->lists[index];
	Node_142423be0* node = (Node_142423be0*)head->prev;
	if ((ListHead_142423be0*)node == head)
		return;

	bool notified = false;
	while (true) {
		Node_142423be0* nextNode = node->prev;
		if (index != 1) {
			void* unk = node->unk18;
			*(void**)((uint8_t*)unk + 0x30) = 0;
			void* old = (void*)_InterlockedExchange64((long long*)((uint8_t*)node->unk18 + 0x28), 0);
			if (old != 0)
				Scaleform_RefCountImpl_Release(old);
			node->unk18 = 0;
		} else {
			void* ctx = owner->unk60;
			if (ctx != 0) {
				Render_GlyphCache_CleanUpFont(ctx, node);
				notified = true;
			}
		}
		void* mgr = Scaleform_Memory_pGlobalHeap;
		(*(void(**)(void*, Node_142423be0*))(*(uint8_t**)mgr + 0x60))(mgr, node);
		node = nextNode;
		if (nextNode == (Node_142423be0*)head)
			break;
	}

	head->next = head;
	head->prev = head;
	if (notified)
		Render_GlyphCache_MergeCacheSlots(owner->unk60);
}
}   // namespace f4m_142423be0

// @f4 0x142423d40
// Scaleform::Render::FontCacheHandleRef::releaseFont   render_fontcachehandle.cpp:25
namespace f4m_142423d50 {
void Render_FontCacheHandleManager_fontLost(void *old, void *slot);
void Scaleform_RefCountImpl_Release(void *old);

void Render_FontCacheHandleRef_releaseFont(void *object) {
  __int64 old = _InterlockedExchange64(reinterpret_cast<__int64 *>(object), 0);
  if (old) {
    Render_FontCacheHandleManager_fontLost(reinterpret_cast<void *>(old), object);
    Scaleform_RefCountImpl_Release(reinterpret_cast<void *>(old));
  }
}
}   // namespace f4m_142423d50

// @f4 0x142b37e40
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b37e50 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b37e50()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b37e50
