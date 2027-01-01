#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <memory>
#include "Setting.h"

// @f4 0x140b32860
// GameMenuBase::CacheShaderFXQuadsForRenderer_Impl   gamemenubase.cpp:43
namespace f4m_140b32870 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    long iLock;
};

// Holds a write lock for its scope.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Empties the array, keeping its buffer.
    void clear()
    {
        if (Allocator::data)
            size = 0;
    }
};

struct UIShaderFXInfo;

// The game's arrays use a 16-byte aligned heap allocator with the same layout as the shared heap allocator.
typedef BSTArray<UIShaderFXInfo, BSTArrayHeapAllocator> UIShaderFXInfoArray;

// src: PC_PDB_2019 (GameMenuBase: its shader effect quads at 0x98 and 0xb0, their lock at 0xc8)
class GameMenuBase
{
public:
    virtual ~GameMenuBase();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();

private:
    virtual void AppendShaderFXInfos(UIShaderFXInfoArray& arQuads, UIShaderFXInfoArray& arBackgroundQuads) const;   // slot 19 (+0x98)

protected:
    virtual bool CacheShaderFXQuadsForRenderer_Impl();

    char cData08[0x98 - 8];
    UIShaderFXInfoArray kShaderFXQuads;             // 0x98
    UIShaderFXInfoArray kShaderFXBackgroundQuads;   // 0xb0
    BSReadWriteLock kShaderFXLock;                  // 0xc8
};

// Gathers the menu's shader effect quads for the renderer; true when there are any.
// src: PC_PDB_2019 0x140b32870
bool GameMenuBase::CacheShaderFXQuadsForRenderer_Impl()
{
    BSAutoWriteLock kLock(&kShaderFXLock);
    kShaderFXQuads.clear();
    kShaderFXBackgroundQuads.clear();
    AppendShaderFXInfos(kShaderFXQuads, kShaderFXBackgroundQuads);
    return kShaderFXQuads.size != 0 || kShaderFXBackgroundQuads.size != 0;
}
}   // namespace f4m_140b32870
